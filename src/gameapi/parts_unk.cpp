// from lb1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include "gamelib/terrain_init.h"
#include <stddef.h>
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numusic/debris_types.h"
#include "edtools/edpp_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include <string.h>
struct PC_EDGRACLUMP;
i32 edgra_page_calculate_done[8] = {0};

NUMTX *edgra_page_matrix_stack[8] = {0};

i32 edgra_page_vectors_valid[8] = {0};

void *edgra_page_scene[8] = {0};

i32 EdgraMaxClumps = 0;

PC_EDGRACLUMP *GrassClumps = 0;

i32 *IndGrassClumpsUsed = 0;

i32 edgra_ind_clumps_used = 0;

i32 edgra_units_used = 0;

i32 edgra_clumps_used = 0;

struct NUSOUNDINFO;
extern "C" {
    NUSOUNDINFO *g_soundInfo;
}

void edgraStartPage(i8 page);

void NuFadeObjInit(void);

void NuWindInit(void);

struct EdgraClumpView {   // size 0x50
    i32 special_index;    // 0x00
    i32 element_count;    // 0x04
    NUVEC position;       // 0x08
    f32 size;             // 0x14
    f32 wind;             // 0x18
    i32 flags;            // 0x1c
    f32 bend_height;      // 0x20
    u8 page;              // 0x24
    u8 area_shape;        // 0x25
    u8 distribution;      // 0x26
    u8 kind;              // 0x27
    i32 seed;             // 0x28
    f32 min_model_size;   // 0x2c
    f32 max_model_size;   // 0x30
    i16 rotation_z;       // 0x34
    i16 rotation_y;       // 0x36
    f32 near_distance;    // 0x38
    f32 far_distance;     // 0x3c
    i16 individual_index; // 0x40
    u8 follow_terrain;    // 0x42
    u8 follow_slope;      // 0x43
    f32 terrain_offset;   // 0x44
    void *matrices;       // 0x48
    NUVEC *vector_buffer; // 0x4c
};

void edgraStartPage(i8 page);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edgraStopPage(i8 page) {
    i32 i;
    if (edgra_page_on[page]) {
        edgra_page_on[page] = 0;
        edgra_units_used = 0;
        NuWindInit();
        NuFadeObjInit();
        for (i = 0; i < 8; ++i) {
            if (edgra_page_on[i]) {
                edgra_page_on[i] = 0;
                edgraStartPage((i8)i);
            }
        }
    }
}

void edgraClearPage(i8 page) {
    i32 i;
    edgraStopPage(page);
    for (i = 0; i < EdgraMaxClumps; ++i) {
        if (((EdgraClumpView *)GrassClumps)[i].element_count && ((EdgraClumpView *)GrassClumps)[i].page == (u8)page) {
            if (((EdgraClumpView *)GrassClumps)[i].kind == 3) {
                IndGrassClumpsUsed[((EdgraClumpView *)GrassClumps)[i].individual_index] = 0;
                --edgra_ind_clumps_used;
            }
            ((EdgraClumpView *)GrassClumps)[i].element_count = 0;
            --edgra_clumps_used;
        }
    }
    edgra_page_used[page] = 0;
    edgra_page_scene[page] = NULL;
    ((void **)edgra_page_matrix_stack)[page] = NULL;
    edgra_page_vectors_valid[page] = 0;
    edgra_page_calculate_done[page] = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edgraInitAllClumps(void) {
    i32 page;
    edgra_units_used = 0;
    NuWindInit();
    NuFadeObjInit();
    for (page = 0; page < 8; ++page) {
        edgra_page_on[page] = 0;
    }
    for (page = 0; page < 8; ++page) {
        if (edgra_page_used[page]) {
            edgra_page_calculate_done[page] = 0;
            edgra_page_vectors_valid[page] = 0;
            edgraStartPage((i8)page);
        }
    }
}
