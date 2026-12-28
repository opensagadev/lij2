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
