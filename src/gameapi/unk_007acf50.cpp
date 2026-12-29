// gameapi/, file unknown: animation lists, what a character is doing (its
// context), and the cursor of the aiming contexts.

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "itemobj_unk.h"

#include <string.h>

#define OBJ(o) ((ItemObjIndy *)(o))

f32 NuHalfToFloat(i16 half);
f32 SeekValF(f32 value, f32 target, f32 rate);
extern f32 FRAMETIME;

struct AnimInfoIndy {
    u8 pad00[0x1c];
    u8 frames[4]; // 0x1c
};

struct AnimIndy {
    u8 pad00[0x24];
    i16 speed; // 0x24, half float
    u8 pad26[2];
    i16 length; // 0x28, half float
    u8 pad2a[0x98 - 0x2a];
    AnimInfoIndy *info; // 0x98

    void *FUN_009d8350();
    void *FUN_009d8370();
};

struct AnimJointsIndy {
    void *FUN_009bfe00();
};

struct AnimListIndy {
    u8 pad00[0x34];
    AnimJointsIndy joints; // 0x34

    AnimIndy *FUN_004655b0(i32 animation, i32 unk);
};

struct ModelIndy {
    u8 pad00[4];
    AnimListIndy *anims; // 0x04
};

#define MODEL(m) ((ModelIndy *)(m))

i32 FUN_005eac10(void *skeleton, i32 joint);

AnimIndy *FUN_007acf50(CHARACTERMODEL_s *model, i32 animation) {
    if (model != NULL && MODEL(model)->anims != NULL) {
        return MODEL(model)->anims->FUN_004655b0(animation, -1);
    }
    return NULL;
}

bool FUN_007acf70(CHARACTERMODEL_s *model, i32 animation) {
    return FUN_007acf50(model, animation) != NULL;
}

void *FUN_007acfb0(CHARACTERMODEL_s *model, i32 animation) {
    AnimIndy *anim = FUN_007acf50(model, animation);
    if (anim != NULL) {
        return anim->FUN_009d8350();
    }
    return NULL;
}

void *FUN_007acfe0(CHARACTERMODEL_s *model, i32 animation) {
    AnimIndy *anim = FUN_007acf50(model, animation);
    if (anim != NULL) {
        return anim->FUN_009d8370();
    }
    return NULL;
}

static __forceinline f32 AnimListLength(CHARACTERMODEL_s *model, i32 animation) {
    AnimIndy *anim = FUN_007acf50(model, animation);
    if (anim != NULL) {
        return NuHalfToFloat(anim->length);
    }
    return 0.0f;
}

f32 FUN_007ad070(CHARACTERMODEL_s *model, i32 animation) {
    return AnimListLength(model, animation);
}

static __forceinline f32 AnimListSpeed(CHARACTERMODEL_s *model, i32 animation) {
    AnimIndy *anim = FUN_007acf50(model, animation);
    if (anim != NULL) {
        return NuHalfToFloat(anim->speed);
    }
    return 0.0f;
}

// How fast an animation plays.
f32 FUN_007ad1e0(CHARACTERMODEL_s *model, i32 animation) {
    return AnimListSpeed(model, animation);
}

extern "C" f32 NuAnimEndFrame(void *animation_data);

static __forceinline f32 AnimListEnd(CHARACTERMODEL_s *model, i32 animation) {
    void *data = FUN_007acfb0(model, animation);
    if (data != NULL) {
        return NuAnimEndFrame(data);
    }
    return 0.0f;
}

f32 FUN_007ad2f0(CHARACTERMODEL_s *model, i32 animation) {
    return AnimListEnd(model, animation);
}

bool FUN_007ad700(CHARACTERMODEL_s *model, i32 animation) {
    return FUN_007acfb0(model, animation) != NULL;
}

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 which) {
    if (FUN_007acfb0(model, animation) != NULL && (u32)which <= 3) {
        AnimIndy *anim = FUN_007acf50(model, animation);
        AnimInfoIndy *info = anim != NULL ? anim->info : NULL;
        return info->frames[which];
    }
    return 0.0f;
}

struct WORLDINFO_s;

struct CharSysIndy {
    i32 character_count;
    i32 unk4;
    i32 animation_count; // 0x08
};

extern WORLDINFO_s *WORLD;
extern struct APICHARSYS_s *apicharsys;
i32 FUN_007a9cf0(void *list, i32 character);

i32 FUN_007adb60(CHARACTERMODEL_s *model, i32 joint) {
    if (model != NULL && MODEL(model)->anims != NULL) {
        void *skeleton = MODEL(model)->anims->joints.FUN_009bfe00();
        if (skeleton != NULL && joint > -1) {
            return FUN_005eac10(skeleton, joint) != 0;
        }
    }
    return 0;
}

