// from lb1 gameapi/playeritems_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
i32 g_unk00962144 = 1;

struct WORLDINFO_s;
struct GameObject_s;
extern f32 FRAMETIME;
extern f32 FRAMETIME;
i32 GameAudio_GetPlrSfxBits(void *object_ptr);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern i32 LEGOCONTEXT_WEAPONIN;
extern i32 LEGOCONTEXT_WEAPONOUT;
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

struct Unk0063a2f0Slot {
    char pad0[8];
    u64 flags;
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct nuvec_s;
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

i32 CurrentAnim(ANIMPACKET_s *packet);

struct GameObject_s;
struct nuvec_s;
void SetWeaponOut(GameObject_s *object);

i32 CurrentAnim(ANIMPACKET_s *packet);

i32 GameAudio_GetPlrSfxBits(void *object_ptr);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern i32 WeaponInOut_NoAIJediSfx;
void FastWeaponOut(GameObject_s *object, i32 force_sound);

extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
extern "C" float NuAnimEndFrame(void *animation_data);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

void SlowWeaponOut(GameObject_s *object) {
    i32 action;
    f32 end;
    f32 start;
    f32 finish;
    if (g_unk00962144 == 0) {
        if (LEGOCONTEXT_WEAPONOUT != -1 && Fighting_WeaponOutActionFn != NULL) {
            action = Fighting_WeaponOutActionFn(object);
            if (action != -1 && ((void **)object->p50->p0c)[action] != NULL) {
                end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
                start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
                if (start < 1.0f) {
                    start = 1.0f;
                }
                if (start >= 1.0f && start < end) {
                    finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
                    if (finish > end) {
                        finish = end;
                    }
                    if (finish > start) {
                        object->b9db = (i8)LEGOCONTEXT_WEAPONOUT;
                        object->s9d0 = (i16)action;
                        object->f98c = AnimDuration(object->character_id, (i16)action, 0.0f, 0.0f, 1);
                        object->weapon_scale = 0.0f;
                        return;
                    }
                }
            }
        }
        FastWeaponOut(object, 1);
    }
}

void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 animation);

void WeaponOutCode(GameObject_s *object) {
    f32 start;
    f32 end;
    f32 *time;
    if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONOUT == -1 || object->b9db != LEGOCONTEXT_WEAPONOUT) {
        return;
    }
    if (object->p112c->f28 > 0.0f && (*((u8 *)object->p54->p24 + 0x213) & 1) == 0) {
        if (object->weapon_scale == 0.0f && object->weapon_scale_state != 1) {
            FastWeaponOut(object, 0);
        }
        object->b9db = -1;
        return;
    }
    if ((((u8 *)object)[0x1fbd] && *(i16 *)((u8 *)object + 0x1fc0) != object->s9d0) ||
        (!((u8 *)object)[0x1fbd] && *(i16 *)((u8 *)object + 0x1fc2) != object->s9d0)) {
        object->weapon_scale = 0.0f;
        return;
    }
    start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
    object->f98c -= FRAMETIME;
    if (object->f98c <= 0.0f) {
        object->b9db = -1;
        if (object->weapon_scale != 0.0f) {
            return;
        }
    } else {
        if (object->weapon_scale != 0.0f || object->weapon_scale_state == 1 || object->requested_anim != object->s9d0) {
            return;
        }
        time = ((u8 *)object)[0x1fbd] ? (f32 *)((u8 *)object + 0x1c) : (f32 *)((u8 *)object + 8);
        if (!(*time >= start)) {
            return;
        }
    }
    end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
    object->weapon_scale_state = 1;
    object->weapon_scale_rate = 1.0f / AnimDuration(object->character_id, object->s9d0, start, end, 0);
    if ((object->p54->model_flags & 8) != 0) {
        if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x57, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else {
        GameAudio_PlaySfx(0x5e, &object->v80, 0, 1);
    }
    ResetCharacterIdle(object, 1, object->s162c);
}

void KeepWeaponOut(GameObject_s *object) {
    if (g_unk00962144 == 0) {
        object->weapon_scale = 1.0f;
        object->flags130c |= 0x200000;
        object->weapon_scale_state = 0;
        object->flags140c |= 0x400;
    }
}

void FUN_007afbd0(void *context, i32 value);
extern i32 g_unk00ec6e70;
extern i32 g_unk00ec6e74;

void SetWeaponIn(GameObject_s *object) {
    if (g_unk00962144 == 0) {
        i16 context = *(i16 *)((u8 *)object + 0x854);
        if (context != -1 && (context == g_unk00ec6e70 || context == g_unk00ec6e74)) {
            FUN_007afbd0((u8 *)object + 0x7c4, -1);
        }
        object->flags130c &= ~0x200000;
        object->weapon_scale = 0.0f;
        object->weapon_scale_state = 0;
    }
}

void FastWeaponIn(GameObject_s *object, i32 force_sound);

extern i32 g_unk00960480;
extern f32 FRAMETIME;

