// from lij1 nu2api/nuportal_unk.cpp

#include "../nu2api/nucore/common.h"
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

extern "C" void __stdcall D3DXMatrixMultiply(NUMTX *result, NUMTX *left, NUMTX *right);
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct NUHGOBJ_POI {
    // size 0x50
    NUMTX matrix;
    u8 pad40[0x4];
    u8 joint_index; // 0x44
    u8 pad45[0xb];
} NUHGOBJ_POI;

typedef struct numtx_s NUMTX;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x18c];
    NUHGOBJ_POI *points; // 0x18c
    u8 pad190[0x4];
    u8 *point_index_map; // 0x194
    u8 pad198[0x2c];
} NUHGOBJ_EVAL;

void NuHGobjPOIMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix, NUMTX *joint_matrices, NUMTX *result) {
    NUHGOBJ_POI *point = &object->points[object->point_index_map[index]];
    D3DXMatrixMultiply(result, &point->matrix, &joint_matrices[point->joint_index]);
    D3DXMatrixMultiply(result, result, world_matrix);
}
