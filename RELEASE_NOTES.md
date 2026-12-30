# Release Notes — quest-for-magic (Fixed)

## What's Fixed / New in This Release

- **Uppercase `SHORT`/`LONG` String-Literal Corruptions:** Fixed 4 room descriptions in `src/QMROOMS.C` (`"in a SHORT corridor"`, `"in a LONG passageway"`, `"in the SHORT Hallway"`, `"in a LONG stone passageway"`).

## DOS vs NT Compatibility

- Unified `#ifdef GCWINNT` `src/` builds for both DOS (MajorBBS 6.2 / WG2) and NT (Worldgroup 3.x).
- Frozen `byte-exact` tag preserves the original unmodified shipping binaries.
- **NT `long` Command Broken (`QMCMDS.C`):** Fixed `{"LONG", lonrou, 0}` on NT back to `{"long", lonrou, 0}` so the `long` command works after input lowercasing.
