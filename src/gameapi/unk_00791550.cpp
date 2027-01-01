// from lb1 gameapi/unk_00631020.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct ANIMPACKET_s;
struct FRAME_PAD;
struct Unk_GameObject50_0c;
struct nupad_s;
struct ANIMPACKET_s;
struct nupad_s;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s;

struct CABLE_s {
    u8 pad00[0x4];
    GameObject_s *target; // 0x4
    u8 pad08[0x1f4];
};

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct LEVELDATA_s *current_level; // 0x130
    struct AREADATA_s *area;           // 0x134
    u8 pad138[0x5290];
};

struct CABLE_s;
struct GAMEPAD_s;

struct Unk_CharAnimConfig {
    u8 pad00[0x4];

    union {
        u32 flags4; // 0x04
        u8 b4;      // 0x04 low byte
    };

    u8 pad08[0x20];
};

struct Unk_GameObject50 {
    u8 pad00[0x8];
    Unk_CharAnimConfig **animation_configs; // 0x8

    union {
        Unk_GameObject50_0c *p0c; // 0x0c
        i32 *animations;          // 0x0c, indexed by animation, 0 = none
    };

    u8 pad10[0x8];
};

struct Unk_GameObject54_24 {
    u8 pad00[0x17c];
    f32 fbc; // 0x17c
    u8 pad180[0x84];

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

    u8 pad208[0x8];

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    };

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    };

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
    u8 pad00[0xc];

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

    u8 pad10[0x1c];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

struct GameObject_s {
    u8 pad00[0x48];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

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

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x6];
    char b24c;       // 0x6c
    i8 ground_flags; // 0x6d
    char b257;       // 0x6e
    u8 pad6f[0x1f];
    u16 facing_angle;          // 0x8e
    u16 movement_facing_angle; // 0x90
    nuvec_s position;          // 0x92
    u8 pad9e[0x216];

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad2b8[0x548];
    f32 f988;          // 0x800
    f32 context_timer; // 0x804
    u8 pad808[0x4];
    f32 f994;             // 0x80c
    f32 context_duration; // 0x810
    u8 pad814[0xc];
    GameObject_s *force_target; // 0x820
    u8 pad824[0x24];
    i16 context_animation; // 0x848
    u8 pad84a[0x7];
    u8 context_phase;       // 0x851
    char character_context; // 0x852
    u8 pad853[0x9];

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    u8 pad860[0xed0];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0xd4];
    f32 delayed_turn_timer; // 0x1808
    u8 pad180c[0x60];
    f32 f1228; // 0x186c
    u8 pad1870[0x28];
    f32 f1254; // 0x1898
    u8 pad189c[0x1a0];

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

    u8 pad1a44[0xc];
    u8 jump_variant_state; // 0x1a50
    u8 pad1a51[0x2a3];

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

    u8 pad1d04[0x64];
    nuvec_s facing_direction; // 0x1d68
    u8 pad1d74[0x11c];
    CABLE_s *cable157c; // 0x1e90
    u8 pad1e94[0x34];
    i16 character_id; // 0x1ec8
    u8 pad1eca[0x52];
    GameObject_s *opponent; // 0x1f1c
    u8 pad1f20[0x5c];
    i16 jump_animation; // 0x1f7c
    u8 pad1f7e[0xa];
    struct Unk_GameObject4 *p4; // 0x1f88

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    };

    u8 pad1fc0[0xc];
    Unk_GameObject50 *p50; // 0x1fcc
    Unk_GameObject54 *p54; // 0x1fd0
    nuvec_s velocity;      // 0x1fd4
    u8 pad1fe0[0xc];
    nuvec_s collision_position; // 0x1fec
    u8 pad1ff8[0x130];
    f32 radius; // 0x2128
    u8 pad212c[0x58];
    i8 surface; // 0x2184
    u8 pad2185[0x2];
    u8 b254; // 0x2187
};

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AIPACKET_s;

struct Unk_AIPacketObj {
    // size 0x270
    GameObject_s *obj;
    u8 pad04[0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x18];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x170];

    union {
        u32 flags; // 0x1fc, bit 0: in use

        struct {
            u32 : 7;
            u32 player_controlled : 1; // 0x80
        };
    };

    u8 pad200[0x70];
};

struct AIPACKET_s {
    u8 pad00[0xe4];
    APIOBJECT_s *opponent; // 0xe4
    u8 pade8[0x108];

    union {
        u32 flags; // 0x1f0

        struct {
            u32 movement_mode : 3; // bits 0-2, AIMoveInstruction
            u32 : 6;
            u32 circle_clockwise : 1; // bit 9, Action_CircleLocator
            u32 : 1;
            u32 opponent_is_a_threat : 1; // bit 11
            u32 : 3;
            u32 antinode_clockwise : 1; // bit 15
        };
    };

    u8 pad1f4[0xa8];
};

