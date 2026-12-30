// from lb1 gameapi/unk_00603a30.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "gameanim_unk.h"
#include <stddef.h>

struct GameAnimSpecialIndy {
    u8 pad00[0x24];
    i32 special[3]; // 0x24, the handle
};

// Indy 2 keeps the special handle and the flags in an object of its own.
struct GameAnimObjectIndy {
    u8 pad00[0x18];
    GameAnimSpecialIndy *special_owner; // 0x18
    u8 pad1c[0x28 - 0x1c];
    u8 flags; // 0x28
};

struct GameAnimLinkIndy {
    void *unk0;
    GameAnimLinkIndy *next;     // 0x04
    GameAnimObjectIndy *object; // 0x08
    f32 start_frame;            // 0x0c
    f32 end_frame;              // 0x10
};

void GameAnimSet_GetFrameRangeUnk00912cb0(GAMEANIMSET *set) {
    GameAnimLinkIndy *obj;

    if (set != NULL) {
        set->min_frame = 1000000000.0f;
        obj = (GameAnimLinkIndy *)set->objects;
        set->max_frame = 1.0f;
        set->animated_count = 0;
        for (; obj != NULL; obj = obj->next) {
            if ((obj->object->flags & 0x10) != 0) {
                if (obj->start_frame < set->min_frame) {
                    set->min_frame = obj->start_frame;
                }
                if (obj->end_frame > set->max_frame) {
                    set->max_frame = obj->end_frame;
                }
                set->animated_count++;
            }
        }
        if (set->animated_count == 0) {
            set->max_frame = set->min_frame = 0.0f;
        }
    }
}

void GameAnimSet_RemoveObject(GAMEANIMSET *set, GAMEANIMOBJ *object, i32 unk);

