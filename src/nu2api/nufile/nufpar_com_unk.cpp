// from lb1 nu2api/nufile/nufpar_com_unk.cpp

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "nufpar.h"
#include <stddef.h>
#include <string.h>

i32 NuFParPushCom(NUFPAR *parser, void *commands) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = NULL;
    return parser->command_pos;
}

i32 NuFParPushComCTX(NUFPAR *parser, void *commands) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = NULL;
    return parser->command_pos;
}

void NuFParPopCom(NUFPAR *parser) {
    if (parser->command_pos >= 0) {
        parser->command_pos--;
    }
}

typedef struct nufparpos_s {
    i32 line_num;  // 0x00
    i32 line_pos;  // 0x04
    i32 char_pos;  // 0x08
    i32 buf_start; // 0x0c
    i32 buf_end;   // 0x10
} NUFPARPOS;

void NuFParGetPos(NUFPAR *parser, NUFPARPOS *position) {
    position->line_num = parser->line_num;
    position->line_pos = parser->line_pos;
    position->char_pos = parser->char_pos;
    position->buf_start = parser->buf_start;
    position->buf_end = parser->buf_end;
}

void NuFParSetPos(NUFPAR *parser, NUFPARPOS *position) {
    parser->char_pos = position->char_pos;
    parser->line_pos = position->line_pos;
    if (parser->char_pos < parser->buf_start || parser->char_pos > parser->buf_end) {
        parser->buf_end = parser->char_pos - 1;
    }
}