struct Unk0063a2f0Def {
    u8 pad00[0x204 - 0x0];
    u32 flags;
};

struct Unk0063a2f0Inner {
    u8 pad00[0x2c - 0x0];
    Unk0063a2f0Def *def;
};

struct Unk0063a2f0Obj {
    u8 pad00[0x854 - 0x0];
    i16 b9db;
    u8 pad856[0x858 - 0x856];
    u8 b9df;
    u8 pad859[0x1fd0 - 0x859];
    Unk0063a2f0Inner *inner;
};

extern i32 g_unk009604a8;
i32 GameAudio_GetPlrSfxBits(void *object_ptr);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk63a200Fl {
    char pad0[0xc];
    i32 *flags;
};

struct Unk63a200Obj {
    char pad0[0x50];
    Unk63a200Fl *p50;
    char pad54[0x9d0 - 0x54];
    i16 s9d0;
    char pad9d2[0x12fc - 0x9d2];
    i16 s12fc;
};

struct Obj008c9f20 {
    u8 pad00[0x17fc - 0x0];
    f32 f11d8;
    f32 f11dc;
    u8 pad1804[0x1a3c - 0x1804];
    u32 f130c;
    u8 pad1a40[0x1a51 - 0x1a40];
    u8 f131d;
};

extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);

void SlowWeaponIn(GameObject_s *object) {
    i32 action;
    f32 end;
    f32 start;
    f32 finish;
    if (g_unk00962144 == 0) {
        if (LEGOCONTEXT_WEAPONIN != -1) {
            action = -1;
            if (Fighting_WeaponInActionFn != NULL) {
                action = Fighting_WeaponInActionFn(object);
            }
            if (((void **)object->p50->p0c)[action] != NULL) {
                end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
                start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
                if (start < 1.0f) {
                    start = 1.0f;
                }
                if (start >= 1.0f && start < end) {
                    finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
                    if (finish > end) {
                        finish = end;
                    }
                    if (finish > start) {
                        object->b9db = (i8)LEGOCONTEXT_WEAPONIN;
                        object->s9d0 = (i16)action;
                        object->f98c = AnimDuration(object->character_id, (i16)action, 0.0f, 0.0f, 1);
                        object->weapon_scale = 1.0f;
                        return;
                    }
                }
            }
        }
        FastWeaponIn(object, 1);
    }
}

void WeaponInCode(GameObject_s *object) {
    f32 start;
    f32 left;
    f32 *time;
    if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONIN == -1 || object->b9db != LEGOCONTEXT_WEAPONIN) {
        return;
    }
    if (object->p112c->f28 > 0.0f && (*((u8 *)object->p54->p24 + 0x213) & 1) == 0) {
        if (object->weapon_scale == 1.0f && object->weapon_scale_state != 2) {
            FastWeaponIn(object, 0);
        }
        object->b9db = -1;
        return;
    }
    if ((((u8 *)object)[0x1fbd] && *(i16 *)((u8 *)object + 0x1fc0) != object->s9d0) ||
        (!((u8 *)object)[0x1fbd] && *(i16 *)((u8 *)object + 0x1fc2) != object->s9d0)) {
        object->weapon_scale = 1.0f;
        return;
    }
    start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
    left = object->f98c - FRAMETIME;
    object->f98c = left;
    if (left <= 0.0f) {
        object->b9db = -1;
        if (object->weapon_scale != 1.0f) {
            return;
        }
    } else {
        if (object->weapon_scale != 1.0f || object->weapon_scale_state == 2 || object->requested_anim != object->s9d0) {
            return;
        }
        time = ((u8 *)object)[0x1fbd] ? (f32 *)((u8 *)object + 0x1fb8) : (f32 *)((u8 *)object + 0x1fac);
        if (!(*time >= start)) {
            return;
        }
    }
    f32 end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
    object->weapon_scale_state = 2;
    object->weapon_scale_rate = 1.0f / AnimDuration(object->character_id, object->s9d0, start, end, 0);
    if ((object->p54->model_flags & 0x1fac) != 0) {
        if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x56, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else {
        GameAudio_PlaySfx(0x5d, &object->v80, 0, 1);
    }
    ResetCharacterIdle(object, 1, object->s162c);
}

void FUN_008c9de0(GameObject_s *object) {
    if (g_unk00962144 != 0) {
        return;
    }
    object->flags130c &= ~0x200000;
    object->weapon_scale = 0.0f;
    object->flags140c &= ~0x400;
    object->weapon_scale_state = 0;
}

