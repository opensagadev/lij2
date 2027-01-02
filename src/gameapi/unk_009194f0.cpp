// from lb1 gameapi/area_unk.cpp

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <stdio.h>
#include "../batman/leveldata_unk.h"
#include "timer_unk.h"
struct nupad_s;

struct AreaCharInfoView {
    u8 pad000[0x13c];
    u32 flags13c; // 0x13c
    u8 pad140[0x236 - 0x140];
    i8 b236; // 0x236
};

struct AreaCharDataView {
    u8 pad00[4];
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 8];
    AreaCharInfoView *p24; // 0x24
};

struct AreaPadView {
    nupad_s *pad0;
};

struct AreaDeflectView {
    u8 pad00[0x14];
    u8 b14; // 0x14
};

struct GameObject_s { // size 0x1648
    u8 pad000[0x54];
    AreaCharDataView *p54; // 0x54
    u8 pad058[0x80 - 0x58];
    nuvec_s v80; // 0x80
    u8 pad08c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[4];
    u64 collide_mask; // 0x1e8
    u8 pad1f0[8];
    u32 flags1f8; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc
        u8 b1fc;
    };

    f32 f200; // 0x200
    u8 pad204[4];
    f32 f208; // 0x208
    u8 pad20c[0x24c - 0x20c];
    char b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 b257; // 0x257
    u8 pad258[0x9db - 0x258];
    i8 b9db; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    AreaPadView *p112c; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    AreaDeflectView *p1144; // 0x1144
    u8 pad1148[0x11cc - 0x1148];
    f32 f11cc; // 0x11cc
    u8 pad11d0[0x1321 - 0x11d0];
    u8 shield_hitpoints; // 0x1321
    u8 pad1322[0x140c - 0x1322];
    u32 flags140c; // 0x140c
    u32 flags1410; // 0x1410
    u8 pad1414[0x142c - 0x1414];
    u32 invulnerable_except; // 0x142c
    u8 pad1430[0x1534 - 0x1430];
    f32 f1534; // 0x1534
    u8 pad1538[0x154c - 0x1538];
    f32 flicker_time; // 0x154c
    u8 pad1550[0x15c7 - 0x1550];
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x1648 - 0x15c8];
};

struct EXPLOSION {
    union {
        struct {
            i32 field_0x00;
            i32 field_0x04;
        };

        u64 hit_mask; // collide_mask bits already hit
    };

    GameObject_s *object;
    nuvec_s position;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    i32 field_0x24;
    i32 field_0x28;
    u16 field_0x2c;
    u16 field_0x2e;
    u16 field_0x30;
    u8 field_0x32;
    u8 field_0x33;
    u8 field_0x34;
    u8 pad35[3];
};

extern EXPLOSION Explosion[8];
extern i32 i_explosion;
i32 ObjHitObj_Flags(GameObject_s *object);

#include <string.h>

// from saga-pc legoapi/explosions.cpp
void ResetExplosions(void) {
    memset(Explosion, 0, sizeof(Explosion));
    i_explosion = 0;
}

EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags, i32 b) {
    EXPLOSION *explosion = &Explosion[i_explosion];
    explosion->position = *position;
    explosion->field_0x18 = radius;
    explosion->field_0x1c = 0;
    explosion->field_0x20 = strength;
    explosion->object = object;
    explosion->field_0x00 = 0;
    explosion->field_0x04 = 0;
    explosion->field_0x2c = qrand();
    explosion->field_0x2e = effect;
    explosion->field_0x24 = flags;
    explosion->field_0x28 = ObjHitObj_Flags(object);
    explosion->field_0x34 = b;
    explosion->field_0x30 = 0;
    explosion->field_0x32 = 1;
    explosion->field_0x33 = 0xff;
    if (++i_explosion == 8) {
        i_explosion = 0;
    }
    return explosion;
}

i32 qrand(void);

extern f32 FRAMETIME;

