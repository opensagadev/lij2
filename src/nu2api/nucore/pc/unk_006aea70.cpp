// from lb1 nu2api/nucore/pc/nufile_pc.cpp

#include "../../nufile/nupsfile.h"
#include <string.h>

// The fields of nupad_gen.cpp's NUFILEDEVICE these use.
struct NUFILEDEVICE {
    i32 id; // 0x0, 1 = no directories (NuFileOpenDir returns 0x1000), 2 = ";1"
    u8 pad4[0x22c - 4];
    i32 (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                          i32 size); // 0x22c
};

extern NUFILEDEVICE *nudir_default_device;
i32 NuSysDirOpen(char *path);

NUFILEDEVICE *NuFileGetDeviceFromPath(char *path);

i32 NuFileOpenDir(char *path) {
    char buf[256];
    NUFILEDEVICE *device = NuFileGetDeviceFromPath(path);
    if (device == NULL) {
        device = nudir_default_device;
    }
    device->format_name_fn(device, buf, path, 0x100);
    if (device->id == 2) {
        strcat(buf, ";1");
    }
    if (device->id == 1) {
        return 0x1000;
    }
    i32 dir = NuSysDirOpen(buf);
    if (dir < 0) {
        return 0;
    }
    return dir + 1;
}
