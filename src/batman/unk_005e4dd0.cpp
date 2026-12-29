// from lb1 batman/unk_005e4dd0.cpp

#include "../gameapi/anim_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/headtarget.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct Unk005e7ab0Entry {
    short a;
    unsigned short b;
};

Unk005e7ab0Entry *g_unk01059d0c = 0;

int g_unk01059d10 = 0;

i32 PickRandomExcluding_007f0c70(i16 *list, i32 count, i32 exclude) {
    i32 v;
    if (list == 0 || count < 1) {
        return -1;
    }
    if (count == 1) {
        return list[0];
    }
    do {
        v = list[qrand() / (0xffff / count + 1)];
    } while (exclude != -1 && v == exclude);
    return v;
}

struct Unk5e7980Fpar {
    char pad0[0x910];
    char *word;
};

struct nufpar_s *NuFParCreate(char *filename);
int NuFParGetLine(struct nufpar_s *parser);

int NuFParGetWord(struct nufpar_s *parser);

void NuFParDestroy(struct nufpar_s *p_);

extern i32 ActionFromName(const char *name);

void Unk_LoadActionIndex(char *filename, char **arena) {
    *arena = (char *)(((u32)*arena + 3) & ~3);
    g_unk01059d0c = (Unk005e7ab0Entry *)*arena;
    g_unk01059d10 = 0;
    if (filename) {
        Unk5e7980Fpar *parser = (Unk5e7980Fpar *)NuFParCreate(filename);
        if (parser) {
            while (NuFParGetLine((struct nufpar_s *)parser)) {
                if (NuFParGetWord((struct nufpar_s *)parser) && NuStrICmp(parser->word, "index") == 0 &&
                    NuFParGetWord((struct nufpar_s *)parser)) {
                    int index = NuAToI(parser->word);
                    if (index > 0) {
                        g_unk01059d0c[g_unk01059d10].b = (u16)index;
                        if (NuFParGetWord((struct nufpar_s *)parser)) {
                            int action = ActionFromName(parser->word);
                            g_unk01059d0c[g_unk01059d10].a = action;
                            if ((short)action != -1) {
                                g_unk01059d10++;
                            }
                        }
                    }
                }
            }
            NuFParDestroy((struct nufpar_s *)parser);
            if (g_unk01059d10 > 0) {
                *arena = (char *)(g_unk01059d0c + g_unk01059d10);
                return;
            }
            g_unk01059d0c = 0;
        }
    }
}

int FUN_007f0e70(int key) {
    int i;
    if (g_unk01059d0c) {
        for (i = 0; i < g_unk01059d10; i++) {
            if (g_unk01059d0c[i].b == key) {
                return g_unk01059d0c[i].a;
            }
        }
    }
    return -1;
}

struct GameObject_s;

struct HeadAnimCfg {
    u32 pad0;
    u32 flags; // 0x04
    u32 pad8[7];
    u8 event[4]; // 0x24
};

struct HeadModel {
    u32 pad0[2];
    HeadAnimCfg **configs; // 0x08
    void **anims;          // 0x0c
};

struct HeadGameChar {
    u32 pad0[0x39];
    f32 head_yaw_limit;   // 0xe4
    f32 head_pitch_limit; // 0xe8
    f32 head_turn_rate;   // 0xec
    f32 lean_max;         // 0xf0
    f32 lean_min;         // 0xf4
    u32 padf8[20];
    u32 flags148; // 0x148
    u32 pad14c[50];
    i8 head_locator; // 0x214
    i8 pad215[8];
    i8 head_joint;    // 0x21d
    i8 cloak_joint;   // 0x21e
    i8 cloak_joint_2; // 0x21f
};

struct HeadCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad8[7];
    HeadGameChar *gc; // 0x24
};

struct HeadJoint {
    f32 rx, ry, rz;
    u32 pad0c[6];
    i16 rot_max[3]; // 0x24
    i16 rot_min[3]; // 0x2a
    u8 joint;       // 0x30
    u8 flags;       // 0x31
    u16 pad32;
};

