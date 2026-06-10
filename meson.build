project('driverrha', 'c', version : '0.0.1', default_options : ['c_std=c11', 'warning_level=2'])

vulkan_dep = dependency('vulkan')

driver_sources = files(
    'src/dr_entrypoints.c',
    'src/dr_instance.c',
    'src/dr_physical_device.c',
    'src/dr_device.c',
    'src/dr_shader_module.c',
    'src/dr_pipeline_layout.c',
    'src/dr_render_pass.c',
    'src/dr_graphics_pipeline.c',
)

shared_library('vulkan_driverrha',
    sources : driver_sources,
    dependencies : vulkan_dep,
    include_directories : include_directories('src'),
    c_args : ['-Wno-unused-parameter', '-Wno-unused-but-set-parameter'],
    name_prefix : '',
    install : false,
)