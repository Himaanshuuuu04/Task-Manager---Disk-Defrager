# Architecture and Design Documentation

## System Architecture

### High-Level Overview

The Windows Task Manager Clone is designed as a modular, event-driven Win32 application with clear separation of concerns:

```
┌─────────────────────────────────────────────────────────┐
│                    Application Layer                     │
│                      (main.c)                            │
│  • Initialization                                        │
│  • Message loop                                          │
│  • Module coordination                                   │
└────────────────┬────────────────────────────────────────┘
                 │
    ┌────────────┴────────────┐
    │                         │
    ▼                         ▼
┌─────────────┐         ┌──────────────┐
│ GUI Layer   │◄────────┤  Data Layer  │
│  (gui.c)    │         │              │
│             │         │ • process.c  │
│ • Windows   │         │ • cpu_mon.c  │
│ • Controls  │         │ • memory.c   │
│ • Events    │         │ • disk.c     │
│ • Rendering │         │              │
└──────┬──────┘         └──────┬───────┘
       │                       │
       └───────────┬───────────┘
                   │
                   ▼
       ┌───────────────────────┐
       │   Windows API Layer   │
       │                       │
       │ • Win32 API           │
       │ • GDI                 │
       │ • PDH                 │
       │ • Kernel32            │
       └───────────────────────┘
```

## Module Details

### 1. Common Module (common.h)

**Purpose**: Central definitions and shared state

**Key Components**:
- `AppState` structure - Global application state
- Type definitions for all data structures
- Constants and configuration
- Windows header includes

**Design Pattern**: Singleton (via global instance)

### 2. Process Monitor Module

**Responsibilities**:
- Enumerate running processes
- Track CPU usage per process
- Measure memory consumption
- Terminate processes

**Key Functions**:
```c
int EnumerateProcesses(ProcessInfo* processes, int maxCount)
  ├─► CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS)
  ├─► Process32First / Process32Next
  ├─► OpenProcess for each
  └─► GetProcessMemoryInfo

double GetProcessCPUUsage(HANDLE hProcess)
  ├─► GetProcessTimes
  ├─► Calculate delta
  └─► Convert to percentage

BOOL KillProcess(DWORD processID)
  ├─► OpenProcess(PROCESS_TERMINATE)
  ├─► TerminateProcess
  └─► Error handling
```

**Data Structures**:
```c
typedef struct {
    DWORD processID;
    WCHAR processName[MAX_PATH];
    double cpuUsage;
    SIZE_T memoryUsage;
    DWORD threadCount;
    HANDLE hProcess;
} ProcessInfo;
```

### 3. CPU Monitor Module

**Responsibilities**:
- Real-time CPU usage tracking
- Historical data management
- Graph rendering

**Architecture**:
```
PDH Query Setup
     │
     ▼
┌──────────────────┐
│ PdhOpenQuery     │
└────────┬─────────┘
         │
         ▼
┌──────────────────────────┐
│ PdhAddEnglishCounter     │
│ "\\Processor(_Total)\\%" │
└────────┬─────────────────┘
         │
    [Timer: 1 sec]
         │
         ▼
┌──────────────────────┐
│ PdhCollectQueryData  │
└────────┬─────────────┘
         │
         ▼
┌───────────────────────────┐
│ PdhGetFormattedCounterVal │
└────────┬──────────────────┘
         │
         ▼
┌──────────────────┐
│ Update History   │
│ (Ring Buffer)    │
└────────┬─────────┘
         │
         ▼
┌──────────────────┐
│ Render Graph     │
│ (GDI)            │
└──────────────────┘
```

**Ring Buffer Design**:
- Fixed size: 60 points
- Circular indexing
- Oldest data overwritten
- O(1) insert/read

### 4. Memory Monitor Module

**Responsibilities**:
- System memory statistics
- Per-process memory tracking
- Visual representation

**API Flow**:
```c
GlobalMemoryStatusEx(&memInfo)
  │
  ├─► memInfo.ullTotalPhys (Total RAM)
  ├─► memInfo.ullAvailPhys (Available RAM)
  └─► memInfo.dwMemoryLoad (Usage %)

For each process:
    GetProcessMemoryInfo(hProcess, &pmc)
      └─► pmc.WorkingSetSize (Process RAM)
```

**Visualization Strategy**:
- Horizontal bar chart for overall usage
- Color coding:
  - Green: < 50% usage
  - Orange: 50-80% usage
  - Red: > 80% usage
- Sorted list of top consumers

### 5. Disk Analyzer Module ⭐

**Responsibilities**:
- Enumerate available drives
- Analyze disk fragmentation
- Identify fragmented files
- Visual reporting