struct HeadObj {
    u32 pad0[2];
    f32 time_a; // 0x08
    f32 time_b; // 0x0c
    u32 pad10[10];
    u8 pflags;     // 0x38
    u8 blending;   // 0x39
    i16 blend_src; // 0x3a
    i16 blend_tgt; // 0x3c
    i16 anim;      // 0x3e
    u32 pad40[4];
    HeadModel *model;    // 0x50
    HeadCharData *cdata; // 0x54
    u32 pad58[0x260];
    u8 pad9d8[3];
    i8 context; // 0x9db
    u32 pad9dc[0x6f];
    numtx_s loc[32]; // 0xb98
    u32 pad1398[30];
    u32 flags1410; // 0x1410
    u32 pad1414[23];
    HeadJoint ovr[3]; // 0x1470
    nuvec_s *target;  // 0x150c
    nuvec_s pos;      // 0x1510
    f32 f151c;
    f32 f1520;
    u32 pad1524[27];
    i8 pad1590;
    i8 prio; // 0x1591
    u8 pad1592[0x15c5 - 0x1592];
    u8 count; // 0x15c5
};

void SetHeadTarget(HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5, f32 a6) {
    if (target != 0) {
        if (o->target == 0 || (target != o->target && prio >= o->prio)) {
            i32 q = qrand();
            o->target = target;
            o->prio = prio;
            f32 r = (f32)((f64)q * (f64)(1.0f / 65535.0f));
            f32 v = (1.0f - r) * a5 + r * a6;
            o->f151c = v + a4;
            o->f1520 = v;
        }
        o->pos = *o->target;
    } else {
        o->f151c = 0.0f;
        o->target = 0;
        o->f1520 = 0.0f;
        o->prio = 0;
    }
}

struct Unk5e6220Inner {
    u8 pad00[0x2c - 0x0];
    char *p24;
};

struct Unk5e6220B {
    u8 pad00[0x1fd0 - 0x0];
    Unk5e6220Inner *p54;
};

void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 priority, f32, f32, f32) {
    HeadObj *a = (HeadObj *)object;
    Unk5e6220B *b = (Unk5e6220B *)target;
    if (a != 0 && b != 0 && b->p54 != 0) {
        i32 idx = (i8)b->p54->p24[0x318];
        if (idx != -1) {
            SetHeadTarget(a, (nuvec_s *)((char *)b + idx * 64 + 0xa44), 4, 1.0f, 0.0f, 0.0f);
        } else {
            SetHeadTarget(a, (nuvec_s *)((char *)b + 0x1ff0), 4, 1.0f, 0.0f, 0.0f);
        }
    }
}

struct Unk5e7900Obj {
    u8 pad00[0x848 - 0x0];
    i16 anim;
    u8 pad84a[0x1fa8 - 0x84a];
    char packet[0x1fcc - 0x1fa8];
    void *model; // 0x1fcc
};

i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out) {
    f32 frame = AnimListFrame((CHARACTERMODEL_s *)c->model, c->anim, 2);
    f32 *p;
    if (out != NULL) {
        *out = frame;
    }
    if (frame > 0.0f) {
        p = AnimPlaying((ANIMPACKET_s *)c->packet, c->anim, 1, 0);
        if (p != NULL && *p >= frame) {
            return 2;
        }
        return 0;
    }
    return 1;
}

extern i32 g_unk00ec6fc8;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;
extern i32 g_unk00ec703c;
extern i32 g_unk00ec7040;
extern i32 g_unk00ec6fb8;
extern i32 g_unk00ec6f7c; // ShootTargetting
extern i32 g_unk00ec6fe8;
extern i32 g_unk00ec6ed4; // Whip_Target
extern i32 g_unk00ec7020; // Throw_Targeting
extern i32 g_unk00ec6ec8; // SpecialMoveTargeting

struct AimObjIndy {
    u8 pad00[0x851];
    u8 phase; // 0x851
    u8 pad852[2];
    i16 context; // 0x854
};

// 2 while the character cannot turn by itself, for example when it aims.
i32 FUN_007f3190(GameObject_s *object_) {
    AimObjIndy *object = (AimObjIndy *)object_;
    if (object->context != -1) {
        if (object->context == g_unk00ec6fc8 && object->phase == 0) {
            return 2;
        }
        if (object->context == g_unk00ec6e84 || object->context == g_unk00ec6e88 || object->context == g_unk00ec703c ||
            object->context == g_unk00ec7040 || object->context == g_unk00ec6fb8 || object->context == g_unk00ec6f7c ||
            object->context == g_unk00ec6fe8 || object->context == g_unk00ec6ed4 || object->context == g_unk00ec7020 ||
            object->context == g_unk00ec6ec8) {
            return 2;
        }
    }
    return 1;
}
