# Donkey Kong Arcade NES PC-Port by edremix

## RetroAchievements

The native recomp can load the original Donkey Kong NES achievement set from RetroAchievements. Open the in-game menu and select **Achievements** to sign in, see the active set and receive unlock notices. RetroAchievements runs in casual mode only. It recognizes the supported World Rev 1 and Original Edition ROM hashes, and the ROM stays local. These are RetroAchievements unlocks; RecompLauncher community achievement packs are a separate system and are not copied from RetroAchievements.

RetroAchievements support powered by [RetroAchievements](https://retroachievements.org).

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

An independent Windows PC port built from native recompilation of the NES releases of **Donkey Kong**. It supports the World Rev 1 release and the expanded Original Edition in one launcher. This is a separate project from the earlier Donkey Kong arcade remake.

## Features

- Native recompilation with a single launcher for NES World Rev 1 and the unpatched Original Edition.
- English launcher and first-run ROM picker. ROM files are supplied by the player and are not included in the public release.
- Keyboard and gamepad input with configurable bindings.
- Hold-to-rewind gameplay, save-state slots, and persistent configuration.
- Original NES pixel shape, corrected 4:3, or stretched 16:9 game picture.
- Independent 4:3, 16:9, 21:9, and 32:9 monitor layouts; a logo-free, retro-console-inspired bezel fills the space around narrower game views.
- Nearest, Linear, and Sharp Fractional scaling, plus optional CRT Scanlines, Phosphor RGB, and Composite Soft shaders.

The optional effects process the original NES pixels. This project does not include an HD texture pack or redraw the game's character and level artwork.

## Download

Public releases contain only ROM-free builds and source. No ROM image is bundled or hosted. During setup, the Windows installer asks you to select a supported `.nes` file and copies it into the application folder. You must provide a ROM that you are legally entitled to use.

The portable Windows ZIP also includes `recomplauncher.json` for RecompLauncher Easy Setup. RecompLauncher asks you to select your own `.nes` file and starts the game directly. Its settings page controls game aspect, monitor format, scaling filter, window mode, and volume. Configuration and save states use RecompLauncher's managed data directory. The supported Donkey Kong ROMs have no battery-backed cartridge storage, so Easy Setup does not pass a cartridge save-file argument. No ROM is included in the ZIP.

### Supported ROM checksums

These CRC32 and SHA-256 values cover the complete `.nes` file, including its 16-byte iNES header. Compare your own legally obtained file locally; do not upload ROMs to the project.

| ROM | CRC32 | SHA-256 |
| --- | --- | --- |
| Donkey Kong (World) Rev 1 | `053014FF` | `226C6F698F60B0A07157BD031004820789469884615FEF7BDD862C3157E89D27` |
| Donkey Kong Original Edition (unpatched) | `49AEC658` | `FCBE69976BD9ABBAC77A66B775263A338FAEFE0C3D5F8233C91C2007D8739AF8` |

The published Android ARM64 v1.1.0 APK is a device-test build signed with the local Android debug key. Android updates must keep the same signing key. A persistent production signing key has not yet been established.

For supported images and controls, see [Installation](INSTALLATION.md) and [Setup](SETUP.md).

## Build from source

Build instructions and full dependency revisions are documented in [BUILDING.md](BUILDING.md). Project-specific host and Android changes are published as source patches in [patches/](patches/README.md). Building requires local NES ROM files; ROMs and generated build output are intentionally excluded from version control.

See [ASSET_RIGHTS.md](ASSET_RIGHTS.md) for the bezel and brand asset review. New source builds use the logo-free gray console frame; the older v1.1.0 release assets remain unchanged and contain legacy marks.

An Android ARM64 app module and ROM picker are available under [`android/`](android/). The Android app persists its settings and includes the new bezel artwork in its app-private asset directory. See [Android build and signing](android/README.md) for signing requirements.

## What changed in this port

This PC port combines the two NES versions in one native runner, adds a polished Windows launcher and controller configuration, in-game rewind and save-state controls, selectable display scaling and aspect ratios, ultrawide bezel layouts, and optional shader presets. The changes are described in [CHANGELOG.md](CHANGELOG.md).

## Project identity

**Donkey Kong Arcade NES PC-Port by edremix** is an independent fan project and is not affiliated with or endorsed by Nintendo. Nintendo, Donkey Kong, and related marks and game content belong to their respective owners. The earlier arcade remake is a separate project.
