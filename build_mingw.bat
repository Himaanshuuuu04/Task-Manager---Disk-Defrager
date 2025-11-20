@echo off
REM Build script for MinGW GCC

echo Building Windows Task Manager Clone...
echo.

REM Check if directories exist
if not exist build mkdir build
if not exist bin mkdir bin

REM Compile source files
echo Compiling main.c...
gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 -c src/main.c -o build/main.o

echo Compiling gui.c...
gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 -c src/gui.c -o build/gui.o

echo Compiling process.c...
gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 -c src/process.c -o build/process.o

echo Compiling cpu_monitor.c...
gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 -c src/cpu_monitor.c -o build/cpu_monitor.o

echo Compiling memory_monitor.c...
gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 -c src/memory_monitor.c -o build/memory_monitor.o

echo Compiling disk_analyzer.c...
gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 -c src/disk_analyzer.c -o build/disk_analyzer.o

REM Link
echo.
echo Linking...
gcc -mwindows -o bin/TaskManager.exe build/main.o build/gui.o build/process.o build/cpu_monitor.o build/memory_monitor.o build/disk_analyzer.o -lcomctl32 -lpsapi -lpdh -ldwmapi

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
