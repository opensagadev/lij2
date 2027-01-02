// from saga-pc legoapi/gizbuildit.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AIPACKET;
struct DETONATOR_s;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct techno_s;
struct zipup_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct WORLDINFO_s;
struct gameobject_s;
struct CHARACTER_MODEL_LAYERS;

typedef struct animpacket_s {
    u8 pad00[0x44];
} ANIMPACKET;

float *AnimPlaying(struct ANIMPACKET_s *, int, int, int);
typedef f32 *(*AnimPlaying_fn)(ANIMPACKET *, i32, i32, i32);

void Hint_SetComplete(i32);
struct gizobstacle_s;
extern "C" i32 ShadowMode;
extern "C" i32 LEGOHINT_BUILD;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
struct characterdata_s;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#define CHARACTER_CONTEXT_NONE (-1)

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0xc];

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c

    u8 pad10[0x44];
} CHARACTER_MODEL_LAYERS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xb8];
    f32 context_timer; // 0xb8
    u8 padbc[0x18];

    union { // size 0x4
        void *grapple;
        struct GRAPPLE_MOTION *grapple_motion;
        struct GIZBUILDIT *buildit;
        struct GIZMOBLOWUP *carried_blowup;
        struct GIZSPINNER_s *pushed_spinner;
        struct PART *force_throw_part;
        struct techno_s *techno;
        struct gizobstacle_s *push_obstacle;
        struct zipup_s *attached_zipup;
        struct TUBE *attached_tube;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct security_door_record_s *security_door;
        struct attracto_s *attracto;
        struct SIGNAL_s *signal;
        struct TELEPORT_CONFIG *teleport;
        struct TIGHTROPE_s *tightrope;
        struct HATMACHINE *hat_machine;
        struct DETONATOR_s *detonator;
    }; // 0x0d4

    u8 padd8[0x4];

    union { // size 0x4
        void *panel_request_data;
        void *net_wait_info; /* the network wait request of a lever, teleport or hat machine */

        struct {                 // size 0x4
            u8 unknown_7a0[0x4]; // 0x0dc
        };
    }; // 0x0dc

    u8 pade0[0x6];
    i16 context_animation; // 0xe6
    u8 pade8[0x8];
    u8 big_jump_animation; // 0xf0
    i8 character_context;  // 0xf1
    u8 padf2[0x4ee];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x178];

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

    u8 pad760[0x28];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x4c];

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

    u8 pad50[0x1d];
    u8 ground_flags; // 0x6d
    u8 pad6e[0x6de];
    PLAYERPACKET player; // 0x74c
    u8 paded4[0x10c0];

    // size 0x10d8

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad1fe0[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x1fe4
    struct characterdata_s *character_data;  // 0x1fe8
    u8 pad1fec[0x4];
    NUVEC collision_position; // 0x1ff0
} GAMEOBJECT;

typedef struct gamecamera_s {
    u8 pad00[0x230];
} GAMECAMERA;

typedef struct BOLTSYS_s {
    u8 pad00[0xc];
    void (*stop_targeting)(struct gameobject_s *, NUVEC *); // 0xc
    u8 pad10[0x14];
} BOLTSYS;

extern struct BoltSysIndy *g_unk00ecb160;

typedef struct gizobstacle_s {
    u8 pad00[0xa0];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDIT;
struct PLAYERPACKET;

typedef struct GAMEPAD {
    u8 pad00[0x4];
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x54];
} GAMEPAD;

struct animpacket_s;
#define CHARACTER_MODEL_DROID 0x10
#define CHARACTER_MODEL_VEHICLE 0x2000

typedef struct characterdata_s {
    u8 pad00[0x10];
    u32 model_flags; // 0x10
    u8 pad14[0x44];
} CHARACTERDATA;

int FUN_00597250(struct GameObject_s *, int);
typedef i32 (*FUN_00597250_fn)(GAMEOBJECT *, i32);

void GameCam_Blend(struct GAMECAMERA_s *, float, float, int);
typedef void (*GameCam_Blend_fn)(GAMECAMERA *, f32, f32, i32);

int FUN_00852af0(struct GameObject_s *);
typedef i32 (*FUN_00852af0_fn)(GAMEOBJECT *object);

extern "C" i16 LEGOACT_BUILD;
extern i32 g_unk00ec6e64;

typedef struct WORLDINFO_s {
    u8 pad00[0x51ac];
} WORLDINFO;

extern "C" WORLDINFO *g_unk010585e4;
extern u32 g_unk00ec63c8;

typedef struct GIZBUILDIT {
    u8 pad00[0x4e];

    union { // size 0x2
        u16 availability_flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x7a:0
            u16 visible : 1;         // 0x7a:1
            u16 flag_04 : 1;         // 0x7a:2
            u16 unknown_bits_3 : 4;  // 0x7a:3
            u16 flag_80 : 1;         // 0x7a:7
            u16 unknown_bit_8 : 1;   // 0x7a:8
            u16 reward_released : 1; // 0x7a:9
        } availability;
    }; // 0x7a

    u8 pad50[0xb0];
    u8 build_state;     // 0x100
    u8 builders_active; // 0x101
    u8 pad102[0x4];
    u16 state_flags; // 0x106
} GIZBUILDIT;

extern "C" void GizBuildItPushAwayFromStart(GAMEOBJECT *, GIZBUILDIT *);
extern "C" i32 (*GizBuildIt_CanStartBuildingFn)(struct GIZBUILDIT *input, GAMEOBJECT *object);

