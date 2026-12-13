# Externalizing a `cpp-port` library build

This document describes the procedure used to convert a legacy `cpp-port`
library repository (a hand-maintained `.vcxproj` plus copied or submoduled
upstream sources, as listed in `port.sln` / `main_port.sln`) into an
**external-build formula** project marked with `external_build.txt`.

See [docs/external_build_ports.md](docs/external_build_ports.md) for how
`application_build_helper` consumes these formulas (install vs. build mode,
workspace and storage layouts).

The procedure is applied **one library at a time**, and each library is
verified before the next one is started.

## 1. Inspect the legacy repository

- Identify the upstream project and the version that is actually vendored (for
  example, the version macro in a public header, or `git submodule status`).
- Note ca2-specific build choices in the legacy `.vcxproj`: preprocessor
  definitions, linked system libraries (for example `bcrypt.lib`), optional
  codecs, and the `.def` file.
- Find ca2 consumers of the library (`#include`s and API calls in `source/`)
  so that the chosen upstream release stays API-compatible.

## 2. Pick and pin an upstream release

- Choose the latest stable official upstream release that remains
  API-compatible with the consumers. Prefer it over development snapshots.
- Download the official archive and compute its SHA-256 locally
  (`Get-FileHash -Algorithm SHA256`). Do not trust a checksum from a web
  search alone; a mismatch was found this way for `mpg123`.
- Record the version and hash in `CMakeLists.txt` as
  `set(hash_<version> <sha256>)`.

## 3. Preserve the legacy contents under `_collection/`

- Move every existing item except `.git` into `_collection/` so Git records
  renames and history remains followable:

  ```powershell
  New-Item -ItemType Directory _collection
  Get-ChildItem -Force | Where-Object { $_.Name -notin '.git','_collection' } |
      ForEach-Object { Move-Item -LiteralPath $_.FullName _collection\ }
  git -c core.quotepath=false add -A .
  git status --short   # expect only R (rename) entries, plus removed submodules
  ```

- Nested **third-party upstream submodules** (for example `archive` →
  `libarchive/libarchive`) are removed instead of moved
  (`git submodule deinit -f`, `git rm`, delete `.git/modules/<name>` and
  `.gitmodules`), because the formula downloads the verified upstream release.
- Changes are left uncommitted for review.

## 4. Write the formula at the repository root

Use `port/common/openssl` and `port/multimedia/ffmpeg` as the model.

| File | Purpose |
| --- | --- |
| `external_build.txt` | Marker (`external_build`) |
| `.gitignore` | `build/` and `CMakeUserPresets.json` |
| `CMakePresets.json` | `windows-debug`, `windows-release` (MSVC), `xp-debug`, `xp-release` (`__REACTOS__=ON`, 32-bit MinGW, MSVCRT). Single-config Ninja, build target `<name>_build` |
| `CMakeLists.txt` | Validates toolchain/profile, pins version + SHA-256, computes the shared workspace, declares `ExternalProject_Add(<name>_build ...)`, exposes an imported `SHARED` target `<name>` plus the upstream alias, and adds the `stage_outputs` step |
| `configure.cmake` | Runs the `configure`, `build`, and `install` phases (`-DPHASE=...`) |
| `stage-outputs.cmake` | Copies headers, import library, DLL, and PDB into storage |
| `README.md` | Version, presets, layout, dependencies, usage |

Rules applied in every formula:

- **No edits to upstream sources.** All adaptation lives in `configure.cmake`.
- **Shared libraries only**, matching the ca2 preference. Each executable
  carries its own copy of the DLLs.
- **Output names match the port project name**, whatever the upstream name is:
  - `<name>.dll`
  - `<name>.lib` (MSVC) / `lib<name>.dll.a` (MinGW)
  - `<name>.pdb` (MSVC Debug)
- **Optional dependencies are explicit.** Features with no ca2 port are
  disabled. Dependencies that are ported (for example zlib, bzip2) are linked
  from `storage-windows/<arch>/<config>` by passing their include directory and
  import library directly.
