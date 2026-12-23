#include <lcms2.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    cmsHPROFILE profile;
    cmsHTRANSFORM to_cmyk, to_rgb, to_cmyk8;
    uint8_t *data;
    cmsUInt32Number size;
    char description[1024];
} engine;

static engine *engine_of(uint64_t handle) { return (engine *)(uintptr_t)handle; }

static void describe(engine *e)
{
    cmsUInt32Number length = cmsGetProfileInfoASCII(e->profile, cmsInfoDescription, "en", "US", e->description, sizeof(e->description) - 1);
    e->description[length < sizeof(e->description) ? length : sizeof(e->description) - 1] = 0;
}

static void write_text(cmsHPROFILE profile, cmsTagSignature tag, const char *text)
{
    cmsMLU *value = cmsMLUalloc(NULL, 1);
    if (!value)
        return;
    cmsMLUsetASCII(value, "en", "US", text);
    cmsWriteTag(profile, tag, value);
    cmsMLUfree(value);
}

static void write_table(cmsHPROFILE profile, const cmsTagSignature *tags, cmsUInt32Number grid, cmsUInt32Number from, cmsUInt32Number to, const uint16_t *table)
{
    cmsPipeline *line = cmsPipelineAlloc(NULL, from, to);
    cmsStage *stage = cmsStageAllocCLut16bit(NULL, grid, from, to, table);
    if (line && stage) {
        cmsPipelineInsertStage(line, cmsAT_END, stage);
        for (int i = 0; i < 3; i++)
            cmsWriteTag(profile, tags[i], line);
    }
    if (line)
        cmsPipelineFree(line);
}

/* A press profile made of the two tables: CMYK to Lab on 9 steps, Lab to CMYK on 33. */
static cmsHPROFILE generic_profile(const char *name, const uint16_t *forward, const uint16_t *reverse)
{
    static const cmsTagSignature to_lab[3] = {cmsSigAToB0Tag, cmsSigAToB1Tag, cmsSigAToB2Tag};
    static const cmsTagSignature from_lab[3] = {cmsSigBToA0Tag, cmsSigBToA1Tag, cmsSigBToA2Tag};
    cmsHPROFILE p = cmsCreateProfilePlaceholder(NULL);
    if (!p)
        return NULL;
    cmsSetProfileVersion(p, 2.1);
    cmsSetDeviceClass(p, cmsSigOutputClass);
    cmsSetColorSpace(p, cmsSigCmykData);
    cmsSetPCS(p, cmsSigLabData);
    cmsSetHeaderRenderingIntent(p, 1);
    write_text(p, cmsSigProfileDescriptionTag, name);
    write_text(p, cmsSigCopyrightTag, "No copyright, use freely");
    cmsWriteTag(p, cmsSigMediaWhitePointTag, cmsD50_XYZ());
    write_table(p, to_lab, 9, 4, 3, forward);
    write_table(p, from_lab, 33, 3, 4, reverse);
    return p;
}

static uint64_t engine_new(cmsHPROFILE profile)
{
    engine *e = profile ? calloc(1, sizeof(engine)) : NULL;
    if (!e) {
        if (profile)
            cmsCloseProfile(profile);
        return 0;
    }
    e->profile = profile;
    describe(e);
    return (uint64_t)(uintptr_t)e;
}

uint64_t publish_color_open(const void *data, uint64_t size)
{
    return size > UINT32_MAX ? 0 : engine_new(cmsOpenProfileFromMem(data, (cmsUInt32Number)size));
}

uint64_t publish_color_generic(const void *forward, const void *reverse)
{
    return engine_new(generic_profile("Generic CMYK (Publish)", forward, reverse));
}

int32_t publish_color_is_cmyk(uint64_t handle) { return cmsGetColorSpace(engine_of(handle)->profile) == cmsSigCmykData; }

const uint8_t *publish_color_description(uint64_t handle) { return (const uint8_t *)engine_of(handle)->description; }

uint64_t publish_color_description_length(uint64_t handle) { return strlen(engine_of(handle)->description); }

uint64_t publish_color_saved_length(uint64_t handle)
{
    engine *e = engine_of(handle);
    if (!e->data && cmsSaveProfileToMem(e->profile, NULL, &e->size) && e->size && (e->data = malloc(e->size)) && !cmsSaveProfileToMem(e->profile, e->data, &e->size))
        e->size = 0;
    return e->data ? e->size : 0;
}

const uint8_t *publish_color_saved(uint64_t handle) { return engine_of(handle)->data; }

void publish_color_link(uint64_t handle, int32_t intent)
{
    engine *e = engine_of(handle);
    cmsHPROFILE screen = cmsCreate_sRGBProfile();
    cmsUInt32Number flags = intent == 1 ? cmsFLAGS_BLACKPOINTCOMPENSATION : 0, i = (cmsUInt32Number)intent;
    e->to_cmyk = cmsCreateTransform(screen, TYPE_RGB_DBL, e->profile, TYPE_CMYK_DBL, i, flags | cmsFLAGS_NOCACHE);
    e->to_rgb = cmsCreateTransform(e->profile, TYPE_CMYK_DBL, screen, TYPE_RGB_DBL, i, flags | cmsFLAGS_NOCACHE);
    e->to_cmyk8 = cmsCreateTransform(screen, TYPE_RGB_8, e->profile, TYPE_CMYK_8, i, flags);
    cmsCloseProfile(screen);
}

int32_t publish_color_apply(uint64_t handle, int32_t back, double a, double b, double c, double d, double *first, double *second, double *third, double *fourth)
{
    engine *e = (engine *)(uintptr_t)handle;
    double from[4] = {a, b, c, d}, to[4] = {0, 0, 0, 0};
    cmsHTRANSFORM how = !e ? NULL : back ? e->to_rgb : e->to_cmyk;
    if (how)
        cmsDoTransform(how, from, to, 1);
    *first = to[0];
    *second = to[1];
    *third = to[2];
    *fourth = to[3];
    return how != NULL;
}

int32_t publish_color_separate(uint64_t handle, const void *rgb, void *cmyk, uint32_t pixels)
{
    engine *e = engine_of(handle);
    if (!e || !e->to_cmyk8)
        return 0;
    cmsDoTransform(e->to_cmyk8, rgb, cmyk, pixels);
    return 1;
}

void publish_color_free(uint64_t handle)
{
    engine *e = engine_of(handle);
    if (!e)
        return;
    if (e->to_cmyk)
        cmsDeleteTransform(e->to_cmyk);
    if (e->to_rgb)
        cmsDeleteTransform(e->to_rgb);
    if (e->to_cmyk8)
        cmsDeleteTransform(e->to_cmyk8);
    cmsCloseProfile(e->profile);
    free(e->data);
    free(e);
}
