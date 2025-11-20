#include "gui.h"
#include "process.h"
#include "cpu_monitor.h"
#include "memory_monitor.h"
#include "disk_analyzer.h"

// Window class name
static const WCHAR g_szClassName[] = L"TaskManagerCloneWndClass";

// Control positions
#define MARGIN 10
#define TAB_HEIGHT 25
#define BUTTON_WIDTH 100
#define BUTTON_HEIGHT 30

BOOL InitGUI(HINSTANCE hInstance) {
    // Initialize common controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_TAB_CLASSES | ICC_LISTVIEW_CLASSES | ICC_PROGRESS_CLASS;
    InitCommonControlsEx(&icex);
    
    return TRUE;
}

HWND CreateMainWindow(HINSTANCE hInstance, int nCmdShow) {
    // Register window class
    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = g_szClassName;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
    
    if (!RegisterClassExW(&wc)) {
        return NULL;
    }
    
    // Create main window
    HWND hwnd = CreateWindowExW(
        0,
        g_szClassName,
        APP_TITLE,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1200, 800,
        NULL, NULL, hInstance, NULL
    );
    
    if (!hwnd) {
        return NULL;
    }
    
    g_AppState.hMainWnd = hwnd;
    
    // Create menu
    HMENU hMenu = CreateMenu();
    HMENU hFileMenu = CreateMenu();
    
    AppendMenuW(hFileMenu, MF_STRING, IDM_REFRESH, L"&Refresh\tF5");
    AppendMenuW(hFileMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hFileMenu, MF_STRING, IDM_EXIT, L"E&xit");
    
    AppendMenuW(hMenu, MF_POPUP, (UINT_PTR)hFileMenu, L"&File");
    
    HMENU hHelpMenu = CreateMenu();
    AppendMenuW(hHelpMenu, MF_STRING, IDM_ABOUT, L"&About");
    AppendMenuW(hMenu, MF_POPUP, (UINT_PTR)hHelpMenu, L"&Help");
    
    SetMenu(hwnd, hMenu);
    
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    return hwnd;
}

HWND CreateTabControl(HWND hParent) {
    RECT rcClient;
    GetClientRect(hParent, &rcClient);
    
    HWND hTab = CreateWindowW(
        WC_TABCONTROLW,
        L"",
        WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
        MARGIN,
        MARGIN,
        rcClient.right - 2 * MARGIN,
        rcClient.bottom - 2 * MARGIN,
        hParent,
        (HMENU)IDC_TAB,
        GetModuleHandle(NULL),
        NULL
    );
    
    // Add tabs
    TCITEMW tie = {0};
    tie.mask = TCIF_TEXT;
    
    tie.pszText = L"Processes";
    TabCtrl_InsertItem(hTab, TAB_PROCESSES, &tie);
    
    tie.pszText = L"CPU Usage";
    TabCtrl_InsertItem(hTab, TAB_CPU, &tie);
    
    tie.pszText = L"Memory";
    TabCtrl_InsertItem(hTab, TAB_MEMORY, &tie);
    
    tie.pszText = L"Disk Analyzer";
    TabCtrl_InsertItem(hTab, TAB_DISK, &tie);
    
    g_AppState.hTab = hTab;
    g_AppState.currentTab = TAB_PROCESSES;
    
    return hTab;
}

