# External-Build Ports (`external_build.txt`)

## Overview

Submodules under the `cpp-port` organization that contain an `external_build.txt` marker file at their repository root (for example, `port/graphics3d/ktx` and `port/graphics3d/assimp`) are **external-build formula projects**.

Instead of embedding upstream source trees as nested Git submodules, these repositories contain only build formulas and metadata, following the same model as the `ffmpeg` and `openssl` projects under `port/common` and `port/multimedia`.

## Consumer vs. Builder Mode

Projects declare required port packages in `_port.txt`, one path such as
`base/unac` per line (relative to `port/`). Blank lines and `#` comments are
ignored. The active `prepare_port_libraries` path processes this file during
`--defer-prepare-folder`; the obsolete `prepare_third_libraries` call stays
disabled. Existing `formula:library` selectors, such as `openssl:crypto`, are
also supported in the same file.

For a missing package, preparation invokes the same provisioning implementation
as `--install port/base/unac`, or `--build port/base/unac` when the sibling
`operating_system/build_storage_windows.txt` marker exists. A build can use an
external-build formula or a legacy `<package>.vcxproj`. A package without a
supported build project fails preparation with its package name and exit status
1. Provisioned DLLs are copied into the consuming build's runtime directory;
formula outputs in `binary`/`library` and legacy outputs in
`third/binary`/`third/library` are both recognized.

Behavior for `cpp-port` submodules containing `external_build.txt` is controlled by the presence of `build_storage_<operating_system>.txt` in `<project_root>/../operating_system`:

- **Prebuilt / Consumer mode** (`build_storage_<operating_system>.txt` is **not** present):
  - Prebuilt SDK outputs for the port are downloaded and merged into `<project_root>/../operating_system/storage-<operating_system>`.
- **Local Build / Builder mode** (`build_storage_<operating_system>.txt` **is** present in `<project_root>/../operating_system`):
  - The `external_build.txt` project is instructed to build locally: it downloads and verifies the pinned upstream source archive, compiles it for the target toolchain/architecture/configuration, and stages its outputs into `storage-<operating_system>` following the standalone formula layout.

## Formula Repository Layout

A `cpp-port` project marked with `external_build.txt` contains only build recipes, pinned upstream versions/checksums, and platform metadata — matching the layout of `port/multimedia/ffmpeg` and `port/common/openssl`:

```text
<port>/
  external_build.txt          # Marker identifying an external-build formula project
  CMakeLists.txt              # Standalone CMake entry point (<formula>_build target & imported targets)
  CMakePresets.json           # Toolchain / architecture / configuration presets
  configure.cmake             # Upstream configure/build arguments (as needed)
  port.cmake                  # Component/target wiring for consumers (as needed)
  dependencies/<os>/<arch>.html  # Host build dependency documentation
  README.md                   # Formula usage and profiles
```

## Source and Build Workspace Layout

When building locally, upstream downloads, extracted sources, and generated build directories are kept outside the formula repository under `<project_root>/../operating_system/external_build` (shared by sibling project checkouts):

```text
<project_root>/../operating_system/external_build/
  .downloads/<formula>/       # Checksum-verified upstream archives
  <formula>/                  # Permanent verified upstream source tree (preserves PDB source paths)
  .build/<formula>/<toolchain>/<architecture>/<configuration>/
                              # Out-of-tree generated build files
```

## Staged Storage Output Layout

Whether obtained by downloading prebuilt artifacts or by building the formula locally, outputs are merged into `<project_root>/../operating_system/storage-<operating_system>` using the standard per-architecture, per-configuration layout:

```text
<project_root>/../operating_system/storage-<operating_system>/<architecture>/<configuration>/
  include/                    # Public headers (merged SDK include tree)
  library/                    # Import and/or static libraries
  binary/                     # Runtime shared libraries / DLLs (plus matching PDBs for Debug builds)
```

## Grouped SDK packages

SDK formulas are standalone repositories: `cpp-port/openssl` and
`cpp-port/cefclient` are submodules of `ca2/port-common`; `cpp-port/ffmpeg`
is a submodule of `cpp-port/port-multimedia`. The latter is the `multimedia`
submodule of `ca2/windows-port`. There is no `external_build` submodule.

Projects declare the complete package path relative to `port/`:

```text
externalize_build common/openssl
externalize_build multimedia/ffmpeg
externalize_build common/cefclient
```

Only list packages the project needs. Repeated component selectors from the
old layout collapse into one package declaration. Installed package manifests
identify ABI-named component DLLs and runtime subdirectories. On local builds,
`externalize_build` entries require `external_build.txt` in the package.
The old `formula:component` spelling remains readable during migration, but
new manifests use explicit package paths. `--build-external --list` discovers
marked formulas under `port/common` and `port/multimedia`.
