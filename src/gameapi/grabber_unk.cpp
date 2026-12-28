// from lb1 gameapi/grabber_unk.cpp

#include <stddef.h>
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numusic/sfx_id.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);

#include "../batman/leveldata_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numath.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "cheats_unk.h"
// The grabber being configured by the Grab_ keyword parsers.
struct APICHARACTERMODEL;

struct GRABBER_s {
    numtx_s matrix;
    u8 pad40[0x580 - 0x40];
    NUVEC initial_position;
    u8 pad58c[0x5b0 - 0x58c];
    APICHARACTERMODEL *character_model;
    u8 pad5b4[0x5fc - 0x5b4];
    nuhspecial_s special;
    // 0x5fc
    nuhspecial_s shadow_special;
    u8 pad614[0x674 - 0x614];
    i32 grab_effect;
    u8 pad678[0x67e - 0x678];
    // 0x67c
    i16 platform_id;
    u8 pad680[0x68f - 0x680];
    u8 move;
    // 0x68f, 1 = zy, 2 = x
    u8 invert_x;
    u8 pad691[0x692 - 0x691];
    u8 active;
    // 0x692
    u8 show_grabber;
    u8 pad694[0x1a3c - 0x694];
    // 0x608
    char grab_sound_effect[0x3c];
    // 0x614
    f32 scale;
    // 0x650
    f32 speed;
    // 0x654
    f32 radius;
    u8 pad1a84[0x1aa8 - 0x1a84];
    i16 character;
    u8 pad1aaa[0x1ab0 - 0x1aaa];
    // 0x67e
    i16 min_rot;
    // 0x680
    i16 max_rot;
    // 0x682
    i16 rot_min_cur;
    // 0x684
    i16 rot_max_cur;
    u8 pad1ab8[0x1abc - 0x1ab8];
    i16 start_ang;
    u8 pad1abe[0x1ac4 - 0x1abe];

    // 0x693

    union {
        u32 flags; // 0x694

        struct {
            u32 flags_lo : 4;
            u32 rotate : 1; // 0x10
        } bits;
    };

    i16 sfx[7]; // 0x698: idle, move, down, grab, drop, up, magnetattach
};

void Grab_radius(NUFPAR *parser);

void Grab_speed(NUFPAR *parser);

void Grab_rotate(NUFPAR *parser);

void Grab_scale(NUFPAR *parser);

void Grab_character(NUFPAR *parser);

void Grab_shadow(NUFPAR *parser);

void Grab_minrot(NUFPAR *parser);

void Grab_maxrot(NUFPAR *parser);

void Grab_start_ang(NUFPAR *parser);

void Grab_can_bounce_heavy(NUFPAR *parser);

void Grab_seek_to_plug(NUFPAR *parser);

void Grab_magnet(NUFPAR *parser);

void Grab_crane(NUFPAR *parser);

void Grab_grabeffect(NUFPAR *parser);

void Grab_grabsoundeffect(NUFPAR *parser);

void Grab_swapblowup(NUFPAR *parser);

void Grab_sfx(NUFPAR *parser);

void Grab_drop_when_disabled(NUFPAR *parser);

GRABBER_s *Grab_grabber = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuCosApprox(i32 angle);

i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParGetInt(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

void Grab_radius(NUFPAR *parser) {
    Grab_grabber->radius = NuFParGetFloat(parser);
}

void Grab_speed(NUFPAR *parser) {
    Grab_grabber->speed = NuFParGetFloat(parser);
}

void Grab_rotate(NUFPAR *parser) {
    Grab_grabber->bits.rotate = NuFParGetInt(parser);
}

void Grab_scale(NUFPAR *parser) {
    Grab_grabber->scale = NuFParGetFloat(parser);
}

extern i32 (*g_unk010964f0)(char *name);
WORLDINFO_s *WorldInfo_CurrentlyLoading(void);

struct APIDEBRISSYS_s;
i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);

int NuAToI(const char *s);

void Grab_character(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->character = g_unk010964f0(parser->word_buf);
    }
}

void Grab_shadow(NUFPAR *parser) {
    Grab_grabber->flags |= 0x20;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        Grab_grabber->flags &= ~0x20;
    }
}

void Grab_minrot(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->min_rot = (NuAToI(parser->word_buf) << 16) / 360;
        Grab_grabber->rot_min_cur = Grab_grabber->min_rot;
    }
}

void Grab_maxrot(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->max_rot = (NuAToI(parser->word_buf) << 16) / 360;
        Grab_grabber->rot_max_cur = Grab_grabber->max_rot;
    }
}

void Grab_start_ang(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->start_ang = (NuAToI(parser->word_buf) << 16) / 360;
    }
}

void Grab_can_bounce_heavy(NUFPAR *parser) {
    Grab_grabber->flags |= 0x100;
}

