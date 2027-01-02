# Game setup

## Display

- **Game aspect:** Original (NES pixel shape), 4:3, or 16:9 stretched.
- **Monitor format:** 4:3, 16:9, 21:9, or 32:9. This setting controls the window/fullscreen canvas. When the game image is narrower, a logo-free gray console-style frame fills the remaining space.
- **Scaling filter:** Nearest preserves hard pixel edges; Linear smooths scaling; Sharp Fractional provides a sharper fractional scale.
- **Shaders:** CRT Scanlines, Phosphor RGB, and Composite Soft are optional display effects. They do not add high-resolution artwork.

## Controls

Open the launcher’s **Input** settings to bind keyboard and controller buttons. The NES D-pad controls movement; the two NES action buttons are mapped to the configured game buttons. The launcher can detect connected SDL-compatible gamepads.

Hold **F8** (or the configured rewind shortcut) to rewind. Releasing it resumes play from the displayed moment. Press **F7** to open save states; use the arrow keys to select a slot, **S** to save, and **Enter** to load. Rewind and save-state shortcuts can be changed in the launcher’s input settings.

## Versions

- **Donkey Kong (World) Rev 1:** the standard NES release.
- **Donkey Kong Original Edition:** the expanded NES release with the additional 50 m stage. Use the unpatched image. The top-score save patch is not included because it changes the mapper and caused corrupted graphics in this recomp build.

The launcher verifies the selected ROM identity. Use a matching supported image; renamed or modified images may be rejected. Checksum values below cover the complete `.nes` file, including its 16-byte iNES header. SHA-256 is shown in lowercase-insensitive hexadecimal.

| Supported image | CRC32 | SHA-256 |
| --- | --- | --- |
| Donkey Kong (World) Rev 1 | `053014FF` | `226C6F698F60B0A07157BD031004820789469884615FEF7BDD862C3157E89D27` |
| Donkey Kong Original Edition, unpatched | `49AEC658` | `FCBE69976BD9ABBAC77A66B775263A338FAEFE0C3D5F8233C91C2007D8739AF8` |

## RetroAchievements

Open the in-game menu and select **Achievements**. Enter your RetroAchievements username and one-time password, submit the password field, then choose **Sign In**. The password field clears after submission by design; the game stores only the authentication token. After a successful login, the saved username and current sign-in/set status remain visible. A sign-in token is stored under RecompLauncher's managed game data directory.

To close the game, choose **System → Quit** in the in-game menu or press **Alt+F4**. The game also closes when you use the window's close button.

The original achievement set and unlocks come from RetroAchievements and run in casual mode; this recomp does not redistribute achievement data or ROM files.

RecompLauncher configuration is available on the game's settings page. The current build reports its release version to the achievement SDK. A separate Recomp Achievements community list has not been published; that system needs its own reviewed achievement rules and is distinct from RetroAchievements.
