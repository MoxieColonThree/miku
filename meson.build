project(
  'miku', 'cpp',
  version: '1.0.1',
  meson_version: '>=1.8.0',
)
subdir('source')
executable(
  'miku',
  sources: sources,
  dependencies: [
    dependency('sdl3', required: true),
    dependency('sdl3-layer', required: true),
  ],
)
