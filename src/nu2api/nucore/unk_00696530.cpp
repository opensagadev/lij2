#include "../../nu2api/nucore/common.h"

// from lij1 nu2api/nucore/unk_006b46b0.cpp
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
union variptr_u;

static int NuStrCpy(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

static int NuStrLen(const char *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

static char *NuStrStr(char *haystack, const char *needle) {
    while (*haystack) {
        char *h = haystack;
        const char *n = needle;
        while (*n && *h && *h == *n) {
            h++;
            n++;
        }
        if (!*n) {
            return haystack;
        }
        haystack++;
    }
    return 0;
}

struct FILEBUFINFO;

typedef struct fileinfo_s {
    u8 pad00[0x8];
    __int64 pos; // 0x8
    u8 pad10[0x2c];
    struct FILEBUFINFO *buf; // 0x3c
} FILEINFO;

struct FILEBUFINFO {
    static FILEINFO *file_info;
    int time;
    char data[0x400];
};

extern FILEINFO file_info[0x21];

struct NUFILEDEVICE {
    u8 pad00[0x10];
    char separator; // 0x10
    u8 pad11[0x23];
    char name[16]; // 0x34
    u8 pad44[0x1f0];
};

static void NuFileUpCase(NUFILEDEVICE *device, char *filepath);
#define NU_IS_LOWER(c) ((unsigned char)((c) - 'a') <= 'z' - 'a' || (unsigned char)(c) >= 0xe0)

static int NuStrICmp(const char *a, const char *b) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    do {
        ca = *a;
        if (NU_IS_LOWER(ca)) {
            ca -= 0x20;
        }
        cb = *b;
        if (NU_IS_LOWER(cb)) {
            cb -= 0x20;
        }
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca && cb);
    return 0;
}

struct NUDATHDR;

struct NUDATFILEINFO {
    int i0; // 0x0
    int i4; // 0x4
    u8 pad08[0x8];
};

struct NUDFNODE {
    i16 child_idx;   // 0x0
    i16 sibling_idx; // 0x2
    char *name;      // 0x4
};

struct NUDATHDR {
    int version;              // 0x0
    int file_count;           // 0x4
    NUDATFILEINFO *file_info; // 0x8
    u8 pad0c[0x4];
    NUDFNODE *file_tree; // 0x10
    u8 pad14[0x8];
    unsigned int *hash_idxs; // 0x1c
    int hash_count;          // 0x20
    u8 pad24[0x4];
    char *hashes; // 0x28
    u8 pad2c[0x88];
    int unknown2; // 0xb4
    u8 padb8[0x4];
    char *name; // 0xbc
};

static unsigned int NameToHash(char *name) {
    unsigned int hash = 0x811c9dc5;
    while (*name != '\0') {
        hash = (*name ^ hash) * 0x199933;
        name++;
    }
    return hash;
}

static inline int NuStrCmpInline(const char *a, const char *b) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca && cb);
    return 0;
}

static int NuDatFileFindHash(NUDATHDR *header, char *name) {
    unsigned int hash = NameToHash(name);
    int i;

    for (i = 0; i < header->file_count; i++) {
        if (header->hash_idxs[i] == hash) {
            return i;
        }
    }
    if (header->hash_count != 0) {
        VARIPTR ptr;
        ptr.char_ptr = header->hashes;
        for (i = 0; i < header->hash_count; i++) {
            if (NuStrCmpInline(ptr.char_ptr, name) == 0) {
                ptr.addr += NuStrLen(ptr.char_ptr) + 1;
                if ((ptr.addr & 1) != 0) {
                    ptr.addr++;
                }
                return *ptr.i16_ptr;
            }
            ptr.addr += NuStrLen(ptr.char_ptr) + 3;
            if ((ptr.addr & 1) != 0) {
                ptr.addr++;
            }
        }
    }
    return -1;
}

extern int DontDoFileUpperCaseHack;

static void NuFileUpCase(NUFILEDEVICE *device, char *filepath) {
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

inline int NuDatFileFindTree(NUDATHDR *header, char *name) {
    char buf[256];
    char *backslash;
    int node_idx;

    if (*name == '@') {
        name = name + 4;
    }
    NuStrCpy(buf, name);
    NuFileUpCase(0, buf);
    name = buf;
    if (header->file_tree == 0) {
        return NuDatFileFindHash(header, name);
    }
    node_idx = header->file_tree->child_idx;
    backslash = NuStrStr(name, "\\");
    if (backslash != 0) {
        *backslash = '\0';
    }
    do {
        if (NuStrICmp(header->file_tree[node_idx].name, name) == 0) {
            if (backslash == 0) {
                if (header->file_tree[node_idx].child_idx <= 0) {
                    return -header->file_tree[node_idx].child_idx;
                }
                return -1;
            }
            node_idx = header->file_tree[node_idx].child_idx;
            name = backslash + 1;
            backslash = NuStrStr(name, "\\");
            if (backslash != 0) {
                *backslash = '\0';
            }
        } else {
            node_idx = header->file_tree[node_idx].sibling_idx;
        }
    } while (node_idx != 0);
    return -1;
}

extern int datsys_offset;

static __int64 NuDatCalcPos(NUDATHDR *header, int index) {
    __int64 pos = index;

    if (header->version <= -2) {
        pos <<= 8;
    }
    pos += datsys_offset;
    return pos;
}

extern int nufile_lsn_allowed;

int NuDatGetFileInfo(NUDATHDR *header, char *name, union _LARGE_INTEGER *position_, int *length) {
    __int64 *position = (__int64 *)position_;
    if (header == NULL) {
        return -1;
    }

    const int index = NuDatFileFindTree(header, name);
    if (index >= 0) {
        const __int64 file_position = NuDatCalcPos(header, header->file_info[index].i0);
        if (nufile_lsn_allowed != 0 && header->unknown2 != 0) {
            if (position != NULL) {
                *position = header->unknown2 + (int)(file_position / 0x800);
            }
            if (length != NULL) {
                *length = header->file_info[index].i4;
            }
            return index;
        }
        if (position != NULL) {
            *position = file_position;
        }
        if (length != NULL) {
            *length = header->file_info[index].i4;
        }
        return index;
    }
    return -1;
}

struct NUDATFILEINFO;
struct NUDFNODE;
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);