// from lij1 gameapi/unk_005e3290.cpp
#include <xmmintrin.h>
struct GIZMOSYS_s;
struct nugscn_s;
struct GIZMOSYS_s;
struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_sLij1 {
    nugscn_s *scene;      // 0x0
    nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_sLij1 NUHSPECIALLij1;
struct nuinstanim_s;
struct GAMEANIMSET_sLij1;

typedef struct GAMEANIMOBJ_sLij1 {
    struct GAMEANIMOBJ_sLij1 *next; // 0x0
    nuhspecial_sLij1 special;       // 0x4
    nuinstanim_s *instance_anim;    // 0x10
    u8 pad14[0x4];
    f32 start_frame; // 0x18
    f32 end_frame;   // 0x1c

    union {
        u16 serialized_flags; // 0x20, as the .giz file has them
        u8 flags20;           // 0x20

        struct {
            u16 f0 : 3;
            u16 check_visibility : 1; // bit 3
            u16 f4 : 12;
        };
    };

    u8 pad22[0x6];
} GAMEANIMOBJLij1;

typedef struct GAMEANIMSET_sLij1 {
    u8 pad00[0x8];
    u8 object_count; // 0x8
    u8 pad09[0x13];
    GAMEANIMOBJLij1 *objects; // 0x1c
} GAMEANIMSETLij1;

typedef struct nuinstanim_s {
    u8 pad00[0x4c];
    f32 ltime; // 0x4c
    u8 pad50[0x8];
} NUINSTANIM;

GAMEANIMOBJLij1 *GameAnimSet_AddObject(GAMEANIMSETLij1 *set, nuhspecial_sLij1 *sp, f32 start, f32 end, i32 append, i32 update_range);
int FUN_007df0f0(struct nugscn_s *, struct nuhspecial_s *, char *, int, struct GIZMOSYS_s *, char *, char *);
typedef i32 (*FUN_007df0f0_fn)(nugscn_s *scene, nuhspecial_sLij1 *special, char *name, i32 report, GIZMOSYS_s *ptr, char *prefix,
                               char *suffix);

// from lb1 gameapi/unk_00603a30.cpp
#include <string.h>
typedef struct GAMEANIMOBJPOOL_sLb1 GAMEANIMOBJPOOLLb1;
typedef struct GAMEANIMSYS_sLb1 GAMEANIMSYSLb1;
struct nugscn_s;
struct nuspecial_s;

typedef struct nulistlnk_sLb1 {
    u8 pad00[0x1f84];
    struct nulistlnk_sLb1 *next; // 0x1f84
} NULISTLNKLb1;

struct nuhspecial_sLb1 {
    struct nugscn_s *scene;      // 0x0
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct nuinstanim_sLb1;
struct GAMEANIMSET_sLb1;

typedef struct GAMEANIMOBJ_sLb1 {
    u8 pad00[0x4];
    struct GAMEANIMOBJ_sLb1 *next;  // 0x4
    nuhspecial_sLb1 special;        // 0x8
    nuinstanim_sLb1 *instance_anim; // 0x14
    void *animation;                // 0x18
    f32 start_frame;                // 0x1c
    f32 end_frame;                  // 0x20

    union {
        u16 serialized_flags; // 0x20, as the .giz file has them
        u8 flags20;           // 0x20

        struct {
            u16 f0 : 3;
            u16 check_visibility : 1; // bit 3
            u16 f4 : 12;
        };
    };

    u16 no_visi_test : 1; // 0x26
    void *object_data;    // 0x28
} GAMEANIMOBJLb1;

typedef struct GAMEANIMSET_sLb1 {
    NULISTLNKLb1 links; // 0x0
    u8 object_count;    // 0x8
    u8 animated_count;  // 0x9

    union {
        u16 flags;    // 0x0a: 1, 2 stop requested, 4 active, 8 stopped
        u8 flags_low; // 0x0a

        struct {
            u16 playing : 1;
            u16 stopped : 1;
            u16 in_active_list : 1;
        };
    };

    u8 pad0c[0xc];
    i32 state;                // 0x18
    GAMEANIMOBJPOOLLb1 *pool; // 0x1c
    GAMEANIMSYSLb1 *system;   // 0x20
    GAMEANIMOBJLb1 *objects;  // 0x24
} GAMEANIMSETLb1;

typedef struct nuinstanim_sLb1 {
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
} NUINSTANIMLb1;

f32 FUN_00913650(struct GameAnimSetIndy *set_) {
    GAMEANIMSETLb1 *set = (GAMEANIMSETLb1 *)set_;
    GAMEANIMOBJLb1 *obj;

    if (set != NULL) {
        for (obj = set->objects; obj != NULL; obj = obj->next) {
            if (obj->instance_anim != NULL) {
                return obj->instance_anim->ltime;
            }
        }
    }
    return 0.0f;
}

// from lb1 gameapi/unk_00603a30.cpp
typedef struct GAMEANIMOBJPOOL_sLb1_913810 GAMEANIMOBJPOOLLb1_913810;
typedef struct GAMEANIMSYS_sLb1_913810 GAMEANIMSYSLb1_913810;
struct nugscn_s;
struct nuspecial_s;

typedef struct nulistlnk_sLb1_913810 {
    u8 pad00[0x1f84];
    struct nulistlnk_sLb1_913810 *next; // 0x1f84
} NULISTLNKLb1_913810;

struct nuhspecial_sLb1_913810 {
    struct nugscn_s *scene;      // 0x0
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct nuinstanim_sLb1_913810;
struct GAMEANIMSET_sLb1_913810;

typedef struct GAMEANIMOBJ_sLb1_913810 {
    u8 pad00[0x4];
    struct GAMEANIMOBJ_sLb1_913810 *next;  // 0x4
    nuhspecial_sLb1_913810 special;        // 0x8
    nuinstanim_sLb1_913810 *instance_anim; // 0x14
    void *animation;                       // 0x18
    f32 start_frame;                       // 0x1c
    f32 end_frame;                         // 0x20

    union {
        u16 serialized_flags; // 0x20, as the .giz file has them
        u8 flags20;           // 0x20

        struct {
            u16 f0 : 3;
            u16 check_visibility : 1; // bit 3
            u16 f4 : 12;
        };
    };

    u16 no_visi_test : 1; // 0x26
    void *object_data;    // 0x28
} GAMEANIMOBJLb1_913810;

typedef struct GAMEANIMSET_sLb1_913810 {
    NULISTLNKLb1_913810 links; // 0x0
    u8 object_count;           // 0x8
    u8 animated_count;         // 0x9

    union {
        u16 flags;    // 0x0a: 1, 2 stop requested, 4 active, 8 stopped
        u8 flags_low; // 0x0a

        struct {
            u16 playing : 1;
            u16 stopped : 1;
            u16 in_active_list : 1;
        };
    };

    u8 pad0c[0xc];
    i32 state;                       // 0x18
    GAMEANIMOBJPOOLLb1_913810 *pool; // 0x1c
    GAMEANIMSYSLb1_913810 *system;   // 0x20
    GAMEANIMOBJLb1_913810 *objects;  // 0x24
} GAMEANIMSETLb1_913810;

typedef struct nuinstanim_sLb1_913810 {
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
} NUINSTANIMLb1_913810;

f32 FUN_00913810(struct GameAnimSetIndy *set_) {
    GAMEANIMSETLb1_913810 *set = (GAMEANIMSETLb1_913810 *)set_;
    GAMEANIMOBJLb1_913810 *obj;
    f32 ratio = 0.0f;

    if (set != NULL) {
        for (obj = set->objects; obj != NULL; obj = obj->next) {
            if (obj->instance_anim != NULL) {
                if (obj->start_frame == obj->end_frame) {
                    ratio = 1.0f;
                } else {
                    ratio = (obj->instance_anim->ltime - obj->start_frame) / (obj->end_frame - obj->start_frame);
                    if (ratio > 1.0f) {
                        ratio = 1.0f;
                    } else if (ratio < 0.0f) {
                        ratio = 0.0f;
                    }
                }
                break;
            }
        }
    }
    return ratio;
}

void *FUN_009141a0(void *set, void *scene, char *name, f32 a, f32 b, i32 c, void *ptr, char *prefix, char *suffix, i32 d) {
    nuhspecial_sLij1 special;
    if (set && ((FUN_007df0f0_fn)FUN_007df0f0)((nugscn_s *)scene, &special, name, 1, (GIZMOSYS_s *)ptr, prefix, suffix)) {
        return GameAnimSet_AddObject((GAMEANIMSETLij1 *)set, &special, a, b, c, d);
    }
    return 0;
}

void GameAnimSet_RemoveAllObjects(GAMEANIMSET *set) {
    if (set != NULL) {
        while (set->objects != NULL) {
            GameAnimSet_RemoveObject(set, set->objects, 0);
        }
    }
}

int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

void GameAnimSet_RemoveSpecial(GAMEANIMSET *set, nuhspecial_s *special) {
    if (set == NULL || special == NULL) {
        return;
    }
    for (GameAnimLinkIndy *link = (GameAnimLinkIndy *)set->objects; link != NULL; link = link->next) {
        GameAnimObjectIndy *object = link->object;
        if (NuSpecialCompare((nuhspecial_s *)&object->special_owner->special, special) != 0) {
            GameAnimSet_RemoveObject(set, (GAMEANIMOBJ *)link, 1);
            return;
        }
    }
}
