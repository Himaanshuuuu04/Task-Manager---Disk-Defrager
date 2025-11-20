# Project Structure

```
Task Manager & Disk Defrager/
│
├── src/                          # Source code
│   ├── common.h                  # Common definitions and structures
│   ├── main.c                    # Application entry point
│   ├── gui.h / gui.c             # GUI implementation
│   ├── process.h / process.c     # Process management
│   ├── cpu_monitor.h / cpu_monitor.c    # CPU monitoring
│   ├── memory_monitor.h / memory_monitor.c  # Memory monitoring
│   └── disk_analyzer.h / disk_analyzer.c    # Disk fragmentation analyzer
│
├── build/                        # Build artifacts (generated)
│   └── *.o                       # Object files
│
├── bin/                          # Compiled executable (generated)
│   └── TaskManager.exe
│
├── Makefile                      # GNU Make build file
├── build_mingw.bat              # MinGW build script
├── build_msvc.bat               # MSVC build script
├── TaskManager.vcxproj          # Visual Studio project file
│
├── README.md                     # Main documentation
├── ARCHITECTURE.md              # Technical architecture details
├── QUICKSTART.md                # Quick start guide
└── PROJECT_STRUCTURE.md         # This file
```

## File Descriptions

### Source Files

**common.h**
- Global definitions and constants
- Data structures (ProcessInfo, MemoryStats, DiskFragStats)
- AppState global structure
- Common includes

**main.c**
- WinMain entry point
- Module initialization
- Message loop
- Cleanup

**gui.c / gui.h**
- Win32 window creation
- Tab control management
- ListView for processes
- Event handlers (buttons, menus)
- GDI rendering coordination

**process.c / process.h**
- Process enumeration (CreateToolhelp32Snapshot)
- CPU usage calculation
- Memory usage tracking
- Process termination

**cpu_monitor.c / cpu_monitor.h**
- PDH query setup
- CPU data collection
- Historical data management (ring buffer)
- CPU graph rendering (GDI)

**memory_monitor.c / memory_monitor.h**
- System memory statistics (GlobalMemoryStatusEx)
- Per-process memory tracking
- Memory visualization (bar chart)
- Top consumers list

**disk_analyzer.c / disk_analyzer.h**
- Drive enumeration
- Volume bitmap analysis (FSCTL_GET_VOLUME_BITMAP)
- File extent analysis (FSCTL_GET_RETRIEVAL_POINTERS)
- Fragmentation calculation
- Pie chart rendering
- Threaded analysis

### Build Files

**Makefile**
- GNU Make build configuration
- Supports MinGW GCC
- Targets: all, clean, run, install, help

**build_mingw.bat**
- Windows batch script for MinGW
- Manual compilation steps
- Easy to customize

**build_msvc.bat**
- Windows batch script for MSVC
- Sets up Visual Studio environment
- One-click build

**TaskManager.vcxproj**
- Visual Studio project file
- Works with VS 2019/2022
- Debug/Release configurations
- Win32/x64 platforms

### Documentation

**README.md**
- Comprehensive project documentation
- Features overview
- Compilation instructions
- API reference
- Usage guide

**ARCHITECTURE.md**
- System architecture
- Module design
- Data flow diagrams
- Design patterns
- Performance considerations

**QUICKSTART.md**
- Installation guide
- Basic usage instructions
- Troubleshooting
- Tips and best practices

**PROJECT_STRUCTURE.md**
- This file
- Directory layout
- File descriptions

## Build Artifacts

**build/**
- Object files (.o or .obj)
- Generated during compilation
- Can be safely deleted (make clean)

**bin/**
- Final executable (TaskManager.exe)
- Generated after linking
- Ready to distribute

## Dependencies

### System Libraries
- comctl32.lib - Common Controls
- psapi.lib - Process Status API
- pdh.lib - Performance Data Helper
- dwmapi.lib - Desktop Window Manager
- user32.lib - User Interface
- gdi32.lib - Graphics Device Interface

### System Headers
- windows.h - Core Win32 API
- commctrl.h - Common controls
- tlhelp32.h - Tool Help library
- psapi.h - Process API
- pdh.h - Performance counters
- winioctl.h - I/O control codes

## Lines of Code

Approximate LOC (excluding comments and blank lines):

| File | Lines |
|------|-------|
| common.h | ~150 |
| main.c | ~100 |
| gui.c | ~600 |
| process.c | ~150 |
| cpu_monitor.c | ~150 |
| memory_monitor.c | ~200 |
| disk_analyzer.c | ~400 |
| **Total** | **~1,750** |

## Module Dependencies

```
main.c
  ├── gui.h
  ├── process.h
  ├── cpu_monitor.h
  ├── memory_monitor.h
  └── disk_analyzer.h
       └── common.h (all include this)

gui.c
  ├── process.h (for UpdateProcessList)
  ├── cpu_monitor.h (for DrawCPUGraph)
  ├── memory_monitor.h (for DrawMemoryGraph)
  └── disk_analyzer.h (for DrawFragmentationChart)

All modules → common.h
```

## Compilation Order

1. Compile all .c files to .o files (independent)
2. Link all .o files + libraries → TaskManager.exe

**Parallel compilation** is possible since modules don't depend on each other's object files.

## Size Estimates

**Source code**: ~60 KB  
**Object files**: ~200 KB  
**Executable (Release)**: ~100-150 KB  
**Executable (Debug)**: ~500 KB - 1 MB

## Version Control Recommendations

**.gitignore** (recommended):
```
# Build artifacts
build/
bin/

# Visual Studio
.vs/
*.user
*.suo
*.sdf
*.opensdf

# Object files
*.o
*.obj

# Executables
*.exe

# Logs
*.log
```

**Keep in version control**:
- All src/ files
- Build scripts
- Documentation
- Makefile
- .vcxproj

## Platform-Specific Notes

### Windows
- All source files use CRLF line endings
- Paths use backslashes in batch scripts
- Case-insensitive filesystem

### Build Environments
- **MinGW**: Works on any Windows with GCC installed
- **MSVC**: Requires Visual Studio installation
- **Makefile**: Requires Make utility (GNU Make or MinGW32-make)

---

**Last Updated**: 2025-11-20
