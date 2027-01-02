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

void *FUN_008eb670(char *name);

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
        *(void **)((u8 *)Grab_grabber + 0x1aa0) = FUN_008eb670(parser->word_buf);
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

// from lb1 gameapi/grabber_unk.cpp
#include <xmmintrin.h>
struct APIDEBRISSYS_s;
struct nugscn_s;
struct nugscn_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct numtx_s;
struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;
struct nuspecial_s;

struct nuhspecial_sLb1 {
    u8 pad00[0x8];
    struct nuspecial_s *special; // 0x8
    u8 pad0c[0x4];
};

struct WORLDINFO_sLb1 {
    u8 pad00[0x104];
    variptr_u buffer_ptr; // 0x104
    u8 pad108[0x28];
    struct LEVELDATA_sLb1 *current_level; // 0x130
    u8 pad134[0x48];
    struct APIDEBRISSYS_s *debris_sys; // 0x17c
    u8 pad180[0x4];
    nugscn_s *current_gscn; // 0x184
    u8 pad188[0x1ebc];
    struct GRABBERSYS_s *grabber_sys; // 0x2044
    u8 pad2048[0x3380];
};

int NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, int);
typedef i32 (*NuSpecialFind_fn)(nugscn_s *scene, nuhspecial_sLb1 *dest, char *name, i32 flags);
void NuMemCpy(void *destination, const void *source, u32 count);

struct GRABBERSYS_s {
    u8 pad00[0x692];
    u8 active; // 0x692
};

