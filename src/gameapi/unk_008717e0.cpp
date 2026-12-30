// from lb1 gameapi/specialmove_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

    u8 pad50[0x264];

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

    u8 pad2b8[0x59c];
    i16 character_context; // 0x854
    u8 pad856[0x1];
    // launch_origin
    char special_move;
    u8 pad858[0x4];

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

    u8 pad860[0x11dc];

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

    u8 pad1a44[0x2b0];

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
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

struct ANIMPACKET_s {
    u8 pad00[0x48];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
struct GameObject_s;
extern i32 g_unk00ec6ec4;
extern u32 g_unk0105d350;

struct SPECIALMOVE_s {
    u8 pad00[0xc3];
    u8 layer_bits; // 0xc3
    u8 padc4[0x20];
    i8 next_phase; // 0xe4
    u8 pade5[0x13];
};

extern struct SpecialMoveIndy g_unk0105d2d4[];
extern i32 g_unk00ec6ec0;

i32 SpecialMove_HasNextPhase(GameObject_s *object) {
    if (g_unk00ec6ec0 != -1 && object->character_context == g_unk00ec6ec0 &&
        (*(SPECIALMOVE_s **)&g_unk0105d2d4)[object->special_move].next_phase > 0) {
        return 1;
    }
    return 0;
}

i32 SpecialMove_IsInMultiPhase(GameObject_s *object) {
    if (object != 0 && (object->character_context == g_unk00ec6ec0 || object->character_context == g_unk00ec6ec4) &&
        object->special_move != -1 && (*(SPECIALMOVE_s **)&g_unk0105d2d4)[object->special_move].next_phase != -1) {
        return 1;
    }
    return 0;
}

void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits) {
    if (object == 0) {
        return;
    }
    if ((g_unk00ec6ec0 != -1 && object->character_context == g_unk00ec6ec0) ||
        (g_unk00ec6ec4 != -1 && object->character_context == g_unk00ec6ec4)) {
        bits |= (*(SPECIALMOVE_s **)&g_unk0105d2d4)[object->special_move].layer_bits;
    }
}

struct SMObj0062f070 {
    u8 pad00[0x820];
    SMObj0062f070 *p9a8; // 0x820
    u8 pad824[0x24];
    u16 w9d0; // 0x848
    u8 pad84a[0xa];
    i16 b9db; // 0x854
    u8 pad856[0x1];
    i8 b9de; // 0x857
    u8 pad858[0x4];
    u32 f9e4; // 0x85c
    u8 pad860[0x1766];
    u16 w42; // 0x1fc6
};

struct SMMove0062f070 {
    u16 w0; // 0x0
    u16 w2; // 0x2
    u16 w4; // 0x4
    u16 w6; // 0x6
    u8 pad08[0x94];
};

struct SMObj0062ef90 {
    u8 pad00[0x820];
    SMObj0062f070 *p9a8; // 0x820
    u8 pad824[0x30];
    i16 b9db; // 0x854
    u8 pad856[0x1];
    i8 b9de; // 0x857
    u8 pad858[0x4];
    u32 f9e4; // 0x85c
    u8 pad860[0x1748];
    char packet[0x9a8 - 8]; // 0x1fa8
};

struct nuvec_s;

struct SPECIALMOVE_sLb1 {
    u8 pad00[0x60];
    f32 attacker_speed_x; // 0x60
    u8 pad64[0x4];
    f32 victim_speed_x; // 0x68
    u8 pad6c[0x38];
    f32 victim_speed_z; // 0xa4
    u8 pada8[0x4];
    f32 attacker_speed_z; // 0xac
    u8 padb0[0x48];
};

extern struct SpecialMoveIndy g_unk0105d2d4[];
extern i32 SpecialMoveCount;
extern i32 g_unk00ec6ec0;

struct SMAnimView_s {
    u8 pad00[0x4];
    u32 flags4; // 0x4
};

struct SMAnimList_s {
    u8 pad00[0x8];
    SMAnimView_s **anims; // 0x8
};

struct SMObjView_s {
    u8 pad00[0x852];
    i8 b9db; // 0x852
    u8 pad853[0x4];
    i8 move9de; // 0x857
    u8 pad858[0x1774];
    SMAnimList_s *list50; // 0x1fcc
};

struct SMMoveView_s {
    i16 anim; // 0x0
    u8 pad02[0xf6];
};

i32 SpecialMove_AnimFlag2(SMObjView_s *obj) {
    if (g_unk00ec6ec0 != -1 && obj != 0 && obj->b9db == g_unk00ec6ec0) {
        i32 a = ((SMMoveView_s *)(*(SPECIALMOVE_sLb1 **)&g_unk0105d2d4))[obj->move9de].anim;
        return obj->list50->anims[a]->flags4 & 2;
    }
    return 0;
}

void FUN_00871d40(i32 idx, f32 *x, f32 *z) {
    if (idx >= 0 && idx < SpecialMoveCount) {
        if (x != 0) {
            *x = (*(SPECIALMOVE_sLb1 **)&g_unk0105d2d4)[idx].attacker_speed_x;
        }
        if (z != 0) {
            *z = (*(SPECIALMOVE_sLb1 **)&g_unk0105d2d4)[idx].attacker_speed_z;
        }
    }
}

