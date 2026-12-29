// from lij1 legogame/pc/windows.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
extern u32 g_pcScreenSaverEnabled;

struct PC_STICKYKEYS_V {
    u8 pad00[0x8];
};

struct PC_FILTERKEYS_V {
    u8 pad00[0x18];
};

extern struct PC_STICKYKEYS PcStickyKeys;
extern struct PC_STICKYKEYS PcToggleKeys;
extern struct PC_FILTERKEYS PcFilterKeys;
__declspec(dllimport) i32 __stdcall SystemParametersInfoA(u32 action, u32 param, void *data, u32 flags);
__declspec(dllimport) u32 __stdcall SetThreadExecutionState(u32 flags);
extern "C" __declspec(noinline) void FUN_0069e720(void);
extern void *g_unk00fd8074;
extern i32 g_unk00fd8084;
extern void *lij1_var_00921b54;
extern char g_unk00fc8c70[];
extern "C" void SetAccessibility(u8 restore);
extern void NuPCProcessCommandLineArguments(char *);
extern "C" i32 PcPlatformPolicy(u8 report_error);
extern "C" void CpuDetectFeatures(void);
extern void NuLanguageSet(i32 value);
extern "C" void FUN_00aad1c0(void *, void *);
extern void *(__stdcall *g_unk010afa44)(i32);
extern void(__stdcall *g_unk010afa40)(void *);
extern void(__stdcall *g_unk010afe6c)(i32, i32);

extern "C" i32 __stdcall FUN_00706200(void *hinst, void *prev, char *cmdline, i32 ncmdshow) {
    g_unk00fd8074 = hinst;
    g_unk00fd8084 = ncmdshow;
    SystemParametersInfoA(0x3a, 8, &(*(PC_STICKYKEYS_V *)&PcStickyKeys), 0);
    SystemParametersInfoA(0x34, 8, &(*(PC_STICKYKEYS_V *)&PcToggleKeys), 0);
    SystemParametersInfoA(0x32, 0x18, &(*(PC_FILTERKEYS_V *)&PcFilterKeys), 0);
    SetAccessibility(0);
    SystemParametersInfoA(0x10, 0, &g_pcScreenSaverEnabled, 2);
    SystemParametersInfoA(0x11, 0, 0, 2);
    SetThreadExecutionState(0x80000003);
    CpuDetectFeatures();
    g_unk010afe6c(0, 2);
    NuLanguageSet(2);
    NuPCProcessCommandLineArguments(cmdline);
    if ((u8)PcPlatformPolicy(1)) {
        g_unk010afa40(g_unk010afa44(1));
        FUN_00aad1c0(lij1_var_00921b54, g_unk00fc8c70);
    }
    FUN_0069e720();
    return 0;
}
