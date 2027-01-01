// gameapi/, file unknown: light from a wand or a torch (the context SpellCast),
// Lumos in Harry Potter.

#include "../nu2api/numath/nufloat.h"
#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct WORLDINFO_s;
struct nupad_s;
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern u32 g_unk00ec63c8;
extern i16 id_FILCH;
extern i32 g_unk00ec7008; // the context SpellCast
extern i16 g_unk00ec7ee8; // animations
extern i16 g_unk00ec7eec;
extern i16 g_unk00ec7b10;
extern i16 g_unk00ec7b14;
extern i16 g_unk00ec7d10;
extern f32 g_unk00ecf8d4; // times
extern f32 g_unk00ecf8d8;
extern i32 g_unk00ec6ec4; // contexts
extern i32 g_unk00ec6ec0;
extern i32 g_unk00ec6f40;
extern i32 g_unk00ec6fdc;
extern i32 g_unk00ec6f9c;
extern i32 g_unk00ec6e68;
extern i32 g_unk00ec6e64;
extern i32 g_unk00ec6f88;
extern i32 g_unk00ec6ff4;
extern i32 g_unk00ec6f78;
extern i32 g_unk00ec6e70;
extern i32 g_unk00ec6e74;
extern i32 g_unk00ec6e94;
extern i32 (*g_unk0106017c)(GameObject_s *object, i32 unk);
extern i32 g_unk00ec7a18;
extern i32 g_unk00ecf8d0;

i32 FUN_009c3020(char *name);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 unk, i32 unk2);
ItemLinkIndy *FUN_0079a320(GameObject_s *object, u64 flags);
i32 FUN_00799f00(GameObject_s *object, i32 a, i32 b, i32 c, i32 d, i32 e);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumble(nupad_s *pad, f32 strength, i32 unk);

#define ITEM_LIGHT 0x10000

struct LightEffectDataIndy {
    u8 pad00[0x24];
    i32 kind;  // 0x24
    i32 shape; // 0x28
    u8 pad2c[0x78 - 0x2c];
    f32 unk78; // 0x78
    u8 pad7c[0xb0 - 0x7c];
    i32 changed; // 0xb0
};

struct LightEffectIndy {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void SetName(char *name); // 0x48

    u8 pad04[0x440 - 0x4];
    LightEffectDataIndy *data; // 0x440
};

struct LightStateIndy {
    LightEffectIndy *effect;
    u8 pad04[0x2c - 0x4];
    i32 unk2c; // 0x2c
};

struct LightObjIndy {
    u8 pad0000[0x185c];
    f32 fade; // 0x185c
    f32 hold; // 0x1860
    u8 pad1864[0x190c - 0x1864];
    LightStateIndy light; // 0x190c
    u8 pad193c[0x1d04 - 0x193c];
    u32 d04_low : 2;
    u32 lit : 1; // 0x1d04:2
    u32 d04_high : 29;
    u8 pad1d08[0x1d18 - 0x1d08];
    u8 unk1d18; // 0x1d18
    u8 pad1d19[0x1d24 - 0x1d19];
    u8 role; // 0x1d24
    u8 pad1d25[0x1ec8 - 0x1d25];
    i16 character; // 0x1ec8
};

#define LIGHT(o) ((LightObjIndy *)(o))

// Whether the button is held, or the computer wants light.
i32 FUN_008d92c0(GameObject_s *object) {
    if ((OBJ(object)->flags4c & 0x100) != 0) {
        return (OBJ(object)->pad->held & g_unk00ec63c8) != 0;
    }
    if (LIGHT(object)->role == 15) {
        return 1;
    }
    return LIGHT(object)->character == id_FILCH;
}

// The same for the moment the button goes down.
i32 FUN_008d9310(GameObject_s *object) {
    if ((OBJ(object)->flags4c & 0x100) != 0) {
        return (*(u32 *)((u8 *)OBJ(object)->pad + 8) & g_unk00ec63c8) != 0;
    }
    if (!LIGHT(object)->lit && LIGHT(object)->role == 15) {
        return 1;
    }
    if (!LIGHT(object)->lit && LIGHT(object)->character == id_FILCH) {
        return 1;
    }
    return 0;
}

void FUN_008d9370(void) {
    g_unk00ecf8d0 = FUN_009c3020("MUZ_lumos");
}

struct LightParamsIndy {
    i32 kind;
    void *level; // 0x04
    f32 unk08;
    f32 unk0c;
    f32 unk10;
    u8 pad_14[0x4];
};

struct LightMakerIndy {
    LightEffectIndy *FUN_00a47e00(void *type, i32 a, i32 b, i32 c, i32 d, i32 e, LightParamsIndy *params);
};

extern LightMakerIndy g_unk00ed6630;
extern u8 g_unk00ed7be8[];

// from lij1 gameapi/unk_005df180.cpp

