// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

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

typedef struct numtx_s NUMTX;

struct Unk7108d0Hier {
    u8 pad00[0x198];
    i32 render_count; // 0x198
    u8 pad19c[0x68];
};

int NuHGobjRndrMtxDwa(struct NUHGOBJ_EVAL *, struct numtx_s *, int, i16 *, struct numtx_s *, struct DWA_WEIGHT_BLOCK **, int, int, int);
typedef i32 (*NuHGobjRndrMtxDwa_fn)(Unk7108d0Hier *hier, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints, void **weights,
                                    i32 flags);

struct Unk73b440Eval {
    Unk7108d0Hier *hier;
};

extern i16 g_unk00eb5bd0[];

i32 FUN_0070a0c0(Unk73b440Eval *eval, NUMTX *world, NUMTX *joints) {
    return ((NuHGobjRndrMtxDwa_fn)NuHGobjRndrMtxDwa)(eval->hier, world, eval->hier->render_count, g_unk00eb5bd0, joints, NULL, 0);
}
