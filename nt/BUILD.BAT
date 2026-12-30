@echo off
rem Native Windows NT (Win32) build script for quest-for-magic (galqfm.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC5_DIR=C:\BC5
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB

if "%BC5_DIR%"=="" set BC5_DIR=C:\BC5
if "%WG_INC%"=="" set WG_INC=vendor\inc
if "%WG_LIB%"=="" set WG_LIB=vendor\lib

if not exist obj mkdir obj
if not exist out mkdir out

echo Building NT target galqfm.DLL using %BC5_DIR%\BIN\BCC32.EXE ...
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QM.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMCMDS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMINTER.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMIROUS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMITEMS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMROOMS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMSIMP.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMSPCL.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMSPELLS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMSPLUTL.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -c -w- -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Od -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\QMUTL.C
if errorlevel 1 goto fail

echo Generating TLINK32 response file obj\link32.rsp ...
echo -m -n -s -Tpd -c -w-inq %BC5_DIR%\LIB\c0d32.obj + > obj\link32.rsp
echo obj\QM.obj + >> obj\link32.rsp
echo obj\QMCMDS.obj + >> obj\link32.rsp
echo obj\QMINTER.obj + >> obj\link32.rsp
echo obj\QMIROUS.obj + >> obj\link32.rsp
echo obj\QMITEMS.obj + >> obj\link32.rsp
echo obj\QMROOMS.obj + >> obj\link32.rsp
echo obj\QMSIMP.obj + >> obj\link32.rsp
echo obj\QMSPCL.obj + >> obj\link32.rsp
echo obj\QMSPELLS.obj + >> obj\link32.rsp
echo obj\QMSPLUTL.obj + >> obj\link32.rsp
echo obj\QMUTL.obj + >> obj\link32.rsp
echo , out\galqfm.DLL, out\galqfm.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC5_DIR%\LIB\import32.lib %BC5_DIR%\LIB\cw32mti.lib >> obj\link32.rsp
%BC5_DIR%\BIN\TLINK32.EXE @obj\link32.rsp
if errorlevel 1 goto fail
echo SUCCESS: Built out\galqfm.DLL
goto end

:fail
echo ERROR: NT build of galqfm.DLL failed.
exit /b 1

:end
