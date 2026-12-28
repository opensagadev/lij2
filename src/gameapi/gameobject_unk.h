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
    GameObject_s *objptr;       // 0x00, AddGameObject: itself
    struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290
    u8 pad08[0x42 - 0x8];
    i16 requested_anim; // 0x42, anim packet: animation to play
    u8 pad44[0x48 - 0x44];
    u32 flags1f8; // 0x48

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    Unk_GameObject50 *p50; // 0x50
    u8 pad54[0x58 - 0x54];
    u16 yaw58;                 // 0x58, Action_SetCurrentSpeed rotates velocity by it
    i16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    nuvec_s previous_velocity; // 0x74, GameObjectOrigin: times FRAMETIME
    u8 pad80[0x1fd0 - 0x80];
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x1ff0 - 0x1fd4];
    nuvec_s v80;          // 0x1ff0
    nuvec_s v8c;          // 0x1ffc, SnapToOrigin: copy of v80
    nuvec_s v98;          // 0x2008, SnapToOrigin: copy of position
    f32 scaled_radius;    // 0x2014, ScaleGameObject
    f32 scale;            // 0x2018
    f32 collision_radius; // 0x201c, ScaleGameObject
    f32 collision_height; // 0x2020, ScaleGameObject
    f32 scaled_height;    // 0x2024, ScaleGameObject
    u8 pad2028[0x20e8 - 0x2028];
    // GameObjectOrigin: v80 -/+ radius and height, then the three points below
    // (saga names).
    nuvec_s collision_min;      // 0x20e8
    nuvec_s collision_max;      // 0x20f4
    nuvec_s upper_position;     // 0x2100
    nuvec_s lower_position;     // 0x210c
    nuvec_s collision_origin;   // 0x2118
    nuvec_s last_safe_position; // 0x2124, SetToLastSafePos
    nuvec_s v1c0;               // 0x2130, UpdateLastSafePosition: copy of position
    nuvec_s respawn_position;   // 0x213c, SnapCreaturePos (saga respawn_position)
    u8 pad2148[0x214c - 0x2148];
    f32 radius; // 0x214c, PartyMemberInWay: sphere radius - 0.125
    f32 height; // 0x2150, GameObjectDimensions
    u8 pad2154[0x2158 - 0x2154];
    unsigned __int64 collide_mask; // 0x2158, CollidingWithObject: what I am
    unsigned __int64 collide_with; // 0x2160, CollidingWithObject: what I touch
    u8 pad2168[0x2185 - 0x2168];
    i8 b24f; // 0x2185, 9 = in swamp (Condition_InSwamp)
    u8 pad2186[0x218c - 0x2186];
    f32 f21c;                          // 0x218c, AddGameObject: 2000000
    f32 f220;                          // 0x2190, AddGameObject: 2000000
    f32 f224;                          // 0x2194, AddGameObject: 2000000
    f32 velocity_magnitude;            // 0x2198, APIObjectVelocities
    f32 horizontal_velocity_magnitude; // 0x219c, APIObjectVelocities
    u8 pad21a0[0x21b6 - 0x21a0];
    u16 u246; // 0x21b6, MovingBackwards: facing compared with pad input
    u8 pad21b8[0x21ba - 0x21b8];
    i16 supporting_platform_id; // 0x21ba, UpdateLastSafePosition (saga name)
    char b24c;                  // 0x21bc
    i8 b24d;                    // 0x21bd, AISysGetCharacterPathPos last argument
    u8 pad21be[0x21c0 - 0x21be];
    i8 b250;    // 0x21c0, AddGameObject: -1
    i8 surface; // 0x21c1, SurfaceTypes index (Hub_CanStartMenu)
    u8 pad21c2[0x21c4 - 0x21c2];
    u8 b254; // 0x21c4, Action_FollowDirection: drawn (fire only if set)
    u8 pad21c5[0x21c7 - 0x21c5];
    char b257; // 0x21c7
    u8 b258;   // 0x21c8, GameObjectDimensions
    u8 b259;   // 0x21c9, object index (bit in collide_mask)
    u8 pad21ca[0x21e0 - 0x21ca];
    unsigned __int64 mask270;   // 0x21e0, bit per object (RemoveGameObject)
    unsigned __int64 area_mask; // 0x21e8, bit per AI trigger area
    u8 pad21f0[0x2200 - 0x21f0];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u8 pad290[0x360 - 0x290];
            GameObject_s *ai_owner; // 0x360 (process290 + 0xd0), AddGameObject
            u8 pad364[0x3b4 - 0x364];
            i16 s3b4; // 0x3b4, ResetPlayerAI: -1
            i16 s3b6; // 0x3b6, ResetPlayerAI: -1
            i16 s3b8; // 0x3b8, ResetPlayerAI: -1
        };
    };

    u8 b3c8; // 0x2338
    u8 pad2339[0x233c - 0x2339];
    u8 b3cc;               // 0x233c, Action_UpdatePathInfo reset_route: 0xff
    u8 b3cd;               // 0x233d, Action_UpdatePathInfo reset_route: 0
    u8 b3ce;               // 0x233e
    u8 goal_speed_mode;    // 0x233f, its packet's goal_speed_mode
    u8 control_rotational; // 0x2340, Action_SetControlSystem
    u8 pad2341[0x2366 - 0x2341];
    u16 path_flags3f6; // 0x2366, bit 0: on path (SnapToOrigin clears)
    u8 pad2368[0x2388 - 0x2368];
    u32 u418; // 0x2388, ResetPlayerAI: 0
    u8 pad238c[0x2394 - 0x238c];
    void *p424; // 0x2394, ResetPlayerAI: NULL
    void *p428; // 0x2398, ResetPlayerAI: NULL
    u8 pad239c[0x23ec - 0x239c];
    nuvec_s *look_target; // 0x23ec, AI look target (process290 + 0x1ec)

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1; // 0x480 bit 18
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1; // Action_SetSide clears it on a side change
        };
    };

    u8 pad23f4[0x23f8 - 0x23f4];
    f32 move_range;   // 0x23f8
    u32 capabilities; // 0x23fc, Action_SetCapability
    u32 u490;         // 0x2400, ResetPlayerAI: 0
    u8 pad2404[0x27e0 - 0x2404];
    SOCKPOSITION_s sock_position; // 0x27e0, ComplexSockPosition out
    nuvec_s contact_position;     // 0x2818
    nuvec_s contact_normal;       // 0x2824
    i8 contact_material[4];       // 0x2830
    i32 contact_platform;         // 0x2834, TerrainPlatId
    u8 pad2838[0x28bc - 0x2838];
    f32 f94c; // 0x28bc
    f32 f950; // 0x28c0, GameObjectOrigin: terrain origin y for one context
    u8 pad28c4[0x28c8 - 0x28c4];
    nuvec_s v958; // 0x28c8, GameObjectOrigin: terrain origin for one context
    u8 pad28d4[0x28f8 - 0x28d4];
    f32 f988; // 0x28f8
    f32 f98c; // 0x28fc
    u8 pad2900[0x2908 - 0x2900];
    f32 f998; // 0x2908
    u8 pad290c[0x2918 - 0x290c];
    GameObject_s *force_target;    // 0x2918
    BlowupTarget_s *blowup_target; // 0x291c
    void *p9b0;                    // 0x2920, Action_ThrowDetonator clears
    void *p9b4;                    // 0x2924
    u8 pad2928[0x292c - 0x2928];
    struct TECHNO_s *techno; // 0x292c
    u8 pad2930[0x2940 - 0x2930];
    i16 s9d0; // 0x2940
    i16 s9d2; // 0x2942
    u8 pad2944[0x2948 - 0x2944];
    u8 b9d8;   // 0x2948
    u8 b9d9;   // 0x2949
    u8 b9da;   // 0x294a
    char b9db; // 0x294b
    u8 pad294c[0x294d - 0x294c];
    u8 b9dd;           // 0x294d, GameObjectOrigin: 5 with context 0x960494 = use v958
    char special_move; // 0x294e, -1 = none
    u8 b9df;           // 0x294f
    u8 b9e0;           // 0x2950
    u8 b9e1;           // 0x2951
    u8 pad2952[0x2954 - 0x2952];

    union {
        u32 flags9e4; // 0x9e4

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9e4 bit 7, ObjOpponentStillThere
        };
    };

    f32 f9e8;  // 0x2958
    char b9ec; // 0x295c
    u8 b9ed_lo : 1;
    u8 tag_disabled : 1;
    u8 b9ed_hi : 6;
    u8 pad295e[0x2964 - 0x295e];
    SOCKROT_s sock_angles; // 0x2964, ComplexSockAngles out
    u8 pad2968[0x2aa8 - 0x2968];
    unsigned __int64 carried_item_flags; // 0x2aa8, PlayerItems_GetAllCarriedItemFlags
    u8 pad2ab0[0x2ab8 - 0x2ab0];
    unsigned __int64 ub48; // 0x2ab8, Condition_GotGun
    u8 pad2ac0[0x2af8 - 0x2ac0];
    struct SCOREMULTIPLIER_s *score_multiplier; // 0x2af8
    u8 pad2afc[0x2b08 - 0x2afc];

    struct {
        f32 m[16];
    } locator_mtx[21]; // 0x2b08

    u8 pad3048[0x306c - 0x3048];
    nuvec_s last_safe_camera_position; // 0x306c, UpdateLastSafePosition
    u8 pad3078[0x309c - 0x3078];
    Unk_GameObject112c *p112c; // 0x309c
    u8 pad30a0[0x30b4 - 0x30a0];
    struct Unk_GameObject1144 *p1144; // 0x30b4, byte 0x14 bit 2: Player_HasDeflectBolts
    u8 pad30b8[0x30bc - 0x30b8];
    struct TORPEDOPACKET_s *torpedo; // 0x30bc
    GameObject_s *target1150;        // 0x30c0, TargetGameObject: kept only as fallback
    u8 pad30c4[0x30c8 - 0x30c4];
    GameObject_s *p1158;           // 0x30c8
    GameObject_s *last_takeover;   // 0x30cc, Action_TakeOver "last"
    GameObject_s *coupled_trailer; // 0x30d0, Action_UncoupleVehicles
    i32 i1164;                     // 0x30d4, TargetGameObject: 1 or 2 = skip coupled vehicles
    u8 pad30d8[0x3120 - 0x30d8];
    i32 i11b0; // 0x3120
    u8 pad3124[0x312c - 0x3124];
    i32 i11bc; // 0x312c
    f32 f11c0; // 0x3130
    f32 f11c4; // 0x3134
    u8 pad3138[0x313c - 0x3138];
    f32 f11cc;             // 0x313c
    f32 f11d0;             // 0x3140
    f32 f11d4;             // 0x3144
    f32 weapon_scale;      // 0x3148
    f32 weapon_scale_rate; // 0x314c
    u8 pad3150[0x3160 - 0x3150];
    f32 f11f0; // 0x3160
    u8 pad3164[0x3174 - 0x3164];
    f32 f1204; // 0x3174
    f32 f1208; // 0x3178
    f32 f120c; // 0x317c, PauseGame clears
    u8 pad3180[0x3194 - 0x3180];
    f32 terrain_origin_floor_offset; // 0x3194, GameObjectOrigin (saga name)
    f32 f1228;                       // 0x3198
    f32 fall_recovery_timer;         // 0x319c, UpdateLastSafePosition (saga name)
    u8 pad31a0[0x31a4 - 0x31a0];
    f32 f1234; // 0x31a4, PauseGame sets the toggle hold time
    f32 f1238; // 0x31a8, UpdateLastSafePosition: camera copy needs <= 0
    f32 f123c; // 0x31ac
    u8 pad31b0[0x31b4 - 0x31b0];
    f32 fall_hover_height; // 0x31b4, UpdateLastSafePosition (saga name)
    u8 pad31b8[0x31c0 - 0x31b8];
    f32 f1250; // 0x31c0
    f32 f1254; // 0x31c4, Action_SetCurrentSpeed sets 1 for RUN
    u8 pad31c8[0x31d4 - 0x31c8];
    f32 f1264; // 0x31d4
    u8 pad31d8[0x31e0 - 0x31d8];
    f32 f1270;        // 0x31e0
    f32 f1274;        // 0x31e4
    f32 powerup_time; // 0x31e8, > 0 grants every Player_Has* power
    u8 pad31ec[0x31fc - 0x31ec];
    nuvec_s reset_velocity;      // 0x31fc, SnapCreaturePos: v000, then velocity
    i32 dynamic_light_id;        // 0x3208
    GameObjectLight_s lights[2]; // 0x320c
    u8 pad3264[0x326c - 0x3264];
    i16 s12fc; // 0x326c
    u8 pad326e[0x3270 - 0x326e];
    i16 s1300; // 0x3270
    i16 s1302; // 0x3272
    u8 pad3274[0x327a - 0x3274];
    u16 looping_sfx; // 0x327a
    u32 flags130c;   // 0x327c
    u32 flags1310;   // 0x3280
    u8 pad3284[0x328c - 0x3284];
    u8 b131c;              // 0x328c
    u8 weapon_scale_state; // 0x328d
    u8 pad328e[0x3291 - 0x328e];
    u8 shield_hitpoints; // 0x3291
    u8 shield_state;     // 0x3292, ResetAIOverrideCharacter: 4
    u8 pad3293[0x329b - 0x3293];
    u8 b132b; // 0x329b
    u8 pad329c[0x32cc - 0x329c];
    f32 f135c; // 0x32cc
    u8 pad32d0[0x32d4 - 0x32d0];
    nuvec_s aim_target; // 0x32d4, EngageBlowup
    u8 pad32e0[0x32ec - 0x32e0];
    void *movement_spline; // 0x32ec
    u8 pad32f0[0x32f3 - 0x32f0];
    u8 movement_spline_finished; // 0x32f3
    u8 pad32f4[0x3328 - 0x32f4];
    GameObject_s *fire_target13b8; // 0x3328, Action_FollowDirection
    GameObject_s *takeover_target; // 0x332c
    u8 pad3330[0x3338 - 0x3330];
    unsigned __int64 mask13c8;  // 0x3338, bit per object (RemoveGameObject)
    unsigned __int64 mask13d0;  // 0x3340, bit per object (RemoveGameObject)
    GameObject_s *alert_target; // 0x3348, Action_SetSide clears
    f32 alert_target_timer;     // 0x334c
    f32 current_speed_mul;      // 0x3350
    u8 pad3354[0x335c - 0x3354];
    f32 run_speed_override;  // 0x335c, Action_SetRunSpeed (1e9 = none)
    f32 walk_speed_override; // 0x3360
    u8 pad3364[0x3370 - 0x3364];
    f32 f1400;               // 0x3370, PauseGame clears
    f32 max_y_rot_seek;      // 0x3374
    u32 ignore_trigger_sets; // 0x3378, bit per trigger set 1..31

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 26;
            u32 portal_enabled : 1;     // 0x140c bit 26, PortalGameObject
            u32 portal_update_room : 1; // 0x140c bit 27, PortalGameObject
        };

        struct {
            u32 flags140c_lo : 24;
            u32 respawnable : 1;       // 0x140c bit 24
            u32 respawn_at_origin : 1; // 0x140c bit 25
        };

        struct {
            u32 : 21;
            u32 predictive_aim : 1; // 0x140c bit 21, EngageBlowup "predictive"
        };

        struct {
            u32 : 29;
            u32 catch_up_forbidden : 1; // 0x140c bit 29
        };

        struct {
            u32 : 30;
            u32 cannot_drop_in : 1; // 0x140c bit 30
        };

        struct {
            u32 : 8;
            u32 keep_weapon_out : 1; // 0x140c bit 8
        };

        struct {
            u32 : 13;
            u32 can_attack : 1; // 0x140c bit 13
        };
    };

    union {
        u32 flags1410; // 0x1410

        struct {
            u32 flags1410_lo : 15;
            u32 doomed_take_damage : 1; // 0x1410 bit 15
            u32 flags1410_hi : 16;
        };

        struct {
            u32 : 9;
            u32 dont_set_stopped : 1; // 0x1410 bit 9
        };

        struct {
            u32 : 28;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 : 25;
            u32 b1410_25 : 1; // 0x1410 bit 25, ResetPlayerAI clears it
        };

        struct {
            u32 : 8;
            u32 dont_move : 1; // 0x1410 bit 8
        };

        struct {
            u32 : 16;
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 9;
            u32 invulnerable : 1; // 0x1410 bit 26
        };
    };

    union {
        u32 flags1414; // 0x1414

        struct {
            u32 flags1414_lo : 25;
            u32 item_ignore_los : 1; // 0x1414 bit 25
        };

        struct {
            u32 : 15;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
        };

        struct {
            u32 : 13;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
        };

        struct {
            u32 : 10;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
        };

        struct {
            u32 : 27;
            u32 no_idle_speed : 1; // 0x1414 bit 27
        };

        struct {
            u32 : 8;
            u32 no_time_based_update : 1; // 0x1414 bit 8
        };

        struct {
            u32 : 4;
            u32 can_be_carried : 1; // 0x1414 bit 4
        };

        struct {
            u32 : 26;
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
        };

        struct {
            u32 : 16;
            u32 use_one_at_once : 1; // 0x1414 bit 16
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 flags1418_lo : 13;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
        };

        struct {
            u32 : 22;
            u32 whip_disabled : 1; // 0x1418 bit 22
        };

        struct {
            u32 : 8;
            u32 ignore_phobia : 1; // 0x1418 bit 8
        };

        struct {
            u32 : 7;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
        };

        struct {
            u32 : 10;
            u32 deflect_bolts : 1; // 0x1418 bit 10
        };

        struct {
            u32 : 3;
            u32 process_when_deactivated : 1; // 0x1418 bit 3
        };

        struct {
            u32 : 17;
            u32 woozy : 1; // 0x1418 bit 17
        };

        struct {
            u32 : 9;
            u32 can_be_targetted_by_cable : 1; // 0x1418 bit 9
        };
    };

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    };

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    union {
        u32 u1424;                // 0x1424, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
    };

    u32 u1428;               // 0x3398
    u32 invulnerable_except; // 0x339c, Action_SetInvulnerable hit-type mask
    u32 flags1430;           // 0x33a0
    u8 pad33a4[0x33ac - 0x33a4];
    struct AILOCATOR_s *doomed_escape_locator; // 0x33ac
    u8 pad33b0[0x3494 - 0x33b0];
    f32 bottom1524;        // 0x3494, GetTopBot
    f32 top1528;           // 0x3498, GetTopBot
    f32 f152c;             // 0x349c, AddGameObject: 1
    f32 f1530;             // 0x34a0
    f32 f1534;             // 0x34a4
    f32 collision_y_scale; // 0x34a8, GetTopBot
    f32 f153c;             // 0x34ac, ResetAIOverrideCharacter: 0
    u8 pad34b0[0x34b4 - 0x34b0];
    f32 f1544;           // 0x34b4, ResetAIOverrideCharacter: 0
    f32 f1548;           // 0x34b8, AddGameObject: 2000000
    f32 flicker_time;    // 0x34bc
    f32 camera_distance; // 0x34c0, GameObjectToCameraDistances
    u8 pad34c4[0x34cc - 0x34c4];
    f32 hover_height_override; // 0x34cc
    u8 pad34d0[0x34d8 - 0x34d0];
    f32 anim_speed_mul; // 0x34d8
    u8 pad34dc[0x34e4 - 0x34dc];
    void *hat; // 0x34e4, LoseHat clears it
    u8 pad34e8[0x34ec - 0x34e8];
    CABLE_s *cable157c; // 0x34ec
    u32 flags1580;      // 0x34f0, 4 = can shoot off screen
    u32 u1584;          // 0x34f4, AddGameObject: 1
    u8 pad34f8[0x3520 - 0x34f8];
    i16 character_id; // 0x3520
    u8 pad3522[0x3526 - 0x3522];
    i16 room;  // 0x3526, PortalGameObject
    i16 s15b8; // 0x3528, platform id compared with LevSafePlatID
    u8 pad352a[0x352c - 0x352a];
    i16 platform_id; // 0x352c, -1 = none (PlatOnOff index)
    u8 pad352e[0x352f - 0x352e];
    u8 dont_draw_frames; // 0x352f
    u8 pad3530[0x3531 - 0x3530];
    u8 b15c1; // 0x3531, GameObjectDimensions
    u8 b15c2; // 0x3532, AddGameObject: 2
    u8 pad3533[0x3536 - 0x3533];
    u8 hitpoints;  // 0x3536, max
    i8 current_hp; // 0x3537
    u8 pad3538[0x3539 - 0x3538];
    u8 attack_override; // 0x3539, Action_AttackOpponent
    u8 b15ca;           // 0x353a, ResetPlayerAI: 0
    u8 b15cb;           // 0x353b
    u8 b15cc;           // 0x353c
    u8 pad353d[0x353e - 0x353d];
    i16 safe_platform_id; // 0x353e, SetToLastSafePos: -1 = none
    u32 u15d0;            // 0x3540
    f32 f15d4;            // 0x3544
    u8 pad3548[0x3558 - 0x3548];
    GameObject_s *opponent;      // 0x3558, Action_SetOpponent
    GameObject_s *last_attacker; // 0x355c, Condition_BeenHitBy
    u8 pad3560[0x3578 - 0x3560];
    nuvec_s saved_position; // 0x3578
    u8 pad3584[0x3588 - 0x3584];
    struct GIZFORCE_s *gizforce_target; // 0x3588
    struct GIZDIG_s *dig;               // 0x358c
    u8 pad3590[0x3598 - 0x3590];
    struct AITRIGGERSET_s *active_trigger_set; // 0x3598, Action_UseTriggerSet
    i16 s162c;                                 // 0x359c
    u8 pad359e[0x35b8 - 0x359e];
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
