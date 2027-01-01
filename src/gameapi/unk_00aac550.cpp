// from lij1 gameapi/unk_005bedb0.cpp

#include "../nu2api/nucore/common.h"
struct BOLT_s;
struct GIZMOSYS_s;
struct GIZMOBLOWUP_s;

struct WORLDINFO_s {
    u8 pad00[0x51c0];
    GIZMOBLOWUP_s *gizmo_blowups; // 0x51c0
    u8 pad51c4[0x16c];
};

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
typedef void (*GIZMOUPDATEFN)(void *world, void *data, f32 delta_time);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
typedef i32 (*GIZMOBOLTHITPLATFN)(void *world, void *data, struct BOLT_s *bolt, u8 *hit_flags);
typedef void (*GIZMOCLEARPROGRESSFN)(void *world, void *progress);
typedef void (*GIZMOPROGRESSFN)(void *world, void *data, void *progress);
typedef i32 (*GIZMOLOADFN)(void *world, void *data);
typedef void (*GIZMOPOSTLOADFN)(void *world, void *data);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct GIZMOSYS_s {
    u8 pad00[0xc];
} GIZMOSYS;

struct GIZMOBLOWUP_s {
    u8 pad00[0x12c];
};

i32 InitGizmoBlowupTypes(WORLDINFO_s *world);
i32 InitGizmoBlowupsMtxBuffer(WORLDINFO_s *world);
i32 InitGizmoBlowups(WORLDINFO_s *world);

void *gizmoblowup_reservebuffers(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    InitGizmoBlowupTypes(world);
    InitGizmoBlowups(world);
    InitGizmoBlowupsMtxBuffer(world);
    return world->gizmo_blowups;
}
