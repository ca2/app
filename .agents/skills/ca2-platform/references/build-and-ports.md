# ca2 Build Systems, Environment Setup & Port Wrappers

Reference for setting up, building, and verifying ca2 applications and third-party port wrappers across platforms.

## Windows Setup & Build

### Prerequisites
1. **Git with symlinks enabled**: Install Git for Windows with "Enable Symbolic Links" checked, and run:
   ```bash
   git config --global core.symlinks true
   ```
2. **Windows Developer Mode**: Enable Developer Mode in Windows Settings so Git can create symlinks without elevation.
3. **System UTF-8 support**: ca2 C++ source uses Unicode identifiers (e.g., `ø`, `λ`). Enable Windows worldwide UTF-8 support (see `ca2/tool-windows/registry/utf8.reg`) and reboot if needed.
4. **Helper tools (`tool-windows`)**:
   ```bash
   mkdir -p "$HOME/code/operating_system"
   git clone https://github.com/ca2/tool-windows "$HOME/code/operating_system/tool" --recurse-submodules
   ```
   Add to `PATH`:
   - `%USERPROFILE%\code\operating_system\tool\bin`
   - `%USERPROFILE%\code\operating_system\tool\bin\x64` (or `arm64`)
5. **Storage directory (`storage-windows`)**: Lives at `%USERPROFILE%\code\operating_system\storage-windows` (populated automatically by `application_build_helper` or built locally via `build_port`).
6. **Visual Studio**: Install Desktop Development with C++.

### Cloning, Repairing Symlinks & Building
```bash
git clone --recurse-submodules https://github.com/ca2/windows-simple "$HOME/code/simple"
cd "$HOME/code/simple"
repair-git-symlinks   # if any symlinks checked out as text files
checkout              # sync submodules
```
- Open `solution-windows/<solution>.sln` (e.g., `simple.sln`, `main.sln`, `foundation.sln`, `core.sln`).
- Set a `shared_*` project (e.g., `shared_app_simple_drawing`) as Startup Project and build/run.

### Windows Port Wrapper Builds (`port/`)
Port builds compile third-party dependencies into `storage-windows` using Visual Studio MSBuild:

- **Command**: Run `build_port` from the checkout root (forwards to `application_build_helper --build-port`).
  - Infers `<os>-<name>` from `origin` (e.g., `github.com/ca2/windows-main` -> `solution-windows/main_port.sln`).
  - Use `--plan` to print selected solution, architecture, and MSBuild commands without executing.
  - Use `--architecture=x64|Win32|ARM64` to override the native host architecture.
  - Set `MSBUILD_EXE_PATH` to select a specific MSBuild; otherwise `vswhere` locates Visual Studio's MSBuild.
- **Configuration matrix**: Runs `Release`, `Debug`, `StaticRelease`, and `StaticDebug` sequentially in that order, using process-affinity `/m` with `CL_MPCount=1`.
- **Mandatory Port Wrapper Rules**:
  1. Keep build/output adaptation in first-party wrapper projects and shared `.props`/`.targets`, outside vendored upstream source trees.
  2. Import `operating_system/operating_system-windows/PortStorage.targets` **after** `Microsoft.Cpp.targets` in every first-party wrapper.
  3. Output routing:
     - DLLs and executables -> `storage-windows/<architecture>/<configuration>/third/binary`
     - Import and static libraries -> `storage-windows/<architecture>/<configuration>/third/library`
  4. Never copy SDK/port outputs into legacy application directories (such as `cmake-build-debug/output`).
  5. Preserve `StoragePortImportLibrary` isolated dependency-staging mode.
  6. Keep solution configuration mappings aligned with matching project configuration and architecture (never map `StaticDebug` or `StaticRelease` to shared `Release`).
  7. Audit changed wrapper output paths using the evaluation-only `ReportPortStorage` MSBuild target, and verify representative native DLL and static-library builds.

## Linux / Ubuntu Setup & Build

```bash
mkdir -p "$HOME/code/operating_system"
git clone https://github.com/ca2/tool-linux "$HOME/code/operating_system/tool"
cd "$HOME/code/operating_system/tool/bin" && ./patch_shell
# Reopen shell to pick up PATH updates, then:
install_deps

git clone --recurse-submodules https://github.com/ca2/linux-simple "$HOME/code/simple"
cd "$HOME/code/simple"
checkout
prepare_applications

mkdir -p cmake-build-debug && cd cmake-build-debug
cmake -S .. -B . -G Ninja
ninja -j 6 _app_simple_drawing
./output/_app_simple_drawing
```

## macOS Setup & Build

```bash
mkdir -p "$HOME/code/operating_system"
git clone https://github.com/ca2/tool-macos "$HOME/code/operating_system/tool"
cd "$HOME/code/operating_system/tool/bin" && ./patch_shell
# Reopen shell, then:
git clone --recurse-submodules https://github.com/ca2/macos-simple "$HOME/code/simple"
cd "$HOME/code/simple"
checkout
prepare_applications
open "$HOME/code/simple/simple.xcworkspace"
```

## CMake Target Conventions

Each ca2 module typically defines two targets in its `CMakeLists.txt`:
- `${PROJECT_NAME}` (`SHARED` library) — dynamically linked, uses `.def` file on Windows and `-Wl,-z,defs` on POSIX.
- `static_${PROJECT_NAME}` (`STATIC` library) — compiles with `target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)`.
- Both targets set `target_precompile_headers(... PRIVATE platform.h)`.
- Feature flags in `source/app/CMakeLists.txt` gate optional subsystems: `DESKTOP_AMBIENT`, `ENABLE_SUBSYSTEM`, `INCLUDE_DRAW2D_CAIRO`, `INCLUDE_IMAGING_FREEIMAGE`, `INCLUDE_OPENGL`, `INCLUDE_DIRECTX11`, `INCLUDE_DIRECT2D`, `INCLUDE_VULKAN`.
