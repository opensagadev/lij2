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
f32 NuAToF(char *string);

void NuStrCat(char *dst, const char *src);

int NuStrCpy(char *dst, const char *src);

char *NuStrChr(char *s, char c);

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

struct numemfile_s {
    char *buffer;
    char *end;
    char *ptr;
    i32 mode;
    i32 used;
};

extern numemfile_s memfiles[20];
extern NuFileUnk0ae3f80 g_nuFileUnk0ae3f80[20];

// from lb1 nu2api/nucore/nucore_includes.cpp
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct fileinfo_s {
    __int64 file_len; // 0x0
    __int64 pos;      // 0x8
    u8 pad10[0x18];
} FILEINFO;

struct NuFileUnk0afa0a8Lb1 {
    int start; // 0x0
    int end;   // 0x4
    u8 pad08[0xc];
};

struct NuFileUnk0ae3f80Lb1 {
    u8 pad00[0x18];
    int i18; // 0x18
    int i1c; // 0x1c
    u8 pad20[0x8];
    int i28; // 0x28
    u8 pad2c[0x4];
};

extern FILEINFO file_info[0x21];

struct numemfile_sLb1 {
    u8 pad00[0x4];
    char *end; // 0x4
    u8 pad08[0xc];
};

extern struct numemfile_s memfiles[];
extern struct NuFileUnk0ae3f80 g_nuFileUnk0ae3f80[];
int lb1_fn_006d3060(int file);

// from lij1 nu2api/nucore/nupad_gen.cpp
extern "C" i32 NuStrCpyLb1(char *dst, const char *src);

