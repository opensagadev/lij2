// from lij1 nu2api/numusic/sfx_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
struct nuvec_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct debris_float_key_s {
    u8 pad00[0x4];
    f32 value; // 0x4
} DEBRIS_FLOAT_KEY;

typedef struct debris_info_s {
    u8 pad00[0x2c];
    i8 generator_type; // 0x2c
    u8 pad2d[0x1b];
    f32 momentum_base;           // 0x48
    f32 momentum_random_x;       // 0x4c
    f32 rotor_speed_x;           // 0x50
    f32 rotor_speed_y;           // 0x54
    NUVEC emitter_random_extent; // 0x58
    u8 pad64[0x3c];
    f32 gravity; // 0xa0
    u8 pada4[0x10];
    f32 jib_x_amplitude; // 0xb4
    u8 padb8[0xc];
    f32 jib_y_amplitude; // 0xc4
    u8 padc8[0x88];
    f32 min_size;                    // 0x150
    f32 max_size;                    // 0x154
    DEBRIS_FLOAT_KEY width_keys[8];  // 0x158
    DEBRIS_FLOAT_KEY height_keys[8]; // 0x198
    u8 pad1d8[0x250];
    f32 scale; // 0x428
    u8 pad42c[0x4];
} DEBRIS_INFO;

void FUN_00a10e60(struct DdEffect *);
typedef void (*FUN_00a10e60_fn)(DEBRIS_INFO *);

extern struct debris_info_s **debtab;
extern i32 debinf_count;
#define DEBRIS_GENERATOR_RADIAL_ROTOR 7 /* GenDebIndexRadialRotor */
#define DEBRIS_GENERATOR_NORMAL 0
#define DEBRIS_GENERATOR_SPHEROID 8
#define DEBRIS_GENERATOR_BOUNCE_Y 9
#define DEBRIS_GENERATOR_BOUNCE_XZ 10
#define DEBRIS_GENERATOR_RADIAL 6
#define DEBRIS_GENERATOR_IMPROVED_RADIAL 11
#define DEBRIS_GENERATOR_STAR_RADIAL 12

void DebrisReScale(i32 effect_index, f32 scale) {
    DEBRIS_INFO *effect;
    i32 i;
    u8 generator;
    if (effect_index < 0 || effect_index >= debinf_count) {
        return;
    }
    effect = debtab[effect_index];
    if (effect == NULL) {
        return;
    }
    for (i = 0; i < 8; ++i) {
        effect->width_keys[i].value *= scale;
        effect->height_keys[i].value *= scale;
    }
    effect->min_size *= scale;
    effect->max_size *= scale;
    effect->momentum_base *= scale;
    effect->gravity *= scale;
    generator = (u8)effect->generator_type;
    if (generator == DEBRIS_GENERATOR_NORMAL || generator == DEBRIS_GENERATOR_SPHEROID || generator == DEBRIS_GENERATOR_BOUNCE_Y ||
        generator == DEBRIS_GENERATOR_BOUNCE_XZ) {
        effect->emitter_random_extent.x *= scale;
        effect->emitter_random_extent.y *= scale;
        effect->emitter_random_extent.z *= scale;
        effect->momentum_random_x *= scale;
        effect->rotor_speed_x *= scale;
        effect->rotor_speed_y *= scale;
    } else if (generator == DEBRIS_GENERATOR_RADIAL || generator == DEBRIS_GENERATOR_RADIAL_ROTOR ||
               generator == DEBRIS_GENERATOR_IMPROVED_RADIAL || generator == DEBRIS_GENERATOR_STAR_RADIAL) {
        effect->emitter_random_extent.x *= scale;
        effect->momentum_random_x *= scale;
    }
    effect->jib_x_amplitude *= scale;
    effect->jib_y_amplitude *= scale;
    ((FUN_00a10e60_fn)FUN_00a10e60)(effect);
}

struct DebColView {
    u8 pad00[0xcc];
    u8 col[8][8]; // 0xcc
};

void DebrisReColour(i32 index, i32 r, i32 g, i32 b) {
    if (index >= 0 && index < debinf_count) {
        DebColView *e = (DebColView *)debtab[index];
        if (e != NULL) {
            f32 fr = (f32)r / 255.0;
            f32 fg = (f32)g / 255.0;
            f32 fb = (f32)b / 255.0;
            for (i32 i = 0; i < 8; i++) {
                e->col[i][0] = (u8)(e->col[i][0] * fr);
                e->col[i][1] = (u8)(e->col[i][1] * fg);
                e->col[i][2] = (u8)(e->col[i][2] * fb);
            }
            ((FUN_00a10e60_fn)FUN_00a10e60)((DEBRIS_INFO *)e);
        }
    }
}
