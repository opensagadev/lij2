// from lij1 gameapi/edtools/edtoolsall_plain_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>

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

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;
extern i32 EdgraMaxClumps;
extern i32 edgra_page_on[8];
extern i32 edgra_page_used[8];
extern void *edgra_page_scene[8];
void NuVecRotateZ(nuvec_s *out, nuvec_s *v, i32 angle);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuMtxSetIdentity(numtx_s *m);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxScale(numtx_s *m, nuvec_s *s);
void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);

typedef struct PC_EDGRAINDIVIDUAL {
    // size 0x20
    NUVEC position;
    f32 scale;      // 0xc
    i16 rotation_z; // 0x10
    i16 rotation_y; // 0x12
    u8 pad14[0xc];
} PC_EDGRAINDIVIDUAL;

extern i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
extern PC_EDGRAINDIVIDUAL *IndGrassClumps;

struct PC_EDGRACLUMP {
    u8 pad00[0x4];
    i32 element_count; // 0x4
    NUVEC position;    // 0x8
    f32 size;          // 0x14
    f32 wind;          // 0x18
    u8 pad1c[0x8];
    i8 page;            // 0x24
    i8 area_shape;      // 0x25
    i8 distribution;    // 0x26
    i8 kind;            // 0x27
    u32 seed;           // 0x28
    f32 min_model_size; // 0x2c
    f32 max_model_size; // 0x30
    i16 rotation_z;     // 0x34
    i16 rotation_y;     // 0x36
    u8 pad38[0x8];
    i16 individual_index; // 0x40
    i8 follow_terrain;    // 0x42
    i8 follow_slope;      // 0x43
    f32 terrain_offset;   // 0x44
    NUMTX *matrices;      // 0x48
    NUVEC *vector_buffer; // 0x4c
};

extern PC_EDGRACLUMP *GrassClumps;

struct EdgraSample {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
    f32 w; // 0xc
};

extern NUMTX *edgra_page_matrix_stack[8];

static f32 FUN_009645b0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 NuFsqrt(f32 f);
u32 NuRandIntSeeded(u32 *seed);
f32 NuRandFloatSeeded(u32 *seed);
extern "C" f32 *FUN_00a19b50(f32 *out, void *pos);

