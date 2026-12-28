Attempting to perform the InitializeDefaultDrives operation on the 'FileSystem' provider failed.
# Project source patches

These patches keep the project-specific changes reviewable and reproducible
without copying upstream code into this repository.

- `nesrecomp-c254e7e455b6937635afc0dc90866f6c28247891.patch` applies to
  `mstan/nesrecomp` at that exact commit. It contains every local change found
  in the Windows/Android host snapshot: Android shared-library and SDL
  discovery, writable Android settings/mod paths, ROM bezel rendering, monitor
  and game aspect settings, launcher UI settings, hold-to-rewind playback,
  climbing-direction buffering, and the launcher title. It changes ten files
  under `runner/cyc/`.
- `recomp-ui-78206efd99cda2f9e1345377c4e5421dfdc61906.patch` applies to
  `mstan/recomp-ui` at that exact commit. It makes the native file-picker
  implementation compile on Android by excluding desktop-only dialog code.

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

