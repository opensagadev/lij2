// from lij1 gameapi/techno_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
struct nuvec_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

extern i32 g_unk0096049c;

typedef struct GIZMO_s {
    void *object; // 0x0
    u8 pad04[0x4];
} GIZMO;

typedef i32 (*GIZMOGETOUTPUTFN)(GIZMO *gizmo, i32 output, i32 mode);
typedef char *(*GIZMOGETOUTPUTNAMEFN)(GIZMO *gizmo, i32 output);
typedef void (*GIZMOACTIVATEFN)(GIZMO *gizmo, i32 active);
typedef i32 (*GIZMOACTIVATEREVFN)(GIZMO *gizmo, i32 reverse, i32 query);
typedef void (*GIZMOSETVISIBILITYFN)(GIZMO *gizmo, i32 visible);
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
extern i32 g_unk00ec6e80;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;
extern i32 HIGHGAMEOBJECT;
extern struct GameObject_s Obj[];

char *FindGameObjectByOwner(i32 a, char *skip, i32 c) {
    if (g_unk00ec6e80 == -1 || g_unk00ec6e84 == -1 || g_unk00ec6e88 == -1) {
        return 0;
    }
    char *obj = (*(char **)&Obj);
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x22d0) {
        u32 fl = *(u32 *)(obj + 0x4c);
        if ((fl & 1) && (fl & 0x2000) && skip != obj) {
            i8 id = *(i8 *)(obj + 0x9db);
            if (id != -1 && (id == g_unk00ec6e80 || id == g_unk00ec6e84 || id == g_unk00ec6e88) && *(i32 *)(obj + 0x830) == a) {
                return obj;
            }
            if (c != 0 && *(i32 *)(obj + 0x20c) == c && g_unk0096049c != -1 && id == g_unk0096049c) {
                return obj;
            }
        }
    }
    return 0;
}

struct GIZMO_s;

typedef struct GRAPPLE_s {
    u8 pad00[0x4e];
    u16 active : 1;     // 0x4e
    u16 visible : 1;    // 0x4e
    u16 disabled : 1;   // 0x4e
    u16 reversed : 1;   // 0x4e
    u16 b4 : 1;         // 0x4e
    u16 no_special : 1; // 0x4e
    u16 b6 : 2;         // 0x4e
    u16 b8 : 8;         // 0x4e
    u8 pad50[0x4c];
    nuvec_s hook_position; // 0x9c
    u8 pada8[0x14];
    f32 rope_length; // 0xbc
    u8 padc0[0xe0];
    nuvec_s target_rope_points[6]; // 0x1a0
    u8 pad1e8[0x1c];
    struct GIZMO_s *gizmo; // 0x204
} GRAPPLE;

i32 FindGameObjectByOwner(GRAPPLE *grapple, i32 a, i32 b);

void Grapple_ResetRopePoints(GRAPPLE *grapple) {
    f32 segment_length = grapple->rope_length / 6.0f;
    for (i32 i = 0; i < 6; i++) {
        grapple->target_rope_points[i].x = grapple->hook_position.x;
        grapple->target_rope_points[i].y = grapple->hook_position.y - (segment_length * (f32)i + segment_length);
        grapple->target_rope_points[i].z = grapple->hook_position.z;
    }
}

i32 Grapple_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
    if (!grapple->visible || !grapple->active) {
        return 0;
    }
    switch (output) {
        default:
            return 1;
        case 1:
            if (FindGameObjectByOwner(grapple, 0, 0)) {
                return 1;
            }
            break;
        case 2:
            if (FindGameObjectByOwner(grapple, 0, 0)) {
                return 1;
            }
            break;
    }
    return 0;
}
