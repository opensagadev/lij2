// from lb1 batman/unk_004b5e80.cpp

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
f32 Unk941534 = 0.03f;

f32 Unk941538 = 0.2f;

f32 Unk94153c = 0.01f;

f32 Unk941540 = 0.1f;

i32 g_unk009caf2c = 0; // another lightning_type

struct Unk4b5eb0View {
    u8 pad00[0x214 - 0x0];
    u32 flags;
};

struct GAMECHARACTERDATA_s;

u32 GetUnk4b5eb0Flag(GAMECHARACTERDATA_s *p_) {
    Unk4b5eb0View *p = (Unk4b5eb0View *)p_;
    if (p != 0) {
        return (p->flags >> 26) & 1;
    }
    return 0;
}

struct Unk4b5ed0Slot {
    nuvec_s pos;
    char pad[0x40 - 12];
};

struct Unk4b5ed0Data {
    u8 pad00[0x318 - 0x0];
    i8 slot214;
};

struct Unk4b5ed0Mid {
    u8 pad00[0x2c - 0x0];
    Unk4b5ed0Data *data;
};

struct Unk4b5ed0Obj {
    u8 pad00[0xa44 - 0x0];
    Unk4b5ed0Slot slots[1];
    u8 pada84[0x1fd0 - 0xa84];
    Unk4b5ed0Mid *mid;
    u8 pad1fd4[0x20e4 - 0x1fd4];
    nuvec_s pos190;
};

void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out) {
    i8 s = obj->mid->data->slot214;
    if (s != -1) {
        *out = obj->slots[s].pos;
    } else {
        *out = obj->pos190;
    }
}

struct Unk4b5f50Inner {
    char pad0[0x8fc];
    i32 effect;
};

struct Unk4b5f50Mid {
    char pad0[8];
    Unk4b5f50Inner *inner;
};

struct Unk4b5f50World {
    char pad0[0x138];
    Unk4b5f50Mid *mid;
};

struct Unk4b5f50Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x1298 - 0x8c];
    i32 light;
};

extern "C++" i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C++" i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
extern "C++" i32 rtlDynamicSetColours(i32 id, nuvec_s *colour, nuvec_s *secondary);

extern "C++" i32 rtlDynamicSetPos(i32 id, nuvec_s *position);
i32 qrand(void);

extern void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count, f32 time, i16 a, i16 b, numtx_s *c);

void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos, nuvec_s *dir, i32 col, f32 endw, f32 len);

extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);

extern f32 FRAMETIME;
struct WORLDINFO_s;

// Force-lightning bolt between two points: dynamic light, laser, debris at
// each end.
void FUN_008da1c0(WORLDINFO_s *world, struct Zap4e0Obj *obj_, nuvec_s *a, nuvec_s *b, f32 prob) {
    Unk4b5f50Obj *obj = (Unk4b5f50Obj *)obj_;
    nuvec_s delta;
    nuvec_s colour;
    nuvec_s position;
    nuvec_s ray;
    nuvec_s hit;
    f32 radius;
    rtlDynamicEnable(obj->light, 1);
    radius = NuVecDist(b, a, &delta) * 0.5;
    rtlDynamicSetRadii(obj->light, radius, radius + 0.5);
    colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
    colour.z = colour.x = 0.0f;
    rtlDynamicSetColours(obj->light, &colour, 0);
    position.x = delta.x * 0.5 + obj->pos.x;
    position.y = delta.y * 0.5 + obj->pos.y;
    position.z = 0.5 * delta.z + obj->pos.z;
    rtlDynamicSetPos(obj->light, &position);
    if (prob == 0.0f || prob < 2.5f) {
        NuLgtLaser(g_unk009caf2c, Unk941534, Unk941538, Unk94153c, a, &delta, 0xff00f000, Unk941540, radius);
    } else if ((f64)qrand() > (prob - 2.5) / 2.5 * 52428.8f) {
        NuLgtLaser(g_unk009caf2c, Unk941534, Unk941538, Unk94153c, a, &delta, 0xff00f000, Unk941540, radius);
    }
    ray = delta;
    if (NewRayCastScaleYMask(a, &ray, 0.0f, 1.0f, 0, 0)) {
        NuVecAdd(&hit, a, &ray);
        AddVariableShotDebrisEffectTimed1(((Unk4b5f50World *)world)->mid->inner->effect, &hit, 60, FRAMETIME, 0, 0, 0);
    }
    NuVecNeg(&ray, &delta);
    if (NewRayCastScaleYMask(b, &ray, 0.0f, 1.0f, 0, 0xffff)) {
        NuVecAdd(&hit, b, &ray);
        AddVariableShotDebrisEffectTimed1(((Unk4b5f50World *)world)->mid->inner->effect, &hit, 60, FRAMETIME, 0, 0, 0);
    }
}

void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out);

struct WORLDINFO_s;
