// from saga-pc legogame/creature.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct DETONATOR_s;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct GRAPPLE_MOTION;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct zipup_s;
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern NUVEC v001;

void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);
void FUN_00623f10(NUVEC *, NUVEC *, struct numtx_s *);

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

    f32 w; // 0xc
} NUVEC4;

struct gameobject_s;
struct NUVEC4;

typedef struct numtx_s { // size 0x40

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
} NUMTX;

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxSetScale(NUMTX *matrix, NUVEC *scale);
void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);
void NuMtxPreScale(NUMTX *matrix, NUVEC *scale);
void NuMtxPreRotateX(NUMTX *, NUANG);
void NuMtxPreRotateY(NUMTX *, NUANG);
void NuMtxPreRotateZ(NUMTX *, NUANG);
extern "C" NUMTX vumtx_identity;
extern "C" f32 NuTrigTable[32768];

static inline void NuVec4Copy(NUVEC4 *destination, const NUVEC4 *source) {
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
    destination->w = source->w;
}

static inline void FUN_00462920(NUMTX *destination, const NUMTX *source) {
    NuVec4Copy(&destination->rows[0], &source->rows[0]);
    NuVec4Copy(&destination->rows[1], &source->rows[1]);
    NuVec4Copy(&destination->rows[2], &source->rows[2]);
    NuVec4Copy(&destination->rows[3], &source->rows[3]);
}

static inline void NuMtxSetRotationYInline(NUMTX *matrix, NUANG angle) {
    f32 cosine = NuTrigTable[((angle + 0x4000) >> 1) & 0x7fff];
    f32 sine = NuTrigTable[(angle >> 1) & 0x7fff];
    matrix->m00 = cosine;
    matrix->m01 = 0.0f;
    matrix->m02 = -sine;
    matrix->m03 = 0.0f;
    NuVec4Copy(&matrix->rows[1], &vumtx_identity.rows[1]);
    matrix->m20 = sine;
    matrix->m21 = 0.0f;
    matrix->m22 = cosine;
    matrix->m23 = 0.0f;
    NuVec4Copy(&matrix->rows[3], &vumtx_identity.rows[3]);
}

static inline void FUN_00463260(NUMTX *matrix, NUANG angle) {
    f32 cosine = NuTrigTable[((angle + 0x4000) >> 1) & 0x7fff];
    f32 sine = NuTrigTable[(angle >> 1) & 0x7fff];
    f32 m01 = matrix->m01;
    f32 m11 = matrix->m11;
    f32 m21 = matrix->m21;
    f32 m31 = matrix->m31;

    matrix->m01 = (m01 * cosine) - (matrix->m02 * sine);
    matrix->m02 = (m01 * sine) + (matrix->m02 * cosine);
    matrix->m11 = (m11 * cosine) - (matrix->m12 * sine);
    matrix->m12 = (m11 * sine) + (matrix->m12 * cosine);
    matrix->m21 = (m21 * cosine) - (matrix->m22 * sine);
    matrix->m22 = (m21 * sine) + (matrix->m22 * cosine);
    matrix->m31 = (m31 * cosine) - (matrix->m32 * sine);
    matrix->m32 = (m31 * sine) + (matrix->m32 * cosine);
}

static inline void FUN_00463460(NUMTX *matrix, NUANG angle) {
    f32 cosine = NuTrigTable[((angle + 0x4000) >> 1) & 0x7fff];
    f32 sine = NuTrigTable[(angle >> 1) & 0x7fff];
    f32 m00 = matrix->m00;
    f32 m10 = matrix->m10;
    f32 m20 = matrix->m20;
    f32 m30 = matrix->m30;

    matrix->m00 = m00 * cosine + matrix->m02 * sine;
    matrix->m02 = matrix->m02 * cosine - m00 * sine;
    matrix->m10 = m10 * cosine + matrix->m12 * sine;
    matrix->m12 = matrix->m12 * cosine - m10 * sine;
    matrix->m20 = m20 * cosine + matrix->m22 * sine;
    matrix->m22 = matrix->m22 * cosine - m20 * sine;
    matrix->m30 = m30 * cosine + matrix->m32 * sine;
    matrix->m32 = matrix->m32 * cosine - m30 * sine;
}

