# Windows Task Manager Clone with Disk Fragmentation Analyzer

A fully functional Windows Task Manager clone written in pure C using Win32 APIs, featuring process management, CPU monitoring, memory tracking, and an advanced disk fragmentation analyzer.

## 📋 Features

### 1. **Process Manager**
- Lists all running processes in real-time
- Displays process details:
  - Process ID (PID)
  - Process name
  - CPU usage percentage
  - Memory consumption
  - Thread count
- Kill/terminate processes with proper error handling
- Sortable process list
- Auto-refresh every second

### 2. **Real-Time CPU Monitor**
- Live CPU usage graph using GDI rendering
- Historical data visualization (60-second window)
- Percentage display with color-coded graph
- Uses Windows Performance Data Helper (PDH) API
- Grid lines for easy reading

### 3. **Memory Usage Viewer**
- Total physical RAM display
- Available and used memory statistics
- Usage percentage with color-coded bar
- Top memory-consuming processes
- Real-time memory statistics

### 4. **Disk Fragmentation Analyzer** ⭐ NEW
- **Comprehensive disk analysis**:
  - Scans entire drive for fragmented files
  - Calculates fragmentation percentage
  - Identifies fragmented files and fragment counts
  - Displays total/free/fragmented clusters
- **Low-level Windows APIs**:
  - `FSCTL_GET_VOLUME_BITMAP` - Cluster mapping
  - `FSCTL_GET_RETRIEVAL_POINTERS` - File extent analysis
  - `DeviceIoControl` - Direct disk I/O
- **Visual representation**:
  - Pie chart showing fragmentation level (GDI)
  - Color-coded: Green (healthy), Red (fragmented)
  - Progress bar during analysis
  - List of top fragmented files
- **Analysis-only** - No defragmentation performed

## 🏗️ Architecture

### Module Structure

```
TaskManager/
├── src/
│   ├── common.h           # Shared definitions, structures, global state
│   ├── main.c             # Application entry point, initialization
│   ├── gui.h/gui.c        # Win32 GUI implementation
│   ├── process.h/process.c          # Process enumeration & management
│   ├── cpu_monitor.h/cpu_monitor.c  # CPU monitoring with PDH
│   ├── memory_monitor.h/memory_monitor.c  # Memory statistics
│   └── disk_analyzer.h/disk_analyzer.c    # Disk fragmentation analysis
├── build/                 # Object files (generated)
├── bin/                   # Executable (generated)
├── Makefile              # GNU Make build file
├── build_mingw.bat       # MinGW build script
├── build_msvc.bat        # Visual Studio build script
└── README.md             # This file
```

### Data Flow

```
┌─────────────────────────────────────────────┐
│              main.c                          │
│   - Initialize all modules                   │
│   - Create main window                       │
│   - Message loop                             │
└──────────────┬──────────────────────────────┘
               │
               ▼
┌─────────────────────────────────────────────┐
│              gui.c                           │
│   - Window procedures                        │
│   - Tab control management                   │
│   - Event handling                           │
│   - UI updates                               │
└──┬──────┬──────┬──────┬────────────────────┘
   │      │      │      │
   ▼      ▼      ▼      ▼
┌──────┐ ┌─────┐ ┌────┐ ┌──────────────┐
│Process│ │CPU  │ │Mem │ │Disk Analyzer │
│Monitor│ │Mon. │ │Mon.│ │              │
└───┬───┘ └──┬──┘ └─┬──┘ └──────┬───────┘
    │        │      │           │
    ▼        ▼      ▼           ▼
┌────────────────────────────────────────┐
│        Windows APIs                     │
│  - CreateToolhelp32Snapshot             │
│  - PDH (Performance Data Helper)        │
│  - GlobalMemoryStatusEx                 │
│  - DeviceIoControl (FSCTL_*)            │
└────────────────────────────────────────┘
```

## 🔧 Compilation Instructions

### Prerequisites
- **Windows OS** (Windows Vista or later)
- **Compiler** (choose one):
  - MinGW-w64 GCC
  - Microsoft Visual Studio 2019/2022
  - Clang for Windows

### Method 1: MinGW GCC

**Install MinGW:**
```bash
# Download from: https://www.mingw-w64.org/
# Or use package manager:
choco install mingw
```

**Build:**
```bash
# Using Makefile
make

# Or using batch script
build_mingw.bat

# Run
bin\TaskManager.exe
```

### Method 2: Visual Studio (MSVC)

