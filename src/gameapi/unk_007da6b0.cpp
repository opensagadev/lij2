// from lij1 gameapi/unk_005a7ef0.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct BTWorld_s;
struct nupad_s;
struct BTWorld_s;
struct nupad_s;
struct nuvec_s;

typedef struct GIZMO_s {
    void *object; // 0x0
    u8 pad04[0x2];
    u8 type_id; // 0x6
    u8 pad07;
} GIZMO;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);
f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
struct GameObject_s;

typedef struct GIZOBSTACLE_s {
    u8 pad00[0x7c];
    nuvec_s position; // 0x7c
    u8 pad88[0xc];
    nuvec_s v28; // 0x94
    u8 pada0[0x50];
    f32 f6c; // 0xf0
    u8 padf4[0x4];
    f32 f74; // 0xf8
    u8 padfc[0x60];

    union {
        u32 flags; // 0xc4

        struct {
            u32 active : 1;            // bit 0
            u32 visible : 1;           // bit 1
            u32 techno_controlled : 1; // bit 2
            u32 push_controlled : 1;   // bit 3
            u32 b4 : 7;
            u32 b11 : 1; // bit 11
            u32 b12 : 1;
            u32 stay_open : 1; // bit 13
            u32 stay_shut : 1; // bit 14
            u32 b15 : 1;       // bit 15
            u32 b16 : 1;       // bit 16
            u32 b17 : 1;       // bit 17
            u32 b18 : 1;       // bit 18
            u32 b19 : 1;       // bit 19
            u32 b20 : 1;       // bit 20
            u32 b21 : 1;
            u32 b22 : 1; // bit 22
        };
    };
} GIZOBSTACLE;

struct Unk_GameObject112c {
    nupad_s *pad; // 0x0
    u8 pad04[0x58];
};

struct GameObject_s {
    u8 pad00[0x14];
    nuvec_s position; // 0x14
    u8 pad20[0x7c];
    char b24c; // 0x9c
    u8 pad9d[0x17cb];
    Unk_GameObject112c *p112c; // 0x1868
    u8 pad186c[0x47c];
    f32 radius; // 0x1ce8
    u8 pad1cec[0x304];
    nuvec_s v80; // 0x1ff0
};

struct GIZMO_s;

struct WORLDINFO_s {
    u8 pad00[0x4780];
    struct GIZOBSTACLESYS_s *giz_obstacle_sys; // 0x4780
    u8 pad4784[0xbac];
};

extern "C" WORLDINFO_s *WORLD;

typedef struct GIZOBSTACLESYS_s {
    GIZOBSTACLE *obstacles; // 0x0
    u8 pad04[0x4];
    u16 count; // 0x8
    u8 pad0a[0xa];
} GIZOBSTACLESYS;

typedef struct bolt {
    u8 pad00[0x4];
    struct GameObject_s *owner; // 0x4
    u8 pad08[0x80];
    nuvec_s position; // 0x88
    u8 pad94[0x18];
    nuvec_s direction; // 0xac
    u8 padb8[0x4f];
    u8 type_id; // 0x107
} bolt;

typedef struct OBSTACLEGIZMOSET_s {
    u8 pad00[0x4];
    GIZMO **gizmos; // 0x4
    u8 pad08[0x4];
    u16 count; // 0xc
    u8 pad0e[0x2];
} OBSTACLEGIZMOSET;

struct BoltTypeKw_s;

typedef struct bolt_s {
    struct BoltTypeKw_s *type; // 0x0
    struct BoltObj_s *owner;   // 0x4
    u8 pad08[0x80];
    NUVEC position; // 0x88
    u8 pad94[0x72];
    u8 active;  // 0x106
    u8 type_id; // 0x107
    u8 pad108[0x38];
} BOLT;

struct BoltTypeKw_s {
    u8 pad00[0x1c];
    f32 radius; // 0x1c
    u8 pad20[0x1c];
    u8 damage; // 0x3c
    u8 pad3d[0x23];
    u64 flags; // 0x60
    u8 pad68[0x40];
};

struct BoltTypeIndy *FUN_00860550(int, struct WORLDINFO_s *);
typedef BoltTypeKw_s *(*FUN_00860550_fn)(i32 id, BTWorld_s *world);

