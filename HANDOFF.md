# Quest for Magic (GALQFM): HANDOFF (2026-12-23)

**Status: both DLLs byte-identical**, `cmp -s` exit 0 after a full clean build. Both are the linker's own output; nothing is changed after the link.

| | Built file | Size | SHA-256, built and released |
|---|---|---|---|
| DOS, 1992-09-15 | `dos/GALQFM.DLL` | 116,885 | `8d432452d0733e62e187338127c52e78d629c70895a8f1e11c2efb1e9acc9a15` |
| NT, 2003-03-08 | `nt/out/galqfm.DLL` | 69,632 | `bd64e4eef011acd590ea4c2159bb1b9a29912d05b674b3e39d8d1dfcf98e18cb` |

    python3 dos/build.py    # deletes obj/, ref/ and the DLL; rebuilds; compares; exit 0 = identical
    python3 nt/build.py     # deletes ref/, obj/, out/ and .wine/; rebuilds; compares; exit 0 = identical (2 minutes)

`compare.py` in each folder repeats the comparison, segment by segment or section by section.

## References and sources

All archives are in `2 Modules/Games/Quest for Magic/` and were only read. `ELWQM 3.0 NT.zip` was not used.

- DOS reference: `galqfm.zip` in `... (1992-09-15) DOS [0c57d9].zip`. The DLL in `[3d4132].zip` is the same file.
- NT reference: `... (2003-03-08) NT.zip`. The older NT release (2002-12-29) was not rebuilt.
- `dos/src/`: Galacticomm's own source, unchanged, from `Quest for Magic Source Code.zip`. Its files are dated 1993-05-14, later than the DLL, but give exactly the 1992 DLL.
- `nt/src/`: the source of the 2003 release, unchanged, from `Quest for Magic For WG3.12 [galqfm32].zip`. It says "Ported by Nakor". Damaged texts such as "in a LONG passageway" are in the source and in the released DLL.
- Both builds stop if a file in `src/` differs from the vendor's archive.
- The message numbers (`GALQM.H`) are made from each release's own `GALQM.MSG`.

## DOS toolchain

Borland C++ 3.1 (BCC `87c6dfbad817`, TLINK 5.1 `ab8b8b96c1bd`), Phar Lap 286 `C0PHDLL.OBJ` and `PHAPI.LIB`, The Major BBS 6.2 headers, `GALIMP`, `GSBLIMP` and `BBSMSX`, in headless DOSBox Staging. The kit is `research/point-patches-fromtag/work/td/build/drive`, read-only. Options are in `prepare.py`; objects, libraries and link options are those of the vendor's `GALQFM.LNK`.

## NT toolchain

Borland C++ 5.0 of February 1996 (`research/nt-gsbl/toolchain/BC50`) under Wine, Worldgroup 3.12 headers, the options of the SDK's `BC50-32.MAK`. libfaketime holds 2003-03-08 09:27:56 UTC; TLINK32 writes that time in the PE header, as DOS date and time. The prefix is `nt/.wine`, and `wineserver -k` is only run on it.

### The Borland runtime of this release: read this

The released DLL was linked with a Borland C++ 5.0 a little older than any complete copy found here. Two small runtime pieces differ from the February 1996 kit. Neither is game code. They are built from `nt/rtl/`:

- `C0NT.ASM`, `C0NTD.ASM`: the DLL start-up. This is **Borland's own assembler source**, from the 5.01 CD. `C0NTD.ASM` is unchanged. From `C0NT.ASM` the parts Borland added later (raw DLL entry, `__free_heaps`) were taken out. It is assembled with TASM32. It is the only assembler in either build; there is no inline assembly.
- `XXV.CPP`: `terminate`, `unexpected`, `__ExceptInit` and others. Borland did not publish this file, so it is **a reconstruction** from the machine code. With `-DFEBRUARY_1996` its code equals the module in the February `cw32mti.lib`; without it, two assignments are unconditional, as in the released DLL. It is compiled with the preliminary BCC32 of 1996-01-07 (from `CMD32.PAK`), because the February one adds an instruction. TLIB puts it in a copy of `cw32mti.lib`, in its old place.

With the kit's own `c0d32.obj` and `cw32mti.lib`, all 11 game modules already had the right code; only addresses differed.
If the exact Borland kit is ever found, `rtl/` can go.

## Limits

- The match proves code and data of `XXV.CPP`, not its names, comments or layout.
- Neither DLL was run on a BBS.
- Do not publish or commit the vendor files: the sources, `nt/rtl/C0NT*.ASM`, `nt/vendor/`, `ref/`, `obj/`, `out/` and the DLLs.
- Nothing outside this folder was changed, apart from scratch files. Nothing was committed.
