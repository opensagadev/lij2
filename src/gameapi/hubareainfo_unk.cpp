// from lb1 gameapi/hubareainfo_unk.cpp

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
#include <string.h>

struct nugspline_s {
    i16 len; // 0x00
    u8 pad02[8 - 2];
    nuvec_s *pts; // 0x08
};

// Raw view: only the area index is evidenced.
struct HIAREADATA_s {
    u8 pad00[0xc8 - 0x0];
    u8 index; // 0x84
};

// Raw view of LEVELDATA_s: only the episode is evidenced.
struct HILEVELDATA_s {
    u8 pad00[0x1a];
    u8 episode; // 0x1a
    u8 pad1b[0x70 - 0x1b];
};

// 0x40 bytes, terminated by a NULL area name.
typedef struct HUBAREAINFO_s {
    char *area;    // 0x00
    char *gizmo;   // 0x04
    char *special; // 0x08
    char *gizmo2;  // 0x0c
    char *camera;  // 0x10
    u8 pad14[4];
    f32 f18; // 0x18
    u8 b1c;  // 0x1c
    u8 b1d;  // 0x1d
    u8 pad1e[0x20 - 0x1e];
    HIAREADATA_s *areadata;     // 0x20
    GIZMO_s *gizmo_ptr;         // 0x24
    nuhspecial_s *sp_dummy[3];  // 0x28, an nuhspecial_s
    GIZMO_s *gizmo2_ptr;        // 0x34
    GIZMO_s *camera_gizmo;      // 0x38
    nugspline_s *camera_spline; // 0x3c
} HUBAREAINFO;

// 0x3c bytes, terminated by episode -1.
typedef struct HUBEPISODEINFO_s {
    i16 episode;             // 0x00
    i16 h02;                 // 0x02
    char *gizmo;             // 0x04
    char *special;           // 0x08
    char *special2;          // 0x0c
    char *spline;            // 0x10
    i32 b14;                 // 0x14
    HILEVELDATA_s *level;    // 0x18
    GIZMO_s *gizmo_ptr;      // 0x1c
    u32 sp[3];               // 0x20, an nuhspecial_s
    u32 sp2[3];              // 0x2c, an nuhspecial_s
    nugspline_s *spline_ptr; // 0x38
} HUBEPISODEINFO;

struct Hub4988f0Obj;
i32 hub_new_level = -1;

i32 last_hub_area = -1;

f32 HubEpisodeTime = 0.0f;

f32 HubAreaTime = 0.0f;

Hub4988f0Obj *g_unk0105d5a8 = 0;

HUBAREAINFO *g_unk00acb6e4 = 0;

HUBEPISODEINFO *g_unk00acb6e8 = 0;

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);

nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

AREADATA_s *Area_FindByName(char *name, i32 *index);

i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 a, i32 b);

struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave; // per-area progress, 12 bytes each
extern i32 EPISODECOUNT;
struct EDATA_s;
extern EDATA_s *EDataList; // level data list, 0x20 bytes each

void HubAreaInfo_Init(WORLDINFO_s *world) {
    HUBAREAINFO *info = g_unk00acb6e4;
    if (info != NULL && info->area != NULL) {
        HUBAREAINFO *e = info;
        do {
            e->gizmo_ptr = e->gizmo != NULL ? GizmoFindByName(world->gizmoSys2b0c, -1, e->gizmo) : NULL;
            e->gizmo2_ptr = e->gizmo2 != NULL ? GizmoFindByName(world->gizmoSys2b0c, -1, e->gizmo2) : NULL;
            e->camera_gizmo = NULL;
            e->camera_spline = NULL;
            if (e->camera != NULL) {
                char name[32];
                e->camera_gizmo = GizmoFindByName(world->gizmoSys2b0c, -1, e->camera);
                NuSPrintf(name, "cam_%s", e->camera);
                e->camera_spline = NuSplineFind(world->scn140, name);
                if (e->camera_spline != NULL && e->camera_spline->len < 2) {
                    e->camera_spline = NULL;
                }
            }
            e->areadata = (HIAREADATA_s *)Area_FindByName(e->area, NULL);
            if (e->special != NULL) {
                NuSpecialFind(world->scn140, (nuhspecial_s *)e->sp_dummy, e->special, 1);
            } else {
                memset(e->sp_dummy, 0, sizeof(e->sp_dummy));
            }
            e++;
        } while (e->area != NULL);
    }
}

HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index) {
    HUBAREAINFO *info = g_unk00acb6e4;
    if (info != NULL && info->area != NULL) {
        do {
            if (info->areadata != NULL && info->areadata->index == index) {
                return info;
            }
            info++;
        } while (info->area != NULL);
    }
    return NULL;
}

bool FUN_00405f79(i32 area);

