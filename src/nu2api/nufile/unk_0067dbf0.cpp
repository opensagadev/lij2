// from lij1 nu2api/nufile/nufpar_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>

typedef struct nufpar_s {
    u8 pad00[0x4];
    int file_handle;       // 0x4
    char file_name[0x100]; // 0x8
    u8 pad108[0x808];
    char *word_buf; // 0x910
    u8 pad914[0x1c];

    union {
        void *jump[8];
        struct nufpcomjump_s *jump_ctx[8];
    }; // 0x930

    union {
        void *jump2[8];
        struct nufpcomjump_s *jump_ctx2[8];
    }; // 0x950

    int command_pos; // 0x970
    u8 pad974[0x4];
    char is_utf16; // 0x978
    u8 pad979[0xb];
} NUFPAR;

typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

typedef struct nufpcomjump_s {
    char *fn_name;    // 0x0
    nufpcomctxfn *fn; // 0x4
} NUFPCOMJUMP;

void NuFileClose(int);

static void NuFileError(...) {
}

void NuFParSuspend(NUFPAR *parser) {
    if (parser->file_handle >= 0x400 && parser->file_handle < 0x800) {
        return;
    }
    if (parser->file_name[0] == '\0' || parser->file_handle == 0) {
        NuFileError();
    }
    NuFileClose(parser->file_handle);
    parser->file_handle = 0;
}
