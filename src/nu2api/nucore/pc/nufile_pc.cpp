// from lb1 nu2api/nucore/pc/nufile_pc.cpp

#include "../../nufile/nupsfile.h"
#include "../common.h"
#include "../nustub.h"
#include "../nuthread.h"
#include <math.h>
#include <string.h>
#include <windows.h>

// --- NuFile directory API over NuSysDir
// ---------------------------------------

// The fields of nupad_gen.cpp's NUFILEDEVICE these use.
struct NUFILEDEVICE {
    i32 id; // 0x0, 1 = no directories (NuFileOpenDir returns 0x1000), 2 = ";1"
    u8 pad4[0x22c - 4];
    i32 (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                          i32 size); // 0x22c
};

extern NUFILEDEVICE g_unk0099f4a0;

NUFILEDEVICE *nudir_default_device = &g_unk0099f4a0;
HANDLE g_nuPSFileHandles[33] = {
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
};
// LockCount of a freshly initialised section.
LONG g_nuCritSecUnlocked = -1;
volatile i32 g_nuPSFileCritSec = -1; // -1 until the first open
i32 nusysdir_count = 0;
// --- NuThread ---------------------------------------------------------------

volatile i32 g_nuCritSecCount = 0;
char *nusysdir_names[16] = {0};
u8 g_nuThreadUsed[16] = {0};
int bgProcInitialised = 0;

// --- NuSysDir ---------------------------------------------------------------

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// One NuSysDirRead result. Times are local, one byte per field.
struct NUSYSDIRTIME_s {
    u8 second; // 0x0
    u8 minute; // 0x1
    u8 hour;   // 0x2
    u8 day;    // 0x3
    u8 month;  // 0x4
    u8 year;   // 0x5, low byte of the full year
    u8 zero;   // 0x6
};

struct NUSYSDIRENTRY_s {
    u32 mode; // 0x00, 0x100 read, 0x180 read-only (sic), +0x2000 directory
    u8 pad4[8 - 4];
    u32 size; // 0x08
    u8 pad0c;
    NUSYSDIRTIME_s created; // 0x0d
    u8 pad14;
    NUSYSDIRTIME_s accessed; // 0x15
    u8 pad1c;
    NUSYSDIRTIME_s written; // 0x1d
    u32 u24;                // 0x24
    u8 pad28[0x40 - 0x28];
    char name[MAX_PATH]; // 0x40
};

HANDLE nusysdir_handles[16];
WIN32_FIND_DATAA nusysdir_finddata[16];

i32 NuSysDirRead(i32 dir, NUSYSDIRENTRY_s *entry) {
    FILETIME local;
    SYSTEMTIME st;
    WIN32_FIND_DATAA *data = &nusysdir_finddata[dir];
    u32 mode = 0x100;
    if (data->dwFileAttributes & FILE_ATTRIBUTE_READONLY) {
        mode = 0x180;
    }
    if (data->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
        mode += 0x2000;
    }
    entry->mode = mode;
    entry->size = nusysdir_finddata[dir].nFileSizeLow;
    entry->u24 = 0;
    strcpy(entry->name, nusysdir_finddata[dir].cFileName);
    FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftCreationTime, &local);
    FileTimeToSystemTime(&local, &st);
    entry->created.second = (u8)st.wSecond;
    entry->created.minute = (u8)st.wMinute;
    entry->created.hour = (u8)st.wHour;
    entry->created.day = (u8)st.wDay;
    entry->created.month = (u8)st.wMonth;
    entry->created.year = (u8)st.wYear;
    entry->created.zero = 0;
    FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftLastWriteTime, &local);
    FileTimeToSystemTime(&local, &st);
    entry->written.second = (u8)st.wSecond;
    entry->written.minute = (u8)st.wMinute;
    entry->written.hour = (u8)st.wHour;
    entry->written.day = (u8)st.wDay;
    entry->written.month = (u8)st.wMonth;
    entry->written.year = (u8)st.wYear;
    entry->written.zero = 0;
    FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftLastAccessTime, &local);
    FileTimeToSystemTime(&local, &st);
    entry->accessed.second = (u8)st.wSecond;
    entry->accessed.minute = (u8)st.wMinute;
    entry->accessed.hour = (u8)st.wHour;
    entry->accessed.day = (u8)st.wDay;
    entry->accessed.month = (u8)st.wMonth;
    entry->accessed.year = (u8)st.wYear;
    entry->accessed.zero = 0;
    if (data->dwFileAttributes == 0xffffffff) {
        return 0;
    }
    if (FindNextFileA(nusysdir_handles[dir], data) != 1) {
        data->dwFileAttributes = 0xffffffff;
    }
    return strlen(entry->name);
}

