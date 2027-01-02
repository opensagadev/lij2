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

// ids 0x400..0x7ff
struct NuFileUnk0afa0a8 {
    int start;
    int end;
    int i8;
    int ic;
    int i10;
};

// ids 0x800..0xfff
struct NuFileUnk0ae3f80 {
    int *p0;
    int i4;
    __int64 i8;
    __int64 i10;
    int i18;
    int i1c;
    int i20;
    volatile int i24; // is_used
    int i28;
    unsigned char pad[0x30 - 0x2c];
};

extern FILEINFO file_info[0x21];

struct numemfile_s {
    char *buffer;
    char *end;
    char *ptr;
    i32 mode;
    i32 used;
};

extern numemfile_s memfiles[20];
extern NuFileUnk0ae3f80 g_nuFileUnk0ae3f80[20];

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

struct NuFileDevice_s;
extern NuFileDevice_s *g_unk00e6bfb4;
extern NUFILEDEVICE devices[16];
extern int numdevices;
extern NUFILEDEVICE enum_devices[16];
extern int enum_numdevices;

int NuFileEnumerateDevices(NUFILEDEVICE **result) {
    int count = 0;
    for (int index = 0; index < numdevices; ++index) {
        if ((devices[index].interrogate_fn(&devices[index]) & 2) != 0) {
            continue;
        }
        enum_devices[count] = devices[index];
        ++count;
    }
    *result = enum_devices;
    enum_numdevices = count;
    return count;
}

int NuFileGetDevices(NUFILEDEVICE **result) {
    if (result != NULL) {
        *result = enum_devices;
    }
    return enum_numdevices;
}

int NuFileFormatName(char *dest, char *name, int capacity) {
    return (*(NUFILEDEVICE **)&g_unk00e6bfb4)->format_name_fn((*(NUFILEDEVICE **)&g_unk00e6bfb4), dest, name, capacity);
}

int NuMemFileOpenSize(int file) {
    file -= 0x400;
    return ((NuFileUnk0afa0a8 *)memfiles)[file].end - ((NuFileUnk0afa0a8 *)memfiles)[file].start;
}

void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

struct NUDATOPENFILEINFO {
    int dat_file; // 0x0
    int info_idx; // 0x4
    __int64 pos;  // 0x8
};

void *NuMemFileAddr(int file) {
    return (void *)((NuFileUnk0afa0a8 *)memfiles)[file - 0x400].i8;
}

// Copies the directory part of path (up to the last '\\' or '/', inclusive)
// into dest; returns its length.
int NuFileExtractPath(char *dest, char *path) {
    char *p;
    char *q;
    int len;

    p = strrchr(path, '\\');
    q = strrchr(path, '/');
    if (q > p) {
        p = q;
    }
    if (p != NULL) {
        p++;
    } else {
        p = path;
    }
    len = p - path;
    strncpy(dest, path, len);
    dest[len] = '\0';
    return len;
}

// Copies the file name of path without its extension into dest; returns its
// length.
int NuFileExtractFile(char *dest, char *path) {
    char *start;
    char *q;
    char *end;
    int len;

    start = strrchr(path, '\\');
    q = strrchr(path, '/');
    if (q > start) {
        start = q;
    }
    if (start != NULL) {
        start++;
    } else {
        start = path;
    }
    end = strrchr(path, '.');
    if (end == NULL) {
        end = path + strlen(path);
    }
    len = end - start;
    strncpy(dest, start, len);
    dest[len] = '\0';
    return len;
}

__int64 NuDatFilePos(int file) {
    NuFileUnk0ae3f80 *info;

    file -= 0x800;
    info = g_nuFileUnk0ae3f80 + file;
    return info->i10 - info->i8;
}

// from saga-pc nu2api/nucore_includes.c
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <stdlib.h>
#pragma pack(push, 4)
#pragma pack(pop)
extern "C" u32 NuDatFileHash(char *nameTcs);

extern "C" u32 NuDatFileHash(char *nameTcs) {
    u32 hash = 0x811c9dc5;
    char *cursor;

    for (cursor = nameTcs; *cursor != '\0'; cursor++) {
        hash ^= *cursor;
        hash *= 0x199933;
    }
    return hash;
}

