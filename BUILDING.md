Attempting to perform the InitializeDefaultDrives operation on the 'FileSystem' provider failed.
# Reproducible builds

This repository contains the project-owned patches and build glue. Upstream
engine/UI sources and NES ROM images are fetched or supplied locally; they are
not distributed in this repository. The build scripts reject source trees that
do not match the pinned patch bases.

## Verified dependency revisions

| Component | Repository | Full revision |
| --- | --- | --- |
| NESRecomp engine and host | `mstan/nesrecomp` | `c254e7e455b6937635afc0dc90866f6c28247891` |
| `recomp-net` submodule | `RetroPortingToolKit/recomp-net` | `1982ad0a085c9373d738f7e5d756e1ff2197f00c` |
| `retcomm-rbengine` submodule | `RetroPortingToolKit/rbengine` | `2a03e73693acee0fb78076ea058642c931bef12e` |
| `recomp-audio-core` submodule | `mstan/recomp-audio-core` | `71ad70dcb2f142cc9f387c445d5fcfe67cc6826f` |
| `recomp-compression-core` submodule | `RetroPortingToolKit/recomp-compression-core` | `b99b0a5081a534f9bc81295b34dc4ebe2b6c8fd9` |
| `recomp-diagnostics-core` submodule | `mstan/recomp-diagnostics-core` | `d725451ed713ed3005b2c7b7682855a0f0820748` |
| `recomp-input-core` submodule | `mstan/recomp-input-core` | `9eb46f920365d14f544c28b653cfe07e21687670` |
| `recomp-mod-core` submodule | `mstan/recomp-mod-core` | `7bf874d692243bba04edba9c277bb6b28153a5d8` |
| `recomp-persistence-core` submodule | `mstan/recomp-persistence-core` | `860aee5313b36cba444de04007c09200ed79274a` |
| `recomp-presentation-core` submodule | `mstan/recomp-presentation-core` | `3a2126baead8d294d42894127c295e5ba15e7895` |
| `recomp-ui` | `mstan/recomp-ui` | `78206efd99cda2f9e1345377c4e5421dfdc61906` |
| RecompAchievements SDK | `elripalda/RecompAchievements` | `3b95f14d195a56e24cc12608d52b408398bd561a` |
| SDL2 Android source | `libsdl-org/SDL` release `2.32.10` | SHA-256 `12b2dc2eb8f2836100a7916b5d394a0c82f1f7e32693f95f98305403af242f08` |

The NESRecomp submodule SHAs are gitlinks recorded by the pinned NESRecomp
commit. `git submodule update --init --recursive` checks them out automatically.
The project patch files in `patches/` are generated against the two exact
NESRecomp and recomp-ui commits above. The Windows and Android build paths both
apply these patches before compiling.

## Prerequisites

- Windows 10 or later, Git, CMake 3.20 or later, and Visual Studio Build Tools
  with the C/C++ workload and Windows SDK.
- Android builds additionally need Android Studio command-line components,
  Android SDK platform 35, NDK `28.2.13676358`, and Java compatible with the
  Gradle wrapper in `android/`.
- Two legally obtained, unmodified NES images supplied locally. The standard
  image is `build/input/Donkey-Kong-World-Rev1.nes`; Original Edition is
  `../roms/dkoe.nes`. ROM images and generated builds must stay out of Git.

## Prepare exact source dependencies

Run these commands from the repository root in PowerShell:

```powershell
New-Item -ItemType Directory -Force tools\source-checkout | Out-Null
git clone https://github.com/mstan/nesrecomp.git tools\source-checkout\nesrecomp-master
git -C tools\source-checkout\nesrecomp-master checkout c254e7e455b6937635afc0dc90866f6c28247891
git -C tools\source-checkout\nesrecomp-master submodule update --init --recursive

git clone https://github.com/mstan/recomp-ui.git tools\recomp-ui
git -C tools\recomp-ui checkout 78206efd99cda2f9e1345377c4e5421dfdc61906

git clone https://github.com/elripalda/RecompAchievements.git tools\recomp-achievements
git -C tools\recomp-achievements checkout 3b95f14d195a56e24cc12608d52b408398bd561a
```

Place the two local ROM files at the paths above. Do not upload or commit them.
The Original Edition image must be unpatched; the save-patched image is not
supported by this build.

## Build the Windows app and host compiler

`NESRecomp.exe` is a host tool. Build it on Windows before either target build;
Android's NDK cannot build or run this host-side compiler. The project script
reconfigures and builds the pinned host compiler on every invocation, then
builds the Windows runner:

```powershell
Set-ExecutionPolicy -Scope Process Bypass
./build-hybrid.ps1 -Windowed -BuildDirectory ./build/windowed
```

The host compiler is written to
`build/compiler/Release/NESRecomp.exe`. The Windows game executable and bezel
are placed in `build/windowed/Release/`.

## Build the Android ARM64 test APK

Build the host compiler without building the Windows runner, then build Android:

```powershell
./build-hybrid.ps1 -CompilerOnly
./android/gradlew.bat -p android :app:assembleRelease
```

The APK is written below `android/app/build/outputs/apk/release/`. To sign a
local device-test APK with an existing private signing identity, set these
environment variables only in the local build environment before Gradle runs:
`ANDROID_RELEASE_KEYSTORE`, `ANDROID_RELEASE_STORE_PASSWORD`,
`ANDROID_RELEASE_KEY_ALIAS`, and `ANDROID_RELEASE_KEY_PASSWORD`. The key file
and passwords are never required in the repository and must not be uploaded.
Without those variables Gradle produces an unsigned release build.

## Patch-only verification

To check the two source patches against their recorded base commits:

```powershell
git -C tools\source-checkout\nesrecomp-master apply --check patches\nesrecomp-c254e7e455b6937635afc0dc90866f6c28247891.patch
git -C tools\recomp-ui apply --check patches\recomp-ui-78206efd99cda2f9e1345377c4e5421dfdc61906.patch
```

`tools/apply-project-patches.ps1` performs those checks, applies each patch,
and safely treats an already-applied patch as complete. It stops on a source
revision mismatch or conflicting local edits.

Upstream projects and their submodules have their own licenses. Review those
terms and the separate [brand/bezel asset review](ASSET_RIGHTS.md) before
redistributing binaries.

