// from lb1 gameapi/sfx_unk.cpp

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/debris_types.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "basething_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>
typedef struct debris_info_s DEBRIS_INFO;

void AddVariableShotDebrisEffectTimed5(i32, NUVEC *, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *, u16, i8);

extern f32 g_debrisSetterF32;
extern DEBRIS_INFO **debtab;
void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position, NUVEC *momentum, NUVEC *position_delta, i32 count, f32 duration,
                                       NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 render_priority, i8 timed_flags);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void AddVariableShotDebrisEffectMtx4(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation, u16 priority, i8 flags) {
    AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count * 30, g_debrisSetterF32, emitter_orientation,
                                      particle_orientation, priority, flags);
}

void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16, NUMTX *);

void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation) {
    u16 priority;
    if (effect < 0 || debtab[effect] == NULL) {
        return;
    }
    switch (debtab[effect]->particle_type) {
        case 2:
            priority = 40000;
            break;
        case 3:
            priority = 30000;
            break;
        case 7:
            priority = 10000;
            break;
        default:
            priority = 20000;
            break;
    }
    AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count, time, emitter_orientation, particle_orientation, priority,
                                      0);
}

void AddVariableShotDebrisEffectMtx3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation) {
    u16 priority;
    if (effect < 0 || debtab[effect] == NULL) {
        return;
    }
    switch (debtab[effect]->particle_type) {
        case 2:
            priority = 40000;
            break;
        case 3:
            priority = 30000;
            break;
        case 7:
            priority = 10000;
            break;
        default:
            priority = 20000;
            break;
    }
    AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count * 30, g_debrisSetterF32, emitter_orientation,
                                      particle_orientation, priority, 0);
}

struct nuvec_s;
extern nuvec_s APIObjectZeroMomentumPC;

// from saga-pc gameapi/gameliball.cpp
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, z_rotation);
    NuMtxRotateYInline(m, y_rotation);
    AddVariableShotDebrisEffectTimed3(effect, position, (NUVEC *)&APIObjectZeroMomentumPC, count, time, (NUMTX *)m, particle_orientation);
}

void AddVariableShotDebrisEffectRot(i32 effect, NUVEC *position, i32 count, i16 rot_z, i16 rot_y, NUMTX *particle_orientation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, rot_z);
    NuMtxRotateYInline(m, rot_y);
    AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&APIObjectZeroMomentumPC, count, (NUMTX *)m, particle_orientation);
}

// from saga-pc gameapi/gameliball.cpp
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, i16 z_rotation, i16 y_rotation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, z_rotation);
    NuMtxRotateYInline(m, y_rotation);
    AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&APIObjectZeroMomentumPC, count, (NUMTX *)m, NULL);
}

void AddVariableShotDebrisEffectTimed3(i32, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *);

extern f32 g_debrisSetterF32;
extern DEBRIS_INFO **debtab;
f32 g_debrisSetterF32 = 0.016666668f;

DEBRIS_INFO **debtab = 0;