extern "C" GameObject_s *player;
i32 GizObstacles_Hit(void *world, GIZOBSTACLE *obstacle, nuvec_s *position, i32 player, i32 unk);

typedef struct BOLT_5aa4f0 {
    u8 pad00[0x4];
    struct GameObject_s *owner; // 0x4
    u8 pad08[0x80];
    nuvec_s position; // 0x88
    u8 pad94[0x18];
    nuvec_s direction; // 0xac
    u8 padb8[0x4f];
    u8 type_id; // 0x107
} BOLT_5aa4f0;

i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);

u64 Cheats_CheckFlags(u64);
typedef u32 (*Cheats_CheckFlags_fn)(u32 flags);

void FUN_007f5260(void *);
typedef void (*FUN_007f5260_fn)(nupad_s *pad, float strength, i32);

void GameCam_HitJudder(void);

void FUN_00862f10(struct MagicBoltIndy *, struct nuvec_s *, struct nuvec_s *, unsigned char *);
typedef void (*FUN_00862f10_fn)(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *processed);

struct GizForceBoltSys {
    u8 pad00[0xc];
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points); // 0xc
};

extern struct BoltSysIndy *g_unk00ecb160;

i32 GizObstacles_BoltHit(void *world, void *set_ptr, GameObject_s *attacker, nuvec_s *points, i32 point_count, f32 radius, nuvec_s *minimum,
                         nuvec_s *maximum, BOLT_5aa4f0 *bolt, i32 hit_type, u8 *hit_flags) {
    OBSTACLEGIZMOSET *set = (OBSTACLEGIZMOSET *)set_ptr;
    GIZOBSTACLE *nearest = NULL;
    f32 nearest_distance = 1e9f;
    if (set != NULL) {
        for (i32 i = 0; i < set->count; i++) {
            GIZOBSTACLE *obstacle = (GIZOBSTACLE *)set->gizmos[i]->object;
            if (!obstacle->visible || !obstacle->active || obstacle->b18) {
                continue;
            }
            if (maximum->x < obstacle->v28.x - obstacle->f6c || minimum->x > obstacle->v28.x + obstacle->f6c ||
                maximum->z < obstacle->v28.z - obstacle->f6c || minimum->z > obstacle->v28.z + obstacle->f6c ||
                maximum->y < obstacle->v28.y - obstacle->f6c || minimum->y > obstacle->f6c + obstacle->v28.y) {
                continue;
            }
            for (i32 j = point_count - 1; j >= 0; j--) {
                if (!SphereSphereOverlap(&obstacle->v28, obstacle->f6c, &points[j], radius)) {
                    continue;
                }
                f32 distance = NuVecDistSqr(attacker ? &attacker->v80 : &points[j], &obstacle->v28, 0);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = obstacle;
                }
                break;
            }
        }
        if (nearest != NULL) {
            if (hit_type != 2 && hit_type != 7 && bolt != NULL) {
                ((FUN_00860550_fn)FUN_00860550)(bolt->type_id, (BTWorld_s *)WORLD);
                ((Cheats_CheckFlags_fn)Cheats_CheckFlags)(2);
            }
            BoltTypeKw_s *type = ((FUN_00860550_fn)FUN_00860550)(bolt->type_id, (BTWorld_s *)world);
            if (GizObstacles_Hit(world, nearest, &bolt->position, bolt->owner != NULL ? bolt->owner->b24c : -1, type->damage)) {
                if (attacker != NULL) {
                    ((FUN_007f5260_fn)FUN_007f5260)(attacker->p112c->pad, 0.4f, 0);
                    GameCam_HitJudder();
                }
            } else {
                nuvec_s normal;
                NuVecSub(&normal, &nearest->v28, &bolt->position);
                NuVecNorm(&normal, &normal);
                ((FUN_00862f10_fn)FUN_00862f10)((bolt_s *)bolt, &bolt->direction, &normal, hit_flags);
            }
            if ((*(GizForceBoltSys **)&g_unk00ecb160)->stop_targeting != NULL) {
                (*(GizForceBoltSys **)&g_unk00ecb160)->stop_targeting(attacker, points);
            }
            return 1;
        }
    }
    return 0;
}
