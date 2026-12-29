// from lij1 nu2api/nucore/pc/unk_006ba800.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
#include <windows.h>

struct NUSYSDIRTIME_s {
    u8 second; // 0x0
    u8 minute; // 0x1
    u8 hour;   // 0x2
    u8 day;    // 0x3
    u8 month;  // 0x4
    u8 year;   // 0x5
    u8 zero;   // 0x6
};

struct NUSYSDIRENTRY_s {
    u32 mode; // 0x0
    u8 pad04[0x4];
    u32 size; // 0x8
    u8 pad0c;
    NUSYSDIRTIME_s created; // 0xd
    u8 pad14[0x9];
    NUSYSDIRTIME_s written; // 0x1d
    u8 pad24[0x1c];
    char name[MAX_PATH]; // 0x40
};

i32 NuSysDirRead(i32 dir, NUSYSDIRENTRY_s *entry);
void lij1_fn_006b90f0(i32 error);

struct NUFILEDIRTIME_s {
    u8 second; // 0x0
    u8 minute; // 0x1
    u8 hour;   // 0x2
    u8 day;    // 0x3
    u8 month;  // 0x4
    u8 pad05;
    u16 year; // 0x6
};

struct NUFILEDIRENTRY_s {
    u32 attrib;              // 0x0
    u32 size;                // 0x4
    NUFILEDIRTIME_s created; // 0x8
    NUFILEDIRTIME_s written; // 0x10
    char name[MAX_PATH];     // 0x18
};

i32 NuFileReadDir(i32 file, NUFILEDIRENTRY_s *out) {
    NUSYSDIRENTRY_s entry;
    i32 len = 0;
    if (file >= 0x1000) {
        return 0;
    }
    i32 result = NuSysDirRead(file - 1, &entry);
    if (result > 0) {
        out->attrib = ((((((entry.mode >> 2) & 0x800) | (entry.mode & 0x100)) >> 2 | (entry.mode & 0x80)) >> 2 | (entry.mode & 0x40)) >> 4);
        out->size = entry.size;
        out->created.second = entry.created.second;
        out->created.minute = entry.created.minute;
        out->created.hour = entry.created.hour;
        out->created.day = entry.created.day;
        out->created.month = entry.created.month;
        out->created.year = entry.created.year + (entry.created.zero << 8);
        out->written.second = entry.written.second;
        out->written.minute = entry.written.minute;
        out->written.hour = entry.written.hour;
        out->written.day = entry.written.day;
        out->written.month = entry.written.month;
        out->written.year = entry.written.year + (entry.written.zero << 8);
        strcpy(out->name, entry.name);
        len = strlen(out->name);
    } else if (result < 0) {
        lij1_fn_006b90f0(result);
    }
    return len;
}
