// from lb1 gameapi/unk_00663840.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct AISYS_s;
struct ANIMPACKET_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GIZOBSTACLE_s;
float NuFmod(float a, float b);

static f32 FUN_009384f0(i32 angle) {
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
    return FUN_009384f0(angle + 0x4000);
}

struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
void NuMtxPreRotateY(NUMTX *m, i32 a);

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0x118];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct nuinstanim_s {
    u8 pad00[0x60];
};

struct nuspecial_s {
    u8 pad00[0x30];
    struct nuvec_s pos; // 0x30
    u8 pad3c[0xc];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    char *text;        // 0x0
    nuvec_s *position; // 0x4
    f32 scale;         // 0x8
    u8 pad0c[0x7];
    u8 alpha;  // 0x13
    u32 flags; // 0x14
    u8 pad18[0xc];
    nuhspecial_s *special; // 0x24
    u8 pad28[0x20];
    i8 player; // 0x48
    u8 pad49[0x2];
    u8 b4f; // 0x4b
} ADDGAMEMSG;

struct GAMEPAD_s;

struct GameObject_s {
    u8 pad00[0x4c];
    f32 f4c; // 0x4c
    u8 pad50[0xc];
    nuvec_s position; // 0x5c
    u8 pad68[0x4];
    char b24c; // 0x6c
    u8 pad6d[0x3b];
    f32 scale; // 0xa8
    u8 padac[0x130];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1c];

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

    u8 pad200[0x59];
    u8 b259; // 0x259
    u8 pad25a[0x5aa];
    f32 context_timer; // 0x804
    u8 pad808[0x28];

    union {
        void *context_object;          // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;   // 0x9bc
        struct GIZPANEL_s *gizpanel;   // 0x9bc
        struct GRAPPLE_s *grapple;     // 0x9bc
        struct LEDGE_s *ledge;         // 0x9bc
        struct LEVER_s *lever;         // 0x9bc
        struct SIGNAL_s *signal;       // 0x9bc
        struct TECHNO_s *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope; // 0x9bc
        struct TUBE_s *tube;           // 0x9bc
        struct ZIPUP_s *zipup;         // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad834[0x14];
    i16 context_animation; // 0x848
    u8 pad84a[0x7];
    u8 context_phase; // 0x851
    u8 pad852;
    char character_context; // 0x853
    u8 pad854[0x6bc];
    numtx_s vehicle_orientation; // 0xf10
    u8 padf50[0x54];
    GAMEPAD_s *p112c; // 0xfa4
    u8 padfa8[0x2e8];

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    u8 pad1294[0x108];
    f32 bottom1524; // 0x139c
    f32 top1528;    // 0x13a0
    u8 pad13a4[0x96];
    u8 b15c2; // 0x143a
    u8 pad143b[0xa8d];
    i16 character_id; // 0x1ec8
    u8 pad1eca[0x126];
    nuvec_s collision_position; // 0x1ff0
};

typedef struct numtx_s NUMTX;

struct GAMEPAD_s {
    u8 pad00[0x4];
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x4e];

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u8 pad5c[0x4];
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

    u8 pad0c[0x4];
};

extern TIMER_s GameTimer;

struct Unk663db0Entry {
    u8 pad00[0x38];
};

extern f32 g_unk00ed1bec;
extern f32 g_unk00ed1bf0;
extern f32 g_unk01061d08[2];
extern i32 lb1_var_00ad2280;
static f32 FUN_009384f0(i32 angle);
static f32 NuCosApprox(i32 angle);
struct nuhspecial_s;

struct Unk663ad0Obj {
    u8 pad00[0x14];
    nuvec_s pos; // 0x14
    u8 pad20[0x4];
    f32 f17c; // 0x24
    u8 pad28[0x8];
    f32 f188; // 0x30
    u8 pad34[0x2c];
    f32 fa8; // 0x60
    u8 pad64[0x20];
    f32 f1dc; // 0x84
    u8 pad88[0x79];
    u8 b259; // 0x101
    u8 pad102[0x1f16];
    f32 f1524; // 0x13cc
    u8 pad13d0[0x158];
};

extern struct AimMessageIndy g_unk00ecf930;
extern char *g_unk01056bd8;
int NuStrCpy(char *dst, const char *src);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG_s *message);

