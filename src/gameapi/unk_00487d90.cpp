// gameapi/, file unknown: game code next to the character setup. Harry
// Potter's houses and boggarts are still here, and so is the cursor that
// follows the tip of the gun.

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx_api.h"
#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct AbilityDataIndy { // size 0x48
    u8 pad00[0x10];
    u32 flags; // 0x10
    u8 pad14[0x48 - 0x14];
};

struct AbilityGameDataIndy { // size 0x398
    u8 pad000[0x204];
    u32 flags204; // 0x204
    u32 can;      // 0x208
    u8 pad20c[0x21c - 0x20c];
    u32 flags21c; // 0x21c
    u8 pad220[0x33c - 0x220];
    u16 abilities; // 0x33c
    u8 pad33e[0x398 - 0x33e];
};

struct CHARACTERDATA;
struct GAMECHARACTERDATA_s;
extern CHARACTERDATA *CDataList;
extern GAMECHARACTERDATA_s *GCDataList;
extern i32 CHARCOUNT;
extern u32 g_unk0105b628;
i32 FUN_008a9710(char *name); // looks an ability up by name

// Gives every character what its abilities allow.
void FUN_00487d90(void) {
    AbilityDataIndy *data = (AbilityDataIndy *)CDataList;
    AbilityGameDataIndy *game = (AbilityGameDataIndy *)GCDataList;
    i32 parseltongue = FUN_008a9710("parseltongue");
    i32 time_turner = FUN_008a9710("TimeTurner");
    i32 gryffindor = FUN_008a9710("Gryffindor");
    FUN_008a9710("Ravenclaw");
    FUN_008a9710("Hufflepuff");
    FUN_008a9710("Slytherin");
    FUN_008a9710("Muggle");
    g_unk0105b628 |= 0x1ff;
    for (i32 i = 0; i < CHARCOUNT; i++, data++, game++) {
        if ((data->flags & 0x2000) == 0) {
            if (game->flags21c & 0x4000000) {
                game->can |= 1;
            }
            if (game->flags204 & 0x800000) {
                game->can |= 2;
            }
            if (game->flags21c & 0x1000) {
                game->can |= 4;
            }
            if (game->abilities & (1 << gryffindor)) {
                game->can |= 0x20000;
            }
            if (game->abilities & (1 << time_turner)) {
                game->can |= 0x40;
            }
            if (game->abilities & (1 << parseltongue)) {
                game->can |= 0x20;
            }
        }
    }
}

struct __declspec(align(16)) PointIndy {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct CameraIndy {
    void FUN_00671ab0(nuvec_s *screen, nuvec_s *position, i32 unk, i32 unk2);
};

static inline void SetPoint(PointIndy *point, f32 x, f32 y, f32 z) {
    point->x = x;
    point->y = y;
    point->z = z;
    point->w = 1.0f;
}

extern "C" CameraIndy global_camera;
extern nuvec_s v000;

// Puts the cursor where the gun in the hand points, while aiming.
void FUN_00489010(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (object->context == g_unk00ec6f7c && object->phase > 1 && object->animation == 0x1fa && FUN_007ad700(object->model, 0x1fb)) {
        object->animation = 0x1fb;
    }
    if (object->context == g_unk00ec6f7c && (object->aim_flags & 0x200) == 0) {
        __declspec(align(16)) numtx_s hand = object->joints[object->current->place->joint];
        PointIndy position;
        position.x = hand.m30;
        position.y = hand.m31;
        position.z = hand.m32;
        hand.m30 = v000.x;
        hand.m31 = v000.y;
        hand.m32 = v000.z;
        hand.m33 = 1.0f;
        nuvec_s *offset = &object->current->item->type->shoot_offset;
        PointIndy tip;
        SetPoint(&tip, offset->x, offset->y, offset->z);
        NuVecMtxTransform((nuvec_s *)&tip, (nuvec_s *)&tip, &hand);
        tip.x += position.x;
        tip.y += position.y;
        tip.z += position.z;
        global_camera.FUN_00671ab0(&object->cursor, (nuvec_s *)&tip, 0, 1);
        object->cursor.z = 1.0f;
    }
}

struct WORLDINFO_s;

struct BogObjectIndy {
    u8 pad0000[0x6e];
    u8 dead; // 0x006e
    u8 pad006f[0x1cf4 - 0x6f];
    u32 f4_low : 3;
    u32 unk1cf4 : 1; // 0x1cf4:3
    u32 f4_high : 28;
    u8 pad1cf8[0x1d04 - 0x1cf8];
    u32 flags1d04; // 0x1d04
    u8 pad1d08[0x1e84 - 0x1d08];
    f32 fade; // 0x1e84
    u8 pad1e88[0x1ec8 - 0x1e88];
    i16 character; // 0x1ec8
    u8 pad1eca[0x1fc2 - 0x1eca];
    i16 animation; // 0x1fc2
    u8 pad1fc4[0x223c - 0x1fc4];
    i32 killed_by; // 0x223c
};

struct BogStartIndy {
    u8 pad000[0x1d6];
    i16 unk1d6; // 0x1d6
    i16 unk1d8; // 0x1d8
};

struct BogConfigIndy {
    u8 pad000[0x360];
    i16 boggart; // 0x360, what a boggart turns into for this character
};

struct GameAnimSetIndy {
    u8 pad00[0x14];
    i32 state; // 0x14
};

struct BogGizmoIndy {
    u8 pad00[0x3c];
    nuvec_s position; // 0x3c
    u8 pad48[2];
    u16 yaw; // 0x4a
    u8 pad4c[2];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0xa0 - 0x50];
    GameAnimSetIndy *anim_set; // 0xa0
    u8 pada4[4];
    GameObject_s *user; // 0xa8
    u8 padac[0x11c - 0xac];
    u32 flags; // 0x11c
    u8 pad120[0x170 - 0x120];
    u8 done : 1; // 0x170:0
    u8 unk170 : 7;
    u8 pad171[3];
    BogObjectIndy *boggart; // 0x174
};