inline int NuStrCpyLb1(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

struct NUFILEDEVICELb1 {
    u8 pad00[0x10];
    char separator; // 0x10
    u8 pad11[0x3b];
    char root[0x20]; // 0x4c
    u8 pad6c[0x40];
    char app_dir[0x80]; // 0xac
    char sys_dir[0x80]; // 0x12c
    char dll_dir[0x80]; // 0x1ac
    u8 pad22c[0x8];
};

extern struct NuFileDevice_s *g_unk00e6bfb4;

extern "C" void NuFileGetAppDirectory(char *dest) {
    NuStrCpyLb1(dest, (*(NUFILEDEVICELb1 **)&g_unk00e6bfb4)->app_dir);
}

// from lij1 nu2api/nucore/nupad_gen.cpp
extern "C" i32 NuStrCpyLb1_6503f0(char *dst, const char *src);
extern "C" void NuStrCatLb1_6503f0(char *str, const char *ext);

inline void NuStrCatLb1_6503f0(char *dst, const char *src) {
    while (*dst) {
        dst++;
    }
    if (src) {
        do {
            *dst = *src;
            dst++;
        } while (*src++);
    }
}

inline int NuStrCpyLb1_6503f0(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

int NuStrLen_nupad(const char *s);

struct NUFILEDEVICELb1_6503f0 {
    u8 pad00[0x10];
    char separator; // 0x10
    u8 pad11[0x3b];
    char root[0x20]; // 0x4c
    u8 pad6c[0x40];
    char app_dir[0x80]; // 0xac
    char sys_dir[0x80]; // 0x12c
    char dll_dir[0x80]; // 0x1ac
    u8 pad22c[0x8];
};

extern struct NuFileDevice_s *g_unk00e6bfb4;
void NuFileUpCase(struct NUFILEDEVICE *, char *);
typedef void (*NuFileUpCase_fn)(NUFILEDEVICELb1_6503f0 *device, char *filepath);

// from lij1 nu2api/nucore/nupad_gen.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
extern "C" i32 NuStrCpyLb1_650330(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);

inline void NuStrCat(char *dst, const char *src) {
    while (*dst) {
        dst++;
    }
    if (src) {
        do {
            *dst = *src;
            dst++;
        } while (*src++);
    }
}

inline int NuStrCpyLb1_650330(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

struct NUFILEDEVICELb1_650330 {
    u8 pad00[0x10];
    char separator; // 0x10
    u8 pad11[0x23];
    char nameLb1_650330[16]; // 0x34
    u8 pad44[0xe8];
    char sys_dir[0x80]; // 0x12c
    u8 pad1ac[0x88];
};

extern struct NuFileDevice_s *g_unk00e6bfb4;
extern char *iop_image_name;
void NuFileUpCase(struct NUFILEDEVICE *, char *);
typedef void (*NuFileUpCase_fn_650330)(NUFILEDEVICELb1_650330 *device, char *filepath);

void NuFileSetCurrentSysDirectory(char *path) {
    char *source;
    char *dest;
    char *separator = "\\";
    if (*path != '\0') {
        NuStrCpyLb1_650330((*(NUFILEDEVICELb1_650330 **)&g_unk00e6bfb4)->sys_dir, path);
        NuStrCat((*(NUFILEDEVICELb1_650330 **)&g_unk00e6bfb4)->sys_dir, separator);
    } else {
        NuStrCpyLb1_650330((*(NUFILEDEVICELb1_650330 **)&g_unk00e6bfb4)->sys_dir, "sys");
        source = iop_image_name + 5;
        dest = (*(NUFILEDEVICELb1_650330 **)&g_unk00e6bfb4)->sys_dir + strlen((*(NUFILEDEVICELb1_650330 **)&g_unk00e6bfb4)->sys_dir);
        while (*source != '.') {
            *dest = *source;
            ++dest;
            ++source;
        }
        *dest++ = '\\';
        *dest = '\0';
    }
    ((NuFileUpCase_fn_650330)NuFileUpCase)((*(NUFILEDEVICELb1_650330 **)&g_unk00e6bfb4),
                                           (*(NUFILEDEVICELb1_650330 **)&g_unk00e6bfb4)->sys_dir);
}

typedef int nurdpgetvarfnLb1_650330(char *nameLb1_650330, float *fvalueLb1_650330, int *ivalue);

void NuFileGetCurrentDllPath(char *dest) {
    NuStrCpyLb1_6503f0(dest, (*(NUFILEDEVICELb1_6503f0 **)&g_unk00e6bfb4)->root);
    NuStrCatLb1_6503f0(dest, (*(NUFILEDEVICELb1_6503f0 **)&g_unk00e6bfb4)->dll_dir);
    ((NuFileUpCase_fn)NuFileUpCase)((*(NUFILEDEVICELb1_6503f0 **)&g_unk00e6bfb4),
                                    dest + NuStrLen_nupad((*(NUFILEDEVICELb1_6503f0 **)&g_unk00e6bfb4)->root));
}

__int64 NuFileOpenSize(int id) {
    if (id >= 0x2000) {
        return lb1_fn_006d3060(id);
    }
    if (id >= 0x1000) {
        return 0;
    }
    if (id >= 0x800) {
        NuFileUnk0ae3f80Lb1 *e = &((NuFileUnk0ae3f80Lb1 *)&g_nuFileUnk0ae3f80)[id - 0x800];
        if (e->i28) {
            return e->i1c;
        }
        return e->i18;
    }
    if (id >= 0x400) {
        return ((NuFileUnk0afa0a8Lb1 *)((numemfile_sLb1 *)&memfiles))[id - 0x400].end -
               ((NuFileUnk0afa0a8Lb1 *)((numemfile_sLb1 *)&memfiles))[id - 0x400].start;
    }
    return file_info[id - 1].file_len;
}

__int64 NuFileOpenSize(int id);

__int64 NuMemFilePos(int id) {
    if (id >= 0x800) {
        NuFileUnk0ae3f80 *e = &g_nuFileUnk0ae3f80[id - 0x800];
        return e->i10 - e->i8;
    }
    id -= 0x400;
    return ((NuFileUnk0afa0a8 *)memfiles)[id].i8 - ((NuFileUnk0afa0a8 *)memfiles)[id].start;
}

void NuFileUnk00650540(int id) {
    if (id >= 0x800) {
        NuFileUnk0ae3f80 *e = &g_nuFileUnk0ae3f80[id - 0x800];
        int i = e->i20;
        if (i >= 0) {
            e->p0[i * 4 + 0xd] = -1;
        }
        e->i24 = 0;
        return;
    }
    ((NuFileUnk0afa0a8 *)memfiles)[id - 0x400].i10 = 0;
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

struct NuFileDevice_s;
extern NuFileDevice_s *g_unk00e6bfb4;
extern NUFILEDEVICE devices[16];
extern int numdevices;
void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

void NuFileSetCurrentDllDirectory(char *path) {
    char *separator = "\\";
    if (*path != '\0') {
        NuStrCpy((*(NUFILEDEVICE **)&g_unk00e6bfb4)->dll_dir, path);
        NuStrCat((*(NUFILEDEVICE **)&g_unk00e6bfb4)->dll_dir, separator);
    } else {
        (*(NUFILEDEVICE **)&g_unk00e6bfb4)->dll_dir[0] = '\0';
    }
}

// from lij1 nu2api/nucore/nupad_gen.cpp
extern "C" i32 NuStrCpyLb1_650710(char *dst, const char *src);

inline int NuStrCpyLb1_650710(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

int NuStrLen_nupad(const char *s);

int NuFileExtractFilename(char *dest, char *path) {
    char *start = strrchr(path, '\\');
    char *slash = strrchr(path, '/');
    if (slash > start) {
        start = slash;
    }
    if (start != NULL) {
        ++start;
    } else {
        start = path;
    }
    NuStrCpyLb1_650710(dest, start);
    return NuStrLen_nupad(dest);
}

NUFILEDEVICE *AddDevice(NUFILEDEVICE *device) {
    devices[numdevices] = *device;
    NuStrCpy(devices[numdevices].app_dir, (*(NUFILEDEVICE **)&g_unk00e6bfb4)->app_dir);
    NuStrCpy(devices[numdevices].sys_dir, (*(NUFILEDEVICE **)&g_unk00e6bfb4)->sys_dir);
    NuStrCpy(devices[numdevices].dll_dir, (*(NUFILEDEVICE **)&g_unk00e6bfb4)->dll_dir);
    ++numdevices;
    return &devices[numdevices - 1];
}

extern "C" void NuFileSetAppDirectory(char *path) {
    int length;
    char separator[2] = "\\";
    if (*path != '\0') {
        length = NuStrCpy((*(NUFILEDEVICE **)&g_unk00e6bfb4)->app_dir, path);
        if (length != 0 && path[length - 1] != '\\' && path[length - 1] != '/') {
            separator[0] = (*(NUFILEDEVICE **)&g_unk00e6bfb4)->separator;
            NuStrCat((*(NUFILEDEVICE **)&g_unk00e6bfb4)->app_dir, separator);
        }
    } else {
        (*(NUFILEDEVICE **)&g_unk00e6bfb4)->app_dir[0] = '\0';
    }
}

#define NU_IS_UPPER(c) ((unsigned char)((c) - 'A') <= 'Z' - 'A' || (unsigned char)((c) + 0x40) <= 0x1f)

// File extension table (saga nu2api/nufile/nufile.cpp, PC order).
typedef struct fileextinfo_s {
    char extension[13];
    char type;
    char platform;
    char len;
} FILEEXTINFO;

extern FILEEXTINFO extensions[0x60];
extern "C" int num_extensions;

// from lij1 nu2api/nucore/nupad_gen.cpp
extern "C" i32 NuStrCpyLb1_650780(char *dst, const char *src);

inline int NuStrCpyLb1_650780(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

int NuStrLen_nupad(const char *s);

int NuFileExtractExt(char *dest, char *path) {
    char *start = strrchr(path, '.');
    if (start != NULL) {
        ++start;
    } else {
        start = path;
    }
    NuStrCpyLb1_650780(dest, start);
    return NuStrLen_nupad(dest);
}

static int MatchExtension(char *extension, char *path_end, int path_len) {
    while (*extension != '\0') {
        --path_end;
        if (path_len == 0) {
            return 0;
        }
        char c = *path_end;
        if (NU_IS_UPPER(c)) {
            c += 0x20;
        }
        if (*extension != c) {
            return 0;
        }
        ++extension;
        --path_len;
    }
    return 1;
}

static int NuStrLen(const char *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

static void AddExtension(char *extension, int type, int platform) {
    FILEEXTINFO *next = &extensions[num_extensions];
    int len = NuStrLen(extension);
    next->len = len;
    char *ext = next->extension;
    while (len != 0) {
        len--;
        *ext = extension[len];
        ext++;
    }
    *ext = '\0';
    next->type = type;
    next->platform = platform;
    num_extensions++;
}

static FILEEXTINFO *NuFileExtGetInfo(char *path, int path_len) {
    if (path_len == 0) {
        path_len = NuStrLen(path);
    }
    char *path_end = path + path_len;
    FILEEXTINFO *info = extensions;
    while (info->extension[0] != '\0') {
        if (MatchExtension(info->extension, path_end, path_len) != 0) {
            return info;
        }
        ++info;
    }
    return 0;
}

extern "C" int NuFileExtGetType(char *path, int path_len) {
    FILEEXTINFO *info = NuFileExtGetInfo(path, path_len);
    if (info != 0) {
        return info->type;
    }
    return -1;
}

extern "C" int NuFileExtConvert(char *dest, char *path) {
    int path_len = NuStrCpy(dest, path);
    FILEEXTINFO *source = NuFileExtGetInfo(path, path_len);
    if (source != 0) {
        int source_type = source->type;
        if (source->platform == 4) {
            return 1;
        }
        FILEEXTINFO *target;
        for (target = extensions; target != 0; target++) {
            if (target->platform == 4 && target->type == source_type) {
                char *out = &dest[path_len - source->len];
                char *ext = &target->extension[target->len - 1];
                int i;
                for (i = 0; i < target->len; i++) {
                    *out++ = *ext--;
                }
                *out = '\0';
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int NuFileExtRemove(char *dest, char *path) {
    int length = NuStrCpy(dest, path);
    FILEEXTINFO *info = NuFileExtGetInfo(path, length);
    if (info != 0) {
        dest[length - info->len] = '\0';
        return info->type;
    }
    return -1;
}

// Static: NuFParGetWordW keeps line_pos in a register across the store. So
extern int old_line_pos;

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)

#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)

int NuFParGetWordW(NUFPAR *parser) {
    u16 *line = (u16 *)parser->line_buf;
    u16 *word = (u16 *)parser->word_buf;
    int len = 0;
    int in_quoted_text = 0;
    u16 c;

    old_line_pos = parser->line_pos;
    while (line[CLAMP_WIDE_LINE(parser->line_pos)] != 0) {
        c = line[parser->line_pos];
        if (parser->separator_tokens != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_tokens, c) != NULL) {
                if (len == 0) {
                    word[len] = c;
                    len++;
                    parser->line_pos++;
                }
                word[CLAMP_WIDE_WORD(len)] = '\0';
                return len;
            }
        }
        if (parser->separator_list != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_list, c) != NULL) {
                c = ' ';
            }
        }
        switch (c & 0xff) {
            case ' ':
            case ',':
            case '\t':
                if (!in_quoted_text) {
                    if (len != 0) {
                        word[CLAMP_WIDE_WORD(len)] = '\0';
                        return len;
                    }
                    break;
                }
            default:
                if (c == '"') {
                    if (in_quoted_text && line[parser->line_pos + 1] == '"') {
                        word[CLAMP_WIDE_WORD(len)] = c;
                        len++;
                        parser->line_pos++;
                    } else {
                        in_quoted_text = 1 - in_quoted_text;
                    }
                } else {
                    word[CLAMP_WIDE_WORD(len)] = c;
                    len++;
                }
                break;
        }
        parser->line_pos++;
    }
    word[CLAMP_WIDE_WORD(len)] = '\0';
    return len;
}

#define CLAMP_LINE(pos) pos &(parser->line_buf_size - 1)

#define CLAMP_WORD(pos) pos &(parser->word_buf_size - 1)

int NuFParGetWord(NUFPAR *parser) {
    int len;
    int in_quoted_text;
    int found_quotes = 0;

    if (parser->is_utf16) {
        return NuFParGetWordW(parser);
    }
    len = 0;
    in_quoted_text = 0;
    old_line_pos = parser->line_pos;
    while (parser->line_buf[CLAMP_LINE(parser->line_pos)] != 0) {
        char c = parser->line_buf[parser->line_pos];

        if (parser->separator_tokens != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_tokens, c) != NULL) {
                if (len == 0) {
                    parser->word_buf[len] = c;
                    len++;
                    parser->line_pos++;
                }
                parser->word_buf[CLAMP_WORD(len)] = '\0';
                return len;
            }
        }
        if (parser->separator_list != NULL && !in_quoted_text) {
            if (NuStrChr((char *)parser->separator_list, c) != NULL) {
                c = ' ';
            }
        }
        switch (c) {
            case ' ':
            case ',':
            case '\t':
                if (!in_quoted_text) {
                    if (len != 0) {
                        parser->word_buf[CLAMP_WORD(len)] = '\0';
                        return len;
                    }
                    break;
                }
            default:
                if (c == '"') {
                    if (in_quoted_text && len == 0) {
                        parser->word_buf[0] = ' ';
                        len = 1;
                    }
                    in_quoted_text = 1 - in_quoted_text;
                    found_quotes = 1;
                } else {
                    parser->word_buf[CLAMP_WORD(len)] = c;
                    len++;
                }
                break;
        }
        parser->line_pos++;
        if (found_quotes && in_quoted_text == 0 && len == 0) {
            break;
        }
    }
    parser->word_buf[CLAMP_WORD(len)] = '\0';
    return len;
}

void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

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

i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf);

i32 NuFilePakCondense(void *hdr_ptr) {
    NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
    VARIPTR buf;
    i32 size;
    i32 removed;

    if (hdr->item_count == 0) {
        return 0;
    }
    buf.addr = (u32)hdr + GetItems(hdr)->data_offset;
    NuFilePakCondenseTo(hdr, &buf);
    size = buf.addr - (u32)hdr;
    removed = hdr->file_size - size;
    hdr->file_size = size;
    return removed;
}

extern NuFileDevice_s *g_unk00e6bfb4;

void NuFParGetOptionalFloat2(NUFPAR *parser, f32 *value) {
    NuFParGetWord(parser);
    if (value != 0 && parser->word_buf[0] >= '0' && parser->word_buf[0] <= '9') {
        *value = NuAToF(parser->word_buf);
    } else {
        parser->line_pos = old_line_pos;
    }
}

typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

extern NuFileDevice_s *g_unk00e6bfb4;
extern NUFILEDEVICE devices[16];
extern numemfile_s memfiles[20];
extern "C" unsigned char buffer[0x2000];
extern NuFileDevice_s *g_unk00e6bfb4;
extern NUFILEDEVICE devices[16];
extern numemfile_s memfiles[20];
extern "C" unsigned char buffer[0x2000];

void NuUnicodeToAscii(char *dst, const u16 *src);

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

__int64 NuMemFileSeek(int file, __int64 offset, int whence) {
    if (file >= 0x800) {
        return NuDatFileSeek(file, offset, whence);
    }
    file -= 0x400;
    switch (whence) {
        default:
            ((NuFileUnk0afa0a8 *)memfiles)[file].i8 = ((NuFileUnk0afa0a8 *)memfiles)[file].start + (int)offset;
            break;
        case 1:
            ((NuFileUnk0afa0a8 *)memfiles)[file].i8 = ((NuFileUnk0afa0a8 *)memfiles)[file].i8 + (int)offset;
            break;
        case 2:
            ((NuFileUnk0afa0a8 *)memfiles)[file].i8 = ((NuFileUnk0afa0a8 *)memfiles)[file].end + (int)offset;
            break;
    }
    return ((NuFileUnk0afa0a8 *)memfiles)[file].i8 - ((NuFileUnk0afa0a8 *)memfiles)[file].start;
}

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

f32 NuFParGetFloat(NUFPAR *parser) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }

    if (buf[0] != '\0') {
        return NuAToF(buf);
    } else {
        return 0.0f;
    }
}

int NuStrNCmp(const char *a, const char *b, int n);

int NuAToI(const char *s);

// Multi-character token list (double-NUL terminated), set by
// NuRDPSetMultiCharTokens.
extern char *rdp_multichar_tokens;

static int GetMultiCharToken(char *s);

// Length of the multi-character token that s starts with, or 0.
static int GetMultiCharToken(char *s) {
    char *tok = rdp_multichar_tokens;

    while (*tok) {
        int len = NuStrLen(tok);
        if (NuStrNCmp(tok, s, len) == 0) {
            return len;
        }
        tok += NuStrLen(tok) + 1;
    }
    return 0;
}

extern char *rdp_multichar_tokens;

void NuFParGetOptionalFloat(NUFPAR *parser, f32 *value) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }
    if (value != 0 && buf[0] != '\0') {
        *value = NuAToF(buf);
        if (*value == 0.0f) {
            parser->line_pos = old_line_pos;
        }
    }
}

