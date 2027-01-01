// from lb1 batman/thermaldetonators_unk.cpp

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
extern TERRSURFACE_s SurfaceTypes[32];
extern TERRSURFACE_s LayerTypes[17];
extern "C" f32 EShadY; // C data in terrain.c (Mac: _EShadY)
extern f32 g_unk009ca98c;
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
void KillPart(PART_s *part, i32 unk);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void PartImpact_Brick(PART_s *part);

i32 AddGameDebris(APIDEBRISSYS_s *page, i32 id, nuvec_s *pos);

extern f32 brickimpactwait;

void PartImpact_ThermalDetonator(PART_s *part) {
    i32 stuck = 0;
    u32 shadow;
    i32 layer;
    f32 water;
    void (*stop)(PART_s *);
    nuvec_s trail;
    if ((part->flags148 & 0x8000) != 0) {
        KillPart(part, 0);
    } else if (part->surface219 == 0x1c) {
        KillPart(part, 0);
    } else {
        if ((i8)part->surface219 >= 0 && (i8)part->surface219 < 32 && (SurfaceTypes[(i8)part->surface219].flags & 0x1000) != 0) {
            stuck = 2;
        } else {
            GameShadow(0, &part->pos, g_unk009ca98c, -1);
            shadow = ShadowInfo();
            if (shadow <= 31) {
                if ((SurfaceTypes[shadow].flags & 0x1000) != 0) {
                    stuck = 2;
                } else {
                    water = EShadY;
                    if ((f64)water != 2000000.0) {
                        layer = EShadowInfo();
                        if ((layer == 9 || ((u32)layer <= 16 && (LayerTypes[layer].flags & 9))) && part->pos.y < water) {
                            stuck = 1;
                        }
                    }
                }
            }
        }
        if (stuck != 0) {
            if (stuck == 2) {
                PlaySfx("imp_thermalDet_attach", &part->pos);
            } else {
                GameAudio_PlaySfx(0x64, &part->pos, 0, 0);
            }
            stop = part->stop_callback;
            part->flags148 |= 2;
            if (stop != 0) {
                stop(part);
            }
        }
        if (stuck != 2 && brickimpactwait <= 0.0f) {
            PartImpact_Brick(part);
            PlaySfx("ThermalDet_Bnce", &part->pos);
        }
        if ((part->flags148 & 1) != 0 && (part->flags148 & 2) == 0) {
            trail.x = part->impact_position.x - part->impact_normal.x * part->radius;
            trail.y = part->impact_position.y - part->impact_normal.y * part->radius;
            trail.z = part->impact_position.z - part->impact_normal.z * part->radius;
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0, &trail);
        }
    }
}

void PartUpdate_ThermalDetonator(PART_s *part) {
    if (!(part->flags148 & 0x4000) && (part->flags148 & 2)) {
        if (part->f100 > 0.0f && part->f100 < 1.0f) {
            PlaySfx("ThermalDet_Beep", &part->pos);
            part->flags148 |= 0x4000;
            return;
        }
    }
    if (part->flags148 & 2) {
        return;
    }

    part->flags148 &= ~0x20000;
    NewTerrPlatformsOff();
    f32 height = GameShadow(0, &part->pos, g_unk009ca98c, -1);
    if (height == 2000000.0) {
        return;
    }
    if (part->pos.y > height) {
        i32 surface = ShadowInfo();
        if (surface >= -1 && surface <= 16 && (SurfaceTypes[surface].flags & 2)) {
            part->reflection_height = height;
            part->flags148 |= 0x20000;
        }
    }
    f32 water = EShadY;
    if (water == 2000000.0) {
        return;
    }
    i32 layer = EShadowInfo();
    if ((u32)layer > 16) {
        return;
    }
    if (!(part->flags148 & 0x8000) && part->radius + part->pos.y < water && ((LayerTypes[layer].flags & 9) || layer == 9)) {
        part->flags148 |= 0x8000;
    }
}

struct GameObject_s;
i32 Cheat_IsOn(CHEAT_s *cheat);

extern CHEAT_s g_unk00dfb180[74];
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);

struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void Unk00501a40(struct Unk00501a40Obj *obj, i32 unused);

