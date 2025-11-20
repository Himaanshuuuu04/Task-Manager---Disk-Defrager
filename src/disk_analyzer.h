#ifndef DISK_ANALYZER_H
#define DISK_ANALYZER_H

#include "common.h"

// Note: VOLUME_BITMAP_BUFFER, STARTING_VCN_INPUT_BUFFER, and 
// RETRIEVAL_POINTERS_BUFFER are already defined in winioctl.h
// (included via windows.h in common.h)

// Initialize disk analyzer
BOOL InitDiskAnalyzer(void);

// Cleanup disk analyzer
void CleanupDiskAnalyzer(void);

// Analyze disk fragmentation (runs in separate thread)
DWORD WINAPI AnalyzeDiskFragmentation(LPVOID lpParam);

// Get list of available drives
int GetAvailableDrives(WCHAR drives[][4], int maxDrives);

// Check if file is fragmented
BOOL IsFileFragmented(HANDLE hFile, DWORD* fragmentCount);

// Calculate fragmentation percentage
double CalculateFragmentationPercent(DiskFragStats* stats);

// Draw fragmentation pie chart
void DrawFragmentationChart(HDC hdc, RECT* rect, double fragPercent);

// Start disk analysis
void StartDiskAnalysis(const WCHAR* driveLetter);

#endif // DISK_ANALYZER_H
