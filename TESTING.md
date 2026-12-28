# Validation status

This status covers the public source snapshot `cb2b5d0130b33779fe15c5109d81dbd95cbc7008` and the local Android Release APK built from the project checkout. It distinguishes source-level checks from tests that still need to run on a player device.

## Completed

- Created a clean worktree of the public `main` commit and audited its tracked file list. No NES ROM, generated game binary, APK, save, or release ZIP is tracked.
- Checked the project-owned NESRecomp and recomp-ui patches against clean checkouts at `c254e7e455b6937635afc0dc90866f6c28247891` and `78206efd99cda2f9e1345377c4e5421dfdc61906`. Both apply cleanly; `git diff --check` passes for both patch results.
- Built the Windows runner locally. The cartridge bezel asset is present in the Windows output.
- Built the Android ARM64 app with Gradle `:app:assembleRelease` using the existing local signing identity. The APK signature matches that local key, and the cartridge bezel is present in the APK.
- Checked that the source and build scripts do not include ROM images or generated game code.

## Not completed

- A complete Windows and Android build from a clean checkout was not run. A legally obtained ROM is required for generating the game-specific output, and ROM files are deliberately excluded from the repository.
- ROM-free automated tests are not currently supplied by this project.
- Fresh local gameplay and update-installer tests were not run as part of this source review.
- Android physical-device launch and overlay testing remain pending because ADB did not detect a connected device.

## Release traceability

The published Windows artifacts remain associated with the existing release. The Android Release APK was locally built and its SHA-256 is listed in the GitHub release assets. The v1.1.0 Git tag itself was not changed. The public release page currently describes the Android Release build and the remaining physical-device test.