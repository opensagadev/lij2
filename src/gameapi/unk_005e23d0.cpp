// from lb1 gameapi/unk_005e23d0.cpp

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "splinepos_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
struct AIPATH_s;
struct AIPATHCNX_s;

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s { // size 0x20
    NUVEC normal;             // 0x00
    f32 impact_x;             // 0x0c
    f32 impact_z;             // 0x10
    AIPATHCNX_s *connection;  // 0x14
    AIPATH_s *path;           // 0x18
    u32 flags;                // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s {   // size 0x8
    struct climb_slot_s *objects; // 0x0
    u16 count;                    // 0x4
    u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern u32 g_unk009623b4;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);

extern "C" i32 NewRayCastGetImpactTerrainType(void);

struct Unk5e2e90Ent {
    void *spline; // 0x00
    u32 p4;
    u32 sp[3]; // 0x08 nuhspecial_s
    i16 id;    // 0x14
    i16 p16;
};

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);

void InitSplinePosition(SPLINEPOS_s *pos, struct nugspline_s *spline, f32 d, i32 a);

void MoveSplinePosition(SPLINEPOS_s *pos, f32 d);

f32 NuVecMag(nuvec_s *v);

extern i32 g_unk00ad1fdc;

struct Unk5e3410Ent {
    char pad0[0x4c];
    nuvec_s *pts; // 0x4c
    i32 n;        // 0x50
};

struct Unk5e30f0World {
    u8 pad00[0x2060 - 0x0];
    Unk5e2e90Ent *ents;
    // 0x481c
    i32 count;
    u8 pad2068[0x3ea4 - 0x2068];
    Unk5e3410Ent *tbl;
    // 0x53a4
    i32 tblcount;
    u8 pad3eac[0x53ac - 0x3eac]; // 0x53a8
};

void FUN_008cda90(Unk5e30f0World *w, u32 *mem, void **unused) {
    f32 buf[384];
    SPLINEPOS_s pos;
    nuvec_s best;
    i32 i;
    nuvec_s dir;
    f32 bestd;
    i32 n;
    i32 total = 0;
    i32 a;
    f32 *out;
    if (w->tbl == 0) {
        *mem = (*mem + 3) & 0xfffffffc;
        w->tbl = (Unk5e3410Ent *)*mem;
        *mem += 0x2a0;
        memset(w->tbl, 0, 0x2a0);
        w->tblcount = 0;
        for (i = 0; i < w->count; i++) {
            if (w->ents[i].id == g_unk00ad1fdc && NuSpecialExistsFn((nuhspecial_s *)w->ents[i].sp) == 0) {
                i16 *sp = (i16 *)w->ents[i].spline;
                if (sp != 0 && *sp >= 1) {
                    n = 0;
                    memset(buf, 0, 0x600);
                    InitSplinePosition(&pos, (nugspline_s *)w->ents[i].spline, 0.0f, 0);
                    if (pos.finished == 0) {
                        out = buf;
                        do {
                            if (total == 0x80) {
                                break;
                            }
                            MoveSplinePosition(&pos, 0.15f);
                            bestd = 10.0f;
                            a = 0;
                            do {
                                dir.x = NuSinApprox(a / 0x168);
                                dir.y = 0.0f;
                                dir.z = NuSinApprox(a / 0x168 + 0x4000);
                                NuVecScale(&dir, &dir, 0.4f);
                                if (NewRayCastScaleYMask(&pos.position, &dir, 0.0f, 1.0f, 0, g_unk009623b4 | g_unk00aca1f0 | 0x5f) != 0 &&
                                    NewRayCastGetImpactTerrainType() == 5) {
                                    f32 m = NuVecMag(&dir);
                                    if (m < bestd) {
                                        NuVecAdd(&dir, &pos.position, &dir);
                                        best = dir;
                                        bestd = m;
                                    }
                                }
                                a += 0x2d0000;
                            } while (a < 0x1680000);
                            if (bestd != 10.0f) {
                                *(nuvec_s *)out = best;
                                total++;
                                n++;
                                out += 3;
                            }
                        } while (pos.finished == 0);
                        if (n != 0) {
                            i32 size = n * 0xc;
                            *(u32 *)((char *)w->tbl + w->tblcount * 0x54 + 0x4c) = *mem;
                            *mem += size;
                            NuMemCpy(*(void **)((char *)w->tbl + w->tblcount * 0x54 + 0x4c), buf, size);
                            *(i32 *)((char *)w->tbl + w->tblcount * 0x54 + 0x50) = n;
                            w->tblcount++;
                        }
                    }
                    if (total == 0x80 || w->tblcount == 8) {
                        return;
                    }
                }
            }
        }
    }
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
struct WORLDINFO_s;
extern nuvec_s v001;
struct WORLDINFO_s;

// from saga-pc legoapi/climbing.cpp
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
    CLIMB_SYSTEM *system = NULL;
    if (count != 0) {
        system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
        if (system != NULL) {
            system->capacity = (u16)count;
            system->objects = (CLIMB_SLOT *)GameBufferAlloc(buffer, end, system->capacity * sizeof(CLIMB_SLOT));
        }
    }
    return system;
}

extern NUVEC v001;

struct ClimbInfo008cc840 {
    char pad0[0x10];
    f32 f10;
    char pad14[4];
    f32 f18;
    i32 f1c;
    AIPATH_s *f20;
};

struct World008cc840 {
    u8 pad00[0x440 - 0x0];
    i32 f2bf8;
    u8 pad444[0x1fd4 - 0x444];
    CLIMB_SYSTEM *climb;
    u8 pad1fd8[0x4790 - 0x1fd8];
};

void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection, struct AILOCATOR_s *locator) {
    World008cc840 *world = (World008cc840 *)world_;
    ClimbInfo008cc840 *info = (ClimbInfo008cc840 *)locator;
    if (world != 0 && world->f2bf8 != 0 && world->climb != 0) {
        if (connection != 0 && info != 0) {
            CLIMB_SLOT *object = 0;
            for (i32 i = 0; i < world->climb->count; i++) {
                if (world->climb->objects[i].connection == connection) {
                    object = &world->climb->objects[i];
                    break;
                }
            }
            if (object == 0) {
                if (world->climb->count < world->climb->capacity) {
                    object = &world->climb->objects[world->climb->count++];
                }
            }
            if (object != 0) {
                object->flags = (object->flags & ~2) | 1;
                object->connection = connection;
                object->path = info->f20;
                object->impact_x = info->f10;
                object->impact_z = info->f18;
                object->normal = v001;
                NuVecRotateY(&object->normal, &object->normal, info->f1c + 0x8000);
            }
        }
    }
}