**Detailed Architecture**:

#### Phase 1: Drive Enumeration
```c
GetLogicalDrives()
  └─► Returns bitmask of drives

For each bit set:
    GetDriveType(drive)
      └─► Filter: DRIVE_FIXED only
```

#### Phase 2: Volume Analysis (Threaded)
```c
CreateThread(AnalyzeDiskFragmentation)
  │
  ├─► Open Volume
  │    └─► CreateFileW("\\\\.\\C:", GENERIC_READ)
  │
  ├─► Get Geometry
  │    └─► DeviceIoControl(IOCTL_DISK_GET_DRIVE_GEOMETRY)
  │         └─► Calculate total clusters
  │
  ├─► Get Bitmap
  │    └─► DeviceIoControl(FSCTL_GET_VOLUME_BITMAP)
  │         └─► Count free clusters
  │
  └─► Scan Files
       └─► Recursive directory traversal
```

#### Phase 3: File Fragmentation Check
```c
For each file:
    CreateFileW(filePath, FILE_READ_ATTRIBUTES)
      │
      ├─► DeviceIoControl(FSCTL_GET_RETRIEVAL_POINTERS)
      │    │
      │    └─► Returns RETRIEVAL_POINTERS_BUFFER
      │         └─► .ExtentCount = number of fragments
      │
      ├─► If ExtentCount > 1:
      │    └─► File is fragmented
      │         └─► Add to results list
      │
      └─► GetFileSizeEx for statistics
```

#### Phase 4: Results Processing
```c
Calculate Statistics:
  ├─► Total clusters analyzed
  ├─► Free clusters
  ├─► Fragmented clusters
  ├─► Number of fragmented files
  └─► Fragmentation percentage

Sort fragmented files by:
  └─► Fragment count (descending)

Update UI:
  ├─► Draw pie chart (GDI)
  ├─► Display statistics
  └─► Show top fragmented files
```

**Threading Model**:
```
Main Thread (GUI)
     │
     ├─► User clicks "Analyze"
     │
     ├─► CreateThread(Worker)
     │         │
     │         ├─► Set analyzing flag
     │         ├─► Perform analysis
     │         ├─► PostMessage(progress)
     │         ├─► Clear analyzing flag
     │         └─► InvalidateRect (trigger repaint)
     │
     └─► Handle WM_PAINT
          └─► Check analyzing flag
               ├─► Show progress
               └─► Or show results
```

**Data Structures**:
```c
typedef struct {
    WCHAR fileName[MAX_PATH];
    DWORD fragmentCount;
    ULONGLONG fileSize;
} FragmentedFileInfo;

typedef struct {
    WCHAR driveLetter[4];
    ULONGLONG totalClusters;
    ULONGLONG freeClusters;
    ULONGLONG fragmentedClusters;
    DWORD fragmentedFileCount;
    double fragmentationPercent;
    FragmentedFileInfo* fragmentedFiles;
    BOOL analyzing;
} DiskFragStats;
```

### 6. GUI Module

**Responsibilities**:
- Window management
- Control creation
- Event routing
- Rendering coordination

**Window Hierarchy**:
```
MainWindow (WM_OVERLAPPEDWINDOW)
  │
  ├─► MenuBar
  │    ├─► File
  │    │    ├─► Refresh
  │    │    └─► Exit
  │    └─► Help
  │         └─► About
  │
  └─► TabControl (WC_TABCONTROL)
       │
       ├─► Tab 0: Processes
       │    ├─► ListView (LVS_REPORT)
       │    ├─► Button: Kill Process
       │    └─► Button: Refresh
       │
       ├─► Tab 1: CPU Usage
       │    └─► Custom drawing area (GDI)
       │
       ├─► Tab 2: Memory
       │    └─► Custom drawing area (GDI)
       │
       └─► Tab 3: Disk Analyzer
            ├─► ComboBox: Drive selection
            ├─► Button: Analyze Disk
            ├─► ProgressBar
            └─► Custom drawing area (GDI)
```

**Event Flow**:
```
User Action
     │
     ▼
Window Message (WM_*)
     │
     ▼
MainWndProc
     │
     ├─► WM_CREATE → Initialize UI
     ├─► WM_COMMAND → Button clicks
     ├─► WM_NOTIFY → Tab changes
     ├─► WM_TIMER → Periodic updates
     ├─► WM_PAINT → Render graphs
     ├─► WM_SIZE → Resize controls
     └─► WM_DESTROY → Cleanup
```

## Design Patterns

### 1. **Module Pattern**
- Each module has `.h` (interface) and `.c` (implementation)
- Clear separation of concerns
- Minimal inter-module dependencies

