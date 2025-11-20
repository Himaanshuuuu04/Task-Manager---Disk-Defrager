#ifndef COMMON_H
#define COMMON_H

// Only define if not already defined (avoid redefinition warnings)
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#include <windows.h>
#include <commctrl.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <tchar.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <winioctl.h>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "pdh.lib")
#pragma comment(lib, "psapi.lib")

// Application constants
#define APP_TITLE L"Windows Task Manager Clone"
#define TIMER_REFRESH 1
#define REFRESH_INTERVAL 5000  // 5 seconds

// Tab indices
#define TAB_PROCESSES 0
#define TAB_CPU 1
#define TAB_MEMORY 2
#define TAB_DISK 3

// Control IDs
#define IDC_TAB 100
#define IDC_LISTVIEW 101
#define IDC_BTN_KILL 102
#define IDC_BTN_REFRESH 103
#define IDC_BTN_ANALYZE 104
#define IDC_PROGRESS 105
#define IDC_DISK_COMBO 106

// Menu IDs
#define IDM_EXIT 201
#define IDM_ABOUT 202
#define IDM_REFRESH 203

// Maximum limits
#define MAX_PROCESSES 1024
#define MAX_PATH_LEN 512
#define MAX_GRAPH_POINTS 60
#define MAX_FRAGMENTED_FILES 1000

// Process information structure
typedef struct {
    DWORD processID;
    WCHAR processName[MAX_PATH];
    double cpuUsage;
    SIZE_T memoryUsage;
    DWORD threadCount;
    HANDLE hProcess;
} ProcessInfo;

// CPU graph point
typedef struct {
    double value;
    DWORD timestamp;
} CPUGraphPoint;

// Memory statistics
typedef struct {
    ULONGLONG totalPhysicalMem;
    ULONGLONG availPhysicalMem;
    ULONGLONG usedPhysicalMem;
    double usagePercent;
} MemoryStats;

// Fragmented file information
typedef struct {
    WCHAR fileName[MAX_PATH];
    DWORD fragmentCount;
    ULONGLONG fileSize;
} FragmentedFileInfo;

// Disk fragmentation statistics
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

// Global application state
typedef struct {
    HWND hMainWnd;
    HWND hTab;
    HWND hListView;
    HWND hBtnKill;
    HWND hBtnRefresh;
    HWND hBtnAnalyze;
    HWND hProgress;
    HWND hDiskCombo;
    
    int currentTab;
    
    // Process data
    ProcessInfo processes[MAX_PROCESSES];
    int processCount;
    
    // CPU data
    PDH_HQUERY cpuQuery;
    PDH_HCOUNTER cpuCounter;
    CPUGraphPoint cpuHistory[MAX_GRAPH_POINTS];
    int cpuHistoryIndex;
    double currentCPU;
    
    // Memory data
    MemoryStats memStats;
    
    // Disk data
    DiskFragStats diskStats;
    
    // UI state
    BOOL darkMode;
} AppState;

// Global instance
extern AppState g_AppState;

#endif // COMMON_H
