// from saga-pc nu2api/nucore_pc_includes.cpp

#include "../nu2api/nucore/common.h"
#include <windows.h>
#include <stdarg.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern "C" i32 FileDeviceFormatDefaultName(char *destination, char *path, i32 maximum_size);
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 FileHostMovePath(char *destination, char *source) {
    char formatted_destination[256];
    char formatted_source[256];
    FileDeviceFormatDefaultName(formatted_source, source, 256);
    FileDeviceFormatDefaultName(formatted_destination, destination, 256);
    DeleteFileA(formatted_destination);
    return MoveFileA(formatted_source, formatted_destination);
}
