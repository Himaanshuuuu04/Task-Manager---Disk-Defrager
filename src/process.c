#include "process.h"

// Static variables for CPU calculation
static ULONGLONG lastCPU = 0;
static ULONGLONG lastSysCPU = 0;
static ULONGLONG lastUserCPU = 0;
static int numProcessors = 0;

BOOL InitProcessMonitor(void) {
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    numProcessors = sysInfo.dwNumberOfProcessors;
    
    lastCPU = 0;
    lastSysCPU = 0;
    lastUserCPU = 0;
    
    return TRUE;
}

void CleanupProcessMonitor(void) {
    // Cleanup if needed
}

int EnumerateProcesses(ProcessInfo* processes, int maxCount) {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return 0;
    }
    
    PROCESSENTRY32W pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32W);
    
    int count = 0;
    
    if (Process32FirstW(hSnapshot, &pe32)) {
        do {
            if (count >= maxCount) break;
            
            ProcessInfo* pInfo = &processes[count];
            pInfo->processID = pe32.th32ProcessID;
            wcscpy_s(pInfo->processName, MAX_PATH, pe32.szExeFile);
            pInfo->threadCount = pe32.cntThreads;
            
            // Open process handle
            pInfo->hProcess = OpenProcess(
                PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_TERMINATE,
                FALSE,
                pe32.th32ProcessID
            );
            
            if (pInfo->hProcess) {
                // Get memory usage
                pInfo->memoryUsage = GetProcessMemoryUsage(pInfo->hProcess);
                
                // CPU usage will be calculated separately over time
                pInfo->cpuUsage = 0.0;
            } else {
                pInfo->memoryUsage = 0;
                pInfo->cpuUsage = 0.0;
            }
            
            count++;
            
        } while (Process32NextW(hSnapshot, &pe32));
    }
    
    CloseHandle(hSnapshot);
    return count;
}

double GetProcessCPUUsage(HANDLE hProcess) {
    if (!hProcess) return 0.0;
    
    FILETIME ftCreation, ftExit, ftKernel, ftUser;
    
    if (!GetProcessTimes(hProcess, &ftCreation, &ftExit, &ftKernel, &ftUser)) {
        return 0.0;
    }
    
    ULONGLONG now = ((ULONGLONG)ftKernel.dwLowDateTime | ((ULONGLONG)ftKernel.dwHighDateTime << 32)) +
                    ((ULONGLONG)ftUser.dwLowDateTime | ((ULONGLONG)ftUser.dwHighDateTime << 32));
    
    static ULONGLONG lastTime = 0;
    static ULONGLONG lastCPUTime = 0;
    
    ULONGLONG currentTime = GetTickCount64();
    
    if (lastTime == 0) {
        lastTime = currentTime;
        lastCPUTime = now;
        return 0.0;
    }
    
    ULONGLONG timeDiff = currentTime - lastTime;
    ULONGLONG cpuDiff = now - lastCPUTime;
    
    lastTime = currentTime;
    lastCPUTime = now;
    
    if (timeDiff == 0) return 0.0;
    
    // Convert to percentage
    double percent = (cpuDiff * 100.0) / (timeDiff * 10000.0 * numProcessors);
    
    return (percent > 100.0) ? 100.0 : percent;
}

SIZE_T GetProcessMemoryUsage(HANDLE hProcess) {
    if (!hProcess) return 0;
    
    PROCESS_MEMORY_COUNTERS_EX pmc;
    pmc.cb = sizeof(PROCESS_MEMORY_COUNTERS_EX);
    
    if (GetProcessMemoryInfo(hProcess, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize;
    }
    
    return 0;
}

BOOL KillProcess(DWORD processID) {
    HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, processID);
    
    if (!hProcess) {
        return FALSE;
    }
    
    BOOL result = TerminateProcess(hProcess, 1);
    CloseHandle(hProcess);
    
    return result;
}

void UpdateProcessList(void) {
    // Close previous handles
    for (int i = 0; i < g_AppState.processCount; i++) {
        if (g_AppState.processes[i].hProcess) {
            CloseHandle(g_AppState.processes[i].hProcess);
        }
    }
    
    // Enumerate new processes
    g_AppState.processCount = EnumerateProcesses(
        g_AppState.processes,
        MAX_PROCESSES
    );
}
