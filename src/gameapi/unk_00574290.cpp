// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;

struct Unk_GameObject54_24 {
    u8 pad00[0x164];
    f32 tiptoe_speed; // 0x164
    f32 walk_speed;   // 0x168
    f32 run_speed;    // 0x16c
    u8 pad170[0xc8];
};

struct Unk_GameObject54 {
    u8 pad00[0x2c];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

struct GameObject_s {
    u8 pad00[0x1d44];
    nuvec_s target_velocity; // 0x1d44
    u8 pad1d50[0x280];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x4];
    nuvec_s position; // 0x1fd8
    u8 pad1fe4[0xc];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x1c];
    f32 scale; // 0x2018
    u8 pad201c[0x150];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad2170[0x7a8];
    GameObject_s *force_target; // 0x2918
    u8 pad291c[0x2f];
    char character_context; // 0x294b
    u8 pad294c[0xa38];

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    u8 pad3388[0x144];
    f32 hover_height_override; // 0x34cc
    u8 pad34d0[0xe8];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct KEEP_SCREEN_PLANE {
    // size 0x18
    NUVEC point;
    NUVEC normal; // 0xc
} KEEP_SCREEN_PLANE;

extern KEEP_SCREEN_PLANE PlayPlane[6];

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;

float NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);

typedef struct LEVELDATA_s {
    u8 pad00[0x68];
    u32 flags; // 0x68
    u8 pad6c[0xa0];
    f32 hover_height; // 0x10c
    u8 pad110[0x40];
} LEVELDATA;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern WORLDINFO_s *WORLD;
extern i32 lb1_var_009cb0c0;
struct WORLDINFO_s;
struct JPad;
struct JGameChar;
struct JCharData;
struct JObj;

struct JPad {
    u8 pad00[0x28];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2c];
};

struct JGameChar {
    u8 pad00[0x164];
    f32 tiptoe_speed; // 0x168
    f32 walk_speed;   // 0x16c
    f32 run_speed;    // 0x170
    u8 pad174[0xc];
    f32 unknown_bc; // 0x17c
    u8 pad180[0xb8];
};

struct JCharData {
    u8 pad00[0x2c];
    JGameChar *game_character; // 0x2c
    u8 pad30[0x18];
};

struct JObj {
    u8 pad00[0x14];
    nuvec_s position; // 0x14
    u8 pad20[0x800];
    JObj *force_target; // 0x820
    u8 pad824[0x30];
    u8 character_context; // 0x854
    u8 pad855[0xedf];
    JPad *pad; // 0x1734
    u8 pad1738[0x304];
    u32 flags_130c; // 0x1a3c
    u8 pad1a40[0x304];
    nuvec_s target_velocity; // 0x1d44
    u8 pad1d50[0x12c];
    f32 hover_height_override; // 0x1e7c
    u8 pad1e80[0x150];
    JCharData *character_data; // 0x1fd0
    u8 pad1fd4[0x1c];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x130];
    f32 unknown_1dc; // 0x212c
    f32 unknown_1e0; // 0x2130
};

extern GameObject_s *Player[8];

i32 FUN_00574290(JObj *object) {
    if (object->character_context == 0x42) {
        return 1;
    }
    if (object->character_context == 0x1c) {
        JObj *holder = object->force_target;
        if (holder != NULL && (holder->flags_130c & 0x100) != 0) {
            return 1;
        }
    }
    return object->character_context == 0x71;
}

struct Unk4c3920World {
    u8 pad00[0x130];
    char *p12c; // 0x130
    u8 pad134[0x8];
};

extern i32 g_unk0105d0fc;
extern GameObject_s *player;
extern GameObject_s *player2;

static __inline f32 Unk4b8940Short(f32 a, f32 b) {
    f32 low = a - b;
    if (low < b) {
        return b - low;
    }
    return 0.0f;
}

struct GameObject_sLb1;

struct GameObject_sLb1 {
    u8 pad00[0x1fc];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x1448];
};

