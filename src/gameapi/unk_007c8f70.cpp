// from saga-pc legogame/gizforce.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct nufpar_s;

typedef struct nufpar_s {
    u8 pad00[0x910];

    union { // size 0x4
        char *word_buffer_ptr;
        u16 *word_buffer_wide; // the word of a UTF-16 file
    }; // 0x510
} NUFPAR;

i32 NuFParGetWord(NUFPAR *parser);
typedef struct gizforce_s GIZFORCE;

struct gizforce_s {
    u8 pad00[0xf4];
    i16 process_sfx;  // 0xf4
    i16 complete_sfx; // 0xf6
    u8 padf8[0x20];
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct gizforce_s;
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 saga_fn_GetSfxId(char *name);
extern struct GizmoMagic *g_unk010599c8;

void GizForceSFX_processsfx(NUFPAR *parser) {
    if ((*(GIZFORCE **)&g_unk010599c8) != NULL && NuFParGetWord(parser) != 0 && (*(GIZFORCE **)&g_unk010599c8)->process_sfx == -1) {
        (*(GIZFORCE **)&g_unk010599c8)->process_sfx = (i16)saga_fn_GetSfxId(parser->word_buffer_ptr);
    }
}

void GizForceSFX_completesfx(NUFPAR *parser) {
    if ((*(GIZFORCE **)&g_unk010599c8) != NULL && NuFParGetWord(parser) != 0 && (*(GIZFORCE **)&g_unk010599c8)->complete_sfx == -1) {
        (*(GIZFORCE **)&g_unk010599c8)->complete_sfx = (i16)saga_fn_GetSfxId(parser->word_buffer_ptr);
    }
}