struct WorldInfoView {
    char pad0[0x12c];
    i32 f12c;
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

// from lb1 batman/thermaldetonators_unk.cpp
#include <xmmintrin.h>

struct numtx_s;

struct PART_sLb1 {
    u8 pad00[0x148];

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte
    };
    struct nuhspecial_sLb1 *source_special; // 0x14c

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xd0];

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    };

    u8 pad230[0x20];
};

typedef struct LEVELDATA_sLb1 {
    u8 pad00[0x12c];
    f32 reflect_y; // 0x12c
    u8 pad130[0x20];
} LEVELDATALb1;

struct nuspecial_s;

struct nuhspecial_sLb1 {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct LEVEL_OBJECT_RUNTIME_sLb1 {
    u8 pad00[0x4];
    nuhspecial_sLb1 special; // 0x4
    u8 pad10[0x2];
    u8 active; // 0x12
    u8 pad13;
};

struct WORLDINFO_sLb1 {
    u8 pad00[0x130];
    struct LEVELDATA_sLb1 *current_level; // 0x130
    u8 pad134[0x218];
    LEVEL_OBJECT_RUNTIME_sLb1 *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

extern struct WORLDINFO_s *WORLD;
int PartDraw_Flickerer(struct PART_s *);
typedef i32 (*PartDraw_Flickerer_fn)(PART_sLb1 *part);

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);

void FUN_00644990(i32 value);
void FUN_006449c0(void);
int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef int (*NuSpecialDrawAt_fn)(nuhspecial_sLb1 *sp, numtx_s *mtx);

i32 PartDraw_ThermalDetonator(struct PART_s *part_) {
    PART_sLb1 *part = (PART_sLb1 *)part_;
    numtx_s matrix;
    i32 draw = ((PartDraw_Flickerer_fn)PartDraw_Flickerer)(part);
    numtx_s reflection;
    i32 reflected = 0;
    i32 level_index;
    matrix = *(numtx_s *)part;
    if ((part->flags148 & 0x20000) != 0 && (f64)part->reflection_height != 2000000.0 &&
        MatrixReflection(&matrix, 2, part->reflection_height, (*(WORLDINFO_sLb1 **)&WORLD)->current_level->reflect_y, &reflection) != 0) {
        reflected = 1;
    }
    if ((*(WORLDINFO_sLb1 **)&WORLD)->lev_objs[0xd1].active != 0 && (*(WORLDINFO_sLb1 **)&WORLD)->lev_objs[0xd2].active != 0) {
        level_index = draw != 0 ? 0xd1 : 0xd2;
        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&(*(WORLDINFO_sLb1 **)&WORLD)->lev_objs[level_index].special, &matrix);
    } else {
        level_index = -1;
    }
    if (reflected != 0) {
        FUN_00644990(1);
        if (part->source_special != NULL) {
            ((NuSpecialDrawAt_fn)NuSpecialDrawAt)((nuhspecial_sLb1 *)&part->special, &reflection);
        }
        if (level_index != -1) {
            ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&(*(WORLDINFO_sLb1 **)&WORLD)->lev_objs[level_index].special, &reflection);
        }
        FUN_006449c0();
    }
    return 1;
}

struct WORLDINFO_sLb1;
int PartDraw_ThermalDetonator(struct PART_s *);
struct PART_sLb1;

void PartKill_ThermalDetonator(PART_s *obj_, i32 arg);

void PartKill_ThermalDetonator(PART_s *part, i32 reason);

struct PART_s;

// from lij1 legogame/unk_004ff200.cpp
#include <string.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
struct nuvec_s;

typedef struct CHEAT_sLb1_87c020 {
    u8 pad00[0xc];
} CHEAT_sLb1_87c020;

struct GameObject_sLb1_87c020 {
    u8 pad00[0x15b0];
};

struct PART_sLb1_87c020 {
    u8 pad00[0x148];
    u32 flags148;         // 0x148
    void *source_special; // 0x14c

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xd0];
    f32 reflection_height; // 0x22c
    u8 pad230[0x20];
};