void FUN_00871cf0(i32 idx, f32 *x, f32 *z) {
    if (idx >= 0 && idx < SpecialMoveCount) {
        if (x != 0) {
            *x = (*(SPECIALMOVE_sLb1 **)&g_unk0105d2d4)[idx].victim_speed_x;
        }
        if (z != 0) {
            *z = (*(SPECIALMOVE_sLb1 **)&g_unk0105d2d4)[idx].victim_speed_z;
        }
    }
}

f32 *__fastcall FUN_00871ab0(SMObj0062ef90 *obj) {
    if (obj != 0 && g_unk00ec6ec0 != -1) {
        if (g_unk00ec6ec4 != -1) {
            if (obj->b9db == g_unk00ec6ec0) {
                SMMove0062f070 *m = (SMMove0062f070 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + obj->b9de * 0xf8);
                if (obj->f9e4 & 0x400) {
                    return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w4, 1, 1);
                }
                return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w0, 1, 1);
            } else if (obj->b9db == g_unk00ec6ec4) {
                SMMove0062f070 *m = (SMMove0062f070 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + obj->b9de * 0xf8);
                u16 v = m->w6;
                if ((i16)v != -1 && (obj->p9a8->f9e4 & 0x400)) {
                    return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)v, 1, 1);
                }
                return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w2, 1, 1);
            }
        }
    }
    return 0;
}

void FUN_00871ba0(SMObj0062f070 *obj) {
    if (obj != 0 && g_unk00ec6ec0 != -1) {
        if (g_unk00ec6ec4 != -1) {
            if (obj->b9db == g_unk00ec6ec0) {
                SMMove0062f070 *m = (SMMove0062f070 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + obj->b9de * 0xf8);
                if (obj->f9e4 & 0x400) {
                    obj->w42 = m->w4;
                } else {
                    obj->w42 = m->w0;
                }
            } else if (obj->b9db == g_unk00ec6ec4) {
                SMMove0062f070 *m = (SMMove0062f070 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + obj->b9de * 0xf8);
                if ((obj->p9a8->f9e4 & 0x400) && (i16)m->w6 != -1) {
                    obj->w42 = m->w6;
                } else {
                    obj->w42 = m->w2;
                }
                obj->w9d0 = obj->w42;
            }
        }
    }
}

f32 FUN_00871d90(char *obj) {
    if (obj != 0 && (u8)obj[0x857] != 0xff) {
        char *move = (char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + (i8)obj[0x857] * 0xf8;
        i32 type = *(i16 *)(obj + 0x854);
        i32 idx;
        if (type == g_unk00ec6ec0) {
            idx = *(i16 *)move;
        } else if (type == g_unk00ec6ec4) {
            idx = *(i16 *)(move + 2);
        } else {
            return 1.0f;
        }
        u8 d = (u8)move[0xe5];
        if (d != 0) {
            char *anim = (*(char ***)(*(char **)(obj + 0x50) + 8))[idx];
            return (f32)d / (f32)(i8)anim[0xe];
        }
    }
    return 1.0f;
}

u32 FUN_00871e20(char *obj) {
    if (obj != 0 && *(i16 *)(obj + 0x854) == g_unk00ec6ec0 && *(u8 *)(obj + 0x857) != 0xff) {
        return (*(u32 *)(obj + 0x85c) >> 10) & 1;
    }
    return 0;
}

u32 FUN_00871e50(i32 idx, u32 mask) {
    if (idx != -1) {
        if (mask != 0) {
            return *(u32 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + idx * 0xf8 + 0xb8) & mask;
        }
        return *(u32 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + idx * 0xf8 + 0xb8);
    }
    return 0;
}

i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_) {
    char *obj = (char *)obj_;
    if (obj != 0 && *(i16 *)(obj + 0x854) == g_unk00ec6ec4 && *(u8 *)(obj + 0x857) != 0xff) {
        if (*(u16 *)((char *)(*(SPECIALMOVE_s **)&g_unk0105d2d4) + *(char *)(obj + 0x857) * 0xf8 + 0xb8) & 0x20) {
            return 1;
        }
    }
    return 0;
}

extern u32 g_unk00ecb728;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *, nuvec_s *, f32, f32, i32, u32);

i32 FUN_008720d0(char *obj, char *other) {
    f32 a[3];
    f32 d[3];
    a[0] = *(f32 *)(obj + 0x14);
    a[1] = *(f32 *)(obj + 0x2018) * *(f32 *)(obj + 0x1e2c) + *(f32 *)(obj + 0x18);
    a[2] = *(f32 *)(obj + 0x1c);
    if (NuVecDist((nuvec_s *)(other + 0x14), (nuvec_s *)(obj + 0x14), (nuvec_s *)d) != 0.0f) {
        if (NewRayCastScaleYMask((nuvec_s *)a, (nuvec_s *)d, 0.0f, 1.0f, 0, g_unk00ecb728 | g_unk0105d350 | 0x5f)) {
            return 1;
        }
    }
    return 0;
}