extern WORLDINFO_s *WORLD;
extern i16 g_unk00df9afc; // characters
extern i16 g_unk00df8a24;
extern i16 g_unk00df8a28;
extern i16 g_unk00df9b34;
i32 FUN_007a9cf0(void *list, i32 character);
BogObjectIndy *FUN_0049eae0(i32 character, nuvec_s *position, u16 yaw, char *script, i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g, i32 h,
                            i32 i);
void FUN_00487660(BogGizmoIndy *gizmo, i32 unk);
void FUN_009139b0(GameAnimSetIndy *set, i32 on);
void FUN_00487750(BogGizmoIndy *gizmo);
void FUN_004891e0(BogGizmoIndy *gizmo);

// A wardrobe with a boggart: when it is open, what the character fears most
// comes out.
void FUN_004891e0(BogGizmoIndy *gizmo) {
    if (gizmo == NULL) {
        return;
    }
    i16 character = -1;
    if (gizmo->user != NULL) {
        character = ((BogConfigIndy *)OBJ(gizmo->user)->character_data->config)->boggart;
    }
    if (character < 0 || FUN_007a9cf0(WORLD != NULL ? (u8 *)WORLD + 0x13c : NULL, character) == 0) {
        character = g_unk00df9afc;
    }
    if (gizmo->visible && character > -1 && gizmo->boggart == NULL && gizmo->anim_set->state == 2) {
        gizmo->boggart = FUN_0049eae0(character, &gizmo->position, gizmo->yaw + 0x8000, "boggart", 0, 0, 1, 0, 0, 0, 0, 0, -1);
        if (gizmo->boggart != NULL) {
            ((BogStartIndy *)gizmo->boggart)->unk1d6 = 0x384;
            ((BogStartIndy *)gizmo->boggart)->unk1d8 = 0x2e;
            gizmo->boggart->flags1d04 |= 0x10000;
            gizmo->boggart->flags1d04 |= 0x400;
            gizmo->boggart->fade = 2.0f;
        }
    }
    if (gizmo->boggart != NULL && gizmo->boggart->animation != 0x2e) {
        gizmo->boggart->flags1d04 &= ~0x400;
        gizmo->boggart->fade = 0.0f;
    }
    if (gizmo->boggart != NULL) {
        if ((gizmo->boggart->unk1cf4 && gizmo->boggart->killed_by == g_unk00df8a24) || gizmo->boggart->dead != 0 ||
            (gizmo->boggart->unk1cf4 && gizmo->boggart->killed_by == g_unk00df8a28 && gizmo->boggart->character == g_unk00df9b34)) {
            FUN_00487660(gizmo, gizmo->flags & 1);
            gizmo->done = 1;
            FUN_009139b0(gizmo->anim_set, 0);
        }
    }
}

void FUN_00489420(BogGizmoIndy *gizmo, i32 on, u8 how) {
    if (on) {
        if (how & 2) {
            FUN_00487750(gizmo);
        } else if (how & 1) {
            FUN_004891e0(gizmo);
        }
    } else {
        i32 kind = how & 1;
        if (kind) {
            FUN_00487660(gizmo, kind);
        }
    }
}

// Pulls the character to where it is used.
i32 FUN_00489480(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if ((object->flags48 & 0x40000) == 0) {
        nuvec_s target;
        if (object->context_object != NULL) {
            target = *(nuvec_s *)((u8 *)object->context_object + 0x94);
        }
        f32 speed = *(f32 *)((u8 *)object + 0x800) * 10.0 + 5.0;
        *(f32 *)((u8 *)object + 0x1d44) = (target.x - object->head.x) * speed;
        *(f32 *)((u8 *)object + 0x1d4c) = (target.z - object->head.z) * speed;
    }
    return 1;
}