void UpdateExplosion_Generic(EXPLOSION *explosion);

struct ExplOwner5f7710 {
    u8 pad00[0x4c - 0x0];
    u32 flags_1fc;
    u8 pad50[0x200 - 0x50];
};

// from lij1 gameapi/unk_005dae00.cpp
#include <xmmintrin.h>
struct nupad_s;
struct nupad_s;

struct Unklb1x_5f6_eb0Player {
    void *pad;
};

struct Unklb1x_5f6_eb0Inner {
    char pad0[0x112c]; // 0x0
    u8 pad112c[0x604];
    Unklb1x_5f6_eb0Player *player; // 0x1730
};

struct Unklb1x_5f6_eb0Obj {
    char pad0[8];                // 0x0
    Unklb1x_5f6_eb0Inner *inner; // 0x8
    u8 pad0c[0x18];
    u32 flags; // 0x24
};

void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
void FUN_0078ed80(f32 a, f32 b, i32 c, i32 d);
extern "C" void GameCam_HitJudder(void);

void FUN_009195d0(Unklb1x_5f6_eb0Obj *o) {
    if (o->flags & 0x40) {
        FUN_0078ed80(0.5f, 0.1f, 0, 0);
        GameCam_HitJudder();
    } else if (o->inner != 0) {
        NewBuzz((nupad_s *)o->inner->player->pad, 0.1f, 0);
    }
}

// from lij1 legogame/aiconditions_unk.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>

f32 FUN_009197d0(f32 a, f32 b) {
    return a < b ? a : b;
}

// from saga-pc legoapi/explosions.cpp
#include <new>
#define U64_PAIR(pair) (*(u64 *)(pair))

typedef struct FRAME_PADTcs {
    u8 pad00[0x80];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad84[0x20];
} FRAME_PADTcs;