void Grab_seek_to_plug(NUFPAR *parser) {
    Grab_grabber->flags |= 0x80;
}

void Grab_magnet(NUFPAR *parser) {
    Grab_grabber->flags |= 0x800;
}

void Grab_crane(NUFPAR *parser) {
    Grab_grabber->flags |= 0x200;
}

void Grab_swapblowup(NUFPAR *parser) {
    Grab_grabber->flags |= 0x400;
}

void Grab_grabeffect(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->grab_effect = FindGameDebris((APIDEBRISSYS_s *)(WorldInfo_CurrentlyLoading()->p138), parser->word_buf);
    }
}

void Grab_grabsoundeffect(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        NuStrCpy(Grab_grabber->grab_sound_effect, parser->word_buf);
    }
}

void Grab_sfx(NUFPAR *parser) {
    i16 *sfx = 0;
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "idle") == 0) {
            sfx = &Grab_grabber->sfx[0];
        } else if (NuStrICmp(parser->word_buf, "move") == 0) {
            sfx = &Grab_grabber->sfx[1];
        } else if (NuStrICmp(parser->word_buf, "down") == 0) {
            sfx = &Grab_grabber->sfx[2];
        } else if (NuStrICmp(parser->word_buf, "grab") == 0) {
            sfx = &Grab_grabber->sfx[3];
        } else if (NuStrICmp(parser->word_buf, "drop") == 0) {
            sfx = &Grab_grabber->sfx[4];
        } else if (NuStrICmp(parser->word_buf, "up") == 0) {
            sfx = &Grab_grabber->sfx[5];
        } else if (NuStrICmp(parser->word_buf, "magnetattach") == 0) {
            sfx = &Grab_grabber->sfx[6];
        }
        if (sfx != 0 && NuFParGetWord(parser) != 0) {
            *sfx = g_unk01096610->GetSfxId(parser->word_buf);
        }
    }
}

void Grab_drop_when_disabled(NUFPAR *parser) {
    Grab_grabber->flags |= 0x1000;
}

struct GRVVicModel {
    char pad0[0xc];
    void **anims;
};

struct GRVVictim {
    char pad0[0x50];
    GRVVicModel *vmodel; // 0x50
    char pad54[0x5c - 0x54];
    f32 x, y, z;
    nuvec_s velocity; // 0x68
    char pad74[0x8c - 0x74];
    nuvec_s start_pos; // 0x8c
    char pad98[0x1e0 - 0x98];
    f32 half_h;
    char pad1e4[0x1fc - 0x1e4];
    u32 flags_1fc; // 0x1fc
    char pad200[0x246 - 0x200];
    u16 angle;
    char pad248[0x24d - 0x248];
    u8 ground_flags; // 0x24d
    char pad24e[0x257 - 0x24e];
    u8 dead; // 0x257
    char pad258[0x94c - 0x258];
    nuvec_s ext;
    char pad958[0x98c - 0x958];
    f32 ctx_timer;
    char pad990[0x998 - 0x990];
    f32 ctx_duration;
    char pad99c[0x9d0 - 0x99c];
    i16 ctx_anim;
    char pad9d2[0x9d9 - 0x9d2];
    u8 ctx_phase;
    char pad9da;
    u8 b9db;
    char pad9dc[0x1410 - 0x9dc];
    u32 flags_1410;
    char pad1414[0x1608 - 0x1414];
    nuvec_s ai_pos;
};

struct GameObject_s;
extern i16 g_unk009618d0;

struct GrabberTerrainView {
    char pad0[0x660];
    f32 f660;
    char pad664[4];
    f32 f668;
    char pad66c[0x678 - 0x66c];
    u16 a678;
    u16 a67a;
    char pad67c[0x694 - 0x67c];
    u32 flags694;
};

struct ClimbTypeEnt {
    u32 flags;
    char pad4[0x18];
};

extern f32 g_unk009ca98c;
extern "C" nuvec_s ShadNorm;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern "C" i32 ShadowInfo(void);
extern "C" void NewTerrPlatformsOff(void);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

struct Unk601a40Sub {
    u8 pad00[0x2c - 0x0];
    struct Unk601a40Sub2 *sub24;
};

struct Unk601a40Sub2 {
    u8 pad00[0x214 - 0x0];
    u32 flags148;
};

struct Unk601a40Obj {
    u8 pad00[0x4c - 0x0];
    u32 flags1fc;
    u8 pad50[0xc08 - 0x50];
    f32 xc08, yc08, zc08;
    u8 padc14[0x1fd0 - 0xc14];
    Unk601a40Sub *sub54;
    u8 pad_end[0x2fc];
};

extern Unk601a40Obj *g_unk009ca220;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct APIDEBRISSYS_s;
struct GameObject_s;
extern WORLDINFO_s *WORLD;
struct GameObject_s;

