# ca2 Architecture & Repository Topology

Reference for the [github.com/ca2](https://github.com/ca2/) organization structure and the modular architecture of the ca2 framework.

## Repository Naming Conventions

The `ca2` GitHub organization hosts 230+ modular repositories organized by role and operating system:

| Pattern | Purpose | Examples |
| :--- | :--- | :--- |
| `<os>-<solution>` | Top-level superproject for a target OS and solution profile | `windows-main`, `windows-simple`, `windows-remoting`, `windows-creation`, `linux-simple`, `freebsd-main`, `macos-creation`, `haiku-simple` |
| `<solution>-source` | Cross-platform source supermodule aggregating `app*`, `audio*`, `console`, `game` | `main-source`, `simple-source`, `remoting-source` |
| `app` | Core framework repository (`acme`, `apex`, `aqua`, `aura`, `axis`, `berg`, `bred`, `core`, plugins) | `ca2/app` |
| `app-<suite>` | Application suites built on `ca2/app` | `app-simple`, `app-core`, `app-complex`, `app-graphics`, `app-graphics3d`, `app-multimedia`, `app-interface`, `app-veriwell`, `app-cidadedecuritiba` |
| `audio`, `audio-*` | Audio engine, synthesis, TTS, and user audio libraries | `audio`, `audio-system`, `audio-user`, `audio-synthesizing`, `audio-text_to_speech`, `audio-generation1` |
| `console`, `console-core`, `game`, `remoting` | Console apps, games, and remoting components | `console`, `game`, `remoting` |
| `<os>-operating_system` | OS integration supermodule | `windows-operating_system`, `linux-operating_system`, `macos-operating_system`, `freebsd-operating_system`, `netbsd-operating_system`, `sunos-operating_system`, `haiku-operating_system` |
| `operating_system-<os>` | OS-specific plugin & driver implementations | `operating_system-windows`, `operating_system-windows_common`, `operating_system-linux`, `operating_system-posix`, `operating_system-apple`, `operating_system-darwin`, `operating_system-macos`, `operating_system-ios`, `operating_system-android`, `operating_system-universal_windows`, `operating_system-netbsd`, `operating_system-sunos`, `operating_system-haiku` |
| `<os>-port`, `port-*` | Third-party dependency port wrappers and build profiles | `windows-port`, `windows-port-base`, `windows-port-graphics3d`, `windows-port-database`, `windows-port-external_build`, `linux-port`, `macos-port`, `port-common`, `port-audio`, `port-graphics`, `port-graphics3d`, `port-imaging` |
| `tool-<os>` / `<os>-tool` | Build, checkout, dependency, and environment scripts | `tool-windows`, `tool-linux`, `tool-macos`, `tool-netbsd`, `tool-sunos`, `tool-haiku`, `freebsd-tool` |
| `.github`, `documentation` | Organization setup guides and documentation | `ca2/.github` (`profile/windows2026Q3.md`, `ubuntu.md`, `macos.md`, `sunos.md`), `ca2/documentation` |

## Core Framework Layers (`source/app/`)

Each layer builds on the layers beneath it:

1. **`acme`**:
   - Core prototypes: strings, ranges, arrays, maps, geometry, colors, payloads.
   - `platform::system` (process-wide services/lifecycle), `platform::application` (executable/request handler), `platform::session`, `platform::node` (OS services).
   - `file` namespace: paths, streams, directories, virtual filesystem contexts.
   - `task` and parallelization: threads, tasks, synchronization primitives, queues.
   - Lightweight `user` / `windowing` / `nano` abstractions.
   - Doxygen homepage lives at `source/app/acme/mainpage.md`.
2. **`apex`**:
   - Networking abstractions, message queues, parallel/service architecture, and higher-level platform services.
3. **`aqua`**:
   - Audio and multimedia interfaces (decoding, playback, MIDI).
4. **`aura`**:
   - 2D/3D graphics, imaging, fonts/typography, windowing system integration, and base UI controls.
5. **`axis`**:
   - Database integration, cloud filesystem protocols (e.g., Dropbox/Google Drive), and extended UI/data services.
6. **`berg`**:
   - Desktop UI architecture: `::berg::application`, `::berg::session`, `::user::document`, `::user::single_document_template`, `main_frame`, `impact` (views), `tab_impact`, and visual experiences (`experience_*`).
7. **`bred`**:
   - Extended application and GPU/3D rendering layer.
8. **`core`**:
   - Full-featured desktop environment and high-level application components.

## Plugin & Subsystem Families

ca2 routes OS and third-party capabilities through pluggable modules loaded via factories:

- **2D Drawing (`draw2d_*`)**: `draw2d_gdiplus`, `draw2d_gdi` (Windows), Direct2D (Windows), Quartz2D (macOS/iOS), `draw2d_cairo` (Linux/BSD/cross-platform), `draw2d_gpu`, `draw2d_opengl`, `draw2d_vulkan`.
- **3D / GPU (`gpu_*`, `shader`)**: `gpu`, `gpu_opengl`, OpenGL/Vulkan/DirectX backends.
- **Imaging (`imaging_*`, `image_*`)**: `imaging_wic` (Windows), `imaging_freeimage`, `image_png`, `image_jpeg`.
- **Typography (`typeface_*`, `write_text_*`)**: `typeface_freetype`, `typeface_gdiplus`, `write_text_win32`.
- **Windowing & Native UI (`windowing_*`, `innate_ui_*`, `node_*`)**: `windowing_win32`, `acme_windowing_win32`, `innate_ui_win32`, `node_windows`, `operating_ambient_windows`, plus POSIX/X11/Wayland/AppKit/UIKit/Android counterparts.
- **UI Themes (`experience_*`)**: `experience_core`, `experience_tranquillum`, `experience_anthill`, `experience_dark`, `experience_nanoui`, `experience_nanogui`.
- **Audio & Multimedia (`audio_*`, `multimedia_*`, `music_midi_*`)**: `audio_mmsystem`, `audio_directsound`, `audio_xaudio7`, `audio_decode_wave`, `audio_decode_libmpg123`, `music_midi_mmsystem`.
- **Networking, Crypto, Compression & Storage**: `networking_bsd`, `crypto_openssl`, `compress_zlib`, `compress_bzip2`, `folder_zip`, `nano_archive_libarchive`, `nano_idn_libidn`, `regular_expression_pcre2`, `database_sqlite3`, `database_mysql`.
- **Nano / Subsystem (`nano_*`, `subsystem*`, `innate_subsystem*`)**: Minimal, low-dependency implementations for HTTP (`nano_http_winhttp`, `nano_http_wininet`, `nano_http_mbedtls_with_winsock`), graphics (`nano_graphics_gdi`, `nano_graphics_gdiplus`), speech (`nano_speech_sapi`), and subsystem bridges.