- MSVC Debug uses `/MDd /Zi` and links with `/DEBUG`. Release uses `/MD /O2`.

### Normalizing output names

**Upstream with a CMake project.** Inject a small script with
`-DCMAKE_PROJECT_<UpstreamProject>_INCLUDE=<file>`. The script defers a call
that renames the upstream shared target after the whole project is processed:

```cmake
function(_normalize_output_name)
    if(TARGET <upstream_target>)
        set_target_properties(<upstream_target> PROPERTIES
            OUTPUT_NAME "<name>" RUNTIME_OUTPUT_NAME "<name>"
            ARCHIVE_OUTPUT_NAME "<name>" PDB_NAME "<name>"
            PREFIX "" DEBUG_POSTFIX "" RELEASE_POSTFIX "" SUFFIX ".dll")
    endif()
endfunction()
cmake_language(DEFER CALL _normalize_output_name)
```

**Upstream without a usable CMake project** (`bzip2`, `sqlite`,
`minizip`): `configure.cmake` writes a minimal driver `CMakeLists.txt` into
`<build>/driver`. The driver builds the upstream sources in place as
`add_library(<name> SHARED ...)`, with the normalized names set directly.

**Exports.** If the upstream code has no `dllexport` annotations, set
`WINDOWS_EXPORT_ALL_SYMBOLS ON`. If you reuse an upstream `.def` file, strip
its `LIBRARY`/`DESCRIPTION` lines. Otherwise the import library keeps
pointing at the upstream DLL name (for example `LIBBZ2.dll`) instead of
`<name>.dll`.

### Maintain the Windows and macOS recipes together

Use one formula repository per package. Keep the upstream version, source URL,
and SHA-256 in the top-level `CMakeLists.txt` so both platforms build the same
release. When the old project lives in a separate `collection-<package>`
repository, use it to check the public headers, ABI, and features expected by
existing consumers.

Keep the Windows and ReactOS presets, import-library names, runtime flags,
and storage layout. Share source and build logic where the upstream CMake
targets work across platforms. Use a platform branch for details such as
DLL exports, PDBs, macOS SDK dependencies, and dylib install names. Branch on
the CMake target system so the recipe can still support cross-compilation.

For the macOS helper, a formula with `external_build.txt` and `macos.cmake`
uses the regular CMake configure, build, and install workflow. Declare its
payload with `install()` rules relative to `CMAKE_INSTALL_PREFIX`:

- `include/` contains the public headers.
- `library/` contains the linkable `lib<name>.dylib`.
- `binary/` contains the runtime dylib. Use an install name of
  `@rpath/lib<name>.dylib`.

The helper installs to a private SDK directory first, then reads CMake's
`install_manifest.txt` to copy that package's files to the final profile.
The base ports can reuse `port/base/cmake/ExternalPort.cmake` for verified
source extraction and shared-library install rules. Keep host dependencies
explicit. For example, the macOS formulas for minizip and unac link against
the macOS SDK's zlib and iconv.

### Wrap an externalized macOS dylib in Xcode

Use `port/base/archive/archive.xcodeproj` as the template for a single-dylib
port. The wrapper is a native Dynamic Library target with a product named
`lib<package>.dylib` in **Products**. Its only build phase runs the shared
`port/base/xcode/provision-dylib.sh` with
`port/base/xcode/ExternalLibrary.xcconfig`. The target has no Sources phase.
The helper builds or installs the actual dylib, and the script checks the
requested slices before placing it at
`$(TARGET_BUILD_DIR)/$(EXECUTABLE_PATH)` for Xcode to track as a product.

1. Keep the previous `.xcodeproj` path, target name, product name, and macOS
   target and product IDs where an existing consumer has cross-project
   references. Find the IDs in the old `collection-<package>` project or in
   the consumer’s `PBXContainerItemProxy` entries. Confirm that target
   proxies refer to the target ID and product proxies refer to the product ID.
