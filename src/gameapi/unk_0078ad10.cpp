// from lb1 gameapi/unk_005c1280.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;

typedef struct PLAYERSTARTENTRY_s {
    nuvec_s *pos; // 0x0
    u8 pad04[0x8];
    i16 angle; // 0xc
    u8 pad0e[0x2];
} PLAYERSTARTENTRY;

struct GAMEPAD_s;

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
    u8 pad6d[0x2];
    u8 b259; // 0x6f
    u8 pad70[0x7da];
    i16 s9d2; // 0x84a
    u8 pad84c[0x4];
    u8 b9d8; // 0x850
    u8 pad851[0x7];
    u8 action_movement_state; // 0x858
    u8 jump_sequence;         // 0x859
    u8 pad85a[0xa];
    f32 f9e8;  // 0x864
    char b9ec; // 0x868
    u8 pad869[0x172];
    char character_context; // 0x9db
    u8 pad9dc[0xd54];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x34];
    GameObject_s *p1158; // 0x1768
    u8 pad176c[0x40];
    i32 i11b0; // 0x17ac
    u8 pad17b0[0x8];
    i32 i11bc; // 0x17b8
    u8 pad17bc[0x28];
    f32 communicate_blend;  // 0x17e4
    f32 jump_reentry_timer; // 0x17e8
    u8 pad17ec[0x4];
    f32 f11cc; // 0x17f0
    u8 pad17f4[0x8];
    f32 weapon_scale;      // 0x17fc
    f32 weapon_scale_rate; // 0x1800
    u8 pad1804[0x14];

    union {
        f32 hit_cooldown[5]; // 0x11f4

        struct {
            f32 f11f4;             // 0x11f4
            f32 f11f8;             // 0x11f8
            f32 f11fc;             // 0x11fc
            f32 f1200;             // 0x1200
            f32 quick_shoot_timer; // 0x1204
        };
    };

    u8 pad182c[0x10];
    f32 f11f0; // 0x183c
    u8 pad1840[0xc];
    f32 f1228; // 0x184c
    u8 pad1850[0x10];
    f32 fall_animation_timer; // 0x1860
    u8 pad1864[0x8];
    f32 f1208; // 0x186c
    u8 pad1870[0x4];
    f32 f1250; // 0x1874
    u8 pad1878[0x8];
    f32 f11d0; // 0x1880
    u8 pad1884[0x34];
    f32 f1264; // 0x18b8
    u8 pad18bc[0x8];
    f32 f1270; // 0x18c4
    u8 pad18c8[0x8];
    f32 f1274; // 0x18d0
    u8 pad18d4[0x4c];
    i16 s12fc; // 0x1920
    u8 pad1922[0x2];
    i16 s1300; // 0x1924
    i16 s1302; // 0x1926
    u8 pad1928[0x8];

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1938[0x104];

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

    u8 pad1a40[0x10];
    u8 jump_variant_state; // 0x1a50
    u8 weapon_scale_state; // 0x1a51
    u8 pad1a52[0xe];
    u8 b132b; // 0x1a60
    u8 pad1a61[0x467];
    i16 character_id; // 0x1ec8
    u8 pad1eca[0x96];
};

typedef struct nuvec_s NUVEC;
struct GIZAIMESSAGE_s;

struct GAMEPAD_s {
    u8 pad00[0x5a];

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

extern PLAYERSTARTENTRY PlayerStart[8];
extern GameObject_s *Player[8];
extern GameObject_s *player;
extern GameObject_s *player2;
extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);
i32 qrand(void);

struct Unk00ad2110 {
    u8 pad00[0x30];
    f32 f28; // 0x30
};

extern GIZAIMESSAGE_s *g_unk0105c1ac;

extern GameObject_s *g_unk01056a98[8];

GameObject_s *Player_FindByID(i32 id) {
    for (i32 i = 0; i < 8; i++) {
        GameObject_s *object = g_unk01056a98[i];
        if (object != 0 && (object->flags1fc & 1) && (object->flags1fc & 0x2000) && object->character_id == id) {
            return object;
        }
    }
    return 0;
}