struct WORLDINFO_s;
struct numtx_sTcs;
struct gameobject_s;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_sTcs { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXTcs;

struct PART;
struct NUVEC4;

typedef struct PART {
    // size 0x220

    union { // size 0x40
        NUMTXTcs transform;

        struct {                       // size 0x40
            u8 transform_prefix[0x30]; // 0x000
            NUVEC position;            // 0x030
            f32 transform_m33;         // 0x03c
        };
    }; // 0x000

    u8 pad40[0x4c];
    NUVEC collision_min; // 0x8c
    NUVEC collision_max; // 0x98
    u8 pada4[0x30];
    struct gameobject_s *owner; // 0xd4
    u8 padd8[0x4];
    f32 radius; // 0xdc
    u8 pade0[0x28];

    union { // size 0x4
        u32 flags;

        struct {                       // size 0x4
            u32 : 3;                   // 0x108:0
            u32 damage_characters : 1; // 0x108:3 (PART_FLAG_DAMAGE_CHARACTERS)
            u32 : 28;                  // 0x108:4
        };
    }; // 0x108

    u8 pad10c[0x38];

    union { // size 0x4
        u32 active;

        struct {                        // size 0x4
            u32 : 1;                    // 0x144:0
            u32 stopped : 1;            // 0x144:1 it has stopped moving
            u32 impact_pending : 1;     // 0x144:2 CastPart found an impact within this step
            u32 : 1;                    // 0x144:3
            u32 impact_on_platform : 1; // 0x144:4 the pending impact is on a platform (platform_id)
            u32 scale_state : 2;        // 0x144:5 1: growing, 2: shrinking
            u32 : 1;                    // 0x144:7
            u32 below_cutoff : 1;       // 0x144:8 fell below its cutoff height
            u32 : 23;                   // 0x144:9
        };
    }; // 0x144

    u8 pad148[0xbc];
    u16 damage; // 0x204
    u8 pad206[0x1a];
} PART;

void ObjHitShield(struct GameObject_s *, struct GameObject_s *, int, struct BOLT_s *);
typedef void (*ObjHitShield_fn)(struct gameobject_s *, struct gameobject_s *, i32, void *);
struct GIZMOBLOWUP;
struct bolt_sTcs;
extern i32 Arcade;
struct APIDEBRISSYS;
struct FRAME_PADTcs;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define APIOBJECT_FLAG_IN_USE 0x1
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#define APIOBJECT_FLAG_CHARACTER 0x1000
#define APIOBJECT_BOSS 0x8000000

typedef struct APIDEBRISSYS {
    u8 pad00[0xc];
} APIDEBRISSYS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf1];
    i8 character_context; // 0xf1
    u8 padf2[0x6];

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x0f8
            i8 context_variant_bits; // 0x0f9
            u8 jump_flags;           // 0x0fa
            u8 unknown_7bf[0x1];     // 0x0fb
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x0f8:0
            u32 r2q5_zapped : 1;          // 0x0f8:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x0f8:9
            u32 teleport_reverse : 1;     // 0x0f8:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x0f8:11
            u32 context_invulnerable : 1; // 0x0f8:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x0f8:18
        };
    }; // 0x0f8

    u8 padfc[0x4e4];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x88];
    /* the shield paraphernalia (1: fully up) */
    f32 shield_scale;
    u8 pad670[0xec];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    union { // size 0x4
        u32 flags_e24;

        struct {                                                                            // size 0x4
            u32 : 3;                                                                        // 0x760:0
            u32 origin_hold : 1; /* tightrope: hold position taken from the model origin */ // 0x760:3
            u32 : 12;                                                                       // 0x760:4
            u32 hit_side : 3; /* 3 = hit from behind, 4 = from the front */                 // 0x760:16
            u32 : 13;                                                                       // 0x760:19
        };

        struct {                      // size 0x4
            u32 : 3;                  // 0x760:0
            u32 locators_updated : 1; // 0x760:3 (DrawGameObjects: the drawn model's locators are current)
        };
    }; // 0x760

    u8 pad764[0x10];
    u8 shield_hitpoints; // 0x774
    u8 pad775[0x13];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x54];
    struct characterdata_s *character_data; // 0x54
    u8 pad58[0x4];
    NUVEC position; // 0x5c
    u8 pad68[0x18];
    NUVEC collision_position; // 0x80
    u8 pad8c[0xec];
    NUVEC collision_min; // 0x178
    NUVEC collision_max; // 0x184
    u8 pad190[0x4c];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x4];
    u32 collision_identity_mask[2]; // 0x1e8
    u8 pad1f0[0x8];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    union { // size 0xc
        NUVEC movement_direction;

        struct {                      // size 0xc
            f32 movement_direction_x; // 0x0200
            u8 unknown_0204[4];       // 0x0204
            f32 movement_direction_z; // 0x0208
        };
    }; // 0x0200

    u8 pad20c[0x74];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 pad281[0xa];
    u8 dead; // 0x28b
    u8 pad28c[0x438];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0xa0];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 padef8[0x108];
    f32 spawn_protection_timer; // 0x1000
    u8 pad1004[0x14];
    f32 vehicle_hit_timer; // 0x1018
    u8 pad101c[0x63];
    i8 current_hp; // 0x107f
    u8 pad1080[0x58];
} GAMEOBJECT;

#define OBJHIT_EXPLOSION 0x200
int ObjHitObj(struct GameObject_s *, struct GameObject_s *, int, int, int, int);
typedef i32 (*ObjHitObj_fn)(GAMEOBJECT *, GAMEOBJECT *, i32, u16, i32, i32);
extern "C" i32 saga_fn_CannotKill(GAMEOBJECT *);
extern "C" i32 Player_HasInvincibility(GAMEOBJECT *);
extern i32 HIGHGAMEOBJECT;
extern struct GameObject_s Obj[];
extern struct GameObject_s *Player[];