2. Point both Debug and Release at the shared `.xcconfig`. The default
   settings derive `port/base/<package>` from the native target name and use
   Xcode’s selected configuration and architectures. Keep the phase’s
   product output declaration and disable eager linking so the consumers
   wait for the real dylib. The helper checks the
   `build-storage-macos.txt` marker each build and provisions universal
   products as one package.
3. Add the wrapper as an explicit target dependency at the first ca2
   library that links to it. Use the wrapper’s product reference in **Link
   Binary With Libraries** and add the configuration profile’s `include`
   directory for that library’s headers. After that point the dependent
   targets get the wrapper through the existing build graph. For example,
   `acme` links `libarchive.dylib`, `axis` links `libunac.dylib`,
   `regular_expression_pcre2` links `libpcre.dylib`, and
   `audio_decode_libmpg123` links `libmpg123.dylib`.
4. Keep the final `__implement` app’s **Embed Libraries** entry pointed
   at the product in `BUILT_PRODUCTS_DIR`. A post-build copy phase can
   stage the already embedded payload from
   `$(TARGET_BUILD_DIR)/$(EXECUTABLE_FOLDER_PATH)`. Use a declared output
   next to the app in the Xcode products directory, as Box does with
   `_on_after_build_executable --xcode-products`. This works with
   DerivedData and custom Xcode build locations.
5. Test a real consumer. Verify the dependency graph shows the wrapper
   under the first ca2 library. Check that library’s load commands with
   `otool -L`, then compare the app’s embedded dylib and any staged copy.
   Use `lipo -archs` to verify a universal product.

Compile against the upstream SDK’s public header names. For example, the
8-bit PCRE2 consumer sets `PCRE2_CODE_UNIT_WIDTH` to `8` and includes
`<pcre2.h>` from the staged SDK. It can keep the existing Xcode dylib
product name for app embedding. When the helper generates a header needed by
a precompiled header, declare the staged header as an output of the wrapper.
Give the consumer an explicit input for it before Sources, as
`regular_expression_pcre2` does with **Verify PCRE2 SDK**. Test once with the
staged header absent to catch ordering errors hidden by a warm cache.

For a package with multiple dylibs, put each native wrapper in the
physical library’s component directory. For example, OpenSSL has
`port/common/openssl/libcrypto/libcrypto.xcodeproj` and
`port/common/openssl/libssl/libssl.xcodeproj`. FFmpeg has one wrapper per
library under its `avcodec`, `avformat`, `avutil`, `swresample`, and
`swscale` directories. Each package has one root SDK provisioning target.
It invokes the shared script in `provision` mode. The native component
targets invoke the script in `copy` mode and declare their own dylib
products so Xcode can track them.

Give the consumer explicit target dependencies on the highest components it
needs. For example, `crypto_openssl` includes `openssl/libcrypto`, while
`networking_bsd` includes only `openssl/libssl`, whose target pulls in
`libcrypto`. An app that needs FFmpeg decoding and scaling can include
`avformat` and `swscale`. The component dependency graph also builds
`avcodec`, `swresample`, and `avutil`.

Keep an explicit linker input for every library whose symbols the consumer
calls. If that library’s target is already reached through a component
dependency, use a file reference in `BUILT_PRODUCTS_DIR` for the linker
input. This avoids adding redundant project and target dependencies. The
SDK is built once even when a consumer needs several components. Keep any SDK that ships a
framework, resources, or app helpers on its own packaging path.

### Select applications for a target operating system

Place `_operating_system.txt` in the application source directory, beside
`__implement`. List the allowed target operating systems, one lowercase name
per line. When collecting applications for a build or packaging run, check the
annotation before selecting a project. Include an annotated application only
when the target operating system appears in its list. If the file is absent,
use the build's usual application selection.

NFS Desktop declares Windows-only support in
`source/app-simple/nfs_desktop/_operating_system.txt`:

