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

void Unk006d24b0(...);

// ids 1..0x3ff: saga's FILEINFO (file_info[id - 1])
struct FILEBUFINFO;

typedef struct fileinfo_s {
    int handle;              // 0x00
    __int64 pos;             // 0x08, read position
    __int64 file_pos;        // 0x10
    __int64 file_len;        // 0x18
    __int64 buf_start;       // 0x20
    int buf_len;             // 0x28
    int use_buf;             // 0x2c
    int unused;              // 0x30
    int i34;                 // 0x34
    int mode;                // 0x38
    struct FILEBUFINFO *buf; // 0x3c
} FILEINFO;

struct FILEBUFINFO {
    FILEINFO *file_info;
    int time;
    char data[0x400];
};

// ids 0x2000..
struct NuFileUnk0b00878 {
    int i0;
    int i4;
    int i8;
    int ic;
};

extern FILEINFO file_info[0x21];

extern NuFileUnk0b00878 g_nuFileUnk0b00878[256];

extern int g_nuFileUnk0b038a4;

__int64 NuFileOpenSize(int id);

void NuFileUnk006d9400(int id);

int NuFileEOF(int file) {
    __int64 position = NuFilePos(file);
    __int64 size = NuFileOpenSize(file);
    return position >= size;
}

int NuFileWrite(int file, void *data, int size);

void NuFileClose(int file) {
    FILEINFO *info;

    if (file >= 0x2000) {
        if (g_nuFileUnk0b038a4) {
            g_nuFileUnk0b00878[file - 0x2000].i0 = -1;
            g_nuFileUnk0b00878[file - 0x2000].i4 = -1;
            g_nuFileUnk0b00878[file - 0x2000].i8 = -1;
            g_nuFileUnk0b00878[file - 0x2000].ic = -1;
        }
        return;
    }
    if (file >= 0x1000) {
        return;
    }
    if (file >= 0x400) {
        NuFileUnk006d9400(file);
        return;
    }
    file -= 1;
    while (NuPSFileClose(file) < 0) {
        Unk006d24b0();
    }
    info = &file_info[file];
    if (info->buf != 0) {
        info->buf->file_info = 0;
    }
    memset(info, 0, sizeof(FILEINFO));
}

int NuMemFileWrite(int file, void *data, int size);

int NuFileWrite(int file, void *data, int size) {
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileWrite(file, data, size);
    }
    file -= 1;
    return NuPSFileWrite(file, data, size);
}

int NuFileWrite(int file, void *data, int size);

int NuFileWrite(int file, void *data, int size);

int NuFileWrite(int file, void *data, int size);

extern NuFileUnk0b00878 g_nuFileUnk0b00878[256];

extern int g_nuFileUnk0b038a4;

extern NuFileUnk0b00878 g_nuFileUnk0b00878[256];

extern int g_nuFileUnk0b038a4;
