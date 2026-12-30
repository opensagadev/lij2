// from lb1 gameapi/unk_00637650.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct DynGroup;
struct PLAYERITEMTYPE_s;
struct nugspline_s;

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

extern i32 netclient;

typedef struct AIPATHINFO_s {
    u8 pad00[0x1c];
} AIPATHINFO;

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

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x8];
    char b257; // 0x6e
    u8 pad6f[0x23];
    nuvec_s position; // 0x92
    u8 pad9e[0x148];
    u8 b3c8; // 0x1e8
    u8 pad1e9[0x5];
    u8 b3ce; // 0x1ee
    u8 pad1ef[0x1cdb];
    i16 character_id; // 0x1ec8
    u8 pad1eca[0x1c];
    u8 hitpoints; // 0x1ee6
    i8 current_hp;
    u8 pad_1eec[0x3e4]; // 0x1ee7
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

struct TagEntry00637c00 {
    u8 pad00[0x2c];
};

extern TagEntry00637c00 g_unk01056cf8[8];
extern i32 g_unk01056cf0;

struct TagWorldInner00637c00 {
    u8 pad00[0x64];
    u32 f64; // 0x64
    u8 pad68[0xe0];
    i8 b_d8; // 0xd8
    u8 padd9[0x3];
};

struct TagWorld00637c00 {
    u8 pad_pad00[0x4];
    u8 pad00[0x12c];
    TagWorldInner00637c00 *p12c; // 0x12c
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern GameObject_s *Player[8];

struct TakeOver00637e50 {
    GameObject_s *object; // 0x0
    NUVEC position;       // 0x4
    i32 heading;          // 0x10
    char script_name[16]; // 0x14
    i16 character_id;     // 0x24
    u8 source_creature;   // 0x26
    u8 registered_level;  // 0x27
    u8 current_level;     // 0x28
    u8 hitpoints;         // 0x29
    u8 contact_index;     // 0x2a
    u8 pad2b;
};

struct BogObjectIndy *FUN_0049eae0(int, struct nuvec_s *, unsigned short, char *, int, int, int, int, int, int, int, int, int);
typedef GameObject_s *(*FUN_0049eae0_fn)(i32 model, NUVEC *position, i32 angle, char *script_name, struct AIPATHINFO_s *path_info_,
                                         DynGroup *group, i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset,
                                         i32 spline_mode, i32 creature_set, struct PLAYERITEMTYPE_s *item);

i32 KillGameObject(GameObject_s *object, i32 reason, i32 a);
struct GameObject_s;
struct AIPATHINFO_s;

void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle, AIPATHINFO_s *path_info, i32 set_on_surface);

void InitPlayerAI(GameObject_s *object);

void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate);

void FUN_00796650(i32 restore_progress) {
    if (netclient != 0) {
        return;
    }
    i32 level = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
    TakeOver00637e50 *takeover = (TakeOver00637e50 *)g_unk01056cf8;
    for (i32 i = 0; i < g_unk01056cf0; ++i) {
        if (restore_progress != 0 || takeover[i].current_level != level) {
            takeover[i].object = 0;
        }
        if (takeover[i].contact_index != 0xff) {
            takeover[i].current_level = (u8)level;
        }
        if (takeover[i].registered_level == level) {
            if (takeover[i].object == 0) {
                if (takeover[i].source_creature == 0xff) {
                    if (takeover[i].current_level == level) {
                        takeover[i].object =
                            ((FUN_0049eae0_fn)FUN_0049eae0)(takeover[i].character_id, &takeover[i].position, takeover[i].heading,
                                                            takeover[i].script_name, 0, 0, 1, 0, 0, 0, 0, 0);
                    }
                } else {
                    GameObject_s *candidate = (GameObject_s *)Obj;
                    for (i32 j = 0; j < HIGHGAMEOBJECT; ++j, ++candidate) {
                        if (candidate->b3c8 == takeover[i].source_creature) {
                            takeover[i].object = candidate;
                            break;
                        }
                    }
                }
            }
            if (takeover[i].object != 0 && takeover[i].current_level != level) {
                KillGameObject(takeover[i].object, 5, 0);
                takeover[i].object = 0;
            }
        } else if (takeover[i].current_level == level && takeover[i].object == 0) {
            takeover[i].object = ((FUN_0049eae0_fn)FUN_0049eae0)(takeover[i].character_id, &takeover[i].position, takeover[i].heading,
                                                                 takeover[i].script_name, 0, 0, 1, 0, 0, 0, 0, 0);
        }
        if (takeover[i].object != 0) {
            takeover[i].object->current_hp = takeover[i].hitpoints;
            GameObject_s *controller;
            if (!(takeover[i].contact_index != 0xff && (controller = (GameObject_s *)((char **)Player)[takeover[i].contact_index]) != 0)) {
                SnapCreaturePos(takeover[i].object, &takeover[i].position, takeover[i].heading, 0, 1);
            } else {
                takeover[i].object->b257 = 0;
                takeover[i].object->flags1fc |= 0x1000;
                takeover[i].object->flags1fc |= 1;
                takeover[i].object->b3ce = 2;
                SnapCreaturePos(takeover[i].object, &controller->position, controller->movement_angle,
                                (AIPATHINFO_s *)((struct AIPATHINFO_s *)((char *)controller + 0x208)), 1);
                InitPlayerAI((GameObject_s *)controller);
                TakeOverGameObject(controller, takeover[i].object, 0, 1);
            }
        }
    }
}