i32 HubAreaInfo_IsAreaOpen(WORLDINFO_s *world, HUBAREAINFO *info) {
    if (FUN_00405f79(info->areadata->index)) {
        return 1;
    }
    if (info->gizmo2_ptr != NULL && GizmoGetOutput(world->gizmoSys2b0c, info->gizmo2_ptr, 0, 0)) {
        return 1;
    }
    return info->b1d == 1;
}

void HubEpisodeInfo_Init(WORLDINFO_s *world) {
    HUBEPISODEINFO *info = g_unk00acb6e8;
    if (info != NULL && info->episode != -1) {
        HUBEPISODEINFO *e = info;
        do {
            if (e->episode >= 0 && e->episode < EPISODECOUNT) {
                e->level = &((HILEVELDATA_s *)EDataList)[e->episode];
            } else {
                e->level = NULL;
            }
            e->gizmo_ptr = e->gizmo != NULL ? GizmoFindByName(world->gizmoSys2b0c, -1, e->gizmo) : NULL;
            if (e->special != NULL) {
                NuSpecialFind(world->scn140, (nuhspecial_s *)e->sp, e->special, 1);
            } else {
                memset(e->sp, 0, sizeof(e->sp));
            }
            if (e->special2 != NULL) {
                NuSpecialFind(world->scn140, (nuhspecial_s *)e->sp2, e->special2, 1);
            } else {
                memset(e->sp2, 0, sizeof(e->sp2));
            }
            e->spline_ptr = e->spline != NULL ? NuSplineFind(world->scn140, e->spline) : NULL;
            e++;
        } while (e->episode != -1);
    }
}

HUBEPISODEINFO *HubEpisodeInfo_FindFromEpisodeIndex(i32 index) {
    if (index < 0) {
        return NULL;
    }
    HUBEPISODEINFO *info = g_unk00acb6e8;
    if (info != NULL && info->episode != -1) {
        HUBEPISODEINFO *e = info;
        do {
            if (e->level != NULL) {
                if (((u8 *)e->level)[0x22] == e->episode && e->episode == index) {
                    return e;
                }
            } else if (e->episode >= EPISODECOUNT && e->episode == index) {
                return e;
            }
            e++;
        } while (e->episode != -1);
    }
    return NULL;
}

// Raw view of AREADATA_s (0xbc bytes, area_unk.cpp).
struct HIADATA_s {
    u8 pad00[0x60 - 0x0];
    i16 levels[0xe];
    u8 pad7c[0xc0 - 0x7c];
    // 0x60
    u32 flags;
    u8 pad_c4[0x764];
};

// Raw view of LEVELDATA_s: only the area index is evidenced.
struct HIDOORLEVEL_s {
    u8 pad00[0x107 - 0x0];
    i8 area_index; // 0xab
};

struct DOOR_s;
extern AREADATA_s *ADataList;
extern i32 g_unk009630b4; // door menu for bonus areas
extern i32 g_unk009630b8; // door menu otherwise
extern f32 MainRenderTargetTime;
void MakeMenuPacket();

void NeedScreenGrab(i32 needed);

void BackDrop_ResetColours();

void Hint_CancelCurrent();

struct menu_s;
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);

void Hub_ActivateDoorMenu(WORLDINFO_s *world, DOOR_s *door, HIDOORLEVEL_s **level) {
    i32 area = (*level)->area_index;
    i32 menu;

    if (area == -1) {
        return;
    }
    if (last_hub_area == -1) {
        HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(area);
        if (info != NULL && info->gizmo_ptr == NULL && HubAreaInfo_IsAreaOpen(world, info)) {
            last_hub_area = area;
        }
    }
    if (last_hub_area != area) {
        *level = NULL;
        return;
    }
    menu = (((HIADATA_s *)ADataList)[area].flags & 4) ? g_unk009630b4 : g_unk009630b8;
    if (menu == -1) {
        return;
    }
    MakeMenuPacket();
    // NOLINTNEXTLINE(clang-diagnostic-array-bounds)
    hub_new_level = ((HIADATA_s *)ADataList)[area].levels[0x105d594];
    *level = NULL;
    HubAreaTime = 0.0f;
    HubEpisodeTime = 0.0f;
    MainRenderTargetTime = 0.0f;
    NeedScreenGrab(1);
    BackDrop_ResetColours();
    Hint_CancelCurrent();
    NewMenuBatte(menu, -1, -1);
}

i32 Hub_GetSelectAreaCamPos(nuvec_s *start, nuvec_s *next) {
    if ((HUBEPISODEINFO *)g_unk0105d5a8 != NULL && ((HUBEPISODEINFO *)g_unk0105d5a8)->spline_ptr != NULL) {
        if (start != NULL) {
            *start = ((HUBEPISODEINFO *)g_unk0105d5a8)->spline_ptr->pts[0];
        }
        if (next != NULL) {
            *next = ((HUBEPISODEINFO *)g_unk0105d5a8)->spline_ptr->pts[1];
        }
    }
    return 1;
}