void NuFParGetOptionalInt(NUFPAR *parser, i32 *value) {
    char buf[64];

    NuFParGetWord(parser);
    if (parser->is_utf16) {
        NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
    } else {
        char *dst = buf;
        char *src = parser->word_buf;
        if (src != 0) {
            while (*src != '\0') {
                *dst++ = *src++;
            }
        }
        *dst = '\0';
    }
    if (value != 0 && buf[0] != '\0') {
        *value = NuAToI(buf);
        if (*value == 0) {
            parser->line_pos = old_line_pos;
        }
    }
}

extern char *rdp_multichar_tokens;

extern char *rdp_multichar_tokens;

extern int g_unk0099f270;

extern "C" void NuFileExtInitEx(int flags) {
    memset(extensions, 0, sizeof(extensions));
    num_extensions = 0;
    if (flags != 0) {
        flags = g_unk0099f270;
    }
    AddExtension("_360.an3", 0, 6);
    AddExtension(".cbs", 1, 6);
    AddExtension("_360.ghg", 2, 6);
    AddExtension("_360.gsc", 3, 6);
    AddExtension("_360.tex", 4, 6);
    AddExtension("_360.cu2", 5, 6);
    AddExtension(".wavx", 6, 6);
    AddExtension(".wavm", 7, 6);
    AddExtension(".wmv", 8, 6);
    AddExtension("_ps3.an3", 0, 5);
    AddExtension(".cbs", 1, 5);
    AddExtension("_ps3.ghg", 2, 5);
    AddExtension("_ps3.gsc", 3, 5);
    AddExtension("_ps3.tex", 4, 5);
    AddExtension("_ps3.cu2", 5, 5);
    AddExtension(".msf", 6, 5);
    AddExtension(".mib", 7, 5);
    AddExtension(".pam", 8, 5);
    if (flags & 1) {
        AddExtension("_lr_pc.an3", 0, 4);
    } else {
        AddExtension("_pc.an3", 0, 4);
    }
    if (flags & 2) {
        AddExtension("_lr_pc.cu2", 5, 4);
    } else {
        AddExtension("_pc.cu2", 5, 4);
    }
    if (flags & 4) {
        AddExtension("_lr_pc.gsc", 3, 4);
    } else {
        AddExtension("_pc.gsc", 3, 4);
    }
    if (flags & 8) {
        AddExtension("_lr_pc.ghg", 2, 4);
    } else {
        AddExtension("_pc.ghg", 2, 4);
    }
    AddExtension(".bsa", 1, 4);
    AddExtension("_pc.dds", 4, 4);
    AddExtension(".wav", 6, 4);
    AddExtension(".mib", 7, 4);
    AddExtension(".bik", 8, 4);
    AddExtension("_ngc.an3", 0, 7);
    AddExtension(".cbs", 1, 7);
    AddExtension("_wii.ghg", 2, 7);
    AddExtension("_wii.gsc", 3, 7);
    AddExtension("_wii.tex", 4, 7);
    AddExtension("_ngc.cu2", 5, 7);
    AddExtension(".dsp", 6, 7);
    AddExtension(".gcm", 7, 7);
    AddExtension(".h4m", 8, 7);
    AddExtension("_xbx.an3", 0, 1);
    AddExtension(".bsa", 1, 1);
    AddExtension(".hx2", 2, 1);
    AddExtension(".nx2", 3, 1);
    AddExtension(".dds", 4, 1);
    AddExtension(".cu2", 5, 1);
    AddExtension(".wavx", 6, 1);
    AddExtension(".wavm", 7, 1);
    AddExtension(".wmv", 8, 1);
    AddExtension("_psp.an3", 0, 3);
    AddExtension(".bsa", 1, 3);
    AddExtension("_psp.ghg", 2, 3);
    AddExtension("_psp.gsc", 3, 3);
    AddExtension("_psp.tex", 4, 3);
    AddExtension("_psp.cu2", 5, 3);
    AddExtension(".vag", 6, 3);
    AddExtension(".at3", 7, 3);
    AddExtension(".pss", 8, 3);
    AddExtension("_ps2.an3", 0, 0);
    AddExtension(".bsa", 1, 0);
    AddExtension(".ghg", 2, 0);
    AddExtension(".gsc", 3, 0);
    AddExtension(".pnt", 4, 0);
    AddExtension("_ps2.cu2", 5, 0);
    AddExtension(".vag", 6, 0);
    AddExtension(".mib", 7, 0);
    AddExtension(".pss", 8, 0);
    AddExtension(".an3", 0, -1);
    AddExtension(".ca3", 0, -1);
    AddExtension(".cu2", 5, -1);
    AddExtension(".cc2", 5, -1);
    AddExtension(".hgo", 2, -1);
    AddExtension(".nus", 3, -1);
    AddExtension(".rcu", 5, -1);
    AddExtension(".ran", 0, -1);
}

extern int g_unk0099f270;

extern int g_unk0099f270;
