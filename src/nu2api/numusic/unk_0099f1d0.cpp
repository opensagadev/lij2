// from lij1 nu2api/numusic/sfx_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
struct debris_part_header_s;
struct nuvec_s;
struct numtx_s;

static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct debris_info_s {
    u8 pad00[0x1c];
    f32 emission_period;        // 0x1c
    f32 emission_period_random; // 0x20
    u8 pad24[0x24];
    f32 momentum_base;           // 0x48
    f32 momentum_random_x;       // 0x4c
    f32 rotor_speed_x;           // 0x50
    f32 rotor_speed_y;           // 0x54
    NUVEC emitter_random_extent; // 0x58
    NUVEC emitter_velocity;      // 0x64
    u8 pad70[0x30];
    f32 gravity;           // 0xa0
    f32 particle_lifetime; // 0xa4
    u8 pada8[0xac];
    f32 max_size; // 0x154
    u8 pad158[0x158];
    struct debris_part_header_s *native_data; // 0x2b0
    f32 last_render_time;                     // 0x2b4
    u8 pad2b8[0x41];
    i8 time_group; // 0x2f9
    u8 pad2fa[0x136];
} DEBRIS_INFO;

typedef struct debris_key_s DEBRISKEY;

struct debris_key_s {
    // size 0x330
    NUMTX clip_matrix;
    NUMTX effect_orientation;  // 0x40
    NUMTX emitter_orientation; // 0x80
    u8 padc0[0xd0];
    NUVEC position; // 0x190
    u8 pad19c[0x164];

    union { // size 0x4
        f32 orientation_dirty;
        f32 clip_radius;
    }; // 0x300

    u8 pad304[0x14];
    NUVEC clip_min; // 0x318
    NUVEC clip_max; // 0x324
    u8 pad330[0x14];
};

static __inline f32 DebrisFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

#define DebrisMtxCopyPrivate(d, s) NuMtxCopyInline((f32 *)(d), (f32 *)(s))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void DebrisDrawCalculateClipBoxes(DEBRIS_INFO *effect, DEBRISKEY *key) {
    NUMTX matrix;
    f32 padding;
    f32 radius;
    NUVEC extent;
    NUVEC minimum;
    DebrisMtxCopyPrivate(&matrix, &key->effect_orientation);
    NuMtxTranslate(&matrix, &key->position);
    extent.x = (DebrisFabs(effect->emitter_velocity.x) * (effect->emission_period_random + effect->emission_period) +
                effect->momentum_random_x * effect->particle_lifetime) +
               effect->emitter_random_extent.x;
    extent.y = (DebrisFabs(effect->emitter_velocity.y) * (effect->emission_period_random + effect->emission_period) +
                (DebrisFabs(effect->momentum_base) + effect->rotor_speed_x) * effect->particle_lifetime) +
               effect->emitter_random_extent.y;
    extent.z = (DebrisFabs(effect->emitter_velocity.z) * (effect->emission_period_random + effect->emission_period) +
                effect->rotor_speed_y * effect->particle_lifetime) +
               effect->emitter_random_extent.z;
    NuVecMtxRotate(&extent, &extent, &key->emitter_orientation);
    if (extent.x < 0.0f) {
        extent.x = -extent.x;
    }
    if (extent.y < 0.0f) {
        extent.y = -extent.y;
    }
    if (extent.z < 0.0f) {
        extent.z = -extent.z;
    }
    padding = 0.0001f * effect->max_size;
    /* Rounds after each padding pass. */
    extent.x += padding;
    extent.y += padding;
    extent.z += padding;
    extent.x = (f32)(extent.x + (f64)0.2f);
    extent.y = (f32)(extent.y + (f64)0.2f);
    extent.z = (f32)(extent.z + (f64)0.2f);
    minimum.x = -extent.x;
    minimum.y = -extent.y;
    minimum.z = -extent.z;
    if (effect->gravity > 0.0f) {
        extent.y += (effect->gravity * effect->particle_lifetime) * effect->particle_lifetime;
    } else if (effect->gravity < 0.0f) {
        minimum.y += (effect->gravity * effect->particle_lifetime) * effect->particle_lifetime;
    }
    radius = MAX(MAX(extent.x, extent.z), MAX(extent.y, -minimum.y));
    key->clip_radius = radius;
    key->clip_min = minimum;
    key->clip_max = extent;
    DebrisMtxCopyPrivate(&key->clip_matrix, &matrix);
}
