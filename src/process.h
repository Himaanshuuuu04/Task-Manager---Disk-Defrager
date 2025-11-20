#ifndef PROCESS_H
#define PROCESS_H

#include "common.h"

// Initialize process monitoring
BOOL InitProcessMonitor(void);

// Cleanup process monitoring
void CleanupProcessMonitor(void);

// Enumerate all running processes
int EnumerateProcesses(ProcessInfo* processes, int maxCount);

// Get CPU usage for a specific process
double GetProcessCPUUsage(HANDLE hProcess);

// Get memory usage for a specific process
SIZE_T GetProcessMemoryUsage(HANDLE hProcess);

// Kill a process by PID
BOOL KillProcess(DWORD processID);

// Update process list in AppState
void UpdateProcessList(void);

#endif // PROCESS_H
