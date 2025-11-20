#ifndef CPU_MONITOR_H
#define CPU_MONITOR_H

#include "common.h"

// Initialize CPU monitoring with PDH
BOOL InitCPUMonitor(void);

// Cleanup CPU monitoring
void CleanupCPUMonitor(void);

// Get current CPU usage percentage
double GetCurrentCPUUsage(void);

// Update CPU history for graphing
void UpdateCPUHistory(double cpuValue);

// Draw CPU usage graph
void DrawCPUGraph(HDC hdc, RECT* rect);

#endif // CPU_MONITOR_H
