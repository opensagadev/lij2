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

int NuStrCpy(char *dst, const char *src);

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

extern FILEINFO file_info[0x21];

struct NUDATOPENFILEINFO {
    int dat_file; // 0x0
    int info_idx; // 0x4
    __int64 pos;  // 0x8
};

void NuFileClose(int file);

struct NUDATHDR;
extern NUDATHDR *curr_dat;
int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

// Opens through the current data file system (the global swapped by
// NuWin32SetDFS).
int NuFileOpen(char *path, int mode) {
    return NuFileOpenDF(path, mode, curr_dat, 0);
}

struct NUDATFILEINFO {
    int i0;
    int i4;
    int len; // 0x8
    int ic;
};

struct NUDFNODE {
    short child_idx;   // 0x0
    short sibling_idx; // 0x2
    char *name;        // 0x4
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
    short unknown;                   // 0xb0
    short mode;                      // 0xb2
    int unknown2;                    // 0xb4
    int unknown3;                    // 0xb8
    char *name;                      // 0xbc
};

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

// Integer expression parser (saga nu2api/nucore/nurdpi.cpp).
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);

unsigned short NuGetWChar(NUFPAR *parser);

int NuFParGetLineW(NUFPAR *parser) {
    unsigned short c;
    int len;
    unsigned short *line;
    int at_end_of_line;
    int is_done;
    int in_quoted_text;

    in_quoted_text = 0;
    line = (unsigned short *)parser->line_buf;
    len = 0;
    parser->line_pos = 0;
    parser->line_num++;
    is_done = 0;

    do {
        c = NuGetWChar(parser);
        switch (c) {
            case '\r':
                NuGetWChar(parser);
            case '\n':
                if (len == 0 || !is_done) {
                    parser->line_num++;
                    is_done = 0;
                    break;
                }
            case '\0':
                line[len] = '\0';
                return len;
            case '"':
                in_quoted_text = 1 - in_quoted_text;
                is_done = 1;
                line[len & ((parser->word_buf_size >> 1) - 1)] = c;
                len++;
                break;
            case ';':
                if (!in_quoted_text) {
                    if (len == 0 || !is_done) {
                        at_end_of_line = 0;
                        do {
                            c = NuGetWChar(parser);
                            switch (c) {
                                case '\r':
                                    NuGetWChar(parser);
                                case '\n':
                                case '\0':
                                    at_end_of_line = 1;
                                    break;
                                default:
                                    break;
                            }
                        } while (!at_end_of_line);
                        len = 0;
                        parser->line_pos = 0;
                        parser->line_num++;
                        is_done = 0;
                    } else {
                        do {
                            c = NuGetWChar(parser);
                            switch (c) {
                                case '\r':
                                    NuGetWChar(parser);
                                case '\n':
                                case '\0':
                                    line[len] = '\0';
                                    return len;
                                default:
                                    break;
                            }
                        } while (1);
                        return len;
                    }
                    break;
                }
            default:
                is_done = 1;
            case '\t':
            case ' ':
                line[len & ((parser->word_buf_size >> 1) - 1)] = c;
                len++;
                break;
        }
    } while (1);
}

NUFPAR *NuFParOpen(int file_handle);

NUFPAR *NuFParCreateGivenFH(char *filename, int file_handle) {
    if (file_handle != 0) {
        NUFPAR *parser = NuFParOpen(file_handle);
        if (parser != 0) {
            NuStrCpy(parser->file_name, filename);
            return parser;
        }
        NuFileClose(file_handle);
    }
    return 0;
}

typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

char NuGetChar(NUFPAR *parser);

unsigned short NuGetWChar(NUFPAR *parser) {
    unsigned char lo;
    unsigned char hi;
    unsigned short c;

    lo = NuGetChar(parser);
    hi = NuGetChar(parser);
    c = lo + (hi << 8);
    return c;
}

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

// from lij1 nu2api/nucore/unk_006b46b0.cpp
#include <xmmintrin.h>
extern "C" i32 NuPSFileWrite(i32 fh, void *buf, i32 size);

typedef struct nupadrec_sLij1 {
    i32 mode;      // 0x0
    u8 *buf_start; // 0x4
    u8 pad08[0x4];
    VARIPTR record; // 0xc
    u8 pad10[0x4];
    char *filepath; // 0x14
    i32 should_end; // 0x18
    u8 pad1c[0xc];
} NUPADRECLij1;