### 2. **Singleton Pattern**
- Global `AppState g_AppState`
- Single source of truth for application state
- Accessible from all modules

### 3. **Observer Pattern** (Implicit)
- Timer triggers data updates
- UI reacts to state changes
- Event-driven architecture

### 4. **Strategy Pattern**
- Different rendering strategies per tab
- Pluggable data collection methods

## Memory Management

### Stack Allocation
- Small, fixed-size buffers
- Temporary variables
- Function parameters

### Heap Allocation
- Fragmented files list: `malloc(sizeof(FragmentedFileInfo) * MAX)`
- Large data structures
- Always paired with `free()`

### Handle Management
- Process handles: Opened in `EnumerateProcesses`, closed in `UpdateProcessList`
- PDH query handle: Opened in `InitCPUMonitor`, closed in `CleanupCPUMonitor`
- Window handles: Managed by Win32 (destroyed with window)
- Thread handles: Closed after thread completes

### Resource Lifecycle
```
Initialize
  ├─► Allocate resources
  ├─► Open handles
  └─► Create windows

Runtime
  ├─► Use resources
  └─► Update data

Shutdown
  ├─► Close handles
  ├─► Free memory
  └─► Destroy windows
```

## Error Handling

### Strategy
- Check all API return values
- Display user-friendly error messages
- Graceful degradation where possible
- Logging (future enhancement)

### Example Pattern
```c
HANDLE hProcess = OpenProcess(...);
if (!hProcess) {
    // Silently skip inaccessible processes
    // (normal for system processes)
    return 0;
}

// Use handle...

CloseHandle(hProcess);
```

### Critical Errors
```c
if (!InitCPUMonitor()) {
    MessageBoxW(..., L"Failed to init CPU monitor");
    // Cleanup previous modules
    return 1;
}
```

## Performance Considerations

### Optimization Techniques

1. **Minimal Redraws**
   - Only invalidate changed regions
   - Use `InvalidateRect(hwnd, NULL, FALSE)` when possible

2. **Efficient Data Structures**
   - Ring buffer for CPU history (O(1) ops)
   - Pre-allocated arrays for process list

3. **Threading**
   - Disk analysis in worker thread
   - Prevents UI blocking

4. **API Call Reduction**
   - Batch operations where possible
   - Cache results when appropriate

### Time Complexity

| Operation | Complexity | Notes |
|-----------|------------|-------|
| Process enumeration | O(n) | n = number of processes |
| CPU data collection | O(1) | Single PDH query |
| Memory stats | O(1) | Single API call |
| Disk analysis | O(n) | n = number of files |
| UI rendering | O(m) | m = visible elements |

## Security Considerations

### Privilege Requirements
- **Read**: All users can view processes/stats
- **Terminate**: Requires appropriate privileges
- **Disk Analysis**: Requires read access to volume

### Attack Surface
- Minimal: Read-only operations
- No network code
- No file writes (analysis only)
- No code execution

### Best Practices
- Validate all input
- Check buffer sizes
- Use safe string functions (`wcscpy_s`, `swprintf_s`)
- Handle access denied gracefully

## Testing Strategy

### Manual Testing
1. **Process Tab**
   - Verify all processes listed
   - Test kill functionality
   - Check sorting

2. **CPU Tab**
   - Monitor graph updates
   - Verify accuracy vs Task Manager
   - Check memory leak over time

3. **Memory Tab**
   - Compare with system properties
   - Verify top consumers
   - Check percentage calculation

4. **Disk Tab**
   - Test on multiple drives
   - Verify fragmentation results
   - Check progress bar
   - Test cancellation (if implemented)

### Edge Cases
- No processes accessible (limited privileges)
- Drive with no files
- Very large drives (>2TB)
- Highly fragmented system (>50%)
- SSD vs HDD behavior

## Future Enhancements

### Planned Features
1. **Process Management**
   - Process priority adjustment
   - Suspend/Resume
   - Process details dialog

2. **CPU Monitoring**
   - Per-core CPU usage
   - CPU temperature (via WMI)
   - Historical graphs (5min, 1hr)

3. **Disk Features**
   - Defragmentation capability
   - Schedule analysis
   - Export report to file

4. **UI Improvements**
   - Dark mode (full implementation)
   - Customizable refresh rate
   - Save/load preferences
   - Multi-language support

5. **Additional Tabs**
   - Network usage
   - Startup programs
   - Services viewer

### Technical Debt
- Replace some `malloc` with `HeapAlloc` for consistency
- Add comprehensive error logging
- Improve CPU usage calculation accuracy
- Optimize large file list rendering

---

**Document Version**: 1.0  
**Last Updated**: 2025-11-20