static inline void saga_fn_NuMtxRotateZInline(NUMTX *matrix, NUANG angle) {
    f32 cosine = NuTrigTable[((angle + 0x4000) >> 1) & 0x7fff];
    f32 sine = NuTrigTable[(angle >> 1) & 0x7fff];
    f32 m00 = matrix->m00;
    f32 m10 = matrix->m10;
    f32 m20 = matrix->m20;
    f32 m30 = matrix->m30;

    matrix->m00 = (m00 * cosine) - (matrix->m01 * sine);
    matrix->m01 = (m00 * sine) + (matrix->m01 * cosine);
    matrix->m10 = (m10 * cosine) - (matrix->m11 * sine);
    matrix->m11 = (m10 * sine) + (matrix->m11 * cosine);
    matrix->m20 = (m20 * cosine) - (matrix->m21 * sine);
    matrix->m21 = (m20 * sine) + (matrix->m21 * cosine);
    matrix->m30 = (m30 * cosine) - (matrix->m31 * sine);
    matrix->m31 = (m30 * sine) + (matrix->m31 * cosine);
}

struct WORLDINFO_s;
struct level_data_s;
struct area_data_s;
struct gizobstacle_s;
extern "C" struct area_data_s *PODSPRINT_ADATA;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
struct techno_s;
#define APIOBJECT_FLAG_IN_USE 0x1
#define APIOBJECT_FLAG_CHARACTER 0x1000
#define APIOBJECT_LOCATORS_VALID 0x8
#define CHARACTER_CONTEXT_TELEPORT 15
#define CHARACTER_CONTEXT_DROP_IN 35
#define CHARACTER_CONTEXT_DROP_OUT 36
#define CHARACTER_CONTEXT_EATEN 57
#define CHARACTER_CONTEXT_BEEN_TAKEN_OVER 59
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xd4];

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

    u8 padd8[0x17];
    u8 context_phase; // 0xef
    u8 padf0;
    i8 character_context; // 0xf1
    u8 padf2[0x44e];
    NUMTX vehicle_orientation; // 0x540
    u8 pad580[0x1d4];
    i16 movement_lean_angle;  // 0x754
    i16 secondary_lean_angle; // 0x756
    i16 tertiary_lean_angle;  // 0x758
    u8 pad75a[0x2];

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

    u8 pad764[0x24];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x48];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    u8 pad4c[0x8];
    struct characterdata_s *character_data; // 0x54
    u8 pad58[0x4];
    NUVEC position; // 0x5c
    u8 pad68[0x40];
    f32 origin_scale;     // 0xa8
    f32 collision_radius; // 0xac
    u8 padb0[0x8];
    NUMTX transform;          // 0xb8
    NUMTX draw_secondary_mtx; // 0xf8
    NUMTX draw_tertiary_mtx;  // 0x138
    u8 pad178[0x84];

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

    u8 pad200[0x1c];
    f32 floor_height; // 0x21c
    u8 pad220[0x58];
    u16 pitch_angle;    // 0x278
    u16 movement_angle; // 0x27a
    u16 roll_angle;     // 0x27c
    u8 pad27e[0xa];
    u8 model_draw_result; // 0x288
    u8 pad289[0x2];
    u8 dead;               // 0x28b
    u8 origin_joint_ready; // 0x28c
    u8 pad28d[0x1053];
    PLAYERPACKET player; // 0x12e0
    u8 pad1a68[0x48];
    NUVEC render_offset; // 0x1ab0
    u8 pad1abc[0x50];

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

    u8 pad1b14[0xf8];
    f32 character_bottom; // 0x1c0c
    u8 pad1c10[0x18];
    f32 death_delay;        // 0x1c28
    f32 invulnerable_timer; // 0x1c2c
    f32 reflection_height;  // 0x1c30
    u8 pad1c34[0x4];
    f32 ai_update_distance; // 0x1c38
    u8 pad1c3c[0x32];
    u16 shadow_pitch; // 0x1c6e
    u16 shadow_roll;  // 0x1c70
    u8 pad1c72[0xe];
    i16 id; // 0x1c80
    u8 pad1c82[0x13];
    u8 use_model_origin;   // 0x1c95
    i8 movement_mode;      // 0x1c96
    u8 reflection_enabled; // 0x1c97
    u8 reflection_active;  // 0x1c98
    u8 pad1c99[0x5b];
} GAMEOBJECT;

typedef struct WORLDINFO_s {
    u8 pad00[0x130];
    struct level_data_s *current_level; // 0x130
    struct area_data_s *area;           // 0x134
    u8 pad138[0x5074];
} WORLDINFO;

extern WORLDINFO *WORLD;

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0x84];
} GIZOBSTACLE;

extern i32 HIGHGAMEOBJECT;
extern struct GameObject_s Obj[];
extern "C" f32 DropInOutScale(struct gameobject_s *object);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct area_data_s {
    u8 pad00[0x7a];
    u16 flags; // 0x7a
    u8 index;  // 0x7c
    u8 pad7d[0x1f];
} AREA_DATA;

struct PLAYERPACKET;

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0xf0];
    u16 shadow_locators; // 0xf0
    u8 padf2[0x2e];
} PLAYERCHARACTERCONFIG;

extern "C" void ApplyExtraRotation(struct gameobject_s *, NUMTX *);

