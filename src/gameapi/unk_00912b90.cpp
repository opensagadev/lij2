// from lij1 gameapi/unk_005e3290.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_s NUHSPECIAL;
struct nuinstanim_s;
struct GAMEANIMSET_s;

typedef struct GAMEANIMOBJ_s {
    struct GAMEANIMOBJ_s *next;  // 0x0
    nuhspecial_s special;        // 0x4
    nuinstanim_s *instance_anim; // 0x10

    union {
        u16 serialized_flags; // 0x20, as the .giz file has them
        u8 flags20;           // 0x20

        struct {
            u16 f0 : 3;
            u16 check_visibility : 1; // bit 3
            u16 f4 : 12;
        };
    };

    u8 pad16[0x2];
    f32 start_frame; // 0x18
    f32 end_frame;   // 0x1c
    u8 pad20[0x2];
    u16 no_visi_test : 1; // 0x22
    u8 pad24[0x4];
} GAMEANIMOBJ;

typedef struct GAMEANIMSET_s {
    u8 pad00[0x6];

    union {
        u16 flags;    // 0x0a: 1, 2 stop requested, 4 active, 8 stopped
        u8 flags_low; // 0x0a

        struct {
            u16 playing : 1;
            u16 stopped : 1;
            u16 in_active_list : 1;
        };
    };

    u8 pad08[0xc];
    i32 state; // 0x14
    u8 pad18[0x4];
    GAMEANIMOBJ *objects; // 0x1c
} GAMEANIMSET;

typedef struct nuinstanim_s {
    u8 pad00[0x4c];
    f32 ltime; // 0x4c

    union {
        u32 flags; // 0x50, 1 playing

        struct {
            u32 playing : 1;
            u32 b1 : 1;
            u32 b2 : 1;
            u32 repeating : 1; // bit 3
        };
    };

    u8 pad54[0x4];
} NUINSTANIM;

extern i32 g_unk01061784;
void NuSpecialSetNoVisiTest(nuhspecial_s *special, i32 enabled);
extern "C" i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

void FUN_00912b90(GAMEANIMSET *set) {
    GAMEANIMOBJ *obj;

    if (g_unk01061784 != 0) {
        for (obj = set->objects; obj != NULL; obj = obj->next) {
            NuSpecialSetNoVisiTest(&obj->special, obj->no_visi_test);
        }
    }
}

void FUN_00912bd0(struct GameAnimSetIndy *set_) {
    GAMEANIMSET *set = (GAMEANIMSET *)set_;
    GAMEANIMOBJ *obj;
    i32 at_end = 1;
    i32 at_start = 1;
    f32 dir;

    if (set->flags & 4) {
        return;
    }
    for (obj = set->objects; obj != NULL; obj = obj->next) {
        if (obj->instance_anim == NULL) {
            continue;
        }
        if (obj->check_visibility && !NuSpecialGetVisibilityFn(&obj->special)) {
            continue;
        }
        dir = obj->start_frame > obj->end_frame ? -1.0f : 1.0f;
        if (obj->end_frame * dir > obj->instance_anim->ltime * dir) {
            at_end = 0;
        }
        if (obj->start_frame * dir < obj->instance_anim->ltime * dir) {
            at_start = 0;
        }
    }
    set->state = 0;
    if (at_end) {
        set->state = 2;
    } else if (!at_start) {
        set->state = 4;
    }
}
