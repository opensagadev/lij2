// from lb1 gameapi/gizflock_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct nugscn_s;
struct nugscn_s;
int NuStrCmp(const char *a, const char *b);

struct nuspecial_s;

struct nuhspecial_s {
    struct nugscn_s *scene;      // 0x0
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x205c];
    struct sGizFlockSys *gizflock_sys; // 0x205c
    u8 pad2060[0x3368];
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

typedef struct sGizFlock {
    char name[0x10]; // 0x0
    u8 pad10[0xac];
    nuhspecial_s special; // 0xbc
    f32 anim_speed;       // 0xc8
    u8 padcc[0x120];
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
    nugscn_s *scene; // 0x0
    f32 anim_speed;  // 0x4
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
    GIZFLOCK *flocks; // 0x0
    u16 count;        // 0x4
    u8 pad06[0x6];
    GIZFLOCK *dyn_flocks; // 0xc
    u16 dyn_count;        // 0x10
    u8 pad12[0x22];
    GIZFLOCKEXTRASCENE extras[5]; // 0x34
    u8 extra_count;               // 0x5c
    u8 pad5d[0x7];
};

struct Ent006662d0 {
    u8 pad00[0x20];
    char name[0x40]; // 0x20
    u8 pad60[0x40];
};

struct List006662d0 {
    u8 pad00[0x18];
    Ent006662d0 *a; // 0x18
    u16 a_count;    // 0x1c
    u8 pad1e[0xa];
    Ent006662d0 *b; // 0x28
    u16 b_count;    // 0x2c
    u8 pad2e[0x2];
};

GIZFLOCK *FUN_0093ca80(const char *name) {
    WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
    sGizFlockSys *sys;
    if (wi == NULL || (sys = *(sGizFlockSys **)((char *)wi + 0x205c)) == NULL) {
        return NULL;
    }
    i32 i;
    for (i = 0; i < sys->count; i++) {
        if (NuStrCmp(sys->flocks[i].name, name) == 0) {
            return &sys->flocks[i];
        }
    }
    for (i = 0; i < sys->dyn_count; i++) {
        if (NuStrCmp(sys->dyn_flocks[i].name, name) == 0) {
            return &sys->dyn_flocks[i];
        }
    }
    return NULL;
}

struct sGizFlockAntinode *GizFlock_FindAntinodeByName(char *name) {
    WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
    List006662d0 *l;
    i32 i;
    if (wi != 0) {
        l = *(List006662d0 **)((char *)wi + 0x205c);
        if (l != 0) {
            for (i = 0; i < l->a_count; i++) {
                if (NuStrCmp(l->a[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->a[i];
                }
            }
            for (i = 0; i < l->b_count; i++) {
                if (NuStrCmp(l->b[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->b[i];
                }
            }
            return 0;
        }
    }
    return 0;
}

i32 GizFlock_FindExtraSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name, f32 *anim_speed) {
    sGizFlockSys *sys;
    i32 i;

    if (world == NULL || (sys = world->gizflock_sys) == NULL || special == NULL) {
        return 0;
    }
    for (i = 0; i < sys->extra_count; i++) {
        nugscn_s *scene = sys->extras[i].scene;
        if (NuSpecialFind(scene, special, name, 1)) {
            *anim_speed = sys->extras[i].anim_speed;
            return 1;
        }
    }
    return 0;
}
