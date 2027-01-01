# Project source patches

These patches keep the project-specific changes reviewable and reproducible
without copying upstream code into this repository.

- `nesrecomp-c254e7e455b6937635afc0dc90866f6c28247891.patch` applies to
  `mstan/nesrecomp` at that exact commit. It contains every local change found
  in the Windows/Android host snapshot: Android shared-library and SDL
  discovery, writable Android settings/mod paths, ROM bezel rendering, monitor
  and game aspect settings, launcher UI settings, hold-to-rewind playback,
  climbing-direction buffering, launcher title, and passing the native
  launcher's selected ROM path to the game's achievement adapter even when
  RecompLauncher did not set an environment variable.
- `nesrecomp-text-fields.patch` applies after the main NESRecomp patch. It
  forwards runtime text field reads and writes to game callbacks, including
  the RetroAchievements sign-in fields.
- `recomp-ui-78206efd99cda2f9e1345377c4e5421dfdc61906.patch` applies to
  `mstan/recomp-ui` at that exact commit. It makes the native file-picker
  implementation compile on Android by excluding desktop-only dialog code and
  adds a generic masked-password flag for in-game text fields.

Both patches were generated from the local source snapshot, then applied in
clean worktrees based on the stated full commit IDs. Apply them with:

```powershell
./tools/apply-project-patches.ps1 `
  -EngineRoot ./tools/source-checkout/nesrecomp-master `
  -RecompUiRoot ./tools/recomp-ui
```

The script checks each patch before applying it, recognizes a patch that is
already applied, and stops if the base files conflict. See
[`BUILDING.md`](../BUILDING.md) for all dependency and build steps.
