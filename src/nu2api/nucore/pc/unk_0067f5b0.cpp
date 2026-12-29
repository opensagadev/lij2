// from lij1 nu2api/nucore/pc/nufile_pc.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
#include <windows.h>

struct NuFileInfo {
    u32 flags;         // 0x0
    u32 size;          // 0x4
    u8 created_second; // 0x8
    u8 created_minute; // 0x9
    u8 created_hour;   // 0xa
    u8 created_day;    // 0xb
    u8 created_month;  // 0xc
    u8 pad0d;
    i16 created_year; // 0xe
    u8 second;        // 0x10
    u8 minute;        // 0x11
    u8 hour;          // 0x12
    u8 day;           // 0x13
    u8 month;         // 0x14
    u8 pad15;
    i16 year;     // 0x16
    char name[1]; // 0x18
    u8 pad19[0x3];
};

i32 NuFileGetInfo(char *path, NuFileInfo *info) {
    WIN32_FILE_ATTRIBUTE_DATA attributes;
    SYSTEMTIME time;
    u32 flags;

    GetFileAttributesExA(path, GetFileExInfoStandard, &attributes);
    flags = (attributes.dwFileAttributes & FILE_ATTRIBUTE_ENCRYPTED) | 0x400;
    flags >>= 9;
    flags |= attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
    flags >>= 1;
    flags |= ~(attributes.dwFileAttributes << 1) & 2;
    info->flags = flags;
    info->name[0] = 0;
    info->size = attributes.nFileSizeLow;
    FileTimeToSystemTime(&attributes.ftCreationTime, &time);
    info->created_year = (i16)time.wYear;
    info->created_month = (u8)time.wMonth;
    info->created_day = (u8)time.wDay;
    info->created_hour = (u8)time.wHour;
    info->created_minute = (u8)time.wMinute;
    info->created_second = (u8)time.wSecond;
    FileTimeToSystemTime(&attributes.ftLastWriteTime, &time);
    info->year = (i16)time.wYear;
    info->month = (u8)time.wMonth;
    info->day = (u8)time.wDay;
    info->hour = (u8)time.wHour;
    info->minute = (u8)time.wMinute;
    info->second = (u8)time.wSecond;
    return 1;
}