void FUN_008c9e20(GameObject_s *object) {
    if (g_unk00962144 != 0) {
        return;
    }
    char context = object->b9db;
    if (context != -1 && (context == LEGOCONTEXT_WEAPONOUT || context == LEGOCONTEXT_WEAPONIN)) {
        return;
    }
    i32 anim = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
    if (anim == -1) {
        return;
    }
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[anim] == 0) {
        return;
    }
    u32 f = ((Unk_GameObject50_08_204 **)object->p50->p08)[anim]->flags4;
    if (f & 0x100000) {
        if (!(object->weapon_scale > 0.0f)) {
            return;
        }
        if (*((u8 *)object + 0x1fbc) & 4) {
            if (*((u8 *)object + 0x39) != 0) {
                FastWeaponIn(object, 0);
                return;
            }
        } else if (object->weapon_scale_state == 2) {
            return;
        }
        SetWeaponIn(object);
    } else if (f & 0x200000) {
        if (!(object->weapon_scale < 1.0f)) {
            return;
        }
        if (*((u8 *)object + 0x1fbc) & 4) {
            if (*((u8 *)object + 0x39) != 0) {
                FastWeaponOut(object, 0);
                return;
            }
        } else if (object->weapon_scale_state == 1) {
            return;
        }
        SetWeaponOut(object);
    }
}

void FUN_008c9f20(Obj008c9f20 *o) {
    if (g_unk00962144 != 0) {
        return;
    }
    switch (o->f131d) {
        case 1:
            o->f11d8 = SeekLinearF(o->f11d8, 1.0f, o->f11dc * FRAMETIME);
            if (o->f11d8 >= 1.0f) {
                o->f130c |= 0x200000;
                o->f131d = 0;
            }
            break;
        case 2:
            o->f11d8 = SeekLinearF(o->f11d8, 0.0f, o->f11dc * FRAMETIME);
            if (o->f11d8 <= 0.0f) {
                o->f130c &= ~0x200000;
                o->f131d = 0;
            }
            break;
    }
}

i32 NewBlockAction(Unk63a200Obj *obj);

i32 FUN_008ca280(Unk0063a2f0Obj *obj) {
    i32 id = obj->b9db;
    if ((((Unk0063a2f0Slot *)CInfo)[id].flags & 0x10000) != 0) {
        return 1;
    }
    if (g_unk0096049c != -1 && id == g_unk0096049c && obj->b9df == 3) {
        return 1;
    }
    if ((obj->inner->def->flags & 0x8000) && g_unk009604a8 != 0 && id == g_unk009604a8) {
        return 1;
    }
    return 0;
}

extern i32 g_unk0096049c;
struct nuvec_s;
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);

extern i32 (*g_unk00ace090)(char *);

// from saga-pc legoapi/fighting.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <stdio.h>
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#define APIOBJECT_CONTEXT_EVENT_DONE 0x40
#define SABRE_PUSH 0x1
#define SABRE_DAMAGE 0x4
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf8];

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x0f8
            i8 context_variant_bits; // 0x0f9
            u8 jump_flags;           // 0x0fa
            u8 unknown_7bf[0x1];     // 0x0fb
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x0f8:0
            u32 r2q5_zapped : 1;          // 0x0f8:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x0f8:9
            u32 teleport_reverse : 1;     // 0x0f8:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x0f8:11
            u32 context_invulnerable : 1; // 0x0f8:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x0f8:18
        };
    }; // 0x0f8

    u8 padfc[0x674];
    u8 sabre_flags;  // 0x770
    u8 sabre_damage; // 0x771
    u8 pad772[0x16];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x1fc];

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

    u8 pad200[0x564];
    PLAYERPACKET player; // 0x764
    u8 padeec[0x28c];
} GAMEOBJECT;

void FUN_008ca2f0(struct Unk0063a5a0View *, unsigned char);
extern "C" void BlockSfx(struct gameobject_s *);
int Player_HasDoubleWeaponDamage(struct GameObject_s *);
typedef i32 (*Player_HasDoubleWeaponDamage_fn)(GAMEOBJECT *);
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
void BlockSfx(GAMEOBJECT *object);

void FUN_008ca2f0(struct Unk0063a5a0View *object_, unsigned char damage_) {
    GAMEOBJECT *object = (GAMEOBJECT *)object_;
    i32 damage = (i32)damage_;
    object->player.context_variant_flags |= APIOBJECT_CONTEXT_EVENT_DONE;
    object->player.sabre_flags |= SABRE_PUSH | SABRE_DAMAGE;
    object->player.sabre_damage = (u8)damage;
    if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
        ((Player_HasDoubleWeaponDamage_fn)Player_HasDoubleWeaponDamage)(object)) {
        object->player.sabre_damage = (u8)(object->player.sabre_damage + object->player.sabre_damage);
    }
    BlockSfx(object);
}

void FUN_008ca350(char *obj) {
    if (g_unk00ace090 != NULL) {
        if (g_unk00ace090(obj) == 2) {
            *(f32 *)(obj + 0x18c4) = 0.0f;
            *(i16 *)(obj + 0x854) = 0xff;
        } else if (g_unk00960480 != -1 && NewBlockAction((Unk63a200Obj *)obj) != 0) {
            u8 c = (u8)g_unk00960480;
            *(f32 *)(obj + 0x804) = 0.3f;
            *(i16 *)(obj + 0x854) = c;
            FUN_005a0300(0, obj, NULL, 1);
        } else {
            *(i16 *)(obj + 0x854) = 0xff;
        }
    }
}