typedef struct CHARACTER_CONTEXT_INFO_s {
    u8 pad00[0x8];

    union { // size 0x8
        u64 flags;

        struct {                          // size 0x8
            u64 : 15;                     // 0x8:0
            u64 cannot_be_targeted : 1;   // 0x8:15
            u64 : 10;                     // 0x8:16
            u64 always_invulnerable : 1;  // 0x8:26
            u64 variant_invulnerable : 1; // 0x8:27
            u64 : 36;                     // 0x8:28
        };
    }; // 0x8
} CHARACTER_CONTEXT_INFO;

extern struct CHARCONTEXTINFO_s *CInfo;
struct BOLTTYPE_s;
#define EXPLOSION_HITS_CHARACTERS 0x1
#define EXPLOSION_HITS_BLOWUPS 0x2
#define EXPLOSION_HITS_PARTS 0x4
#define EXPLOSION_KNOCKBACK 0x8
#define EXPLOSION_AS_BOLT 0x10
#define EXPLOSION_KILLS 0x20
#define EXPLOSION_SHAKE 0x40
#define EXPLOSION_SPARES_DROIDS 0x80
#define EXPLOSION_CARRIED 0x100
#define EXPLOSION_TRANSFORM 0x200
#define EXPLOSION_KILLS_NON_BOSS 0x800
#define EXPLOSION_HITS_FLICKERING 0x2000
#define EXPLOSION_SPARES_PLAYERS 0x4000
#define EXPLOSION_BLOWUP_EXPLOSION 0x8000

typedef struct EXPLOSIONTcs {
    u8 pad00[0x1f7c];
    // size 0x38
    i32 hit_identity_mask[2];
    struct gameobject_s *owner; // 0x1f84
    NUVEC position;             // 0x1f88
    f32 radius;                 // 0x1f94
    f32 time;                   // 0x1f98
    f32 duration;               // 0x1f9c
    u32 flags;                  // 0x1fa0
    u8 pad1fa4[0x2];
    u16 random_angle; // 0x1fa6
    i16 effect_id;    // 0x1fa8
    u16 hit_flags;    // 0x1faa
    u16 kill_count;   // 0x1fac
    u8 damage;        // 0x1fae
    i8 player_index;  // 0x1faf
} EXPLOSIONTcs;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct GAMEPAD {
    // size 0x60
    struct FRAME_PADTcs *bound_pad;
    u8 pad04[0x56];

    union { // size 0x2
        u16 runtime_flags;

        struct {               // size 0x2
            u16 allocated : 1; // 0x5a:0 (GamePad_Allocate)
            u16 : 2;           // 0x5a:1
            u16 waggle : 1;    // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 12;          // 0x5a:4
        };
    }; // 0x5a

    u8 pad5c[0x4];
} GAMEPAD;

#define CHARACTER_RUNTIME_GHOST 0x8000

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x90];
    u32 flags_090; // 0x90
    u8 pad94[0x61];
    u8 shield_hitpoints; // 0xf5
    u8 padf6[0x2a];
} PLAYERCHARACTERCONFIG;

#define CHARACTER_MODEL_DROID 0x10

typedef struct characterdata_s {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x24
    u8 pad28[0x18];
    u8 flags; // 0x40
    u8 pad41[0xb];
} CHARACTERDATA;

struct GIZMOBLOWUPTYPE;

typedef struct BOLTTYPE_s {
    u8 pad00[0x1c];
    f32 radius; // 0x1c
    u8 pad20[0x1c];
    u8 damage; // 0x3c
    u8 pad3d[0x67];
} BOLTTYPE;

typedef struct WORLDINFO_s {
    u8 pad00[0x134];
    struct APIDEBRISSYS *game_debris_sys; // 0x134
    u8 pad138[0x5074];
} WORLDINFO;

extern WORLDINFO *WORLD;
extern "C" void saga_fn_NewRumble(void *, f32, i32);
typedef void (*NewBuzz_fn_9198f0)(struct nupad_s *, float, int);
typedef void (*NewBuzz_fn)(void *, f32, i32);
extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 player_index);
typedef i32 (*qrand_fn_9198f0)(void);

