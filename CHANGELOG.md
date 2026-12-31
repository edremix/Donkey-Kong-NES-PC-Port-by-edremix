# Changes

## v1.2.0 (Windows)

- Replaced the Windows game's surrounding frame and app icon with new, logo-free console-inspired artwork.
- Fixed Windows Easy Setup startup through RecompLauncher; ROM selection and managed configuration paths now work in the launcher flow.
- Published updated ROM-free Windows ZIP and installer packages. Android remains at v1.1.0 and is not part of this release.
- Removed the older bezel/logo source artwork from the current source tree. No ROM images are included.
- The new frame is original artwork, but no formal trademark or trade-dress clearance has been obtained.

## v1.1.0

- Added the Android ARM64 build with a persistent ROM picker, saved app settings, gamepad input, and the NES cartridge bezel around the game view.
- Added matching original-style NES label icons for the Windows executable, installer, and Android launcher.
- Rebuilt the Windows native host with the current launcher, input, display, rewind, shader, and bezel changes.
- Published ROM-free Windows installer and RecompLauncher ZIP packages. The Android APK is identified as a device-test build and uses the local debug signing key.

## Unreleased

- Added RetroAchievements casual support through the RecompAchievements SDK, with sign-in, persistent token storage in the RecompLauncher data directory, unlock/status notices, and the original NES achievement set for recognized ROMs.
- Added the RetroAchievements availability flag and ROM/data paths to the RecompLauncher manifest.

## RecompLauncher support

- Added ROM-free portable Windows ZIP packaging with the RecompLauncher manifest at the archive root.
- Added Easy Setup for a player-supplied NES ROM and routed configuration, battery saves, save states, diagnostics, and replay recordings to RecompLauncher's managed data directory.
- Existing launches outside RecompLauncher keep their previous data paths.

## PC port release

- Combined the World Rev 1 and unpatched Original Edition NES builds in one native recompilation project and launcher.
- Added an English Windows launcher, supported-ROM picker, persistent settings, and configurable keyboard/gamepad input.
- Added hold-to-rewind playback and save-state slots.
- Added original, 4:3, and stretched 16:9 game-picture modes, plus 4:3, 16:9, 21:9, and 32:9 monitor layouts.
- Added a logo-free console-inspired frame for unused space around narrower game views (v1.2.0 Windows update).
- Added Nearest, Linear, and Sharp Fractional scaling filters and optional CRT Scanlines, Phosphor RGB, and Composite Soft shaders.
- Added a ROM-free Windows installer flow that asks the player to choose a supported local ROM during setup.
- Excluded ROM files from the public source tree and release artifacts.

The high-score save patch is omitted. It changes the Original Edition mapper and caused corrupted graphics in this build. The optional HD texture pack was also removed; the included shaders affect presentation only and do not replace the original NES artwork.