typedef struct characterdata_s {
    u8 pad00[0x2c];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0x4];
    f32 collision_radius; // 0x34
    u8 pad38[0x8];
    f32 model_scale; // 0x40
    u8 flags;        // 0x44
    u8 pad45[0x7];
} CHARACTERDATA;

extern "C" i16 id_ATST_LOWRES;
extern "C" i16 id_ATAT;
extern "C" i16 GameObjectRotationAtstId;

typedef struct level_data_s {
    u8 pad00[0x6a];
    i16 index; // 0x6a
    u32 flags; // 0x6c
    u8 pad70[0xbc];
    f32 reflection_y; // 0x12c
    u8 pad130[0x1d];
    u8 reflection_range; // 0x14d
    u8 pad14e[0x2];
} LEVELDATA;

extern "C" i32 DrawGameObjectsProcess(void);
#define TELEPORT_CRAWL 0x4

typedef struct TELEPORT_CONFIG {
    u8 pad00[0x4c];
    u16 flags; // 0x4c
    u8 pad4e[0xae];
} TELEPORT_CONFIG;

i32 MatrixReflection(NUMTX *, i32, f32, f32, NUMTX *);

typedef struct techno_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0x10];
    f32 scale; // 0x2c
    u8 pad30[0xc];

    union { // size 0x1
        u8 flags;

        struct {                    // size 0x1
            u8 active : 1;          // 0x3c:0
            u8 visible : 1;         // 0x3c:1
            u8 used_this_frame : 1; // 0x3c:2
            u8 complete : 1;        // 0x3c:3
            u8 reserved_flags : 4;  // 0x3c:4
        };
    }; // 0x3c

    u8 pad3d[0x33];
} TECHNO;

struct nuvec_s;
extern "C" f32 PodSprint_RollMul(GAMEOBJECT *);
extern "C" GAMEOBJECT *player;

static void GameDrawMtxSetIdentity(NUMTX *matrix) {
    FUN_00462920(matrix, &vumtx_identity);
}

