// from lb1 gameapi/area_unk.cpp

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <stdio.h>
#include "../batman/leveldata_unk.h"
#include "timer_unk.h"
struct nupad_s;

struct AreaCharInfoView {
    u8 pad000[0x13c];
    u32 flags13c; // 0x13c
    u8 pad140[0x236 - 0x140];
    i8 b236; // 0x236
};

struct AreaCharDataView {
    u8 pad00[4];
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 8];
    AreaCharInfoView *p24; // 0x24
};

struct AreaPadView {
    nupad_s *pad0;
};

struct AreaDeflectView {
    u8 pad00[0x14];
    u8 b14; // 0x14
};

struct GameObject_s { // size 0x1648
    u8 pad000[0x54];
    AreaCharDataView *p54; // 0x54
    u8 pad058[0x80 - 0x58];
    nuvec_s v80; // 0x80
    u8 pad08c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[4];
    u64 collide_mask; // 0x1e8
    u8 pad1f0[8];
    u32 flags1f8; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc
        u8 b1fc;
    };

    f32 f200; // 0x200
    u8 pad204[4];
    f32 f208; // 0x208
    u8 pad20c[0x24c - 0x20c];
    char b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 b257; // 0x257
    u8 pad258[0x9db - 0x258];
    i8 b9db; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    AreaPadView *p112c; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    AreaDeflectView *p1144; // 0x1144
    u8 pad1148[0x11cc - 0x1148];
    f32 f11cc; // 0x11cc
    u8 pad11d0[0x1321 - 0x11d0];
    u8 shield_hitpoints; // 0x1321
    u8 pad1322[0x140c - 0x1322];
    u32 flags140c; // 0x140c
    u32 flags1410; // 0x1410
    u8 pad1414[0x142c - 0x1414];
    u32 invulnerable_except; // 0x142c
    u8 pad1430[0x1534 - 0x1430];
    f32 f1534; // 0x1534
    u8 pad1538[0x154c - 0x1538];
    f32 flicker_time; // 0x154c
    u8 pad1550[0x15c7 - 0x1550];
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x1648 - 0x15c8];
};

struct EXPLOSION {
    union {
        struct {
            i32 field_0x00;
            i32 field_0x04;
        };

        u64 hit_mask; // collide_mask bits already hit
    };

    GameObject_s *object;
    nuvec_s position;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    i32 field_0x24;
    i32 field_0x28;
    u16 field_0x2c;
    u16 field_0x2e;
    u16 field_0x30;
    u8 field_0x32;
    u8 field_0x33;
    u8 field_0x34;
    u8 pad35[3];
};

extern EXPLOSION Explosion[8];
extern i32 i_explosion;
i32 ObjHitObj_Flags(GameObject_s *object);

#include <string.h>

// from saga-pc legoapi/explosions.cpp
void ResetExplosions(void) {
    memset(Explosion, 0, sizeof(Explosion));
    i_explosion = 0;
}

EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags, i32 b) {
    EXPLOSION *explosion = &Explosion[i_explosion];
    explosion->position = *position;
    explosion->field_0x18 = radius;
    explosion->field_0x1c = 0;
    explosion->field_0x20 = strength;
    explosion->object = object;
    explosion->field_0x00 = 0;
    explosion->field_0x04 = 0;
    explosion->field_0x2c = qrand();
    explosion->field_0x2e = effect;
    explosion->field_0x24 = flags;
    explosion->field_0x28 = ObjHitObj_Flags(object);
    explosion->field_0x34 = b;
    explosion->field_0x30 = 0;
    explosion->field_0x32 = 1;
    explosion->field_0x33 = 0xff;
    if (++i_explosion == 8) {
        i_explosion = 0;
    }
    return explosion;
}

i32 qrand(void);

extern f32 FRAMETIME;

void UpdateExplosion_Generic(EXPLOSION *explosion);

struct ExplOwner5f7710 {
    u8 pad00[0x4c - 0x0];
    u32 flags_1fc;
    u8 pad50[0x200 - 0x50];
};

// from lij1 gameapi/unk_005dae00.cpp
#include <xmmintrin.h>
struct nupad_s;
struct nupad_s;

struct Unklb1x_5f6_eb0Player {
    void *pad;
};

struct Unklb1x_5f6_eb0Inner {
    char pad0[0x112c]; // 0x0
    u8 pad112c[0x604];
    Unklb1x_5f6_eb0Player *player; // 0x1730
};

struct Unklb1x_5f6_eb0Obj {
    char pad0[8];                // 0x0
    Unklb1x_5f6_eb0Inner *inner; // 0x8
    u8 pad0c[0x18];
    u32 flags; // 0x24
};

void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
void FUN_0078ed80(f32 a, f32 b, i32 c, i32 d);
extern "C" void GameCam_HitJudder(void);

void FUN_009195d0(Unklb1x_5f6_eb0Obj *o) {
    if (o->flags & 0x40) {
        FUN_0078ed80(0.5f, 0.1f, 0, 0);
        GameCam_HitJudder();
    } else if (o->inner != 0) {
        NewBuzz((nupad_s *)o->inner->player->pad, 0.1f, 0);
    }
}

// from lij1 legogame/aiconditions_unk.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>

f32 FUN_009197d0(f32 a, f32 b) {
    return a < b ? a : b;
}

void UpdateExplosions(void) {
    i32 i;
    EXPLOSION *explosion = Explosion;
    f32 time;
    for (i = 0; i < 8; ++i, ++explosion) {
        if (explosion->field_0x1c < explosion->field_0x20) {
            time = FRAMETIME + explosion->field_0x1c;
            explosion->field_0x1c = time;
            if (explosion->field_0x1c >= explosion->field_0x20) {
                explosion->field_0x1c = explosion->field_0x20;
            } else {
                if (explosion->object != 0 && (((ExplOwner5f7710 *)explosion->object)->flags_1fc & 1) == 0) {
                    explosion->object = 0;
                }
                UpdateExplosion_Generic(explosion);
            }
        }
    }
}
