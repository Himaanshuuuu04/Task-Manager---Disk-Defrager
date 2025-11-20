# 📚 Project Index & Navigation Guide

## Quick Links

### 🚀 Getting Started
1. [**QUICKSTART.md**](QUICKSTART.md) - Start here! Installation and basic usage
2. [**README.md**](README.md) - Comprehensive documentation
3. [**PROJECT_SUMMARY.md**](PROJECT_SUMMARY.md) - Complete project overview

### 🏗️ Technical Documentation
4. [**ARCHITECTURE.md**](ARCHITECTURE.md) - System architecture and design
5. [**PROJECT_STRUCTURE.md**](PROJECT_STRUCTURE.md) - File organization

### 🔨 Building the Project
6. [**build_mingw.bat**](build_mingw.bat) - Build with MinGW GCC
7. [**build_msvc.bat**](build_msvc.bat) - Build with Visual Studio
8. [**Makefile**](Makefile) - GNU Make build file
9. [**TaskManager.vcxproj**](TaskManager.vcxproj) - Visual Studio project

### 💻 Source Code
10. [**src/**](src/) - All source code files

---

## Document Descriptions

### QUICKSTART.md
**Who it's for**: First-time users  
**What it covers**:
- Installation prerequisites
- Quick build instructions (3 methods)
- Basic usage guide
- Common tasks (kill process, analyze disk)
- Troubleshooting common issues
- Tips & best practices

**Start here if you want to**: Get the app running quickly

---

### README.md
**Who it's for**: All users and developers  
**What it covers**:
- Complete feature list
- Architecture overview with diagrams
- Detailed API usage documentation
- Flowcharts (Main App, Disk Analyzer)
- Compilation instructions (all methods)
- Usage guide with UI mockups
- Technical details for each module
- Performance notes
- Troubleshooting
- Learning resources

**Start here if you want to**: Understand everything about the project

---

### PROJECT_SUMMARY.md
**Who it's for**: Project reviewers, portfolio viewers  
**What it covers**:
- ✅ Complete requirements checklist
- Delivered features summary
- All deliverables listed (20 files)
- Technical highlights
- Statistics (LOC, files, etc.)
- Project status and achievements

**Start here if you want to**: Quick overview of what was built

---

### ARCHITECTURE.md
**Who it's for**: Developers, code reviewers  
**What it covers**:
- High-level system architecture
- Module-by-module breakdown
- Data flow diagrams
- Design patterns used
- Threading model
- Memory management strategy
- Performance considerations
- Security notes
- Future enhancements

**Start here if you want to**: Deep dive into technical design

---

### PROJECT_STRUCTURE.md
**Who it's for**: Developers, contributors  
**What it covers**:
- Directory layout
- File descriptions
- Module dependencies
- Build artifacts
- Version control recommendations
- Platform-specific notes

**Start here if you want to**: Navigate the codebase

---

## Source Code Files

### Core Files

**src/common.h**
- Global definitions, constants, structures
- AppState global variable
- Include dependencies

**src/main.c**
- WinMain entry point
- Module initialization
- Message loop
- Cleanup

### GUI Module

**src/gui.h / gui.c**
- Win32 window creation
- Tab control management
- ListView for processes
- Button handlers
- Menu system
- GDI rendering coordination
- **~600 lines of code**

### Process Manager Module

**src/process.h / process.c**
- Process enumeration (CreateToolhelp32Snapshot)
- CPU usage calculation
- Memory tracking (GetProcessMemoryInfo)
- Process termination (TerminateProcess)
- **~150 lines of code**

### CPU Monitor Module

**src/cpu_monitor.h / cpu_monitor.c**
- PDH API integration
- Real-time CPU data collection
- Ring buffer for history
- GDI graph rendering
- **~150 lines of code**

### Memory Monitor Module

**src/memory_monitor.h / memory_monitor.c**
- System memory statistics (GlobalMemoryStatusEx)
- Per-process memory tracking
- Top consumers calculation
- Bar chart rendering (GDI)
- **~200 lines of code**

### Disk Analyzer Module ⭐

**src/disk_analyzer.h / disk_analyzer.c**
- Drive enumeration
- Volume bitmap analysis (FSCTL_GET_VOLUME_BITMAP)
- File extent analysis (FSCTL_GET_RETRIEVAL_POINTERS)
- Recursive directory scanning
- Fragmentation calculation
- Pie chart rendering (GDI)
- Multithreaded analysis
- **~400 lines of code**

---

## Build Files

### Makefile
**For**: GNU Make users  
**Usage**:
```bash
make          # Build project
make clean    # Remove build files
make run      # Build and run
make help     # Show help
```

### build_mingw.bat
**For**: MinGW GCC users (Windows)  
**Usage**: Double-click or run from command prompt  
**Creates**: bin\TaskManager.exe

### build_msvc.bat
**For**: Visual Studio users (Windows)  
**Usage**: Double-click or run from command prompt  
**Requires**: Visual Studio 2019/2022 installed  
**Creates**: bin\TaskManager.exe

### TaskManager.vcxproj
**For**: Visual Studio IDE users  
**Usage**: Open with Visual Studio → Build Solution  
**Configurations**: Debug/Release, Win32/x64

---

## Reading Order Recommendations

### For First-Time Users
1. **QUICKSTART.md** - Get it running
2. **README.md** (Usage section) - Learn how to use it
3. **README.md** (Features section) - Explore capabilities

### For Developers
1. **PROJECT_STRUCTURE.md** - Understand file layout
2. **ARCHITECTURE.md** - Learn design decisions
3. **README.md** (Technical Details) - API reference
4. **Source code** (src/) - Read the implementation

### For Code Reviewers
1. **PROJECT_SUMMARY.md** - See what was delivered
2. **ARCHITECTURE.md** - Understand design
3. **src/common.h** - See data structures
4. **src/disk_analyzer.c** - Most complex module
5. **README.md** - Verify documentation quality

### For Learners
1. **QUICKSTART.md** - Get started
2. **README.md** - Comprehensive overview
3. **ARCHITECTURE.md** - Deep technical knowledge
4. **Source code** - Study implementation
5. Experiment with modifications!

---

## File Statistics

| Category | Count | Total Lines |
|----------|-------|-------------|
| **Documentation** | 5 files | ~1,800 lines |
| **Source Code** | 12 files | ~1,750 lines |
| **Build Scripts** | 4 files | ~150 lines |
| **Total** | 21 files | ~3,700 lines |

---

## Project Milestones

✅ **Phase 1: Setup**
- Project structure created
- Build system configured
- Common headers defined

✅ **Phase 2: Core Modules**
- Process Manager implemented
- CPU Monitor with PDH
- Memory Monitor with stats

✅ **Phase 3: GUI**
- Win32 window and controls
- Tab control system
- ListView for processes
- GDI rendering

✅ **Phase 4: Disk Analyzer** ⭐
- Volume bitmap analysis
- File extent checking
- Fragmentation calculation
- Multithreaded scanning
- Pie chart visualization

✅ **Phase 5: Documentation**
- README with full details
- Architecture documentation
- Quick start guide
- Project summaries

✅ **Phase 6: Build System**
- Makefile for GNU Make
- Batch scripts for MinGW/MSVC
- Visual Studio project file

---

## Technology Stack

### Language
- **C** (C11 standard)
- ~1,750 lines of production code

### APIs Used
| API | Purpose |
|-----|---------|
| Win32 | Core Windows API |
| GDI | Graphics rendering |
| PDH | Performance counters |
| PSAPI | Process information |
| Tool Help | Process enumeration |
| Device I/O | Disk fragmentation |

### Compilers Supported
- MinGW-w64 GCC
- Microsoft Visual C++ (MSVC)
- Any C11-compliant Windows compiler

### Platform
- Windows Vista or later
- x86 and x64 architectures

---

## External Dependencies

### System Libraries (Linked)
- comctl32.lib - Common Controls
- psapi.lib - Process Status API
- pdh.lib - Performance Data Helper
- dwmapi.lib - Desktop Window Manager
- user32.lib - User Interface
- gdi32.lib - Graphics

### System DLLs (Runtime)
- kernel32.dll - Core Windows functions
- user32.dll - Window management
- gdi32.dll - Graphics
- comctl32.dll - Common controls
- pdh.dll - Performance counters
- psapi.dll - Process API

All dependencies are standard Windows components (no external downloads needed).

---

## Contact & Support

### Documentation Issues
- Check README.md first
- See QUICKSTART.md for common problems
- Review ARCHITECTURE.md for design questions

### Build Issues
- Verify compiler installation
- Check system requirements (Windows Vista+)
- See compilation section in README.md

### Feature Requests
- See "Future Enhancements" in ARCHITECTURE.md
- Consider contributing!

---

## License & Usage

This project is provided as-is for educational purposes. Free to use, modify, and learn from.

---

## Version History

**Version 1.0** (2025-11-20)
- Initial complete implementation
- All requirements fulfilled
- Full documentation

---

## Quick Reference

### Build Commands
```bash
# MinGW
build_mingw.bat

# MSVC
build_msvc.bat

# Make
make

# Visual Studio
# Open TaskManager.vcxproj → Build Solution
```

### Run
```bash
bin\TaskManager.exe
```

### Clean
```bash
make clean
# Or manually delete build/ and bin/ folders
```

---

**📂 Project Root**: `d:\WEBD\Projects\Task Manager & Disk Defrager\`

**🎯 Status**: ✅ Complete and ready to use!

**📝 Last Updated**: 2025-11-20

---

**Happy Exploring! 🚀**
