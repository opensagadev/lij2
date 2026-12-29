// from lb1 gameapi/unk_00656750.cpp

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
i32 g_unk00ed1520 = 1;

struct Obj00916960 {
    char pad0[1];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 2;
    char pad2[0x3d0 - 2];
    f32 f3d0;
    f32 f3d4;

    void Set(i32 unused, i32 randomise, i32 flag);
};

struct ParticleView {
    u8 b0;
    u8 flags;
    char pad2[0x3c6];
    f32 f3c8;
    char pad3cc[4];
    f32 f3d0;
    f32 f3d4;
    f32 f3d8;
    void Init(i32 flag, i32 bit);
    void Update();
    void SetFlag10(i32 on);
};

struct Pick00916840 {
    char pad0[2];
    char n;
    char pad3[5];
    char slots[1][12];
    char *Pick();
};

char *Pick00916840::Pick() {
    if (n == 0) {
        return 0;
    }
    return slots[(int)(NuRandFloat() * n)];
}

void ParticleView::Init(i32 flag, i32 bit) {
    g_unk00ed1520 = 1;
    u8 r = (u8)(NuRandFloat() * -3.0);
    flags |= 1;
    b0 = (u8)(3 - r);
    if (flag != 0) {
        f32 v = (f32)(NuRandFloat() + 1.5);
        flags |= 8;
        f3d0 = v;
        f3d4 = v;
    }
    flags = (flags & 0xdb) | ((bit & 1) << 5);
}

void Obj00916960::Set(i32 unused, i32 randomise, i32 flag) {
    f0 = 1;
    g_unk00ed1520 = 1;
    if (randomise) {
        f32 r = (f32)(NuRandFloat() + 3.5);
        f3 = 1;
        f3d0 = r;
        f3d4 = r;
    }
    f2 = 0;
    f5 = flag;
}

extern f32 FRAMETIME;

void ParticleView::Update() {
    if ((flags & 0x10) && b0 == 0) {
        if (f3c8 <= 0.0f && f3d0 <= 0.0f) {
            if (f3d8 <= 0.0f) {
                f3d8 = (f32)(NuRandFloat() * 10.0 + 5.0);
            } else {
                f32 t = f3d8 - FRAMETIME;
                f3d8 = t;
                if (t <= 0.0f) {
                    Init(0, 0);
                }
            }
        }
    }
}

struct Special00916760 {
    u32 v[3];
};

struct World00916760 {
    u8 pad00[0x184 - 0x0];
    void *scn140;
};

int NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *out, char *name, i32 unused);

extern "C" void NuSpecialSetVisibility(Special00916760 *special, int visible, i32 unk);

struct SpecialList00916760 {
    char pad0[2];
    char count;
    char pad1[5];
    Special00916760 specials[16];

    void AddHidden(World00916760 *world, char *name);
};

int NuSpecialExistsFn(struct nuhspecial_s *sp);

struct List009166e0 {
    char pad1;
    u8 flags0 : 2;
    u8 pad0 : 6;
    char count2;
    char count3;
    char pad4[4];
    Special00916760 a[16];

    struct {
        u8 b0;
        char pad1[7];
        Special00916760 sp;
        char pad14[4];
    } b[16];

    char pad[0x3d0 - 0xc8 - 0x18 * 16];
    f32 f3d0;
    void Reset();
};

struct Colour006567d0 {
    f32 r, g, b;
};

struct NUMTL_P;

struct NUMTL_P {
    char pad0[0x40];
    u32 flags;
    char pad1[0x54 - 0x44];
    Colour006567d0 col;
    char pad2[0x70 - 0x60];
    f32 f70;
};

struct Entry009167e0 {
    void *id;
    Special00916760 sp;
    u32 pad[2];
};

// WORLDINFO +0x53b4
struct LightningManager {
    char b0;
    u8 flags1;
    char b2;
    char count; // 0x03
    u32 d4;
    char pad8[0xc0];
    u32 c8;
    Entry009167e0 e[32]; // 0xcc
    u32 pad3cc;
    f32 f3d0;
    char pad3d4[8];
    NUMTL_P *m3dc;
    NUMTL_P *m3e0;

    void Init();
    int Add(void *id, Special00916760 *sp);
    int AddId(void *id);
};

void List009166e0::Reset() {
    i32 i;
    flags0 = 0;
    f3d0 = 0.0f;
    pad1 = 0;
    for (i = 0; i < count2; i++) {
        NuSpecialSetVisibility(&a[i], 0, 0);
    }
    for (i = 0; i < count3; i++) {
        b[i].b0 = 0;
        if (NuSpecialExistsFn((struct nuhspecial_s *)&b[i].sp)) {
            NuSpecialSetVisibility(&b[i].sp, 0, 0);
        }
    }
}

void SpecialList00916760::AddHidden(World00916760 *world, char *name) {
    if (count < 16) {
        NuSpecialFind((struct nugscn_s *)world->scn140, (struct nuhspecial_s *)&specials[count], name, 0);
        NuSpecialSetVisibility(&specials[count], 0, 0);
        count++;
    }
}

typedef struct WORLDINFO_s WORLDINFO;

struct WORLDINFO_s {
    char pad0[0x53b4];
    SpecialList00916760 *hidden;
};

int LightningManager::AddId(void *id) {
    if (count >= 32) {
        return 0;
    }
    e[count].id = id;
    count += 1;
    return 1;
}

