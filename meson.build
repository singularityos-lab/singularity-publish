project('singularity-publish', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-publish"', language: 'c')
add_project_arguments('-w', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  cc          = meson.get_compiler('c')
  gee_dep     = dependency('gee-0.8')
  gio_dep     = dependency('gio-2.0')
  xml_dep     = dependency('libxml-2.0')
  zlib_dep    = dependency('zlib')
  pango_dep   = dependency('pangocairo')
  pixbuf_dep  = dependency('gdk-pixbuf-2.0')
  math_dep    = cc.find_library('m')
  cairo_gobject_dep = dependency('cairo-gobject')
  fontconfig_dep = dependency('fontconfig')
  pangoft2_dep = dependency('pangoft2')
  rsvg_dep    = dependency('librsvg-2.0')
  poppler_dep = dependency('poppler-glib')
  lcms_dep    = dependency('lcms2', required: false)
  sqlite_dep  = dependency('sqlite3', required: false)

  core_vala_args = ['--pkg', 'zlib', '--vapidir=' + meson.current_source_dir() / 'legacy' / 'vapi']
  if lcms_dep.found()
    core_vala_args += ['--pkg', 'lcms2', '-D', 'HAVE_LCMS']
  endif
  if sqlite_dep.found()
    core_vala_args += ['--pkg', 'sqlite3', '-D', 'HAVE_SQLITE']
  endif

  core = files(
    'legacy/src/color/color_manager.vala',
    'legacy/src/model/accessibility.vala',
    'legacy/src/model/blocks.vala',
    'legacy/src/model/color.vala',
    'legacy/src/model/document.vala',
    'legacy/src/model/extras.vala',
    'legacy/src/model/hyphenator.vala',
    'legacy/src/model/items.vala',
    'legacy/src/model/macros.vala',
    'legacy/src/model/find.vala',
    'legacy/src/model/toc.vala',
    'legacy/src/model/merge.vala',
    'legacy/src/model/preflight.vala',
    'legacy/src/model/preflight_profile.vala',
    'legacy/src/model/notes.vala',
    'legacy/src/model/index_builder.vala',
    'legacy/src/model/table_styles.vala',
    'legacy/src/model/style_rules.vala',
    'legacy/src/model/font_axes.vala',
    'legacy/src/model/book.vala',
    'legacy/src/model/conditions.vala',
    'legacy/src/model/interactive.vala',
    'legacy/src/model/linked_tables.vala',
    'legacy/src/model/svg_path.vala',
    'legacy/src/model/review.vala',
    'legacy/src/model/block_pack.vala',
    'legacy/src/model/linked_story.vala',
    'legacy/src/model/alternate.vala',
    'legacy/src/model/publication.vala',
    'legacy/src/model/schemes.vala',
    'legacy/src/model/story.vala',
    'legacy/src/model/styles.vala',
    'legacy/src/model/templates.vala',
    'legacy/src/model/units.vala',
    'legacy/src/io/cfb.vala',
    'legacy/src/io/db_reader.vala',
    'legacy/src/io/docx_writer.vala',
    'legacy/src/io/email_merge.vala',
    'legacy/src/io/lettere_mail.vala',
    'legacy/src/io/html_export.vala',
    'legacy/src/io/idml_reader.vala',
    'legacy/src/io/idml_writer.vala',
    'legacy/src/io/indd_preview.vala',
    'legacy/src/io/epub_export.vala',
    'legacy/src/io/web_site.vala',
    'legacy/src/io/xml_import.vala',
    'legacy/src/io/image_writers.vala',
    'legacy/src/io/native.vala',
    'legacy/src/io/odg_writer.vala',
    'legacy/src/io/pub_reader.vala',
    'legacy/src/io/pub_layout.vala',
    'legacy/src/io/font_package.vala',
    'legacy/src/io/sheet_reader.vala',
    'legacy/src/io/sla_reader.vala',
    'legacy/src/io/sla_writer.vala',
    'legacy/src/io/text_import.vala',
    'legacy/src/io/xml.vala',
    'legacy/src/io/xps_export.vala',
    'legacy/src/io/zip.vala',
    'legacy/src/layout/fields.vala',
    'legacy/src/layout/para_build.vala',
    'legacy/src/layout/composer.vala',
    'legacy/src/layout/text_engine.vala',
    'legacy/src/render/effects.vala',
    'legacy/src/render/exporter.vala',
    'legacy/src/render/images.vala',
    'legacy/src/render/image_paths.vala',
    'legacy/src/render/vector_art.vala',
    'legacy/src/render/plates.vala',
    'legacy/src/render/separations.vala',
    'legacy/src/render/prepress.vala',
    'legacy/src/render/renderer.vala',
    'legacy/src/render/shapes_lib.vala',
  )

  gtk_dep = dependency('sit-1')
  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  pdf_engine_dep = subproject('libsingularity').get_variable('libsingularity_pdf_dep')
  core_deps = [rsvg_dep, poppler_dep, pdf_engine_dep, gee_dep, gio_dep, xml_dep, zlib_dep, pango_dep, pixbuf_dep, math_dep, cairo_gobject_dep, fontconfig_dep, pangoft2_dep]
  if lcms_dep.found()
    core_deps += [lcms_dep]
  endif
  if sqlite_dep.found()
    core_deps += [sqlite_dep]
  endif

  test_env = ['TMPDIR=' + meson.current_build_dir(), 'PUBLISH_FIXTURES=' + meson.current_source_dir() / 'tests' / 'fixtures', 'LC_ALL=C.UTF-8']

  model_test = executable('publish-model-test',
    core + files('legacy/tests/model_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('model', model_test, env: test_env, timeout: 300)

  layout_test = executable('publish-layout-test',
    core + files('legacy/tests/layout_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('layout', layout_test, env: test_env, timeout: 300)

  merge_test = executable('publish-merge-test',
    core + files('legacy/tests/merge_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('merge', merge_test, env: test_env, timeout: 300)

  native_test = executable('publish-native-test',
    core + files('legacy/tests/native_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('native', native_test, env: test_env, timeout: 300)

  render_test = executable('publish-render-test',
    core + files('legacy/tests/render_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('render', render_test, env: test_env, timeout: 300)

  sla_test = executable('publish-sla-test',
    core + files('legacy/tests/sla_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('sla', sla_test, env: test_env, timeout: 300)

  idml_test = executable('publish-idml-test',
    core + files('legacy/tests/idml_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('idml', idml_test, env: test_env, timeout: 300)

  pub_test = executable('publish-pub-test',
    core + files('legacy/tests/pub_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('pub', pub_test, env: test_env, timeout: 300)

  foreach t : ['prepress', 'export', 'import', 'features', 'mail', 'indesign']
    test(t, executable('publish-' + t + '-test',
      core + files('legacy/tests/' + t + '_test.vala'),
      dependencies: core_deps,
      vala_args: core_vala_args,
    ), env: test_env, timeout: 600)
  endforeach

  templates_test = executable('publish-templates-test',
    core + files('legacy/tests/templates_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('templates', templates_test, env: test_env, timeout: 300)

  gnome = import('gnome')
  resources = gnome.compile_resources(
    'singularity-publish-resources',
    'resources/dev.sinty.publish.gresource.xml',
    source_dir: meson.current_source_dir() / 'data' / 'icons',
  )

  ui = files(
    'legacy/src/ui/app.vala',
    'legacy/src/ui/agent_intents.vala',
    'legacy/src/ui/canvas.vala',
    'legacy/src/ui/canvas_rulers.vala',
    'legacy/src/ui/cloud_actions.vala',
    'legacy/src/ui/dialogs.vala',
    'legacy/src/ui/inspector.vala',
    'legacy/src/ui/macros_ui.vala',
    'legacy/src/ui/pages_panel.vala',
    'legacy/src/ui/panels.vala',
    'legacy/src/ui/print_source.vala',
    'legacy/src/ui/pro_actions.vala',
    'legacy/src/ui/pro_dialogs.vala',
    'legacy/src/ui/pro_inspector.vala',
    'legacy/src/ui/recipients.vala',
    'legacy/src/ui/story_editor.vala',
    'legacy/src/ui/symbols.vala',
    'legacy/src/ui/typography_dialogs.vala',
    'legacy/src/ui/preflight_dialogs.vala',
    'legacy/src/ui/book_dialog.vala',
    'legacy/src/ui/pathfinder.vala',
    'legacy/src/ui/separations_panel.vala',
    'legacy/src/ui/review_panel.vala',
    'legacy/src/ui/suite_assets.vala',
    'legacy/src/ui/library_panel.vala',
    'legacy/src/ui/layer_list.vala',
    'legacy/src/ui/find_dialog.vala',
    'legacy/src/ui/text_edit.vala',
    'legacy/src/ui/window.vala',
    'legacy/src/ui/live_publish.vala',
    'legacy/src/io/pdfx_verify.vala',
  )

  executable('singularity-publish',
    core + ui + files('legacy/src/ui/main.vala') + [resources],
    dependencies: core_deps + [gtk_dep, libsingularity_dep, pdf_engine_dep],
    vala_args: core_vala_args,
    install: true
  )

  ui_test = executable('publish-ui-test',
    core + ui + files('legacy/tests/ui_test.vala') + [resources],
    dependencies: core_deps + [gtk_dep, libsingularity_dep, pdf_engine_dep],
    vala_args: core_vala_args,
  )
  test('ui', ui_test, env: test_env + ['GSETTINGS_BACKEND=memory', 'DISPLAY=', 'WAYLAND_DISPLAY='], timeout: 300)

  print_test = executable('publish-print-test',
    core + files('legacy/src/ui/print_source.vala', 'legacy/tests/print_test.vala'),
    dependencies: core_deps + [gtk_dep, libsingularity_dep],
    vala_args: core_vala_args,
  )
  test('print', print_test, env: test_env, timeout: 300)

  executable('publish-tool',
    core + files('legacy/src/cli/automation.vala', 'legacy/src/io/pdfx_verify.vala', 'legacy/src/cli/main.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
    install: true
  )

  automation_test = executable('publish-automation-test',
    core + files('legacy/src/cli/automation.vala', 'legacy/src/io/pdfx_verify.vala', 'legacy/tests/automation_test.vala'),
    dependencies: core_deps,
    vala_args: core_vala_args,
  )
  test('automation', automation_test, env: test_env, timeout: 300)

  vector_test = executable('publish-vector-test',
    core + files('legacy/src/ui/pathfinder.vala', 'legacy/src/ui/suite_assets.vala', 'legacy/tests/vector_test.vala'),
    dependencies: core_deps + [gtk_dep, libsingularity_dep],
    vala_args: core_vala_args,
  )
  test('vector', vector_test, env: test_env, timeout: 300)

  pdfx_test = executable('publish-pdfx-test',
    core + files('legacy/src/io/pdfx_verify.vala', 'legacy/tests/pdfx_test.vala'),
    dependencies: core_deps + [pdf_engine_dep],
    vala_args: core_vala_args,
  )
  test('pdfx', pdfx_test, env: test_env, timeout: 600)
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  headers = run_command('pkg-config', '--cflags-only-I', 'gobject-2.0', 'lcms2', 'poppler-glib', 'librsvg-2.0',
    check: true).stdout().strip()
  build_env = environment()
  build_env.prepend('CPATH', headers.replace('-I', '').replace(' ', ':'))
  foreach program : ['singularity-publish', 'publish-tool']
    run_command('foundation', 'package', 'prepare', meson.current_source_dir(), check: true)
    custom_target(program,
      output: program,
      command: [foundationc, 'build', meson.current_source_dir() / program,
                '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
      env: build_env,
      build_always_stale: true,
      build_by_default: true,
      install: true,
      install_dir: get_option('bindir')
    )
  endforeach
else
  install_data(foundation_binary,
    rename: 'singularity-publish',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
  install_data(get_option('foundation_tool_binary'),
    rename: 'publish-tool',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif
if not get_option('legacy_vala')
  install_subdir('data/icons/symbolic',
    install_dir: get_option('datadir') / 'singularity-publish' / 'icons' / 'hicolor' / 'scalable' / 'actions',
    strip_directory: true
  )
endif

install_data('data/hyphen/hyphen.tex',
  install_dir: get_option('datadir') / 'singularity' / 'hyphen'
)
install_data('data/dev.sinty.publish.desktop',
  install_dir: get_option('datadir') / 'applications'
)
install_data('data/dev.sinty.publish.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)
install_data('data/dev.sinty.publish.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)
install_data('data/dev.sinty.publish.open.ini',
  install_dir: get_option('datadir') / 'singularity' / 'files-actions'
)
install_data('data/dev.sinty.publish.xml',
  install_dir: get_option('datadir') / 'mime' / 'packages'
)
install_data('data/icons/dev.sinty.publish.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.publish.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/012.svg',
      'data/icons/iride/layers/013.svg',
      'data/icons/iride/layers/014.svg',
      'data/icons/iride/layers/015.svg',
      'data/icons/iride/layers/016.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_data('data/capabilities/dev.sinty.Collab.Publication1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities')

publish_service_conf = configuration_data()
publish_service_conf.set('bindir', get_option('prefix') / get_option('bindir'))
configure_file(
  input: 'data/dev.sinty.publish.service.in',
  output: 'dev.sinty.publish.service',
  configuration: publish_service_conf,
  install: true,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