typedef struct nuapi_sLij1 {
    u8 pad00[0x54];
    NUPADRECLij1 pad_record; // 0x54
    u8 pad7c[0x78];
} NUAPILij1;

extern "C" NUAPILij1 g_unk010497e8;
void NuFileClose(int);
int NuFileWrite(int file, void *data, int size);
int NuMemFileWrite(int file, void *data, int size);

inline int NuFileWrite(int file, void *data, int size) {
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileWrite(file, data, size);
    }
    file -= 1;
    return NuPSFileWrite(file, data, size);
}

int NuFileOpenDF(char *, int, struct NUDATHDR *, int);
typedef int (*NuFileOpenDF_fn)(char *path, int mode);
int NuFileWriteInt(int file, int value);
unsigned int NuFileWriteUnsignedInt(int file, unsigned int value);

void NuPadRecordSave(char *filepath) {
    if (g_unk010497e8.pad_record.mode == 1 && g_unk010497e8.pad_record.record.u8_ptr != g_unk010497e8.pad_record.buf_start) {
        if (filepath != 0) {
            int file = ((NuFileOpenDF_fn)NuFileOpenDF)(filepath, 1);
            if (file != 0) {
                int size = g_unk010497e8.pad_record.record.u8_ptr - g_unk010497e8.pad_record.buf_start;
                unsigned char *start = g_unk010497e8.pad_record.buf_start;
                NuFileWriteInt(file, size);
                NuFileWrite(file, start, size);
                NuFileWriteUnsignedInt(file, 0xe0f);
                NuFileClose(file);
            }
        }
        g_unk010497e8.pad_record.should_end = 0;
        g_unk010497e8.pad_record.mode = 0;
    }
}

// from lij1 nu2api/nucore/unk_006b46b0.cpp
typedef struct nupadrec_sLij1_6bdc70 {
    i32 mode;      // 0x0
    u8 *buf_start; // 0x4
    u8 pad08[0x4];
    VARIPTR record; // 0xc
    u8 pad10[0x4];
    char *filepath; // 0x14
    i32 should_end; // 0x18
    u8 pad1c[0xc];
} NUPADRECLij1_6bdc70;

typedef struct nuapi_sLij1_6bdc70 {
    u8 pad00[0x54];
    NUPADRECLij1_6bdc70 pad_record; // 0x54
    u8 pad7c[0x78];
} NUAPILij1_6bdc70;

void NuPadRecordEnd(void) {
    switch (g_unk010497e8.pad_record.mode) {
        case 1:
            NuPadRecordSave(g_unk010497e8.pad_record.filepath);
            break;
        case 2:
            g_unk010497e8.pad_record.mode = 0;
            g_unk010497e8.pad_record.record.u8_ptr = g_unk010497e8.pad_record.buf_start;
            break;
    }
    g_unk010497e8.pad_record.should_end = 0;
}

// from lij1 nu2api/numath_includes.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <float.h>
struct nugraph_s;
typedef i32 NUFILE;
i32 NuMemFileRead(NUFILE file, void *buffer, i32 size);
typedef struct nugraph_s nugraph_s;

struct nugraph_s {
    // size 0x5c
    i8 interpolation;
    i8 point_count; // 0x1
    u8 pad02[0x2];
    f32 x[8];     // 0x4
    f32 y[8];     // 0x24
    f32 x_scale;  // 0x44
    f32 y_scale;  // 0x48
    f32 x_extent; // 0x4c
    f32 y_extent; // 0x50
    f32 x_offset; // 0x54
    f32 y_offset; // 0x58
};

struct legacy_nugraph_s {
    u8 pad00[0x38];
    i8 interpolation; // 0x38
    i8 point_count;   // 0x39
    u8 pad3a[0x6];
    f32 x[32];   // 0x40
    f32 y[32];   // 0xc0
    f32 x_scale; // 0x140
    u8 pad144[0x4];
    f32 y_scale;  // 0x148
    f32 x_extent; // 0x14c
    f32 y_extent; // 0x150
    f32 x_offset; // 0x154
    f32 y_offset; // 0x158
};

