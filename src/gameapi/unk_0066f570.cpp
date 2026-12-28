// from lb1 gameapi/unk_0066f570.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct EDGIZSHADOW_s {
    nuvec_s direction; // 0x00
    f32 f0c;           // 0x0c
    f32 f10;           // 0x10
    f32 f14;           // 0x14
    f32 f18;           // 0x18
    f32 f1c;           // 0x1c
    f32 f20;           // 0x20
    f32 f24;           // 0x24
    f32 f28;           // 0x28
    f32 f2c;           // 0x2c
    f32 f30;           // 0x30
    f32 f34;           // 0x34
    i32 preset;        // 0x38
} EDGIZSHADOW;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" char EdFileReadChar(void);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);

void edGizShadow_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    AddGizmo(gizmo_sys, type_id, NULL, &world->shadow_editor);
}

// The body of edGizShadow_SetPreset: ReserveBufferSpace inlines it, Load calls
// the out-of-line function.
static __forceinline void SetPresetInl(EDGIZSHADOW *shadow, i32 preset) {
    switch (preset) {
        case 0:
            shadow->preset = 0;
            break;
        case 1:
            shadow->f10 = 2.0f;
            shadow->f14 = 0.5f;
            shadow->f18 = 0.0001f;
            shadow->f1c = 0.0005f;
            shadow->f20 = 20.0f;
            shadow->f24 = 15.0f;
            shadow->f28 = 1.2f;
            shadow->f2c = 0.48f;
            shadow->f30 = 0.0f;
            shadow->f34 = -0.5f;
            shadow->f0c = 0.4f;
            shadow->preset = 1;
            break;
        case 2:
            shadow->f10 = 2.0f;
            shadow->f14 = 0.1f;
            shadow->f18 = 0.0005f;
            shadow->f1c = 0.01f;
            shadow->f20 = 25.0f;
            shadow->f24 = 15.0f;
            shadow->f28 = 0.5f;
            shadow->f2c = 0.0f;
            shadow->f30 = 0.5f;
            shadow->f34 = -15.0f;
            shadow->f0c = 0.4f;
            shadow->preset = 2;
            break;
    }
}

void *edGizShadow_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->shadow_editor = (EDGIZSHADOW *)world->buf104.void_ptr;
    world->buf104.addr += sizeof(EDGIZSHADOW);
    memset(world->shadow_editor, 0, sizeof(EDGIZSHADOW));
    world->shadow_editor->direction.x = -2.0f;
    world->shadow_editor->direction.y = -10.0f;
    world->shadow_editor->direction.z = -2.0f;
    SetPresetInl(world->shadow_editor, 1);
    world->shadow_editor->preset = 0;
    return world->shadow_editor;
}
