// from lb1 batman/unk_004fbc90.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct GIZMOBLOWUP_s;
struct GIZTURRET_s;
struct GameObject_s;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GIZTURRET_s;
struct GIZMOBLOWUP_s;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern WORLDINFO_s *WORLD;

i32 GizObstacles_Hit(void *world, struct GIZOBSTACLE_s *obstacle, nuvec_s *position, i32 player, i32 unk);

i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage);

extern i32 lb1_fn_GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a, GameObject_s *b, i32 c);

void FUN_008097d0(void *obj, void *pos, void *dir, u8 type) {
    if (obj != NULL) {
        switch (type) {
            case 1:
                lb1_fn_GizmoBlowupBlowup((GIZMOBLOWUP_s *)obj, 1, 0x0b, 1, 0, 1);
                break;
            case 2:
                GizTurrets_Hit(WORLD, (GIZTURRET_s *)obj, (nuvec_s *)pos, (i32)dir, -1);
                break;
            case 3:
                GizObstacles_Hit(WORLD, (struct GIZOBSTACLE_s *)obj, (nuvec_s *)pos, (i32)dir, -1);
                break;
        }
    }
}