extern "C" i32 nugraphFileLoadGraphOnlyToFile(nugraph_s *graph, NUFILE file) {
    i32 version = 0;
    i32 i;
    struct legacy_nugraph_s legacy;

    if (file != 0) {
        NuMemFileRead(file, &version, sizeof(version));
        if (version < 2) {
            NuMemFileRead(file, &legacy, sizeof(legacy));
            graph->x_extent = legacy.x_extent;
            graph->y_extent = legacy.y_extent;
            graph->x_offset = legacy.x_offset;
            graph->y_offset = legacy.y_offset;
            graph->x_scale = legacy.x_scale;
            graph->y_scale = legacy.y_scale;
            graph->interpolation = legacy.interpolation;
            graph->point_count = legacy.point_count;
            for (i = 0; i < 8; ++i) {
                graph->x[i] = legacy.x[i];
                graph->y[i] = legacy.y[i];
            }
        } else {
            NuMemFileRead(file, graph, sizeof(*graph));
        }
        return 1;
    }
    return 0;
}

// from lij1 nu2api/nudebug_pc.cpp
#include <signal.h>
#include <process.h>

struct CNuConsole {
    void Unk0062be70(void);
    void ResetFontUnk0062bdc0(void);
};

typedef struct PC_NATIVE_DEBUG_HEADER {
    u8 pad00[0xa4];
} PC_NATIVE_DEBUG_HEADER;

typedef struct PC_NATIVE_DEBUG_VERTEX {
    u8 pad00[0x14];
} PC_NATIVE_DEBUG_VERTEX;

typedef struct PC_NATIVE_DEBUG_STATE {      // size 0x508
    u8 initialised;                         // 0x000
    u8 enabled;                             // 0x001
    u8 unknown_002[2];                      // 0x002
    i32 cursor_x;                           // 0x004
    i32 cursor_y;                           // 0x008
    i32 line_count;                         // 0x00c
    PC_NATIVE_DEBUG_HEADER header;          // 0x010
    PC_NATIVE_DEBUG_HEADER *current_header; // 0x0b4
    f32 top;                                // 0x0b8
    f32 left;                               // 0x0bc
    f32 right;                              // 0x0c0
    f32 bottom;                             // 0x0c4
    PC_NATIVE_DEBUG_VERTEX vertices[54];    // 0x0c8
    i32 log_file;                           // 0x500
    u8 write_log;                           // 0x504
    u8 unknown_505[3];                      // 0x505
    PC_NATIVE_DEBUG_STATE();
    ~PC_NATIVE_DEBUG_STATE();

    void InitializeHeader() {
        ((CNuConsole *)this)->ResetFontUnk0062bdc0();
    }

    void UpdateGeometry() {
        ((CNuConsole *)this)->Unk0062be70();
    }

    void Initialize();
    void Shutdown();
    PC_NATIVE_DEBUG_STATE *DebugState();
    void SetDebugEnabled(u8 value);
} PC_NATIVE_DEBUG_STATE;

int NuFileOpenDF(char *, int, struct NUDATHDR *, int);
typedef NUFILE (*NuFileOpenDF_fn_6c1170)(const char *, i32);
extern "C" void NuFileWriteString(NUFILE file, const char *text);

void PC_NATIVE_DEBUG_STATE::Initialize() {
    initialised = 1;
    left = top = 100.0f;
    right = 600.0f;
    bottom = 500.0f;
    InitializeHeader();
    current_header = &header;
    UpdateGeometry();
    if (write_log) {
        char path[1024];
        sprintf(path, "Log.txt");
        log_file = ((NuFileOpenDF_fn_6c1170)NuFileOpenDF)(path, 1);
        if (log_file) {
            NuFileWriteString(log_file, "-- Log Started --\n\n");
        }
    }
}

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
void NuFileClose(int file);
int NuFileOpenDF(char *, int, struct NUDATHDR *, int);
i32 NuFileRead(i32 file, void *buf, i32 size);
i64 NuFileOpenSize(i32 id);
extern "C" void *NuPtrBlockFix(void *block);

static void FUN_006d46b0(...) {
}

extern void *lij1_fn_006d46d0(...);

struct Hdr0070d480 {
    u32 a; // 0x0
    u8 pad04[0x8];
};

void *FUN_0066d480(u16 tag, Hdr0070d480 **pp);