void NuDatFileClose(int file) {
    NuFileUnk0ae3f80 *info;

    file -= 0x800;
    info = g_nuFileUnk0ae3f80 + file;
    if (info->i20 >= 0) {
        info->p0[info->i20 * 4 + 0xd] = -1;
    }
    info->i24 = 0;
}

int NuDatFileOpenSize(int file) {
    NuFileUnk0ae3f80 *info;

    file -= 0x800;
    info = &g_nuFileUnk0ae3f80[file];
    if (info->i28 != 0) {
        return info->i1c;
    }
    return info->i18;
}

struct NUDATHDR;
int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

struct NUDATFILEINFO {
    int i0;
    int i4;
    int len; // 0x8
    int ic;
};

struct NUDFNODE {
    i16 child_idx;   // 0x0
    i16 sibling_idx; // 0x2
    char *name;      // 0x4
};

struct NUDATHDR {
    int version;
    int file_count;
    NUDATFILEINFO *file_info;        // 0x8
    int tree_node_count;             // 0xc
    NUDFNODE *file_tree;             // 0x10
    int leaf_names_len;              // 0x14
    char *leaf_names;                // 0x18
    unsigned int *hash_idxs;         // 0x1c
    int hash_count;                  // 0x20
    int hashes_len;                  // 0x24
    char *hashes;                    // 0x28
    NUDATOPENFILEINFO open_files[8]; // 0x30
    i16 unknown;                     // 0xb0
    i16 mode;                        // 0xb2
    int unknown2;                    // 0xb4
    int unknown3;                    // 0xb8
    char *name;                      // 0xbc
};

int NuFileStatus(int file) {
    int _unused = 0;

    if (file >= 0x400) {
        return 0;
    }
    if (file >= 0x800) {
        file -= 0x800;
        NuFileUnk0ae3f80 *info = g_nuFileUnk0ae3f80 + file;
        NUDATOPENFILEINFO *open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
        return NuFileStatus(open_info->dat_file);
    }
    file -= 1;
    return _unused;
}

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

extern int DontDoFileUpperCaseHack;

void NuFileUpCase(NUFILEDEVICE *device, char *filepath) {
    char separator;

    if (device != NULL) {
        separator = device->separator;
    } else {
        separator = '\\';
    }

    if (DontDoFileUpperCaseHack) {
        for (; *filepath != '\0'; filepath++) {
            if (*filepath == '\\' || *filepath == '/') {
                *filepath = separator;
            }
        }
    } else {
        for (; *filepath != '\0'; filepath++) {
            switch (*filepath) {
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                case 'g':
                case 'h':
                case 'i':
                case 'j':
                case 'k':
                case 'l':
                case 'm':
                case 'n':
                case 'o':
                case 'p':
                case 'q':
                case 'r':
                case 's':
                case 't':
                case 'u':
                case 'v':
                case 'w':
                case 'x':
                case 'y':
                case 'z':
                    *filepath -= 0x20;
                    break;
                case '/':
                case '\\':
                    *filepath = separator;
                    break;
            }
        }
    }
}

void NuFileReldirFix(NUFILEDEVICE *device, char *path) {
    char *cursor;
    char *inner;

    cursor = inner = path;
    while (*cursor != '\0') {
        if (*cursor == device->separator && cursor[1] == '.' && cursor[2] == '.' && cursor[3] == device->separator) {
            inner = cursor;
            while (inner > path) {
                inner--;
                if (*inner == device->separator) {
                    cursor += 3;
                    break;
                }
                if (*inner == ':') {
                    inner++;
                    cursor += 4;
                    break;
                }
            }
        }
        *inner = *cursor;
        inner++;
        cursor++;
    }
    *inner = '\0';
}

extern int datsys_offset;

__int64 NuDatCalcPos(NUDATHDR *header, int index) {
    __int64 pos = index;

    if (header->version <= -2) {
        pos <<= 8;
    }
    pos += datsys_offset;
    return pos;
}

static int OpenDatFileBase(NUDATHDR *hdr, int file_idx) {
    NUDATOPENFILEINFO *open_file;

    open_file = hdr->open_files + file_idx;
    if (open_file->dat_file == 0) {
        open_file->dat_file = NuFileOpenDF(hdr->name, hdr->mode, NULL, 0);
        open_file->pos = 0;
    }
    return open_file->dat_file;
}

