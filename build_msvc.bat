@echo off
REM Build script for Visual Studio (MSVC)

echo Building Windows Task Manager Clone with MSVC...
echo.

REM Set up Visual Studio environment
REM Adjust path if your VS installation is different
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Check if directories exist
if not exist build mkdir build
if not exist bin mkdir bin

REM Compile and link
echo Compiling and linking...
cl /W4 /O2 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0600 ^
   /Fe"bin\TaskManager.exe" ^
   src\main.c src\gui.c src\process.c src\cpu_monitor.c src\memory_monitor.c src\disk_analyzer.c ^
   /link /SUBSYSTEM:WINDOWS ^
   comctl32.lib psapi.lib pdh.lib dwmapi.lib user32.lib gdi32.lib

REM Move object files to build directory
if exist *.obj move *.obj build\ >nul 2>&1

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Executable: bin\TaskManager.exe
    echo.
    echo Run with: bin\TaskManager.exe
) else (
    echo.
    echo Build failed!
)

pause
