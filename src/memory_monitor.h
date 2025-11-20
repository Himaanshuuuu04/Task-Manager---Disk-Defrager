#ifndef MEMORY_MONITOR_H
#define MEMORY_MONITOR_H

#include "common.h"

// Initialize memory monitoring
BOOL InitMemoryMonitor(void);

// Cleanup memory monitoring
void CleanupMemoryMonitor(void);

// Get current memory statistics
BOOL GetMemoryStats(MemoryStats* stats);

// Update memory statistics in AppState
void UpdateMemoryStats(void);

// Draw memory usage visualization
void DrawMemoryGraph(HDC hdc, RECT* rect);

#endif // MEMORY_MONITOR_H
