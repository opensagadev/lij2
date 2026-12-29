// from lij1 gameapi/apiobject_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct nufpar_s;
struct nufpar_s;
extern "C" f32 FUN_007aa990(f32 f);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
float NuRandFloat(void);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
struct nuvec_s;

struct CHARACTERANIM_s {
    char *name; // 0x0
    u32 flags;  // 0x4
    u8 pad08[0x20];
};

struct CHARACTERDATA {
    i32 name_id;                 // 0x0
    u32 model_flags;             // 0x4
    char *dir;                   // 0x8
    char *name;                  // 0xc
    CHARACTERANIM_s *animations; // 0x10
    i16 animation_count;         // 0x14
    i16 icon_model;              // 0x16
    void *move_fn;               // 0x18
    void *animate_fn;            // 0x1c
    u8 pad20[0x4];
    void *post_animate_fn;    // 0x24
    void *game_character;     // 0x28
    void *effects;            // 0x2c
    f32 scaled_radius;        // 0x30
    f32 collision_radius;     // 0x34
    f32 bottom;               // 0x38
    f32 top;                  // 0x3c
    f32 model_scale;          // 0x40
    u32 ai_path_capabilities; // 0x44
    u32 extra_flags;          // 0x48
};

struct APICHARACTERSYS_s {
    u8 pad00[0x8];
    i32 model_id_capacity; // 0x8
    u8 pad0c[0x18];
    void *animations; // 0x24
    u8 pad28[0x10];
};

extern struct APICHARSYS_s *apicharsys;

struct GameObject_s {
    u8 pad00[0x48];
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

    u8 pad50[0xc];
    nuvec_s position; // 0x5c
    u8 pad68[0x1f70];
    nuvec_s velocity;          // 0x1fd8
    nuvec_s previous_velocity; // 0x1fe4
    u8 pad1ff0[0x18];
    nuvec_s v98;       // 0x2008
    f32 scaled_radius; // 0x2014
    u8 pad2018[0x4];
    f32 collision_radius; // 0x201c
    u8 pad2020[0x120];
    unsigned __int64 collide_with; // 0x2140
    u8 pad2148[0x4];
    f32 radius; // 0x214c
    u8 pad2150[0x8];
    unsigned __int64 collide_mask; // 0x2158
    u8 pad2160[0x270];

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

    u8 pad23d4[0x560];

    union {
        u32 flags9e4; // 0x9e4

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9e4 bit 7, ObjOpponentStillThere
        };
    };

    u8 pad2938[0xa24];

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

    u8 pad336c[0x22c];
};

extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags);
static f32 FUN_007aa950(f32 a, f32 b);

i32 QuickNewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags, f32 max_distance, f32 step) {
    f32 distance;
    i32 hit;
    NUVEC direction;
    NUVEC travelled;
    NUVEC current;
    NUVEC segment;
    if (step > 0.0f) {
        distance = movement->x * movement->x + movement->y * movement->y + movement->z * movement->z;
        if (distance > max_distance * max_distance) {
            return 0;
        }
        if (distance < step * step) {
            return NewRayCastScaleYMask(position, movement, radius, scan_flags);
        }
        distance = FUN_007aa990(distance);
        NuVecScale(&direction, movement, FUN_007aa950(1.0f, distance));
        travelled.z = travelled.y = travelled.x = 0.0f;
        current = *position;
        while (distance > 0.0f) {
            if (distance >= step) {
                NuVecScale(&segment, &direction, step);
                distance -= step;
            } else {
                NuVecScale(&segment, &direction, distance);
                distance = 0.0f;
            }
            hit = NewRayCastScaleYMask(&current, &segment, radius, scan_flags);
            if (hit != 0) {
                NuVecAdd(movement, &travelled, &segment);
                return hit;
            }
            NuVecAdd(&current, &current, &segment);
            NuVecAdd(&travelled, &travelled, &segment);
        }
        return 0;
    } else {
        return NewRayCastScaleYMask(position, movement, radius, scan_flags);
    }
}

