// from lb1 batman/unk_00430b90.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

typedef struct CHEAT_s {
    u8 pad00[0x10];
} CHEAT_s;

enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

struct nuvec_s;

extern "C" i32 lb1_fn_GetSfxId(const char *name);

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

extern CHEAT_s lb1_var_00936f10[71];
extern i32 g_unk00ec6f18;

struct Unk_GameObject54_24 {
    u8 pad00[0x218];

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 21;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    };

    u8 pad21c[0x1c];
};

struct Unk_GameObject54 {
    u8 pad00[0x10];

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
        };
    };

    u8 pad14[0x18];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

struct GameObject_s {
    u8 pad00[0x4c];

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

    u8 pad50[0x1c];
    char b24c; // 0x6c
    u8 pad6d[0x793];
    f32 f988; // 0x800
    u8 pad804[0x50];
    i16 character_context; // 0x854
    u8 pad856[0xef6];
    struct Unk_GameObject1144 *p1144;
    u8 pad1750[0x5a4];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    u8 pad1cfc[0x4];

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

    u8 pad1d04[0x134];
    f32 f1534; // 0x1e38
    u8 pad1e3c[0x194];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x4];
    nuvec_s velocity; // 0x1fd8
    u8 pad1fe4[0xc];
    nuvec_s collision_position; // 0x1ff0
};

int qrand(void);

unsigned __int64 Cheats_CheckFlags(unsigned __int64);
typedef i32 (*Cheats_CheckFlags_fn)(CHEAT_s *cheat);

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

void FUN_007afbd0(void *, int);
typedef void (*FUN_007afbd0_fn)(GameObject_s *obj, i32 a);

i32 ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);

void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);

void PlaySfxById(i32 sfx_id, nuvec_s *position);
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);
void Hint_SetComplete(i32 id);
extern nuvec_s v000;
extern i32 VehicleArea;
extern i32 g_unk00ec67d8;

i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *attacker) {
    i32 delay;

    obj->velocity = v000;
    if ((obj->p54->p24->flags14c & 0x100000) != 0) {
        return 0;
    }
    if ((obj->p54->model_flags & 0x2000) != 0 && VehicleArea == 0) {
        return 0;
    }
    if (obj->p1144 != 0 && (((u8 *)obj->p1144)[0x18] & 1) != 0 &&
        ((Cheats_CheckFlags_fn)Cheats_CheckFlags)(&lb1_var_00936f10[CHEAT_HEATAURA]) != 0) {
        return 0;
    }
    if ((obj->flags1fc & 0x100) != 0 && ((Cheats_CheckFlags_fn)Cheats_CheckFlags)(&lb1_var_00936f10[CHEAT_IMMUNETOFREEZE]) != 0) {
        return 0;
    }
    if ((obj->flags140c & 0x80000000) != 0) {
        return 0;
    }
    if (g_unk00ec6f18 == -1 || (obj->character_context != g_unk00ec6f18 && (obj->flags1418 & 0x10000) == 0)) {
        ((FUN_007afbd0_fn)FUN_007afbd0)(obj, 1);
        obj->flags1418 |= 0x10000;
        obj->f988 = 10.0f;
        obj->character_context = 0x1e;
        *(f32 *)((u8 *)obj + 0x814) = 0.0f;
        PlaySfxById(lb1_fn_GetSfxId("FreezeGun_Hit"), &obj->collision_position);
    } else if (obj->f988 < 9.25f) {
        if (obj->f1534 > 0.0f || (obj->flags1410 & 0x4000000) != 0) {
            ObjHitObj(attacker, obj, 1, 0, 0, 1);
        } else {
            KillParts(obj, -1, -1, 1, 0.0f, 0, 0, 0.0f);
            KillGameObject(obj, 2, 0);
            PlaySfxById(lb1_fn_GetSfxId("FreezeGun_Hit"), &obj->collision_position);
        }
        if (obj->b24c == -1) {
            delay = (50 - (i32)(qrand() * (f64)(-15.0f / 32767.5f))) / 10 * 10;
        } else {
            delay = 0;
        }
        AddMiscPickups(&obj->collision_position, -1, delay, 0, 1);
    }
    Hint_SetComplete(g_unk00ec67d8);
    return 1;
}

typedef struct nuvec_s NUVEC;