typedef struct AREADATA_s {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
    u8 padc4[0x4];
    u8 index; // 0xc8
    u8 padc9[0x3];
} AREADATA;

struct TERRSURFACE_s {
    u8 pad00[0x14];
    u32 flags; // 0x14
    i16 sfx;   // 0x18
    u8 pad1a[0x2];
};

#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x4];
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

extern f32 lb1_var_00965064;
extern f32 g_unk00ec64b4;
extern f32 g_unk00ec64b8;
extern f32 g_unk00ec64bc;
extern f32 g_unk00ec64c0;
extern f32 g_unk00ec64c4;
extern f32 g_unk0096507c;
extern u32 g_unk01056c68;

struct GCData00631be0 {
    u8 pad00[0x202];
    u32 flags13c; // 0x22a
    u8 pad22e[0x10];
    u32 flags14c; // 0x23a
    u8 pad23e[0x88];
    u16 sfx; // 0x2a4
    u8 pad2a6[0x4];
    u8 pad_2ac[0xec];
};

struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
i32 GameAudio_GetSfxId(i32 id);

struct Unk631120ClimbType {
    u32 flags;    // 0x0
    char pad[24]; // 0x4
};

struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern i32 g_unk00ec6f28;
extern i32 g_unk00960574;
extern i16 g_unk00ec7ae4;
extern i16 lb1_var_009618ac;
extern i32 g_unk00ec66d0;
extern i32 g_unk0105d100;
extern u16 id_BATBIKE;
extern f32 FRAMETIME;
i32 FUN_00852af0(GameObject_s *obj);
void Hint_SetComplete(i32 id);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);

void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32 mode);

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

extern f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

#define UNK631120_CLIMB_200(o)                                                                                                             \
    ((o)->surface >= 0 && (o)->surface < 0x20 && (((Unk631120ClimbType *)ClimbTypes)[(o)->surface].flags & 0x200))

void FUN_00791550(GameObject_s *obj) {
    if (g_unk00ec6f28 == -1) {
        return;
    }
    u32 cls = obj->p54->p24->flags14c;
    i32 sel = (cls & 0x2000) && g_unk00960574 != -1 && obj->character_context == g_unk00960574;
    i32 held = (cls & 0x4000) && FUN_00852af0((GameObject_s *)obj);
    if (obj->character_context == g_unk00ec6f28) {
        if (obj->p50->animations[obj->context_animation] != 0 &&
            AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->context_animation, 1, 0) == 0) {
            return;
        }
        if (!(obj->context_variant_flags & 0x200) && UNK631120_CLIMB_200(obj)) {
            NewRumble(obj->p112c->pad, 0.3f, 0);
            obj->f988 = g_unk00ec64b8;
            obj->context_variant_flags |= 0x200;
        }
        if ((obj->context_variant_flags & 0x200) && !(obj->context_variant_flags & 0x40) && !UNK631120_CLIMB_200(obj)) {
            if (obj->p54->p24->flags14c & 8) {
                if ((u8)obj->b24c != 0xff && g_unk0105d100 != 0) {
                    obj->velocity.y = g_unk00ec64c4;
                    GameAudio_PlaySfx(0xaa, &obj->collision_position, 0, 0);
                } else {
                    obj->velocity.y = g_unk00ec64c0;
                }
                if (obj->cable157c != 0 && obj->cable157c->target != 0) {
                    if (obj->character_id == (i16)id_BATBIKE) {
                        ((AIPACKET_s *)obj->cable157c->target->p4)->opponent = 0;
                    }
                    obj->cable157c->target->velocity.y = g_unk0096507c;
                }
                NewRumble(obj->p112c->pad, 0.4f, 0);
            }
            obj->context_variant_flags |= 0x40;
        }
        f32 t = obj->f994 + FRAMETIME;
        obj->f994 = t;
        if (obj->context_variant_flags & 0x40) {
            obj->context_timer += FRAMETIME;
            if ((u8)obj->ground_flags & 2) {
                if (!UNK631120_CLIMB_200(obj)) {
                    obj->character_context = -1;
                }
            }
            return;
        }
        if (!(obj->context_variant_flags & 0x200) && obj->context_duration <= t) {
            obj->character_context = -1;
            ((FUN_0078ed40_fn)FUN_0078ed40)(obj->p112c->pad, 2, 0);
            return;
        }
        f32 rate = obj->f988 == g_unk00ec64b8 ? 6.0f : 4.0f;
        if (ParticlesPerSecond(rate, FRAMETIME) > 0) {
            ((FUN_0078ed40_fn)FUN_0078ed40)(obj->p112c->pad, 1, 0);
        }
        return;
    }
    if (!(obj->p54->p24->flags14c & 8)) {
        if (sel == 0) {
            return;
        }
    } else if (sel == 0 && held == 0) {
        if ((u8)obj->ground_flags == held) {
            return;
        }
        if (FUN_00852af0((GameObject_s *)obj) == 0) {
            return;
        }
    }
    if (obj->flags1fc & 0x80) {
        obj->flags1310 |= 0x4;
    }
    if (UNK631120_CLIMB_200(obj)) {
        sel = 2;
    } else {
        if (!(obj->p112c->buttons_pressed & g_unk01056c68) || sel != 0 || g_unk0105d100 != sel) {
            return;
        }
        sel = 1;
    }
    obj->character_context = (i8)g_unk00ec6f28;
    if (g_unk00ec7ae4 != -1 && obj->p50->animations[g_unk00ec7ae4] != 0) {
        obj->context_animation = g_unk00ec7ae4;
    } else {
        obj->context_animation = lb1_var_009618ac;
    }
    if (obj->p50->animations[obj->context_animation] != 0 && !(obj->p50->animation_configs[obj->context_animation]->b4 & 2)) {
        obj->context_duration = FUN_007aef20(obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
    } else {
        obj->context_duration = lb1_var_00965064;
    }
    obj->context_variant_flags &= ~0x40u;
    obj->f994 = obj->context_timer = 0.0f;
    obj->f1228 = 1.0f;
    GameAudio_PlaySfx(0xaa, &obj->collision_position, 0, 0);
    NewRumble(obj->p112c->pad, 0.4f, 0);
    if (sel == 2) {
        if (g_unk0105d100 != 0) {
            obj->f988 = g_unk00ec64bc;
            obj->context_variant_flags |= 0x200;
        } else {
            obj->f988 = g_unk00ec64b8;
            obj->context_variant_flags |= 0x200;
        }
    } else {
        obj->f988 = g_unk00ec64b4;
        obj->context_variant_flags &= ~0x200u;
    }
    if ((obj->flags1fc & 0x80) && g_unk00ec66d0 != -1) {
        Hint_SetComplete(g_unk00ec66d0);
    }
}

