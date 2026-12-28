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
