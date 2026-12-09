---
name: ca2-platform
description: >-
  Comprehensive guide to developing, building, and maintaining C++ applications,
  libraries, and third-party ports on the ca2 multi-platform framework
  (https://github.com/ca2/). Use this skill when working in any ca2 workspace
  (e.g., windows-main, linux-simple, app, operating_system-*, *-port), adding or
  modifying ca2 modules, running MSBuild/CMake/port builds, or troubleshooting
  ca2 environment issues such as Git symlinks or UTF-8 compilation.
---

# ca2 Platform Skill

**ca2** ([github.com/ca2](https://github.com/ca2/), [ca2.site](https://ca2.site/)) is a modular, multi-operating-system C++ platform, frameworkand library suite targeting Windows, Linux, macOS, FreeBSD, NetBSD, SunOS, Haiku, Android, iOS, and UWP from a single C++ source tree.

Use this skill to orient quickly in any ca2 checkout, follow ca2 C++ and build conventions, and avoid common pitfalls.

## 1. Layered Architecture

ca2 is organized as a stack of progressively higher-level C++ libraries inside `source/app/`:

1. **`acme`** — Foundational layer: core types, strings, containers, geometry, memory/ownership, filesystem, tasks/parallelization, `platform::system`, `platform::application`, `platform::node`, and lightweight user/windowing primitives.
2. **`apex`** — Networking, message queues, inter-process/service infrastructure, and higher-level platform services.
3. **`aqua`** — Audio, multimedia, and media playback abstractions.
4. **`aura`** — 2D/3D graphics (`draw2d_*`, `gpu_*`), imaging (`imaging_*`), typography (`typeface_*`), windowing (`windowing_*`), and core UI.
5. **`axis`** — Database, cloud filesystem integrations, and extended UI/data components.
6. **`berg`** — Desktop user-interface framework (documents, frames, impacts/views, tabs, experiences/themes).
7. **`bred`** — Extended application/GPU/3D integration layer above `berg`.
8. **`core`** — Full desktop application shell and high-level components.

Platform-specific implementations and plugins live in `operating_system/operating_system-<os>/` (e.g., `draw2d_gdiplus`, `windowing_win32`, `node_windows`, `audio_mmsystem`) and third-party dependency wrappers live in `port/`.

For the full repository topology and plugin families, see [references/architecture-and-repos.md](./references/architecture-and-repos.md).

## 2. Workspace Layout

A typical ca2 checkout (such as `ca2/windows-main`, `ca2/windows-simple`, `ca2/linux-simple`, `ca2/macos-simple`) is a Git superproject with submodules:

```text
<checkout>/                       # e.g. github.com/ca2/<os>-<name>
├── source/                       # <name>-source supermodule (app, app-simple, app-core, console, game, audio, ...)
├── operating_system/             # <os>-operating_system (operating_system-<os>, operating_system-<os>_common, props/targets)
├── port/                         # <os>-port (third-party library wrappers, AGENTS.md, README-build-port.txt)
├── solution-windows/             # Visual Studio solutions (main.sln, simple.sln, main_port.sln, ...)
├── tool/                         # Checkout-local helper scripts
└── CMakeLists.txt                # Root CMake entry point
```

Companion machine-level directories typically live under `$HOME/code/operating_system/`:
- `tool/` — Cloned from `ca2/tool-windows`, `ca2/tool-linux`, `ca2/tool-macos`, etc. (`checkout`, `prepare_applications`, `repair-git-symlinks`, `build_port`, `application_build_helper`).
- `storage-<os>/` — Prebuilt or locally built third-party binaries and import/static libraries (`storage-windows/<arch>/<config>/third/{binary,library}`).

## 3. Core Workflows

### Updating and Preparing a Checkout
1. Ensure Git symlinks are enabled (`git config --global core.symlinks true`, and Windows Developer Mode is enabled).
2. If symlinks appear as plain text files containing paths, run `repair-git-symlinks` from the checkout root.
3. Run `checkout` from the checkout root to sync submodules.
4. On Linux/macOS/BSD, run `prepare_applications` before configuring CMake/Xcode.

### Building Applications & Libraries
- **Windows (Visual Studio / MSBuild):** Open `solution-windows/<solution>.sln` (e.g., `main.sln`, `simple.sln`), set a `shared_*` application project as Startup Project, or invoke MSBuild from Visual Studio (`vswhere`). Ensure Windows UTF-8 locale support is enabled because ca2 source uses Unicode identifiers (e.g., `ø`, `λ`).
- **Linux / BSD / Unix (CMake + Ninja):**
  ```bash
  mkdir -p cmake-build-debug && cd cmake-build-debug
  cmake -S .. -B . -G Ninja
  ninja -j 6 _app_simple_drawing
  ./output/_app_simple_drawing
  ```
- **Third-Party Ports (Windows):** Run `build_port` (forwards to `application_build_helper --build-port`) to build `solution-windows/<name>_port.sln` across `Release`, `Debug`, `StaticRelease`, and `StaticDebug`. Use `--plan` to inspect commands before running and `--architecture=<x64|Win32|ARM64>` to override host architecture.

For detailed platform setup, CMake flags, and port wrapper rules (`PortStorage.targets`, `StoragePortImportLibrary`, `ReportPortStorage`), see [references/build-and-ports.md](./references/build-and-ports.md).

### Writing & Modifying ca2 C++ Code
- Include `"platform.h"` as the first include in every `.cpp` file (it is the precompiled header).
- Expose module types through `_.h` and export macros (`CLASS_DECL_<MODULE>`).
- Register instantiable classes with `factory()->add_factory_item<T>()` (or `<Impl, Interface>()`), and declare applications with `__DECLARE_APPLICATION_RELEASE_TIME()`, `__IMPLEMENT_APPLICATION_RELEASE_TIME(...)`, and `IMPLEMENT_APPLICATION_FACTORY(...)`.
- Preserve static-build compatibility (`static_<target>` targets define `CUBE`).
- Keep third-party port build adaptations in first-party wrapper projects and shared `.props`/`.targets` files — never modify vendored upstream source trees unnecessarily.

For detailed C++ idioms, naming conventions, and target templates, see [references/cpp-conventions.md](./references/cpp-conventions.md).

## 4. Verification Checklist

Before finishing a change in a ca2 repository:
- **Code changes:** Confirm both shared and (when applicable) `CUBE` static targets compile cleanly with no missing `CLASS_DECL_*` exports or broken PCH includes.
- **Port wrapper changes:** Audit output paths with the `ReportPortStorage` MSBuild target, verify outputs land in `storage-windows/<arch>/<config>/third/{binary,library}`, and confirm no outputs are copied into legacy application folders (e.g., `cmake-build-debug/output`).
- **Workspace hygiene:** Check `git status` across the superproject and modified submodules so no unintended generated files (`deployment.rc`, `_matter.zip`, `_packages.txt`) or broken symlinks are committed.
