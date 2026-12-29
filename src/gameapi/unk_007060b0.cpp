// from lij1 legogame/unk_0051e9e0.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <float.h>
#include <string.h>
#include <errno.h>
int FUN_006fed80(void);
extern const GUID PcPlatformPolicyClassId;
extern const GUID PcPlatformPolicyInterfaceId;
extern char PcExecutableFilename[];
extern HWND g_hwnd;
struct PC_PLATFORM_POLICY;

struct PC_PLATFORM_POLICY_METHODS {
    u8 pad00[0x8];
    ULONG(__stdcall *release)(PC_PLATFORM_POLICY *self); // 0x8
    u8 pad0c[0xc];
    HRESULT(__stdcall *check)(PC_PLATFORM_POLICY *self, BSTR name, BOOL *out); // 0x18
};

struct PC_PLATFORM_POLICY {
    PC_PLATFORM_POLICY_METHODS *methods;
};

extern "C" i32 PcPlatformPolicy(u8 report_error) {
    BOOL allowed = TRUE;
    PC_PLATFORM_POLICY *policy = NULL;
    u8 initialized_com = CoInitialize(NULL) >= 0;
    HRESULT result = CoCreateInstance(PcPlatformPolicyClassId, NULL, 1, PcPlatformPolicyInterfaceId, (void **)&policy);
    if (result >= 0 && policy != NULL) {
        WCHAR executable[260] = {0};
        MultiByteToWideChar(0, 0, PcExecutableFilename, 260, executable, 260);
        BSTR name = SysAllocString(executable);
        HRESULT check_result = policy->methods->check(policy, name, &allowed);
        if (name != NULL) {
            SysFreeString(name);
        }
        if (check_result < 0) {
            allowed = FALSE;
        }
    } else {
        allowed = TRUE;
    }
    if (policy != NULL) {
        policy->methods->release(policy);
    }
    if (initialized_com) {
        CoUninitialize();
    }
    if (!allowed && report_error) {
        FUN_006fed80();
        MessageBoxA(g_hwnd, "You do not have sufficient permissions to play this game.", "Insufficient Permissions", MB_ICONERROR);
    }
    return allowed == TRUE;
}
