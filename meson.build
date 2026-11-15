# Meson build for Aluminium (meson users).
project('aluminium', 'c', version: '1.0.0', license: 'MIT')

option('backend_axiome', type: 'boolean', value: false,
       description: 'Enable axiomeOS custom driver backend')
option('backend_software', type: 'boolean', value: false,
       description: 'Enable software rasterizer backend')
option('enable_tests', type: 'boolean', value: false,
       description: 'Build test programs')

cc = meson.get_compiler('c')

aluminium_inc = include_directories('include')

aluminium_sources = [
    'src/core.c',
    'src/backend.c',
    'src/sync.c',
    'src/ext.c',
]

aluminium_lib = library('aluminium',
    aluminium_sources,
    include_directories: aluminium_inc,
    c_args: ['-Wall', '-Wextra', '-Wpedantic'],
)

# Backends are built as separate shared libraries that self-register via
# constructor. Enable individual backends with:
#   meson configure -Dbackend_axiome=true -Dbackend_software=true
backend_axiome = get_option('backend_axiome')
backend_software = get_option('backend_software')

if backend_axiome
    axiome_lib = library('aluminium_backend_axiome',
        'backends/axiome/aluminium_axiome.c',
        include_directories: aluminium_inc,
        c_args: ['-Wall', '-Wextra', '-Wpedantic'],
    )
endif

if backend_software
    software_lib = library('aluminium_backend_software',
        'backends/software/aluminium_software.c',
        include_directories: aluminium_inc,
        c_args: ['-Wall', '-Wextra', '-Wpedantic'],
    )
endif

# Tests
if get_option('enable_tests')
    test_exe = executable('aluminium_smoke_test',
        'tests/smoke_test.c',
        link_with: aluminium_lib,
        include_directories: aluminium_inc,
    )
    test('aluminium smoke test', test_exe)
endif

install_headers(dir: 'include/aluminium', subdir: 'aluminium')