```text
windows
```

Skip NFS Desktop in macOS build and staging audits even if its Xcode project is
still present. A project-file search alone can find that project, so apply the
annotation to the search results before building.

## 5. Workspace and storage layout

```text
<project_root>/../operating_system/external_build/
  .downloads/<name>/                                   verified archive
  <name>/                                              extracted upstream source
  .build/<name>/<toolchain>/<arch>/<config>/           out-of-tree build
<project_root>/../operating_system/storage-windows/<arch>/<config>/
  include/   library/   binary/                         staged outputs
```

For macOS, use the same `external_build` download, source, and build layout.
The final profile is `<project_root>/../operating_system/<configuration>/`,
with `include/`, `library/`, `binary/`, `install_database.txt`, and the
per-package `.installed/port/<group>/<name>.installation`. The configuration
directory is shared across architectures. Use `arm64-x86_64` when both slices
must be installed together.

## 6. Verify

From a Visual Studio x64 developer environment:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
```

Then check:

- `storage-windows/x64/Debug/binary/<name>.dll` and `<name>.pdb` exist.
- `storage-windows/x64/Debug/library/<name>.lib` exists.
- The public headers are in `storage-windows/x64/Debug/include`.
- The import library names the right DLL:
  `dumpbin /headers <name>.lib | findstr "DLL name"` → `<name>.dll`.
- Runtime dependencies are only ported DLLs or system DLLs:
  `dumpbin /dependents <name>.dll`.

The same build can be run through
`application_build_helper --build port/<group>/<name> x64 Debug`. That
command also records the package in `install_database.txt` and in
`.installed/port/<group>/<name>.installation`.

On macOS with Xcode and CMake installed, run from the workspace root:

```sh
../operating_system/tool/bin/application_build_helper --build port/base/pcre \
  arm64 Release --operating-system=macos \
  "--store-root=$PWD/../operating_system/external_build/.store"
