// from lb1 gameapi/unk_00670260.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct AISYS_s;
struct nugscn_s;

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

typedef struct GIZMO_s {
    u8 pad00[0x4];
    void *object; // 0x1f84
} GIZMO;

typedef struct nuvec_s NUVEC;
struct GIZMO_s;

struct WORLDINFO_s {
    u8 pad00[0x184];
    nugscn_s *current_gscn; // 0x184
    u8 pad188[0x2b8];
    AISYS_s *aisys; // 0x440
    u8 pad444[0x4f84];
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

typedef struct MINICUTPART_s {
    char name[0x20];            // 0x0
    nuvec_s *resolved_position; // 0x20
    f32 f24;                    // 0x24
    f32 f28;                    // 0x28
    f32 f2c;                    // 0x2c
    f32 f30;                    // 0x30
    i16 s34;                    // 0x34
    i16 s36;                    // 0x36
    i16 s38;                    // 0x38
    u8 pad3a[0x2];
    f32 f3c; // 0x3c
    f32 f40; // 0x40
} MINICUTPART;

typedef struct MINICUT_s {
    char name[0x10];    // 0x0
    MINICUTPART *parts; // 0x10
    i32 part_count;     // 0x14
    u8 pad18[0x8f4];
    u8 state; // 0x90c
    u8 pad90d[0x3];
    f32 f1c; // 0x910
    f32 f20; // 0x914
    f32 f24; // 0x918
    f32 f28; // 0x91c
    f32 f2c; // 0x920
} MINICUT;

void GizMiniCut_Reset(MINICUT *minicut, WORLDINFO_s *world);
extern i32 MiniCutCam;
extern i32 editor_active;

void GameCameraMakeMiniCut3(i32 flags, f32 f30, i32 s34, i32 s36, i32 s38, nuvec_s *position, i32 zero, nuvec_s *offset, f32 f1c, f32 f24,
                            f32 f20, f32 f28, f32 f3c, f32 f40, f32 f2c, i32 a, i32 b, i8 c, i8 d);

static void MiniCut_StartParts(MINICUT *cut) {
    if (editor_active == 0 && MiniCutCam != 0) {
        cut->state = 1;
        return;
    }
    for (i32 i = 0; i < cut->part_count; i++) {
        nuvec_s v;
        MINICUTPART *p = &cut->parts[i];
        i32 flags;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p->f30;
        NuVecRotateX(&v, &v, (u16)p->s34);
        NuVecRotateY(&v, &v, (u16)p->s36);
        NuVecAdd(&v, &v, p->resolved_position);
        flags = 0x8f;
        if (i == 0) {
            flags = 0x28f;
        }
        if (i == cut->part_count - 1) {
            flags |= 0x400;
        }
        if (p->f3c >= 0.0f) {
            flags |= 0x800;
        }
        if (p->f40 > 0.0f) {
            flags |= 0x1000;
        }
        GameCameraMakeMiniCut3(flags, p->f30, (u16)p->s34, (u16)p->s36, (u16)p->s38, p->resolved_position, 0, &v, cut->f1c, cut->f24,
                               cut->f20, cut->f28, p->f3c, p->f40, cut->f2c, 0, 0, -1, 2);
        if (editor_active == 0) {
            cut->state = 2;
        }
    }
}

i32 GizMiniCut_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

i32 GizMiniCut_ActivateRev(GIZMO *gizmo, i32 reverse, i32 query) {
    MINICUT *cut;
    if (gizmo != NULL && (cut = (MINICUT *)gizmo->object) != NULL) {
        if (query & 1) {
            if (reverse != 0) {
                if (cut->state == 4) {
                    return 1;
                }
            } else if (cut->state == 0) {
                return 1;
            }
            return 0;
        }
        if (reverse != 0) {
            if (cut->state == 4) {
                cut->state = 0;
                return 1;
            }
        } else if (cut->state == 0) {
            GizMiniCut_Reset(cut, WorldInfo_CurrentlyActive());
            MiniCut_StartParts(cut);
        }
    }
    return 1;
}
