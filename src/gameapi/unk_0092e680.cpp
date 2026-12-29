// from lij1 gameapi/unk_0063ac10.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct GIZMO_s;

typedef struct GIZMO_s {
    void *object; // 0x0
    u8 pad04[0x4];
} GIZMO;

typedef i32 (*GIZMOGETOUTPUTFN)(GIZMO *gizmo, i32 output, i32 mode);
typedef char *(*GIZMOGETOUTPUTNAMEFN)(GIZMO *gizmo, i32 output);
typedef void (*GIZMOACTIVATEFN)(GIZMO *gizmo, i32 active);
typedef i32 (*GIZMOACTIVATEREVFN)(GIZMO *gizmo, i32 reverse, i32 query);
typedef void (*GIZMOSETVISIBILITYFN)(GIZMO *gizmo, i32 visible);

typedef struct GIZTURRET_s {
    u8 pad00[0x131];
    u8 shots; // 0x131
    u8 fired; // 0x132
    u8 pad133[0x6b];
    u16 b0 : 1;      // 0x19e
    u16 active : 1;  // 0x19e
    u16 visible : 1; // 0x19e
    u16 b3 : 1;      // 0x19e
    u16 b4 : 1;      // 0x19e
    u16 b5 : 1;      // 0x19e
    u16 b6 : 1;      // 0x19e
    u16 b7 : 1;      // 0x19e
    u16 b8 : 1;      // 0x19e
    u16 b9 : 1;      // 0x19e
    u16 b10 : 1;     // 0x19e
    u16 b11 : 1;     // 0x19e
    u16 b12 : 1;     // 0x19e
    u16 b13 : 1;     // 0x19e
} GIZTURRET_s;

i32 GizTurret_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    GIZTURRET_s *turret = (GIZTURRET_s *)gizmo->object;
    switch (output) {
        case 0:
            if (turret->b4 || turret->b5) {
                return 1;
            }
            break;
        case 1:
            if (turret->b7) {
                return 1;
            }
            break;
        case 2:
            if (turret->fired >= turret->shots) {
                return 1;
            }
            break;
    }
    return 0;
}