i32 DrawGameObjectsProcess(void) {
    NUVEC position;
    NUVEC scale;
    f32 drop_scale;
    NUMTX matrix;
    NUMTX orientation;
    NUMTX reflected;
    NUMTX shadow;
    i32 angle;
    GAMEOBJECT *object = (*(GAMEOBJECT **)&Obj);
    i32 index;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        object->flags_1f8 |= 0x800;
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0) {
            continue;
        }
        object->player.flags_e24 &= ~APIOBJECT_LOCATORS_VALID;
        object->player.origin_joint_was_ready = object->origin_joint_ready;
        object->origin_joint_ready = 0;
        if (object->dead != 0 && (object->invulnerable_timer > 0.0f || object->death_delay == 0.0f)) {
            continue;
        }
        if ((object->player.flags_e20 & 0x20) != 0 && object->player.character_context != CHARACTER_CONTEXT_DROP_IN &&
            object->player.character_context != CHARACTER_CONTEXT_DROP_OUT) {
            continue;
        }
        if (object->player.character_context == CHARACTER_CONTEXT_TELEPORT && object->player.context_phase == 1 &&
            object->player.teleport != NULL && (object->player.teleport->flags & TELEPORT_CRAWL) == 0) {
            continue;
        }
        if (object->player.character_context == CHARACTER_CONTEXT_BEEN_TAKEN_OVER ||
            object->player.character_context == CHARACTER_CONTEXT_EATEN) {
            continue;
        }
        position.x = object->position.x;
        position.y = object->position.y;
        if ((object->flags_1f8 & 0x100) != 0) {
            position.y = object->character_bottom * object->origin_scale + position.y;
        }
        position.z = object->position.z;
        ((NuVecAdd_fn)NuVecAdd)(&position, &position, &object->render_offset);
        object->previous_model_draw_result = object->model_draw_result;
        object->model_draw_result = 1;
        scale.x = object->origin_scale;
        drop_scale = DropInOutScale(object);
        scale.x = drop_scale * scale.x;
        scale.y = scale.z = scale.x;
        NuMtxSetScale(&matrix, &scale);
        switch ((u8)object->movement_mode) {
            case 0:
                NuMtxSetRotationYInline(&orientation, 0x8000);
                if (object->pitch_angle != 0) {
                    FUN_00463260(&orientation, object->pitch_angle);
                }
                angle = object->movement_angle;
                if (angle != 0) {
                    FUN_00463460(&orientation, angle);
                }
                if (object->roll_angle != 0) {
                    saga_fn_NuMtxRotateZInline(&orientation, object->roll_angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
            case 1:
                NuMtxSetRotationYInline(&orientation, object->movement_angle + 0x8000);
                if (object->pitch_angle != 0) {
                    FUN_00463260(&orientation, object->pitch_angle);
                }
                if (object->roll_angle != 0) {
                    saga_fn_NuMtxRotateZInline(&orientation, object->roll_angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
            case 3:
                NuMtxSetRotationYInline(&orientation, 0x8000);
                if (object->roll_angle != 0) {
                    saga_fn_NuMtxRotateZInline(&orientation, object->roll_angle);
                }
                if (object->pitch_angle != 0) {
                    FUN_00463260(&orientation, object->pitch_angle);
                }
                angle = object->movement_angle;
                if (angle != 0) {
                    FUN_00463460(&orientation, angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
            case 4:
                matrix = object->player.vehicle_orientation;
                NuMtxPreScale(&matrix, &scale);
                NuMtxPreRotateY(&matrix, 0x8000);
                NuMtxTranslate(&matrix, &position);
                break;
            case 5:
                matrix = object->player.vehicle_orientation;
                NuMtxPreScale(&matrix, &scale);
                NuMtxPreRotateY(&matrix, 0x8000);
                break;
            default:
            case 2:
                NuMtxSetRotationYInline(&orientation, object->movement_angle + 0x8000);
                if (object->roll_angle != 0) {
                    saga_fn_NuMtxRotateZInline(&orientation, object->roll_angle);
                }
                if (object->pitch_angle != 0) {
                    FUN_00463260(&orientation, object->pitch_angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
        }
        if (object->player.movement_lean_angle != 0) {
            angle = object->player.movement_lean_angle;
            if (PODSPRINT_ADATA != NULL && WORLD->area == PODSPRINT_ADATA) {
                angle = (i32)((f64)PodSprint_RollMul(object) * angle);
            }
            NuMtxPreRotateZ(&matrix, angle);
        }
        if (object->player.secondary_lean_angle != 0) {
            NuMtxPreRotateX(&matrix, object->player.secondary_lean_angle);
        }
        if (object->player.tertiary_lean_angle != 0) {
            NuMtxPreRotateY(&matrix, object->player.tertiary_lean_angle);
        }
        ApplyExtraRotation(object, &matrix);
        if (object->movement_mode != 4 && (object->player.character_context == CHARACTER_CONTEXT_DROP_IN ||
                                           object->player.character_context == CHARACTER_CONTEXT_DROP_OUT)) {
            NUVEC displacement;
            f32 offset;
            offset = object->character_data->collision_radius * object->character_data->model_scale * 7.5;
            if (object->player.character_context == CHARACTER_CONTEXT_DROP_IN) {
                offset = (1.0f - drop_scale) * offset;
            } else {
                offset = -((1.0f - drop_scale) * offset);
            }
            FUN_00623f10(&displacement, &v001, &orientation);
            NuVecScale(&displacement, &displacement, offset);
            ((NuVecAdd_fn)NuVecAdd)(((NUVEC *)&(&matrix)[0].m30), ((NUVEC *)&(&matrix)[0].m30), &displacement);
        }
        if (object->use_model_origin < 2 &&
            (object->id == GameObjectRotationAtstId || object->id == id_ATST_LOWRES || object->id == id_ATAT)) {
            matrix.m31 = (f32)((f64)object->character_bottom * object->origin_scale + matrix.m31);
        }
        object->transform = matrix;
        if (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f) {
            object->model_draw_result = 0;
            continue;
        }
        object->flags_1f8 ^= 0x800;
        object->flags_ef0 &= ~0x20000u;
        object->reflection_active = 0;
        if (object->reflection_enabled != 0 && (f64)object->reflection_height != 2000000.0 &&
            object->ai_update_distance < WORLD->current_level->reflection_range) {
            object->reflection_active = (u8)MatrixReflection(&matrix, object->reflection_enabled, object->reflection_height,
                                                             WORLD->current_level->reflection_y, &reflected);
            object->draw_tertiary_mtx = reflected;
        }
        if (object->dead == 0 && (f64)object->floor_height != 2000000.0 && (object->flags_1f8 & 0x40) != 0 &&
            object->character_data->game_character->shadow_locators == 0) {
            GameDrawMtxSetIdentity(&shadow);
            FUN_00463460(&shadow, object->movement_angle + 0x8000);
            if (object->shadow_roll != 0) {
                saga_fn_NuMtxRotateZInline(&shadow, object->shadow_roll);
            }
            if (object->shadow_pitch != 0) {
                FUN_00463260(&shadow, object->shadow_pitch);
            }
            shadow.m30 = object->position.x;
            object->flags_ef0 |= 0x20000;
            shadow.m31 = object->floor_height + 0.005f;
            shadow.m32 = object->position.z;
            object->draw_secondary_mtx = shadow;
        }
    }
    return 0;
}