int LightningManager::Add(void *id, Special00916760 *sp) {
    if (count >= 32) {
        return 0;
    }
    e[count].id = id;
    e[count].sp = *sp;
    NuSpecialSetVisibility(sp, 0, 0);
    count += 1;
    return 1;
}

struct Pick00656a70 {
    char pad0[2];
    char n;
    char pad3[5];
    char slots[1][12];
    char *Pick();
};

struct Obj00656ab0Arg {
    u8 b0;
    char pad1[7];
    Special00916760 sp;
};

struct Obj00916880 {
    char pad0[4];
    Special00916760 *special;
    char pad8[0x3c8 - 8];
    f32 f3c8;
    f32 f3cc;

    void Start(Obj00656ab0Arg *arg);
};

extern f32 g_unk00d14bd8;

void Obj00916880::Start(Obj00656ab0Arg *arg) {
    if (NuSpecialExistsFn((struct nuhspecial_s *)&arg->sp)) {
        special = &arg->sp;
    }
    NuSpecialSetVisibility(special, 1, 0);
    arg->b0 = 1;
    f3c8 = 0.1f;
    f3cc = g_unk00d14bd8;
}

struct Obj00916ef0 {
    u8 b0;
    u8 flags;
    char pad2;
    char count;
    Special00916760 *cur;
    char pad8[0xc8 - 8];

    struct {
        u8 on;
        char pad1[3];
        i32 value;
        Special00916760 sp;
        char pad14[4];
    } e[16];

    char pad248[0x3c8 - 0xc8 - 0x18 * 16];
    f32 f3c8;
    f32 f3cc;
    f32 f3d0;
    f32 f3d4;
    u32 pad3d8;
    void *f3dc;
    void *f3e0;
    i32 Unk_009169c0();
    void Trigger();
    void Unk_00916fb0();
    void Unk_00656f60();
};

i32 Obj00916ef0::Unk_009169c0() {
    if (!b0 && f3c8 <= 0.0f && f3d0 <= 0.0f) {
        return 1;
    }
    return 0;
}

void ParticleView::SetFlag10(i32 on) {
    if (on) {
        flags |= 0x10;
    } else {
        flags &= 0xef;
    }
}

struct World00656ce0Inner {
    char pad0[4];
    char *p4;
};

struct World00656ce0List {
    World00656ce0Inner **items;
    i32 count;
};

struct World00916ef0 {
    u8 pad00[0x338 - 0x0];
    World00656ce0List *list;
    u8 pad33c[0x2af4 - 0x33c];
};

struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);

extern struct WORLDINFO_s *WORLD;
extern f32 g_unk00d14bd8;

void Obj00916ef0::Trigger() {
    World00656ce0List *list = *(World00656ce0List **)((u8 *)WORLD + 0x338);
    if (list != 0) {
        i32 n = list->count;
        i32 i = 0;
        if (n > 0) {
            World00656ce0Inner **pp = list->items;
            World00656ce0Inner *w;
            do {
                w = *pp;
                if (w->p4 != 0 && (w->p4[0x88] & 2)) {
                    break;
                }
                i++;
                pp++;
            } while (i < n);
            for (i32 j = 0; j < count; j++) {
                if (e[j].on == 0 && *(f32 *)(w->p4 + 0x90) >= (f32)e[j].value) {
                    if (NuSpecialExistsFn((struct nuhspecial_s *)&e[j].sp)) {
                        cur = &e[j].sp;
                    }
                    NuSpecialSetVisibility(cur, 1, 0);
                    e[j].on = 1;
                    f3c8 = 0.1f;
                    f3cc = g_unk00d14bd8;
                }
            }
        }
    }
}

// Per-frame update of the overlay: runs the particle/trigger updates, then
// steps the fade timers (f3c8 fade-in, f3d0 hold) and the pick visibility.
void Obj00916ef0::Unk_00916fb0() {
    ((ParticleView *)this)->Update();
    Trigger();
    if (g_unk00ed1520 == 0) {
        ((ParticleView *)this)->Init(1, 1);
    }
    if ((flags & 2) && f3c8 <= 0.0f) {
        f32 r = (f32)(NuRandFloat() + 2.0);
        flags = (flags & 0xfd) | 4;
        f3d0 = r;
        f3d4 = r;
    }
    if (b0 != 0 && f3c8 <= 0.0f && f3d0 <= 0.0f) {
        if (cur != 0) {
            NuSpecialSetVisibility(cur, 0, 0);
            cur = 0;
        }
        if (!(flags & 1)) {
            f32 v = (f32)(NuRandFloat() / 2.5);
            flags &= 0xf7;
            f3d0 = v;
            f3d4 = v;
        } else {
            flags &= 0xfa;
        }
        f3c8 = 0.1f;
        NuRandFloat();
        b0--;
        f3cc = f3c8;
        if (b0 == 0 && (flags & 0x20)) {
            flags |= 2;
        }
        return;
    }
    if (f3d0 > 0.0f) {
        f3d0 = f3d0 - FRAMETIME;
        return;
    }
    if (f3c8 > 0.0f) {
        if (f3c8 == f3cc) {
            cur = (Special00916760 *)((Pick00656a70 *)this)->Pick();
            if (cur != 0) {
                NuSpecialSetVisibility(cur, 1, 0);
            }
        }
        f3c8 = f3c8 - FRAMETIME;
        return;
    }
    if (cur != 0) {
        NuSpecialSetVisibility(cur, 0, 0);
        cur = 0;
    }
}