// Integer expression parser (saga nu2api/nucore/nurdpi.cpp).
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);

typedef struct nufilepakhdr_s {
    u32 type;
    u32 item_count;
    u32 file_size;
    u32 checksum;
    u32 flags;
    u32 decrypted_checksum;
} NUFILEPAKHDR;

typedef struct nufilepakitemattr_s {
    u32 required : 1;
    u32 removed : 1;
} NUFILEPAKITEMATTR;

typedef struct nufilepakitem_s {
    i32 name_offset;
    i32 data_offset;
    i32 size;
    i32 alignment;
    NUFILEPAKITEMATTR attr;
    void *pre_move_fn;
    void *post_move_fn;
} NUFILEPAKITEM;

extern i32 fpk_err;

// from lij1 nu2api/nucore/unk_006a9af0.cpp
#include <xmmintrin.h>

typedef struct fileextinfo_s {
    char extension[13]; // 0x0
    char type;          // 0xd
    char platform;      // 0xe
    char len;           // 0xf
} FILEEXTINFO;

extern FILEEXTINFO extensions[0x60];

int NuFileExtGetExt(char *dst, int dst_size, int type) {
    FILEEXTINFO *info;
    char *src;
    int i;

    for (info = extensions; info != 0; info++) {
        if (info->platform == 4 && info->type == type) {
            if (dst_size < info->len) {
                return 0;
            }
            src = info->extension + info->len;
            for (i = 0; i < info->len; i++) {
                dst[i] = *--src;
            }
            dst[i] = 0;
            return 1;
        }
    }
    return 0;
}

u32 NuFilePakGetSize(void *hdr_ptr) {
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    u32 size = hdr->file_size;
    fpk_err = 0;
    return size;
}

void NuFilePakRelocate(void *hdr_ptr, void *dest) {
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    u32 size = hdr->file_size;
    fpk_err = 0;
    memcpy(dest, hdr, size);
}

static NUFILEPAKITEM *GetItems(NUFILEPAKHDR *hdr) {
    switch (hdr->type) {
        case 0x12345678:
            return (NUFILEPAKITEM *)((char *)hdr + 0xc);
        default:
            return (NUFILEPAKITEM *)((char *)hdr + 0x14);
        case 0x1234567a:
            return (NUFILEPAKITEM *)(hdr + 1);
    }
}

i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf) {
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    NUFILEPAKITEM *items;
    u32 i;

    if (hdr->item_count == 0) {
        return 0;
    }
    items = GetItems(hdr);
    fpk_err = 0;
    for (i = 0; i < hdr->item_count; i++) {
        if (!items[i].attr.removed) {
            if (items[i].attr.required) {
                if (items[i].alignment != 0) {
                    buf->addr = (buf->addr + items[i].alignment - 1) & ~(items[i].alignment - 1);
                }
                if (buf->addr != (u32)items[i].data_offset) {
                    NuMemCpy(buf->u8_ptr, (unsigned char *)hdr + items[i].data_offset, items[i].size);
                    items[i].data_offset = buf->addr - (u32)hdr;
                }
                buf->addr += items[i].size;
            } else {
                items[i].attr.removed = 1;
            }
        }
    }
    return 1;
}

i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr, i32 *size) {
    NUFILEPAKHDR *hdr;
    NUFILEPAKITEM *item;

    fpk_err = 0;
    hdr = (NUFILEPAKHDR *)hdr_ptr;
    item_handle -= 1;
    if (item_handle >= 0 && item_handle < hdr->item_count) {
        item = GetItems(hdr);
        item = &item[item_handle];
        if (!item->attr.removed) {
            if (addr != NULL) {
                *addr = (void *)((char *)hdr_ptr + item->data_offset);
            }
            if (size != NULL) {
                *size = item->size;
            }
            return 1;
        }
    }
    return 0;
}

i32 NuFilePakSetItemRequired(void *hdr_ptr, i32 item_handle, i32 required) {
    fpk_err = 0;
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    --item_handle;
    if (item_handle >= 0 && item_handle < hdr->item_count) {
        NUFILEPAKITEM *items = GetItems(hdr);
        items = &items[item_handle];
        if (!items->attr.removed) {
            items->attr.required = required;
        }
        return 1;
    }
    return 0;
}