struct GameObject_sLb1_87c020;
struct PART_sLb1_87c020;
void AlertSurroundingCreatures(struct GameObject_s *, struct nuvec_s *, int);
typedef void (*AlertSurroundingCreatures_fn)(GameObject_sLb1_87c020 *object, nuvec_s *pos);
int Cheat_IsOn(struct CHEAT_s *);
typedef i32 (*Cheat_IsOn_fn)(CHEAT_sLb1_87c020 *cheat);
extern CHEAT_sLb1_87c020 lij1_var_009099e8[53];

enum CheatIndexLb1_87c020 {
    CHEAT_EXTRATOGGLELb1_87c020,
    CHEAT_POOLb1_87c020,
    CHEAT_DISGUISESLb1_87c020,
    CHEAT_DAISYCHAINSLb1_87c020,
    CHEAT_C3POBITSLb1_87c020,
    CHEAT_TOWDEATHSTARLb1_87c020,
    CHEAT_SILHOUETTESLb1_87c020,
    CHEAT_BEEPBEEPLb1_87c020,
    CHEAT_ICERINKLb1_87c020,
    CHEAT_SUPERGONKLb1_87c020,
    CHEAT_POOMONEYLb1_87c020,
    CHEAT_WALKIETALKIEDISABLELb1_87c020,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAPLb1_87c020,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECTLb1_87c020,
    CHEAT_EXPLODINGBLASTERBOLTSLb1_87c020,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMBLb1_87c020,
    CHEAT_SUPERASTROMECHLb1_87c020,
    CHEAT_SUPERJEDISLAMLb1_87c020,
    CHEAT_SUPERTHERMALDETONATORLb1_87c020,
    CHEAT_DEFLECTBOLTSLb1_87c020,
    CHEAT_DARKSIDELb1_87c020,
    CHEAT_SUPERBLASTERSLb1_87c020,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRESLb1_87c020,
    CHEAT_TRACTORBEAMLb1_87c020,
    CHEAT_INVINCIBILITYLb1_87c020,
    CHEAT_SCOREX2Lb1_87c020,
    CHEAT_SELFDESTRUCTLb1_87c020,
    CHEAT_FASTBUILDLb1_87c020,
    CHEAT_SCOREX4Lb1_87c020,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6Lb1_87c020,
    CHEAT_SUPERZAPPERLb1_87c020,
    CHEAT_ROCKETSLb1_87c020,
    CHEAT_SCOREX8Lb1_87c020,
    CHEAT_SUPEREWOKCATAPULTLb1_87c020,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10Lb1_87c020,
    CHEAT_FASTDIGLb1_87c020,
    CHEAT_FASTMECHANIC,
    CHEAT_SONARDISABLE,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONAR360,
    CHEAT_DETONATORSUIT,
    CHEAT_GLIDESUIT,
    CHEAT_MAGNETSUIT,
};

struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);

void PartKill_ThermalDetonator(struct PART_s *obj__, i32 arg) {
    PART_sLb1_87c020 *obj_ = (PART_sLb1_87c020 *)obj__;
    u8 *obj = (u8 *)obj_;
    if (obj != NULL) {
        if (*(u8 **)(obj + 0xd4) != NULL) {
            ((AlertSurroundingCreatures_fn)AlertSurroundingCreatures)((GameObject_sLb1_87c020 *)(*(u8 **)(obj + 0xd4)),
                                                                      (nuvec_s *)(obj + 0x30));
        }
        u8 *p = *(u8 **)(obj + 0xd4);
        i32 id = 0x227;
        if (p != NULL && (p[0x1fc] & 0x80) && ((Cheat_IsOn_fn)Cheat_IsOn)(&lij1_var_009099e8[CHEAT_SUPERTHERMALDETONATORLb1_87c020])) {
            id = 0x1227;
        }
        u8 *r = (u8 *)Detonate((nuvec_s *)(obj + 0x30), id, 0.75f);
        if (r != NULL) {
            u8 *q = *(u8 **)(obj + 0xd4);
            if (q != NULL) {
                u8 c = q[0x6c];
                if (c == 0 || c == 1) {
                    r[0x33] = c;
                }
            }
        }
    }
}
