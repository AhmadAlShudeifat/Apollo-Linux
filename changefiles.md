# Apollo Linux: Files to Review for Linux Support

This is a planning guide to the files containing Windows-specific behavior or platform build setup. It explains why each area depends on Windows and what to look for. Apollo already has Linux implementations for many core functions. The README specifically identifies the virtual display feature as Windows-only.

## Windows platform implementations

These files implement platform features using Windows APIs, drivers, or graphics interfaces. Linux builds select code from `src/platform/linux/` instead.

- `src/platform/windows/virtual_display.cpp` and `src/platform/windows/virtual_display.h` — create, configure, and remove virtual monitors through Windows display APIs and the SudoVDA Windows display driver. The code uses Windows display configuration and DXGI APIs. This is the main reason the virtual display feature is Windows-only.
- `src/platform/windows/display_base.cpp`, `display_vram.cpp`, `display_ram.cpp`, `display_wgc.cpp`, and `display.h` — capture and process Windows displays using Direct3D 11 (D3D11), DXGI Desktop Duplication, and Windows Graphics Capture (WGC). These APIs and types are Windows-specific.
- `src/platform/windows/audio.cpp` — captures audio through Windows audio APIs and Windows device handling; Linux uses its own audio backend.
- `src/platform/windows/input.cpp` — sends keyboard, mouse, touch, pen, and gamepad input through Windows input APIs. Virtual Xbox/PlayStation gamepads rely on the ViGEm client and the ViGEmBus Windows driver.
- `src/platform/windows/misc.cpp` and `misc.h` — Windows process launching, session/service interaction, environment handling, and other OS utilities, using APIs such as `CreateProcess` and Windows handles.
- `src/platform/windows/utils.cpp` and `utils.h` — Windows-specific helpers and Windows system APIs.
- `src/platform/windows/publish.cpp` — Windows networking/socket and service integration for publishing/discovery.
- `src/platform/windows/nvprefs/` — changes NVIDIA Windows Control Panel driver profiles and saves/restores settings. This depends on Windows NVIDIA driver interfaces and should not be assumed applicable to Linux.

Linux counterparts are under `src/platform/linux/`. Examples include display capture (`x11grab.cpp`, `wlgrab.cpp`, `kmsgrab.cpp`), Linux audio and graphics code, and `input/inputtino*.cpp` for input devices.

## Build and dependency selection

These files decide which platform code, libraries, and packaging rules are used.

- `cmake/compile_definitions/common.cmake` — checks CMake's `WIN32`/`UNIX` platform flags and includes the matching platform configuration.
- `cmake/compile_definitions/windows.cmake` — sets the Windows platform definition; enables the Windows resource compiler; adds Windows source files, NVIDIA profile code, ViGEm, and libraries such as D3D11, DXGI, Windows networking, and session APIs. It also adds the Windows helper tools.
- `cmake/compile_definitions/linux.cmake` — configures Linux features and sources: X11, Wayland, DRM/KMS, VAAPI, CUDA, libevdev/inputtino, and Linux tray support. Linux display capture requires at least one supported capture/encoding backend, as checked in this file.
- `cmake/dependencies/common.cmake` — loads shared libraries and then chooses Windows or Unix/Linux dependency setup.
- `cmake/dependencies/windows.cmake` — Windows-only MinHook dependency used for Windows-specific functionality.
- `cmake/dependencies/linux.cmake` — Linux system dependencies for Linux backends (for example, Linux device and service integration).
- `cmake/targets/common.cmake` — defines shared build targets. The web UI commands include a Windows `cmd /C` wrapper conditionally; other code here is cross-platform or has Windows-only conditions.
- `cmake/targets/windows.cmake` — adds Windows resource and session-management libraries to the executable.
- `cmake/targets/linux.cmake` — Linux-specific executable target setup (currently little beyond its platform-specific role).
- `cmake/packaging/common.cmake` — chooses platform-specific packaging.
- `cmake/packaging/windows.cmake` and `cmake/packaging/windows_nsis.cmake` — build the Windows installer, include SudoVDA and ViGEm driver installation, and use Windows installer/service/firewall scripts and Windows paths/tools.

## Shared source files with Windows-only branches

These are not wholly Windows-only. They contain branches guarded by `_WIN32`, and those branches use Windows-only APIs or implement behavior specific to Windows. Linux behavior is handled by other branches or platform files.

- `src/config.cpp` — Windows includes and configuration behavior; includes Windows shell/process operations such as `GetModuleFileNameW` and `ShellExecuteExW`.
- `src/confighttp.cpp` — exposes platform-dependent settings and has Windows-only configuration/UI handling.
- `src/display_device.cpp` — selects Windows display-device support from the display-device library and has Windows-specific display handling.
- `src/entry_handler.cpp` and `src/entry_handler.h` — Windows NVIDIA profile restore commands and checks Windows-specific NVIDIA/GameStream state.
- `src/globals.cpp` and `src/globals.h` — declare and create the Windows-only NVIDIA profile manager.
- `src/httpcommon.cpp` — Windows-specific HTTP/socket compatibility code in a guarded branch.
- `src/main.cpp` — Windows startup/shutdown behavior, NVIDIA profile changes, and virtual-display initialization/probing.
- `src/nvhttp.cpp` — Windows virtual-display handling tied to streaming/session requests.
- `src/process.cpp` and `src/process.h` — Windows process/session launching, virtual-display lifecycle and display/HDR changes; Linux has separate process/platform behavior in guarded paths.
- `src/rtsp.h` — includes Windows headers and Windows socket-related definitions only for Windows builds.
- `src/system_tray.cpp` — has platform-specific tray implementations and Windows shell/window handling; Linux uses AppIndicator/libnotify when enabled.
- `src/video.cpp` and `src/video.h` — Windows D3D11 hardware-device and texture paths, alongside Linux VAAPI/CUDA and other paths.
- `src/platform/common.h` — shared platform abstractions with Windows-specific includes/types controlled by compile-time platform checks.

## Windows-only helper tools

- `tools/sunshinesvc.cpp` — implements a Windows Service that launches the streaming host into a user session using Windows Service Control Manager, tokens, and process APIs.
- `tools/utils.cpp` — Windows-only helper utilities that include `windows.h`.
- `tools/CMakeLists.txt` — defines helper executables used by the Windows build; the Windows configuration adds this directory.

## Documentation of current limits

- `README.md` — line 17 states virtual display support is Windows-only and Linux support is planned. Other nearby sections describe SudoVDA and Windows display behavior. This is a statement about that feature, not proof that the entire Apollo project only runs on Windows.
