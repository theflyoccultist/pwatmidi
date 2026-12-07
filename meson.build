project('pwatmidi', 'cpp',
    default_options: ['cpp_std=c++20'])

pipewire_dep = dependency('libpipewire-0.3')
sdl3_dep = dependency('sdl3', static: true)
sdl3_ttf_dep = dependency('sdl3_ttf', static: true, default_options: ['default_library=static'])

sources = [
  'src/main.cpp',
  'src/AudioEngine.cpp',
  'src/MidiManager.cpp',
  'src/UI.cpp',
  ]

executable('pwatmidi', sources, 
            dependencies: [pipewire_dep, sdl3_dep, sdl3_ttf_dep])
