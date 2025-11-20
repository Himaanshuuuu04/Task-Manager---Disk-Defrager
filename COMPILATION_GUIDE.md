# 🔨 Complete Compilation Guide

This guide covers every possible way to compile the Windows Task Manager Clone project.

---

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Method 1: MinGW GCC (Recommended for Beginners)](#method-1-mingw-gcc)
3. [Method 2: Visual Studio Command Line](#method-2-visual-studio-command-line)
4. [Method 3: Visual Studio IDE](#method-3-visual-studio-ide)
5. [Method 4: GNU Make](#method-4-gnu-make)
6. [Method 5: Manual Compilation](#method-5-manual-compilation)
7. [Method 6: CMake (Advanced)](#method-6-cmake-advanced)
8. [Troubleshooting](#troubleshooting)
9. [Verification](#verification)

---

## Prerequisites

### System Requirements
- **OS**: Windows Vista or later (Windows 10/11 recommended)
- **RAM**: 2 GB minimum
- **Disk**: 500 MB free space
- **Privileges**: Administrator (for full functionality)

### Choose Your Compiler

**Option A: MinGW-w64 (Free, Simple)**
```bash
# Download from: https://www.mingw-w64.org/downloads/
# Or install via Chocolatey:
choco install mingw

# Or via MSYS2:
pacman -S mingw-w64-x86_64-gcc
```

**Option B: Visual Studio (Free, Powerful)**
```bash
# Download VS 2019/2022 Community (free):
# https://visualstudio.microsoft.com/downloads/

# During installation, select:
# ☑ Desktop development with C++
# ☑ Windows 10/11 SDK
```

---

## Method 1: MinGW GCC

### Step-by-Step

**1. Install MinGW-w64**
```bash
# Verify installation
gcc --version
# Should show: gcc (MinGW-W64 ...) version x.x.x
```

**2. Navigate to Project**
```bash
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"
```

**3. Build Using Batch Script**
```bash
# Simply double-click build_mingw.bat
# Or run from command prompt:
build_mingw.bat
```

**4. Run**
```bash
bin\TaskManager.exe
```

### Manual MinGW Build

If batch script doesn't work:

```bash
# Create directories
mkdir build
mkdir bin

# Compile each source file
gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 ^
    -c src/main.c -o build/main.o

gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 ^
    -c src/gui.c -o build/gui.o

gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 ^
    -c src/process.c -o build/process.o

gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 ^
    -c src/cpu_monitor.c -o build/cpu_monitor.o

gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 ^
    -c src/memory_monitor.c -o build/memory_monitor.o

gcc -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600 ^
    -c src/disk_analyzer.c -o build/disk_analyzer.o

# Link
gcc -mwindows -o bin/TaskManager.exe ^
    build/main.o build/gui.o build/process.o ^
    build/cpu_monitor.o build/memory_monitor.o build/disk_analyzer.o ^
    -lcomctl32 -lpsapi -lpdh -ldwmapi
```

---

## Method 2: Visual Studio Command Line

### Step-by-Step

**1. Open Developer Command Prompt**
- Start Menu → Visual Studio 2022 → Developer Command Prompt
- Or run: `C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat`

**2. Navigate to Project**
```bash
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"
```

**3. Build Using Batch Script**
```bash
build_msvc.bat
```

**4. Run**
```bash
bin\TaskManager.exe
```

### Manual MSVC Build

If batch script doesn't work:

```bash
# Create directories
mkdir build
mkdir bin

# Compile and link in one command
cl /W4 /O2 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0600 ^
   /Fe"bin\TaskManager.exe" ^
   src\main.c src\gui.c src\process.c ^
   src\cpu_monitor.c src\memory_monitor.c src\disk_analyzer.c ^
   /link /SUBSYSTEM:WINDOWS ^
   comctl32.lib psapi.lib pdh.lib dwmapi.lib user32.lib gdi32.lib

# Move object files
move *.obj build\
```

---

## Method 3: Visual Studio IDE

### Step-by-Step

**1. Open Project**
- Launch Visual Studio
- File → Open → Project/Solution
- Navigate to `d:\WEBD\Projects\Task Manager & Disk Defrager`
- Select `TaskManager.vcxproj`

**2. Select Configuration**
- Toolbar: Set to **Release** | **x64**
- (Or Debug for development)

**3. Build**
- Build → Build Solution (Ctrl+Shift+B)
- Or right-click project → Build

**4. Run**
- Debug → Start Without Debugging (Ctrl+F5)
- Or: `bin\x64\Release\TaskManager.exe`

### Creating New VS Project (Alternative)

If .vcxproj doesn't work:

1. **Create New Project**
   - File → New → Project
   - Select: "Windows Desktop Application"
   - Name: TaskManager
   - Location: Project folder

2. **Add Files**
   - Right-click project → Add → Existing Item
   - Add all .c and .h files from src/

3. **Configure Properties**
   - Right-click project → Properties
   - Configuration: All Configurations
   - Platform: All Platforms
   
   **C/C++ → General:**
   - Additional Include Directories: `$(ProjectDir)src`
   
   **C/C++ → Preprocessor:**
   - Preprocessor Definitions: Add
     ```
     UNICODE;_UNICODE;_WIN32_WINNT=0x0600
     ```
   
   **Linker → System:**
   - SubSystem: Windows (/SUBSYSTEM:WINDOWS)
   
   **Linker → Input:**
   - Additional Dependencies: Add
     ```
     comctl32.lib;psapi.lib;pdh.lib;dwmapi.lib
     ```

4. **Build**
   - Build → Build Solution

---

## Method 4: GNU Make

### Step-by-Step

**1. Install Make**
```bash
# If using MinGW-w64:
# Make should be included as mingw32-make

# Or install via Chocolatey:
choco install make
```

**2. Navigate to Project**
```bash
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"
```

**3. Build**
```bash
# Using standard make
make

# Or using MinGW make
mingw32-make
```

**4. Run**
```bash
make run
```

**5. Clean**
```bash
make clean
```

### Makefile Targets

```bash
make          # Build project (default)
make all      # Same as make
make clean    # Remove build artifacts
make run      # Build and run
make install  # Install to Program Files (admin required)
make help     # Show available targets
```

---

## Method 5: Manual Compilation

For maximum control or troubleshooting:

### Step 1: Create Directories
```bash
mkdir build
mkdir bin
```

### Step 2: Compile Each Module

**Common flags for all files:**
```
-Wall -Wextra -O2 -std=c11
-DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600
```

**Compile commands:**
```bash
gcc [flags] -c src/main.c -o build/main.o
gcc [flags] -c src/gui.c -o build/gui.o
gcc [flags] -c src/process.c -o build/process.o
gcc [flags] -c src/cpu_monitor.c -o build/cpu_monitor.o
gcc [flags] -c src/memory_monitor.c -o build/memory_monitor.o
gcc [flags] -c src/disk_analyzer.c -o build/disk_analyzer.o
```

### Step 3: Link

```bash
gcc -mwindows -o bin/TaskManager.exe \
    build/main.o \
    build/gui.o \
    build/process.o \
    build/cpu_monitor.o \
    build/memory_monitor.o \
    build/disk_analyzer.o \
    -lcomctl32 -lpsapi -lpdh -ldwmapi
```

---

## Method 6: CMake (Advanced)

If you prefer CMake, create `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.10)
project(TaskManager C)

set(CMAKE_C_STANDARD 11)

# Add definitions
add_definitions(-DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600)

# Source files
set(SOURCES
    src/main.c
    src/gui.c
    src/process.c
    src/cpu_monitor.c
    src/memory_monitor.c
    src/disk_analyzer.c
)

# Executable
add_executable(TaskManager WIN32 ${SOURCES})

# Link libraries
target_link_libraries(TaskManager
    comctl32
    psapi
    pdh
    dwmapi
)
```

**Build with CMake:**
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

---

## Troubleshooting

### Problem: "gcc: command not found"

**Solution:**
- MinGW not installed or not in PATH
- Install MinGW: https://www.mingw-w64.org/
- Add to PATH: `C:\MinGW\bin` (or your install location)

### Problem: "cl: command not found"

**Solution:**
- Visual Studio not installed or environment not set
- Run from "Developer Command Prompt for VS"
- Or run: `"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"`

### Problem: "Cannot open pdh.lib"

**Solution:**
- Windows SDK not installed
- In Visual Studio Installer → Modify → Add Windows 10/11 SDK

### Problem: "LINK : fatal error LNK1104: cannot open file 'comctl32.lib'"

**Solution:**
- SDK libraries not in path
- Ensure Visual Studio Desktop Development with C++ is installed

### Problem: "undefined reference to `PdhOpenQuery'"

**Solution:**
- Missing library link: `-lpdh`
- Check your link command includes all libraries

### Problem: "error: 'PROCESS_MEMORY_COUNTERS_EX' undeclared"

**Solution:**
- Missing Windows version define
- Add: `-D_WIN32_WINNT=0x0600`

### Problem: Build succeeds but exe crashes immediately

**Solution:**
- Missing DLLs
- Run from correct directory (project root)
- Ensure comctl32.dll, pdh.dll, psapi.dll are available (usually are)

### Problem: "Access is denied" when running

**Solution:**
- Antivirus blocking
- Run as administrator
- Add exception in antivirus

---

## Verification

### Check Build Success

**Files created:**
```
build/
  ├── main.o
  ├── gui.o
  ├── process.o
  ├── cpu_monitor.o
  ├── memory_monitor.o
  └── disk_analyzer.o

bin/
  └── TaskManager.exe
```

### Test Executable

**1. Basic Test:**
```bash
bin\TaskManager.exe
```
Should open main window with 4 tabs.

**2. Functionality Test:**
- Processes tab should list processes
- CPU tab should show graph
- Memory tab should show stats
- Disk tab should allow drive selection

**3. Administrator Test:**
Right-click bin\TaskManager.exe → Run as administrator
- Should be able to kill system processes
- Disk analysis should work fully

---

## Build Comparison

| Method | Difficulty | Speed | IDE Support | Recommended For |
|--------|-----------|-------|-------------|-----------------|
| MinGW batch | ⭐ Easy | Fast | No | Beginners, quick builds |
| MSVC batch | ⭐⭐ Easy | Fast | No | Windows developers |
| VS IDE | ⭐⭐ Easy | Medium | Yes | Full development |
| GNU Make | ⭐⭐⭐ Medium | Fast | No | Unix-style builds |
| Manual | ⭐⭐⭐⭐ Hard | Slow | No | Learning, debugging |
| CMake | ⭐⭐⭐⭐ Hard | Medium | Some | Cross-platform |

---

## Optimization Flags

### Debug Build (Development)
```bash
gcc -g -Og -DDEBUG ...
# -g: Debug symbols
# -Og: Optimize for debugging
# -DDEBUG: Define DEBUG macro
```

### Release Build (Production)
```bash
gcc -O2 -DNDEBUG ...
# -O2: Optimize for speed
# -DNDEBUG: Disable assertions
```

### Maximum Optimization
```bash
gcc -O3 -march=native -flto ...
# -O3: Aggressive optimization
# -march=native: CPU-specific optimizations
# -flto: Link-time optimization
```

### Size Optimization
```bash
gcc -Os -s ...
# -Os: Optimize for size
# -s: Strip symbols
```

---

## Cross-Compilation

### 32-bit on 64-bit Windows

**MinGW:**
```bash
gcc -m32 ... -o bin/TaskManager32.exe
```

**MSVC:**
```bash
# Use x86 Developer Command Prompt
cl ... /Fe"bin\TaskManager32.exe"
```

### 64-bit on 64-bit Windows (default)

**MinGW:**
```bash
gcc -m64 ... -o bin/TaskManager64.exe
```

**MSVC:**
```bash
# Use x64 Developer Command Prompt
cl ... /Fe"bin\TaskManager64.exe"
```

---

## Automated Build Script (PowerShell)

Save as `build.ps1`:

```powershell
# Clean
Remove-Item -Recurse -Force build, bin -ErrorAction SilentlyContinue

# Create directories
New-Item -ItemType Directory -Force build, bin | Out-Null

# Compile
$sources = @('main', 'gui', 'process', 'cpu_monitor', 'memory_monitor', 'disk_analyzer')
$flags = '-Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600'

foreach ($src in $sources) {
    Write-Host "Compiling $src.c..."
    gcc $flags.Split() -c "src/$src.c" -o "build/$src.o"
}

# Link
Write-Host "Linking..."
gcc -mwindows -o bin/TaskManager.exe build/*.o -lcomctl32 -lpsapi -lpdh -ldwmapi

Write-Host "Build complete: bin\TaskManager.exe"
```

**Run:**
```powershell
.\build.ps1
```

---

## Summary

**Easiest**: Use `build_mingw.bat` or `build_msvc.bat`  
**Most Flexible**: GNU Make with Makefile  
**Best for Development**: Visual Studio IDE  
**Most Portable**: CMake (if configured)

**Recommended for most users**: MinGW batch script (`build_mingw.bat`)

---

**Last Updated**: 2025-11-20  
**Tested On**: Windows 10/11, MinGW-w64 13.1, VS 2022
