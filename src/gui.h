#ifndef GUI_H
#define GUI_H

#include "common.h"

// Initialize GUI
BOOL InitGUI(HINSTANCE hInstance);

// Create main window
HWND CreateMainWindow(HINSTANCE hInstance, int nCmdShow);

// Main window procedure
LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Create tab control
HWND CreateTabControl(HWND hParent);

// Create process list view
HWND CreateProcessListView(HWND hParent);

// Create controls for each tab
void CreateProcessControls(HWND hParent);
void CreateCPUControls(HWND hParent);
void CreateMemoryControls(HWND hParent);
void CreateDiskControls(HWND hParent);

// Update UI elements
void UpdateProcessListView(void);
void UpdateCPUTab(HWND hwnd);
void UpdateMemoryTab(HWND hwnd);
void UpdateDiskTab(HWND hwnd);

// Handle tab change
void OnTabChange(void);

// Handle button clicks
void OnKillProcessClick(void);
void OnRefreshClick(void);
void OnAnalyzeDiskClick(void);

// Format helpers
void FormatMemorySize(SIZE_T bytes, WCHAR* buffer, int bufferSize);
void FormatPercentage(double percent, WCHAR* buffer, int bufferSize);

// Dark mode support
void ApplyDarkMode(HWND hwnd);

#endif // GUI_H