void *FUN_006c5c10(i32 a, i32 b, i32 c, i32 *out) {
    u32 *cursor = (u32 *)b;
    u32 limit = (u32)c;
    *out = 0;
    u32 start = *cursor;
    u8 *buf;
    i32 size;
    i32 f;
    if (start < limit && start != 0 && limit != 0) {
        f = ((NuFileOpenDF_fn)NuFileOpenDF)((char *)a, 0);
        if (f == 0) {
            return lij1_fn_006d46d0(a);
        }
        size = (i32)NuFileOpenSize(f);
        buf = (u8 *)((*cursor + 0xf) & 0xfffffff0);
        *cursor = ((*cursor + 0xf) & 0xfffffff0) + size;
        if (*cursor > limit) {
            FUN_006d46b0(a);
            *cursor = start;
            NuFileClose(f);
            return 0;
        }
        NuFileRead(f, buf, size);
        NuFileClose(f);
        void *r;
        if ((*(u32 *)(buf + 4) & 0xffffff00) == 0x414e4900) {
            r = NuPtrBlockFix(buf);
            *out = (i32)r;
        } else {
            *out = (i32)buf;
            r = FUN_0066d480(size, (Hdr0070d480 **)out);
        }
        return r;
    }
    FUN_006d46b0(a, start, limit);
    return 0;
}

void FUN_006c5d20(i32 a, i32 b, i32 c) {
    i32 v = 0;
    FUN_006c5c10(a, b, c, &v);
}

void FUN_006d46b0(char *path);

// from lij1 nu2api/nu3d/nuspecial_unk.cpp
#include <stdlib.h>
void NuFileClose(int file);
int NuFileOpenDF(char *, int, struct NUDATHDR *, int);
__int64 NuFileOpenSize(int id);
int NuMemFileRead(int file, void *buf, int size);

struct TEXTURE_ANIM_PROGRAM {
    // size 0x1bc
    TEXTURE_ANIM_PROGRAM *next;
    TEXTURE_ANIM_PROGRAM *previous; // 0x4
    u8 pad08[0x1ac];
    i16 instruction_count; // 0x1b4
    i16 flags;             // 0x1b6
    u8 pad1b8[0x4];
};

extern struct NuTexAnmProg *g_texAnmProgs;
extern "C" void *NuAllocUntracked(int size, const char *file, int line);

TEXTURE_ANIM_PROGRAM *NuTexAnimProgRead(VARIPTR *buffer, char *path) {
    TEXTURE_ANIM_PROGRAM *program = NULL;
    TEXTURE_ANIM_PROGRAM *head;
    NUFILE file = ((NuFileOpenDF_fn)NuFileOpenDF)(path, 0);
    if (file != 0) {
        u32 size = NuFileOpenSize(file);
        if (buffer != NULL) {
            buffer->addr = (buffer->addr + 3) & ~3u;
            program = (TEXTURE_ANIM_PROGRAM *)buffer->addr;
            buffer->addr += size;
        } else {
            program = (TEXTURE_ANIM_PROGRAM *)NuAllocUntracked(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutexanm_gen.cpp", 460);
        }
        NuMemFileRead(file, program, size);
        NuFileClose(file);
        head = (TEXTURE_ANIM_PROGRAM *)(*(void **)&g_texAnmProgs);
        program->next = head;
        if (head != NULL) {
            head->previous = program;
        }
        program->previous = NULL;
        (*(void **)&g_texAnmProgs) = program;
        if (buffer != NULL) {
            program->flags &= ~1;
        } else {
            program->flags |= 1;
        }
    }
    return program;
}

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
void NuFileClose(int file);
int NuFileOpenDF(char *, int, struct NUDATHDR *, int);

typedef struct numtx_s {
    u8 pad00[0x40];
} NUMTX;

struct numtx_s;
typedef struct numtx_s NUMTX;

struct NuTexAnmProg {
    u8 pad00[0x1bc];
};

NuTexAnmProg *NuTexAnimProgParseFile(int file, VARIPTR *buffer, VARIPTR end, int p4);

NuTexAnmProg *NuTexAnimProgReadScript(char *path, VARIPTR *buffer, VARIPTR end, i32 fps) {
    NuTexAnmProg *program = 0;
    int file = ((NuFileOpenDF_fn)NuFileOpenDF)(path, 0);
    if (file != 0) {
        program = NuTexAnimProgParseFile(file, buffer, end, fps);
        NuFileClose(file);
    }
    return program;
}

int NuFileLoadBufferVP(char *filepath, VARIPTR *buf, VARIPTR *buf_end) {
    int len;

    len = NuFileLoadBuffer(filepath, buf->void_ptr, buf_end->addr - buf->addr);
    buf->addr += len;
    return len;
}

int NuFileCopyEx(char *dst, char *src, void *buf, int buf_size);

int NuFileCopy(char *dst, char *src) {
    char buf[0x400];

    return NuFileCopyEx(dst, src, buf, 0x400);
}

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