typedef struct GIZMOBLOWUPTYPE {
    u8 pad00[0x100];
} GIZMOBLOWUPTYPE;

#define BLOWUP_HIT_BATARANG 2
#define BLOWUP_HIT_BOLT 3
#define BLOWUP_HIT_CARRIED 7
#define BLOWUP_HIT_TRANSFORM 8
#define BLOWUP_HIT_EXPLOSION 9

typedef struct GIZMOBLOWUP {
    // size 0x114

    union { // size 0x40
        NUMTXTcs transform;

        struct {                 // size 0x40
            u8 unknown_00[0x30]; // 0x000
            NUVEC position;      // 0x030
            u32 unknown_3c;      // 0x03c
        };
    }; // 0x000

    u8 pad40[0x54];

    union { // size 0x4
        u32 status_flags;

        struct {                         // size 0x4
            u32 blown_up : 1;            // 0x094:0
            u32 unknown_status_1 : 13;   // 0x094:1
            u32 visible : 1;             // 0x094:14
            u32 drawn : 1;               // 0x094:15
            u32 update_mid_position : 1; // 0x094:16
            u32 unknown_status_17 : 6;   // 0x094:17
            u32 active : 1;              // 0x094:23
            u32 blowup_pending : 1;      // 0x094:24
            u32 unknown_status_25 : 3;   // 0x094:25
            u32 secondary_output : 1;    // 0x094:28
        };
    }; // 0x094

    u8 pad98[0xc];
    GIZMOBLOWUPTYPE *type; // 0xa4
    u8 pada8[0x66];
    u8 damage; // 0x10e
    u8 pad10f[0x5];
} GIZMOBLOWUP;

void *FUN_007ddc00(void *, int);
typedef GIZMOBLOWUP *(*FUN_007ddc00_fn)(struct gameobject_s *, NUVEC *, i32, f32, NUVEC *, NUVEC *, struct bolt_sTcs *, u32, u8 *);

typedef struct bolt_sTcs {
    // size 0x138
    struct BOLTTYPE_s *type;
    struct gameobject_s *owner; // 0x4
    u8 pad08[0x80];
    NUVEC position; // 0x88
    u8 pad94[0x34];
    f32 time; // 0xc8
    u8 padcc[0x8];
    f32 radius; // 0xd4
    u8 padd8[0x18];

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u32 : 9;                // 0x0f0:0
            u32 single_point : 1;   // 0x0f0:9 the collision points are the position alone, not a line along the bolt
            u32 : 2;                // 0x0f0:10
            u32 faces_velocity : 1; // 0x0f0:12 turned along the velocity whenever it changes
        };
    }; // 0x0f0

    u8 padf4[0x4];
    u16 hit_flags; // 0xf8
    u8 padfa[0x6];
    u8 active;  // 0x100
    u8 type_id; // 0x101
    u8 pad102[0x36];
} BOLTTcs;

struct BoltPart_s *Bolt_HitParts(struct bolt_s *, struct nuvec_s *, struct nuvec_s *, struct nuvec_s *, float, int);
typedef struct PART *(*Bolt_HitParts_fn)(BOLTTcs *, NUVEC *, NUVEC *, NUVEC *, f32, i32);
void UpdateExplosion_Generic(struct EXPLOSION *);
extern "C" void GameCam_HitJudder(void);
void NewRumble(struct nupad_s *, float, int);
typedef void (*NewRumble_fn)(i32);
typedef void (*FUN_009195d0_fn_9198f0)(struct Unklb1x_5f6_eb0Obj *);
typedef void (*FUN_009195d0_fn)(i32, i32);
extern "C" i32 CannotKill(u32 *);
extern f32 FRAMETIME;
i32 SphereSphereOverlapScaleY(NUVEC *, f32, f32, NUVEC *, f32, f32);
i32 ParticlesPerSecond(f32, f32);
int FUN_008eb780(struct APIDEBRISSYS_s *, int, struct nuvec_s *, int, u16, u16);
typedef i32 (*FUN_008eb780_fn)(APIDEBRISSYS *, i32, NUVEC *, i32, u16, u16);
struct BoltTypeIndy *FUN_00860550(int, struct WORLDINFO_s *);
typedef struct BOLTTYPE_s *(*FUN_00860550_fn)(i32, struct WORLDINFO_s *);
typedef f32 (*NuFsqrt_fn_9198f0)(f32 f);
extern "C" f32 NuTrigTable[32768];
#define NU_SIN_LUT(ang) NuTrigTable[(i32)(ang) >> 1 & 0x7fff]
#define NU_COS_LUT(ang) NuTrigTable[((i32)(ang) + 0x4000) >> 1 & 0x7fff]

