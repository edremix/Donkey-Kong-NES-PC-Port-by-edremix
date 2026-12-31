# Donkey Kong Arcade NES PC-Port by edremix

## RetroAchievements

The native recomp can load the original Donkey Kong NES achievement set from RetroAchievements. Open the in-game menu and select **Achievements** to sign in, see the active set and receive unlock notices. RetroAchievements runs in casual mode only. It recognizes the supported World Rev 1 and Original Edition ROM hashes, and the ROM stays local. These are RetroAchievements unlocks; RecompLauncher community achievement packs are a separate system and are not copied from RetroAchievements.

RetroAchievements support powered by [RetroAchievements](https://retroachievements.org).

<a href="https://recomplauncher.com/game/donkey-kong-nes-pc-port-by-edremix"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

<a href="https://www.buymeacoffee.com/edremix" target="_blank"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy Me a Coffee" style="height: 60px !important;width: 217px !important;" ></a>

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/J3J51IXR7B)

An independent Windows PC port built from native recompilation of the NES releases of **Donkey Kong**. It supports the World Rev 1 release and the expanded Original Edition in one launcher. This is a separate project from the earlier Donkey Kong arcade remake.

## Features

- Native recompilation with a single launcher for NES World Rev 1 and the unpatched Original Edition.
- English launcher and first-run ROM picker. ROM files are supplied by the player and are not included in the public release.
- Keyboard and gamepad input with configurable bindings.
- Hold-to-rewind gameplay, save-state slots, and persistent configuration.
- Original NES pixel shape, corrected 4:3, or stretched 16:9 game picture.
- Independent 4:3, 16:9, 21:9, and 32:9 monitor layouts; a logo-free, retro-console-inspired frame fills the space around narrower game views.
- Nearest, Linear, and Sharp Fractional scaling, plus optional CRT Scanlines, Phosphor RGB, and Composite Soft shaders.

The optional effects process the original NES pixels. This project does not include an HD texture pack or redraw the game's character and level artwork.

## Download — release 1.1.0

The [v1.1.0 release](https://github.com/edremix/Donkey-Kong-NES-PC-Port-by-edremix/releases/tag/v1.1.0) includes `DonkeyKongNES-v1.1.0-Windows-x64-Setup.exe`, `DonkeyKongNES-v1.1.0-Windows-x64.zip` for portable/RecompLauncher play, the `DonkeyKongNES-v1.1.0-Android-ARM64.apk` device-test build, source ZIP and `SHA256SUMS.txt`. Verify the download before installing.

Public releases contain only ROM-free builds and source. No ROM image is bundled or hosted. During setup, the Windows installer asks you to select a supported `.nes` file and copies it into the application folder. You must provide a ROM that you are legally entitled to use.

The portable Windows ZIP also includes `recomplauncher.json` for RecompLauncher Easy Setup. RecompLauncher asks you to select your own `.nes` file and starts the native launcher with it; the launcher then identifies the supported game version. Settings, battery saves, and save states use RecompLauncher's managed data directory. No ROM is included in the ZIP.

The Android ARM64 v1.1.0 APK is supplied as a device-test build and is signed with the local Android debug key. A future Android update must use the same signing key; a production signing key has not yet been established. The v1.2.0 release is Windows-only.

For supported images and controls, see [Installation](INSTALLATION.md) and [Setup](SETUP.md).

## Build from source

Build instructions and dependency revisions are documented in [BUILDING.md](BUILDING.md). Building requires a local NES ROM; the ROM and generated build output are intentionally excluded from version control.

An Android ARM64 app module and ROM picker are available under [`android/`](android/). The Android app persists its settings and uses the logo-free frame in its app-private asset directory for future builds. The published APK remains v1.1.0. See [Android build and signing](android/README.md) for the debug APK's signing status.

### Source patch set and asset status

The complete project-specific changes against the pinned NESRecomp and recomp-ui revisions are published as reviewable patch files in [`patches/`](patches/README.md). Their exact base revisions and reproducible application/build steps are documented in [BUILDING.md](BUILDING.md). Please also read the separate [brand and bezel asset review](ASSET_RIGHTS.md): some bezel/logo elements do not have a recorded redistribution license.

## What changed in this port

This PC port combines the two NES versions in one native runner, adds a polished Windows launcher and controller configuration, in-game rewind and save-state controls, selectable display scaling and aspect ratios, ultrawide bezel layouts, and optional shader presets. The changes are described in [CHANGELOG.md](CHANGELOG.md).

## Project identity

**Donkey Kong Arcade NES PC-Port by edremix** is an independent fan project and is not affiliated with or endorsed by Nintendo. Nintendo, Donkey Kong, and related marks and game content belong to their respective owners. The earlier arcade remake is a separate project.
