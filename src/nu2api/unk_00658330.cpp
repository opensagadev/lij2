// from lij1 nu2api/numath_includes.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <float.h>
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);
extern "C" void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
i32 NuPointRelToBoundingBox(NUVEC *, NUVEC *, NUVEC *);
void NuClipXPlane(NUVEC *, NUVEC *, NUVEC *, f32 *);
void NuClipYPlane(NUVEC *, NUVEC *, NUVEC *, f32 *);
void NuClipZPlane(NUVEC *, NUVEC *, NUVEC *, f32 *);
void NuVecInvMtxTransform(NUVEC *dst, NUVEC *src, struct numtx_s *matrix);
extern "C" i32 BoundingBoxToLine(NUVEC *, NUVEC *, struct numtx_s *, NUVEC *, NUVEC *, f32, NUVEC *);

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_s {
    // size 0x40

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

struct NUVEC4;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
void NuVecInvMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecSub(NUVEC *out, NUVEC *left, NUVEC *right);
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *vector);

i32 BoundingBoxToLine(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix, NUVEC *start, NUVEC *end, f32 expansion, NUVEC *intersection) {
    NUVEC a;
    NUVEC b;
    NUVEC direction;
    NUVEC hit;
    NUVEC lo;
    NUVEC hi;
    i32 ca;
    i32 cb;
    lo.x = minimum->x - expansion;
    lo.y = minimum->y - expansion;
    lo.z = minimum->z - expansion;
    hi.x = maximum->x + expansion;
    hi.y = maximum->y + expansion;
    hi.z = maximum->z + expansion;
    NuVecInvMtxTransform(&a, start, matrix);
    ca = NuPointRelToBoundingBox(&a, &hi, &lo);
    if (!ca && !intersection) {
        return 1;
    }
    NuVecInvMtxTransform(&b, end, matrix);
    cb = NuPointRelToBoundingBox(&b, &hi, &lo);
    if (!cb && !intersection) {
        return 1;
    }
    if (!ca && !cb) {
        if (intersection) {
            intersection->z = intersection->y = intersection->x = 0.0f;
        }
        return 1;
    }
    if (ca & cb) {
        return 0;
    }
    NuVecSub(&direction, &b, &a);
    NuVecNorm(&direction, &direction);
    if (ca & 1) {
        NuClipXPlane(&hit, &a, &direction, &hi.x);
        if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    } else if (ca & 8) {
        NuClipXPlane(&hit, &a, &direction, &lo.x);
        if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    }
    if (ca & 2) {
        NuClipYPlane(&hit, &a, &direction, &hi.y);
        if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    } else if (ca & 16) {
        NuClipYPlane(&hit, &a, &direction, &lo.y);
        if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    }
    if (ca & 4) {
        NuClipZPlane(&hit, &a, &direction, &hi.z);
        if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    } else if (ca & 32) {
        NuClipZPlane(&hit, &a, &direction, &lo.z);
        if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
            if (intersection) {
                *intersection = hit;
            }
            return 1;
        }
    }
    return 0;
}

i32 NuPointRelToBoundingBox(NUVEC *point, NUVEC *maximum, NUVEC *minimum);
void NuClipXPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
void NuClipYPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
void NuClipZPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
