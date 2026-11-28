# Apollo Linux: Files to Review for Linux Support

This is a planning list of the main Windows-specific files and platform-selection files to review when adding or improving Linux support. It does not change source code. Apollo already has Linux implementations for several platform features; the Windows-only virtual display is explicitly called out in `README.md`.

## Main platform implementations

- `src/platform/windows/virtual_display.cpp`
- `src/platform/windows/virtual_display.h`
- `src/platform/windows/display_base.cpp`
- `src/platform/windows/display_vram.cpp`
- `src/platform/windows/display_ram.cpp`
- `src/platform/windows/display_wgc.cpp`
- `src/platform/windows/display.h`
- `src/platform/windows/audio.cpp`
- `src/platform/windows/input.cpp`
- `src/platform/windows/misc.cpp`
- `src/platform/windows/misc.h`
- `src/platform/windows/utils.cpp`
- `src/platform/windows/utils.h`
- `src/platform/windows/publish.cpp`

Linux counterparts and platform code are under `src/platform/linux/`, including display capture, audio, miscellaneous platform functions, publishing, and input.

## Build and dependency selection

- `cmake/compile_definitions/common.cmake` — selects platform-specific build configuration.
- `cmake/compile_definitions/windows.cmake` — lists Windows source files and Windows libraries.
- `cmake/compile_definitions/linux.cmake` — Linux source files, features, and dependencies.
- `cmake/dependencies/common.cmake` — selects platform dependencies.
- `cmake/dependencies/windows.cmake`
- `cmake/dependencies/linux.cmake`
- `cmake/targets/common.cmake` — shared executable and web UI build setup.
- `cmake/targets/windows.cmake`
- `cmake/targets/linux.cmake`
- `cmake/packaging/common.cmake` — selects platform packaging.
- `cmake/packaging/windows.cmake`
- `cmake/packaging/windows_nsis.cmake`

## Shared files with Windows-specific code paths

These files contain Windows-only branches guarded by platform checks. Review the relevant branches if changing platform behavior; the files also contain shared code.

- `src/config.cpp`
- `src/confighttp.cpp`
- `src/display_device.cpp`
- `src/entry_handler.cpp`
- `src/entry_handler.h`
- `src/globals.cpp`
- `src/globals.h`
- `src/httpcommon.cpp`
- `src/main.cpp`
- `src/nvhttp.cpp`
- `src/process.cpp`
- `src/process.h`
- `src/rtsp.h`
- `src/system_tray.cpp`
- `src/video.cpp`
- `src/video.h`
- `src/platform/common.h`

## Windows-only helper tools

- `tools/sunshinesvc.cpp`
- `tools/utils.cpp`
- `tools/CMakeLists.txt`

## Documentation stating current platform limits

- `README.md` — says virtual display support is Windows-only and Linux support is planned.