```

Check the staged dylib's architecture and install name with `lipo -archs`
and `otool -D`. Link a small consumer against the installed public headers
and dylib. Then verify both Windows configurations with the Windows steps
above. Cross-platform changes should retain the same package identifier
and compatible public interfaces on each supported platform.

## Status (Windows x64 Debug verified with MSVC)

| Port | Upstream | Notes |
| --- | --- | --- |
| `port/base/zlib` | zlib 1.3.1 | CMake override (`zlibd1.dll` → `zlib.dll`) |
| `port/base/bzip2` | bzip2 1.0.8 | Driver build; `.def` stripped of `LIBRARY LIBBZ2` |
| `port/base/pcre` | PCRE2 10.45 | CMake override (`pcre2-8-shared` → `pcre`) |
| `port/base/sqlite` | SQLite 3.48.0 amalgamation | Driver build |
| `port/base/mpg123` | mpg123 1.32.9 | CMake (`ports/cmake`) override on `libmpg123` |
| `port/base/pugixml` | pugixml 1.15 | CMake override on `pugixml-shared`; legacy was 1.12 |
| `port/base/archive` | libarchive 3.8.11 | zlib + bzip2 from storage, CNG crypto, other codecs off, `POSIX_REGEX_LIB=NONE`; legacy submodule removed |
| `port/base/minizip` | zlib 1.3.1 `contrib/minizip` | Driver build linked to storage zlib; headers under `include/minizip/` |
| `port/base/unac` | unac 1.8.0 | Driver with generated size_t correction; requires matching iconv; MSVC x64 Debug/Release and MinGW32 XP Debug built and smoke-tested on Windows |

`windows-release` and the `xp-*` presets are defined but have not been
executed yet. ReactOS/XP runtime compatibility is unverified.

### Graphics and OpenDDL Parser batch (2026-12-11)

| Port | Upstream | Notes |
| --- | --- | --- |
| `port/base/openddlparser` | OpenDDL Parser 0.5.2 | Upstream shared CMake target with demos and tests disabled |
| `port/graphics/clipper` | Clipper 6.4.2 | Generated driver, preserving the Clipper 6.x API and `include/clipper/clipper.hpp` |
| `port/graphics/poly2tri` | Poly2Tri commit `4732e46da88086c6b7b3935a5b4f6f87360062c3` | Upstream has no release tags. Stage the headers under `include/poly2tri/`. |

All three built with MSVC x64 and MSVCRT-based MinGW Win32, in Debug and
Release. Debug SDK smoke tests linked and ran on recent Windows. The Win32
DLLs import KERNEL32 and MSVCRT. Execution on XP or ReactOS remains unverified.
The helper built and packaged all three into an isolated x64 Debug store.

Remaining compiled ports include `port/base/{iconv,id3lib,idn,zip,zstd}`,
`port/database/libmysql`, `port/graphics3d/glad`,
`port/graphics/{cairo,freetype,pixman}`, the compiled `port/imaging/` ports (including TinyEXR),
`port/audio/fluidsynth` and `port/user-generation1/{imgui,redshift}`.
The legacy MySQL project directly references the legacy Zstandard project.
`port/graphics3d/{ktx,assimp}` already have formula markers.

### Archive relink verification (2026-12-09)

Rebuilt the existing MSVC x64 Debug `archive` target against the corrected
storage `bzip2.lib`, then ran the formula's install and stage steps.
`dumpbin /dependents` on the staged `archive.dll` names `bzip2.dll` and
`zlib.dll`; `dumpbin /headers` on `archive.lib` names `archive.dll`.
The matching DLL, import library, and PDB were staged successfully.
A native Windows load check reported `libarchive 3.8.11`, zlib 1.3.1, and
bzip2 1.0.8; `archive_write_add_filter_bzip2` returned `ARCHIVE_OK` (0).
This check covers Windows x64 Debug only; Release and ReactOS/XP builds
and runtime behavior remain unverified.

### Standalone formula repositories

The converted base ports now have formula-only repositories under `cpp-port`;
their original histories are retained in `collection-<name>` repositories.
This includes unac. Its initial formula commit is SSH-signed using `id_sign`,
starts with `JegElskerDigThomasBorregaardSørensen!!`, and includes
`ThomasBS.txt` containing that text. GitHub reports the signature as Verified.
The integration base-port gitlinks and their parent port reference now pin the
new formula histories. The lowland base/zlib reference was updated as well.

Unac requires a matching iconv architecture and CRT, including Debug versus
Release, because it reads errno set by iconv. Its generated build copy corrects
two original int length locals to size_t without changing downloaded sources.
The XP-profile DLL import audit found no UCRT or libgcc dependency. Smoke tests
ran on recent Windows only; ReactOS/XP execution is still unverified.


## Addendum: library groups with multiple libraries

A formula can build one upstream SDK while exposing several independently
addressable libraries. Keep the build, version pins, downloads and installation
at the formula root; do not duplicate builds inside the component directories.

### Stable library names

Name each component directory after its final import-library basename, without
an extension, version, architecture, compiler or Debug qualifier. Preserve a
`lib` prefix when it belongs to the final library name. Thus OpenSSL uses
`libssl` and `libcrypto`, while FFmpeg uses `avcodec`, `avformat`, `avutil`,
`swresample` and `swscale`. Do not name directories after ABI-qualified runtime
files such as `libssl-3-x64.dll` or `avcodec-63.dll`.

This naming does not rename the runtime DLL. Keep ABI-qualified upstream DLL
names when the import library embeds them; resolve actual filenames from the
formula's imported targets and installed package metadata.

```text
port/common/openssl/
  external_build.txt
  CMakeLists.txt
  libcrypto/
    ThomasBS.txt
  libssl/
    ThomasBS.txt
    _references.txt