void FUN_008b1680(char *, int, int);
typedef GIZBUILDIT *(*FUN_008b1680_fn)(WORLDINFO *, GAMEOBJECT *, i32, i32);

extern "C" void BuildIt_MoveCode(GAMEOBJECT *);
extern "C" void GizBuildItPushAwayFromEnd(GAMEOBJECT *);
extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *, GAMEOBJECT *);

void GizBuildIt_SetStepTime(struct GIZBUILDIT_s *, struct GameObject_s *);
typedef void (*GizBuildIt_SetStepTime_fn)(GIZBUILDIT *, GAMEOBJECT *);

extern f32 FRAMETIME;
extern "C" GAMEOBJECT *player;
extern struct GAMECAMERA_s *GameCam;
extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *buildit, GAMEOBJECT *player);
extern "C" void GizBuildItPushAwayFromStart(GAMEOBJECT *player, GIZBUILDIT *buildit);
extern "C" void GizBuildItPushAwayFromEnd(GAMEOBJECT *player);

extern "C" void BuildIt_MoveCode(GAMEOBJECT *player) {
    GIZBUILDIT *buildit;
    i32 animation;
    f32 timer;
    if (g_unk00ec6e64 == -1) {
        return;
    }
    if ((player->character_data->model_flags & (CHARACTER_MODEL_DROID | CHARACTER_MODEL_VEHICLE)) != 0) {
        return;
    }
    if (player->player.character_context == g_unk00ec6e64) {
        if ((*(BOLTSYS **)&g_unk00ecb160)->stop_targeting != NULL) {
            (*(BOLTSYS **)&g_unk00ecb160)->stop_targeting(player, &player->collision_position);
        }
        buildit = player->player.buildit;
        if (buildit == NULL) {
            return;
        }
        GizBuildIt_SetHeadTarget(buildit, player);
        buildit = player->player.buildit;
        if ((buildit->state_flags & 0x80) != 0 && ShadowMode == 0) {
            player->player.character_context = CHARACTER_CONTEXT_NONE;
            buildit->builders_active = 1;
            (player->player.buildit)->availability_flags |= 4;
        }
        animation = player->player.context_animation;
        if (player->character_model->model_data_b[animation] != NULL &&
            ((AnimPlaying_fn)AnimPlaying)(&player->anim_packet, animation, 1, 0) == NULL) {
            return;
        }
        buildit = player->player.buildit;
        if (buildit->build_state == 0 && (player->player.pad->buttons_held & g_unk00ec63c8) != 0 &&
            (f64)player->player.context_timer < (f64)0.2f) {
            player->player.context_timer = 0.2f;
        } else {
            timer = (f64)player->player.context_timer - FRAMETIME;
            player->player.context_timer = timer;
            if (timer <= 0.0f) {
                player->player.character_context = CHARACTER_CONTEXT_NONE;
            }
        }
        if (player->player.character_context != CHARACTER_CONTEXT_NONE) {
            buildit->builders_active = 1;
            (player->player.buildit)->availability_flags |= 4;
        }
        return;
    }
    if (LEGOACT_BUILD == -1 || player->character_model->model_data_b[LEGOACT_BUILD] == NULL) {
        return;
    }
    if (((AnimPlaying_fn)AnimPlaying)(&player->anim_packet, LEGOACT_BUILD, 1, 1) != NULL) {
        return;
    }
    if (player->ground_flags == 0) {
        return;
    }
    if (((FUN_00852af0_fn)FUN_00852af0)(player) == 0 && ((FUN_00597250_fn)FUN_00597250)(player, g_unk00ec6e64) == 0) {
        return;
    }
    buildit = ((FUN_008b1680_fn)FUN_008b1680)(g_unk010585e4, player, 1, ShadowMode);
    if (((FUN_00597250_fn)FUN_00597250)(player, g_unk00ec6e64) != 0) {
        timer = (f64)player->player.context_timer - FRAMETIME;
        player->player.context_timer = timer;
        if (timer <= 0.0f) {
            player->player.character_context = CHARACTER_CONTEXT_NONE;
            player->player.panel_request_data = NULL;
        }
    }
    if (buildit == NULL || (player->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
        return;
    }
    if (player->ground_flags != 0 && (buildit->state_flags & 4) != 0) {
        GizBuildItPushAwayFromStart(player, buildit);
    }
    GizBuildIt_SetHeadTarget(buildit, player);
    buildit->availability_flags |= 4;
    if ((player->player.pad->buttons_pressed & g_unk00ec63c8) != 0 ||
        (((FUN_00597250_fn)FUN_00597250)(player, g_unk00ec6e64) != 0 && (player->player.pad->buttons_held & g_unk00ec63c8) != 0)) {
        if (GizBuildIt_CanStartBuildingFn != NULL && GizBuildIt_CanStartBuildingFn(buildit, player) == 0) {
            return;
        }
        player->player.character_context = (i8)g_unk00ec6e64;
        player->player.context_animation = LEGOACT_BUILD;
        player->player.context_timer = 0.4f;
        player->player.flags_e20 &= ~0x4000;
        player->player.grapple = buildit;
        player->player.big_jump_animation = 0;
        ((GizBuildIt_SetStepTime_fn)GizBuildIt_SetStepTime)(buildit, player);
        ((GameCam_Blend_fn)GameCam_Blend)((*(GAMECAMERA **)&GameCam), 0.5f, 0.0f, 1);
        Hint_SetComplete(LEGOHINT_BUILD);
    }
    if ((player->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && player->ground_flags != 0) {
        GizBuildItPushAwayFromEnd(player);
    }
}