void FUN_00938710(Unk663ad0Obj *obj, f32 scale, f32 intensity) {
    nuvec_s v;
    f32 s;
    u16 a;
    ADDGAMEMSG msg;
    char buf[128];
    v = obj->pos;
    u8 b = obj->b259;
    v.y = obj->f1524 * obj->fa8 + obj->pos.y + (obj->f188 - obj->f17c);
    s = obj->f1dc * 0.05f;
    b &= 7;
    a = (u16)(b << 13);
    v.x = FUN_009384f0((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + a) * s + v.x;
    v.y = s * 0.75 * FUN_009384f0((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) / 1.174f * 65536.0) + a) + v.y;
    v.z = FUN_009384f0((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / 1.259f * 65536.0) + a) * s + v.z;
    NuStrCpy(buf, g_unk01056bd8);
    msg = (*(ADDGAMEMSG *)&g_unk00ecf930);
    msg.scale = scale;
    msg.text = buf;
    msg.position = &v;
    msg.alpha =
        (u8)(i32)((FUN_009384f0((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 24.0 + 104.0) * intensity);
    msg.flags = 0x1083;
    msg.b4f = 4;
    ((FUN_008dd1d0_fn)FUN_008dd1d0)(&msg);
}

Unk663db0Entry *FUN_00938210(void *key);
struct GameObject_s;

struct Unk663e30Id {
    u8 pad00[0x1f86];
    unsigned short val; // 0x1f86
};

struct Unk663e30Node {
    Unk663e30Node *next; // 0x0
    u8 pad04[0x20];
    Unk663e30Id *id; // 0x24
};

struct Unk663e30Mid {
    u8 pad00[0x24];
    Unk663e30Node *list; // 0x24
};

struct Unk663e30Ref {
    u8 pad00[0xa0];
    Unk663e30Mid *mid; // 0xa0
};

struct RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj_, int flag);

struct Unk664920Mtx {
    u8 pad00[0x30];
    f32 x, y, z; // 0x30
};

extern i32 MiniCutCam;
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern i32 g_unk00ec6f38;
struct GIZOBSTACLE_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GAMECAMERA_s;
struct AISYS_s;
struct AIAREA_s;
struct ANIMPACKET_s;

struct Unk663fb0Anim {
    u8 pad00[0x4c];
    f32 f4c; // 0x4c
};

struct Unk663fb0Obst {
    u8 pad00[0x34];

    struct {
        char pad0[0x18];
        i32 f18;
    } *p34;
};

struct Unk663fb0Plr {
    u8 pad00[0x52];
    u16 id; // 0x52
    u8 pad54[0x2c];
    i64 mask; // 0x80
    u8 pad88[0x1f8];
};

struct Unk663fb0Ent {
    Unk663e30Ref *ref;          // 0x0
    Unk663fb0Obst *obst;        // 0x4
    struct GameObject_s *owner; // 0x8
    u8 pad0c[0x4];
    f32 radius;    // 0x10
    void *special; // 0x14
    i32 anim18;    // 0x18
    i32 anim1c;    // 0x1c
    i32 anim20;    // 0x20
    u8 pad24;
    u8 b25;    // 0x25
    i16 rot26; // 0x26
    u8 b28;    // 0x28
    u8 pad29[0x3];
    nuvec_s off; // 0x2c
};

extern GameObject_s *player;
extern GameObject_s *player2;
extern u32 lb1_var_0095f728;
extern u32 lb1_var_0095f734;
extern i32 lb1_var_00960e54;
extern i32 obstacle_gizmotype_id;
extern f32 FRAMETIME;

struct Unk663fb0World {
    u8 pad00[0x354];
    GIZMOSYS_s *gizmo_sys; // 0x354
    u8 pad358[0xe8];
    AISYS_s *aisys; // 0x440
    u8 pad444[0x27b8];
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);
void FUN_007c4ba0(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 rate);

void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET_s *packet, i32 animation);

f32 FUN_007aef20(i32 id, i32 anim, f32 a, f32 b, i32 c);
void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 flag);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);

void FUN_007d5470(void *);
typedef void (*FUN_007d5470_fn)(GIZOBSTACLE_s *obstacle);

void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 amount);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type, void *data);
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
void Hint_SetComplete(i32 id);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
f32 FUN_009384c0(f32 a, f32 b);
void ConstantRumble(GameObject_s *obj, f32 a, f32 b);

void GameCam_NewShake(struct GAMECAMERA_s *, float, float, float, int);
typedef void (*GameCam_NewShake_fn)(GAMECAMERA_s *camera, f32 a, f32 b, f32 c);