Unk601a40Obj *Grabber_FindControllerObj(void) {
    Unk601a40Obj *o;
    i32 i;
    if (g_unk009ca220 != 0) {
        if ((g_unk009ca220->flags1fc & 1) && (g_unk009ca220->flags1fc & 0x2000)) {
            return g_unk009ca220;
        }
        g_unk009ca220 = 0;
    }
    o = (Unk601a40Obj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->flags1fc & 1) && (o->flags1fc & 0x2000) && (o->sub54->sub24->flags148 & 0x8000000)) {
            g_unk009ca220 = o;
            return o;
        }
    }
    return 0;
}

struct Unk601ac0GameChar {
    char pad0[0x13c];
    u32 b0_14 : 15;
    u32 ghost : 1;
};

struct Unk601ac0CharData {
    u8 pad00[0x2c - 0x0];
    Unk601ac0GameChar *game_character;
};

struct Unk601ac0Obj {
    u8 pad00[0x1fd0 - 0x0];
    Unk601ac0CharData *character_data;
};

i32 IsGrabbable(GameObject_s *object) {
    return !((Unk601ac0Obj *)object)->character_data->game_character->ghost;
}

struct GRVAnimSet {
    char pad0[0xa];
    u8 playing : 1; // 0xa
    char padb[0x18 - 0xb];
    i32 state; // 0x18
};

struct GRVObstacle {
    char pad0[0x34];
    GRVAnimSet *anim_set; // 0x34
    char pad38[0xc8 - 0x38];
    u32 : 1; // 0xc8
    u32 visible : 1;
};

struct GRVGizmo {
    GRVObstacle *obstacle;
};

struct GRVHierarchy {
    char pad0[0x19c];
    i32 shadow_groups;         // 0x19c
    u8 suppress_shadow_points; // 0x1a0
};

struct GRVModel {
    i16 id;                  // 0x0
    GRVHierarchy *hierarchy; // 0x4
    char pad8[0xc - 8];
    void **anims; // 0xc
    char pad10[0x14 - 0x10];
    void *poi; // 0x14
};

struct GRVBlowupType {
    char pad0[0x30];
    nuhspecial_s animated_special; // 0x30
};

struct GRVBlowup {
    numtx_s matrix; // 0x0
    char pad40[0x58 - 0x40];
    nuvec_s mid_position; // 0x58
    char pad64[0xb0 - 0x64];
    GRVBlowupType *type; // 0xb0
};

struct GRVLevelProg {
    char pad0[0x2810];
    f32 x;
    f32 y;
    f32 z;
    u8 b281c;
    u8 b281d;
};

struct GRVLevelEnt {
    char pad0[0x2800];
    u32 flags;
    char padend[0x2e90 - 0x2804];
};

struct GRVV3 {
    u32 a, b, c;
};

struct GRVObj {
    char pad0[0xd8];
    i8 b;
};

struct GRVWorldPtr {
    char pad0[0x12c];
    GRVObj *obj;
};

struct GRVDebrisEffect {
    i32 id;
    char pad4[0x14 - 4];
};

struct GRVDebris {
    char pad0[8];
    GRVDebrisEffect *effects; // 0x8
};

struct GRV {
    numtx_s matrix;
    numtx_s grab_matrix; // 0x40, translation is mpos
    char pad80[0x540 - 0x80];
    numtx_s carried_matrix; // 0x540
    f32 ix, iy, iz;
    f32 gx, gy, gz;
    f32 vx, vy, vz;
    f32 tx, ty, tz;
    GRVModel *model;

    union {
        char anim[0x5fc - 0x5b4]; // 0x5b4

        struct {
            char pad5b4[0x5ea - 0x5b4];
            i16 animation_index;     // 0x5ea
            i16 previous_animation;  // 0x5ec
            i16 requested_animation; // 0x5ee
        };
    };

    nuhspecial_s special;                  // 0x5fc
    nuhspecial_s shadow_special;           // 0x608
    char grab_sound_effect[0x634 - 0x614]; // 0x614
    GRVVictim *victim;
    GRVObstacle *act;
    GRVObstacle *dir[4];
    GRVBlowup *blowup;
    f32 scale;                 // 0x650
    f32 speed;                 // 0x654
    f32 radius;                // 0x658
    f32 stuck_timer;           // 0x65c
    f32 floor_h;               // 0x660
    f32 carried_height_offset; // 0x664
    f32 shadow_h;              // 0x668
    f32 animation_timer;       // 0x66c
    f32 timer;
    i32 grab_effect;    // 0x674
    u16 shadow_z_angle; // 0x678
    u16 shadow_x_angle; // 0x67a
    char pad67c[0x67e - 0x67c];
    i16 plat;
    char pad680[0x688 - 0x680];
    u16 yaw;        // 0x688
    u16 target_yaw; // 0x68a
    u16 start_ang;  // 0x68c
    u8 state;
    u8 move;     // 0x68f, 1 = zy, 2 = x
    u8 invert_x; // 0x690
    char pad691;
    u8 b692;
    u8 b693;