struct nuvec_s;
extern i16 lb1_var_009618d0;

extern "C" f32 lb1_fn_NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
#define ACTION_FALL 5
#define ACTION_FALL2 40
#define ACTION_FALL3 75
#define ACTION_FALL4 76
#define ACTION_EXTRA_FALL 116

i32 IsAFallAnim(i32 animation) {
    if (animation == ACTION_FALL) {
        return 1;
    }
    if (animation == ACTION_FALL2) {
        return 1;
    }
    if (animation == ACTION_FALL3) {
        return 1;
    }
    if (animation == ACTION_FALL4) {
        return 1;
    }
    return animation == ACTION_EXTRA_FALL;
}

extern nuvec_s v000;
extern i16 lb1_var_00961a88;
extern i32 lb1_var_00960498;
extern f32 g_unk01060158;
extern f32 g_unk0105ff1c;
extern f32 g_unk0105ff20;
extern f32 FRAMETIME;
void FUN_008728c0(struct GameObject_s *, struct nuvec_s *);
typedef void (*FUN_008728c0_fn)(char *obj, f32 *out);

struct Unk4b8c10Suit {
    u8 pad00[0x18];
    u32 flags; // 0x18
};

void FUN_005745a0(struct GameObject_s *go_, i32 reset) {
    GameObject_sLb1 *go = (GameObject_sLb1 *)go_;
    char *o = (char *)go;
    nuvec_s delta;
    f32 speed = 0.4f;
    nuvec_s target = v000;
    Unk4b8c10Suit *suit = *(Unk4b8c10Suit **)(o + 0x174c);
    if (suit != NULL && *(u8 *)(o + 0x9db) != 0x4e && *(u8 *)(o + 0x9db) != 0x5b && *(u8 *)(o + 0x9db) != 0x55) {
        if (suit->flags & 0x10) {
            target.y = g_unk0105ff1c;
            speed = 1.5f;
        } else if (suit->flags & 0x40) {
            target.y = g_unk0105ff20;
            speed = 1.5f;
        }
    }
    if (*(u8 *)(o + 0x9db) == 0x44 && (lb1_var_00961a88 == -1 || *(i16 *)(o + 0x9d0) != lb1_var_00961a88) &&
        (lb1_var_009618d0 == -1 || *(i16 *)(o + 0x9d0) != lb1_var_009618d0)) {
        target = *(nuvec_s *)(o + 0x7dc);
    } else if (*(u8 *)(o + 0x9db) == 0x43 && *(u8 *)(o + 0x9dd) == 5) {
        target = *(nuvec_s *)(o + 0x7dc);
    } else if (*(u8 *)(o + 0x9db) == 0x30) {
        ((FUN_008728c0_fn)FUN_008728c0)(o, &target.x);
        reset = 1;
    } else if (*(i8 *)(o + 0x9db) == lb1_var_00960498 && suit != NULL && (suit->flags & 0x40) && *(u8 *)(o + 0x9dd) == 5) {
        target.y = g_unk01060158;
        speed = 1.5f;
    }
#define RENDER (*(nuvec_s *)(o + 0x1c84))
    if (reset != 0) {
        RENDER = target;
        return;
    }
    if (RENDER.x == target.x && RENDER.y == target.y && RENDER.z == target.z) {
        return;
    }
    f32 distance = NuVecDist(&target, &RENDER, &delta);
    f32 step = FRAMETIME * speed;
    if (step >= distance) {
        RENDER = target;
        return;
    }
    lb1_fn_NuVecNorm(&delta, &delta);
    NuVecScale(&delta, &delta, step);
    NuVecAdd(&RENDER, &RENDER, &delta);
}