// How long a character's animation takes between two frames, in seconds.
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 blend) {
    if (character < 0 || character >= ((CharSysIndy *)apicharsys)->character_count) {
        return 0.0f;
    }
    if (animation < 0 || animation >= ((CharSysIndy *)apicharsys)->animation_count) {
        return 0.0f;
    }
    CHARACTERMODEL_s *model = (CHARACTERMODEL_s *)FUN_007a9cf0(WORLD != NULL ? (u8 *)WORLD + 0x13c : NULL, character);
    if (model == NULL || !FUN_007ad700(model, animation)) {
        return 0.0f;
    }
    f32 frames;
    f32 last = FUN_007ad2f0(model, animation);
    if (start >= 1.0f && start <= last) {
        if (end >= 1.0f && end <= last && end > start) {
            frames = end - start;
        } else {
            frames = last - start;
        }
    } else if (end >= 1.0f && end <= last) {
        frames = end - 1.0f;
    } else {
        frames = last - 1.0f;
    }
    f32 time = 1.0f / FUN_007ad1e0(model, animation) * frames;
    if (blend) {
        time = time - FUN_007ad070(model, animation);
    }
    return time;
}

struct ContextIndy { // size 0xa0
    u8 pad00[0x90];
    i16 context; // 0x90
    u8 pad92[0x97 - 0x92];
    i8 unk97;
    u8 pad98[0xa0 - 0x98];
};

void FUN_007afbd0(void *context_, i32 value) {
    ContextIndy *context = (ContextIndy *)context_;
    if (context != NULL) {
        memset(context, 0, sizeof(*context));
        context->context = value;
        context->unk97 = -1;
    }
}

// Moves the cursor with the stick.
void FUN_007afc00(GameObject_s *object_, nuvec_s *position, nuvec_s *velocity) {
    ItemObjIndy *object = OBJ(object_);
    f32 x = object->pad->stick_x * 1.25;
    f32 y = object->pad->stick_y * 1.25;
    i32 moved = 0;
    if (x != 0.0f || y != 0.0f) {
        object->aim_flags |= 0x200;
        moved = 1;
    }
    if (object->timer < 0.25f) {
        f32 scale = object->timer * 4.0;
        x *= scale;
        y *= scale;
    }
    f32 rate = moved ? 10.0f : 20.0f;
    velocity->x = SeekValF(velocity->x, x, rate);
    velocity->y = SeekValF(velocity->y, y, rate);
    position->x += velocity->x * FRAMETIME;
    position->y += FRAMETIME * velocity->y;
}

struct TargetKindIndy { // size 0xc
    i32 unk0;
    u32 flags; // 0x4
    char *name;
};

struct Unk0062c340Entry;
extern Unk0062c340Entry g_unk0062c340Table[39];
extern f32 g_unk01058598;
extern f32 g_unk00ec7044;
extern f32 g_unk00ec7048;
extern f32 g_unk00ec704c;
extern i32 g_unk00ec84c0; // the cursor pictures: player one,
extern i32 g_unk00ec84c4; // player two,
extern i32 g_unk00ec84c8; // a gun for each,
extern i32 g_unk00ec84cc;
extern i32 g_unk00ec84d0; // the ring around what is aimed at,
extern i32 g_unk00ec84d4; // the whip,
extern i32 g_unk00ec84d8; // the ring once it is locked on
extern i32 g_unk00ec84e8; // and the gun in a two player game.
extern u8 g_unk00f08094;

// Colour, size and picture of a player's cursor. It pulses, and turns green
// on something that can be hit.
static void FUN_007aff30(ItemObjIndy *object, u8 *red, u8 *green, u8 *blue, f32 *alpha, f32 *size, i32 *pictures) {
    if (object->target != NULL && (((TargetKindIndy *)g_unk0062c340Table)[object->target_kind].flags & 0x20) != 0) {
        *red = 0x1f;
        *green = 0xff;
        *blue = 0x3f;
    } else {
        *red = 0xff;
        *green = 0xff;
        *blue = 0xff;
    }
    *alpha = NuSinApprox((i32)(NuFmod(g_unk01058598, 0.5f) * 2.0f * 65536.0)) * 0.15000000596046448 + 0.8500000238418579;
    *size = g_unk00ec7048;
    if (object->timer < (f64)0.2f) {
        *alpha = object->timer / (f64)0.2f * *alpha;
    }
    if (object->player == 0) {
        pictures[0] = g_unk00ec84c0;
    } else if (object->player == 1) {
        pictures[0] = g_unk00ec84c4;
    } else {
        pictures[0] = -1;
    }
    if (pictures[0] != -1) {
        if (object->context != -1) {
            i32 context = object->context;
            i32 locked = 0;
            if (context == g_unk00ec6ed4) {
                pictures[0] = g_unk00ec84d4;
                locked = object->lock_type;
            } else if (context == g_unk00ec6f7c && g_unk00f08094 == 0) {
                pictures[0] = pictures[0] == g_unk00ec84c0 ? g_unk00ec84c8 : g_unk00ec84cc;
                locked = object->lock_type;
            } else if (context == g_unk00ec6f7c && g_unk00f08094 != 0) {
                pictures[0] = g_unk00ec84e8;
                locked = object->lock_type;
            } else if (context == g_unk00ec7020 || context == g_unk00ec6ec8) {
                locked = object->lock_type;
            }
            if (locked != 0) {
                pictures[1] = g_unk00ec84d8;
                return;
            }
        }
        pictures[1] = g_unk00ec84d0;
        return;
    }
    pictures[1] = -1;
}

