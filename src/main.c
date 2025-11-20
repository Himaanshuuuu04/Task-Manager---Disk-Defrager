#include "common.h"
#include "process.h"
#include "cpu_monitor.h"
#include "memory_monitor.h"
#include "disk_analyzer.h"
#include "gui.h"

// Global application state
AppState g_AppState = {0};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   LPSTR lpCmdLine, int nCmdShow) {
    
    // Avoid unused parameter warnings
    (void)hPrevInstance;
    (void)lpCmdLine;
    
    // Initialize application state
    memset(&g_AppState, 0, sizeof(AppState));
    g_AppState.darkMode = TRUE;
    
    // Initialize GUI
    if (!InitGUI(hInstance)) {
        MessageBoxW(NULL, L"Failed to initialize GUI!", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    // Initialize monitoring modules
    if (!InitProcessMonitor()) {
        MessageBoxW(NULL, L"Failed to initialize process monitor!", 
                   L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    if (!InitCPUMonitor()) {
        MessageBoxW(NULL, L"Failed to initialize CPU monitor!", 
                   L"Error", MB_OK | MB_ICONERROR);
        CleanupProcessMonitor();
        return 1;
    }
    
    if (!InitMemoryMonitor()) {
        MessageBoxW(NULL, L"Failed to initialize memory monitor!", 
                   L"Error", MB_OK | MB_ICONERROR);
        CleanupCPUMonitor();
        CleanupProcessMonitor();
        return 1;
    }
    
    if (!InitDiskAnalyzer()) {
        MessageBoxW(NULL, L"Failed to initialize disk analyzer!", 
                   L"Error", MB_OK | MB_ICONERROR);
        CleanupMemoryMonitor();
        CleanupCPUMonitor();
        CleanupProcessMonitor();
        return 1;
    }
    
    // Create main window
    HWND hMainWnd = CreateMainWindow(hInstance, nCmdShow);
    if (!hMainWnd) {
        MessageBoxW(NULL, L"Failed to create main window!", 
                   L"Error", MB_OK | MB_ICONERROR);
        CleanupDiskAnalyzer();
        CleanupMemoryMonitor();
        CleanupCPUMonitor();
        CleanupProcessMonitor();
        return 1;
    }
    
    // Initial data load
    UpdateProcessList();
    UpdateProcessListView();
    GetCurrentCPUUsage();
    UpdateMemoryStats();
    
    // Message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    // Cleanup
    CleanupDiskAnalyzer();
    CleanupMemoryMonitor();
    CleanupCPUMonitor();
    CleanupProcessMonitor();
    
    // Close process handles
    for (int i = 0; i < g_AppState.processCount; i++) {
        if (g_AppState.processes[i].hProcess) {
            CloseHandle(g_AppState.processes[i].hProcess);
        }
    }
    
    return (int)msg.wParam;
}