NUFILEDEVICE *NuFileGetDeviceFromPath(char *path);
void Unk_006e25b0(i32 error); // empty in the release build

// What NuFileReadDir returns (saga saveload reads it as raw bytes).
struct NUFILEDIRTIME_s {
    u8 second; // 0x0
    u8 minute; // 0x1
    u8 hour;   // 0x2
    u8 day;    // 0x3
    u8 month;  // 0x4
    u8 pad5;
    u16 year; // 0x6
};

struct NUFILEDIRENTRY_s {
    u32 attrib;              // 0x00, 1 read, 2 write, 4 exec, 8 directory
    u32 size;                // 0x04
    NUFILEDIRTIME_s created; // 0x08
    NUFILEDIRTIME_s written; // 0x10
    char name[MAX_PATH];     // 0x18
};

i32 NuFileCreateDir(char *path) {
    SECURITY_ATTRIBUTES sa;

    sa.bInheritHandle = TRUE;
    sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = NULL;
    return CreateDirectoryA(path, &sa);
}

i32 NuFileCreatePath(char *path) {
    return 0;
}

struct NuFileInfo {
    u32 flags;
    u32 size;
    u8 created_second;
    u8 created_minute;
    u8 created_hour;
    u8 created_day;
    u8 created_month;
    i16 created_year;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    i16 year;
    char name[1];
};

i32 NuFileDelete(char *path) {
    return DeleteFileA(path);
}

// volatile like the count: other threads change LockCount between two reads.
// Section ids start at 1: the code's base, 0x00b039a0, is one element before
// the array and inside nusysdir_handles. NuThreadCreateCriticalSection allows a
// 13th section, which lands on g_nuFileAppDirectory.
volatile CRITICAL_SECTION g_nuCritSecs[12];

void NuThreadDestroyCriticalSection(i32 cs) {
}

struct nuthread_s {
    HANDLE thread;
    HANDLE signal;
};

nuthread_s g_nuThreads[16];

static inline i32 NuThreadFindFree(void) {
    i32 i = 0;
    do {
        if (g_nuThreadUsed[i] == 0) {
            return i;
        }
        i++;
    } while (i < 16);
    return -1;
}

void NuThreadSignalSend(i32 thread) {
    ReleaseSemaphore(g_nuThreads[thread].signal, 1, NULL);
}

void NuThreadSignalRecieve(i32 thread) {
    WaitForSingleObject(g_nuThreads[thread].signal, INFINITE);
}

void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout) {
    WaitForSingleObject(g_nuThreads[thread].signal, timeout);
}

// getpointer (nufile_ps_unk.cpp 0x006e3220), inlined here: this file and
// that one are one translation unit in the original.
static inline i32 NuPSFileFreeSlot(void) {
    i32 i;
    for (i = 0; i < 64; i++) {
        if (g_nuPSFileHandles[i] == INVALID_HANDLE_VALUE) {
            return i;
        }
    }
    return -1;
}

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
struct NetStatCounters { // size 0x10
    u32 values[4];       // 0x0
    NetStatCounters();
    void Clear();
    NetStatCounters &KeepMax(const NetStatCounters &other);
    NetStatCounters &operator+=(const NetStatCounters &other);
    NetStatCounters &operator-=(const NetStatCounters &other);
};

struct Unk_006e40a0_s {
    Unk_006e40a0_s *Get();
};

Unk_006e40a0_s *Unk_006e40a0_s::Get() {
    return this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gamelib/net/NetStats.cpp
void NetStatCounters::Clear() {
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
}
