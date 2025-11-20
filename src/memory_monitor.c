#include "memory_monitor.h"

BOOL InitMemoryMonitor(void) {
    // Initialize memory stats
    memset(&g_AppState.memStats, 0, sizeof(MemoryStats));
    return TRUE;
}

void CleanupMemoryMonitor(void) {
    // Cleanup if needed
}

BOOL GetMemoryStats(MemoryStats* stats) {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    
    if (!GlobalMemoryStatusEx(&memInfo)) {
        return FALSE;
    }
    
    stats->totalPhysicalMem = memInfo.ullTotalPhys;
    stats->availPhysicalMem = memInfo.ullAvailPhys;
    stats->usedPhysicalMem = memInfo.ullTotalPhys - memInfo.ullAvailPhys;
    stats->usagePercent = (double)memInfo.dwMemoryLoad;
    
    return TRUE;
}

void UpdateMemoryStats(void) {
    GetMemoryStats(&g_AppState.memStats);
}

void DrawMemoryGraph(HDC hdc, RECT* rect) {
    int width = rect->right - rect->left;
    int height = rect->bottom - rect->top;
    
    // Background
    HBRUSH hBrush = CreateSolidBrush(RGB(20, 20, 20));
    FillRect(hdc, rect, hBrush);
    DeleteObject(hBrush);
    
    // Calculate bar width
    int barWidth = width - 40;
    int barHeight = 40;
    int barX = rect->left + 20;
    int barY = rect->top + height / 2 - barHeight / 2;
    
    // Draw background bar
    RECT barRect = { barX, barY, barX + barWidth, barY + barHeight };
    hBrush = CreateSolidBrush(RGB(50, 50, 50));
    FillRect(hdc, &barRect, hBrush);
    DeleteObject(hBrush);
    
    // Draw used memory bar
    double usagePercent = g_AppState.memStats.usagePercent;
    int usedWidth = (int)(barWidth * usagePercent / 100.0);
    
    RECT usedRect = { barX, barY, barX + usedWidth, barY + barHeight };
    
    // Color based on usage
    COLORREF barColor;
    if (usagePercent < 50.0) {
        barColor = RGB(0, 200, 0);  // Green
    } else if (usagePercent < 80.0) {
        barColor = RGB(255, 200, 0);  // Orange
    } else {
        barColor = RGB(255, 0, 0);  // Red
    }
    
    hBrush = CreateSolidBrush(barColor);
    FillRect(hdc, &usedRect, hBrush);
    DeleteObject(hBrush);
    
    // Draw border
    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, barRect.left, barRect.top, barRect.right, barRect.bottom);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    
    // Draw text information
    SetTextColor(hdc, RGB(200, 200, 200));
    SetBkMode(hdc, TRANSPARENT);
    
    WCHAR text[256];
    int textY = rect->top + 20;
    
    // Total memory
    double totalGB = g_AppState.memStats.totalPhysicalMem / (1024.0 * 1024.0 * 1024.0);
    swprintf_s(text, 256, L"Total Physical Memory: %.2f GB", totalGB);
    TextOutW(hdc, rect->left + 20, textY, text, (int)wcslen(text));
    textY += 30;
    
    // Used memory
    double usedGB = g_AppState.memStats.usedPhysicalMem / (1024.0 * 1024.0 * 1024.0);
    swprintf_s(text, 256, L"Used Memory: %.2f GB", usedGB);
    TextOutW(hdc, rect->left + 20, textY, text, (int)wcslen(text));
    textY += 30;
    
    // Available memory
    double availGB = g_AppState.memStats.availPhysicalMem / (1024.0 * 1024.0 * 1024.0);
    swprintf_s(text, 256, L"Available Memory: %.2f GB", availGB);
    TextOutW(hdc, rect->left + 20, textY, text, (int)wcslen(text));
    textY += 30;
    
    // Usage percentage
    swprintf_s(text, 256, L"Memory Usage: %.1f%%", usagePercent);
    TextOutW(hdc, rect->left + 20, textY, text, (int)wcslen(text));
    
    // Draw percentage on bar
    swprintf_s(text, 256, L"%.1f%%", usagePercent);
    SetTextColor(hdc, RGB(255, 255, 255));
    RECT percentRect = barRect;
    DrawTextW(hdc, text, -1, &percentRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    // Draw per-process memory usage (top 10)
    textY = barY + barHeight + 40;
    SetTextColor(hdc, RGB(200, 200, 200));
    
    TextOutW(hdc, rect->left + 20, textY, L"Top Memory Consumers:", 21);
    textY += 25;
    
    // Sort processes by memory usage (simple bubble sort for top 10)
    ProcessInfo sortedProcs[10];
    int topCount = 0;
    
    for (int i = 0; i < g_AppState.processCount && (size_t)topCount < 10; i++) {
        ProcessInfo* proc = &g_AppState.processes[i];
        
        if (proc->memoryUsage > 0) {
            // Find insertion position
            int insertPos = topCount;
            for (int j = 0; j < topCount; j++) {
                if (proc->memoryUsage > sortedProcs[j].memoryUsage) {
                    insertPos = j;
                    break;
                }
            }
            
            // Shift and insert
            if (topCount < 10) {
                for (int j = topCount; j > insertPos; j--) {
                    sortedProcs[j] = sortedProcs[j - 1];
                }
                sortedProcs[insertPos] = *proc;
                topCount++;
            }
        }
    }
    
    // Display top processes
    for (int i = 0; i < topCount && i < 8; i++) {
        double memMB = sortedProcs[i].memoryUsage / (1024.0 * 1024.0);
        swprintf_s(text, 256, L"%d. %s: %.1f MB", 
            i + 1, sortedProcs[i].processName, memMB);
        TextOutW(hdc, rect->left + 30, textY, text, (int)wcslen(text));
        textY += 20;
    }
}