typedef struct LEVELDATA_sLb1 {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATALb1;

i32 NuStrICmp(const char *a, const char *b);

typedef struct nufpar_sLb1 {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPARLb1;

struct APICHARACTERMODEL;

struct GRABBER_sLb1 {
    u8 pad00[0x1428];
    numtx_s matrix; // 0x1428
    u8 pad1468[0x540];
    NUVECLb1 initial_position; // 0x19a8
    u8 pad19b4[0x24];
    APICHARACTERMODEL *character_model; // 0x19d8
    u8 pad19dc[0x48];
    nuhspecial_sLb1 special;        // 0x1a24
    nuhspecial_sLb1 shadow_special; // 0x1a30
    u8 pad1a3c[0x34];
    f32 scale;  // 0x1a70
    f32 speed;  // 0x1a74
    f32 radius; // 0x1a78
    u8 pad1a7c[0x24];
    i32 grab_effect; // 0x1aa0
    u8 pad1aa4[0x4];
    i16 max_rot;     // 0x1aa8
    i16 character;   // 0x1aaa
    i16 platform_id; // 0x1aac
    u8 pad1aae[0x2];
    i16 min_rot; // 0x1ab0
    u8 pad1ab2[0x2];
    i16 rot_min_cur; // 0x1ab4
    i16 rot_max_cur; // 0x1ab6
    u8 pad1ab8[0x4];
    i16 start_ang; // 0x1abc
    u8 pad1abe;
    u8 move;     // 0x1abf
    u8 invert_x; // 0x1ac0
    u8 pad1ac1;
    u8 active;       // 0x1ac2
    u8 show_grabber; // 0x1ac3

    union {
        u32 flags; // 0x694

        struct {
            u32 flags_lo : 4;
            u32 rotate : 1; // 0x10
        } bits;
    };

    i16 sfx[7]; // 0x1ac8
    u8 pad1ad6[0x2];
};

typedef struct nufpcomjmp_s {
    u8 pad00[0x8];
} nufpcomjmp_s;

extern nufpcomjmp_s g_unk00ecb520[25];
extern struct GRABBER_s *Grab_grabber;
static void NuVec4Copy(f32 *dst, f32 *src);
int NuFParGetWord(struct nufpar_s *);
typedef i32 (*NuFParGetWord_fn)(NUFPARLb1 *parser);
extern i32 (*g_unk010964f0)(char *name);
extern i32 VehicleArea;
struct nufpar_s *NuFParCreateMem(char *, char *, int);
typedef NUFPARLb1 *(*NuFParCreateMem_fn)(char *name, char *buffer, i32 bufferSize);
int NuFParPushCom(struct nufpar_s *, void *);
typedef i32 (*NuFParPushCom_fn)(NUFPARLb1 *parser, void *commands);
int NuFParGetLine(struct nufpar_s *);
typedef int (*NuFParGetLine_fn)(NUFPARLb1 *parser);
int NuFParInterpretWord(struct nufpar_s *);
typedef i32 (*NuFParInterpretWord_fn)(NUFPARLb1 *parser);
void NuFParDestroy(struct nufpar_s *);
typedef void (*NuFParDestroy_fn)(NUFPARLb1 *parser);
int FUN_007a9cf0(void *, int);
typedef APICHARACTERMODEL *(*FUN_007a9cf0_fn)(i32 character_id);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
struct numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *);
typedef numtx_s *(*NuSpecialGetDrawMtx_fn)(nuhspecial_sLb1 *sp);
i32 GameAudio_GetSfxId(i32 sfx);

void Grabber_Configure(WORLDINFO_sLb1 *world, char *config) {
    nuhspecial_sLb1 special;
    NUFPARLb1 *parser;
    u8 active;
    if (VehicleArea != 0 || (world->current_level->flags & 0xe0) != 0 || world->grabber_sys != 0) {
        return;
    }
    if (((NuSpecialFind_fn)NuSpecialFind)(world->current_gscn, &special, "grabber", 1) == 0) {
        return;
    }
    world->grabber_sys = (GRABBERSYS_s *)((world->buffer_ptr.addr + 15) & ~15u);
    world->buffer_ptr.void_ptr = (GRABBER_sLb1 *)world->grabber_sys + 1;
    (*(GRABBER_sLb1 **)&Grab_grabber) = (GRABBER_sLb1 *)world->grabber_sys;
    (*(GRABBER_sLb1 **)&Grab_grabber)->special = special;
    parser = ((NuFParCreateMem_fn)NuFParCreateMem)("grabbers", config, 0xffff);
    if (parser == 0) {
        return;
    }
    ((NuFParPushCom_fn)NuFParPushCom)(parser, g_unk00ecb520);
    active = 0;
    while (((NuFParGetLine_fn)NuFParGetLine)(parser) != 0) {
        if (((NuFParGetWord_fn)NuFParGetWord)(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "grabber_start") == 0) {
                (*(GRABBER_sLb1 **)&Grab_grabber)->move = 0;
                (*(GRABBER_sLb1 **)&Grab_grabber)->radius = 0.5f;
                (*(GRABBER_sLb1 **)&Grab_grabber)->speed = 1.0f;
                (*(GRABBER_sLb1 **)&Grab_grabber)->flags &= ~0x10;
                (*(GRABBER_sLb1 **)&Grab_grabber)->scale = 1.0f;
                (*(GRABBER_sLb1 **)&Grab_grabber)->invert_x = 0;
                (*(GRABBER_sLb1 **)&Grab_grabber)->flags |= 0x20;
                active = 1;
                (*(GRABBER_sLb1 **)&Grab_grabber)->character = g_unk010964f0("grabbercontrol");
                (*(GRABBER_sLb1 **)&Grab_grabber)->min_rot = 0;
                (*(GRABBER_sLb1 **)&Grab_grabber)->max_rot = 0;
                (*(GRABBER_sLb1 **)&Grab_grabber)->rot_min_cur = 0;
                (*(GRABBER_sLb1 **)&Grab_grabber)->rot_max_cur = 0;
                (*(GRABBER_sLb1 **)&Grab_grabber)->start_ang = 0;
                (*(GRABBER_sLb1 **)&Grab_grabber)->show_grabber = 1;
                (*(GRABBER_sLb1 **)&Grab_grabber)->active = 1;
                (*(GRABBER_sLb1 **)&Grab_grabber)->grab_effect = -1;
                (*(GRABBER_sLb1 **)&Grab_grabber)->flags &= ~0x800;
                (*(GRABBER_sLb1 **)&Grab_grabber)->flags &= ~0x200;
                (*(GRABBER_sLb1 **)&Grab_grabber)->sfx[0] = GameAudio_GetSfxId(0x89);
                (*(GRABBER_sLb1 **)&Grab_grabber)->sfx[1] = GameAudio_GetSfxId(0x8a);
                (*(GRABBER_sLb1 **)&Grab_grabber)->sfx[2] = GameAudio_GetSfxId(0x8b);
                (*(GRABBER_sLb1 **)&Grab_grabber)->sfx[3] = GameAudio_GetSfxId(0x8c);
                (*(GRABBER_sLb1 **)&Grab_grabber)->sfx[4] = GameAudio_GetSfxId(0x8d);
                (*(GRABBER_sLb1 **)&Grab_grabber)->sfx[5] = GameAudio_GetSfxId(0x8e);
                (*(GRABBER_sLb1 **)&Grab_grabber)->sfx[6] = GameAudio_GetSfxId(0x8f);
            } else if (NuStrICmp(parser->word_buf, "grabber_end") == 0) {
                break;
            } else if (active != 0) {
                ((NuFParInterpretWord_fn)NuFParInterpretWord)(parser);
            }
        }
    }
    ((NuFParDestroy_fn)NuFParDestroy)(parser);
    if ((*(GRABBER_sLb1 **)&Grab_grabber)->character != -1) {
        (*(GRABBER_sLb1 **)&Grab_grabber)->character_model = ((FUN_007a9cf0_fn)FUN_007a9cf0)((*(GRABBER_sLb1 **)&Grab_grabber)->character);
    } else {
        (*(GRABBER_sLb1 **)&Grab_grabber)->character_model = 0;
    }
    if ((*(GRABBER_sLb1 **)&Grab_grabber)->character_model != 0) {
        NuSpecialSetVisibility(&(*(GRABBER_sLb1 **)&Grab_grabber)->special, 0);
    } else {
        NuSpecialSetVisibility(&(*(GRABBER_sLb1 **)&Grab_grabber)->special, 1);
        (*(GRABBER_sLb1 **)&Grab_grabber)->character = -1;
    }
    (*(GRABBER_sLb1 **)&Grab_grabber)->matrix = *((NuSpecialGetDrawMtx_fn)NuSpecialGetDrawMtx)(&(*(GRABBER_sLb1 **)&Grab_grabber)->special);
    NuMemCpy(&(*(GRABBER_sLb1 **)&Grab_grabber)->initial_position, &(*(GRABBER_sLb1 **)&Grab_grabber)->matrix.m30, sizeof(NUVECLb1));
    ((NuSpecialFind_fn)NuSpecialFind)(world->current_gscn, &(*(GRABBER_sLb1 **)&Grab_grabber)->shadow_special, "grabber_shadow", 1);
    ((GRABBER_sLb1 *)world->grabber_sys)->platform_id = -1;
}

