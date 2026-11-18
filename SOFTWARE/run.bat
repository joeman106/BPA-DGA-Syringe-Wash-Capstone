@echo off
rem Builds the desktop simulator (env:native) and runs it.
rem Usage: run.bat   (from any folder, or double-click)
rem Needs PlatformIO (VS Code extension) and MSYS2 UCRT64 gcc + SDL2 on PATH.

setlocal
cd /d "%~dp0"

rem Detect double-click so the window stays open on failure.
set "INTERACTIVE="
echo %cmdcmdline% | find /i "%~0" >nul && set "INTERACTIVE=1"

rem Find the PlatformIO CLI: the extension's copy first, then PATH.
set "PIO=%USERPROFILE%\.platformio\penv\Scripts\pio.exe"
if not exist "%PIO%" (
    where pio >nul 2>&1 && (set "PIO=pio") || (
        echo [run.bat] ERROR: PlatformIO CLI not found. Install the PlatformIO IDE extension in VS Code.
        set "RC=1" & goto :fail
    )
)

where gcc >nul 2>&1 || (
    echo [run.bat] ERROR: gcc not found on PATH. Add ^<msys2^>\ucrt64\bin to PATH, see README.
    set "RC=1" & goto :fail
)

echo [run.bat] Building simulator...
"%PIO%" run -e native
set "RC=%ERRORLEVEL%"
if not "%RC%"=="0" (
    echo.
    echo [run.bat] BUILD FAILED ^(exit code %RC%^). See errors above.
    goto :fail
)

echo [run.bat] Running simulator...
".pio\build\native\program.exe"
set "RC=%ERRORLEVEL%"
if not "%RC%"=="0" (
    echo.
    echo [run.bat] SIMULATOR EXITED WITH ERROR ^(exit code %RC%^).
    goto :fail
)

echo [run.bat] Simulator closed.
exit /b 0

:fail
if defined INTERACTIVE pause
exit /b %RC%
