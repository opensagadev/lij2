// from lij1 gameapi/unk_0060c920.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct nuvec_s;
struct numtx_s;
void NuVecMtxTransform(struct nuvec_s *out, struct nuvec_s *v, struct numtx_s *m);

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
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

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_s NUHSPECIAL;

struct nuspecial_s {
    u8 pad00[0x50];
};

typedef struct shove_object_s {
    // size 0x18
    nuhspecial_s *special;
    NUVEC position;  // 0x4
    f32 radius;      // 0x10
    i16 platform_id; // 0x14
    u8 pad16[0x2];
} SHOVE_OBJECT;

typedef struct shove_system_s {
    // size 0x184
    SHOVE_OBJECT objects[16];
    i32 count; // 0x180
} SHOVE_SYSTEM;

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern SHOVE_SYSTEM ShoveSystem;

void FUN_008c7b70(nuhspecial_s *special, int platform_id_) {
    i16 platform_id = (i16)platform_id_;
    NUMTX *matrix;
    if (NuSpecialExistsFn(special) && ShoveSystem.count < 16) {
        ShoveSystem.objects[ShoveSystem.count].special = special;
        ShoveSystem.objects[ShoveSystem.count].platform_id = platform_id;
        NuSpecialGetRadius(special, &ShoveSystem.objects[ShoveSystem.count].position, &ShoveSystem.objects[ShoveSystem.count].radius);
        matrix = NuSpecialGetDrawMtx(special);
        NuVecMtxTransform(&ShoveSystem.objects[ShoveSystem.count].position, &ShoveSystem.objects[ShoveSystem.count].position, matrix);
        ++ShoveSystem.count;
    }
}
