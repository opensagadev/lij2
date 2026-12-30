// from lb1 gameapi/unk_00659930.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
struct WORLDINFO_s;
float NuFmod(float a, float b);

static f32 FUN_0091b670(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return FUN_0091b670(angle + 0x4000);
}

struct nuvec_s;

i32 FUN_0091b530(f32 dx, f32 dy);

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    char *text;        // 0x0
    nuvec_s *position; // 0x4
    u8 pad08[0x4];
    f32 scale; // 0xc
    u8 pad10[0x4];
    u8 red;    // 0x14
    u8 green;  // 0x15
    u8 blue;   // 0x16
    u8 alpha;  // 0x17
    u32 flags; // 0x18
    u8 pad1c[0x33];
    u8 b4f; // 0x4f
} ADDGAMEMSG;

struct Unk_GameObject54_24 {
    u8 pad00[0x204];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    };

    u8 pad208[0x30];
};

struct Unk_GameObject54 {
    u8 pad00[0x2c];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

struct GameObject_s {
    u8 pad00[0x14];
    nuvec_s position; // 0x14
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;
    nuvec_s collision_max; // 0x2c
    u8 pad38[0x34];
    char b24c;       // 0x6c
    i8 ground_flags; // 0x6d
    u8 pad6e[0x22];
    u16 movement_facing_angle; // 0x90
    u8 pad92[0x16a];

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

    u8 pad200[0x604];
    f32 context_timer; // 0x804
    u8 pad808[0x8];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    u8 pad84a[0x9];
    char character_context; // 0x853
    u8 pad854[0x15d4];
    f32 scale; // 0x1e28
    u8 pad1e2c[0x1a4];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x44];
    f32 bottom1524; // 0x2018
};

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

    u32 update_count; // 0xc
};

extern TIMER_s GameTimer;

struct Unk65a100Entry {
    f32 timer;      // 0x0
    nuvec_s pos;    // 0x4
    nuvec_s normal; // 0x10
    i32 plat_id;    // 0x1c
    void *obstacle; // 0x20
    u16 angle;      // 0x24
    u8 pad26[0x2];
};

extern Unk65a100Entry g_unk01061998[2];
static f32 FUN_0091b670(i32 angle);
static f32 NuCosApprox(i32 angle);
struct Unk65a100Entry;

struct Unk00659cc0World {
    u8 pad00[0x2b10];
};

struct Unk00659cc0Data {
    u8 pad00[0xc5];
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i32 g_unk00ec6e58;
extern i32 g_unk00ec6e54;
struct GameObject_s;
i32 FUN_0091b060(void *a, Unk00659cc0Data *data, void **out);
extern f32 FRAMETIME;

struct Unk659fb0Info {
    u8 pad00[0x8];
    u64 flags; // 0x8
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

struct Unk65a100Input {
    u8 pad00[0x8];
    u32 f8; // 0x8
};

struct Unk65a100Obstacle {
    u8 pad00[0x11c];
    u32 f94; // 0x11c
};

struct Unk65a100World {
    u8 pad00[0x47b4];
    void *obstacles; // 0x47b4
};

extern u32 g_unk00ec63c8;
extern i16 lb1_var_009618ac;
extern char *g_unk01056bd8;
extern char *txt_UNKNOWN;
extern struct AimMessageIndy g_unk00ecf930;
struct Unk62c8e0Rgb;
extern Unk62c8e0Rgb lb1_var_00960694[];
extern int DwaBlockCount;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 c, f32 d, i32 e, i32 f);

extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(nuvec_s *normal);
i32 FUN_0099e7b0(void);
extern i32 FUN_0078b300(void);

struct SPINNER_s *GizSpinner_Find(WORLDINFO_s *world, nuvec_s *position, i32 include_pushed);

struct GIZOBSTACLE_s *GizObstacle_FindNearest(struct GIZOBSTACLESYS_s *sys, nuvec_s *position, GameObject_s *use_average, f32 *distance_out,
                                              i32 type);

i32 FUN_00852af0(GameObject_s *obj);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG_s *message);

