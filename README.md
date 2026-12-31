# Quest for Magic (`GALQFM.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Quest for Magic |
| **DLL / Binary ID(s)** | `GALQFM.DLL` |
| **Version(s)** | WG DOS & NT |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact |
| **NT Byte-Exact** | Whole-DLL Exact |
| **Humanization** | Full |
| **Source Unification** | Already unified single `src/` with `#ifdef` (DOS + NT) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Historical Bugs & DOS/NT Notes

> Original quirks are preserved on the `byte-exact` tag; all applied fixes are listed under **Release Notes** below.

- **DOS vs. NT Audit Notes:**
  - **P0 (NT `QFM-OB1`):** Blank registration terminates host on R34 NT.
  - **P1 (`Q-02`/`Q-04`/`Q-05`):** Modeled 32-bit struct layout conflicts with `.BCR` schema; failed ritual removes quest objects; rejected offering lost or misdirected.
- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *References and sources:*
    - Nothing outside this folder was changed, apart from scratch files. Nothing was committed.

## Release Notes (Patched / Dual-Platform)

See [`RELEASE_NOTES.md`](./RELEASE_NOTES.md) for the full sysop changelog.
- **Uppercase `SHORT`/`LONG` String-Literal Corruptions:** Fixed 4 room descriptions in `src/QMROOMS.C` (`"in a SHORT corridor"`, `"in a LONG passageway"`, `"in the SHORT Hallway"`, `"in a LONG stone passageway"`).
- **NT `long` Command Broken (`QMCMDS.C`):** Fixed `{"LONG", lonrou, 0}` on NT back to `{"long", lonrou, 0}` so the `long` command works after input lowercasing.

## Source Preservation Note

This repository preserves authentic developer source code alongside byte-exact build and verification harnesses for historical preservation, education, bug fixing, and keeping classic BBS software running on modern systems. All rights remain with the original author(s) and rights holder(s).