nuvec_s *Player_StartPos(GameObject_s *obj) {
    i32 index;
    if (obj->b24c >= 0 && obj->b24c < 32) {
        index = obj->b24c;
    } else {
        index = obj->b259;
    }
    index %= 32;
    return PlayerStart[index].pos != 0 ? PlayerStart[index].pos : PlayerStart[0].pos;
}

void SetPlayer() {
    if (Player[0] != 0 && (Player[0]->flags1fc & 0x80)) {
        player = Player[0];
        if (Player[0]->flags1418 & 0x800) {
            player = Player[0]->p1158;
        }
        if (Player[1] != 0 && (Player[1]->flags1fc & 0x80)) {
            player2 = Player[1];
            if (Player[1]->flags1418 & 0x800) {
                player2 = Player[1]->p1158;
            }
        } else {
            player2 = 0;
        }
    } else if (Player[1] != 0 && (Player[1]->flags1fc & 0x80)) {
        player = Player[1];
        player2 = 0;
        if (Player[1]->flags1418 & 0x1) {
            player = Player[1]->p1158;
        }
    } else {
        player = 0;
    }
    if ((Unk00ad2110 *)g_unk0105c1ac != 0) {
        f32 v = player2 != 0 ? 1.0f : 0.0f;
        ((Unk00ad2110 *)g_unk0105c1ac)->f28 = v;
    }
}

void ReleaseBuildIt(GameObject_s *object, i32 a);
void FUN_0091c350(GameObject_s *object);
void FUN_007fde70(GameObject_s *object);
void SuperCarry_Release(GameObject_s *object);
i32 FUN_00958c60(GameObject_s *object);
void ClearInnerFlag4(GameObject_s *object);
void FUN_009286b0(GameObject_s *object);
void FUN_008e4e30(GameObject_s *object);
void ZipUp_Release(GameObject_s *object);

void Player_ClearContext(GameObject_s *object, i32 mode) {
    ReleaseBuildIt(object, 0);
    FUN_0091c350(object);
    if (Player_ClearContextFn != 0) {
        Player_ClearContextFn(object, mode);
    }
    FUN_007fde70(object);
    SuperCarry_Release(object);
    FUN_00958c60(object);
    object->flags1310 &= ~0x6000;
    ClearInnerFlag4(object);
    FUN_009286b0(object);
    FUN_008e4e30(object);
    ZipUp_Release(object);
}

extern i32 lb1_var_009604c0;

void ReleaseTakeOver(struct GameObject_s *, int, int);
typedef void (*ReleaseTakeOver_fn)(GameObject_s *object, i32 unk);

void FUN_0078af90(GameObject_s *object) {
    object->f9e8 = 0.0f;
    object->b9ec = -1;
    if (object->flags130c & 0x80000) {
        object->weapon_scale = 1.0f;
    } else {
        object->weapon_scale = 0.0f;
    }
    object->weapon_scale_rate = 5.0f;
    object->f11cc = 0.0f;
    object->weapon_scale_state = 0;
    object->communicate_blend = 0.0f;
    object->character_context = -1;
    object->jump_reentry_timer = 0.0f;
    object->jump_sequence = 0;
    object->action_movement_state = 0;
    object->p112c->runtime_flags &= ~4;
    object->p112c->runtime_flags &= ~0x10;
    object->flags130c &= ~0x400;
    object->i11bc = 0;
    object->i11b0 = 0;
    i32 r = qrand();
    object->f11f0 = 0.0f;
    object->quick_shoot_timer = 0.0f;
    object->f1208 = 0.0f;
    object->f11d0 = 0.0f;
    object->b132b = r / 0x8000;
    object->f1228 = 0.0f;
    object->fall_animation_timer = 0.0f;
    object->s12fc = -1;
    object->s1300 = -1;
    object->s1302 = -1;
    object->s9d2 = 0;
    object->b9d8 = 0;
    object->jump_variant_state = 0;
    if (object->character_context == lb1_var_009604c0) {
        ((ReleaseTakeOver_fn)ReleaseTakeOver)(object, 1);
    }
    object->f1250 = 0.0f;
    object->f1264 = 0.0f;
    object->f1270 = 0.0f;
    object->f1274 = 0.0f;
}