f32 FUN_008d9470(f32 f) {
    if (f > 0.0f) {
        return 1.0f;
    }
    if (f < 0.0f) {
        return -1.0f;
    }
    return 0.0f;
}

// Makes the light of an item when it is lit.
void FUN_008d9750(WORLDINFO_s *world, GameObject_s *object) {
    LightStateIndy *light = &LIGHT(object)->light;
    if (FUN_0079a320(object, ITEM_LIGHT) == NULL || !LIGHT(object)->lit || light->effect != NULL) {
        return;
    }
    LightParamsIndy params;
    params.kind = 1;
    params.level = *(void **)((u8 *)WORLD + 0x4124);
    params.unk08 = 0.0f;
    params.unk0c = 0.0f;
    params.unk10 = 0.0f;
    light->effect = g_unk00ed6630.FUN_00a47e00(g_unk00ed7be8, 0, 4, 0, 0, 0, &params);
    if (light->effect != NULL) {
        light->unk2c = -1;
        light->effect->data->shape = 3;
        if (world != NULL && *(u8 **)((u8 *)world + 0x130) != NULL &&
            (*(u64 *)(*(u8 **)((u8 *)world + 0x130) + 0x68) & 0x4000000000000000) != 0) {
            light->effect->data->shape = 1;
            light->effect->data->unk78 = 0.0f;
        } else {
            light->effect->data->shape = 3;
        }
        if (light->effect->data->kind != 1) {
            light->effect->data->kind = 1;
            light->effect->data->changed = 2;
        }
        light->effect->data->unk78 = 0.0f;
        light->effect->SetName("Lumos");
    }
}

#define DOES(object, number) ((object)->animation != -1 && (object)->context == (number))

// Things during which the light goes out.
#define TOO_BUSY(object)                                                                                                                   \
    (DOES(object, g_unk00ec6ec4) || DOES(object, g_unk00ec6ec0) || DOES(object, g_unk00ec6f40) || DOES(object, g_unk00ec6fdc) ||           \
     DOES(object, g_unk00ec6f9c) || DOES(object, g_unk00ec6e68) || DOES(object, g_unk00ec6e64) || DOES(object, g_unk00960500) ||           \
     DOES(object, g_unk00ec6f88) || DOES(object, g_unk00ec6ff4))

#define DRAWS_GUN(object) ((object)->context != -1 && ((object)->context == g_unk00ec6e70 || (object)->context == g_unk00ec6e74))

