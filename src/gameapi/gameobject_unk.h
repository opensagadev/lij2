#pragma once
// GameObject_s: only fields with evidence; size 0x1648 from the stride of the
// object array walked in Condition_CharacterTypeExists.

#include "../nu2api/gamelib/sock_unk.h"
#include "../nu2api/numath/nuvec.h"

struct CABLE_s;
struct nupad_s;

struct Unk_GameObject50_08_204 {
    u8 pad0[4];
    u32 flags4; // 0x04
};

struct Unk_GameObject50_08 {
    u8 pad0[0x204];
    Unk_GameObject50_08_204 *p204; // 0x204
};

struct Unk_GameObject50_0c {
    u8 pad0[0x104];
    void *p104; // 0x104
    u8 pad1[0x204 - 0x108];
    void *p204; // 0x204
    u8 pad2[0x2c8 - 0x208];
    i32 i2c8; // 0x2c8
};

struct Unk_GameObject50 {
    u8 pad0[8];
    Unk_GameObject50_08 *p08; // 0x08
    Unk_GameObject50_0c *p0c; // 0x0c
    u8 pad10[4];
    void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
    u8 pad00[0x164 - 0x0];
    f32 tiptoe_speed; // 0x164
    f32 walk_speed;   // 0x168
    f32 run_speed;    // 0x16c
    u8 pad170[0x178 - 0x170];
    f32 fbc; // 0x178, GameShadow: 0 = ignore hover layer
    u8 pad17c[0x19c - 0x17c];
    f32 collision_radius; // 0x19c, GameObjectDimensions (times f152c)
    u8 pad1a0[0x1f8 - 0x1a0];
    u32 flags13c; // 0x1f8, ability bits (Condition_HasAbility)
    u8 pad1fc[0x200 - 0x1fc];
    u32 flags144; // 0x200
    u32 flags148; // 0x204
    u32 flags14c; // 0x208, 0x10000000 = Condition_GotGun override
    u8 b150;      // 0x20c, bit 1: Player_HasFastBuild
    u8 pad20d[0x292 - 0x20d];
    i16 s1d6; // 0x292
    u8 pad294[0x298 - 0x294];
    u8 b1dc[1]; // 0x298
    u8 pad299[0x2cf - 0x299];
    i8 collision_locator; // 0x2cf, GameObjectDimensions: -1 = none
    u8 pad2d0[0x2d1 - 0x2d0];
    i8 model_origin_locator; // 0x2d1, GameObjectOrigin: -1 = none (saga
    u8 pad2d2[0x2d3 - 0x2d2];
    i8 hat_locator2; // 0x2d3, LoseHat fallback locator
    i8 hat_locator;  // 0x2d4
    u8 pad2d5[0x2e2 - 0x2d5];
    u8 b226; // 0x2e2, Action_SetHitPoints default hit points
    u8 pad2e3[0x32e - 0x2e3];
    u8 shield_hitpoints; // 0x32e
};

struct Unk_GameObject54 {
    i32 name_id; // 0x00, GameObj_GetName (saga character_data->name_id)
    u8 pad_model_flags[0xc];
    u32 model_flags; // 0x10
    char *file;      // 0x14
    u8 pad10[0x24 - 0x10];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad28[0x2c - 0x28];
    f32 radius2c; // 0x34, ScaleGameObject: radius before scaling
    u8 pad30[0x34 - 0x30];
    f32 bottom34; // 0x3c, GetTopBot
    f32 top38;    // 0x40, GetTopBot
};

struct Unk_GameObject112c {
    nupad_s *pad0; // 0x00
    u8 pad1[8 - 4];
    u32 buttons8; // 0x08, EngageBlowup ORs the fire button in
    u8 pad0c[0x26 - 0xc];
    u16 input_angle; // 0x26
    f32 f28;         // 0x28, input magnitude
    u8 pad2c[0x54 - 0x2c];
    void *operator_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 flags5a; // 0x5a
};

// FaceOpponent: aim point at +0x58.
struct BlowupTarget_s {
    u8 pad0[0x58];
    nuvec_s mid_position; // 0x58
};

struct NuDynamicLight;

// FreeGameObjectLights: two 0x2c-byte entries at +0x129c, light first.
struct GameObjectLight_s {
    NuDynamicLight *light;
    u8 pad4[0x2c - 4];
};