i32 FUN_0091c420(GameObject_s *obj, Unk65a100Input *input) {
    if (g_unk00ec6e54 == -1) {
        return 0;
    }
    if (obj->b24c != 0 && obj->b24c != 1) {
        return 0;
    }
    Unk65a100Entry *e = &g_unk01061998[obj->b24c];
    if (g_unk00ec6e58 != -1 && obj->character_context == g_unk00ec6e58) {
        e->timer = 0.0f;
    } else if (obj->character_context == g_unk00ec6e54) {
        obj->context_timer = obj->context_timer + FRAMETIME;
        if (obj->context_duration <= obj->context_timer) {
            obj->character_context = (i8)0xff;
        }
    } else if ((obj->flags1fc & 0x80) == 0 || (obj->p54->p24->flags13c & 0x800000) == 0 || FUN_00852af0((GameObject_s *)obj) == 0 ||
               (((Unk659fb0Info *)CInfo)[obj->character_context].flags & 0x2000)) {
        e->timer = 0.0f;
    } else {
        if (e->timer > 0.0f) {
            e->timer = e->timer - FRAMETIME;
        }
        if (obj->ground_flags != 0 && e->timer > 0.0f && (input->f8 & g_unk00ec63c8)) {
            obj->character_context = (i8)g_unk00ec6e54;
            obj->context_animation = lb1_var_009618ac;
            obj->context_timer = 0.0f;
            obj->context_duration = 1.0f;
            obj->movement_facing_angle = e->angle + 0x8000;
            return 1;
        }
        i32 both = FUN_0078b300();
        if (obj->ground_flags != 0 && (!both || (i32)(GameTimer.update_count & 1) == (i32)obj->b24c)) {
            nuvec_s a;
            nuvec_s b;
            a.x = obj->position.x;
            a.y = obj->bottom1524 * obj->scale + obj->position.y + (obj->collision_max.y - obj->collision_min.y) * 0.5;
            a.z = obj->position.z;
            b.x = FUN_0091b670(obj->movement_facing_angle) * (f64)0.3f;
            b.y = 0.0f;
            b.z = NuCosApprox(obj->movement_facing_angle) * (f64)0.3f;
            if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0, 0x1f)) {
                i32 type = NewRayCastGetImpactTerrainType();
                if (type == 0x1e || type == 0x1f) {
                    void *prev = e->timer > 0.0f ? e->obstacle : 0;
                    f32 dist;
                    NuVecAdd(&e->pos, &a, &b);
                    if (!(void *)GizSpinner_Find((WORLDINFO_s *)(((Unk00659cc0World *)WORLD)), &e->pos, 1)) {
                        Unk65a100Obstacle *ob = (Unk65a100Obstacle *)GizObstacle_FindNearest(
                            (struct GIZOBSTACLESYS_s *)(((Unk65a100World *)WORLD)->obstacles), &e->pos, (GameObject_s *)obj, &dist, 7);
                        e->obstacle = ob;
                        if (ob && (ob->f94 & (*(u32 *)&DwaBlockCount)) && FUN_0091b060(obj, (Unk00659cc0Data *)ob, 0) && dist < 5.0625f) {
                            e->timer = 0.4f;
                            if (e->obstacle == prev) {
                                e->timer = 0.3f;
                            }
                            e->plat_id = FUN_0099e7b0();
                            if (e->plat_id != -1) {
                                NewRayCastGetImpactNormal(&e->normal);
                                e->angle = FUN_0091b530(e->normal.x, e->normal.z);
                            }
                        }
                    }
                }
            }
        }
        if (e->timer > 0.0f) {
            f32 ratio;
            if (e->timer > 0.3f) {
                ratio = 1.0 - (e->timer - (f64)0.3f) / (f64)0.1f;
            } else if (e->timer > (f64)0.1f) {
                ratio = 1.0f;
            } else {
                ratio = e->timer / (f64)0.1f;
            }
            if (ratio > 0.0f) {
                ADDGAMEMSG msg = (*(ADDGAMEMSG *)&g_unk00ecf930);
                msg.text = g_unk01056bd8 ? g_unk01056bd8 : txt_UNKNOWN;
                msg.position = &e->pos;
                msg.scale = 2.5f;
                msg.flags = 0x87;
                msg.b4f = 4;
                if (both) {
                    msg.b4f = ((obj->b24c ? 2 : 8) | 4);
                }
                msg.red = ((u8(*)[3])lb1_var_00960694)[obj->b24c][0];
                msg.green = ((u8(*)[3])lb1_var_00960694)[obj->b24c][1];
                msg.blue = ((u8(*)[3])lb1_var_00960694)[obj->b24c][2];
                u8 s = (u8)(i32)(FUN_0091b670((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 48.0 + 80.0);
                msg.alpha = (u8)(i32)(s * ratio);
                ((FUN_008dd1d0_fn)FUN_008dd1d0)(&msg);
            }
        }
    }
    return 0;
}

struct GIZOBSTACLE_s;