struct WORLDINFO_sLb1;

// from lb1 gameapi/grabber_unk.cpp
struct GameObject_s;

typedef struct nuvec_sLb1_877dc0 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_877dc0;

struct numtx_s;
struct nuvec_sLb1_877dc0;
typedef struct nuvec_sLb1_877dc0 NUVECLb1_877dc0;

struct TERRSURFACE_sLb1_877dc0 {
    u8 pad00[0x14];
    u32 flags; // 0x14
    i16 sfx;   // 0x18
    u8 pad1a[0x2];
};

#undef ClimbTypes
#define ClimbTypes ((struct ClimbType_s *)&((struct TERRSURFACE_sLb1_877dc0 *)&SurfaceTypes)[0].flags)

struct ClimbTypeEntLb1_877dc0 {
    u32 flags; // 0x0
    u8 pad04[0x18];
};

struct GrabberTerrainViewLb1_877dc0 {
    u8 pad00[0x1a88];
    f32 f660; // 0x1a88
    u8 pad1a8c[0x4];
    f32 f668; // 0x1a90
    u8 pad1a94[0x10];
    u16 a678; // 0x1aa4
    u16 a67a; // 0x1aa6
    u8 pad1aa8[0x1c];
    u32 flags694; // 0x1ac0
};

static void NuVec4Copy(f32 *dst, f32 *src);
struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[];
extern f32 g_unk009ca98c;
extern struct nuvec_s g_unk01084150;
float GameShadow(struct GameObject_s *, struct nuvec_s *, float, int);
typedef f32 (*GameShadow_fn)(GameObject_s *object, nuvec_sLb1_877dc0 *position, f32 probe_height, i32 terrain_mask);
extern "C" i32 ShadowInfo(void);
extern "C" void NewTerrPlatformsOff(void);
void FindAnglesZX(struct nuvec_s *, u16 *, u16 *);
typedef void (*FindAnglesZX_fn)(nuvec_sLb1_877dc0 *normal, u16 *x_rotation, u16 *z_rotation);