int NuFileStatus(int file);

extern NuFileDevice_s *g_unk00e6bfb4;
extern NuFileDevice_s *g_unk00e6bfb4;
extern NUFILEDEVICE enum_devices[16];
extern NUFILEDEVICE devices[16];
extern numemfile_s memfiles[20];
extern int enum_numdevices;
extern "C" unsigned char buffer[0x2000];
extern int DontDoFileUpperCaseHack;
extern int datsys_offset;
extern NuFileDevice_s *g_unk00e6bfb4;
extern NUFILEDEVICE enum_devices[16];
extern NUFILEDEVICE devices[16];
extern numemfile_s memfiles[20];
extern int enum_numdevices;
extern "C" unsigned char buffer[0x2000];
extern int DontDoFileUpperCaseHack;
extern int datsys_offset;

NUFILEDEVICE *NuFileFindDevice(int id, int unit) {
    if (id == -3) {
        return (*(NUFILEDEVICE **)&g_unk00e6bfb4);
    }
    if (id == -2 || id == -1) {
        id = 2;
    }
    for (int index = 0; index < numdevices; ++index) {
        if (devices[index].id == id && (unit < 0 || unit == devices[index].unit_id)) {
            return &devices[index];
        }
    }
    return NULL;
}

int NuFileRefreshDevices(NUFILEDEVICE **result) {
    int count = numdevices;
    for (int index = 0; index < count; ++index) {
        if (devices[index].id == 1) {
            devices[index].id = -1;
        }
    }
    if (result != NULL) {
        *result = devices;
    }
    return count;
}

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

__int64 NuFileSeek(int file, __int64 offset, int whence);

__int64 NuDatFileSeek(int file, __int64 offset, int whence) {
    NuFileUnk0ae3f80 *info;
    NUDATOPENFILEINFO *open_info;
    __int64 offset_in_dat;

    file -= 0x800;
    info = &g_nuFileUnk0ae3f80[file];
    open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
    switch (whence) {
        default:
            offset_in_dat = info->i8;
            break;
        case 1:
            offset_in_dat = info->i10;
            break;
        case 2:
            offset_in_dat = info->i18 + info->i8;
            break;
    }
    info->i10 = NuFileSeek(open_info->dat_file, offset_in_dat + offset, 0);
    open_info->pos = info->i10;
    return info->i10;
}

int NuMemFileOpen(void *buf, int buf_size, int mode) {
    int i;

    if (buf_size > 0 && (mode == 0 || mode == 1)) {
        for (i = 0; i < 20; i++) {
            if (!((NuFileUnk0afa0a8 *)memfiles)[i].i10) {
                ((NuFileUnk0afa0a8 *)memfiles)[i].start = (int)buf;
                ((NuFileUnk0afa0a8 *)memfiles)[i].end = (int)buf + buf_size;
                ((NuFileUnk0afa0a8 *)memfiles)[i].i8 = ((NuFileUnk0afa0a8 *)memfiles)[i].start;
                ((NuFileUnk0afa0a8 *)memfiles)[i].ic = mode;
                ((NuFileUnk0afa0a8 *)memfiles)[i].i10 = 1;
                return i + 0x400;
            }
        }
    }
    return 0;
}

int NuMemFileWrite(int file, void *data, int size) {
    file -= 0x400;
    size = ((NuFileUnk0afa0a8 *)memfiles)[file].end - ((NuFileUnk0afa0a8 *)memfiles)[file].i8 < size
               ? ((NuFileUnk0afa0a8 *)memfiles)[file].end - ((NuFileUnk0afa0a8 *)memfiles)[file].i8
               : size;
    if (size != 0) {
        memcpy((void *)((NuFileUnk0afa0a8 *)memfiles)[file].i8, data, size);
        ((NuFileUnk0afa0a8 *)memfiles)[file].i8 += size;
    }
    return size;
}

static unsigned int NameToHash(char *name) {
    unsigned int hash = 0x811c9dc5;
    while (*name != '\0') {
        hash = (*name ^ hash) * 0x199933;
        name++;
    }
    return hash;
}

__int64 NuFileSeek(int file, __int64 offset, int whence);
