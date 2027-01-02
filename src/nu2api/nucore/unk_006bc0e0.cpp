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

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

// Integer expression parser (saga nu2api/nucore/nurdpi.cpp).
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);

u16 NuGetWChar(NUFPAR *parser);

int NuFParGetLineW(NUFPAR *parser) {
    u16 c;
    int len;
    u16 *line;
    int at_end_of_line;
    int is_done;
    int in_quoted_text;

    in_quoted_text = 0;
    line = (u16 *)parser->line_buf;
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

// from lb1 nu2api/nucore/nucore_includes.cpp
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
extern unsigned char *len;

typedef struct nufpar_sLb1 {
    u8 pad00[0x4];
    int file_handle;            // 0x4
    char file_name[0x100];      // 0x8
    char line_buf_store[0x402]; // 0x108
    char word_buf_store[0x402]; // 0x50a
    char *line_buf;             // 0x90c
    char *word_buf;             // 0x910
    int line_buf_size;          // 0x914
    int word_buf_size;          // 0x918
    int line_num;               // 0x91c
    int line_pos;               // 0x920
    u8 pad924[0x4];
    int buf_start; // 0x928
    int buf_end;   // 0x92c
    u8 pad930[0x40];
    int command_pos; // 0x970
    int size;        // 0x974
    char is_utf16;   // 0x978
    char is_utf8;    // 0x979
    u8 pad97a[0x2];
    void *separator_list;   // 0x97c
    void *separator_tokens; // 0x980
} NUFPARLb1;

typedef void nufpcomctxfnLb1(NUFPARLb1 *parserLb1, void *ctx);
char NuGetChar(struct nufpar_s *);
typedef char (*NuGetChar_fn)(NUFPARLb1 *parserLb1);
int NuFParGetLineW(struct nufpar_s *);
typedef int (*NuFParGetLineW_fn)(NUFPARLb1 *parserLb1);

int NuFParGetLine(struct nufpar_s *parserLb1_) {
    NUFPARLb1 *parserLb1 = (NUFPARLb1 *)parserLb1_;
    char c;
    int len;
    int at_end_of_line;
    int is_done;
    int in_quoted_text;

    in_quoted_text = 0;
    if (parserLb1->is_utf16) {
        return ((NuFParGetLineW_fn)NuFParGetLineW)(parserLb1);
    }
    len = 0;
    parserLb1->line_pos = 0;
    parserLb1->line_num++;
    is_done = 0;

    do {
        c = ((NuGetChar_fn)NuGetChar)(parserLb1);
        switch (c) {
            case '\r':
                ((NuGetChar_fn)NuGetChar)(parserLb1);
            case '\n':
                if (len == 0 || !is_done) {
                    parserLb1->line_num++;
                    is_done = 0;
                    break;
                }
            case '\0':
                parserLb1->line_buf[len] = '\0';
                return len;
            case '"':
                in_quoted_text = 1 - in_quoted_text;
                is_done = 1;
                parserLb1->line_buf[len & (parserLb1->line_buf_size - 1)] = c;
                len++;
                break;
            case ';':
                if (!in_quoted_text) {
                    if (len == 0 || !is_done) {
                        at_end_of_line = 0;
                        do {
                            c = ((NuGetChar_fn)NuGetChar)(parserLb1);
                            switch (c) {
                                case '\r':
                                    ((NuGetChar_fn)NuGetChar)(parserLb1);
                                case '\n':
                                case '\0':
                                    at_end_of_line = 1;
                                    break;
                                default:
                                    break;
                            }
                        } while (!at_end_of_line);
                        len = 0;
                        parserLb1->line_pos = 0;
                        parserLb1->line_num++;
                        is_done = 0;
                    } else {
                        do {
                            c = ((NuGetChar_fn)NuGetChar)(parserLb1);
                            switch (c) {
                                case '\r':
                                    ((NuGetChar_fn)NuGetChar)(parserLb1);
                                case '\n':
                                case '\0':
                                    parserLb1->line_buf[len] = '\0';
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
                parserLb1->line_buf[len & (parserLb1->line_buf_size - 1)] = c;
                len++;
                break;
        }
    } while (1);
}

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

u16 NuGetWChar(NUFPAR *parser) {
    unsigned char lo;
    unsigned char hi;
    u16 c;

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

// from saga-pc nu2api/numath_includes.cpp
int NuFileOpenDF(char *, int, struct NUDATHDR *, int);
typedef NUFILE (*NuFileOpenDF_fn_6bf100)(const char *, i32);
void NuFileClose(NUFILE file);
typedef struct nugraph_sTcs nugraph_sTcs;

struct nugraph_sTcs {
    u8 pad00[0x5c];
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct nugraph_sTcs;
int NuFileWrite(int, void *, int);
typedef i32 (*NuFileWrite_fn)(nugraph_sTcs *graph, NUFILE file);

extern "C" i32 nugraphFileSaveGraphOnly(nugraph_sTcs *graph, char *filename) {
    i32 result = 0;
    NUFILE file = ((NuFileOpenDF_fn_6bf100)NuFileOpenDF)(filename, 1);
    if (file != 0) {
        result = ((NuFileWrite_fn)NuFileWrite)(graph, file);
        NuFileClose(file);
    }
    return result;
}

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

// from lij1 nu2api/nu3d/unk_005893e0.cpp

struct Unk5934Mtl {
    u8 pad00[0x74];
};

struct Unk5936Slot {
    virtual bool Init(void *start, i32 size, i32 flag);
    virtual void Close();
    virtual void *Alloc(i32 size, i32 align);
    virtual void Free(void *p);
    u8 used;
};

struct Unk5936Stream {
    virtual bool Open(const char *name, i32 language, Unk5936Slot *buf, void *mtl, i32 flags);
    virtual bool ReOpen(const char *name);
    virtual void Close();
    virtual void Start();
    virtual void Stop();
    virtual void SetVolume(f32 volume);
    virtual i32 GetState();
    virtual i32 Update(void *mtl, f32 sx, f32 sy, f32 alpha);
    u8 open;
};

struct Unk589f10 {
    Unk5934Mtl *mtl; // 0x0
    u8 pad04[0x4];
    Unk5936Slot *buf;      // 0x8
    Unk5936Stream *stream; // 0xc
};

extern "C" i32 FUN_006bc160(char *name);
char *NuStrIStr(char *text, char *substring);
extern "C" i32 lij1_fn_NuStrCpy(char *dst, const char *src);
extern "C" i32 NuFileExtConvert(char *dest, char *path, i32 size);
i32 NuLanguageGet(void);

void FUN_006bf610(Unk589f10 *movie, char *name) {
    char path[0x200];
    if (NuStrIStr(name, ".bik") != 0 && FUN_006bc160(name)) {
        lij1_fn_NuStrCpy(path, name);
    } else {
        NuFileExtConvert(path, name, 0x200);
    }
    if (!movie->stream->ReOpen(path)) {
        movie->stream->Stop();
        while (movie->stream->GetState() != 3) {
            Sleep(1);
        }
        movie->stream->Close();
        i32 lang = NuLanguageGet();
        if (lang == 3) {
            lang = 2;
        }
        movie->stream->Open(path, lang, movie->buf, movie->mtl, 0x19);
        movie->stream->Start();
    }
}

// from saga-pc nu2api/nucore_includes.c
typedef struct nudatfinfo_s NUDATFINFO;
typedef struct nudfnode_s NUDFNODETcs;
typedef struct nudathdr_s NUDATHDRTcs;

typedef struct nudatopenfileinfo_s { // size 0x10
    NUFILE dat_file;                 // 0x0
    i32 info_idx;                    // 0x4
    i64 position;                    // 0x8
} NUDATOPENFILEINFOTcs;

struct nudathdr_s {                     // size 0xc0
    i32 version;                        // 0x00
    i32 file_count;                     // 0x04
    NUDATFINFO *file_info;              // 0x08
    i32 tree_node_count;                // 0x0c
    NUDFNODETcs *file_tree;             // 0x10
    i32 leaf_names_len;                 // 0x14
    char *leaf_names;                   // 0x18
    u32 *hash_idxs;                     // 0x1c
    i32 hash_count;                     // 0x20
    i32 hashes_len;                     // 0x24
    char *hashes;                       // 0x28
    NUDATOPENFILEINFOTcs open_files[8]; // 0x30
    i16 owns_allocation;                // 0xb0
    i16 mode;                           // 0xb2
    i32 start_lsn;                      // 0xb4
    char *name;                         // 0xb8
};

typedef NUFILE (*NuFileOpenDF_fn_6c0c20)(const char *filepath, i32 mode, NUDATHDRTcs *header, i32 flags);
typedef i64 (*NuFileOpenSize_fn_6c0c20)(NUFILE file);
i64 NuFileOpenSize(i32 id);
typedef i32 (*NuFileRead_fn_6c0c20)(NUFILE file, void *buffer, i32 size);
i32 NuFileRead(i32 file, void *buf, i32 size);
extern "C" void *NuFileLoad(char *);
typedef void *(*NuAllocUntracked_fn_6c0c20)(i32 size, const char *file, i32 line);
extern "C" void *NuAllocUntracked(u32 size);
#pragma pack(push, 4)
#pragma pack(pop)
extern "C" i32 nufile_buffering_enabled;
struct nudathdr_s;

extern "C" void *NuFileLoad(char *path) {
    i32 buffering = nufile_buffering_enabled;
    void *data = NULL;
    NUFILE file;

    nufile_buffering_enabled = 0;
    file = ((NuFileOpenDF_fn_6c0c20)NuFileOpenDF)(path, 0, (*(NUDATHDRTcs **)&curr_dat), 0);
    if (file != 0) {
        i32 size = (i32)((NuFileOpenSize_fn_6c0c20)NuFileOpenSize)(file);
        if (size > 0) {
            data = ((NuAllocUntracked_fn_6c0c20)NuAllocUntracked)(size, "d:\\projects\\game_saga\\nu2api.saga\\nucore\\nufile.c", 0x64b);
            if (data != NULL) {
                ((NuFileRead_fn_6c0c20)NuFileRead)(file, data, size);
            }
        }
        NuFileClose(file);
    }
    nufile_buffering_enabled = buffering;
    return data;
}

typedef i32 (*NuFileRead_fn_6c0c20)(NUFILE file, void *destination, i32 size);
i32 NuFileRead(i32 file, void *buf, i32 size);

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
        log_file = NuFileOpenDF(path, 1, curr_dat, 0);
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

// from lij1 nu2api/nu3d/unk_006d2240.cpp
#include <stdexcept>
#include <xutility>
#include <vector>

struct Unk006fbCat {};

static inline Unk006fbCat Unk006fbPtrCat() {
    Unk006fbCat cat;
    return cat;
}

struct Unk006d30f0Tag {
    char c;
};

unsigned int *CopyPairs2(unsigned int *, unsigned int *, unsigned int *);
typedef u32 *(*CopyPairs2_fn)(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat, Unk006d30f0Tag t);

struct Unk006d3120Obj {
    u32 *Run(u32 *a, u32 *b, u32 *c);
};

// from lij1 nu2api/nu3d/unk_006d2240.cpp
struct VecTidy006d30c0 {
    u8 pad00[0x4];
    void *first; // 0x4
    void *last;  // 0x8
    void *end;   // 0xc
    void Tidy();
};

void VecTidy006d30c0::Tidy() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}

// from lij1 nu2api/nu3d/unk_00675630.cpp
#include <memory>
#include <string>
#include <xmemory>
struct ShaderLexicalSlice;

struct VirtualStackAllocatorLb1 { // size 0x10
    u8 owns_memory;               // 0x0
    u8 *cursor;                   // 0x4
    u8 *end;                      // 0x8
    u8 *base;                     // 0xc
    VirtualStackAllocatorLb1();
    VirtualStackAllocatorLb1(i32);
    VirtualStackAllocatorLb1(void *, u32);
    VirtualStackAllocatorLb1(VirtualStackAllocatorLb1 &, u32);
    ~VirtualStackAllocatorLb1();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocatorLb1 &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(i32 size) {
        u8 *memory = (u8 *)((u32)(cursor + 0xf) & 0xfffffff0);
        cursor = memory + size;
        return memory;
    }
};

struct ShaderCompilerBufferAllocatorLb1 { // size 0x10
    char *data;                           // 0x0
    i32 length;                           // 0x4
    i32 capacity;                         // 0x8
    u8 owns_memory;                       // 0xc
    ShaderCompilerBufferAllocatorLb1(i32 size, bool owns);
    ShaderCompilerBufferAllocatorLb1(VirtualStackAllocatorLb1 &memory, i32 size);
    ~ShaderCompilerBufferAllocatorLb1();
    char *CopyTerminated();
    void Resize(i32 size);
    void AppendBytes(const char *source, i32 count);
    i32 Find(const char *text, i32 start);
    bool MatchesAt(i32 start, const char *text);
    void OverwriteText(i32 start, const char *text);
    void WriteBytes(i32 offset, const void *source, i32 count);
    void AppendText(const char *);
    void Append(const char *str);
    ShaderCompilerBufferAllocatorLb1 &AppendStr(const char *str);
    ShaderCompilerBufferAllocatorLb1 &operator<<(const char *);
    ShaderCompilerBufferAllocatorLb1 &operator<<(i32);
    void AppendInt(i32);
    void AppendSlice(const ShaderLexicalSlice &slice);
    ShaderCompilerBufferAllocatorLb1 &operator<<(const ShaderLexicalSlice &slice);
    void AppendChar(char value);
    char *TerminatedText();
    void SetLength(i32 new_length);

    i32 GetLength() {
        return length;
    }

    char *GetData() {
        return data;
    }

    void Clear() {
        length = 0;
    }
};

struct ShaderParserInclude;
struct VirtualStackAllocatorLb1;

struct ShaderParserInclude {
    char *name;                            // 0x0
    ShaderCompilerBufferAllocatorLb1 text; // 0x4

    ShaderParserInclude(char *owned_name, i32 size) : name(owned_name), text(size, true) {
    }

    ~ShaderParserInclude();
    ShaderParserInclude *Destroy(u32 flags);
};

struct ShaderLexicalSlice {
    const char *begin; // 0x0
    i32 length;        // 0x4

    ShaderLexicalSlice(const char *b, i32 n) : begin(b), length(n) {
    }

    bool Equals(const char *text);
    bool StartsWith(const char *text);
    i32 AsInteger(i32 skipped_prefix);
    char *HeapCopy();
    char *ArenaCopy(VirtualStackAllocatorLb1 *arena);
};

struct ShaderParserIncludeVector {
    ShaderParserInclude **Ufill(ShaderParserInclude **first, u32 count, ShaderParserInclude *const *value);
    ShaderParserInclude **Ucopy(ShaderParserInclude *const *first, ShaderParserInclude *const *last, ShaderParserInclude **dest);
};

ShaderParserInclude **ShaderParserIncludeVector::Ufill(ShaderParserInclude **first, u32 count, ShaderParserInclude *const *value) {
    u32 n = count;
    ShaderParserInclude **ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
    return first + count;
}

template unsigned int std::vector<ShaderParserInclude *>::capacity() const;
template unsigned int std::vector<ShaderParserInclude *>::size() const;

u32 *Unk006d3120Obj::Run(u32 *a, u32 *b, u32 *c) {
    Unk006d30f0Tag t;
    t.c = 0;
    return ((CopyPairs2_fn)CopyPairs2)(a, b, c, this, Unk006fbPtrCat(), t);
}

// from lij1 nu2api/nu3d/unk_006d2240.cpp
unsigned int *CopyPairs(unsigned int *, unsigned int *, unsigned int *);
typedef u32 *(*CopyPairs_fn)(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat, Unk006d30f0Tag t);

struct Unk006d30f0Obj {
    u32 *Run(u32 *a, u32 *b, u32 *c);
};

u32 *Unk006d30f0Obj::Run(u32 *a, u32 *b, u32 *c) {
    Unk006d30f0Tag t;
    t.c = 0;
    return ((CopyPairs_fn)CopyPairs)(a, b, c, this, Unk006fbPtrCat(), t);
}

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
extern "C" void *NuAllocUntracked(u32 size);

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
            program = (TEXTURE_ANIM_PROGRAM *)NuAllocUntracked(size);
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
    int file = NuFileOpenDF(path, 0, curr_dat, 0);
    if (file != 0) {
        program = NuTexAnimProgParseFile(file, buffer, end, fps);
        NuFileClose(file);
    }
    return program;
}

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
typedef struct nugscn_s {
    u8 pad00[0x60];
    i32 num_instance_ids; // 0x60
    void *instance_ids;   // 0x64
    u8 pad68[0x174];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e8[0x24];
} NUGSCN;

struct nugscn_s;

template <class T, int N> struct NuStaticPool {
    T items[N];
    i8 occupied[(N + 7) / 8];
    i32 cursor;

    NuStaticPool();
    bool Contains(const T *item) const;
    bool IsOccupied(i32 index) const;
    void SetOccupied(i32 index, bool set);
    void Free(T *item);
    T *Alloc();
};

template <class T, int N> NuStaticPool<T, N>::NuStaticPool() {
    memset(occupied, 0, sizeof(occupied));
    cursor = 0;
}

template <class T, int N> bool NuStaticPool<T, N>::Contains(const T *item) const {
    i32 index = item - items;
    return index >= 0 && index < N;
}

template <class T, int N> bool NuStaticPool<T, N>::IsOccupied(i32 index) const {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, int N> void NuStaticPool<T, N>::SetOccupied(i32 index, bool set) {
    i32 bit = index & 7;
    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

template <class T, int N> void NuStaticPool<T, N>::Free(T *item) {
    i32 index = item - items;
    SetOccupied(index, false);
    cursor = index;
}

template <class T, int N> T *NuStaticPool<T, N>::Alloc() {
    i32 i;
    for (i = cursor; i < N; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    for (i = 0; i < cursor; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    return 0;
}

template <class T, int N> inline void *operator new(size_t size, NuStaticPool<T, N> &pool) {
    return pool.Alloc();
}

i32 NuFileReadInt(int file);
#pragma pack(push, 2)
#pragma pack(pop)
void *NuMemFileAddr(int file);

extern "C" void ReadInstanceIDs(NUFILE file, NUGSCN *scene) {
    scene->num_instance_ids = NuFileReadInt(file);
    NuFileReadInt(file);
    scene->instance_ids = NuMemFileAddr(file);
}

// from lb1 nu2api/numusic/numusic_unk.cpp
struct nusound_filename_info_s;
struct nufpar_sLb1_6ca4a0;

struct NuMusic {
    struct Track {
        char *filenames[2];  // 0x00, [1] from NOMUSIC
        char *ident;         // 0x08
        i32 file_indexes[2]; // 0x0c
        u32 clazz;           // 0x14
        f32 *entry_times;    // 0x18
        i32 entry_count;     // 0x1c
        i32 entry_index;     // 0x20
        f32 start_offset;    // 0x24
        i32 pitch;           // 0x28
        f32 duck_volume;     // 0x2c
        f32 duck_fade;       // 0x30
        f32 attenuation;     // 0x34
        u32 flags;           // 0x38, 1 = no duck, 2 = looping

        void ManageEntryTime();
        void SetEntryTime(f32 time);
    };

    struct Voice {        // size 0x34
        i32 stream_index; // 0x00
        Track *tracks[2]; // 0x04
        i32 track_sub[2]; // 0x0c
        i32 track_index;  // 0x14
        i32 status;       // 0x18
        f32 gain;         // 0x1c
        u8 pad20[4];      // 0x20, TCS volume: only Process (unported) uses it
        f32 last_volume;  // 0x24
        f32 fade_rate;    // 0x28
        f32 play_time;    // 0x2c
        u32 flags_word;   // 0x30, 1 = stop at fade-out, 2 = paused

        void SetStatusFn(i32 new_status, i32 tag);
        i32 Load(Track *track, i32 subtrack);
        i32 Cue();
        i32 Play();
        i32 Unload();
    };

    struct Album {            // size 0x24
        char *name;           // 0x00
        Track *tracks_source; // 0x04
        i32 tracks_count;     // 0x08
        Track *tracks[6];     // 0x0c, by class index

        Track *GetTrack(u32 class_mask);
        i32 GetTracks(u32 class_mask, Track **out_tracks);
        void Initialise();
    };

    Album *albums;                            // 0x000
    i32 album_count;                          // 0x004
    Track *tracks;                            // 0x008
    i32 track_count;                          // 0x00c
    f32 *indexes;                             // 0x010
    i32 index_count;                          // 0x014
    i32 pitch_default;                        // 0x018
    Album *current_album;                     // 0x01c
    Track *current_track;                     // 0x020
    char current_path[0x100];                 // 0x024
    u8 strict;                                // 0x124
    u8 pad125[3];                             // 0x125
    char *string_pool_start;                  // 0x128
    char *string_pool_end;                    // 0x12c
    Voice voices[2];                          // 0x130
    f32 master_volume;                        // 0x198
    f32 fader_current;                        // 0x19c
    f32 fader_target;                         // 0x1a0
    f32 fader_rate;                           // 0x1a4
    f32 duck_gain;                            // 0x1a8
    f32 duck_current;                         // 0x1ac
    f32 duck_rate;                            // 0x1b0
    f32 class_volumes[6];                     // 0x1b4
    f32 global_attenuation;                   // 0x1cc
    i32 track_index;                          // 0x1d0, picks Track::filenames[]
    char *language;                           // 0x1d4
    Album *album;                             // 0x1d8
    struct nusound_filename_info_s *fileinfo; // 0x1dc
    i32 file_count;                           // 0x1e0

    NuMusic();
    ~NuMusic();

    void InitVoiceManager();
    char *RemovePath(char *path);
    char *FindString(const char *str);
    char *AllocString(const char *str);
    void SubstituteString(char *dst, char *src, char *find, char *subst);
    i32 FindOrCreateSoundFile(struct nusound_filename_info_s *files, i32 *count, const char *name, i32 streaming, i32 pitch);
    void BuildSoundTable(VARIPTR *cursor, VARIPTR end);
    void InitData(const char *file, VARIPTR *cursor, VARIPTR end);
    i32 Initialise(const char *file, char *language, VARIPTR *cursor, VARIPTR end);

    static void GlobalParseErrorFn(struct nufpar_sLb1_6ca4a0 *parser);
    static void TrackParseErrorFn(struct nufpar_sLb1_6ca4a0 *parser);
    void ParseTrack(i32 track_class, struct nufpar_sLb1_6ca4a0 *parser);

    void xIndex(struct nufpar_sLb1_6ca4a0 *parser);
    void xNoDuck(struct nufpar_sLb1_6ca4a0 *parser);
    void xLooping(struct nufpar_sLb1_6ca4a0 *parser);
    void xNonLooping(struct nufpar_sLb1_6ca4a0 *parser);
    void xPath(struct nufpar_sLb1_6ca4a0 *parser);
    void xStrict(struct nufpar_sLb1_6ca4a0 *parser);
    void xIdent(struct nufpar_sLb1_6ca4a0 *parser);
    void xNoMusic(struct nufpar_sLb1_6ca4a0 *parser);
    void xDuck(struct nufpar_sLb1_6ca4a0 *parser);
    void xAttenuation(struct nufpar_sLb1_6ca4a0 *parser);
    void xAlbum(struct nufpar_sLb1_6ca4a0 *parser);
    void xAction(struct nufpar_sLb1_6ca4a0 *parser);
    void xQuiet(struct nufpar_sLb1_6ca4a0 *parser);
    void xOverlay(struct nufpar_sLb1_6ca4a0 *parser);
    void xSignature(struct nufpar_sLb1_6ca4a0 *parser);
    void xCutscene(struct nufpar_sLb1_6ca4a0 *parser);
    void xNoMusicC(struct nufpar_sLb1_6ca4a0 *parser);
    void xGlobalAttenuation(struct nufpar_sLb1_6ca4a0 *parser);

    static void xsIndex(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsNoDuck(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsLooping(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsNonLooping(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsPath(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsStrict(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsIdent(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsNoMusic(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsDuck(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsAttenuation(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsAlbum(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsAction(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsQuiet(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsOverlay(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsSignature(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsCutscene(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsNoMusicC(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);
    static void xsGlobalAttenuation(struct nufpar_sLb1_6ca4a0 *parser, void *thisptr);

    void SetFader(f32 target, f32 fade_seconds);
    void SetMasterVolume(f32 volume);
    i32 GetAlbumHandle(const char *name);
    i32 SetAlbum(i32 handle);
    i32 SetAlbum(const char *name);
    static i32 ClassToIX(u32 class_mask);
    const char *ClassToName(u32 class_mask);
    void SetClassVolume(u32 class_mask, f32 volume);
    void Debug(i32 unused, i32 y);
    void GetSoundFiles(struct nusound_filename_info_s **files, i32 *count);
    i32 PauseTrack(u32 class_mask);
    i32 ResumeTrack(u32 class_mask);
    i32 SelectTrackByHandle(u32 class_mask, i32 handle);
    i32 GetTrackHandle(u32 class_mask, const char *name);
    i32 GetStatus(u32 class_mask, i32 *per_class_status);
    i32 SelectTrack(u32 class_mask, const char *name);
    Voice *FindVoiceByTrack(Track *track);
    Voice *FindVoiceByClass(u32 class_mask);
    Voice *FindVoiceByClassAndStatus(u32 class_mask, u32 status);
    Voice *FindIdleVoice();
    i32 StopAll(i32 mode);
    i32 StopTrack(u32 class_mask, i32 fade);
    i32 SetTrackEntryTimeByClass(u32 class_mask, f32 time);
    i32 PlayTrack(u32 class_mask);
    i32 PlayTrack(u32 class_mask, u32 prepare_only);
    i32 PlayTrackI(u32 class_mask, u32 prepare_only);
    i32 CueTrack(u32 class_mask);
    void Process(f32 delta);
    f32 GetDuck();
    static NuMusic *GetPlayer();
    void NoMusic(i32 no_music);
};

struct numtx_s;

typedef struct nufpar_sLb1_6ca4a0 {
    u8 pad00[0x984];
} NUFPARLb1_6ca4a0;

#define NUMUSIC_VOICE_IDLE 1
#define NUMUSIC_VOICE_PAUSED 3
#define NUMUSIC_VOICE_PLAYPENDING 6
#define NUMUSIC_VOICE_PLAYING 7

extern NuMusic *the_music_player;

// from saga-pc nu2api/nu3d_pc_includes.cpp
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern "C" void saga_fn_NuFree(void *user_data, const char *file, i32 line);
#pragma pack(push, 1)
#pragma pack(pop)
typedef void *(*NuAllocUntracked_fn_6c8c40)(i32 size, const char *file, i32 line);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct nutexbmp_s {
    u8 pad00[0x24];
} NUTEXBMP;

extern "C" i32 NuTexLoadBmp(const char *path, i32 mips, NUTEXBMP *bitmap);
extern "C" NUTEXBMP *NuTexCreateBmp(const char *path);

int FUN_006c81e0(char *, unsigned int *, unsigned int);
typedef int (*FUN_006c81e0_fn)(char *fname);
extern "C" int NuTexRead(char *fname, VARIPTR *buff, VARIPTR buffend);

typedef int (*NuStrFixExtPlatform_fn_6c87a0)(char *, char *, char *, int, char *);
typedef void (*NuStrFixExtPlatform_fn)(char *dst, char *src, char *ext, int dst_size);
struct nufile_device_s;
typedef int nufiledevFormatName(struct nufile_device_s *dev, char *fullname, char *fname, int buffsize);
typedef int nufiledevInterrogate(struct nufile_device_s *dev);

typedef struct nufile_device_s {
    int id;
    int unitid;
    int attr;
    int status;
    char dirsep;
    int maxNameSize;
    int maxExtSize;
    int maxDirEntries;
    int freeSpace;
    int params[4];
    char name[16];
    int matchlen;
    int namelen;
    char root[32];
    char desc[64];
    char curdir[128];
    char sysdir[128];
    char dlldir[128];
    nufiledevFormatName *FormatName;
    nufiledevInterrogate *Interrogate;
} NUFILE_DEVICE;

extern "C" int NuTexRead(char *fname, VARIPTR *buff, VARIPTR buffend) {
    char filename[1024];

    ((NuStrFixExtPlatform_fn)((NuStrFixExtPlatform_fn_6c87a0)NuStrFixExtPlatform))(filename, fname, "dds", sizeof(filename));
    return ((FUN_006c81e0_fn)FUN_006c81e0)(filename);
}

extern "C" NUTEXBMP *NuTexCreateBmp(const char *path) {
    NUTEXBMP *bitmap = (NUTEXBMP *)((NuAllocUntracked_fn_6c8c40)NuAllocUntracked)(
        sizeof(NUTEXBMP), "d:\\projects\\game_saga\\nu2api.saga\\nu3d\\pc\\nutex_pc.cpp", 0x1e1);
    if (!NuTexLoadBmp(path, 0, bitmap)) {
        saga_fn_NuFree(bitmap, "d:\\projects\\game_saga\\nu2api.saga\\nu3d\\pc\\nutex_pc.cpp", 0x1e5);
        return NULL;
    }
    return bitmap;
}

i32 NuMusic::PlayTrackI(u32 class_mask, u32 prepare_only) {
    if (this == NULL) {
        return -1;
    }
    if (the_music_player == NULL) {
        return -1;
    }
    if (album == NULL) {
        return -2;
    }
    Track *track = album->GetTrack(class_mask);
    if (track == NULL || track->file_indexes[track_index] == -1) {
        return -3;
    }
    if (track->clazz != 0x10) {
        if (FindVoiceByClassAndStatus(0x10, NUMUSIC_VOICE_PLAYPENDING) != NULL) {
            return CueTrack(class_mask);
        }
        if (FindVoiceByClassAndStatus(0x10, NUMUSIC_VOICE_PLAYING) != NULL) {
            return CueTrack(class_mask);
        }
    }
    Voice *voice = FindVoiceByTrack(track);
    if (voice != NULL) {
        return voice->Play();
    }
    if (track->clazz == 8) {
        voice = FindVoiceByClass(8);
        if (voice != NULL) {
            if (voice->status != NUMUSIC_VOICE_IDLE && voice->status != NUMUSIC_VOICE_PAUSED) {
                return -5;
            }
            if (voice->Load(track, track_index) != 0) {
                return voice->Play();
            }
            return -5;
        }
    }
    if (track->clazz == 0x10) {
        StopAll(0);
    }
    voice = FindIdleVoice();
    if (voice == NULL || voice->Load(track, track_index) == 0) {
        return -5;
    }
    return voice->Play();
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