f32 FUN_00574310(GameObject_s *obj, f32 *out) {
    JObj *o = (JObj *)obj;
    f32 v;
    if (o->hover_height_override != 1000000000.0) {
        v = o->hover_height_override;
    } else {
        if (((LEVELDATA_s *)((Unk4c3920World *)WORLD)->p12c)->hover_height != 0.0f) {
            v = ((LEVELDATA_s *)((Unk4c3920World *)WORLD)->p12c)->hover_height;
        } else {
            v = o->character_data->game_character->unknown_bc;
        }
    }
    if (g_unk0105d0fc != 0 && !(player != 0 && (((JObj *)player)->flags_130c & 0x20)) &&
        !((JObj *)player2 != 0 && (((JObj *)player2)->flags_130c & 0x20))) {
        f32 t = (((JObj *)Player[0])->unknown_1e0 + ((JObj *)Player[1])->unknown_1e0) * (f32)0.6f;
        f32 r = ((JObj *)Player[0])->unknown_1dc + ((JObj *)Player[1])->unknown_1dc;
        f32 hi = r * 3.0;
        r = r * r;
        hi = hi * hi;
        f32 d = NuVecXZDistSqr(&((JObj *)Player[0])->position, &((JObj *)Player[1])->position, 0);
        f32 f;
        if (d < r) {
            f = 1.0f;
        } else if (d < hi) {
            f = 1.0f - (d - r) / (hi - r);
        } else {
            f = 0.0f;
        }
        t *= f;
        f32 h = Unk4b8940Short(v, t);
        if (o == (JObj *)Player[0]) {
            v = v + t;
            if (out != 0) {
                *out = t;
            }
        } else {
            v = v - t;
            if (out != 0) {
                *out = -t;
            }
        }
        v = h + v;
    } else if (out != 0) {
        *out = 0.0f;
    }
    lb1_var_009cb0c0 = 0;
    return v;
}

extern TIMER g_unk0105857c;

i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal, nuvec_s *corrected_point, float normal_offset,
                    float *distance_out);

// from saga-pc legogame/move.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <float.h>
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct SUIT_INITIALIZER_RECORD;
#define CHARACTER_CONTEXT_CLIMB 67
#define CHARACTER_CONTEXT_TIGHTROPE 68
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x84];

    union { // size 0x30

        struct {                           // size 0x30
            NUVEC external_force;          // 0x084
            NUVEC launch_origin;           // 0x090
            NUVEC context_position_offset; // 0x09c
            f32 context_animation_timer;   // 0x0a8
            f32 unknown_770;               // 0x0ac
            u8 unknown_774[0x4];           // 0x0b0
        };

        struct {           // size 0x30
            NUVEC entry;   // 0x084
            NUVEC start;   // 0x090
            NUVEC swing;   // 0x09c
            NUVEC landing; // 0x0a8
        } zipup;           /* the zip-up context: the path from where the player grabbed on to the landing */

        struct {                 // size 0x30
            NUVEC basis[3];      // 0x084
            NUVEC drop_position; // 0x0a8
        } supercarry;            /* the super carry context: the carried blowup's offset basis and where it is put down */

        struct {                // size 0x24
            u8 pad_84[0x20];    // 0x084
            f32 obstacle_timer; // 0x0a4
        } push;                 /* the push context: the time left before the push may restart */
    }; // 0x084

    u8 padb4[0x32];
    i16 context_animation; // 0xe6
    u8 pade8[0x9];
    i8 character_context; // 0xf1
    u8 context_variant;   // 0xf2
    u8 padf3[0x505];
    struct SUIT_INITIALIZER_RECORD *suit; // 0x5f8
    u8 pad5fc[0x18c];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x734];
    PLAYERPACKET player; // 0x734
    u8 padebc[0xdd4];
    NUVEC render_offset; // 0x1c90
} GAMEOBJECT;

typedef struct SUIT_INITIALIZER_RECORD {
    u8 pad00[0xc];
    u16 flags; // 0xc
    u8 pad0e[0xa];
} SUIT_INITIALIZER_RECORD;

#define SUIT_WATER 0x10
#define SUIT_MAGNET 0x40
extern "C" void DrawOffsetCode(GAMEOBJECT *, i32);
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
#define ACTION_JUMP 6
extern "C" f32 MAGNETOFFSET;