**Requirements:**
- Visual Studio 2019 or 2022
- Windows SDK

**Build:**
```bash
# Using batch script (automatically sets up VS environment)
build_msvc.bat

# Or manually with Developer Command Prompt:
cl /W4 /O2 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0600 ^
   /Fe"bin\TaskManager.exe" ^
   src\main.c src\gui.c src\process.c src\cpu_monitor.c ^
   src\memory_monitor.c src\disk_analyzer.c ^
   /link /SUBSYSTEM:WINDOWS ^
   comctl32.lib psapi.lib pdh.lib dwmapi.lib user32.lib gdi32.lib

# Run
bin\TaskManager.exe
```

### Method 3: Visual Studio IDE

1. Open Visual Studio
2. Create new project: **Windows Desktop Application (C)**
3. Add all `.c` and `.h` files from `src/`
4. Project Properties:
   - Configuration: Release
   - Platform: x64
   - C/C++ → Preprocessor → Add: `UNICODE;_UNICODE;_WIN32_WINNT=0x0600`
   - Linker → System → SubSystem: Windows
   - Linker → Input → Additional Dependencies: `comctl32.lib;psapi.lib;pdh.lib;dwmapi.lib`
5. Build → Build Solution (Ctrl+Shift+B)

## 🔬 Technical Details

### Process Monitoring
- **API**: `CreateToolhelp32Snapshot`, `Process32First`, `Process32Next`
- **Memory**: `GetProcessMemoryInfo` → `PROCESS_MEMORY_COUNTERS_EX`
- **CPU**: Calculate from `GetProcessTimes` (kernel + user time)
- **Termination**: `OpenProcess` → `TerminateProcess`

### CPU Monitoring
- **API**: PDH (Performance Data Helper)
- **Counter**: `\\Processor(_Total)\\% Processor Time`
- **Flow**:
  1. `PdhOpenQuery` - Create query
  2. `PdhAddEnglishCounter` - Add CPU counter
  3. `PdhCollectQueryData` - Collect data (every 1 sec)
  4. `PdhGetFormattedCounterValue` - Get percentage
- **Graph**: 60-point rolling buffer, rendered with GDI

### Memory Monitoring
- **API**: `GlobalMemoryStatusEx` → `MEMORYSTATUSEX`
- **Data**:
  - `ullTotalPhys` - Total physical RAM
  - `ullAvailPhys` - Available RAM
  - `dwMemoryLoad` - Usage percentage
- **Per-process**: `GetProcessMemoryInfo` for each process

### Disk Fragmentation Analyzer

#### How It Works

**1. Drive Selection**
- Enumerates all fixed drives using `GetLogicalDrives()`
- Filters to show only local hard drives (not network/removable)

**2. Volume Information**
```c
HANDLE hVolume = CreateFileW(L"\\\\.\\C:", GENERIC_READ, ...);
DeviceIoControl(hVolume, IOCTL_DISK_GET_DRIVE_GEOMETRY, ...);
```

**3. Cluster Bitmap Analysis**
```c
// Get cluster allocation bitmap
VOLUME_BITMAP_BUFFER bitmap;
DeviceIoControl(hVolume, FSCTL_GET_VOLUME_BITMAP, ...);
// Bitmap shows which clusters are used/free
```

**4. File Extent Analysis**
```c
// For each file:
RETRIEVAL_POINTERS_BUFFER pointers;
DeviceIoControl(hFile, FSCTL_GET_RETRIEVAL_POINTERS, ...);

// If pointers.ExtentCount > 1 → File is fragmented
```

**5. Recursive Directory Scan**
- Uses `FindFirstFileW` / `FindNextFileW`
- Recursively traverses all directories
- Opens each file with `FILE_READ_ATTRIBUTES`
- Checks fragmentation status
- Stores top 1000 fragmented files

**6. Results Calculation**
```
Fragmentation % = (Fragmented Clusters / Total Clusters) × 100
```

#### APIs Used

| API | Purpose |
|-----|---------|
| `CreateFileW` | Open volume/file handles |
| `DeviceIoControl` | Send IOCTL commands to driver |
| `FSCTL_GET_VOLUME_BITMAP` | Get cluster allocation map |
| `FSCTL_GET_RETRIEVAL_POINTERS` | Get file extent mapping |
| `IOCTL_DISK_GET_DRIVE_GEOMETRY` | Get disk geometry info |
| `FindFirstFileW` / `FindNextFileW` | Enumerate files |
| `GetFileSizeEx` | Get file sizes |