struct GameObject_s {
    GameObject_s *objptr;

    struct Unk_GameObject4 *p4;
    u8 pad08[0x10 - 0x8];

    f32 collision_radius;

    nuvec_s position;

    nuvec_s collision_min;

    nuvec_s collision_max;
    u8 pad38[0x42 - 0x38];
    i16 requested_anim;
    u8 pad44[0x48 - 0x44];

    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 9;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    };

    Unk_GameObject50 *p50;
    u8 pad54[0x64 - 0x54];
    u16 u246;
    u8 pad66[0x68 - 0x66];
    i16 supporting_platform_id;
    u8 pad6a[0x6c - 0x6a];

    char b24c;

    i8 b24d;
    char b257;

    u8 b259;
    u8 pad70[0x78 - 0x70];
    unsigned __int64 mask270;

    unsigned __int64 area_mask;
    u8 pad88[0xb0 - 0x88];

    union {
        u8 process290[0x3c8 - 0x290];

        struct {
            u8 pad290[0x360 - 0x290];
            GameObject_s *ai_owner;
            u8 pad364[0x3b4 - 0x364];
            i16 s3b4;
            i16 s3b6;
            i16 s3b8;
        };
    };

    u8 b3c8;
    u8 pad1e9[0x1ec - 0x1e9];
    u8 b3cc;

    u8 b3cd;

    u8 b3ce;

    u8 goal_speed_mode;

    u8 control_rotational;
    u8 pad1f1[0x216 - 0x1f1];
    u16 path_flags3f6;
    u8 pad218[0x238 - 0x218];
    u32 u418;
    u8 pad23c[0x244 - 0x23c];
    void *p424;

    void *p428;
    u8 pad24c[0x2ac - 0x24c];
    nuvec_s *look_target;

    u8 pad2b0[0x2b4 - 0x2b0];

    union {
        u32 flags480;

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2;
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1;
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1;
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1;
        };
    };

    u8 pad2b8[0x2bc - 0x2b8];
    f32 move_range;

    u32 capabilities;

    u32 u490;
    u8 pad2c8[0x6e8 - 0x2c8];
    SOCKPOSITION_s sock_position;

    nuvec_s contact_position;

    nuvec_s contact_normal;

    i8 contact_material[4];

    i32 contact_platform;
    u8 pad740[0x7c4 - 0x740];
    f32 f94c;

    f32 f950;
    u8 pad7cc[0x7d0 - 0x7cc];
    nuvec_s v958;
    u8 pad7dc[0x800 - 0x7dc];
    f32 f988;

    f32 f98c;
    u8 pad808[0x810 - 0x808];
    f32 f998;
    u8 pad814[0x820 - 0x814];
    GameObject_s *force_target;

    BlowupTarget_s *blowup_target;

    void *p9b0;

    void *p9b4;
    struct TECHNO_s *techno;
    u8 pad834[0x848 - 0x834];
    i16 s9d0;

    i16 s9d2;
    u8 pad84c[0x850 - 0x84c];
    u8 b9d8;

    u8 b9d9;

    u8 b9da;

    u8 pad853[1];
    i16 b9db; // context

    u8 b9dd;

    char special_move;

    u8 b9df;

    u8 b9e0;

    u8 b9e1;
    u8 pad85b[1];

    union {
        u32 flags9e4;

        struct {
            u32 : 7;
            u32 facing_reversed : 1;
        };
    };

    f32 f9e8;

    char b9ec;

    u8 b9ed_lo : 1;
    u8 tag_disabled : 1;

    u8 b9ed_hi : 6;
    u8 pad866[0x86c - 0x866];
    SOCKROT_s sock_angles;
    u8 pad870[0x9b0 - 0x870];
    unsigned __int64 carried_item_flags;
    u8 pad9b8[0x9c0 - 0x9b8];
    unsigned __int64 ub48;
    u8 pad9c8[0x9fc - 0x9c8];
    struct SCOREMULTIPLIER_s *score_multiplier;
    u8 pada00[0xa0c - 0xa00];

    struct {
        f32 m[16];
    } locator_mtx[21];

    u8 padf4c[0x1700 - 0xf4c];
    nuvec_s last_safe_camera_position;
    u8 pad170c[0x1730 - 0x170c];
    Unk_GameObject112c *p112c;
    u8 pad1734[0x1748 - 0x1734];
    struct Unk_GameObject1144 *p1144;
    u8 pad174c[0x1754 - 0x174c];
    struct TORPEDOPACKET_s *torpedo;

    GameObject_s *target1150;
    u8 pad175c[0x1768 - 0x175c];
    GameObject_s *p1158;

    GameObject_s *last_takeover;
    u8 pad1770[0x17bc - 0x1770];

    GameObject_s *coupled_trailer;

    i32 i1164;
    u8 pad17c4[0x180c - 0x17c4];
    i32 i11b0;
    u8 pad1810[0x1818 - 0x1810];
    i32 i11bc;

    f32 f11c0;

    f32 f11c4;
    u8 pad1824[0x1828 - 0x1824];
    f32 f11cc;

    f32 f11d0;

    f32 f11d4;

    f32 weapon_scale;
    f32 f1204;

    f32 f1208;

    f32 f120c;
    u8 pad1844[0x184c - 0x1844];
    f32 f11f0;
    u8 pad1850[0x1858 - 0x1850];
    f32 terrain_origin_floor_offset;

    f32 f1228;

    f32 fall_recovery_timer;
    u8 pad1864[0x1868 - 0x1864];
    f32 f1234;

    f32 f1238;

    f32 f123c;
    u8 pad1874[0x1878 - 0x1874];
    f32 fall_hover_height;
    u8 pad187c[0x1884 - 0x187c];
    f32 f1250;
    u8 pad1888[0x18a0 - 0x1888];

    f32 f1254;
    u8 pad18a4[0x18b0 - 0x18a4];
    f32 f1264;
    u8 pad18b4[0x18bc - 0x18b4];
    f32 f1270;

    f32 f1274;

    f32 powerup_time;
    u8 pad18c8[0x18d8 - 0x18c8];
    nuvec_s reset_velocity;

    i32 dynamic_light_id;

    GameObjectLight_s lights[2];
    u8 pad1940[0x1948 - 0x1940];
    i16 s12fc;
    u8 pad194a[0x194c - 0x194a];
    i16 s1300;

    i16 s1302;
    u8 pad1950[0x1a3a - 0x1950];
    u16 looping_sfx;

    u32 flags130c;

    u32 flags1310;
    u8 pad1a44[0x1a50 - 0x1a44];
    u8 b131c;

    u8 weapon_scale_state;
    u8 pad1a52[0x1a55 - 0x1a52];
    u8 shield_hitpoints;

    u8 shield_state;
    u8 pad1a57[0x1a5f - 0x1a57];
    u8 b132b;
    u8 pad1a60[0x1a90 - 0x1a60];
    f32 f135c;
    u8 pad1a94[0x1c3c - 0x1a94];
    nuvec_s aim_target;
    u8 pad1c48[0x1c54 - 0x1c48];
    void *movement_spline;
    u8 pad1c58[0x1c5b - 0x1c58];
    u8 movement_spline_finished;
    u8 pad1c5c[0x1c90 - 0x1c5c];
    GameObject_s *fire_target13b8;

    GameObject_s *takeover_target;
    u8 pad1c98[0x1ca0 - 0x1c98];
    unsigned __int64 mask13c8;

    unsigned __int64 mask13d0;

    GameObject_s *alert_target;

    f32 alert_target_timer;

    f32 current_speed_mul;
    u8 pad1cbc[0x1cc4 - 0x1cbc];
    f32 run_speed_override;

    f32 walk_speed_override;
    u8 pad1ccc[0x1cd8 - 0x1ccc];
    f32 f1400;
    u8 pad1cdc[0x1cec - 0x1cdc];

    f32 max_y_rot_seek;

    u32 ignore_trigger_sets;

    union {
        u32 flags140c;

        struct {
            u32 : 26;
            u32 portal_enabled : 1;
            u32 portal_update_room : 1;
        };

        struct {
            u32 flags140c_lo : 24;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
        };

        struct {
            u32 : 23;
            u32 predictive_aim : 1;
        };

        struct {
            u32 : 29;
            u32 catch_up_forbidden : 1;
        };

        struct {
            u32 : 30;
            u32 cannot_drop_in : 1;
        };

        struct {
            u32 : 10;
            u32 keep_weapon_out : 1;
        };

        struct {
            u32 : 15;
            u32 can_attack : 1;
        };
    };

    union {
        u32 flags1410;

        struct {
            u32 flags1410_lo : 15;
            u32 doomed_take_damage : 1;
            u32 flags1410_hi : 16;
        };

        struct {
            u32 : 11;
            u32 dont_set_stopped : 1;
        };

        struct {
            u32 : 30;
            u32 not_with_party : 1;
        };

        struct {
            u32 : 25;
            u32 b1410_25 : 1;
        };

        struct {
            u32 : 10;
            u32 dont_move : 1;
        };

        struct {
            u32 : 16;
            u32 still_do_take_hit_anim : 1;
            u32 : 9;
            u32 invulnerable : 1;
        };
    };

    union {
        u32 flags1414;

        struct {
            u32 flags1414_lo : 25;
            u32 item_ignore_los : 1;
        };

        struct {
            u32 : 18;
            u32 spline_follow_terrain : 1;
        };

        struct {
            u32 : 16;
            u32 ignore_slide_terrain : 1;
        };

        struct {
            u32 : 13;
            u32 awkward_shape_override : 1;
        };

        struct {
            u32 : 31;
            u32 no_idle_speed : 1;
        };

        struct {
            u32 : 8;
            u32 no_time_based_update : 1;
        };

        struct {
            u32 : 7;
            u32 can_be_carried : 1;
        };

        struct {
            u32 : 30;
            u32 ignore_last_safe_path_pos : 1;
        };

        struct {
            u32 : 16;
            u32 use_one_at_once : 1;
        };
    };

    union {
        u32 flags1418;

        struct {
            u32 flags1418_lo : 13;
            u32 can_be_mind_controlled : 1;
        };

        struct {
            u32 : 22;
            u32 whip_disabled : 1;
        };

        struct {
            u32 : 8;
            u32 ignore_phobia : 1;
        };

        struct {
            u32 : 11;
            u32 dont_target_others_opponent : 1;
        };

        struct {
            u32 : 15;
            u32 deflect_bolts : 1;
        };

        struct {
            u32 : 3;
            u32 process_when_deactivated : 1;
        };

        struct {
            u32 : 19;
            u32 woozy : 1;
        };

        struct {
            u32 : 14;
            u32 can_be_targetted_by_cable : 1;
        };
    };

    u32 flags1d04;
    u8 pad1d08[0x1d20 - 0x1d08];

    union {
        u32 u141c;
        void *can_use_object;
    };

    union {
        u32 u1420;

        struct {
            u8 use_action;
            u8 use_action2;
        };
    };

    union {
        u32 u1424;
        f32 use_action_parameter;
    };

    u32 u1428;

    u32 invulnerable_except;

    u32 flags1430;
    u8 pad1d38[0x1d40 - 0x1d38];
    struct AILOCATOR_s *doomed_escape_locator;
    u8 pad1d44[0x1e28 - 0x1d44];
    f32 bottom1524;

    f32 top1528;

    f32 f152c;

    f32 f1530;

    f32 f1534;

    f32 collision_y_scale;

    f32 f153c;
    u8 pad1e44[0x1e48 - 0x1e44];
    f32 f1544;

    f32 f1548;

    f32 flicker_time;

    f32 camera_distance;
    u8 pad1e58[0x1e68 - 0x1e58];
    f32 hover_height_override;
    u8 pad1e6c[0x1e74 - 0x1e6c];
    f32 anim_speed_mul;
    u8 pad1e78[0x1e80 - 0x1e78];
    void *hat;
    u8 pad1e84[0x1e88 - 0x1e84];
    CABLE_s *cable157c;

    u32 flags1580;

    u32 u1584;
    u8 pad1e94[0x1ec8 - 0x1e94];
    i16 character_id;
    u8 pad1eca[0x1ece - 0x1eca];
    i16 room;

    i16 s15b8;
    u8 pad1ed2[0x1ed4 - 0x1ed2];
    i16 platform_id;
    u8 pad1ed6[0x1ed7 - 0x1ed6];
    u8 dont_draw_frames;
    u8 pad1ed8[0x1ed9 - 0x1ed8];
    u8 b15c1;

    u8 b15c2;
    u8 pad1edb[0x1ede - 0x1edb];
    u8 hitpoints;
    u8 pad1edf[0x1ee7 - 0x1edf];

    i8 current_hp;
    u8 pad1ee8[0x1ee9 - 0x1ee8];
    u8 attack_override;

    u8 b15ca;

    u8 b15cb;

    u8 b15cc;
    u8 pad1eed[0x1eee - 0x1eed];
    i16 safe_platform_id;

    u32 u15d0;

    f32 f15d4;
    u8 pad1ef8[0x1f08 - 0x1ef8];
    GameObject_s *opponent;
    u8 pad1f0c[0x1f20 - 0x1f0c];

    GameObject_s *last_attacker;
    u8 pad1f24[0x1f3c - 0x1f24];
    nuvec_s saved_position;
    u8 pad1f48[0x1f4c - 0x1f48];
    struct GIZFORCE_s *gizforce_target;

    struct GIZDIG_s *dig;
    u8 pad1f54[0x1f5c - 0x1f54];
    struct AITRIGGERSET_s *active_trigger_set;

    i16 s162c;
    u8 pad1f62[0x1fd0 - 0x1f62];

    Unk_GameObject54 *p54;

    u16 yaw58;

    i16 facing_angle;

    nuvec_s velocity;

    nuvec_s previous_velocity;

    nuvec_s v80;

    nuvec_s v8c;

    nuvec_s v98;

    f32 scaled_radius;

    f32 scale;
    u8 pad201c[0x2020 - 0x201c];

    f32 collision_height;

    f32 scaled_height;
    u8 pad2028[0x20e0 - 0x2028];

    nuvec_s upper_position;

    nuvec_s lower_position;

    nuvec_s collision_origin;

    nuvec_s last_safe_position;

    nuvec_s v1c0;

    nuvec_s respawn_position;
    u8 pad2128[0x212c - 0x2128];
    f32 radius;

    f32 height;
    u8 pad2134[0x2138 - 0x2134];
    unsigned __int64 collide_mask;

    unsigned __int64 collide_with;
    u8 pad2148[0x216c - 0x2148];
    f32 f21c;

    f32 f220;

    f32 f224;

    f32 velocity_magnitude;

    f32 horizontal_velocity_magnitude;
    u8 pad2180[0x2185 - 0x2180];
    i8 b24f;

    i8 b250;

    i8 surface;
    u8 pad2188[0x218b - 0x2188];
    u8 b254;
    u8 pad218c[0x2192 - 0x218c];

    u8 b258;
    u8 pad2193[0x2198 - 0x2193];

    f32 weapon_scale_rate;
    u8 pad219c[0x22d0 - 0x219c];
};

