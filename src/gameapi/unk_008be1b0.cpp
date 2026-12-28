// from lb1 gameapi/playeritems_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
static f32 NuSinApprox(i32 angle);

struct WORLDINFO_s;
struct GameObject_s;
static f32 NuSinApprox(i32 angle);

struct nuhspecial_s;
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

f32 NuFmod(f32 a, f32 b);

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0xb - 4];
    signed char gizmo_type_id;  // 0x0b
    signed char alternate_type; // 0x0c
    u8 padd;
    signed char other_type; // 0x0e
};

struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

extern GIZMOPICKUPSYS_s *GizmoPickupSys;
static f32 NuSinApprox(i32 angle);

struct nuvec_s;
static f32 NuSinApprox(i32 angle);

struct GameObject_s;
extern f32 AreaPickupScale;
extern f32 AreaPickupScale;
static f32 NuSinApprox(i32 angle);

struct MiniKitScene {
    char pad0[0x54];
    void **anim_data;
};

struct MiniKitSpecial {
    MiniKitScene *scene;
    i32 pad4;
    i32 pad8;
};

struct MiniKitInstAnim {
    char pad0[0x5c];
    u16 anim_index;
};

struct MiniKit {
    MiniKitSpecial special;
    MiniKitInstAnim *inst_anim;
    void *anim_data;
    f32 end_frame;
    char special_name[16];
    char pickup_name[8];
    void *at_gizmo;
    void *pickup;
    u32 flags;
};

struct MiniKitSys {
    MiniKit *items;
    i32 count;
};

struct MiniKitWorld {
    char pad0[0x104];
    u32 buf;
    char pad108[0x140 - 0x108];
    void *scn140;
    char pad144[0x51c8 - 0x144];
    MiniKitSys *minikits;
};

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct GIZMOSYS_s;
struct GIZMO_s;
i32 GizmoGetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo);

void *GizmoGetPos(GIZMOSYS_s *sys, GIZMO_s *gizmo);

void SpecialMiniKits_Draw(MiniKitWorld *world) {
    MiniKit *item;
    nuvec_s scale;
    nuvec_s *position;
    numtx_s matrix;
    scale.x = AreaPickupScale;
    scale.y = AreaPickupScale;
    scale.z = AreaPickupScale;
    if (world->minikits == NULL || GizmoPickupSys->gizmo_type_id == -1 ||
        ((u8 *)&GizmoPickupSys->types[GizmoPickupSys->gizmo_type_id])[0xf] != 0) {
        return;
    }
    u16 spin = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
    u16 tilt = (u16)(i32)((f64)NuSinApprox(spin * 2) * 1820.0);
    item = world->minikits->items;
    for (i32 index = 0; index < world->minikits->count; ++index, ++item) {
        if ((item->flags & 0x20) != 0) {
            if (item->at_gizmo == NULL) {
                continue;
            }
            if (GizmoGetVisibility(*(GIZMOSYS_s **)((u8 *)world + 0x2b0c), (GIZMO_s *)item->at_gizmo) == 0) {
                continue;
            }
            position = (nuvec_s *)GizmoGetPos(*(GIZMOSYS_s **)((u8 *)world + 0x2b0c), (GIZMO_s *)item->at_gizmo);
            if (position == NULL) {
                continue;
            }
            NuMtxSetScale(&matrix, &scale);
            NuMtxTranslate(&matrix, position);
        } else {
            if (NuSpecialGetVisibilityFn((nuhspecial_s *)&item->special) == 0) {
                continue;
            }
            if ((item->flags & 1) == 0 && item->inst_anim != NULL && item->anim_data != NULL) {
                u8 *animation = (u8 *)item->inst_anim;
                if (!(((item->flags & 2) != 0 && (animation[0x50] & 8) == 0 && *(f32 *)(animation + 0x4c) <= 1.0f) ||
                      ((item->flags & 8) != 0 && (animation[0x50] & 8) == 0 && *(f32 *)(animation + 0x4c) >= item->end_frame) ||
                      ((item->flags & 4) != 0 && (animation[0x50] & 1) != 0))) {
                    continue;
                }
            }
            position = NuSpecialGetDrawPos((nuhspecial_s *)&item->special);
            matrix = *NuSpecialGetDrawMtx((nuhspecial_s *)&item->special);
            NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
            NuVecNorm((nuvec_s *)((f32 *)&matrix + 4), (nuvec_s *)((f32 *)&matrix + 4));
            NuVecNorm((nuvec_s *)((f32 *)&matrix + 8), (nuvec_s *)((f32 *)&matrix + 8));
            NuMtxPreScale(&matrix, &scale);
        }
        if (item->pickup == NULL) {
            continue;
        }
        u8 *pickup = *(u8 **)item->pickup;
        GIZMOPICKUPTYPE_s *type;
        if ((pickup[0x18] & 0x40) != 0 && GizmoPickupSys->alternate_type != -1) {
            type = &GizmoPickupSys->types[GizmoPickupSys->alternate_type];
        } else {
            type = &GizmoPickupSys->types[pickup[0x25]];
        }
        if (type == NULL) {
            continue;
        }
        if ((item->flags & 0x10) == 0) {
            NuMtxSetScale(&matrix, &scale);
            NuMtxRotateY(&matrix, spin);
            NuMtxRotateX(&matrix, tilt);
            NuMtxTranslate(&matrix, position);
        }
        NuSpecialDrawAt((nuhspecial_s *)(*(u8 **)((u8 *)world + 0x2b04) + *(i16 *)((u8 *)type + 0x10) * 0x10), &matrix);
    }
}

struct nuvec_s;
extern numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
struct nuvec_s;