static void Explosion_Feedback(EXPLOSIONTcs *explosion) {
    if ((explosion->flags & EXPLOSION_SHAKE) != 0) {
        NewRumbleAllPlayers(0.5f, 0.1f, 0, 0);
        GameCam_HitJudder();
    } else if (explosion->owner != NULL) {
        ((NewBuzz_fn)((NewBuzz_fn_9198f0)NewBuzz))(explosion->owner->player.pad->bound_pad, 0.1f, 0);
    }
}

extern f32 ExplosionKnockbackScale;

void UpdateExplosion_Generic(struct EXPLOSION *explosion_) {
    EXPLOSIONTcs *explosion = (EXPLOSIONTcs *)explosion_;
    f32 progress;
    f32 radius;
    f32 inverse;
    f64 vertical_offset;
    f32 squared;
    f32 normalized;
    u16 angle;
    u32 hit_flags;
    i32 i;
    i32 count;
    i32 hit_character = 0;
    i32 damage;
    i32 vulnerable;
    u32 hit_type;
    NUVEC position;
    NUVEC maximum;
    NUVEC minimum;
    NUVEC points[3];
    GAMEOBJECT *target;
    GAMEOBJECT *object;
    GAMEOBJECT *source;
    BOLTTcs bolt;
    f32 x;
    f32 z;
    progress = explosion->time / explosion->duration;
    radius = explosion->radius * progress;
    angle = explosion->random_angle;
    if ((explosion->flags & EXPLOSION_AS_BOLT) != 0) {
        vertical_offset = (f64)progress * 0.1f;
        for (i = 0; i < 5; ++i) {
            count = ParticlesPerSecond(40.0f, FRAMETIME);
            f32 centre_x = explosion->position.x;
            f32 centre_y = explosion->position.y;
            f32 centre_z = explosion->position.z;
            f64 rim_x = radius * NU_SIN_LUT(angle) + centre_x;
            f64 rim_z = radius * NU_COS_LUT(angle) + centre_z;
            position.x = rim_x;
            position.y = vertical_offset + centre_y;
            position.z = rim_z;
            ((FUN_008eb780_fn)FUN_008eb780)(WORLD->game_debris_sys, explosion->effect_id, &position, count, 0, 0);
            angle += 0x3333;
        }
    }
    minimum.x = explosion->position.x - radius;
    minimum.z = explosion->position.z - radius;
    maximum.x = radius + explosion->position.x;
    maximum.z = radius + explosion->position.z;
    minimum.y = explosion->position.y - radius;
    maximum.y = radius + explosion->position.y;
    if ((explosion->flags & EXPLOSION_CARRIED) == 0) {
        target = (*(GAMEOBJECT **)&Obj);
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
            object = target;
            if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
                object->dead != 0) {
                continue;
            }
            if (((*(CHARACTER_CONTEXT_INFO **)&CInfo)[target->player.character_context].flags & 0x8000) != 0 ||
                ((*(CHARACTER_CONTEXT_INFO **)&CInfo)[target->player.character_context].flags & 0x20000000) != 0) {
                continue;
            }
            if ((object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_GHOST) != 0) {
                continue;
            }
            if ((explosion->flags & EXPLOSION_SPARES_DROIDS) != 0 && (object->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
                continue;
            }
            if ((explosion->flags & EXPLOSION_SPARES_PLAYERS) != 0 && object->player_index != -1) {
                continue;
            }
            if ((explosion->flags & EXPLOSION_KNOCKBACK) == 0 &&
                ((U64_PAIR(object->collision_identity_mask) & U64_PAIR(explosion->hit_identity_mask)) != 0 || explosion->owner == target)) {
                continue;
            }
            if (object->collision_min.x > maximum.x || object->collision_max.x < minimum.x || object->collision_min.y > maximum.y ||
                object->collision_max.y < minimum.y || object->collision_min.z > maximum.z || object->collision_max.z < minimum.z) {
                continue;
            }
            if (!SphereSphereOverlapScaleY(&object->collision_position, object->bounds_radius, object->bounds_half_height,
                                           &explosion->position, radius, radius)) {
                continue;
            }
            if ((explosion->flags & EXPLOSION_KNOCKBACK) != 0) {
                x = object->collision_position.x - explosion->position.x;
                z = object->collision_position.z - explosion->position.z;
                if (x == 0.0f && z == 0.0f) {
                    x = ((qrand_fn_9198f0)qrand)() * (1.0f / 65535.0f) - 0.5;
                    z = ((qrand_fn_9198f0)qrand)() * (1.0f / 65535.0f) - 0.5;
                }
                squared = x * x + z * z;
                inverse = 1.0f / ((NuFsqrt_fn_9198f0)NuFsqrt)(squared);
                normalized = x * inverse;
                object->movement_direction_x = normalized * ExplosionKnockbackScale;
                normalized = (f32)(z * inverse);
                object->movement_direction_z = normalized * ExplosionKnockbackScale;
            }
            if (hit_character || (explosion->flags & EXPLOSION_HITS_CHARACTERS) == 0) {
                continue;
            }
            if ((U64_PAIR(object->collision_identity_mask) & U64_PAIR(explosion->hit_identity_mask)) != 0 || target == explosion->owner ||
                target->spawn_protection_timer > 0.0f || (target->flags_ef0 & 0x400000) != 0) {
                continue;
            }
            if (object->player_index != -1 && !(target->vehicle_hit_timer <= 0.0f) && (explosion->flags & EXPLOSION_HITS_FLICKERING) == 0) {
                continue;
            }
            if (explosion->owner != NULL && (CannotKill(NULL) != 0 || (explosion->flags & 0x10010) == 0) &&
                (object->player_index != -1 || explosion->owner->player_index == -1) &&
                (object->player_index == -1 || (explosion->owner->player_index != -1 && target->player.shield_scale != 1.0f)) &&
                ((explosion->owner->flags_1f8 ^ object->flags_1f8) & 1) == 0) {
                continue;
            }
            explosion->hit_identity_mask[0] |= object->collision_identity_mask[0];
            explosion->hit_identity_mask[1] |= object->collision_identity_mask[1];
            vulnerable = 1;
            if ((f64)target->player.shield_scale >= (f64)0.99f) {
                ((ObjHitShield_fn)ObjHitShield)(explosion->owner, target, target->player.shield_hitpoints, NULL);
                if ((explosion->flags & EXPLOSION_KILLS) == 0) {
                    vulnerable = 0;
                }
            }
            if (vulnerable && !saga_fn_CannotKill(target)) {
                if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && Player_HasInvincibility(target)) {
                    damage = 0;
                } else if ((explosion->flags & EXPLOSION_KILLS_NON_BOSS) != 0 && (target->portal_flags & APIOBJECT_BOSS) == 0) {
                    damage = -1;
                } else if ((explosion->flags & EXPLOSION_KILLS) != 0 && (target->portal_flags & APIOBJECT_BOSS) == 0 &&
                           target->current_hp > 0) {
                    damage = -1;
                } else {
                    damage = explosion->damage;
                }
                source = explosion->owner;
                if (source == NULL) {
                    if (explosion->player_index == 0) {
                        source = ((struct gameobject_s **)&Player)[0];
                    } else if (explosion->player_index == 1) {
                        source = ((struct gameobject_s **)&Player)[1];
                    }
                }
                hit_flags = explosion->hit_flags | OBJHIT_EXPLOSION;
                if ((explosion->flags & EXPLOSION_TRANSFORM) != 0) {
                    hit_flags |= 0x4000;
                }
                if (((ObjHitObj_fn)ObjHitObj)(source, target, damage, hit_flags, 0, 1) == 2) {
                    if (source != NULL) {
                        saga_fn_NewRumble(source->player.pad->bound_pad, 0.5f, 0);
                    }
                    ++explosion->kill_count;
                    if ((explosion->flags & EXPLOSION_TRANSFORM) != 0 && (explosion->player_index == 0 || explosion->player_index == 1) &&
                        Arcade != 0) {
                        if (object->player_slot == 0 || object->player_slot == 1) {
                            ((FUN_009195d0_fn)((FUN_009195d0_fn_9198f0)FUN_009195d0))(object->player_slot == 0, 0);
                        } else if (object->player_index == -1) {
                            ((NewRumble_fn)NewRumble)(explosion->player_index);
                        }
                    }
                }
                Explosion_Feedback(explosion);
            }
            hit_character = 1;
        }
    }
    if (!hit_character && (explosion->flags & EXPLOSION_HITS_BLOWUPS) != 0) {
        if ((explosion->flags & EXPLOSION_AS_BOLT) != 0) {
            hit_type = BLOWUP_HIT_BOLT;
        } else if ((explosion->flags & EXPLOSION_CARRIED) != 0) {
            hit_type = BLOWUP_HIT_CARRIED;
        } else if ((explosion->flags & EXPLOSION_TRANSFORM) != 0) {
            hit_type = BLOWUP_HIT_TRANSFORM;
        } else {
            hit_type = (explosion->flags & EXPLOSION_BLOWUP_EXPLOSION) != 0 ? BLOWUP_HIT_EXPLOSION : BLOWUP_HIT_BATARANG;
        }
        if (((FUN_007ddc00_fn)FUN_007ddc00)(explosion->owner, &explosion->position, 1, radius, &minimum, &maximum, NULL, hit_type, NULL)) {
            Explosion_Feedback(explosion);
            return;
        }
    }
    if (!((explosion->flags & EXPLOSION_CARRIED) == 0 && (explosion->flags & EXPLOSION_HITS_PARTS) != 0)) {
        return;
    }
    bolt.owner = explosion->owner;
    bolt.active = 0;
    bolt.flags = 0x200;
    points[1] = explosion->position;
    bolt.position = explosion->position;
    bolt.type_id = 1;
    bolt.type = ((FUN_00860550_fn)FUN_00860550)(1, WORLD);
    if (((Bolt_HitParts_fn)Bolt_HitParts)(&bolt, points, &minimum, &maximum, radius, 0) != NULL) {
        Explosion_Feedback(explosion);
    }
}

void UpdateExplosions(void) {
    i32 i;
    EXPLOSION *explosion = Explosion;
    f32 time;
    for (i = 0; i < 8; ++i, ++explosion) {
        if (explosion->field_0x1c < explosion->field_0x20) {
            time = FRAMETIME + explosion->field_0x1c;
            explosion->field_0x1c = time;
            if (explosion->field_0x1c >= explosion->field_0x20) {
                explosion->field_0x1c = explosion->field_0x20;
            } else {
                if (explosion->object != 0 && (((ExplOwner5f7710 *)explosion->object)->flags_1fc & 1) == 0) {
                    explosion->object = 0;
                }
                UpdateExplosion_Generic(explosion);
            }
        }
    }
}
