// from lb1 nu2api/nufile/pc/nufile_ps_unk.cpp

#include "../../nucore/common.h"
#include "../../nucore/nustring.h"
#include "../nupsfile.h"
#include <windows.h>
extern HANDLE g_nuPSFileHandles[33];

i32 NuPSFileRead(i32 fh, void *buf, i32 size) {
    DWORD read = 0;
    ReadFile(g_nuPSFileHandles[fh], buf, size, &read, NULL);
    return read;
}

i32 NuPSFileWrite(i32 fh, void *buf, i32 size) {
    DWORD written = 0;
    if (WriteFile(g_nuPSFileHandles[fh], buf, size, &written, NULL)) {
        return written;
    }
    return 0;
}

__int64 NuPSFileLSeek(i32 fh, __int64 offset, i32 whence) {
    LARGE_INTEGER dist;
    LARGE_INTEGER pos;
    DWORD method;

    switch (whence) {
        case 0:
            method = FILE_BEGIN;
            break;
        case 1:
            method = FILE_CURRENT;
            break;
        default:
            method = FILE_END;
            break;
    }
    pos.QuadPart = 0;
    dist.QuadPart = offset;
    if (SetFilePointerEx(g_nuPSFileHandles[fh], dist, &pos, method)) {
        return pos.QuadPart;
    }
    return -1;
}