extern f32 MINFORCEAPART;
extern f32 MAXFORCEAPART;
#define U64_PAIR(x) (x)
static f32 FUN_007aada0(i32 angle);

struct Unk58ce30Obj {
    u8 pad00[0x1fc];
    u32 bit0 : 1; // 0x1fc
    u32 bit1 : 1; // 0x1fc
    u8 pad200[0x1dd8];
    f32 f68; // 0x1fd8
    u8 pad1fdc[0x4];
    f32 f70; // 0x1fe0
    u8 pad1fe4[0x168];
    f32 f200; // 0x214c
    u8 pad2150[0x4];
    f32 f208; // 0x2154
};

static void FUN_007ac1a0(Unk58ce30Obj *a, Unk58ce30Obj *b) {
    // The equal-speed case uses the pair the other way round (stack slots).
    f32 u;
    f32 v;
    u16 angle = (u16)(i32)(NuRandFloat() * 65536.0);
    if (a->bit1 && !b->bit1) {
        u = FUN_007aada0(angle) * 4.0;
        b->f68 = u;
        v = FUN_007aada0(angle + 0x4000) * 4.0;
        b->f70 = v;
        b->f200 = u;
        b->f208 = v;
        a->f200 = a->f68;
        a->f208 = a->f70;
    } else if (!a->bit1 && b->bit1) {
        u = FUN_007aada0(angle) * 4.0;
        a->f68 = u;
        v = FUN_007aada0(angle + 0x4000) * 4.0;
        a->f70 = v;
        a->f200 = u;
        a->f208 = v;
        b->f200 = b->f68;
        b->f208 = b->f70;
    } else {
        v = FUN_007aada0(angle) * 2.0f;
        a->f68 = v;
        u = FUN_007aada0(angle + 0x4000) * 2.0f;
        a->f70 = u;
        a->f200 = v;
        a->f208 = u;
        b->f68 = -v;
        b->f70 = -a->f70;
        b->f200 = b->f68;
        b->f208 = b->f70;
    }
}

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_007aa950(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static f32 FUN_007aada0(i32 angle) {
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

struct APIOBJECT_s;
extern i32 g_unk00ec683c;
extern f32 (*g_unk01059808)(f32, f32, f32);

i32 FUN_007ac320(APIOBJECT_s *first_api, APIOBJECT_s *second_api) {
    GameObject_s *second = (GameObject_s *)second_api;
    f32 value;
    f32 distance = 0.0f;
    i32 already_touching;
    GameObject_s *first = (GameObject_s *)first_api;
    f32 first_weight = 0.0f;
    NUVEC *first_position = &first->v98;
    NUVEC *second_position = &second->v98;
    f32 first_dot;
    f32 second_dot;
    NUVEC normal;
    NUVEC first_component;
    NUVEC second_component;
    NUVEC average;
    f32 second_speed;
    f32 first_speed;
    f32 second_weight;
    if ((U64_PAIR(first->collide_with) & U64_PAIR(second->collide_mask)) != 0 ||
        (U64_PAIR(second->collide_with) & U64_PAIR(first->collide_mask)) != 0) {
        already_touching = 1;
    } else {
        already_touching = 0;
    }
    U64_PAIR(first->collide_with) |= U64_PAIR(second->collide_mask);
    U64_PAIR(second->collide_with) |= U64_PAIR(first->collide_mask);
    value = first->scaled_radius + second->scaled_radius;
    if (value > 0.0f) {
        first_weight = first->scaled_radius / value * 2.0f;
        second_weight = 2.0f - first_weight;
    } else {
        first_weight = second_weight = 1.0f;
    }
    if (g_unk00ec683c > distance && ((first->flags1f8 & 0x100000) != 0 || (second->flags1f8 & 0x100000) != 0) && g_unk01059808 != 0) {
        f32 dx = second->position.x - first->position.x;
        f32 dz = second->position.z - first->position.z;
        u16 angle = (u16)(i32)((dx == 0.0f && dz == 0.0f) ? NuRandFloat() * 65536.0 : NuAtan2D(dx, dz));
        NUVEC push;
        push.x = FUN_007aada0(angle) * 1.5;
        push.z = FUN_007aada0(angle + 0x4000) * 1.5;
        if (!second->dont_push) {
            second->velocity.x = g_unk01059808(second->velocity.x, push.x, 10.0f);
            second->velocity.z = g_unk01059808(second->velocity.z, push.z, 10.0f);
            ((Unk58ce30Obj *)second)->f200 = second->velocity.x;
            ((Unk58ce30Obj *)second)->f208 = second->velocity.z;
        }
        if (!first->dont_push) {
            first->velocity.x = g_unk01059808(first->velocity.x, -push.x, 10.0f);
            first->velocity.z = g_unk01059808(first->velocity.z, -push.z, 10.0f);
            ((Unk58ce30Obj *)first)->f200 = first->velocity.x;
            ((Unk58ce30Obj *)first)->f208 = first->velocity.z;
        }
        return already_touching ? 1 : 2;
    }
    if (already_touching == 0) {
        if ((first->flags1f8 & 0x80) != 0) {
            return 2;
        }
        if ((second->flags1f8 & 0x80) != 0) {
            return 2;
        }
        if (NuFabs(second_position->x - first_position->x) < (f64)0.0001f &&
            NuFabs(second_position->z - first_position->z) < (f64)0.0001f && NuFabs(first->previous_velocity.x) < (f64)0.0001f &&
            NuFabs(first->previous_velocity.z) < (f64)0.0001f && NuFabs(second->previous_velocity.x) < (f64)0.0001f &&
            NuFabs(second->previous_velocity.z) < (f64)0.0001f) {
            FUN_007ac1a0((Unk58ce30Obj *)first, (Unk58ce30Obj *)second);
            return 2;
        }
        normal.x = second_position->x - first_position->x;
        normal.z = second_position->z - first_position->z;
        distance = FUN_007aa990(normal.x * normal.x + normal.z * normal.z);
        if (distance == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / distance;
        }
        normal.x *= value;
        normal.z *= value;
        first_speed =
            FUN_007aa990(first->previous_velocity.x * first->previous_velocity.x + first->previous_velocity.z * first->previous_velocity.z);
        if (first_speed == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / first_speed;
        }
        first_component.x = first->previous_velocity.x * value;
        first_component.z = first->previous_velocity.z * value;
        second_speed = FUN_007aa990(second->previous_velocity.x * second->previous_velocity.x +
                                    second->previous_velocity.z * second->previous_velocity.z);
        if (second_speed == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / second_speed;
        }
        second_component.x = second->previous_velocity.x * value;
        second_component.z = second->previous_velocity.z * value;
        first_dot = first_component.x * normal.x + first_component.z * normal.z;
        second_dot = second_component.x * normal.x + second_component.z * normal.z;
        value = first_dot * first_speed;
        first_component.x = normal.x * value;
        first_component.z = normal.z * value;
        value = second_dot * second_speed;
        second_component.x = normal.x * value;
        second_component.z = normal.z * value;
        if (first->dont_push && !second->dont_push) {
            second->velocity.x += (first_component.x - second_component.x) * first_weight * 2.0;
            second->velocity.z += (first_component.z - second_component.z) * first_weight * 2.0;
        } else if (!first->dont_push && second->dont_push) {
            first->velocity.x += (second_component.x - first_component.x) * second_weight * 2.0;
            first->velocity.z += (second_component.z - first_component.z) * second_weight * 2.0;
        } else {
            first->velocity.x += (second_component.x - first_component.x) * second_weight;
            first->velocity.z += (second_component.z - first_component.z) * second_weight;
            second->velocity.x += (first_component.x - second_component.x) * first_weight;
            second->velocity.z += (first_component.z - second_component.z) * first_weight;
        }
        ((Unk58ce30Obj *)first)->f200 = first->velocity.x;
        ((Unk58ce30Obj *)first)->f208 = first->velocity.z;
        ((Unk58ce30Obj *)second)->f200 = second->velocity.x;
        ((Unk58ce30Obj *)second)->f208 = second->velocity.z;
        return 2;
    }
    if ((first->flags1f8 & 0x80) != 0) {
        return 1;
    }
    if ((second->flags1f8 & 0x80) != 0) {
        return 1;
    }
    if (NuFabs(second_position->x - first_position->x) < (f64)0.0001f && NuFabs(second_position->z - first_position->z) < (f64)0.0001f &&
        NuFabs(first->previous_velocity.x) < (f64)0.0001f && NuFabs(first->previous_velocity.z) < (f64)0.0001f &&
        NuFabs(second->previous_velocity.x) < (f64)0.0001f && NuFabs(second->previous_velocity.z) < (f64)0.0001f) {
        FUN_007ac1a0((Unk58ce30Obj *)first, (Unk58ce30Obj *)second);
        return 1;
    }
    average.x = 0.5 * (first->previous_velocity.x + second->previous_velocity.x);
    average.z = 0.5 * (first->previous_velocity.z + second->previous_velocity.z);
    if (first_position->x != second_position->x || first_position->z != second_position->z) {
        normal.x = second_position->x - first_position->x;
        normal.z = second_position->z - first_position->z;
        value = FUN_007aa950(1.0f, FUN_007aa990(normal.x * normal.x + normal.z * normal.z));
        normal.x *= value;
        normal.z *= value;
        if (normal.x == 0.0f && normal.z == 0.0f) {
            FUN_007ac1a0((Unk58ce30Obj *)first, (Unk58ce30Obj *)second);
            return 1;
        }
        value = FUN_007aa990(average.x * average.x + average.z * average.z);
        if (value < MINFORCEAPART) {
            value = MINFORCEAPART;
        } else if (value > MAXFORCEAPART) {
            value = MAXFORCEAPART;
        }
        value = value * (3.0 / 2.1f);
        normal.x *= value;
        normal.z *= value;
        if (first->dont_push && !second->dont_push) {
            second->velocity.x = average.x + normal.x * 2.0;
            second->velocity.z = average.z + normal.z * 2.0;
        } else if (!first->dont_push && second->dont_push) {
            first->velocity.x = average.x - normal.x * 2.0;
            first->velocity.z = average.z - normal.z * 2.0;
        } else {
            first->velocity.x = average.x - normal.x;
            first->velocity.z = average.z - normal.z;
            second->velocity.x = average.x + normal.x;
            second->velocity.z = average.z + normal.z;
        }
        ((Unk58ce30Obj *)first)->f200 = first->velocity.x;
        ((Unk58ce30Obj *)first)->f208 = first->velocity.z;
        ((Unk58ce30Obj *)second)->f200 = second->velocity.x;
        ((Unk58ce30Obj *)second)->f208 = second->velocity.z;
    }
    return 1;
}

i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *str);
void lij1_fn_0058bda0(...);

struct ACTIONINFO_s {
    char *name; // 0x0
    u32 flags;  // 0x4
};

extern ACTIONINFO_s *APIActionInfo;

struct EXTRAACTIONDATA_s {
    char *name; // 0x0
    i32 action; // 0x4
};

extern EXTRAACTIONDATA_s *APIExtraActionData;

i32 ActionFromName(const char *name) {
    i32 action;
    EXTRAACTIONDATA_s *extra;

    if ((*(APICHARACTERSYS_s **)&apicharsys) == NULL) {
        return -1;
    }
    if (APIActionInfo != NULL) {
        for (action = 0; action < (*(APICHARACTERSYS_s **)&apicharsys)->model_id_capacity; ++action) {
            if (NuStrICmp(APIActionInfo[action].name, name) == 0) {
                return action;
            }
        }
    }
    if (APIExtraActionData != NULL) {
        for (extra = APIExtraActionData; extra->name != NULL; ++extra) {
            if (NuStrICmp(extra->name, name) == 0) {
                return extra->action;
            }
        }
    }
    return -1;
}

struct NUFPAR {
    u8 pad00[0x910];
    char *word_buffer_ptr; // 0x910
};

nufpar_s *NuFParCreate(char *filename);
i32 NuFParGetLine(nufpar_s *parser);
i32 NuFParGetWord(nufpar_s *parser);
void NuFParDestroy(nufpar_s *parser);

CHARACTERDATA *ConfigureCharacterList(char *file, VARIPTR *buffer_start, VARIPTR *buffer_end, i32 maximum, i32 *count_out, i32 game_stride,
                                      void **game_data_out) {
    NUFPAR *parser;
    CHARACTERDATA *first;
    CHARACTERDATA *current;
    i16 directory_offsets[500];
    i16 filename_offsets[500];
    char strings[10000];
    i32 count;
    i32 offset;
    i32 inside;
    i32 index;
    i32 length;
    parser = (NUFPAR *)NuFParCreate(file);
    if (parser == NULL) {
        lij1_fn_0058bda0(file);
    }
    if (maximum > 500) {
        maximum = 500;
    }
    buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
    first = (CHARACTERDATA *)buffer_start->void_ptr;
    current = first;
    count = 0;
    memset(strings, 0, sizeof(strings));
    strings[0] = 0;
    offset = 0;
    inside = 0;
    while (NuFParGetLine((nufpar_s *)parser) != 0) {
        NuFParGetWord((nufpar_s *)parser);
        if (*parser->word_buffer_ptr == 0) {
            continue;
        }
        if (inside != 0) {
            if (NuStrICmp(parser->word_buffer_ptr, "char_end") == 0) {
                inside = 0;
                if (directory_offsets[count] != -1 && filename_offsets[count] != -1) {
                    ++count;
                    ++current;
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "dir") == 0) {
                if (NuFParGetWord((nufpar_s *)parser) != 0) {
                    length = NuStrLen(parser->word_buffer_ptr);
                    if (offset + length + 1 < 10000) {
                        NuStrICmp(strings + offset, parser->word_buffer_ptr);
                        directory_offsets[count] = (i16)offset;
                        offset += length + 1;
                    }
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "file") == 0) {
                if (NuFParGetWord((nufpar_s *)parser) != 0) {
                    length = NuStrLen(parser->word_buffer_ptr);
                    if (offset + length + 1 < 10000) {
                        NuStrICmp(strings + offset, parser->word_buffer_ptr);
                        filename_offsets[count] = (i16)offset;
                        offset += length + 1;
                    }
                }
            }
        } else if (NuStrICmp(parser->word_buffer_ptr, "char_start") == 0 && count < maximum) {
            inside = 1;
            directory_offsets[count] = filename_offsets[count] = -1;
            current->name_id = -1;
            current->model_flags = 0;
            current->dir = NULL;
            current->name = NULL;
            current->animations = NULL;
            current->animation_count = 0;
            current->move_fn = NULL;
            current->animate_fn = NULL;
            current->post_animate_fn = NULL;
            current->game_character = NULL;
            current->effects = NULL;
            current->scaled_radius = 1.0f;
            current->collision_radius = 0.5f;
            current->bottom = -0.5f;
            current->top = 0.5f;
            current->model_scale = 1.0f;
            current->icon_model = -1;
            current->ai_path_capabilities = 0;
            current->extra_flags = 0;
        }
    }
    NuFParDestroy((nufpar_s *)parser);
    if (count > 0) {
        buffer_start->void_ptr = current;
        memcpy(buffer_start->void_ptr, strings, (u32)offset);
        for (index = 0; index < count; ++index) {
            first[index].dir = (char *)buffer_start->void_ptr + directory_offsets[index];
            first[index].name = (char *)buffer_start->void_ptr + filename_offsets[index];
        }
        buffer_start->addr = (buffer_start->addr + offset + 3u) & ~3u;
        if (game_stride > 0) {
            if (game_data_out != NULL) {
                *game_data_out = buffer_start->void_ptr;
            }
            for (index = 0; index < count; ++index) {
                first[index].game_character = buffer_start->void_ptr;
                buffer_start->addr += game_stride;
            }
        }
        buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
        if (count_out != NULL) {
            *count_out = count;
        }
        return first;
    }
    lij1_fn_0058bda0(file);
    return NULL;
}