void FUN_00938990(void *unused, GameObject_s *obj) {
    Unk663fb0Ent *e;
    nuvec_s tgt;
    Unk664920Mtx *dm;
    if (g_unk00ec6f38 == -1) {
        return;
    }
    if (obj->character_context == g_unk00ec6f38) {
        e = (Unk663fb0Ent *)FUN_00938210(obj->context_object);
        if (e == 0) {
            return;
        }
        dm = (Unk664920Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
        NuVecAdd(&tgt, (nuvec_s *)&dm->x, &e->off);
        obj->b15c2 = 5;
        EvalAnim((nuhspecial_s *)e->special, ((Unk663fb0Anim * (*)(void *)) NuSpecialGetInstAnim)(e->special)->f4c,
                 &obj->vehicle_orientation, 1);
        NuMtxPreRotateY(&obj->vehicle_orientation, e->rot26);
        if (obj->context_phase != 1 && obj->context_phase != 0) {
            FUN_007c4ba0(&obj->collision_position, &obj->collision_position, &tgt, 100.0f);
        } else {
            obj->collision_position.x = SeekValF(obj->collision_position.x, tgt.x, 10.0f);
            obj->collision_position.y = SeekValF(obj->collision_position.y, tgt.y, 100.0f);
            obj->collision_position.z = SeekValF(obj->collision_position.z, tgt.z, 10.0f);
        }
        *(nuvec_s *)&obj->vehicle_orientation.m30 = obj->collision_position;
        obj->position = obj->collision_position;
        obj->position.y = obj->collision_position.y - (obj->top1528 + obj->bottom1524) * obj->scale * 0.5;
        switch (obj->context_phase) {
            case 0: {
                f32 t;
                ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)((char *)obj + 8), e->anim1c);
                obj->context_animation = (i16)e->anim1c;
                t = FUN_007aef20(obj->character_id, e->anim1c, 0.0f, 0.0f, 1);
                obj->context_timer = t;
                if (t <= 0.0f) {
                    obj->context_timer = 0.5f;
                }
                obj->context_phase = 1;
                return;
            }
            case 1: {
                f32 t;
                if (obj->b24c == 0 || obj->b24c == 1) {
                    g_unk01061d08[obj->b24c] = 0.0f;
                }
                t = obj->context_timer - FRAMETIME;
                obj->context_timer = t;
                if (t <= 0.0f) {
                    obj->context_phase = 2;
                }
                return;
            }
            case 2: {
                Unk663fb0Plr *other;
                Unk663fb0Plr *pa;
                i32 ang;
                f32 sh;
                Unk663e30Node *n;
                i32 found;
                i32 inArea;
                obj->flags1418 |= 0x1000000;
                if (obj->context_animation != e->anim18) {
                    ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)((char *)obj + 8), e->anim18);
                    obj->context_animation = (i16)e->anim18;
                }
                if ((obj->flags1fc & 0x80) == 0) {
                    return;
                }
                if (e->obst != 0 && e->obst->p34->f18 != 2) {
                    GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 1);
                    return;
                }
                found = 1;
                inArea = 0;
                pa = (Unk663fb0Plr *)player;
                if (pa != 0 && (Unk663fb0Plr *)player2 != 0) {
                    lb1_var_00ad2280 = 1;
                    other = (Unk663fb0Plr *)player2;
                    if (e->owner != (GameObject_s *)pa) {
                        other = pa;
                    }
                    n = e->ref->mid->list;
                    if (n != 0) {
                        do {
                            if ((i16)other->id != -1 && other->id == n->id->val) {
                                found = 1;
                                lb1_var_00ad2280 = 0;
                                break;
                            }
                            found = 0;
                            n = n->next;
                        } while (n != 0);
                    }
                    {
                        char *area = (char *)AISysFindArea(((Unk663fb0World *)WORLD)->aisys, (char *)e->ref);
                        if (area != 0 && *(char **)(area + 0x38) != 0) {
                            i32 idx = (area - *(char **)(*(char **)(area + 0x38) + 0x244)) >> 6;
                            if (((i64)(1 << idx) & other->mask) != 0) {
                                inArea = 1;
                            }
                        }
                    }
                }
                if (((obj->p112c->buttons_held & lb1_var_0095f728) != 0 && found != 0) || inArea != 0) {
                    if (g_unk01061d08[obj->b24c] < 0.0f) {
                        g_unk01061d08[obj->b24c] = 0.0f;
                    }
                    Hint_SetComplete(lb1_var_00960e54);
                    PlaySfxById(0x9f, &obj->collision_position);
                    g_unk01061d08[obj->b24c] = SeekLinearF(g_unk01061d08[obj->b24c], 1.0f, FRAMETIME * 2.5);
                    GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->context_object, g_unk01061d08[obj->b24c]);
                    ang = (i32)(FUN_009384c0(g_unk00ed1bec, g_unk01061d08[obj->b24c]) * 16384.0 + 49152.0);
                    ConstantRumble((GameObject_s *)obj, NuCosApprox(ang), 0.0f);
                    ang = (i32)(FUN_009384c0(g_unk00ed1bf0, g_unk01061d08[obj->b24c]) * 16384.0 + 32768.0);
                    sh = NuCosApprox(ang);
                    ((GameCam_NewShake_fn)GameCam_NewShake)(GameCam, sh + 1.0, 1.0f, 1.0f);
                } else {
                    if ((obj->p112c->buttons_pressed & lb1_var_0095f734) != 0) {
                        obj->context_phase = 3;
                    }
                    g_unk01061d08[obj->b24c] = SeekLinearF(g_unk01061d08[obj->b24c], -1.0f, FRAMETIME * 2.5);
                    GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->context_object, g_unk01061d08[obj->b24c]);
                    ConstantRumble((GameObject_s *)obj, g_unk00ed1bec, 0.0f);
                    ang = (i32)(FUN_009384c0(g_unk00ed1bf0, g_unk01061d08[obj->b24c]) * 16384.0 + 32768.0);
                    sh = NuCosApprox(ang);
                    ((GameCam_NewShake_fn)GameCam_NewShake)(GameCam, sh + 1.0, 1.0f, 1.0f);
                }
                if (e->b28 != 0 &&
                    GizmoGetOutput(((Unk663fb0World *)WORLD)->gizmo_sys,
                                   GizmoFindByData(((Unk663fb0World *)WORLD)->gizmo_sys, obstacle_gizmotype_id, e->ref), 0, 1) != 0) {
                    obj->context_phase = 3;
                }
                return;
            }
            case 3: {
                f32 t;
                obj->flags1418 &= ~0x1000000;
                if (obj->context_animation != e->anim20) {
                    ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)((char *)obj + 8), e->anim20);
                    t = FUN_007aef20(obj->character_id, e->anim20, 0.0f, 0.0f, 1);
                    obj->context_timer = t;
                    if (t <= 0.0f) {
                        obj->context_timer = 0.5f;
                    }
                    obj->context_animation = (i16)e->anim20;
                }
                if ((obj->flags1fc & 0x80) != 0 &&
                    GizmoGetOutput(((Unk663fb0World *)WORLD)->gizmo_sys,
                                   GizmoFindByData(((Unk663fb0World *)WORLD)->gizmo_sys, obstacle_gizmotype_id, obj->context_object), 0,
                                   1) == 0) {
                    g_unk01061d08[obj->b24c] = SeekLinearF(g_unk01061d08[obj->b24c], -1.0f, FRAMETIME * 2.5);
                    GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->context_object, g_unk01061d08[obj->b24c]);
                }
                t = obj->context_timer - FRAMETIME;
                obj->context_timer = t;
                if (t <= 0.0f) {
                    obj->context_timer = 0.0f;
                    obj->character_context = -1;
                    e->owner = 0;
                    if ((obj->flags1fc & 0x80) != 0) {
                        if (GizmoGetOutput(
                                ((Unk663fb0World *)WORLD)->gizmo_sys,
                                GizmoFindByData(((Unk663fb0World *)WORLD)->gizmo_sys, obstacle_gizmotype_id, obj->context_object), 0,
                                1) != 0) {
                            e->b25 = 0;
                        } else if (e->obst != 0) {
                            GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 0);
                            GizObstacle_JumpToStart((GIZOBSTACLE_s *)e->obst);
                            ((FUN_007d5470_fn)FUN_007d5470)((GIZOBSTACLE_s *)e->obst);
                        }
                    }
                    obj->position = tgt;
                    obj->collision_position = tgt;
                }
                return;
            }
        }
    } else if (obj->character_context == -1) {
        nuvec_s dd;
        f32 d;
        Unk663fb0Ent *e = (Unk663fb0Ent *)RideObject_FindAvailable((GameObject_s *)obj, 1);
        if ((obj->flags1fc & 0x80) == 0 || e == 0) {
            return;
        }
        dm = (Unk664920Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
        tgt.x = e->off.x + dm->x;
        tgt.y = e->off.y + dm->y;
        tgt.z = e->off.z + dm->z;
        d = NuVecDistSqr(&tgt, &obj->collision_position, &dd);
        if (!(d < e->radius)) {
            return;
        }
        if ((obj->p112c->buttons_pressed & lb1_var_0095f734) != 0) {
            obj->character_context = g_unk00ec6f38;
            obj->context_object = e->ref;
            obj->context_timer = 0.0f;
            obj->context_phase = 0;
            e->owner = obj;
            return;
        }
        if (MiniCutCam == 0) {
            ((void (*)(GameObject_s *, f32, f32, const char *))FUN_00938710)(obj, 0.75f, 1.0f, "[T]");
        }
    }
}
