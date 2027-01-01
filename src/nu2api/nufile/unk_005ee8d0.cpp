// from lij1 nu2api/nufile/nufpar_com_unk.cpp

#include "../../nu2api/nucore/common.h"

typedef struct nufpar_s {
    u8 pad00[0x930];

    union {
        void *jump[8];
        struct nufpcomjump_s *jump_ctx[8];
    }; // 0x930

    union {
        void *jump2[8];
        struct nufpcomjump_s *jump_ctx2[8];
    }; // 0x950

    int command_pos; // 0x970
    u8 pad974[0x10];
} NUFPAR;

extern "C" i32 NuFParPushCom2(NUFPAR *parser, void *commands, void *commands2) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = commands2;
    return parser->command_pos;
}

i32 NuFParPushComCTX2(NUFPAR *parser, void *commands, void *commands2) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = commands2;
    return parser->command_pos;
}
