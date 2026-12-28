// from lb1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include "gamelib/terrain_init.h"
#include <stddef.h>
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numusic/debris_types.h"
#include "edtools/edpp_unk.h"
extern debris_key_s *debkeydata;
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include <string.h>
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
extern i32 freechunkcontrolsptr;

struct DebrisKeyView {
    char pad0[0x186];
    u16 previous_particle_count;
    char pad188[6];
    u16 particle_count;
    char pad190[0x1c8 - 0x190];
    DebrisKeyView *previous;
};

extern DEBRISKEY *debris_keystack;
void DebReAlloc2(debris_key_s *key);

struct DsKey {
    char pad0[0x40];
    NUMTX effect_orientation;
    char pad80[0x100 - 0x80];
    void *chunks[32];
    char pad180[2];
    u16 effect_index;
    char pad184[4];
    i16 chunk_count;
    char pad18a[6];
    NUVEC position;
    char pad19c[0x300 - 0x19c];
    f32 dirty;
    char pad304[0x330 - 0x304];
};

struct DsCtl {
    void *chunk;
    char pad4[0xc];
    DsCtl *next;
};

struct DsEff {
    char pad0[0x2f1];
    u8 group;
    char pad2f2[0x3d0 - 0x2f2];
    i16 keys[8];
};

struct DsChunk {
    void *chunk;
    char pad4[4];
    void *key;
    NUMTX effect_orientation;
    char pad4c[0x64 - 0x4c];
};

extern DEBRIS_INFO **debtab;
struct debris_chunk_control_s;
extern debris_chunk_control_s **freechunkcontrols;
struct debris_render_chunk_s;
extern debris_render_chunk_s *ParticleChunkToRender;
extern i32 debrischunks;
extern i32 debrischunksglass;
void DebReAlloc(debris_key_s *key, i32 particle_count);

void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);

void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

void DebrisShift(NUMTX *transform) {
    i32 i;
    for (i = 0; i < maxdebkeys; ++i) {
        DsKey *key = &((DsKey *)debkeydata)[i];
        i32 slot;
        i32 found;
        i32 group;
        if (key->effect_index == 0) {
            continue;
        }
        found = 0;
        for (slot = 0; slot < 8; ++slot) {
            if (i == ((DsEff **)debtab)[(i16)key->effect_index]->keys[slot]) {
                found = 1;
                break;
            }
        }
        group = ((DsEff **)debtab)[(i16)key->effect_index]->group == 4;
        if (found) {
            if (key->chunk_count != 0) {
                i32 chunk;
                for (chunk = 0; chunk < key->chunk_count; ++chunk) {
                    DsCtl *control;
                    for (control = ((DsCtl **)debris_chunk_control_stack)[group]; control != NULL; control = control->next) {
                        if (control->chunk == key->chunks[chunk]) {
                            DsCtl **pp = &((DsCtl **)debris_chunk_control_stack)[group];
                            while (*pp != NULL) {
                                if (*pp == control) {
                                    *pp = control->next;
                                    break;
                                }
                                pp = &(*pp)->next;
                            }
                            control->next = NULL;
                            ((DsCtl **)freechunkcontrols)[--freechunkcontrolsptr] = control;
                            break;
                        }
                    }
                }
                key->chunk_count = 0;
            }
            DebReAlloc((debris_key_s *)&((DsKey *)debkeydata)[i], 0);
        } else {
            NuMtxMulR(&((DsKey *)debkeydata)[i].effect_orientation, transform, &((DsKey *)debkeydata)[i].effect_orientation);
            NuVecMtxTransform(&((DsKey *)debkeydata)[i].position, &((DsKey *)debkeydata)[i].position, transform);
            ((DsKey *)debkeydata)[i].dirty = 0.0f;
        }
    }
    for (i = 0; i < debrischunks + debrischunksglass; ++i) {
        if (((DsChunk *)ParticleChunkToRender)[i].chunk != NULL && ((DsChunk *)ParticleChunkToRender)[i].key == NULL) {
            NuMtxMulR(&((DsChunk *)ParticleChunkToRender)[i].effect_orientation, transform,
                      &((DsChunk *)ParticleChunkToRender)[i].effect_orientation);
            NuVecMtxTransform((NUVEC *)((char *)&((DsChunk *)ParticleChunkToRender)[i] + 0x4c),
                              (NUVEC *)((char *)&((DsChunk *)ParticleChunkToRender)[i] + 0x4c), transform);
        }
    }
}

struct DebEffectView {
    char pad0[0x2f2];
    u8 collision_flags;
};

struct DebKeyView2 {
    char pad0[0x182];
    i16 effect_index;
    u8 finite;
    char pad185[0x1c8 - 0x185];
    DebKeyView2 *previous;
    char pad1cc[0x32a - 0x1cc];
    i16 allocation_index;
};

struct nuvec_s;
struct NUSOUNDINFO;
extern "C" {
    extern NUSOUNDINFO *g_soundInfo;
}

void DebrisProcessAllocation(void) {
    DebrisKeyView *key = (DebrisKeyView *)debris_keystack;
    while (key != 0) {
        DebrisKeyView *next = key->previous;
        if (key->particle_count != key->previous_particle_count) {
            DebReAlloc2((debris_key_s *)key);
        }
        key = next;
    }
}

struct DebCollEntry {
    i32 key_index;
    i32 flags;
};

extern DebCollEntry *spherecolldata;
extern DebCollEntry *toruscolldata;
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index, nuvec_s *position, f32 radius, f32 scale, u8 flag);

i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, nuvec_s *position, f32 radius, f32 scale, u8 flag);
