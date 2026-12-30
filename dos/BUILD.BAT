@echo off
rem Native DOS build script for quest-for-magic (GALQFM.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC_DIR=C:\BC31
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB
rem   set PHAR_DIR=C:\PHARLAP

if "%BC_DIR%"=="" set BC_DIR=C:\BC31
if "%WG_INC%"=="" set WG_INC=C:\WGSDEV\INC
if "%WG_LIB%"=="" set WG_LIB=C:\WGSDEV\LIB
if "%PHAR_DIR%"=="" set PHAR_DIR=C:\PHARLAP

if not exist obj mkdir obj
if not exist out mkdir out

echo Building DOS target GALQFM.DLL using %BC_DIR%\BIN\BCC.EXE ...
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QM.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMCMDS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMINTER.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMIROUS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMITEMS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMROOMS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMSIMP.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMSPCL.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMSPELLS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMSPLUTL.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -Isrc -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj src\QMUTL.C
if errorlevel 1 goto fail

%BC_DIR%\BIN\TLINK.EXE /Tw /c /C /m /n obj\QM.obj + obj\QMCMDS.obj + obj\QMINTER.obj + obj\QMIROUS.obj + obj\QMITEMS.obj + obj\QMROOMS.obj + obj\QMSIMP.obj + obj\QMSPCL.obj + obj\QMSPELLS.obj + obj\QMSPLUTL.obj + obj\QMUTL.obj, out\GALQFM.DLL, out\GALQFM.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC_DIR%\LIB\cl.lib
if errorlevel 1 goto fail
echo SUCCESS: Built out\GALQFM.DLL
goto end

:fail
echo ERROR: DOS build of GALQFM.DLL failed.
exit /b 1

:end