void edgraCalculatePage(i8 page, i32 calculate_vectors) {
    EdgraSample samples[256];
    NUVEC offset;
    i32 clump_index;
    i32 element;
    i32 count;
    f32 height_offset;
    i32 terrain_enabled;
    i32 slope_enabled;
    NUMTX *matrix_stack;
    NUMTX *matrix;
    u32 seed;
    if (!edgra_page_used[page] || !edgra_page_scene[page] || !edgra_page_matrix_stack[page] || edgra_page_on[page]) {
        return;
    }
    matrix_stack = edgra_page_matrix_stack[page];
    for (clump_index = 0; clump_index < EdgraMaxClumps; ++clump_index) {
        if (GrassClumps[clump_index].element_count == 0 || GrassClumps[clump_index].page != page) {
            continue;
        }
        count = GrassClumps[clump_index].element_count;
        if (count <= 0) {
            continue;
        }
        height_offset = GrassClumps[clump_index].terrain_offset;
        terrain_enabled = GrassClumps[clump_index].follow_terrain;
        slope_enabled = GrassClumps[clump_index].follow_slope;
        if (GrassClumps[clump_index].kind == 1) {
            slope_enabled = 0;
        }
        if (!terrain_enabled) {
            slope_enabled = 0;
        }
        seed = GrassClumps[clump_index].seed;
        for (element = 0; element < count; ++element) {
            if (GrassClumps[clump_index].kind == 3) {
                samples[element].x =
                    IndGrassClumps[GrassClumps[clump_index].individual_index * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP + element].position.x;
                samples[element].y =
                    IndGrassClumps[GrassClumps[clump_index].individual_index * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP + element].position.y;
                samples[element].z =
                    IndGrassClumps[GrassClumps[clump_index].individual_index * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP + element].position.z;
            } else {
                switch (GrassClumps[clump_index].area_shape) {
                    case 1: {
                        i32 angle = NuRandIntSeeded(&seed) & 0xffff;
                        f32 radius = NuRandFloatSeeded(&seed) * GrassClumps[clump_index].size;
                        offset.x = FUN_009645b0(angle) * radius;
                        offset.y = 0.0f;
                        offset.z = FUN_009645b0(0x4000 + angle) * radius;
                        samples[element].w = NuFsqrt(offset.x * offset.x + offset.z * offset.z);
                        offset.x *= samples[element].w + 1.5;
                        offset.z *= samples[element].w + 1.5;
                        NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
                        NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
                        samples[element].x = offset.x;
                        samples[element].y = offset.y;
                        samples[element].z = offset.z;
                        break;
                    }
                    case 2: {
                        i32 angle = NuRandIntSeeded(&seed) & 0xffff;
                        f32 radius = NuRandFloatSeeded(&seed) * GrassClumps[clump_index].size;
                        offset.x = FUN_009645b0(angle) * radius;
                        offset.y = 0.0f;
                        offset.z = FUN_009645b0(0x4000 + angle) * radius;
                        samples[element].w = NuFsqrt(offset.x * offset.x + offset.z * offset.z);
                        NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
                        NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
                        samples[element].x = offset.x;
                        samples[element].y = offset.y;
                        samples[element].z = offset.z;
                        break;
                    }
                    case 3: {
                        offset.x = (NuRandFloatSeeded(&seed) * 2.0f - 1.0) * GrassClumps[clump_index].size;
                        offset.y = 0.0f;
                        offset.z = (NuRandFloatSeeded(&seed) * 2.0f - 1.0) * GrassClumps[clump_index].size;
                        samples[element].w = NuFsqrt(offset.x * offset.x + offset.z * offset.z);
                        NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
                        NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
                        samples[element].x = offset.x;
                        samples[element].y = offset.y;
                        samples[element].z = offset.z;
                        break;
                    }
                    case 4: {
                        i32 rows;
                        i32 columns;
                        f32 spacing_x;
                        f32 spacing_z;

                        rows = (i32)NuFsqrt((f32)count);
                        columns = (count - 1 + rows) / rows;
                        spacing_x = (GrassClumps[clump_index].size + GrassClumps[clump_index].size) / (f32)(rows - 1);
                        spacing_z = (GrassClumps[clump_index].size + GrassClumps[clump_index].size) / (f32)(columns - 1);
                        offset.x = (f32)(element / columns) * spacing_x - GrassClumps[clump_index].size;
                        offset.y = 0.0f;
                        offset.z = (f32)(element % columns) * spacing_z - GrassClumps[clump_index].size;
                        samples[element].w = NuFsqrt(offset.x * offset.x + offset.z * offset.z);
                        NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
                        NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
                        samples[element].x = offset.x;
                        samples[element].y = offset.y;
                        samples[element].z = offset.z;
                        break;
                    }
                }
            }
            samples[element].x += GrassClumps[clump_index].position.x;
            samples[element].y += GrassClumps[clump_index].position.y;
            samples[element].z += GrassClumps[clump_index].position.z;
            if (GrassClumps[clump_index].kind == 3) {
                samples[element].w =
                    IndGrassClumps[GrassClumps[clump_index].individual_index * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP + element].scale *
                    (GrassClumps[clump_index].max_model_size - GrassClumps[clump_index].min_model_size);
                samples[element].w += GrassClumps[clump_index].min_model_size;
            } else {
                switch (GrassClumps[clump_index].distribution) {
                    case 1: {
                        f32 random;

                        random = NuRandFloatSeeded(&seed) - 0.25;
                        samples[element].w = samples[element].w * 1.25;
                        samples[element].w = ((f64)1.2f - samples[element].w) + random * random;
                        samples[element].w = samples[element].w / (f64)1.7625f * GrassClumps[clump_index].max_model_size;
                        if (samples[element].w < GrassClumps[clump_index].min_model_size) {
                            samples[element].w = GrassClumps[clump_index].min_model_size;
                        }
                        break;
                    }
                    case 2:
                        samples[element].w =
                            NuRandFloatSeeded(&seed) * (GrassClumps[clump_index].max_model_size - GrassClumps[clump_index].min_model_size);
                        samples[element].w += GrassClumps[clump_index].min_model_size;
                        break;
                    case 3:
                        samples[element].w =
                            samples[element].w < GrassClumps[clump_index].size ? samples[element].w : GrassClumps[clump_index].size;
                        samples[element].w = samples[element].w / GrassClumps[clump_index].size *
                                             (GrassClumps[clump_index].max_model_size - GrassClumps[clump_index].min_model_size);
                        samples[element].w = GrassClumps[clump_index].max_model_size - samples[element].w;
                        break;
                    case 4:
                        samples[element].w =
                            samples[element].w < GrassClumps[clump_index].size ? samples[element].w : GrassClumps[clump_index].size;
                        samples[element].w = FUN_009645b0(0x4000 - (i32)(-(samples[element].w / GrassClumps[clump_index].size) * 16384.0));
                        samples[element].w =
                            samples[element].w * (GrassClumps[clump_index].max_model_size - GrassClumps[clump_index].min_model_size);
                        samples[element].w += GrassClumps[clump_index].min_model_size;
                        break;
                }
            }
        }
        matrix = matrix_stack;
        seed = GrassClumps[clump_index].seed;
        for (element = 0; element < count; ++element) {
            NUVEC position;
            NUVEC scale;

            scale.x = scale.y = scale.z = samples[element].w;
            position.x = samples[element].x;
            position.y = samples[element].y;
            position.z = samples[element].z;
            if (GrassClumps[clump_index].kind == 3) {
                if (terrain_enabled && calculate_vectors) {
                    f32 tmp[3];
                    NUVEC terrain = *(NUVEC *)FUN_00a19b50(tmp, &position);
                    GrassClumps[clump_index].vector_buffer[element] = terrain;
                }
                NuMtxSetIdentity(matrix);
                NuMtxRotateZ(
                    matrix,
                    IndGrassClumps[GrassClumps[clump_index].individual_index * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP + element].rotation_z);
                NuMtxRotateY(
                    matrix,
                    IndGrassClumps[GrassClumps[clump_index].individual_index * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP + element].rotation_y);
                if (slope_enabled) {
                    NuMtxRotateZ(matrix, (i32)GrassClumps[clump_index].vector_buffer[element].z);
                    NuMtxRotateX(matrix, (i32)GrassClumps[clump_index].vector_buffer[element].x);
                }
                NuMtxScale(matrix, &scale);
                if (terrain_enabled) {
                    position.y = height_offset + GrassClumps[clump_index].vector_buffer[element].y;
                }
                NuMtxTranslate(matrix, &position);
            } else {
                if (terrain_enabled && calculate_vectors) {
                    f32 tmp[3];
                    NUVEC terrain = *(NUVEC *)FUN_00a19b50(tmp, &position);
                    GrassClumps[clump_index].vector_buffer[element] = terrain;
                }
                NuMtxSetIdentity(matrix);
                NuMtxPreRotateY(matrix, NuRandIntSeeded(&seed) & 0xffff);
                if (slope_enabled) {
                    NuMtxRotateZ(matrix, (i32)GrassClumps[clump_index].vector_buffer[element].z);
                    NuMtxRotateX(matrix, (i32)GrassClumps[clump_index].vector_buffer[element].x);
                }
                NuMtxScale(matrix, &scale);
                if (terrain_enabled) {
                    position.y = height_offset + GrassClumps[clump_index].vector_buffer[element].y;
                }
                NuMtxTranslate(matrix, &position);
                if (GrassClumps[clump_index].kind == 1) {
                    matrix->m33 = GrassClumps[clump_index].wind * samples[element].w;
                }
            }
            ++matrix;
        }
        GrassClumps[clump_index].matrices = matrix_stack;
        matrix_stack += count;
    }
}