i32 Grabber_Terrain(GrabberTerrainViewLb1_877dc0 *g, nuvec_sLb1_877dc0 *pos, i32 off) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuVec4Copy(0, 0);
    }
    f32 p[3];
    p[0] = pos->x;
    p[1] = pos->y + 0.25;
    p[2] = pos->z;
    if (off != 0) {
        NewTerrPlatformsOff();
    }
    f32 h = ((GameShadow_fn)GameShadow)(0, (nuvec_sLb1_877dc0 *)p, g_unk009ca98c, -1);
    if (h != 2000000.0) {
        u32 idx = ShadowInfo();
        if (idx <= 0x1f) {
            ClimbTypeEntLb1_877dc0 *c = &((ClimbTypeEntLb1_877dc0 *)ClimbTypes)[idx];
            if ((c->flags & 0x200) || (g->flags694 & 0x200)) {
                g->f660 = h;
                ((FindAnglesZX_fn)FindAnglesZX)((nuvec_sLb1_877dc0 *)((f32 *)&(*(nuvec_sLb1_877dc0 *)&g_unk01084150)), &g->a678, &g->a67a);
                if (c->flags & 2) {
                    g->f668 = h;
                } else {
                    g->f668 = 2000000.0f;
                }
                return 1;
            }
        }
    }
    return 0;
}

extern NUMTX numtx_identity;
struct numtx_s;

struct Unk00601460Mtx {
    u32 m[16];
};

struct Unk00601460Sub {
    u8 pad00[0x14];
    i32 f14; // 0x14
};

struct Unk00601460 {
    u8 pad00[0x40];
    Unk00601460Mtx mtx; // 0x40
    u8 pad80[0x530];
    Unk00601460Sub *sub5b0; // 0x5b0
    u8 pad5b4[0xe0];
    u8 flags694; // 0x694
    u8 pad695[0x3];
};

static void NuVec4Copy(f32 *dst, f32 *src);

void *FUN_00877fe0(Unk00601460 *p, Unk00601460Mtx *out) {
    if (p->sub5b0 != 0 && (p->flags694 & 1) && p->sub5b0->f14 != 0) {
        if (out != 0) {
            *out = p->mtx;
        }
        return (char *)p + 0x70;
    }
    if (out != 0) {
        *out = *(Unk00601460Mtx *)&numtx_identity;
    }
    return (char *)p + 0x58c;
}

// from saga-pc legogame/grabber.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <string.h>
typedef struct gameobject_s GAMEOBJECT;
struct numtx_sTcs;

typedef struct NUVEC4Tcs {
    u8 pad00[0x10];
} NUVEC4Tcs;

typedef struct numtx_sTcs { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4Tcs rows[4];
    }; // 0x00
} NUMTXTcs;

struct WORLDINFO_sTcs;
struct PART;
struct NUVEC4Tcs;

typedef struct PART {
    // size 0x220

    union { // size 0x40
        NUMTXTcs transform;

        struct {                       // size 0x40
            u8 transform_prefix[0x30]; // 0x000
            NUVEC position;            // 0x030
            f32 transform_m33;         // 0x03c
        };
    }; // 0x000

    u8 pad40[0x1f4];

    union { // size 0x4
        u32 user_word;
        struct GIZMOBLOWUP *carried_blowup; /* the blowup the grabber drops (Grabber_Drop) */
    }; // 0x210

    u8 pad238[0xc];
} PART;

