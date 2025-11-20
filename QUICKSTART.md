# Quick Start Guide

## Installation

### Step 1: Prerequisites

**Windows Requirements:**
- Windows Vista or later (Windows 10/11 recommended)
- Administrator privileges (for full functionality)

**Compiler (choose one):**

**Option A: MinGW-w64**
```bash
# Download from: https://www.mingw-w64.org/downloads/
# Or install via Chocolatey:
choco install mingw

# Verify installation:
gcc --version
```

**Option B: Visual Studio**
```bash
# Download Visual Studio 2019/2022 Community (free)
# https://visualstudio.microsoft.com/downloads/

# During installation, select:
# - Desktop development with C++
# - Windows 10/11 SDK
```

### Step 2: Download Source Code

```bash
# Clone or download the project
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"
```

### Step 3: Build

**Method 1: MinGW (Recommended for beginners)**
```bash
# Simply double-click:
build_mingw.bat

# Or from command prompt:
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"
build_mingw.bat
```

**Method 2: Visual Studio**
```bash
# Double-click:
build_msvc.bat

# Or from Developer Command Prompt:
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"
build_msvc.bat
```

**Method 3: Makefile (MinGW)**
```bash
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"
make
```

### Step 4: Run

```bash
# From command prompt:
bin\TaskManager.exe

# Or right-click bin\TaskManager.exe → Run as administrator
```

## Basic Usage

### 1. View Processes

**Steps:**
1. Launch TaskManager.exe
2. Default view shows **Processes** tab
3. See list of running processes with:
   - PID (Process ID)
   - Name
   - CPU usage
   - Memory usage
   - Thread count

**Actions:**
- Click column headers to sort
- Select process + click "Kill Process" to terminate
- Click "Refresh" to manually update list

### 2. Monitor CPU

**Steps:**
1. Click **CPU Usage** tab
2. View real-time CPU graph
3. Graph shows last 60 seconds
4. Current percentage displayed at top

**Reading the Graph:**
- Green line = CPU usage over time
- Y-axis = 0-100%
- X-axis = Time (60 seconds)
- Grid lines every 25%

### 3. Check Memory

**Steps:**
1. Click **Memory** tab
2. View statistics:
   - Total physical RAM
   - Used memory
   - Available memory
   - Usage percentage
3. See top memory-consuming processes

**Color Codes:**
- **Green bar**: < 50% usage (healthy)
- **Orange bar**: 50-80% usage (moderate)
- **Red bar**: > 80% usage (high)

### 4. Analyze Disk

**Steps:**
1. Click **Disk Analyzer** tab
2. Select drive from dropdown (C:\, D:\, etc.)
3. Click **"Analyze Disk"**
4. Wait for analysis (progress bar shows status)
5. View results:
   - Fragmentation percentage
   - Pie chart (Red = fragmented, Green = optimized)
   - List of most fragmented files

**Tips:**
- Analysis can take 5-30 minutes depending on drive size
- Close other applications for faster analysis
- Run as administrator for complete results

## Common Tasks

### Kill a Process

```
1. Go to Processes tab
2. Find process in list
3. Click on process to select it
4. Click "Kill Process" button
5. Confirm in dialog box
```

**Note:** Some system processes cannot be killed (requires admin).

### Export Data (Manual Method)

Since auto-export isn't built-in yet, you can:

**CPU/Memory Stats:**
1. Take screenshot (Win + Shift + S)
2. Or use Windows Snipping Tool

**Process List:**
1. Select process
2. Manually copy information
3. Paste into text editor

### Troubleshooting

**Problem: "Access Denied" when killing process**

Solution:
- Right-click TaskManager.exe
- Select "Run as administrator"
- Try again

**Problem: Disk analysis shows "Access Denied"**

Solution:
- Close all programs using the drive
- Run as administrator
- Check drive isn't encrypted/protected

**Problem: CPU graph is blank**

Solution:
- Wait 5-10 seconds for data collection
- Check Windows Performance Counter service:
  ```
  services.msc → Performance Logs & Alerts → Running
  ```
- Restart application

**Problem: Application crashes on startup**

Solution:
- Check Windows version (Vista+)
- Verify all DLLs present:
  - comctl32.dll
  - pdh.dll
  - psapi.dll
- Reinstall Visual C++ Redistributable

**Problem: Build errors**

Solution:
```bash
# Clean build directory
make clean
# Or manually:
rmdir /S /Q build
rmdir /S /Q bin

# Rebuild
make
```

## Keyboard Shortcuts

| Key | Action |
|-----|--------|
| **F5** | Refresh current view |
| **Alt+F4** | Close application |
| **Ctrl+Tab** | Switch tabs (if implemented) |
| **Delete** | Kill selected process |

## Tips & Best Practices

### Performance
- Don't run multiple instances simultaneously
- Close application when not needed (uses ~1% CPU)
- Disk analysis is I/O intensive - avoid during backups

### Accuracy
- CPU/Memory stats refresh every 1 second
- First few seconds may show inaccurate data (normal)
- Compare with Windows Task Manager for verification

### Disk Analysis
- **Best time to analyze**: When system is idle
- **SSD drives**: Fragmentation is less critical (by design)
- **HDD drives**: >10% fragmentation may affect performance
- **Recommended**: Analyze monthly

### Security
- Always run from trusted source only
- Requires admin for full functionality
- Does not send any data over network
- No telemetry or logging (privacy-friendly)

## Command Line Options

Currently, no command-line options are supported. Future versions may include:
```bash
TaskManager.exe --minimize     # Start minimized
TaskManager.exe --tab=cpu      # Open specific tab
TaskManager.exe --analyze=C:   # Auto-analyze drive
```

## Configuration

Configuration is currently hard-coded. To modify:

**Refresh Interval:**
Edit `src/common.h`:
```c
#define REFRESH_INTERVAL 1000  // Change to desired ms (e.g., 500 = 0.5 sec)
```

**Graph History Length:**
Edit `src/common.h`:
```c
#define MAX_GRAPH_POINTS 60  // Change to desired number of points
```

**Rebuild after changes:**
```bash
make clean
make
```

## Getting Help

### Documentation
- `README.md` - Comprehensive guide
- `ARCHITECTURE.md` - Technical details
- `API_REFERENCE.md` - API documentation (if available)

### Online Resources
- Windows API Documentation: https://docs.microsoft.com/en-us/windows/win32/
- MinGW-w64: https://www.mingw-w64.org/
- Visual Studio: https://visualstudio.microsoft.com/

### Reporting Issues
When reporting issues, include:
1. Windows version (winver)
2. Compiler used (MinGW/MSVC)
3. Error message (screenshot)
4. Steps to reproduce
5. Application version

## Advanced Usage

### Running from Command Prompt

```bash
# Navigate to directory
cd "d:\WEBD\Projects\Task Manager & Disk Defrager"

# Run with output redirect (for debugging)
bin\TaskManager.exe > log.txt 2>&1
```

### Debug Mode Build

For developers:
```bash
# MinGW debug build
gcc -g -DDEBUG ... (add to build_mingw.bat)

# MSVC debug build
cl /Zi /Od ... (add to build_msvc.bat)
```

### Profiling

To check performance:
```bash
# Windows Performance Analyzer
# Attach to TaskManager.exe process
# Monitor CPU/Memory usage over time
```

## Uninstallation

Simply delete the folder:
```bash
rmdir /S /Q "d:\WEBD\Projects\Task Manager & Disk Defrager"
```

No registry entries or system files are modified.

---

**Quick Start Version**: 1.0  
**Last Updated**: 2025-11-20

For more details, see `README.md`
