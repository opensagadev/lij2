// from lb1 nu2api/nucore/nupad_gen.cpp

#include "../nu3d/shader_alloc_unk.h"
#include "../nufile/nufpar.h"
#include "../nufile/nupsfile.h"
#include "../numath/nufloat.h"
#include "nuapi_unk.h"
#include "nufile.h"
#include "numem.h"
#include "nupad.h"
#include "nustring.h"
#include "nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
void NuFileClose(int);

struct NuPadUnk0067dc20 {
    int a;
    int b;
};

void NuFParDestroy(nufpar_s *p_) {
    NuPadUnk0067dc20 *p = (NuPadUnk0067dc20 *)p_;
    p->a = 0;
    NuFileClose(p->b);
}

struct NUFILEDEVICE {
    int id;      // 0x0
    int unit_id; // 0x4
    int f08;
    int f0c;
    char separator; // 0x10
    unsigned char pad11[3];
    int f14;
    int f18;
    int f1c;
    int f20;
    unsigned char pad24[0x34 - 0x24];
    char name[16];      // 0x34
    int match_len;      // 0x44
    int name_len;       // 0x48
    char root[0x20];    // 0x4c
    char desc[0x40];    // 0x6c
    char app_dir[0x80]; // 0xac (saga cur_dir)
    char sys_dir[0x80]; // 0x12c
    char dll_dir[0x80]; // 0x1ac
    int (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                          int size);             // 0x22c
    int (*interrogate_fn)(NUFILEDEVICE *device); // 0x230
};

extern NUFILEDEVICE devices[16];
extern int numdevices;
int NuStrNICmp(const char *a, const char *b, int n);

NUFILEDEVICE *NuFileGetDeviceFromPath(char *path) {
    NUFILEDEVICE *device;
    int i;
    int device_idx;

    device = NULL;
    for (i = 0; i < 8; i++) {
        if (path[i] == ':') {
            break;
        }
    }
    if (i < 8) {
        for (device_idx = 0; device_idx < numdevices; device_idx++) {
            if (NuStrNICmp(path, devices[device_idx].name, devices[device_idx].match_len) == 0) {
                device = &devices[device_idx];
                break;
            }
        }
    }
    return device;
}

__int64 NuFilePos(int file);

__int64 NuFilePos(int file);

int NuStrNICmp(const char *a, const char *b, int n);

__int64 NuFileSeek(int file, __int64 offset, int whence);

void NuFileClose(int file);

struct NuFileAddress {
    void *address;
    __int64 position;
};

extern NuFileAddress *addr_pos;
extern int pos_count;
__int64 NuFilePos(int file);

void NuFileSetAddress(int file, void *address) {
    int index;
    if (address != NULL) {
        for (index = 0; index < pos_count; ++index) {
            if (addr_pos[index].address == address) {
                break;
            }
        }
        if (index == pos_count) {
            ++pos_count;
        }
        addr_pos[index].address = address;
        addr_pos[index].position = NuFilePos(file);
    }
}

int NuFileWriteInt(int file, int value);

__int64 NuFileSeek(int file, __int64 offset, int whence);

int NuFileWriteInt(int file, int value);

// Integer expression parser (saga nu2api/nucore/nurdpi.cpp).
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);

struct NuFileReadBlock {
    int tag;
    int size;
    __int64 position;
};

extern NuFileReadBlock nufile_blkinfo[1024];
extern int blkcnt;
__int64 NuFilePos(int file);

void NuFileEndBlkRead(int file) {
    int index = --blkcnt;
    __int64 position = NuFilePos(file);
    if (position != nufile_blkinfo[index].position + nufile_blkinfo[index].size) {
        NuFileSeek(file, nufile_blkinfo[index].position + nufile_blkinfo[index].size, 0);
    }
}

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

extern NuFileWriteBlock nufile_wblkinfo[1024];
extern int wblkcnt;

void NuFileBeginBlkWrite(int file, int tag, int negative_size) {
    int index = wblkcnt++;
    nufile_wblkinfo[index].position = NuFilePos(file);
    nufile_wblkinfo[index].tag = tag;
    nufile_wblkinfo[index].size_sign = negative_size == 1 ? -1 : 1;
    NuFileWriteInt(file, tag);
    NuFileWriteInt(file, tag);
}

extern NUFILEDEVICE devices[16];
extern NUFILEDEVICE devices[16];