#### Multithreading
- Analysis runs in separate thread (`CreateThread`)
- Prevents UI blocking during long scans
- Progress bar updates via `PostMessage`

## 📊 Flowchart

### Main Application Flow
```
START
  │
  ├─► Initialize Modules
  │    ├─► Process Monitor
  │    ├─► CPU Monitor (PDH)
  │    ├─► Memory Monitor
  │    └─► Disk Analyzer
  │
  ├─► Create GUI
  │    ├─► Main Window
  │    ├─► Tab Control
  │    ├─► ListView (Processes)
  │    └─► Buttons & Controls
  │
  ├─► Start Refresh Timer (1 sec)
  │
  ├─► Message Loop
  │    ├─► WM_TIMER → Update Data
  │    ├─► WM_COMMAND → Handle Clicks
  │    ├─► WM_NOTIFY → Tab Changes
  │    ├─► WM_PAINT → Draw Graphs
  │    └─► WM_DESTROY → Cleanup
  │
  └─► EXIT
```

### Disk Analysis Flow
```
User clicks "Analyze Disk"
         │
         ▼
  Create Worker Thread
         │
         ▼
  Open Volume Handle
         │
         ▼
  Get Volume Bitmap ──────┐
   (Total Clusters)       │
         │                │
         ▼                │
  Scan Root Directory     │
         │                │
         ▼                │
  For Each File:          │
    ├─► Open File         │
    ├─► Get Retrieval     │
    │   Pointers          │
    ├─► Count Extents     │
    ├─► If > 1 Extent:    │
    │    └─► Fragmented!  │◄──┘
    │         └─► Add to List
    │
    └─► Recurse Subdirs
         │
         ▼
  Calculate Statistics
         │
         ▼
  Update UI (Chart + List)
         │
         ▼
       DONE
```

## 🎨 UI Description

### Main Window Layout
```
┌──────────────────────────────────────────────┐
│  [File]  [Help]                              │
├──────────────────────────────────────────────┤
│  ┌────────────────────────────────────────┐  │
│  │ [Processes] [CPU] [Memory] [Disk]      │  │
│  ├────────────────────────────────────────┤  │
│  │                                        │  │
│  │         TAB CONTENT AREA               │  │
│  │                                        │  │
│  │  • Process list (ListView)             │  │
│  │  • CPU graph (GDI)                     │  │
│  │  • Memory stats (GDI)                  │  │
│  │  • Disk analyzer (GDI + Controls)      │  │
│  │                                        │  │
│  └────────────────────────────────────────┘  │
└──────────────────────────────────────────────┘
```

### Tab 1: Processes
```
┌────────────────────────────────────────────┐
│ PID  │ Name          │ CPU % │ Memory     │
├──────┼───────────────┼───────┼────────────┤
│ 1234 │ chrome.exe    │ 12.5  │ 256.3 MB   │
│ 5678 │ explorer.exe  │  2.1  │  85.2 MB   │
│ ...  │ ...           │ ...   │ ...        │
└────────────────────────────────────────────┘
[Kill Process]  [Refresh]
```

### Tab 2: CPU Usage
```
┌────────────────────────────────────────────┐
│ CPU Usage: 45.2%                           │
│                                            │
│  100% ┤                    ╭─╮             │
│   75% ┤          ╭─╮      ╭╯ ╰╮            │
│   50% ┤     ╭───╯  ╰─╮   ╭╯   ╰╮           │
│   25% ┤─────╯       ╰───╯     ╰───        │
│    0% └────────────────────────────────    │
│       0s    15s    30s    45s    60s       │
└────────────────────────────────────────────┘
```

### Tab 3: Memory
```
┌────────────────────────────────────────────┐
│ Total: 16.0 GB                             │
│ Used:  10.2 GB                             │
│ Available: 5.8 GB                          │
│                                            │
│ Usage: ████████████░░░░░░░ 63.7%           │
│                                            │
│ Top Memory Consumers:                      │
│  1. chrome.exe: 1,245 MB                   │
│  2. idea64.exe: 987 MB                     │
│  3. ...                                    │
└────────────────────────────────────────────┘
```