void DrawOffsetCode(GAMEOBJECT *object, i32 reset) {
    NUVEC target = v000;
    NUVEC delta;
    f32 distance;
    f32 step;

    if (object->player.suit != NULL) {
        if ((object->player.suit->flags & SUIT_WATER) != 0) {
            target.y = 0.0076f;
        } else if ((object->player.suit->flags & SUIT_MAGNET) != 0) {
            target.y = MAGNETOFFSET;
        }
    }
    if (object->player.character_context == CHARACTER_CONTEXT_TIGHTROPE && object->player.context_animation != ACTION_JUMP &&
        object->player.context_animation != ACTION_FALL) {
        target = object->player.context_position_offset;
    } else if (object->player.character_context == CHARACTER_CONTEXT_CLIMB && object->player.context_variant == 5) {
        target = object->player.context_position_offset;
    }
    if (reset != 0) {
        object->render_offset = target;
        return;
    }
    if (object->render_offset.x == target.x && object->render_offset.y == target.y && object->render_offset.z == target.z) {
        return;
    }
    distance = NuVecDist(&target, &object->render_offset, &delta);
    step = FRAMETIME * 0.4f;
    if (step >= distance) {
        object->render_offset = target;
        return;
    }
    NuVecNorm(&delta, &delta);
    NuVecScale(&delta, &delta, step);
    ((NuVecAdd_fn)NuVecAdd)(&object->render_offset, &object->render_offset, &delta);
}

void FUN_005749e0(GameObject_s *obj, i32 check_x, i32 check_near, i32 check_far) {
    f32 dist;
    obj->flags1414 |= 0x40000000;
    if (g_unk0105857c.time_elapsed < 1.0f) {
        return;
    }
    if (check_x != 0) {
        OnOrInsidePlane(&obj->collision_position, &PlayPlane[1].point, &PlayPlane[1].normal, 0, 0.0f, &dist);
        if (dist < 1.0f) {
            obj->target_velocity.x += obj->p54->p24->run_speed * 2.0f * (((dist - 1.0f) * -2.0f));
        } else {
            OnOrInsidePlane(&obj->collision_position, &PlayPlane[2].point, &PlayPlane[2].normal, 0, 0.0f, &dist);
            if (dist < 1.0f) {
                obj->target_velocity.x += (-obj->p54->p24->run_speed * 2.0f) * ((dist - 1.0f) * -2.0f);
            }
        }
    }
    if (check_near != 0) {
        OnOrInsidePlane(&obj->collision_position, &PlayPlane[3].point, &PlayPlane[3].normal, 0, 0.0f, &dist);
    } else {
        dist = 1000000000.0f;
    }
    if (dist != 1000000000.0 && dist < 1.0f) {
        obj->target_velocity.y += (-obj->p54->p24->run_speed * 2.0f) * ((dist - 1.0f) * -2.0f);
    } else if (check_far != 0) {
        OnOrInsidePlane(&obj->collision_position, &PlayPlane[4].point, &PlayPlane[4].normal, 0, 0.0f, &dist);
        if (dist < 1.0f) {
            obj->target_velocity.y += obj->p54->p24->run_speed * 2.0f * (((dist - 1.0f) * -2.0f));
        }
    }
}

f32 MovementWalkingSpeedPC(JObj *object, f32 scale) {
    f32 speed = (object->character_data->game_character->run_speed * scale) / 3.0;
    if (object->pad->input_magnitude <=
        (object->character_data->game_character->tiptoe_speed + object->character_data->game_character->walk_speed) * 0.5) {
        return speed;
    }
    if (object->pad->input_magnitude <=
        (object->character_data->game_character->walk_speed + object->character_data->game_character->run_speed) * 0.5) {
        speed += speed;
    } else {
        speed *= 3.0;
    }
    return speed;
}

struct LEVELDATA_s;
