// from saga-pc legoapi/gizminicut.cpp

#include "../nu2api/nucore/common.h"
#include <new>
typedef struct nugspline_s NUGSPLINE;
typedef i32 NUANG;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

void NuVecRotateX(NUVEC *out, NUVEC *input, NUANG angle);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

extern i32 editor_active;
#define MINICAM_EASING_SLOWFASTSLOW 2
extern "C" void GameCameraMakeMiniCut3(u32, f32, i32, i32, i32, void *, i32, NUVEC *, f32, f32, f32, f32, f32, f32, f32, i32, NUGSPLINE *,
                                       i8, i8);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct minicut_part_s {
    u8 pad00[0x20];
    NUVEC *resolved_position; // 0x20
    NUVEC position;           // 0x24
    f32 distance;             // 0x30
    u16 pitch;                // 0x34
    u16 yaw;                  // 0x36
    u16 roll;                 // 0x38
    u8 pad3a[0x2];
    f32 duration;      // 0x3c
    f32 field_of_view; // 0x40
} MINICUT_PART;

typedef struct minicut_s {
    u8 pad00[0x910];
    f32 blend_in;       // 0x910
    f32 tracking_speed; // 0x914
    f32 blend_out;      // 0x918
    f32 hold_time;      // 0x91c
    u8 pad920[0x166c];
    MINICUT_PART *parts; // 0x1f8c
    i32 part_count;      // 0x1f90
    u8 played;           // 0x1f94
    u8 pad1f95[0x13];
    f32 end_time; // 0x1fa8
} MINICUT;

void GizMiniCut_Play(MINICUT *cut) {
    i32 i;
    for (i = 0; i < cut->part_count; ++i) {
        MINICUT_PART *part = &cut->parts[i];
        NUVEC position;
        u32 flags;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = part->distance;
        NuVecRotateX(&position, &position, part->pitch);
        NuVecRotateY(&position, &position, part->yaw);
        ((NuVecAdd_fn)NuVecAdd)(&position, &position, part->resolved_position);
        flags = 0x8f;
        if (i == 0) {
            flags = 0x28f;
        }
        if (i == cut->part_count - 1) {
            flags |= 0x400;
        }
        if (part->duration >= 0.0f) {
            flags |= 0x800;
        }
        if (part->field_of_view > 0.0f) {
            flags |= 0x1000;
        }
        GameCameraMakeMiniCut3(flags, part->distance, part->pitch, part->yaw, part->roll, part->resolved_position, 0, &position,
                               cut->blend_in, cut->blend_out, cut->tracking_speed, cut->hold_time, part->duration, part->field_of_view,
                               cut->end_time, 0, NULL, -1, MINICAM_EASING_SLOWFASTSLOW);
        if (editor_active == 0) {
            cut->played = 1;
        }
    }
}