    union {
        u32 flags; // 0x694

        struct {
            u32 : 1;
            u32 lifted : 1;  // 0x2
            u32 latched : 1; // 0x4
            u32 held : 1;    // 0x8
            u32 rotate : 1;  // 0x10
            u32 : 1;
            u32 bit6 : 1; // 0x40
            u32 : 1;
            u32 bit8 : 1;   // 0x100
            u32 driven : 1; // 0x200
            u32 : 1;
            u32 magnet : 1; // 0x800
            u32 bit12 : 1;  // 0x1000
        } bits;
    };

    i16 sfx[7]; // 0x698: idle, move, down, grab, drop, up, magnetattach
};

struct GRVWorld {
    char pad0[0x12c];
    GRVObj *obj;
    char pad130[4];
    GRVLevelProg *level_progress;
    GRVDebris *debris; // 0x138
    char pad13c[0x2964 - 0x13c];
    void *terrain;
    char pad2968[0x2b0c - 0x2968];
    GIZMOSYS_s *gizmo_sys;
    char pad2b10[0x4800 - 0x2b10];
    GRV *grabber;
};

extern i32 obstacle_gizmotype_id;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern GRVLevelEnt *LevelProgressData;
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

extern "C" i32 FindPlatInst(i32 instance);
void PlaySfxById(i32 sfx_id, nuvec_s *position);

static __forceinline nuvec_s *Grabber_GetGrabPos(GRV *g) {
    if (g->model != NULL && (g->flags & 1) != 0 && g->model->poi != NULL) {
        return (nuvec_s *)&g->grab_matrix.m30;
    }
    return (nuvec_s *)&g->gx;
}

extern WORLDINFO_s *WORLD;

void Unk00878200(char *a, char *b) {
    if (a && b) {
        char *p = *(char **)(a + 0x2044);
        if (p) {
            *(f32 *)(b + 0xc) = *(f32 *)(p + 0x198c);
            *(f32 *)(b + 0x10) = *(f32 *)(p + 0x1984);
            *(f32 *)(b + 0x14) = *(f32 *)(p + 0x1994);
            *(u8 *)(b + 0x18) = *(u8 *)(p + 0x1ac2);
            *(u8 *)(b + 0x19) = *(u8 *)(p + 0x1ac3);
        } else {
            *(f32 *)(b + 0x10) = 2000000.0f;
        }
    }
}

static void Grabber_SetVictimPos(GRV *g) {
    GRVVictim *victim;
    nuvec_s position;
    nuvec_s start;
    f32 fraction;

    victim = g->victim;
    if (victim == NULL) {
        return;
    }
    position = *Grabber_GetGrabPos(g);
    if ((g->flags & 0x800) != 0) {
        fraction = victim->ctx_timer / victim->ctx_duration;
        start = victim->ext;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        g->victim->x = start.x + (position.x - start.x) * fraction;
        g->victim->y = start.y + (position.y - start.y) * fraction;
        g->victim->z = start.z + (position.z - start.z) * fraction;
        g->victim->x -= NuSinApprox(g->victim->angle) * g->victim->half_h * fraction;
        g->victim->z -= NuCosApprox(g->victim->angle) * g->victim->half_h * fraction;
        if (g->victim->ctx_phase == 0 && fraction == 1.0f) {
            PlaySfxById(g->sfx[6], (nuvec_s *)&position);
            g->victim->ctx_phase = 1;
        }
    } else if (victim->ctx_anim == g_unk009618d0) {
        g->victim->x = position.x - NuSinApprox(victim->angle) * g->victim->half_h;
        g->victim->y = position.y;
        victim = g->victim;
        g->victim->z = position.z - NuCosApprox(victim->angle) * g->victim->half_h;
    } else {
        *(nuvec_s *)&victim->x = position;
    }
    g->victim->flags_1410 &= ~0x20000000;
    g->victim->ai_pos = *(nuvec_s *)&g->victim->x;
}

#define GRV_PAD(slot, name)                                                                                                                \
    gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, name);                                                                \
    if (gizmo != NULL) {                                                                                                                   \
        grabber->slot = ((GRVGizmo *)gizmo)->obstacle;                                                                                     \
        if (grabber->slot != NULL && grabber->slot->anim_set == NULL) {                                                                    \
            grabber->slot = NULL;                                                                                                          \
        }                                                                                                                                  \
    } else {                                                                                                                               \
        grabber->slot = NULL;                                                                                                              \
    }

struct ANIMPACKET_s;
i32 IsGrabbable(GameObject_s *object);

struct nuvec_s;
