"""Clean build of galqfm.DLL (Quest for Magic, Worldgroup NT, 2003-03-08) and comparison with the original.

    python3 build.py                 delete ref/, obj/, out/ and .wine/, rebuild everything, compare; exit 0 = identical
    python3 build.py quick           the same, but keep the Wine prefix
    python3 build.py try [options]   only compile, into obj/, with extra compiler options

Borland C++ 5.0 (BCC32, TLINK32) under Wine, in a private prefix of this folder.  libfaketime holds the clock at the
time of the original link, which TLINK32 writes in the PE header.  TLINK32's output is the DLL; nothing is changed
after the link.
"""
import re, os, shutil, subprocess, sys, tempfile, time, zipfile
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True

HERE = Path(__file__).resolve().parent
SRC, OBJ, OUT, REF, PREFIX = (HERE / n for n in ('src', 'obj', 'out', 'ref', '.wine'))
INC, LIB = HERE / 'vendor/inc', HERE / 'vendor/lib'     # Worldgroup 3.12 headers; import libraries made by Borland's IMPLIB
DEDOS = Path.home().joinpath('agent/dedos')
BC = DEDOS / 'research/nt-gsbl/toolchain/BC50'
BCINC = DEDOS / 'research/dos-ico/toolchain/BC50/INCLUDE'      # the same headers, with the SYS folder
FAKETIME = DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'
GAME = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Quest for Magic')
ARCHIVE = GAME / 'Quest for Magic - GALQFM unknown (2003-03-08) NT.zip'
SOURCES = GAME / 'Quest for Magic For WG3.12 [galqfm32].zip'
DLL, MSGFILE = 'galqfm.DLL', 'galqm.msg'                # the export table has the name in this spelling
SHA = 'bd64e4eef011acd590ea4c2159bb1b9a29912d05b674b3e39d8d1dfcf98e18cb'
LINKED = '2003-03-08 09:27:56'                          # PE header

UNITS = ['QM', 'QMCMDS', 'QMINTER', 'QMIROUS', 'QMITEMS', 'QMROOMS', 'QMSIMP', 'QMSPCL', 'QMSPELLS', 'QMSPLUTL', 'QMUTL']
FLAGS = ('-tWM -DGCWINNT -3 -D_RTLDLL -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 '
         '-wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp').split()    # the SDK's BC50-32.MAK
LINK_FLAGS = '-m -n -s -Tpd -c -w-inq'
#   The start-up and one runtime module of the release are a little older than those of February 1996 (see HANDOFF.md).
#   They are built here from rtl/, and take the place of c0d32.obj and of the module XXV in a copy of cw32mti.lib.
RTL = HERE / 'rtl'
JANUARY = DEDOS / 'research/elwynor-rebuilds/toolchains/borland-5.0-jan96-dod/extracted/CMD32.PAK'     # BCC32, 1996-01-07
UNPACK = DEDOS / 'research/elwynor-rebuilds/toolchains/unquantum/target/release/unquantum'
TASM = DEDOS / 'research/dos-ico/toolchain/BC45/BIN/TASM32.EXE'
TLIB = DEDOS / 'research/nt-gsbl/toolchain/BC5/BIN/TLIB.EXE'
AFTER_XXV = 'FMODE FDIV32 MATHERR MATHERRL CHKSTK VDEL VDELX VNEW VNEWV INITSTK DDVT PUREERR NOWILD SETARGV2 LIBMAIN RAWDLL'.split()
TOOLS = {                                               # Borland C++ 5.0, files of February 1996
    JANUARY: '4d9b20ef6c3b244d',
    TASM: '0307e863a7769d94',
    TLIB: '907b6acb36700199',
    BC / 'BIN/bcc32.exe': '30740914bef52524',
    BC / 'BIN/tlink32.exe': '811f05efdf6e7c3b',
    BC / 'LIB/cw32mti.lib': 'f34b5be14c04cc86',
    BC / 'LIB/import32.lib': 'fbea7a2ac0f8ed15',
    LIB / 'wgserver.lib': '8b69ca2630fc1287',
    LIB / 'galgsbl.lib': '23572b94e817',
}


def digest(path): return sha256(path.read_bytes()).hexdigest()


def win(path): return 'Z:' + str(path).replace('/', '\\')


def environment(fake=True):
    env = dict(os.environ, DISPLAY='', WAYLAND_DISPLAY='', WINEDEBUG='-all', WINEPREFIX=str(PREFIX), TZ='UTC',
               WINEDLLOVERRIDES='winemenubuilder.exe=d')
    if fake: env.update(LD_PRELOAD=str(FAKETIME), FAKETIME=LINKED, FAKETIME_DONT_FAKE_MONOTONIC='1')
    return env


def run(command, log, env, cwd=HERE):
    with log.open('wb') as out:                         # a file: Wine's services would keep a pipe open
        rc = subprocess.run([str(c) for c in command], cwd=cwd, env=env, stdin=subprocess.DEVNULL, stdout=out,
                            stderr=subprocess.STDOUT, timeout=300).returncode
    text = log.read_bytes().decode('latin1')
    if rc or re.search(r'^\s*(Error|Fatal)', text, re.M): raise SystemExit(f'{log.name}: exit {rc}\n{text[-3000:]}')
    return [l.strip() for l in text.splitlines() if l.startswith('Warning')]


def stop_wine():
    """End the wineserver of this folder's prefix, and no other."""
    env = environment(False)
    assert env['WINEPREFIX'] == str(PREFIX)
    if PREFIX.exists():
        subprocess.run(['wineserver', '-k'], env=env, stderr=subprocess.DEVNULL)
        subprocess.run(['wineserver', '-w'], env=env, stderr=subprocess.DEVNULL, timeout=60)


