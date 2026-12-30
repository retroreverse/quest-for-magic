"""Stage the inputs of the GALQFM.DLL (Quest for Magic, The Major BBS 6, 1992-09-15) build in obj/ and ref/.

The sources come from src/.  Compiler options are those of the Major BBS 6.2 SDK's MAKDLL.CFG, link options those of
the vendor's GALQFM.LNK.  Every other input is a genuine vendor file that DOS reads from the build kit (K:, see dos.py).
"""
import subprocess, tempfile, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ, REF = HERE / 'src', HERE / 'obj', HERE / 'ref'
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Quest for Magic/'
               'Quest for Magic - GALQFM unknown (1992-09-15) DOS [0c57d9].zip')
SOURCES = ARCHIVE.with_name('Quest for Magic Source Code.zip')
DLL, MSGFILE = 'GALQFM.DLL', 'GALQM.MSG'
SHA = '8d432452d0733e62e187338127c52e78d629c70895a8f1e11c2efb1e9acc9a15'
OBJECTS = 'QM QMCMDS QMINTER QMIROUS QMITEMS QMROOMS QMSIMP QMSPCL QMSPELLS QMSPLUTL QMUTL'.split()    # GALQFM.LNK
CFG = ['-2 -P-c -d -mh! -h -Tt', '-O -DTSC_C -DPHARLAP -K -c', '-O -Ob -Oe -Os -k- -Ol -Op',
       '-weas -wpin -wamb -wamp -wdef -wnod -w-pro', '-wstv -wuse -wcln -wsig -wucp -g255',
       r'-I.;K:\BBSV6\SRC;K:\BC31\INCLUDE;K:\RUN286\INC']
START = r'K:\RUN286\BC3\LIB\C0PHDLL'
LIBS = [r'K:\RUN286\BC3\LIB\PHAPI', r'K:\BBSV6\DLIB\GALIMP', r'K:\BBSV6\DLIB\GSBLIMP']


def member(name):
    """One file of the inner galqfm.zip, straight from the release archive (read only)."""
    with zipfile.ZipFile(ARCHIVE) as outer, tempfile.TemporaryDirectory(dir=HERE) as d:
        inner = Path(d) / 'galqfm.zip'                   # its files are imploded, which zipfile cannot read
        inner.write_bytes(outer.read(inner.name))
        return subprocess.run(['unzip', '-p', str(inner), name], check=True, capture_output=True).stdout


def put(name, lines):
    (OBJ / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def main():
    """Fill ref/ and obj/: the original, the sources, the release's message file, batch files."""
    REF.mkdir(exist_ok=True)
    original = member(DLL)
    assert sha256(original).hexdigest() == SHA, 'not the 1992 DLL'
    (REF / DLL).write_bytes(original)
    (OBJ / MSGFILE).write_bytes(member(MSGFILE))         # BBSMSX makes the message numbers, GALQM.H, of it
    with zipfile.ZipFile(SOURCES) as z:                  # src/ is the vendor's own source, unchanged
        for f in sorted(SRC.iterdir()): assert f.read_bytes() == z.read(f.name), f'{f.name} was changed'
    for f in SRC.iterdir(): (OBJ / f.name).write_bytes(f.read_bytes())
    put('CC.CFG', CFG)
    put('BUILD.LNK', [START + ' +'] + [o + ' +' for o in OBJECTS[:-1]] + [
        OBJECTS[-1], DLL, 'GALQFM.MAP', ' '.join(LIBS) + ' /Twd /s /n', r'K:\BBSV6\DLIB\NODEF'])
    put('RUN.BAT', ['@echo off', r'path k:\bc31\bin', r'k:\bbsv6\bbsmsx GALQM > MSX.LOG'] +
        [f'bcc +CC.CFG {o}.C > {o}.LOG' for o in OBJECTS] +
        ['tlink @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto done', 'echo ok > LINK.OK', ':done', 'exit'])