extern WORLDINFO_s *WORLD;

struct Unk00631610Obj {
    u8 pad00[0x1e];
    u8 b16; // 0x1e
};

extern GameObject_s *g_unk01056a98[8];
extern GameObject_s *Player[8];

i32 FUN_00791a50(Unk00631610Obj *obj) {
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    if (obj->b16 != 0) {
        return 0;
    }
    for (i32 i = 0; i < 32; i++) {
        if (((GameObject_s *)Player[i]) != 0 && (((GameObject_s *)Player[i])->flags1310 & 0x4)) {
            return 1;
        }
    }
    return 0;
}

i32 GCData_GetSfxId(i32 index) {
    if ((i16)((GCData00631be0 *)GCDataList)[index].sfx != -1) {
        return (i16)((GCData00631be0 *)GCDataList)[index].sfx;
    }
    if ((((GCData00631be0 *)GCDataList)[index].flags13c & 0x100000) && !(((GCData00631be0 *)GCDataList)[index].flags14c & 0x100)) {
        return GameAudio_GetSfxId(0x72);
    }
    return 0;
}

extern i32 g_unk00ec6f50;

struct Unk631c30Obj {
    u8 pad00[0x851];
    u8 b9d9;          // 0x851
    signed char b9db; // 0x852
    u8 pad853[0x189];
};

i32 FUN_00791e10(Unk631c30Obj *o) {
    if (o->b9db != -1) {
        if (o->b9db == g_unk00ec6f50) {
            return 1;
        }
        if (o->b9db == g_unk00960574 && o->b9d9 == 2) {
            return 1;
        }
    }
    return 0;
}

struct Anim631c70 {
    u8 n; // 0x0
    u8 pad01[0x13];
    i32 a[5];  // 0x14
    i32 b[16]; // 0x28
};

struct Obj631c70 {
    u8 pad00[0x90];
    u16 f5a; // 0x662
    u8 pad664[0x7bc];
    u16 f246; // 0x84e
    u8 pad850[0xf04];
    Anim631c70 *anim; // 0x1754
    u8 pad1758[0x148];
    f32 f1254; // 0x1984
    u8 pad1988[0x190];
    u16 f1304; // 0x1a34
    u16 f1306; // 0x1a36
    u16 f1308; // 0x1a38
    u8 pad1a3a[0x6];
    u32 flags; // 0x1a40
    u8 pad1a44[0x590];
    u16 f58; // 0x1fd4
    u8 pad1fd6[0x2];
};

void FUN_007927a0(Obj631c70 *obj) {
    obj->flags &= ~8u;
    obj->f58 = obj->f5a = obj->f246 = obj->f58 + 0x8000;
    if (obj->anim) {
        for (i32 i = 0; i < obj->anim->n; i++) {
            obj->anim->a[i] += 0x8000;
            i32 *q = &obj->anim->a[i];
            obj->anim->b[i] = 0x8000 - obj->anim->b[i];
        }
    }
    obj->flags &= ~0x10u;
    obj->f1254 = 1.0f;
    obj->f1306 = 0;
    obj->f1304 = 0;
    obj->f1308 = 0;
}
