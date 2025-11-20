#include "cpu_monitor.h"

BOOL InitCPUMonitor(void) {
    PDH_STATUS status;
    
    // Initialize CPU query
    status = PdhOpenQuery(NULL, 0, &g_AppState.cpuQuery);
    if (status != ERROR_SUCCESS) {
        return FALSE;
    }
    
    // Add CPU counter
    status = PdhAddEnglishCounter(
        g_AppState.cpuQuery,
        L"\\Processor(_Total)\\% Processor Time",
        0,
        &g_AppState.cpuCounter
    );
    
    if (status != ERROR_SUCCESS) {
        PdhCloseQuery(g_AppState.cpuQuery);
        return FALSE;
    }
    
    // Collect initial data
    PdhCollectQueryData(g_AppState.cpuQuery);
    
    // Initialize history
    g_AppState.cpuHistoryIndex = 0;
    for (int i = 0; i < MAX_GRAPH_POINTS; i++) {
        g_AppState.cpuHistory[i].value = 0.0;
        g_AppState.cpuHistory[i].timestamp = 0;
    }
    
    return TRUE;
}

void CleanupCPUMonitor(void) {
    if (g_AppState.cpuQuery) {
        PdhCloseQuery(g_AppState.cpuQuery);
        g_AppState.cpuQuery = NULL;
    }
}

double GetCurrentCPUUsage(void) {
    PDH_STATUS status;
    PDH_FMT_COUNTERVALUE counterVal;
    
    // Collect data
    status = PdhCollectQueryData(g_AppState.cpuQuery);
    if (status != ERROR_SUCCESS) {
        return 0.0;
    }
    
    // Get formatted value
    status = PdhGetFormattedCounterValue(
        g_AppState.cpuCounter,
        PDH_FMT_DOUBLE,
        NULL,
        &counterVal
    );
    
    if (status != ERROR_SUCCESS) {
        return 0.0;
    }
    
    double cpuUsage = counterVal.doubleValue;
    
    // Clamp to 0-100
    if (cpuUsage < 0.0) cpuUsage = 0.0;
    if (cpuUsage > 100.0) cpuUsage = 100.0;
    
    g_AppState.currentCPU = cpuUsage;
    
    return cpuUsage;
}

void UpdateCPUHistory(double cpuValue) {
    int index = g_AppState.cpuHistoryIndex;
    
    g_AppState.cpuHistory[index].value = cpuValue;
    g_AppState.cpuHistory[index].timestamp = GetTickCount();
    
    g_AppState.cpuHistoryIndex = (index + 1) % MAX_GRAPH_POINTS;
}

void DrawCPUGraph(HDC hdc, RECT* rect) {
    int width = rect->right - rect->left;
    int height = rect->bottom - rect->top;
    
    // Create background
    HBRUSH hBrush = CreateSolidBrush(RGB(20, 20, 20));
    FillRect(hdc, rect, hBrush);
    DeleteObject(hBrush);
    
    // Draw grid lines
    HPEN hGridPen = CreatePen(PS_SOLID, 1, RGB(50, 50, 50));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hGridPen);
    
    // Horizontal grid lines (every 25%)
    for (int i = 1; i < 4; i++) {
        int y = rect->top + (height * i / 4);
        MoveToEx(hdc, rect->left, y, NULL);
        LineTo(hdc, rect->right, y);
    }
    
    // Vertical grid lines
    for (int i = 1; i < 6; i++) {
        int x = rect->left + (width * i / 6);
        MoveToEx(hdc, x, rect->top, NULL);
        LineTo(hdc, x, rect->bottom);
    }
    
    SelectObject(hdc, hOldPen);
    DeleteObject(hGridPen);
    
    // Draw CPU usage line
    HPEN hLinePen = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));
    SelectObject(hdc, hLinePen);
    
    // Calculate spacing (unused for now, but useful for optimization)
    // int pointsPerPixel = (MAX_GRAPH_POINTS > width) ? (MAX_GRAPH_POINTS / width) : 1;
    // int pixelSpacing = (width > MAX_GRAPH_POINTS) ? (width / MAX_GRAPH_POINTS) : 1;
    
    BOOL firstPoint = TRUE;
    
    for (int i = 0; i < MAX_GRAPH_POINTS; i++) {
        int index = (g_AppState.cpuHistoryIndex + i) % MAX_GRAPH_POINTS;
        double value = g_AppState.cpuHistory[index].value;
        
        int x = rect->left + (i * width / MAX_GRAPH_POINTS);
        int y = rect->bottom - (int)((value / 100.0) * height);
        
        if (y < rect->top) y = rect->top;
        if (y > rect->bottom) y = rect->bottom;
        
        if (firstPoint) {
            MoveToEx(hdc, x, y, NULL);
            firstPoint = FALSE;
        } else {
            LineTo(hdc, x, y);
        }
    }
    
    SelectObject(hdc, hOldPen);
    DeleteObject(hLinePen);
    
    // Draw border
    HPEN hBorderPen = CreatePen(PS_SOLID, 1, RGB(100, 100, 100));
    SelectObject(hdc, hBorderPen);
    SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rect->left, rect->top, rect->right, rect->bottom);
    SelectObject(hdc, hOldPen);
    DeleteObject(hBorderPen);
    
    // Draw labels
    SetTextColor(hdc, RGB(200, 200, 200));
    SetBkMode(hdc, TRANSPARENT);
    
    WCHAR label[64];
    swprintf_s(label, 64, L"CPU Usage: %.1f%%", g_AppState.currentCPU);
    
    RECT textRect = *rect;
    textRect.top += 10;
    textRect.left += 10;
    DrawTextW(hdc, label, -1, &textRect, DT_LEFT | DT_TOP);
    
    // Draw scale
    for (int i = 0; i <= 4; i++) {
        int percent = i * 25;
        int y = rect->bottom - (height * i / 4);
        
        swprintf_s(label, 64, L"%d%%", percent);
        TextOutW(hdc, rect->left + 5, y - 8, label, (int)wcslen(label));
    }
}
