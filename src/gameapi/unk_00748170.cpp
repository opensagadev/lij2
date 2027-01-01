// from lij1 gameapi/unk_0064a150.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct BOLT_s;
struct GIZMOSYS_s;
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

struct WORLDINFO_s {
    u8 pad00[0x1c];
    i32 minicut_count;          // 0x1c
    struct MINICUT_s *minicuts; // 0x20
    u8 pad24[0x530c];
};

typedef struct MINICUT_s {
    u8 pad00[0x10];
} MINICUT;

void NuVecMtxTransform(struct nuvec_s *, struct nuvec_s *, struct numtx_s *);
typedef void (*NuVecMtxTransform_fn)(MINICUT *minicut, WORLDINFO_s *world);

void GizMiniCut_ResetAll(void *world_ptr, void *a, void *b) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->minicut_count; i++) {
        ((NuVecMtxTransform_fn)NuVecMtxTransform)(&world->minicuts[i], world);
    }
}
