// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct FadeMtx;
struct FadeSource;
struct NuWMtx;
struct NuWSrc;
extern i32 EdgraMaxClumps;
extern i32 edgra_page_on[8];
extern i32 edgra_page_used[8];
extern void *edgra_page_scene[8];
struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
    nugscn_s *scene;                   // 0x0
    nuspecial_s *special;              // 0x4
    NUDISPLAYSPECIAL *display_special; // 0x8
};

typedef struct nuhspecial_s NUHSPECIAL;

struct nuspecial_s {
    u8 pad00[0x48];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct NUDISPLAYSPECIAL {
    u8 pad00[0xb8];
    unsigned int flags; // 0xb8
    u8 padbc[0x14];
};

struct nugscn_s {
    u8 pad00[0x2c];
    nuspecial_s *specials; // 0x2c
    u8 pad30[0xe4];
    struct nudisplaylist_s *display_list; // 0x114
};

struct nudisplaylist_s {
    u8 pad00[0x70];
    NUDISPLAYSPECIAL *specials; // 0x70
    u8 pad74[0x4];
};

void edgraStartPage(i8 page);
extern i32 edgra_page_vectors_valid[8];
extern i32 edgra_page_calculate_done[8];
extern i32 edgra_units_used;

struct EdgraClumpView {
    // size 0x50
    i32 special_index;
    i32 element_count; // 0x4
    u8 pad08[0x10];
    f32 wind;        // 0x18
    i32 flags;       // 0x1c
    f32 bend_height; // 0x20
    u8 page;         // 0x24
    u8 pad25[0x2];
    u8 kind; // 0x27
    u8 pad28[0x10];
    f32 near_distance; // 0x38
    f32 far_distance;  // 0x3c
    u8 pad40[0x8];
    void *matrices; // 0x48
    u8 pad4c[0x4];
};

extern struct PC_EDGRACLUMP GrassClumps[];
extern void *CurTerr;
struct FadeSource;
struct FadeMtx;
struct FadeGrpFull;
struct NuWSrc;
struct NuWMtx;
struct NuWNewGrp;

extern "C" FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source, FadeMtx *matrices, i16 count, f32 near_distance, f32 far_distance,
                                           i32 flags);

NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count, f32 value20, f32 value24, i32 flags, f32 near_distance,
                           f32 far_distance);

void edgraCalculatePage(i8 page, i32 arg);
extern void *edgra_page_terrain[8];

void edgraStartPage(i8 page) {
    i32 i;
    void *saved_terrain;
    nuhspecial_s special;
    if (!edgra_page_used[page] || !edgra_page_scene[page] || edgra_page_on[page]) {
        return;
    }
    saved_terrain = CurTerr;
    CurTerr = edgra_page_terrain[page];
    if (!edgra_page_calculate_done[page]) {
        if (edgra_page_vectors_valid[page] == 0) {
            edgraCalculatePage(page, 1);
            edgra_page_vectors_valid[page] = 1;
        } else {
            edgraCalculatePage(page, 0);
        }
        edgra_page_calculate_done[page] = 1;
    }
    for (i = 0; i < EdgraMaxClumps; ++i) {
        if ((*(EdgraClumpView **)&GrassClumps)[i].element_count && (*(EdgraClumpView **)&GrassClumps)[i].page == (u8)page) {
            i32 count = (*(EdgraClumpView **)&GrassClumps)[i].element_count;
            if (edgra_units_used + count > 0x3000) {
                count = 0x3000 - edgra_units_used;
            }
            if (count > 0) {
                special.scene = (nugscn_s *)edgra_page_scene[page];
                if (special.scene->display_list == NULL) {
                    special.special = &special.scene->specials[(*(EdgraClumpView **)&GrassClumps)[i].special_index];
                    special.display_special = NULL;
                } else {
                    special.special = NULL;
                    special.display_special = &special.scene->display_list->specials[(*(EdgraClumpView **)&GrassClumps)[i].special_index];
                }
                if ((*(EdgraClumpView **)&GrassClumps)[i].kind == 2 || (*(EdgraClumpView **)&GrassClumps)[i].kind == 3) {
                    NuFadeObjCreateMtx((FadeSource *)&special, (FadeMtx *)(*(EdgraClumpView **)&GrassClumps)[i].matrices, (i16)count,
                                       (*(EdgraClumpView **)&GrassClumps)[i].near_distance,
                                       (*(EdgraClumpView **)&GrassClumps)[i].far_distance, (*(EdgraClumpView **)&GrassClumps)[i].flags);
                } else {
                    NuWindCreateMtx((NuWSrc *)&special, (NuWMtx *)(*(EdgraClumpView **)&GrassClumps)[i].matrices, (i16)count,
                                    (*(EdgraClumpView **)&GrassClumps)[i].wind, (*(EdgraClumpView **)&GrassClumps)[i].bend_height,
                                    (*(EdgraClumpView **)&GrassClumps)[i].flags, (*(EdgraClumpView **)&GrassClumps)[i].near_distance,
                                    (*(EdgraClumpView **)&GrassClumps)[i].far_distance);
                }
                edgra_units_used += count;
            }
        }
    }
    edgra_page_on[page] = 1;
    CurTerr = saved_terrain;
}