def extract(folder):
    """Unpack the DLL and its message file from the release archive (read only)."""
    with zipfile.ZipFile(ARCHIVE) as z:
        for name in (DLL, MSGFILE): (folder / name).write_bytes(z.read(name))
    assert digest(folder / DLL) == SHA, 'not the released DLL'


def message_header(msg):
    """The option and message numbers, as WGSMSX gives them: the position in the .MSG file; LEVELn counts, LANGUAGE not."""
    text, names, pos = msg.read_bytes().decode('latin1'), [], 0
    while (start := text.find('{', pos)) >= 0:
        end = text.index('}', start)
        while text[end - 1] == '~': end = text.index('}', end + 1)          # ~} is a brace in the text
        name = re.search(r'(?m)^([A-Z][A-Z0-9]*)[ \t]*$', text[pos:start])
        if name and name[1] != 'LANGUAGE': names.append(name[1])
        pos = end + 1
    return ''.join(f'#define {n:<8} {i}\r\n' for i, n in enumerate(names) if not re.fullmatch(r'LEVEL\d+', n))


def check_inputs():
    for path, sha in TOOLS.items(): assert digest(path).startswith(sha), f'{path} is not the expected file'
    for line in (HERE / 'vendor/SHA256SUMS').read_text().splitlines():
        sha, name = line.split()
        assert digest(INC / name) == sha, name
    with zipfile.ZipFile(SOURCES) as z:                 # src/ is the vendor's own source, unchanged
        for path in sorted(SRC.iterdir()): assert path.read_bytes() == z.read(path.name), f'{path.name} was changed'


def runtime():
    """The start-up object and the runtime library of the release; returns the two paths."""
    work = OBJ / 'rtl'
    work.mkdir()
    run([UNPACK, '-x', '-o', work / 'jan96', JANUARY], work / 'UNPACK.LOG', environment(False))
    bcc32 = work / 'jan96/bcc32.exe'
    assert digest(bcc32).startswith('421ce1c6d4650822'), 'not the BCC32 of 1996-01-07'
    for path in RTL.iterdir(): shutil.copy(path, work)
    run(['wine', TASM, '-Mx', '-t', '-m', '-D__WIN32__', 'C0NTD.ASM,C0NTD.OBJ;'], work / 'C0NTD.LOG', environment(), work)
    run(['wine', bcc32, '-c', '-X', '-OS', '-k-', '-D_MT', '-WM', '-w', '-w-sig', '-I' + win(BCINC), 'XXV.CPP'],
        work / 'XXV.LOG', environment(), work)
    library = work / 'cw32mti.lib'
    library.write_bytes((BC / 'LIB/cw32mti.lib').read_bytes())
    #   TLIB adds at the end: take the modules after XXV out, and put all back in the old order
    run(['wine', TLIB, library.name, '/C', '/0', *(f'-*{m}' for m in AFTER_XXV), '-XXV'], work / 'TLIB1.LOG', environment(), work)
    run(['wine', TLIB, library.name, '/C', '/0', '+XXV', *(f'+{m}' for m in AFTER_XXV)], work / 'TLIB2.LOG', environment(), work)
    print('runtime: C0NTD assembled, XXV compiled and put in the library')
    return work / 'C0NTD.OBJ', library


def main():
    mode, extra = (sys.argv[1] if len(sys.argv) > 1 else ''), sys.argv[2:]
    check_inputs()
    stop_wine()
    for d in [REF, OBJ, OUT] + ([] if mode else [PREFIX]): shutil.rmtree(d, ignore_errors=True)
    for d in (REF, OBJ, OUT): d.mkdir()
    extract(REF)
    (OBJ / 'GALQM.H').write_bytes(message_header(REF / MSGFILE).encode('ascii'))
    if not (PREFIX / 'system.reg').exists():
        PREFIX.mkdir(exist_ok=True)
        run(['wineboot', '-u'], OUT / 'WINEBOOT.LOG', environment(False))
        stop_wine()
    subprocess.Popen(['wineserver', '-p'], env=environment(), stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1)
    try:
        for unit in UNITS:
            warnings = run(['wine', BC / 'BIN/bcc32.exe', *FLAGS, *extra, *('-I' + win(d) for d in
                            (OBJ, SRC, INC, BCINC)), '-o' + win(OBJ / f'{unit}.OBJ'), win(SRC / f'{unit}.C')],
                           OBJ / f'{unit}.LOG', environment())
            print(f'{unit}: compiled, {len(warnings)} warnings')
            for w in warnings: print('   ', w.replace(win(HERE), '').strip())
        if mode == 'try': return 0
        startup, cw32mti = runtime()
        libraries = [cw32mti, BC / 'LIB/import32.lib', LIB / 'wgserver.lib', LIB / 'galgsbl.lib']
        objects = [startup, *(OBJ / f'{u}.OBJ' for u in UNITS)]
        (OUT / 'LINK.RSP').write_text(f'{LINK_FLAGS} ' + ' +\n'.join(map(win, objects)) + f',{win(OUT / DLL)},'
                                      f'{win(OUT / "GALQFM.MAP")},+\n' + ' +\n'.join(map(win, libraries)) + '\n')
        run(['wine', BC / 'BIN/tlink32.exe', '@' + win(OUT / 'LINK.RSP')], OUT / 'LINK.LOG', environment())
        print('TLINK32: exit 0')
    finally:
        stop_wine()
    return subprocess.run([sys.executable, '-B', str(HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())