// Lights a wand or a torch and puts it out again.
void FUN_008d9880(WORLDINFO_s *world, GameObject_s *object_) {
    if (g_unk00ec7008 == -1) {
        return;
    }
    ItemObjIndy *object = OBJ(object_);
    if (!FUN_007ad700(object->model, g_unk00ec7ee8)) {
        return;
    }
    i32 always = 0;
    i32 shooting = 0;
    ItemLinkIndy *link = FUN_0079a320(object_, ITEM_LIGHT);
    if (LIGHT(object)->character == id_FILCH) {
        always = 1;
    }
    i32 busy;
    i32 can = FUN_00799f00(object_, 1, 0, 0, 0, 0);
    if (link == NULL || ((*(u32 *)((u8 *)object->character_data->config + 0x218) & 0x10000000) != 0 && (object->flags4c & 0x100) == 0) ||
        TOO_BUSY(object) || DOES(object, g_unk00ec6f78) || DOES(object, g_unk00ec6f9c) ||
        ((object->flags4c & 0x100) != 0 && DRAWS_GUN(object) && object->context == g_unk00ec6e94 && object->animation != -1 &&
         (object->animation == g_unk00ec7b10 || object->animation == g_unk00ec7b14))) {
        busy = 1;
        if (DOES(object, g_unk00ec6f78)) {
            shooting = 1;
        }
    } else {
        busy = 0;
    }
    if (object->context == g_unk00ec7008) {
        if (AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) != NULL) {
            object->timer -= FRAMETIME;
            if (object->timer <= 0.0f) {
                FUN_007afbd0(&object->cursor, -1);
                LIGHT(object)->lit = 1;
                LIGHT(object)->fade = g_unk00ecf8d4;
                GameAudio_PlaySfx(0x105, &object->centre, 0, 0);
                NewRumble((nupad_s *)object->pad->rumble, 0.4f, 0);
            }
        }
    } else if (can && (object->flags1cf4 & 0x200) != 0 && (object->on_ground & 3) != 0 && g_unk0106017c != NULL &&
               g_unk0106017c(object_, g_unk00ec7a18) &&
               !((*(u32 *)((u8 *)object->character_data->config + 0x218) & 0x10000000) != 0 && (object->flags4c & 0x100) == 0) &&
               !TOO_BUSY(object) && LIGHT(object)->unk1d18 == 0 && !((object->flags4c & 0x100) == 0 && DRAWS_GUN(object)) &&
               !((object->flags4c & 0x100) == 0 && object->context != -1 && object->context == g_unk00ec6e94 && object->animation != -1 &&
                 (object->animation == g_unk00ec7b10 || object->animation == g_unk00ec7b14))) {
        if (link != NULL && (((u8 *)link)[0x1d] & 4) == 0) {
            ((u8 *)link)[0x1d] |= 4;
        }
        if ((u32)object->old_target <= 1 &&
            (((object->flags4c & 0x100) != 0 && (FUN_008d9310(object_) || FUN_008d92c0(object_))) ||
             ((object->flags4c & 0x100) == 0 && LIGHT(object)->role == 15) || always) &&
            (PlayerItems_GetAllCarriedItemFlags(object_) & ITEM_LIGHT) != 0) {
            ItemLinkIndy *item = FUN_0079a320(object_, ITEM_LIGHT);
            if (item == NULL) {
                if (!FUN_008d9310(object_) || (item = FUN_007a3500(object_, ITEM_LIGHT, 0, 2, 1)) == NULL) {
                    goto update;
                }
            }
            if (FUN_008d9310(object_) &&
                AnimPlaying((ANIMPACKET_s *)object->anim_packet, *(i16 *)((u8 *)item->item->type + 0xfe), 1, 0) == NULL) {
                if (!LIGHT(object)->lit) {
                    if (FUN_007ad700(object->model, g_unk00ec7eec) &&
                        AnimPlaying((ANIMPACKET_s *)object->anim_packet, g_unk00ec7ee8, 1, 0) == NULL &&
                        AnimPlaying((ANIMPACKET_s *)object->anim_packet, item->item->type->unk0fc, 1, 0) == NULL) {
                        FUN_007afbd0(&object->cursor, g_unk00ec7008);
                        object->animation = g_unk00ec7eec;
                        f32 time = FUN_007aef20(LIGHT(object)->character, object->animation, 0.0f, 0.0f, 1);
                        object->timer = time;
                        object->lock_timer = time;
                        LIGHT(object)->hold = g_unk00ecf8d8;
                    } else {
                        FUN_007afbd0(&object->cursor, -1);
                        LIGHT(object)->lit = 1;
                        LIGHT(object)->fade = g_unk00ecf8d4;
                        LIGHT(object)->hold = g_unk00ecf8d8;
                        GameAudio_PlaySfx(0x105, &object->centre, 0, 0);
                        NewRumble((nupad_s *)object->pad->rumble, 0.4f, 0);
                    }
                } else {
                    LIGHT(object)->lit = 0;
                }
            }
            goto update;
        }
    }
    if (LIGHT(object)->lit && !FUN_008d9310(object_)) {
        LIGHT(object)->hold -= FRAMETIME;
        if (LIGHT(object)->hold < 0.0f) {
            LIGHT(object)->hold = 0.0f;
        }
        if (shooting) {
            LIGHT(object)->lit = 0;
        }
    }
update:
    if (!LIGHT(object)->lit) {
        if (LIGHT(object)->fade > 0.0f) {
            if (LIGHT(object)->fade > g_unk00ecf8d4) {
                LIGHT(object)->fade = g_unk00ecf8d4;
            }
            LIGHT(object)->fade -= FRAMETIME;
            if (LIGHT(object)->fade <= 0.0f) {
                LIGHT(object)->fade = 0.0f;
                *(i16 *)((u8 *)object + 0xa0) = g_unk00ec7d10;
                FUN_007afbd0(&object->cursor, -1);
            }
        }
    }
    if (LIGHT(object)->lit && LIGHT(object)->hold > 0.0f && always) {
        LIGHT(object)->hold = 0.0f;
    }
    FUN_008d9750(world, object_);
}

struct LightListIndy {
    u8 pad00[0x20];

    LightListIndy();
    ~LightListIndy();
    void FUN_009fde90(u32 which);
    void FUN_009fdde0(u32 which);
};

struct LightFinderIndy {
    void FUN_00a58f00(LightListIndy *out, i32 unk, void *owner);
};

struct LightGizmoIndy {
    u8 pad00[0x4e];
    u16 active : 1;
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;

    void FUN_008d9210(i32 on);
};

// Shows or hides everything that belongs to it.
void LightGizmoIndy::FUN_008d9210(i32 on) {
    if (WORLD != NULL && *(LightFinderIndy ***)((u8 *)WORLD + 0x440) != NULL) {
        LightFinderIndy *finder = **(LightFinderIndy ***)((u8 *)WORLD + 0x440);
        if (finder != NULL) {
            LightListIndy list;
            finder->FUN_00a58f00(&list, 0, this);
            if (on) {
                list.FUN_009fde90(0x80000000);
            } else {
                list.FUN_009fdde0(0x80000000);
            }
        }
    }
    visible = on != 0;
}