struct AimPictureIndy { // size 0x14
    u8 pad00[0xc];
    u8 loaded; // 0x0c
    u8 pad0d[0x14 - 0xd];
};

struct AimWorldIndy {
    u8 pad000[0x34c];
    AimPictureIndy *pictures; // 0x34c
};

struct AimMessageIndy { // size 0x60, as 0x00ecf930
    char *text;
    nuvec_s *position; // 0x04
    f32 unk08;
    f32 size; // 0x0c
    u8 pad10[0x17 - 0x10];
    u8 alpha;  // 0x17
    i32 flags; // 0x18
    f32 time;  // 0x1c
    u8 pad20[0x28 - 0x20];
    u8 red; // 0x28
    u8 green;
    u8 blue;
    u8 pad2b;
    AimPictureIndy *picture; // 0x2c
    u8 pad30[0x54 - 0x30];
    void *draw; // 0x54
    u8 pad58[0x60 - 0x58];
};

struct AimMessageLiveIndy {
    u8 pad000[0xee];
    i16 picture; // 0xee
    u8 padf0[0x10d - 0xf0];
    u8 player; // 0x10d
};

extern AimMessageIndy g_unk00ecf930;
i32 NuStrCpy(char *out, const char *in);
void FUN_007afd10();
AimMessageLiveIndy *FUN_008dd1d0(AimMessageIndy *message);

void *FUN_007b00b0(GameObject_s *object_, nuvec_s *locked, i32 last) {
    ItemObjIndy *object = OBJ(object_);
    AimMessageIndy message = g_unk00ecf930;
    char text[32];
    i32 pictures[2];
    u8 red;
    u8 green;
    u8 blue;
    f32 alpha;
    f32 size;
    NuStrCpy(text, "[    ]");
    FUN_007aff30(object, &red, &green, &blue, &alpha, &size, pictures);
    message.red = red;
    message.green = green;
    message.blue = blue;
    f64 opacity = alpha * 128.0;
    message.text = text;
    message.alpha = (u8)(i32)opacity;
    message.size = size;
    if (last) {
        message.flags = 0x405000;
        message.time = 0.1f;
    } else {
        message.flags = 0x401080;
    }
    message.position = &object->cursor;
    if (pictures[0] != -1) {
        AimPictureIndy *picture = &((AimWorldIndy *)WORLD)->pictures[pictures[0]];
        if (picture->loaded) {
            message.picture = picture;
            message.draw = (void *)FUN_007afd10;
            message.size = size * (f64)0.4f;
        }
    }
    AimMessageLiveIndy *live = FUN_008dd1d0(&message);
    if (live != NULL) {
        live->picture = pictures[0];
        live->player = object->player;
    }
    if (locked != NULL && pictures[1] != -1) {
        f64 half = g_unk00ec7044 * 0.5;
        if (object->lock_timer < half) {
            message.alpha = (u8)(i32)(object->lock_timer / half * opacity);
        }
        message.size = g_unk00ec704c;
        message.flags = 0x4010c7;
        message.position = locked;
        if (message.picture != NULL) {
            AimPictureIndy *picture = &((AimWorldIndy *)WORLD)->pictures[pictures[1]];
            if (picture->loaded) {
                message.picture = picture;
            }
        }
        FUN_008dd1d0(&message);
    }
    return live;
}

void *FUN_007b02b0(GameObject_s *object, nuvec_s *locked, i32 type) {
    return FUN_007b00b0(object, locked, 0);
}

void FUN_007b02c0(GameObject_s *object) {
    FUN_007b00b0(object, NULL, 1);
}

extern i32 g_unk01059bc0;
extern i32 (*g_unk01059854)(GameObject_s *object);

i32 FUN_007b04f0(GameObject_s *object, i32 standing) {
    if (g_unk01059bc0 != 1 && g_unk01059854 != NULL && g_unk01059854(object) && (OBJ(object)->flags4c & 0x100) != 0 &&
        (!standing || (OBJ(object)->on_ground != 0 && FUN_00852af0(object)))) {
        return 1;
    }
    return 0;
}