HWND CreateProcessListView(HWND hParent) {
    RECT rcTab;
    GetWindowRect(g_AppState.hTab, &rcTab);
    MapWindowPoints(HWND_DESKTOP, hParent, (LPPOINT)&rcTab, 2);
    
    TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
    
    HWND hListView = CreateWindowW(
        WC_LISTVIEWW,
        L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | WS_BORDER,
        rcTab.left,
        rcTab.top,
        rcTab.right - rcTab.left,
        rcTab.bottom - rcTab.top - BUTTON_HEIGHT - 2 * MARGIN,
        hParent,
        (HMENU)IDC_LISTVIEW,
        GetModuleHandle(NULL),
        NULL
    );
    
    // Set extended styles
    ListView_SetExtendedListViewStyle(hListView, 
        LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    
    // Add columns
    LVCOLUMNW lvc = {0};
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    
    lvc.pszText = L"PID";
    lvc.cx = 80;
    ListView_InsertColumn(hListView, 0, &lvc);
    
    lvc.pszText = L"Process Name";
    lvc.cx = 250;
    ListView_InsertColumn(hListView, 1, &lvc);
    
    lvc.pszText = L"CPU %";
    lvc.cx = 100;
    ListView_InsertColumn(hListView, 2, &lvc);
    
    lvc.pszText = L"Memory";
    lvc.cx = 120;
    ListView_InsertColumn(hListView, 3, &lvc);
    
    lvc.pszText = L"Threads";
    lvc.cx = 80;
    ListView_InsertColumn(hListView, 4, &lvc);
    
    g_AppState.hListView = hListView;
    
    return hListView;
}

void CreateProcessControls(HWND hParent) {
    RECT rcTab;
    GetWindowRect(g_AppState.hTab, &rcTab);
    MapWindowPoints(HWND_DESKTOP, hParent, (LPPOINT)&rcTab, 2);
    TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
    
    // Kill Process button
    g_AppState.hBtnKill = CreateWindowW(
        L"BUTTON",
        L"Kill Process",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        rcTab.left + MARGIN,
        rcTab.bottom - BUTTON_HEIGHT - MARGIN,
        BUTTON_WIDTH,
        BUTTON_HEIGHT,
        hParent,
        (HMENU)IDC_BTN_KILL,
        GetModuleHandle(NULL),
        NULL
    );
    
    // Refresh button
    g_AppState.hBtnRefresh = CreateWindowW(
        L"BUTTON",
        L"Refresh",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        rcTab.left + BUTTON_WIDTH + 2 * MARGIN,
        rcTab.bottom - BUTTON_HEIGHT - MARGIN,
        BUTTON_WIDTH,
        BUTTON_HEIGHT,
        hParent,
        (HMENU)IDC_BTN_REFRESH,
        GetModuleHandle(NULL),
        NULL
    );
}

void CreateCPUControls(HWND hParent) {
    // CPU graph will be drawn directly in the tab area
}

void CreateMemoryControls(HWND hParent) {
    // Memory graph will be drawn directly in the tab area
}

void CreateDiskControls(HWND hParent) {
    RECT rcTab;
    GetWindowRect(g_AppState.hTab, &rcTab);
    MapWindowPoints(HWND_DESKTOP, hParent, (LPPOINT)&rcTab, 2);
    TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
    
    // Drive selection combo box
    g_AppState.hDiskCombo = CreateWindowW(
        L"COMBOBOX",
        L"",
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        rcTab.left + MARGIN,
        rcTab.top + MARGIN,
        150,
        200,
        hParent,
        (HMENU)IDC_DISK_COMBO,
        GetModuleHandle(NULL),
        NULL
    );
    
    // Populate drives
    WCHAR drives[26][4];
    int driveCount = GetAvailableDrives(drives, 26);
    
    for (int i = 0; i < driveCount; i++) {
        SendMessageW(g_AppState.hDiskCombo, CB_ADDSTRING, 0, (LPARAM)drives[i]);
    }
    
    if (driveCount > 0) {
        SendMessageW(g_AppState.hDiskCombo, CB_SETCURSEL, 0, 0);
    }
    
    // Analyze button
    g_AppState.hBtnAnalyze = CreateWindowW(
        L"BUTTON",
        L"Analyze Disk",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        rcTab.left + 170,
        rcTab.top + MARGIN,
        BUTTON_WIDTH + 20,
        BUTTON_HEIGHT,
        hParent,
        (HMENU)IDC_BTN_ANALYZE,
        GetModuleHandle(NULL),
        NULL
    );
    
    // Progress bar
    g_AppState.hProgress = CreateWindowW(
        PROGRESS_CLASSW,
        NULL,
        WS_CHILD | WS_VISIBLE,
        rcTab.left + MARGIN,
        rcTab.top + MARGIN + BUTTON_HEIGHT + 10,
        rcTab.right - rcTab.left - 2 * MARGIN,
        25,
        hParent,
        (HMENU)IDC_PROGRESS,
        GetModuleHandle(NULL),
        NULL
    );
}

void UpdateProcessListView(void) {
    if (!g_AppState.hListView) return;
    
    // Clear existing items
    ListView_DeleteAllItems(g_AppState.hListView);
    
    // Add processes
    for (int i = 0; i < g_AppState.processCount; i++) {
        ProcessInfo* proc = &g_AppState.processes[i];
        
        LVITEMW lvi = {0};
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        
        // PID
        WCHAR pidStr[32];
        swprintf_s(pidStr, 32, L"%u", proc->processID);
        lvi.pszText = pidStr;
        lvi.iSubItem = 0;
        ListView_InsertItem(g_AppState.hListView, &lvi);
        
        // Process name
        ListView_SetItemText(g_AppState.hListView, i, 1, proc->processName);
        
        // CPU %
        WCHAR cpuStr[32];
        swprintf_s(cpuStr, 32, L"%.1f", proc->cpuUsage);
        ListView_SetItemText(g_AppState.hListView, i, 2, cpuStr);
        
        // Memory
        WCHAR memStr[64];
        FormatMemorySize(proc->memoryUsage, memStr, 64);
        ListView_SetItemText(g_AppState.hListView, i, 3, memStr);
        
        // Threads
        WCHAR threadStr[32];
        swprintf_s(threadStr, 32, L"%u", proc->threadCount);
        ListView_SetItemText(g_AppState.hListView, i, 4, threadStr);
    }
}

void UpdateCPUTab(HWND hwnd) {
    RECT rcTab;
    GetWindowRect(g_AppState.hTab, &rcTab);
    MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rcTab, 2);
    TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
    
    HDC hdc = GetDC(hwnd);
    DrawCPUGraph(hdc, &rcTab);
    ReleaseDC(hwnd, hdc);
}

