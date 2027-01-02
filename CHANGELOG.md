# Changes

## v1.2.2 (Windows)

- Added the RecompLauncher settings page for game aspect, monitor format, scaling filter, window mode, and volume.
- Configured RecompLauncher Play to open the game directly, without the native launcher screen.
- Updated both achievement SDK identifiers to report the Windows release version instead of `1.0.0`.
- Kept the original RetroAchievements set available in casual mode. No custom Recomp Achievements list is published yet.

## v1.2.1 (Windows)

- Fixed RetroAchievements sign-in fields by forwarding text-field callbacks through the native runtime UI; the one-time password clears after submission.
- Updated the password label and help text to explain that the RetroAchievements password is used only to sign in and is not saved.
- Corrected the RecompLauncher manifest so Easy Setup passes only the ROM and managed config path, avoiding the unsupported save-file argument.
- Kept the console-inspired bezel and icon logo-free. Android remains at v1.1.0; this release updates Windows only.

## v1.1.0

- Added the Android ARM64 build with a persistent ROM picker, saved app settings, gamepad input, and the NES cartridge bezel around the game view.
- Added matching original-style NES label icons for the Windows executable, installer, and Android launcher.
- Rebuilt the Windows native host with the current launcher, input, display, rewind, shader, and bezel changes.
- Published ROM-free Windows installer and RecompLauncher ZIP packages. The Android APK is identified as a device-test build and uses the local debug signing key.

## Unreleased

- Added complete-file CRC32 and SHA-256 values for both supported ROM images to the README and setup guide; values were computed from the local supported ROM copies.
- Kept a successful RetroAchievements username visible after sign-in and made the saved sign-in/set state explicit in the in-game menu. The one-time password remains cleared after submission.
- Documented **System → Quit** and **Alt+F4** as ways to close the game in fullscreen or borderless mode.
- Fixed RecompLauncher Easy Setup startup: the manifest no longer passes `--save-file` for Donkey Kong ROMs, which have no nonvolatile cartridge storage and caused the native host to exit with code 2.
- Added RetroAchievements casual support through the RecompAchievements SDK, with sign-in, persistent token storage in the RecompLauncher data directory, unlock/status notices, and the original NES achievement set for recognized ROMs.
- Added the RetroAchievements availability flag and ROM/data paths to the RecompLauncher manifest.

## RecompLauncher support

- Added ROM-free portable Windows ZIP packaging with the RecompLauncher manifest at the archive root.
- Added Easy Setup for a player-supplied NES ROM and routed configuration, save states, diagnostics, and replay recordings to RecompLauncher's managed data directory.
- Existing launches outside RecompLauncher keep their previous data paths.

## PC port release

- Combined the World Rev 1 and unpatched Original Edition NES builds in one native recompilation project and launcher.
- Added an English Windows launcher, supported-ROM picker, persistent settings, and configurable keyboard/gamepad input.
- Added hold-to-rewind playback and save-state slots.
- Added original, 4:3, and stretched 16:9 game-picture modes, plus 4:3, 16:9, 21:9, and 32:9 monitor layouts.
- Added the NES cartridge-style Donkey Kong bezel for the unused space around narrower game views.
- Added Nearest, Linear, and Sharp Fractional scaling filters and optional CRT Scanlines, Phosphor RGB, and Composite Soft shaders.
- Added a ROM-free Windows installer flow that asks the player to choose a supported local ROM during setup.
- Excluded ROM files from the public source tree and release artifacts.

The high-score save patch is omitted. It changes the Original Edition mapper and caused corrupted graphics in this build. The optional HD texture pack was also removed; the included shaders affect presentation only and do not replace the original NES artwork.
# v1.2.0 candidate

- Replaced the legacy bezel with a logo-free frame based on the NES console silhouette: light gray shell, charcoal front section, and a vertical vent module. Updated the generic console app icon and icon-generation script.
- Removed unused legacy bezel and logo source images from the working source tree. Previously published v1.1.0 release files were not changed.