struct GIZMOBLOWUP;
struct APIDEBRISSYS;

typedef struct gamecamera_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0x108];
} GAMECAMERA;

#define EXPLOSION_HITS_CHARACTERS 0x1
#define EXPLOSION_HITS_BLOWUPS 0x2
#define EXPLOSION_HITS_PARTS 0x4
#define EXPLOSION_KILLS 0x20

typedef struct EXPLOSION {
    u8 pad00[0xc];
    NUVEC position; // 0xc
    u8 pad18[0x20];
} EXPLOSION;

void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(char *, NUVEC *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct APIDEBRISSYS {
    u8 pad00[0xc];
} APIDEBRISSYS;

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct GIZMOBLOWUPTYPE {
    u8 pad00[0x58];
    i16 particle_types[9]; // 0x58
    u8 pad6a[0x4e];
} GIZMOBLOWUPTYPE;

typedef struct GIZMOBLOWUP {
    // size 0x114

    union { // size 0x40
        NUMTXTcs transform;

        struct {                 // size 0x40
            u8 unknown_00[0x30]; // 0x000
            NUVEC position;      // 0x030
            u32 unknown_3c;      // 0x03c
        };
    }; // 0x000

    u8 pad40[0x48];
    GIZMOBLOWUPTYPE *type; // 0x88
    u8 pad8c[0x6c];
} GIZMOBLOWUP;

void GameCam_Judder(struct GAMECAMERA_s *, float, int, struct nuvec_s *);
typedef void (*GameCam_Judder_fn)(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *position);
void GameCam_NewShake(struct GAMECAMERA_s *, float, float, float, int);
typedef void (*GameCam_NewShake_fn)(GAMECAMERA *, f32, f32, f32);
struct GIZMOBLOWUPTYPE;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x134];
    struct APIDEBRISSYS *game_debris_sys; // 0x134
    u8 pad138[0x5074];
} WORLDINFO;

extern struct WORLDINFO_s *WORLD;
void FUN_0078ed80(f32 strength, f32 duration, i32 frames, i32 player_index);
struct EXPLOSION *AddExplosion(struct nuvec_s *, float, float, struct GameObject_s *, int, int, int);
typedef EXPLOSION *(*AddExplosion_fn)(NUVEC *, f32, f32, GAMEOBJECT *, i32, u32);
extern "C" i32 saga_fn_AddGameDebris(APIDEBRISSYS *, i32, NUVEC *);
i32 AddFiniteShotPART(i32, NUVEC *, i32);
extern struct GAMECAMERA_s *GameCam;

void PartKill_Grabber(struct PART_s *part_, i32 unused1) {
    PART *part = (PART *)part_;
    GIZMOBLOWUP *blowup = part->carried_blowup;
    NUVEC *position = &part->position;
    i32 i;
    ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)("Explode2", position);
    ((GameCam_Judder_fn)GameCam_Judder)((*(GAMECAMERA **)&GameCam), 0.5f, 0, position);
    for (i = 4; i < 7; ++i) {
        if (blowup->type->particle_types[i] != -1) {
            saga_fn_AddGameDebris((*(WORLDINFO **)&WORLD)->game_debris_sys, blowup->type->particle_types[i], position);
        }
    }
    for (i = 0; i < 2; ++i) {
        if (blowup->type->particle_types[i] != -1) {
            AddFiniteShotPART(blowup->type->particle_types[i], position, 1);
        }
    }
    ((AddExplosion_fn)AddExplosion)(position, 0.6f, 0.3f, NULL, -1,
                                    EXPLOSION_HITS_CHARACTERS | EXPLOSION_HITS_BLOWUPS | EXPLOSION_HITS_PARTS | EXPLOSION_KILLS);
    ((GameCam_NewShake_fn)GameCam_NewShake)((*(GAMECAMERA **)&GameCam), 0.5f, 0.5f, 1.0f);
    FUN_0078ed80(0.7f, 0.0f, 0, 0);
}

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
    char pad0[0x204];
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
