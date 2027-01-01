// from lij1 nu2api/nu3d/nuanim_gen.cpp

#include "../../nu2api/nucore/common.h"
struct NUANIM_TIME2;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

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

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

typedef struct NUANIM_LEGACY_CURVE {
    u8 pad00[0x10];
} NUANIM_LEGACY_CURVE;

typedef struct numtx_s NUMTX;
typedef void (*Unk00703010JointFn)(NUMTX *matrix, void *data, void *extra);

void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

f32 (*Unk_CurveEvalUser_006e5aa0(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);
typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);
#pragma pack(push, 2)
#pragma pack(pop)