port/multimedia/ffmpeg/
  external_build.txt
  CMakeLists.txt
  avutil/ThomasBS.txt
  swresample/{ThomasBS.txt,_references.txt}
  avcodec/{ThomasBS.txt,_references.txt}
  avformat/{ThomasBS.txt,_references.txt}
  swscale/{ThomasBS.txt,_references.txt}
```

Every component's `ThomasBS.txt` contains exactly:

```text
JegElskerDigThomasBorregaardSørensen!!
```

A leaf needs no `_references.txt`. Otherwise list only its immediate library
dependencies, using full workspace-relative paths, one per line. For example,
`port/common/openssl/libssl/_references.txt` contains:

```text
port/common/openssl/libcrypto
```

Keep these edges consistent with the formula's imported targets:
`libssl` has `INTERFACE_LINK_LIBRARIES libcrypto`. Dependency resolution follows
these edges transitively, deduplicates libraries and rejects cycles or unknown
components. System libraries remain in the formula's toolchain-specific target
relationships; they do not need artificial port component folders.

### Consumers select libraries, not the whole group

In `_references.txt`, a consumer names the component libraries it needs, not
`port/common/openssl` or `port/multimedia/ffmpeg` as an umbrella reference. In
`_port.txt`, use the corresponding explicit external-build component paths:

```text
externalize_build common/openssl/libssl
```

That selects SSL and brings crypto through SSL's `_references.txt`. A consumer
using crypto alone selects `common/openssl/libcrypto`. It need not list crypto
again when another selected library already brings it. This transitive rule
covers provisioning, runtime packaging and dependency metadata; consumers must
still link every import library needed to resolve symbols they call directly
unless their build system propagates those link requirements automatically.

For a decoder using FFmpeg format/codec support and scaling, the minimal roots
are:

```text
externalize_build multimedia/ffmpeg/avformat
externalize_build multimedia/ffmpeg/swscale
```

`avformat` brings `avcodec`, which brings its own dependencies; `swscale` is a
separate root because that chain does not bring it. Even a consumer needing
all libraries must enumerate component roots sufficient to reach all of them;
a bare group is not an implicit "all" selector. Optional libraries such as
FFmpeg's `avfilter` and `avdevice` are addressable only in profiles that enable
their imported targets; selecting an unavailable component must fail clearly.

Provision the parent SDK once for the selected profile. Stage/package only the
selected libraries and their transitive runtime dependencies. Preserve support
for old `formula:component` entries during migration, but use component paths
for new declarations. Update consumer `_references.txt` and `_port.txt` together
so linking, preparation and deployment describe the same dependency graph.
A component path in `_references.txt` can also drive provisioning by itself;
`_port.txt` need not duplicate it. If a project keeps both, repeated selections
are deduplicated and their component identities must agree.

Validation: the MSVC x64 helper build and all 16 offline port-dependency tests
passed, including transitive staging, leaf-only selection, references-only
selection, cycle detection and unknown/bare-group rejection. Release x64
preparation also passed for the real OpenSSL and FFmpeg consumers. ReactOS/XP
helper compilation and runtime behavior remain unverified for this addendum.


## Addendum: release a port ZIP after `--build`

An explicit successful `application_build_helper --build <package>` ends by
releasing that installed package into the local store. This final step also runs
when the package is already built: cached build readiness must not skip release.
Automatic dependency preparation does not publish packages as a side effect.

For example:

```powershell
application_build_helper --build port/base/zlib x64 Release
```

The helper reads the package's manifest from:

```text
<project_root>/../operating_system/storage-<os>/<architecture>/<configuration>/
  .installed/<package>.installation