// PART_s: +0x30 position, +0x80 vector passed to NuVecMag, +0xd4 owner.
struct PART_s {
    u8 pad0[0x30];
    nuvec_s pos; // 0x30
    u8 pad1[0x80 - 0x3c];
    nuvec_s v80; // 0x80
    u8 pad2[0xa4 - 0x8c];
    nuvec_s impact_position; // 0xa4
    nuvec_s impact_normal;   // 0xb0
    u8 pad2b[0xd4 - 0xbc];
    GameObject_s *objd4; // 0xd4
    u8 padd8[0xe0 - 0xd8];
    f32 radius; // 0xe0
    u8 pade4[0x100 - 0xe4];
    f32 f100; // 0x100, ThermalDetonator: beep while in (0, 1)
    u8 pad104[0x10c - 0x104];
    u32 flags10c; // 0x10c, KillPart: 0x20000 = owns debris
    u8 pad110[0x148 - 0x110];
    u32 flags148;         // 0x148
    void *source_special; // 0x14c

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0x1c4 - 0x15c];
    void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
    u8 pad1c8[0x1d0 - 0x1c8];
    void (*stop_callback)(struct PART_s *part); // 0x1d0
    u8 pad1d4[0x1e0 - 0x1d4];
    void *debris_key;       // 0x1e0
    i32 *lighting_template; // 0x1e4
    u8 pad1e8[0x1fc - 0x1e8];
    i32 kill_effect; // 0x1fc
    u8 pad200[0x20c - 0x200];
    f32 kill_effect_scale; // 0x20c
    u8 pad210[0x216 - 0x210];
    i8 force_player_mask; // 0x216
    u8 pad217[0x219 - 0x217];
    u8 surface219; // 0x219, terrain surface hit (0x1c = kill)
    u8 pad21a[0x22c - 0x21a];
    f32 reflection_height; // 0x22c
    u8 pad230[0x250 - 0x230];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
