# `ace` (`static_ace`)

`ace` is the minimal, zero-stack bootstrap library for ca2 utilities that run **before** the full `acme` / `apex` / `aura` stack is installed or available (for example, `_install_store`).

## Design Goals

- **Tiny & dead-code-strippable**: Built as `static_ace` with `-ffunction-sections -fdata-sections` (and `/Gy /Gw` on MSVC), `-fno-exceptions`, `-fno-rtti`, and `<cstdio>` instead of `<iostream>` so linkers (`--gc-sections` / `-dead_strip` / `/OPT:REF`) strip every unused symbol.
- **Minimal dependencies**: Depends only on the C++ standard library and standard OS facilities/CLI tools. Zero dependency on `acme`, `apex`, `nano_*`, libcurl, or libarchive.
- **Clear OS separation**:
  - `ace.h` — cross-platform bootstrap API (`namespace ace`) and `ACE_LAUNCH_APP(root, name)` syntax sugar.
  - `ace.cpp` — OS-independent bootstrap workflow (URL construction, directory layout, download -> extract -> `chmod +x` -> detached launch, CLI option parsing) and generic fallback implementations.
  - `<os>.cpp` (starting with `openbsd.cpp`) — OS-specific implementations for platform identity, package installation guidance, downloading, extracting, and detached process launch.

## Quick Usage

A complete, OS-independent bootstrap launcher only needs:

```cpp
#include "ace/ace.h"

ACE_LAUNCH_APP("app-core", "store")
```

Or explicitly:

```cpp
#include "ace/ace.h"

int main(int argc, char ** argv)
{
   return ::ace::app("app-core", "store").launch(argc, argv);
}
```

Supported CLI flags:
- `--install-only` / `--only-install`: Download and extract the application without launching it.
- `--trace-level=<level>`: Forwarded to the launched application executable.

## Default Layout & URL Convention

For `app_root = "app-core"` and `app_name = "store"` on OpenBSD `x64`:

- **Download URL**: `https://openbsd.ca2.site/x64/app-core/store.zip` (or `arm64`)
- **Install folder**: `~/application/app-core/store/`
- **Binary folder**: `~/application/app-core/store/binary/`
- **Executable**: `~/application/app-core/store/binary/_app_core_store`
- **Launch logs**: `~/application/app-core/store/log/<YYYY-MM-DD_HH-MM-SS>.txt`

## OpenBSD Backend (`openbsd.cpp`)

- **Downloader**: Uses `curl` or `wget` when present. If neither is installed, guides the user inline to install `curl` via `pkg_add` (`pkg_add`, `doas pkg_add`, or `su root -c "pkg_add ..."`) and continues downloading; falls back to OpenBSD base `/usr/bin/ftp` if the user skips installing `curl`.
- **Extractor**: Checks for `unzip`. If missing, guides the user inline to install `unzip` via `pkg_add` and then extracts the archive to `~/application/<root>/<name>/binary/`.
- **Process launch**: Marks the binary executable (`chmod`) and starts it detached (`fork` + `setsid` + `execv`) with stdout/stderr logged under `~/application/<root>/<name>/log/`.

## Adding Another OS Backend

1. Create `source/app/ace/<os>.cpp` implementing the OS backend functions declared in `ace.h` (`os_id`, `architecture`, `home_directory`, `create_directories`, `file_exists`, `file_size`, `set_executable`, `command_exists`, `run_command`, `ensure_package`, `download_file`, `extract_zip`, `launch_detached`).
2. Select `<os>.cpp` in `source/app/ace/CMakeLists.txt` for that platform (when no dedicated backend is selected, `ace.cpp` provides generic POSIX/Windows fallback implementations).