```

It writes:

```text
~/store/<os>/<ambient-release-architecture>/_port/<configuration>/<package>.zip
```

This is the filesystem counterpart of the installer's existing URL:

```text
https://<os>.ca2.site/<ambient-release-architecture>/_port/<configuration>/<package>.zip
```

`<package>` includes its `port/` prefix and group, so the example produces
`~/store/windows/x64/_port/Release/port/base/zlib.zip` when the ambient architecture
falls back to `x64`. Use the exact same ambient resolution as `--install`, in order:
`__AMBIENT_RELEASE_ARCHITECTURE`, `__SYSTEM_AMBIENT_RELEASE_ARCHITECTURE`, the sibling
`operating_system/build_target_system_ambient_release_architecture.txt`, then the
requested architecture. Nested ambient paths are preserved after validating each
segment. `--store-root=<directory>` overrides `~/store` for an isolated store or test;
it does not change the remote install URL.

### Archive contents and installation metadata

Every payload entry is relative to the selected storage profile. The ZIP has no
extra package, architecture or configuration wrapper directory:

```text
binary/zlib.dll
include/zlib.h
include/zconf.h
library/zlib.lib
.installed/port/base/zlib.installation
```

The ZIP includes its own `.installation` file at the correct relative path. That
manifest lists the payload files, not itself. `--install` treats the embedded file
as metadata and recreates the installation database entry without introducing a
self-reference. Other packages' manifests and the shared `install_database.txt`
are not bundled. Plain ZIP extraction into
`storage-<os>/<architecture>/<configuration>` therefore puts both the payload and
its manifest in place; the helper installer additionally records the package in
`install_database.txt`.

Before releasing, reject unsafe or duplicate manifest paths, missing/empty files,
and empty payloads. For formula SDKs, complete omitted header entries from their
configured installed SDK only when matching files are already staged and match
byte for byte. This prevents filename-based discovery from losing headers such
as `zconf.h`, `fmt123.h`, `KHR/khr_df.h`, or `include/assimp/*`.

Write a temporary ZIP beside the final archive while holding the package and
archive locks. Close and reopen it, verify its exact entry count and extracted
bytes against every source file and the manifest, then atomically replace the
served archive. A failed build or failed release returns a nonzero status; a
previously served ZIP is left intact. Successful local builds remain installed
if the final release fails. Temporary archive files are removed on success or
failure. The Windows replacement API is supported by XP/ReactOS as well as recent
Windows; runtime verification on XP/ReactOS is still required.

Validation (2026-12-10): native MSVC x64 helper build, seven offline release-stage
tests and all 16 port-dependency regressions passed. Release tests cover fresh
and cached builds, matching staged SDK headers, ambient precedence, an embedded
manifest and plain extraction, replacement with current payloads, and preserving
an existing ZIP when validation or atomic replacement fails. The XP/ReactOS
helper/runtime path remains unverified.

The new native `--build` final stage also refreshed all 26 installed x64 Debug
and Release port archives in `~/store/windows/x64/_port`. Each refreshed ZIP was
checked for exact manifest-listed payload membership plus its own metadata file,
with no self-reference and no partial archives left behind.


## Lowland tools exception: restored collection-zlib (2026-12-10)

The windows-console_build_tools workspace's windows-lowland-port-base zlib
submodule now uses cpp-port/collection-zlib. Its archived `_collection/` sources
and Visual Studio projects were restored to the repository root. The formula
checkout remains preserved on codex/formula-before-collection-zlib. This exception
does not change the formula-only cpp-port/zlib used by ordinary application SDKs.

The restored core C sources and headers are updated from the official zlib 1.4
archive, with the SHA-256 recorded in port/base/zlib/UPSTREAM.md. Native Windows
links in port/include expose include/zlib.h and include/zconf.h. Use cmd.exe mklink
when creating these links on Windows; do not replace them with text link stubs.

application_build_helper.sln includes zlib.vcxproj. Its StaticMetaRelease and
StaticMetaDebug solution configurations map to zlib StaticRelease and StaticDebug,
respectively, for x64, Win32 and ARM64. Direct consumers also carry these mappings
in their ProjectReference metadata. Static libraries remain in the matching
static configuration's canonical storage-windows/<arch>/<config>/library folder.
The helper and standalone installer link that project, so they do not require
zlib.dll or the temporary standalone installer bootstrap CMake project.
