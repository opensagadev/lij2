// from lb1 gameapi/edtools/edtoolsall_plain_unk.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_api.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numusic/debris_types.h"
#include "../gameapi_types.h"
#include "edpp_unk.h"
i32 edgra_page_used[8] = {0};

i8 edbits_what_game = 0;

i32 edgra_page_on[8] = {0};

struct NUGSCN_s;
struct nugscn_s;
extern char edbits_level_filename[256];

struct SpecialBuf {
    i32 b[3];
};

struct nuhspecial_s;
char *NuSpecialGetName(nuhspecial_s *sp);

int NuStrNICmp(const char *a, const char *b, int n);

i32 NuGScnNumSpecials(NUGSCN_s *scene);

void NuGScnGetSpecial(nuhspecial_s *out, NUGSCN_s *scene, i32 idx);

i32 edbitsFindSpecialByName(char *name, struct nugscn_s *scene) {
    if (scene != 0) {
        for (i32 i = 0; i < NuGScnNumSpecials((NUGSCN_s *)scene); i++) {
            SpecialBuf special;
            NuGScnGetSpecial((nuhspecial_s *)&special, (NUGSCN_s *)scene, i);
            if (NuStrNICmp(NuSpecialGetName((nuhspecial_s *)&special), name, 0x13) == 0) {
                return i;
            }
        }
    }
    return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edbitsRegisterLevel(char *filename, i8 game) {
    if (filename) {
        NuStrCpy(edbits_level_filename, filename);
    } else {
        edbits_level_filename[0] = '\0';
    }
    edbits_what_game = game;
}

extern char edbits_level_save_extension[256];
extern char edbits_level_save_name[256];
extern char edbits_level_save_directory[256];
extern char edbits_general_save_extension[256];
extern char edbits_general_save_name[256];
extern char edbits_general_save_directory[256];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edbitsRegisterSaveFormat(char *general_save_directory, char *general_save_name, char *general_save_extension,
                              char *level_save_directory, char *level_save_name, char *level_save_extension) {
    if (general_save_directory) {
        NuStrCpy(edbits_general_save_directory, general_save_directory);
    } else {
        edbits_general_save_directory[0] = '\0';
    }
    if (general_save_name) {
        NuStrCpy(edbits_general_save_name, general_save_name);
    } else {
        edbits_general_save_name[0] = '\0';
    }
    if (general_save_extension) {
        NuStrCpy(edbits_general_save_extension, general_save_extension);
    } else {
        edbits_general_save_extension[0] = '\0';
    }
    if (level_save_directory) {
        NuStrCpy(edbits_level_save_directory, level_save_directory);
    } else {
        edbits_level_save_directory[0] = '\0';
    }
    if (level_save_name) {
        NuStrCpy(edbits_level_save_name, level_save_name);
    } else {
        edbits_level_save_name[0] = '\0';
    }
    if (level_save_extension) {
        NuStrCpy(edbits_level_save_extension, level_save_extension);
    } else {
        edbits_level_save_extension[0] = '\0';
    }
}

extern char edbits_datapath[256];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edbitsRegisterDataPath(char *path) {
    if (path) {
        NuStrCpy(edbits_datapath, path);
    } else {
        edbits_datapath[0] = '\0';
    }
}

// LB1 layout, offsets from the edgra code (0x561840).
struct PC_EDGRACLUMP { // size 0x50
    u32 unknown_00;
    i32 element_count;    // 0x04
    NUVEC position;       // 0x08
    f32 size;             // 0x14
    f32 wind;             // 0x18
    u32 unknown_1c;       // 0x1c
    u32 unknown_20;       // 0x20
    i8 page;              // 0x24
    i8 area_shape;        // 0x25
    i8 distribution;      // 0x26
    i8 kind;              // 0x27
    u32 seed;             // 0x28
    f32 min_model_size;   // 0x2c
    f32 max_model_size;   // 0x30
    i16 rotation_z;       // 0x34
    i16 rotation_y;       // 0x36
    u32 unknown_38;       // 0x38
    u32 unknown_3c;       // 0x3c
    i16 individual_index; // 0x40
    i8 follow_terrain;    // 0x42
    i8 follow_slope;      // 0x43
    f32 terrain_offset;   // 0x44
    NUMTX *matrices;      // 0x48
    NUVEC *vector_buffer; // 0x4c
};

extern i32 EdgraMaxIndividualClumps; // 0x00a29520
extern PC_EDGRACLUMP *GrassClumps;   // 0x00a29528

// from saga-pc gameapi/gameliball.cpp
void edgraClumpsReset(void) {
    i32 i;
    for (i = 0; i < EdgraMaxClumps; ++i) {
        GrassClumps[i].element_count = 0;
    }
    for (i = 0; i < 8; ++i) {
        edgra_page_used[i] = 0;
        edgra_page_scene[i] = 0;
        edgra_page_on[i] = 0;
    }
    edgra_clumps_used = 0;
    for (i = 0; i < EdgraMaxIndividualClumps; ++i) {
        IndGrassClumpsUsed[i] = 0;
    }
    edgra_ind_clumps_used = 0;
}

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct PC_EDGRAINDIVIDUAL { // size 0x20
    NUVEC position;                 // 0x00
    f32 scale;                      // 0x0c
    i16 rotation_z;                 // 0x10
    i16 rotation_y;                 // 0x12
    u8 unknown_14[0xc];             // 0x14
} PC_EDGRAINDIVIDUAL;

extern i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;

extern PC_EDGRAINDIVIDUAL *IndGrassClumps;

// from saga-pc gameapi/gameliball.cpp
PC_EDGRAINDIVIDUAL *GetIndGrassClump(i32 clump, i32 element) {
    return &IndGrassClumps[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP + element];
}
