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

extern CHEAT_s g_unk00dfb180[71];
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);

struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void Unk00501a40(struct Unk00501a40Obj *obj, i32 unused);

struct WorldInfoView {
    char pad0[0x12c];
    i32 f12c;
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

void PartKill_ThermalDetonator(PART_s *obj_, i32 arg) {
    u8 *obj = (u8 *)obj_;
    if (obj != NULL) {
        if (*(u8 **)(obj + 0xd4) != NULL) {
            AlertSurroundingCreatures((GameObject_s *)(*(u8 **)(obj + 0xd4)), (nuvec_s *)(obj + 0x30), 1);
        }
        u8 *p = *(u8 **)(obj + 0xd4);
        i32 id = 0x227;
        if (p != NULL && (p[0x1fc] & 0x80) && Cheat_IsOn(&g_unk00dfb180[CHEAT_SUPERTHERMALDETONATOR])) {
            id = 0x1227;
        }
        u8 *r = (u8 *)Detonate((nuvec_s *)(obj + 0x30), id, 0.75f);
        if (r != NULL) {
            u8 *q = *(u8 **)(obj + 0xd4);
            if (q != NULL) {
                u8 c = q[0x24c];
                if (c == 0 || c == 1) {
                    r[0x33] = c;
                }
            }
        }
        if (((WorldInfoView *)WORLD)->f12c == g_unk009ca868) {
            Unk00501a40((struct Unk00501a40Obj *)obj, arg);
        }
    }
}

void PartKill_ThermalDetonator(PART_s *part, i32 reason);

struct PART_s;