### Tab 4: Disk Analyzer
```
┌────────────────────────────────────────────┐
│ Drive: [C:\▼]  [Analyze Disk]              │
│ ▓▓▓▓▓▓▓▓▓▓▓░░░░░░░░░░░  45%                │
│                                            │
│        ╭──────╮                            │
│       ╱  15.3% ╲    ← Pie Chart            │
│      │          │                          │
│       ╲        ╱                           │
│        ╰──────╯                            │
│  █ Fragmented   █ Optimized                │
│                                            │
│ Fragmented Files: 1,234                    │
│ Top Fragmented Files:                      │
│  1. C:\file1.dat (45 fragments, 2.3 GB)    │
│  2. C:\file2.log (32 fragments, 890 MB)    │
│  ...                                       │
└────────────────────────────────────────────┘
```

## 🚀 Usage

1. **Launch Application**
   ```bash
   bin\TaskManager.exe
   ```
   *Note: May require administrator privileges for full functionality*

2. **Process Management**
   - View all running processes in the Processes tab
   - Select a process and click "Kill Process" to terminate
   - Click "Refresh" to manually update the list

3. **Monitor CPU**
   - Switch to CPU Usage tab
   - Watch real-time graph updating every second
   - Graph shows last 60 seconds of history

4. **Check Memory**
   - Switch to Memory tab
   - View total/used/available RAM
   - See top memory-consuming processes

5. **Analyze Disk**
   - Switch to Disk Analyzer tab
   - Select drive from dropdown (C:\, D:\, etc.)
   - Click "Analyze Disk"
   - Wait for analysis to complete (may take several minutes)
   - View fragmentation percentage and file list

## ⚠️ Important Notes

### Administrator Privileges
Some features require elevated privileges:
- Killing system processes
- Accessing certain process information
- Reading volume bitmaps for disk analysis

**To run as administrator:**
- Right-click → "Run as administrator"
- Or configure manifest for always elevated

### Performance Considerations
- **CPU Usage**: Minimal (<1% on modern systems)
- **Memory Usage**: ~10-20 MB
- **Disk Analysis**: Can take 5-30 minutes depending on:
  - Drive size
  - Number of files
  - Current disk I/O load

### Limitations
- **No actual defragmentation** - analysis only
- Disk analyzer may not work on:
  - Network drives
  - Removable media
  - Some SSD configurations (by design)
- Process CPU % calculation is approximate

## 🐛 Troubleshooting

### Build Errors

**"pdh.lib not found"**
- Install Windows SDK
- Verify SDK path in build script

**"Cannot open comctl32.lib"**
- Ensure Visual Studio C++ development tools installed
- For MinGW: Verify MinGW-w64 installation

### Runtime Errors

**"Access Denied" when killing process**
- Run as administrator
- Some system processes cannot be terminated

**Disk analysis hangs**
- Check disk for errors (chkdsk)
- Ensure sufficient permissions
- Close other disk-intensive applications

**Blank CPU/Memory graphs**
- PDH service not running
- Restart application
- Check Windows Performance Counter service

## 📚 API Reference

### Key Windows APIs Used

| Category | APIs |
|----------|------|
| **Process** | CreateToolhelp32Snapshot, Process32First/Next, OpenProcess, TerminateProcess, GetProcessMemoryInfo |
| **CPU** | PdhOpenQuery, PdhAddEnglishCounter, PdhCollectQueryData, PdhGetFormattedCounterValue |
| **Memory** | GlobalMemoryStatusEx, GetProcessMemoryInfo |
| **Disk** | CreateFileW, DeviceIoControl, FSCTL_GET_VOLUME_BITMAP, FSCTL_GET_RETRIEVAL_POINTERS |
| **GUI** | CreateWindowExW, TabCtrl_*, ListView_*, GDI functions (LineTo, Rectangle, etc.) |
| **Threading** | CreateThread |

## 🎓 Learning Resources

- [Win32 API Documentation](https://docs.microsoft.com/en-us/windows/win32/api/)
- [PDH API Reference](https://docs.microsoft.com/en-us/windows/win32/perfctrs/using-the-pdh-functions-to-consume-counter-data)
- [DeviceIoControl FSCTLs](https://docs.microsoft.com/en-us/windows/win32/fileio/file-system-control-codes)
- [Process and Thread Functions](https://docs.microsoft.com/en-us/windows/win32/procthread/process-and-thread-functions)

## 📝 License

This project is provided as-is for educational purposes.

## 🤝 Contributing

Feel free to:
- Report bugs
- Suggest features
- Submit pull requests
- Improve documentation

## 👨‍💻 Author

Created with ❤️ using pure C and Win32 APIs.

---

**Happy System Monitoring! 🖥️📊**
