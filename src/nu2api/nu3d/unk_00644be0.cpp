// from lb1 nu2api/nu3d/nutexanm_gen.cpp

#include "../nucore/nuapi_unk.h"
#include "nu3d_types.h"
extern f32 global_windscale;
extern f32 global_windspeed;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CHUNK { // size 0xc
    i32 node_count;                  // 0x0
    u32 unknown_04;                  // 0x4
    NUANIM_LEGACY_SET **curve_sets;  // 0x8
} NUANIM_LEGACY_CHUNK;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {    // size 0x10
    f32 duration;                        // 0x0
    u32 unknown_04;                      // 0x4
    i32 chunk_count;                     // 0x8
    struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

struct DwaAnimHeader {
    u32 magic;
    u16 node_count;
};

void (*Unk_CalcTimeUser_00713250(void))(NUANIM_LEGACY_HEADER *, f32, NUANIM_TIME2 *);

f32 (*Unk_CurveEvalUser_00713250(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);

// Stand-in for 0x005df160 (lives in nuanim_gen.cpp): lets the blend
// evaluators keep values in edx across the call. Unnamed namespace, not static:
// static would pass the argument in eax.
namespace {
    __declspec(noinline) int NuAnimNumNodes(void *animation) {
        DwaAnimHeader *header = (DwaAnimHeader *)animation;
        if ((header->magic & 0xffffff00) == 0x414e4900) {
            return header->node_count;
        }
        return *(short *)((unsigned char *)animation + 4);
    }
} // namespace

float NuRandFloatSeeded(unsigned int *seed);

f32 NuSinApprox(i32 angle);

static __inline f32 Unk00713f50Phase(u32 seed) {
    return NuRandFloatSeeded(&seed) * 3.142f * 2.0;
}

// A scale of one in retail: without it each halved term is stored only once.
static const f32 kWindShearScale = 1.0f;

static void WindShearComponentsPC(f32 *shear_x, f32 *shear_z, i32 wind_scale, i32 wind_speed) {
    f32 amplitude = (f32)(((f64)wind_scale / 65535.0) * global_windscale);
    f32 speed = (f32)(((f64)wind_speed / 65535.0) * global_windspeed);
    f32 random_phase = Unk00713f50Phase(wind_speed);
    f32 phase = (f32)(nuapi.unk4c * 30.0) * speed + random_phase;
    f32 sin_half = (f32)((f32)(NuSinApprox((i32)(((f32)(phase * (f64)2.1f)) * 10430.3779296875)) * 0.5) * kWindShearScale);
    f64 sin_sum = sin_half + NuSinApprox((i32)(phase * 10430.3779296875));
    *shear_x = (f32)((sin_sum + (f32)(NuSinApprox((i32)(((f32)(phase * (f64)4.2f)) * 10430.3779296875)) * 0.25)) * amplitude);
    f32 cos_half = (f32)((f32)(NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)2.3f)) * -10430.3779296875)) * 0.5) * kWindShearScale);
    f64 cos_sum = NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)1.1f)) * -10430.3779296875)) + cos_half;
    *shear_z = (f32)((cos_sum + (f32)(NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)4.4f)) * -10430.3779296875)) * 0.25)) * amplitude);
}

// from saga-pc nu2api/nu3d_includes.cpp
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed) {
    f32 shear_x;
    f32 shear_z;
    WindShearComponentsPC(&shear_x, &shear_z, wind_scale, wind_speed);
    *output = *input;
    output->m10 = input->m00 * shear_x + input->m10 + input->m20 * shear_z;
    output->m11 = input->m01 * shear_x + input->m11 + input->m21 * shear_z;
    output->m12 = input->m02 * shear_x + input->m12 + input->m22 * shear_z;
    output->m13 = shear_x * input->m03 + input->m13 + shear_z * input->m23;
}

struct Unk714f20Col {
    u32 r, g, b;
    f32 a;
};

struct Unk714f20Light {
    i32 type;
    u8 active;
    char pad5[0x1b];
    Unk714f20Col col;
    char pad30[0x10];
    f32 nearDist;
    f32 farDist;
    char pad48[0x9c - 0x48];
    f32 pos[3];
    f32 spot;
    char padac[0xe4 - 0xac];
    numtx_s mtx;
};

struct NuPostFilterGen;
extern NuPostFilterGen *g_unk029f3e08;

// stand-ins for the two in numainfilter_gen_unk.cpp: VC8 keeps ecx across them
static __declspec(noinline) i32 Unk_006ff520(void) {
    if (g_unk029f3e08 != 0) {
        return *(i32 *)((char *)g_unk029f3e08 + 0x50);
    }
    return 0;
}

static __declspec(noinline) Unk714f20Light **Unk_006ff530(void) {
    if (g_unk029f3e08 != 0) {
        return *(Unk714f20Light ***)((char *)g_unk029f3e08 + 0x4c);
    }
    return 0;
}