void UpdateMemoryTab(HWND hwnd) {
    RECT rcTab;
    GetWindowRect(g_AppState.hTab, &rcTab);
    MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rcTab, 2);
    TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
    
    HDC hdc = GetDC(hwnd);
    DrawMemoryGraph(hdc, &rcTab);
    ReleaseDC(hwnd, hdc);
}

void UpdateDiskTab(HWND hwnd) {
    RECT rcTab;
    GetWindowRect(g_AppState.hTab, &rcTab);
    MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rcTab, 2);
    TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
    
    // Adjust for controls at top
    rcTab.top += 80;
    
    HDC hdc = GetDC(hwnd);
    
    if (g_AppState.diskStats.analyzing) {
        // Show analyzing message
        HBRUSH hBrush = CreateSolidBrush(RGB(20, 20, 20));
        FillRect(hdc, &rcTab, hBrush);
        DeleteObject(hBrush);
        
        SetTextColor(hdc, RGB(200, 200, 200));
        SetBkMode(hdc, TRANSPARENT);
        
        WCHAR msg[] = L"Analyzing disk... Please wait.";
        DrawTextW(hdc, msg, -1, &rcTab, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    } else if (!g_AppState.diskStats.analyzing) {
        // Draw results (show output even if no fragmentation found)
        int chartHeight = (rcTab.bottom - rcTab.top) / 2;
        RECT chartRect = { rcTab.left, rcTab.top, rcTab.right, rcTab.top + chartHeight };
        
        DrawFragmentationChart(hdc, &chartRect, g_AppState.diskStats.fragmentationPercent);
        
        // Draw fragmented files list
        RECT listRect = { rcTab.left + MARGIN, rcTab.top + chartHeight + 10, 
                         rcTab.right - MARGIN, rcTab.bottom - MARGIN };
        
        HBRUSH hBrush = CreateSolidBrush(RGB(20, 20, 20));
        FillRect(hdc, &listRect, hBrush);
        DeleteObject(hBrush);
        
        SetTextColor(hdc, RGB(200, 200, 200));
        SetBkMode(hdc, TRANSPARENT);
        
        WCHAR header[] = L"Top Fragmented Files:";
        TextOutW(hdc, listRect.left + 5, listRect.top + 5, header, (int)wcslen(header));
        
        int textY = listRect.top + 30;
        int maxFiles = (listRect.bottom - textY) / 20;
        if (maxFiles > 15) maxFiles = 15;
        
        if (g_AppState.diskStats.fragmentedFileCount == 0) {
            WCHAR msg[] = L"No fragmented files found - disk is in good condition!";
            TextOutW(hdc, listRect.left + 5, textY, msg, (int)wcslen(msg));
        }
        
        for (DWORD i = 0; i < g_AppState.diskStats.fragmentedFileCount && i < (DWORD)maxFiles; i++) {
            FragmentedFileInfo* fileInfo = &g_AppState.diskStats.fragmentedFiles[i];
            
            WCHAR text[512];
            double fileSizeMB = fileInfo->fileSize / (1024.0 * 1024.0);
            
            swprintf_s(text, 512, L"%d. %s (%u fragments, %.1f MB)", 
                i + 1, fileInfo->fileName, fileInfo->fragmentCount, fileSizeMB);
            
            TextOutW(hdc, listRect.left + 10, textY, text, (int)wcslen(text));
            textY += 20;
        }
    } else {
        // Show initial message
        HBRUSH hBrush = CreateSolidBrush(RGB(20, 20, 20));
        FillRect(hdc, &rcTab, hBrush);
        DeleteObject(hBrush);
        
        SetTextColor(hdc, RGB(200, 200, 200));
        SetBkMode(hdc, TRANSPARENT);
        
        WCHAR msg[] = L"Select a drive and click 'Analyze Disk' to begin.";
        DrawTextW(hdc, msg, -1, &rcTab, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    
    ReleaseDC(hwnd, hdc);
}

void OnTabChange(void) {
    int newTab = TabCtrl_GetCurSel(g_AppState.hTab);
    
    // Hide all controls
    if (g_AppState.hListView) ShowWindow(g_AppState.hListView, SW_HIDE);
    if (g_AppState.hBtnKill) ShowWindow(g_AppState.hBtnKill, SW_HIDE);
    if (g_AppState.hBtnRefresh) ShowWindow(g_AppState.hBtnRefresh, SW_HIDE);
    if (g_AppState.hBtnAnalyze) ShowWindow(g_AppState.hBtnAnalyze, SW_HIDE);
    if (g_AppState.hDiskCombo) ShowWindow(g_AppState.hDiskCombo, SW_HIDE);
    if (g_AppState.hProgress) ShowWindow(g_AppState.hProgress, SW_HIDE);
    
    // Show appropriate controls
    switch (newTab) {
        case TAB_PROCESSES:
            ShowWindow(g_AppState.hListView, SW_SHOW);
            ShowWindow(g_AppState.hBtnKill, SW_SHOW);
            ShowWindow(g_AppState.hBtnRefresh, SW_SHOW);
            break;
            
        case TAB_DISK:
            ShowWindow(g_AppState.hBtnAnalyze, SW_SHOW);
            ShowWindow(g_AppState.hDiskCombo, SW_SHOW);
            ShowWindow(g_AppState.hProgress, SW_SHOW);
            break;
    }
    
    g_AppState.currentTab = newTab;
    InvalidateRect(g_AppState.hMainWnd, NULL, TRUE);
}

void OnKillProcessClick(void) {
    int selectedIndex = ListView_GetNextItem(g_AppState.hListView, -1, LVNI_SELECTED);
    
    if (selectedIndex == -1) {
        MessageBoxW(g_AppState.hMainWnd, L"Please select a process to kill.", 
                   L"No Process Selected", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    ProcessInfo* proc = &g_AppState.processes[selectedIndex];
    
    WCHAR msg[256];
    swprintf_s(msg, 256, L"Are you sure you want to kill '%s' (PID: %u)?", 
              proc->processName, proc->processID);
    
    int result = MessageBoxW(g_AppState.hMainWnd, msg, L"Confirm Kill Process",
                            MB_YESNO | MB_ICONWARNING);
    
    if (result == IDYES) {
        if (KillProcess(proc->processID)) {
            MessageBoxW(g_AppState.hMainWnd, L"Process terminated successfully.", 
                       L"Success", MB_OK | MB_ICONINFORMATION);
            UpdateProcessList();
            UpdateProcessListView();
        } else {
            MessageBoxW(g_AppState.hMainWnd, L"Failed to terminate process. Access denied.", 
                       L"Error", MB_OK | MB_ICONERROR);
        }
    }
}

void OnRefreshClick(void) {
    UpdateProcessList();
    UpdateProcessListView();
}

void OnAnalyzeDiskClick(void) {
    int selIndex = (int)SendMessageW(g_AppState.hDiskCombo, CB_GETCURSEL, 0, 0);
    
    if (selIndex == CB_ERR) {
        MessageBoxW(g_AppState.hMainWnd, L"Please select a drive to analyze.", 
                   L"No Drive Selected", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    WCHAR driveLetter[4];
    SendMessageW(g_AppState.hDiskCombo, CB_GETLBTEXT, selIndex, (LPARAM)driveLetter);
    
    StartDiskAnalysis(driveLetter);
    
    // Reset progress bar
    SendMessageW(g_AppState.hProgress, PBM_SETPOS, 0, 0);
}

void FormatMemorySize(SIZE_T bytes, WCHAR* buffer, int bufferSize) {
    double value = (double)bytes;
    const WCHAR* units[] = { L"B", L"KB", L"MB", L"GB", L"TB" };
    int unitIndex = 0;
    
    while (value >= 1024.0 && unitIndex < 4) {
        value /= 1024.0;
        unitIndex++;
    }
    
    swprintf_s(buffer, bufferSize, L"%.2f %s", value, units[unitIndex]);
}

void FormatPercentage(double percent, WCHAR* buffer, int bufferSize) {
    swprintf_s(buffer, bufferSize, L"%.1f%%", percent);
}

void ApplyDarkMode(HWND hwnd) {
    // Windows 10+ dark mode support (requires dwmapi.h and linking dwmapi.lib)
    // Note: DwmSetWindowAttribute may not be available in all SDK versions
    // Suppress unused parameter warning if not implemented
    (void)hwnd;
    
    // Uncomment if dwmapi.h properly included:
    // BOOL dark = TRUE;
    // DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            // Create tab control
            CreateTabControl(hwnd);
            
            // Create controls for each tab
            CreateProcessListView(hwnd);
            CreateProcessControls(hwnd);
            CreateCPUControls(hwnd);
            CreateMemoryControls(hwnd);
            CreateDiskControls(hwnd);
            
            // Initial state
            OnTabChange();
            
            // Start refresh timer
            SetTimer(hwnd, TIMER_REFRESH, REFRESH_INTERVAL, NULL);
            break;
            
        case WM_TIMER:
            if (wParam == TIMER_REFRESH) {
                // Update data based on current tab
                switch (g_AppState.currentTab) {
                    case TAB_PROCESSES:
                        UpdateProcessList();
                        UpdateProcessListView();
                        break;
                        
                    case TAB_CPU:
                        GetCurrentCPUUsage();
                        UpdateCPUHistory(g_AppState.currentCPU);
                        // Only invalidate the tab content area, not the whole window
                        if (g_AppState.hTab) {
                            RECT rcTab;
                            GetWindowRect(g_AppState.hTab, &rcTab);
                            MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rcTab, 2);
                            TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
                            InvalidateRect(hwnd, &rcTab, FALSE);
                        }
                        break;
                        
                    case TAB_MEMORY:
                        UpdateMemoryStats();
                        // Only invalidate the tab content area
                        if (g_AppState.hTab) {
                            RECT rcTab;
                            GetWindowRect(g_AppState.hTab, &rcTab);
                            MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rcTab, 2);
                            TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
                            InvalidateRect(hwnd, &rcTab, FALSE);
                        }
                        break;
                        
                    case TAB_DISK:
                        // Always invalidate disk tab to show results
                        if (g_AppState.hTab) {
                            RECT rcTab;
                            GetWindowRect(g_AppState.hTab, &rcTab);
                            MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rcTab, 2);
                            TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
                            InvalidateRect(hwnd, &rcTab, FALSE);
                        }
                        break;
                }
            }
            break;
            
        case WM_NOTIFY: {
            LPNMHDR pnmhdr = (LPNMHDR)lParam;
            
            if (pnmhdr->idFrom == IDC_TAB && pnmhdr->code == TCN_SELCHANGE) {
                OnTabChange();
            }
            break;
        }
            
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IDC_BTN_KILL:
                    OnKillProcessClick();
                    break;
                    
                case IDC_BTN_REFRESH:
                    OnRefreshClick();
                    break;
                    
                case IDC_BTN_ANALYZE:
                    OnAnalyzeDiskClick();
                    break;
                    
                case IDM_REFRESH:
                    OnRefreshClick();
                    break;
                    
                case IDM_EXIT:
                    PostQuitMessage(0);
                    break;
                    
                case IDM_ABOUT:
                    MessageBoxW(hwnd, 
                        L"Windows Task Manager Clone\n\n"
                        L"Built with Win32 API in C\n"
                        L"Features:\n"
                        L"- Process Manager\n"
                        L"- CPU Monitor\n"
                        L"- Memory Viewer\n"
                        L"- Disk Fragmentation Analyzer\n\n"
                        L"© 2025",
                        L"About", MB_OK | MB_ICONINFORMATION);
                    break;
            }
            break;
            
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            
            // Only draw if painting the tab content area
            switch (g_AppState.currentTab) {
                case TAB_CPU:
                    UpdateCPUTab(hwnd);
                    break;
                    
                case TAB_MEMORY:
                    UpdateMemoryTab(hwnd);
                    break;
                    
                case TAB_DISK:
                    UpdateDiskTab(hwnd);
                    break;
                    
                case TAB_PROCESSES:
                    // Process list is handled by ListView, no custom painting needed
                    break;
            }
            
            EndPaint(hwnd, &ps);
            break;
        }
            
        case WM_SIZE:
            // Resize controls
            if (g_AppState.hTab) {
                RECT rcClient;
                GetClientRect(hwnd, &rcClient);
                
                SetWindowPos(g_AppState.hTab, NULL,
                    MARGIN, MARGIN,
                    rcClient.right - 2 * MARGIN,
                    rcClient.bottom - 2 * MARGIN,
                    SWP_NOZORDER);
                
                // Recreate controls for new size
                if (g_AppState.hListView) {
                    RECT rcTab;
                    GetWindowRect(g_AppState.hTab, &rcTab);
                    MapWindowPoints(HWND_DESKTOP, hwnd, (LPPOINT)&rcTab, 2);
                    TabCtrl_AdjustRect(g_AppState.hTab, FALSE, &rcTab);
                    
                    SetWindowPos(g_AppState.hListView, NULL,
                        rcTab.left, rcTab.top,
                        rcTab.right - rcTab.left,
                        rcTab.bottom - rcTab.top - BUTTON_HEIGHT - 2 * MARGIN,
                        SWP_NOZORDER);
                }
                
                InvalidateRect(hwnd, NULL, TRUE);
            }
            break;
            
        case WM_DESTROY:
            KillTimer(hwnd, TIMER_REFRESH);
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    
    return 0;
}
