// from lb1 nu2api/nucore/pc/nutime_pc.cpp

#include "../../../batman/pcsettings_unk.h"
#include "../common.h"
#include <windows.h>
LARGE_INTEGER g_nuTimeStart;

LARGE_INTEGER g_nuTimeFrequency;

// Ticks since NuTimeInitPS, wrapping past the 63-bit limit.
void NuTimeGetTicksPS(u32 *low, u32 *high) {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    if (counter.QuadPart > g_nuTimeStart.QuadPart) {
        counter.QuadPart -= g_nuTimeStart.QuadPart;
    } else {
        counter.QuadPart += 0x7fffffffffffffffLL - g_nuTimeStart.QuadPart;
    }
    *low = (u32)counter.QuadPart;
    *high = (u32)(counter.QuadPart >> 32);
}

void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high) {
    *low = (u32)g_nuTimeFrequency.QuadPart;
    *high = (u32)(g_nuTimeFrequency.QuadPart >> 32);
}

// Samples the counter pinned to CPU 0, then restores the affinity.
void NuTimeInitPS(void) {
    DWORD_PTR process_mask = 1;
    DWORD_PTR system_mask = 1;
    if (!GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask)) {
        process_mask = 1;
    }
    SetProcessAffinityMask(GetCurrentProcess(), 1);
    QueryPerformanceCounter(&g_nuTimeStart);
    QueryPerformanceFrequency(&g_nuTimeFrequency);
    SetProcessAffinityMask(GetCurrentProcess(), process_mask);
}
