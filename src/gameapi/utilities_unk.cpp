// from lb1 gameapi/utilities_unk.cpp

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "emptystring_unk.h"
#include "gamelib/terrain_init.h"
#include "gamemsg_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct NuTexAnmProg;

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numath_types.h"
#include "../nu2api/numath/nutrig.h"
#include "gameapi_types.h"
#define NuFsign NuFsignStaticCopy
#include "../nu2api/numath/nuinline_unk.h"
#undef NuFsign
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "splinepos_unk.h"
// The camera position is its matrix row 3 (+0x30).
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nufile/nufpar.h"

struct USEFULMTL_s {
    u8 pad0[0x40];
    u32 filter_mode : 4; // 0x40
    u32 attrib4 : 10;
    u32 z_mode : 2;
    u32 attrib16 : 2;
    u32 attrib18 : 1;
    u32 attrib19 : 13;
};

struct DcoModel {
    u8 pad0[0x14];
    void *points_of_interest[1]; // 0x14
};

typedef struct FLOORTARGETOBJ_s {
    nuhspecial_s special; // 0x00
    f32 period;           // 0x0c
    u16 angle;            // 0x10
    u16 pad12;
} FLOORTARGETOBJ;

typedef struct FLOORTARGET_s {
    FLOORTARGETOBJ obj[2]; // 0x00
    f32 cycle;             // 0x28
    f32 timer;             // 0x2c
} FLOORTARGET;

struct NURAND_s {
    i32 value;
};
struct OPTIONSSAVE_s;

nuvec_s v100 = {1.0f};
nuvec_s v010 = {0.0f, 1.0f};
nuvec_s v001 = {0.0f, 0.0f, 1.0f};
nuvec_s g_unk0095fd38 = {1.0f, 1.0f, 1.0f};
u32 LAYER_HOVERIGNORE = 0xffffffff;
// annotated in batman/aiactions_unk.cpp (0x010964cc)
u64 CharacterMaskAll = 18446744073709551615LL;
NURAND_s GAMERAND = {0x1f3ad27f};
i32 dco_id = -1;
f32 dco_reflectcoord = 2000000.0f;
static FLOORTARGET FloorTarget = {{}, 0.5f};
i32 g_unk0095fe40 = 3;
f32 g_unk0095fe44 = 0.5f;
i32 i_temp_xrot = 0;
i16 temp_zrot = 0;
// Batman keeps these as i_temp_xrot, temp_zrot, temp_xrot; saga-pc's TCS order
// is x then z, so pairing its names by address is off by a slot.
u16 temp_xrot = 0;
char ConfigBuffer[65536] = {0};
u16 temp_yrot = 0;
nuvec_s v000 = {0};
OPTIONSSAVE_s *Game_OptionsSave = 0;
APIDEBRISSYS_s *perm_debrissys = 0;
// Saga's name; the Mac target is the static MatrixReflection_CanOverride(),
// which takes no arguments.
i32 (*MatrixReflection_CanOverrideFn)(void) = 0;
i32 texanimbits = 0;
void *dco_gcdata = 0;
DcoModel *dco_cmodel = 0;
i32 dco_reflectaxis = 0;
u16 dco_prerotatez = 0;
i32 dco_locatorposonly = 0;
i32 dco_normalize = 0;
i32 DisguiseAdjustFn = 0;
USEFULMTL_s *SolidMtl = 0;
USEFULMTL_s *SolidMtl3D = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuMtxCopyInline(f32 *dst, f32 *src);

struct Unk005ae130Vec4 {
    f32 x, y, z, w;
    Unk005ae130Vec4 &SetPoint(const NUVEC *v);
};

Unk005ae130Vec4 &Unk005ae130Vec4::SetPoint(const NUVEC *v) {
    f32 new_y = v->y;
    f32 new_z = v->z;
    x = v->x;
    y = new_y;
    z = new_z;
    w = 1.0f;
    return *this;
}

i32 qseed = 0x3039;

// from saga legoapi/core/input/qrand.cpp
i32 qrand(void) {
    qseed = qseed * 0x24cd + 1 & 0xffff;

    return qseed;
}

i32 getqseed(void) {
    return qseed;
}

struct NURAND;

struct NURAND_s;

extern "C" void srand(unsigned int seed);
void NuRandSeed(unsigned int seed);
void DebrisSetSeed(i32 seed);
void NuRandSetSeed(NURAND *rand, int seed);
void NuPartSetSeed(u32 seed);

// from saga legoapi/misc/utilities.cpp (srand48 on PC is srand)
void ResetSeeds(void) {
    srand(0);
    qseed = 0x3039;
    (*(i32 *)&GAMERAND) = 0x1f3ad27f;
    NuRandSeed(0);
    DebrisSetSeed(0);
    NuRandSetSeed(NULL, 0);
    NuPartSetSeed(0);
}

// from saga legoapi/characters/motion/move.cpp
float SeekLinearF(float current, float target, float step) {
    if (current > target) {
        current -= step;
        if (current < target) {
            current = target;
        }
    } else if (current < target) {
        current += step;
        if (current > target) {
            current = target;
        }
    }
    return current;
}

extern f32 FRAMETIME;

i32 SphereSphereOverlap(NUVEC *a, f32 radius_a, NUVEC *b, f32 radius_b) {
    f32 x = b->x - a->x;
    f32 y = b->y - a->y;
    f32 z = b->z - a->z;
    f32 radius = radius_b + radius_a;
    return x * x + y * y + z * z <= radius * radius;
}

i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float y_radius_a, nuvec_s *position_b, float radius_b,
                              float y_radius_b) {
    f32 dx = position_b->x - position_a->x;
    f32 dz = position_b->z - position_a->z;
    f32 dy = position_b->y - position_a->y;
    if (radius_a != y_radius_a || radius_b != y_radius_b) {
        dy *= (radius_b + radius_a) / (y_radius_b + y_radius_a);
    }
    f32 radius = radius_b + radius_a;
    return dx * dx + dy * dy + dz * dz <= radius * radius;
}

i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal, nuvec_s *corrected_point, float normal_offset,
                    float *distance_out) {
    NUVEC test_point;
    if (normal_offset == 0.0f) {
        test_point = *point;
    } else {
        NuVecScale(&test_point, plane_normal, normal_offset);
        NuVecAdd(&test_point, &test_point, point);
    }

    f32 distance = (test_point.x - plane_point->x) * plane_normal->x + (test_point.y - plane_point->y) * plane_normal->y +
                   (test_point.z - plane_point->z) * plane_normal->z;
    if (distance_out != NULL) {
        *distance_out = distance;
    }
    if (distance <= 0.0f) {
        if (corrected_point != NULL) {
            NuVecScale(corrected_point, plane_normal, -(distance - 0.5f));
            NuVecAdd(corrected_point, corrected_point, point);
        }
        return 1;
    }
    return 0;
}

i32 OnOrOutsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *normal) {
    return (point->x - plane_point->x) * normal->x + (point->y - plane_point->y) * normal->y + (point->z - plane_point->z) * normal->z >=
           0.0f;
}

// from saga legoapi/misc/utilities.cpp
i32 RotDiff(u16 current, u16 target) {
    i32 difference = static_cast<u32>(target) - static_cast<u32>(current);
    if (difference > 0x8000) {
        difference -= 0x10000;
    } else if (difference < -0x8000) {
        difference += 0x10000;
    }
    return difference;
}

u16 SeekRot(u16 current, u16 target, f32 rate) {
    rate = FRAMETIME * rate;
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    return (u16)(current + RotDiff(current, target) * rate);
}

u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference) {
    if (target == current) {
        return target;
    }
    i32 step = (i32)(rate * FRAMETIME);
    if (step == 0) {
        return current;
    }
    i32 diff = RotDiff(current, target);
    if (difference != NULL) {
        *difference = diff;
    }
    if (diff > 0) {
        if (diff <= step) {
            return target;
        }
        return current + step;
    }
    if (diff >= -step) {
        return target;
    }
    return current - step;
}

u16 TurnRotClockwise(u16 current, u16 target, i32 rate) {
    if (target == current) {
        return target;
    }
    rate = abs(rate);
    i32 step = (i32)(rate * FRAMETIME);
    if (step == 0) {
        return current;
    }
    i32 from = current;
    i32 to = target;
    if (to < from) {
        to += 0x10000;
    }
    if (to - from > step) {
        return from + step;
    }
    return to;
}

u16 TurnRotAntiClockwise(u16 current, u16 target, i32 rate) {
    if (target == current) {
        return target;
    }
    rate = abs(rate);
    i32 step = (i32)(rate * FRAMETIME);
    if (step == 0) {
        return current;
    }
    i32 from = current;
    i32 to = target;
    if (from < to) {
        to -= 0x10000;
    }
    if (abs(to - from) <= step) {
        return to;
    }
    return from - step;
}

f32 PushingTowardsAngle(u16 input_angle, u16 direction) {
    NUVEC input;
    NUVEC target;
    NuVecRotateY(&input, &v001, input_angle);
    NuVecRotateY(&target, &v001, direction);
    return input.x * target.x + input.z * target.z;
}

i32 RotatingSameDirection(u16 a, u16 b, u16 c) {
    NUVEC va = v100;
    NuVecRotateY(&va, &va, a);
    NUVEC vb = v100;
    NuVecRotateY(&vb, &vb, b);
    NUVEC cross_b;
    NuVecCross(&cross_b, &va, &vb);
    NUVEC vc = v100;
    NuVecRotateY(&vc, &vc, c);
    NUVEC cross_c;
    NuVecCross(&cross_c, &va, &vc);
    return (cross_b.y < 0.0f && cross_c.y < 0.0f) || (cross_b.y >= 0.0f && cross_c.y >= 0.0f);
}

void RotateGameMatrix(numtx_s *matrix, i32 order, u16 x, u16 y, u16 z) {
    switch (order) {
        case 0:
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            break;
        case 1:
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            break;
        case 2:
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            break;
        case 3:
            if (z != 0) {
                NuMtxRotateZ(matrix, z);
            }
            if (x != 0) {
                NuMtxRotateX(matrix, x);
            }
            if (y != 0) {
                NuMtxRotateY(matrix, y);
            }
            break;
    }
}

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result) {
    switch (axis) {
        case 1:
            *result = *matrix;
            result->m00 = -result->m00;
            result->m10 = -result->m10;
            result->m20 = -result->m20;
            result->m30 = plane - (result->m30 - plane);
            return 1;
        case 2:
            if (override_plane != 2000000.0f && (MatrixReflection_CanOverrideFn == NULL || MatrixReflection_CanOverrideFn() != 0)) {
                plane = override_plane;
            }
            *result = *matrix;
            result->m01 = -result->m01;
            result->m11 = -result->m11;
            result->m21 = -result->m21;
            result->m31 = plane - (result->m31 - plane);
            return 1;
        case 3:
            *result = *matrix;
            result->m02 = -result->m02;
            result->m12 = -result->m12;
            result->m22 = -result->m22;
            result->m32 = plane - (result->m32 - plane);
            return 1;
        default:
            return 0;
    }
}

void NuMtxToQuat(numtx_s *m, nuquat_s *q);
void NuQuatSlerp(nuquat_s *out, nuquat_s *from, nuquat_s *to, f32 t);
void NuQuatToMtx(nuquat_s *quat, numtx_s *out);

void QuatInterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second, f32 fraction) {
    NUQUAT a;
    NUQUAT b;
    NUQUAT interpolated;
    NuMtxToQuat(second, &b);
    NuMtxToQuat(first, &a);
    NuQuatSlerp(&interpolated, &a, &b, fraction);
    NuQuatToMtx(&interpolated, result);
}

struct CHARPLATFORM_s {
    nuhspecial_s special; // 0x00
    i16 object_id;        // 0x0c
    i16 platform_id;      // 0x0e
    GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
    i32 field_0x00;
    i32 platform_count;          // 0x04
    CHARPLATFORM_s platforms[1]; // 0x08
};

extern i32 VehicleArea;

extern "C" void PlatOnOff(i32 index, i32 enabled);
extern "C" f32 NewShadowEx(nuvec_s *position, f32 unk, f32 height_above, f32 height_below, i32 terrain_mask);

extern NUCAMERA *pNuCam;

f32 SplineLength(nugspline_s *spline, i32 closed) {
    if (spline == NULL) {
        return 0.0f;
    }
    if (spline->length < 2) {
        return 0.0f;
    }
    i32 segment_count = closed != 0 ? spline->length : spline->length - 1;
    f32 length = 0.0f;
    NUVEC *previous = spline->pts;
    for (i32 segment = 0; segment < segment_count; ++segment) {
        NUVEC *point = &spline->pts[segment == spline->length - 1 ? 0 : segment + 1];
        NUVEC difference;
        NuVecSub(&difference, point, previous);
        length += NuVecMag(&difference);
        previous = point;
    }
    return length;
}

i32 InsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1) {
    return (x - x0) * (z1 - z0) + (z - z0) * (x0 - x1) >= 0.0f;
}

// from saga-pc legoapi/utilities.cpp
i32 LineCrossedXZ(f32 ax, f32 az, f32 bx, f32 bz, f32 cx, f32 cz, f32 dx, f32 dz) {
    i32 result;
    if (!((bx - cx) * (dz - cz) + (bz - cz) * (cx - dx) >= 0.0f) && (ax - cx) * (dz - cz) + (az - cz) * (cx - dx) >= 0.0f) {
        result = 1;
        if ((bx - ax) * (cz - az) + (bz - az) * (ax - cx) >= 0.0f && (bx - dx) * (az - dz) + (bz - dz) * (dx - ax) >= 0.0f) {
            result = 2;
        }
    } else {
        result = 0;
    }
    return result;
}

// from saga-pc legoapi/utilities.cpp
i32 LineIntersectXY(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *first, NUVEC *second) {
    f32 t_numerator = (d->x - c->x) * (a->y - c->y) - (d->y - c->y) * (a->x - c->x);
    f32 t_denominator = (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
    f32 u_numerator = (b->x - a->x) * (a->y - c->y) - (b->y - a->y) * (a->x - c->x);
    f32 u_denominator = (d->y - c->y) * (b->x - a->x) - (d->x - c->x) * (b->y - a->y);
    f32 t;
    f32 u;

    if (t_numerator == 0.0f && t_denominator == 0.0f && u_numerator == 0.0f && u_denominator == 0.0f) {
        return 0;
    }
    if (t_denominator == 0.0f || u_denominator == 0.0f) {
        return 0;
    }
    t = t_numerator / t_denominator;
    u = u_numerator / u_denominator;
    if (first != NULL) {
        first->x = (b->x - a->x) * t + a->x;
        first->y = (b->y - a->y) * t + a->y;
    }
    if (second != NULL) {
        second->x = (d->x - c->x) * u + c->x;
        second->y = (d->y - c->y) * u + c->y;
    }
    return t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f;
}

static __inline f32 UtilitiesFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

extern "C" f32 NuFsign(f32 value);

f32 XZLinesClosest(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, f32 *first, f32 *second);

// from saga legoapi/misc/utilities.cpp
i32 LineIntersectSphere(NUVEC *origin, NUVEC *direction, NUVEC *center, f32 radius_squared, f32 *distance_squared) {
    NUVEC v;
    v.x = center->x - origin->x;
    v.y = center->y - origin->y;
    v.z = center->z - origin->z;
    f32 projection = direction->x * v.x + direction->y * v.y + direction->z * v.z;
    if (projection < 0.0f) {
        return 0;
    }
    f32 distance = v.x * v.x + v.y * v.y + v.z * v.z;
    projection *= projection;
    distance -= projection;
    if (distance <= radius_squared) {
        if (distance_squared != NULL) {
            *distance_squared = distance;
        }
        return 1;
    }
    return 0;
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/misc/utilities.cpp
// from saga-pc legoapi/utilities.cpp
i32 LineIntersectCircle(NUVEC *origin, NUVEC *direction, NUVEC *center, f32 radius_squared) {
    NUVEC delta;
    f32 projection;
    f32 point_squared;
    f32 projection_squared;
    f32 distance;
    delta.x = center->x - origin->x;
    delta.z = center->z - origin->z;
    projection = direction->x * delta.x + direction->z * delta.z;
    if (projection < 0.0f) {
        return 0;
    }
    point_squared = delta.x * delta.x + delta.z * delta.z;
    projection_squared = projection * projection;
    distance = point_squared - projection_squared;
    if (!(distance > radius_squared)) {
        return 1;
    }
    return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// from saga-pc legoapi/utilities.cpp
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance) {
    i32 points;
    NUVEC offset;
    NUVEC *current;
    NUVEC *next;
    f32 fraction;

    if (position == NULL || position->spline == NULL || position->spline->length <= 1) {
        return;
    }
    if (position->looping) {
        points = position->spline->length + 1;
    } else {
        points = position->spline->length;
    }
    if (position->segment >= points - 1) {
        return;
    }

    if (distance >= 0.0f) {
        if (distance > 0.0f) {
            do {
                position->distance += distance;
                if (!(position->distance >= position->segment_length)) {
                    current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
                    next = (NUVEC *)((u8 *)(position->spline)->pts +
                                     ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
                    NuVecSub(&offset, next, current);
                    fraction = position->segment_length != 0.0f ? position->distance / position->segment_length : 0.0f;
                    NuVecScale(&offset, &offset, fraction);
                    NuVecAdd(&position->position, current, &offset);
                    break;
                }
                distance = position->distance - position->segment_length;
                position->segment++;
                if (position->segment >= points - 1) {
                    if (!position->looping) {
                        position->finished = 1;
                        position->position = *((NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size));
                        position->segment--;
                        position->along = 1.0f;
                        position->distance = position->segment_length;
                        return;
                    }
                    position->segment = 0;
                }
                current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
                next = (NUVEC *)((u8 *)(position->spline)->pts +
                                 ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
                position->distance = 0.0f;
                position->segment_length = NuVecDist(next, current, &offset);
                if (distance == 0.0f) {
                    position->position = *current;
                }
            } while (distance > 0.0f);
        }
    } else if (position->segment >= 0 && distance < 0.0f) {
        do {
            position->distance += distance;
            if (!(position->distance < 0.0f)) {
                current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
                next = (NUVEC *)((u8 *)(position->spline)->pts +
                                 ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
                NuVecSub(&offset, next, current);
                fraction = position->segment_length != 0.0f ? position->distance / position->segment_length : 0.0f;
                NuVecScale(&offset, &offset, fraction);
                NuVecAdd(&position->position, current, &offset);
                break;
            }
            distance = position->distance;
            position->segment--;
            if (position->segment < 0) {
                if (!position->looping) {
                    position->finished = 1;
                    position->position = *((NUVEC *)((u8 *)(position->spline)->pts + 0 * (position->spline)->pt_size));
                    position->segment++;
                    position->along = 0.0f;
                    position->distance = 0.0f;
                    return;
                }
                position->segment = (i16)(points - 2);
            }
            current = (NUVEC *)((u8 *)(position->spline)->pts + position->segment * (position->spline)->pt_size);
            next = (NUVEC *)((u8 *)(position->spline)->pts +
                             ((position->segment + 1) % position->spline->length) * (position->spline)->pt_size);
            position->segment_length = NuVecDist(next, current, &offset);
            position->distance = position->segment_length;
            if (distance == 0.0f) {
                position->position = *next;
            }
        } while (distance < 0.0f);
    }
    fraction = position->distance / position->segment_length;
    position->along = (fraction + position->segment) / (points - 1);
}

f32 XZLinesClosest(NUVEC *a0, NUVEC *a1, NUVEC *b0, NUVEC *b1, f32 *ta, f32 *tb);

i32 OutSideSplineArea(NUVEC *position, nugspline_s *spline, NUVEC *edge_end, NUVEC *edge_start, i32 inside) {
    f32 best = 1000000000.0f;
    i32 closest_index;
    i32 count;
    i32 i;
    NUVEC closest;

    if (position == 0 || spline == 0) {
        return 0;
    }
    {
        NUVEC ray_start;
        NUVEC ray_end;
        NUVEC end;
        f32 start_y;
        f32 end_y;
        i32 intersections;
        i32 odd;
        ray_end = *position;
        ray_start = *position;
        start_y = ray_start.y;
        ray_start.y = -ray_start.z;
        ray_start.z = start_y;
        ray_end.z = ray_end.y;
        ray_end.y = 100000.0f;
        end = spline->pts[0];
        end_y = end.y;
        end.y = -end.z;
        end.z = end_y;
        intersections = 0;
        for (i = 1; i < spline->length; ++i) {
            NUVEC start = end;
            f32 next_y;
            end = spline->pts[i];
            next_y = end.y;
            end.y = -end.z;
            end.z = next_y;
            intersections += LineIntersectXY(&ray_start, &ray_end, &start, &end, 0, 0);
        }
        odd = intersections & 1;
        if (inside == 0) {
            if (odd != 0) {
                return 0;
            }
        } else if (odd == 0) {
            return 0;
        }
    }
    closest_index = 0;
    closest = spline->pts[0];
    count = spline->length;
    for (i = 0; i < count - 1; ++i) {
        NUVEC point = spline->pts[i];
        NUVEC delta;
        f32 distance;
        delta.x = point.x - position->x;
        delta.z = point.z - position->z;
        distance = delta.x * delta.x + delta.z * delta.z;
        if (distance < best) {
            closest = point;
            closest_index = i;
            best = distance;
        }
    }
    {
        NUVEC next_point;
        NUVEC previous_point;
        NUVEC start_point;
        i32 previous;
        i32 next;
        NUVEC to_next;
        NUVEC to_previous;
        f32 next_distance;
        f32 previous_distance;
        if (closest_index == 0) {
            next = closest_index + 1;
            previous = count - 2;
        } else if (closest_index == count - 2) {
            next = 0;
            previous = count - 3;
        } else {
            next = closest_index + 1;
            previous = closest_index - 1;
        }
        next_point = spline->pts[next];
        previous_point = spline->pts[previous];
        to_next.x = next_point.x - position->x;
        to_next.z = next_point.z - position->z;
        to_previous.x = previous_point.x - position->x;
        to_previous.z = previous_point.z - position->z;
        next_distance = to_next.x * to_next.x + to_next.z * to_next.z;
        previous_distance = to_previous.x * to_previous.x + to_previous.z * to_previous.z;
        if (next_distance < previous_distance) {
            start_point = closest;
            closest = next_point;
        } else {
            start_point = previous_point;
        }
        if (edge_end != 0) {
            *edge_end = closest;
        }
        if (edge_start != 0) {
            *edge_start = start_point;
        }
    }
    return 1;
}

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
// Names after saga (0x737910, 0x72d910).
void NuAnimData2CalcMatrix(i32 a, i32 b, f32 c, i32 d, i32 e);
void NuSpecialUpdate(nuhspecial_s *special);

// from saga-pc legoapi/utilities.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
void *GameBufferAlloc(union variptr_u *, union variptr_u *, int);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

void *GameBufferAlloc(union variptr_u *buf_, union variptr_u *end_, int size_) {
    VARIPTR *buf = (VARIPTR *)buf_;
    VARIPTR *end = (VARIPTR *)end_;
    u32 size = (u32)size_;
    void *ptr = NULL;

    if (buf != NULL && end != NULL && buf->addr + size < end->addr) {
        ptr = (void *)((buf->addr + 3) & ~3u);
        buf->addr = ((buf->addr + 3) & ~3u) + size;
    }
    if (ptr != NULL) {
        memset(ptr, 0, size);
    }
    return ptr;
}

void EvalAnim(nuhspecial_s *special, float frame, numtx_s *matrix, i32 include_instance_translation) {
    if (special == NULL) {
        return;
    }
    if (matrix == NULL) {
        return;
    }
    nuinstanim_s *instance_animation = NuSpecialGetInstAnim(special);
    if (instance_animation != NULL) {
        void *animation = special->scene->instance_animation_data[instance_animation->anim_ix];
        if (animation != NULL) {
            NuAnimData2CalcMatrix((i32)animation, 0, frame, (i32)matrix, 0);
            if (include_instance_translation != 0) {
                numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
                if (instance_matrix != NULL) {
                    matrix->m30 += instance_matrix->m30;
                    matrix->m31 += instance_matrix->m31;
                    matrix->m32 += instance_matrix->m32;
                }
            }
            return;
        }
    } else if (include_instance_translation != 0) {
        numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
        if (instance_matrix != NULL) {
            *matrix = *instance_matrix;
            return;
        }
    }
    NuMtxSetIdentity(matrix);
}

void EvalAnim2(nuhspecial_s *special, float frame) {
    nuinstanim_s *instance_animation = NuSpecialGetInstAnim(special);
    if (instance_animation == NULL) {
        return;
    }
    nugscn_s *scene = special->scene;
    void *animation = scene->instance_animation_data[instance_animation->anim_ix];
    if (animation == NULL || instance_animation->prev_eval_time == frame) {
        return;
    }
    numtx_s *instance_matrix = NuSpecialGetInstanceMtx(special);
    NuAnimData2CalcMatrix((i32)animation, 0, frame, (i32)&instance_animation->mtx, 0);
    instance_animation->prev_eval_time = frame;
    i32 instance_index = instance_animation - scene->instance_animations;
    scene->instance_animation_matrices[instance_index] = instance_animation->mtx;
    instance_animation->mtx.m30 += instance_matrix->m30;
    instance_animation->mtx.m31 += instance_matrix->m31;
    instance_animation->mtx.m32 += instance_matrix->m32;
    NuSpecialUpdate(special);
}

int NuSpecialExistsFn(nuhspecial_s *sp);

void SetAnimFrame(nuhspecial_s *special, f32 frame) {
    numtx_s matrix;
    nuinstanim_s *instance_animation;
    f32 **animation;
    numtx_s *instance_matrix;
    f32 end_frame;
    if (NuSpecialExistsFn(special) == 0) {
        return;
    }
    NuMtxSetIdentity(&matrix);
    instance_animation = NuSpecialGetInstAnim(special);
    if (instance_animation == NULL) {
        return;
    }
    if (special->scene->instance_animation_data[instance_animation->anim_ix] == NULL) {
        return;
    }
    animation = (f32 **)&special->scene->instance_animation_data[instance_animation->anim_ix];
    // The animation data starts with its end frame.
    end_frame = **animation;
    if ((f64)frame == 1000000000.0) {
        frame = end_frame;
    }
    if (!(frame >= 1.0f && frame <= end_frame)) {
        return;
    }
    if (*animation != NULL) {
        NuAnimData2CalcMatrix((i32)(*animation), 0, frame, (i32)&matrix, 0);
    }
    instance_animation->mtx = matrix;
    instance_matrix = NuSpecialGetInstanceMtx(special);
    instance_animation->mtx.m30 = instance_matrix->m30;
    instance_animation->mtx.m31 = instance_matrix->m31;
    instance_animation->mtx.m32 = instance_matrix->m32;
    instance_animation->ltime = frame;
}

// Name after saga (0x72c7f0).
f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

f32 NuSpecialGetAnimPos(nuhspecial_s *special) {
    f32 position = 0.0f;
    nuinstanim_s *animation = NuSpecialGetInstAnim(special);
    if (animation != NULL && special->scene->instance_animation_data[animation->anim_ix] != NULL) {
        f32 end_frame = NuSpecialGetAnimEndFrame(special);
        position = (animation->ltime - 1.0f) / (end_frame - 1.0f);
        if (position < 0.0f) {
            position = 0.0f;
        } else if (position > 1.0f) {
            position = 1.0f;
        }
    }
    return position;
}

struct numtl_s;
// Name after saga (0x71af80).
void NuRndrRect2di(i32 x, i32 y, i32 width, i32 height, u32 colour, void *material);

void DrawRectRGBA(float x, float y, float width, float height, u32 colour, numtl_s *material, i32 alignment, float scale) {
    width = width * scale;
    height = height * scale;
    i32 rect_width = (i32)(width * 10240.0f * 0.5f);
    i32 rect_height = (i32)(height * 3584.0f * 0.5f);
    if ((alignment & 5) == 4) {
        y += height;
    } else if ((alignment & 5) == 0) {
        y += height * 0.5f;
    }
    alignment &= 10;
    if (alignment == 8) {
        x -= width;
    } else if (alignment == 0) {
        x -= width * 0.5f;
    }
    NuRndrRect2di((i32)((x + 1.0f) * 0.5f * 10240.0f), (i32)((2.0f - (y + 1.0f)) * 0.5f * 3584.0f), rect_width, rect_height, colour,
                  material);
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
// Names after saga (0x7163a0, 0x6edd70).
numtx_s *NuCameraGetMtx(void);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
// Name after saga (0x7121a0).
NuTexAnmProg *NuTexAnimProgReadScript(char *path, variptr_u *buffer, variptr_u end, i32 fps);

extern variptr_u permbuffer_ptr;

extern f32 DEFAULTFPS;

// Name after saga (0x712c70).
void NuTexAnimSetSignals(u32 signals);

void SetTexAnimSignals(void) {
    NuTexAnimSetSignals(texanimbits);
}

extern f32 PANEL3DMULX;

extern f32 PANEL3DMULY;

// Names after saga (0x727d90, 0x727dd0).
numtl_s *NuMtlCreate(i32 count);
numtl_s *NuMtlCreate3D(i32 count);
void NuMtlUpdate(numtl_s *mtl);

struct DcoLevel {
    u8 pad0[0xd0];
    f32 reflection_y; // 0xd0
};

struct DcoObject {
    u8 pad0[0x50];
    DcoModel *model; // 0x50
    u8 pad54[0x1548 - 0x54];
    f32 reflection_height; // 0x1548
    u8 pad154c[0x15c3 - 0x154c];
    u8 reflection_enabled; // 0x15c3
};

struct DcoObjTab {
    u8 pad0;
    u8 use_alpha;
    u8 pad2[6];
};

struct DcoCutScene {
    u8 pad0[8];
    i16 object_id;
};
struct LEVELOBJECT;
extern LEVELOBJECT *ObjTabList;
extern DcoCutScene *CutSceneSys;
void NuMtxPreRotateZ(numtx_s *m, u32 angle);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

struct Unk5b1ec0Ent {
    NUVEC pos;
    f32 pad[13];
};

struct Unk5b1ec0Tab {
    char pad0[0x14];
    i32 present[20];
};

struct Unk5b1ec0Area {
    char pad0[0xb8];
    f32 fb8;
};

struct Unk5b1ec0Obj {
    char pad0[0x50];
    Unk5b1ec0Tab *tab;
    char pad54[0x60 - 0x54];
    f32 f60;
    char pad64[0x84 - 0x64];
    f32 f84;
    char pad88[0xa8 - 0x88];
    f32 fa8;
    char padac[0x190 - 0xac];
    f32 f190;
    char pad194[4];
    f32 f198;
    char pad19c[0x9db - 0x19c];
    i8 b9db;
    char pad9dc[0xbc8 - 0x9dc];
    Unk5b1ec0Ent ents[20];
    char pad10c8[0x1158 - 0x10c8];
    Unk5b1ec0Obj *f1158;
    char pad115c[0x1310 - 0x115c];
    u8 b1310;
    char pad1311[0x1528 - 0x1311];
    f32 f1528;
};

extern ADDGAMEMSG AddGameMsg_Default;
extern i32 g_unk009604c0;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

extern i32 BonusArea;

u64 Cheats_CheckFlags(u64 flags);

extern nugscn_s *things_scene;

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// from saga-pc legoapi/utilities.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
struct numtl_s;
struct nudisplay_list_s;

typedef struct nudisplaylist_sTcs {
    // size 0x44
    struct nudisplay_list_s *scene;
    u8 pad04[0x40];
} NUDISPLAYLIST;

struct nudisplaylist_sTcs;

typedef struct numtlattrib_s {
    // size 0x8

    union { // size 0x4

        struct {                   // size 0x4
            u32 alpha_mode : 4;    // 0x0:0
            u32 filter_mode : 2;   // 0x0:4
            u32 mip_mode : 2;      // 0x0:6
            u32 u_address : 2;     // 0x0:8
            u32 v_address : 2;     // 0x0:10
            u32 cull_mode : 2;     // 0x0:12
            u32 z_mode : 2;        // 0x0:14
            u32 lighting : 2;      // 0x0:16
            u32 vertex_colour : 1; // 0x0:18
            u32 alpha_write : 1;   // 0x0:19
            u32 alpha_test : 3;    // 0x0:20
            u32 alpha_ref : 8;     // 0x0:23 alpha test reference
        };

        u32 word;
    }; // 0x0

    u8 pad04[0x4];
} NUMTLATTRIB;

typedef struct numtl_s {
    u8 pad00[0x3c];
    struct nudisplaylist_sTcs *display_list; // 0x3c
    NUMTLATTRIB attribs;                     // 0x40
    u8 pad48[0x27c];
} NUMTL;

typedef NUMTL *(*NuMtlCreate_fn_7c3bf0)(i32);
typedef NUMTL *(*NuMtlCreate3D_fn_7c3bf0)(i32);
typedef void (*NuMtlUpdate_fn_7c3bf0)(NUMTL *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct nudisplay_list_s {
    u8 pad00[0x90];
} NUDISPLAY_LIST;

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" NUMTL *ZipUpLineMaterial;
extern "C" void CreateUsefulMaterials(void);
extern NUMTL *ZipUpLineMaterial;

void CreateUsefulMaterials(void) {
    (*(NUMTL **)&SolidMtl) = ((NuMtlCreate_fn_7c3bf0)NuMtlCreate)(1);
    (*(NUMTL **)&SolidMtl)->attribs.word &= 0xffff3fffu;
    (*(NUMTL **)&SolidMtl)->attribs.word &= 0xfffffff0u;
    (*(NUMTL **)&SolidMtl)->attribs.word |= 0x40000u;
    ((NuMtlUpdate_fn_7c3bf0)NuMtlUpdate)((*(NUMTL **)&SolidMtl));
    ZipUpLineMaterial = ((NuMtlCreate3D_fn_7c3bf0)NuMtlCreate3D)(1);
    ZipUpLineMaterial->attribs.word &= 0xffff3fffu;
    ZipUpLineMaterial->attribs.word &= 0xfffffff0u;
    ZipUpLineMaterial->attribs.word |= 0x40000u;
    ((NuMtlUpdate_fn_7c3bf0)NuMtlUpdate)(ZipUpLineMaterial);
}

void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2, f32 cycle) {
    if (name != NULL) {
        NuSpecialFind(things_scene, &FloorTarget.obj[0].special, name, 1);
        FloorTarget.obj[0].period = period;
        FloorTarget.obj[0].angle = qrand();
    } else {
        memset(&FloorTarget.obj[0], 0, sizeof(FLOORTARGETOBJ));
    }
    if (name2 != NULL) {
        NuSpecialFind(things_scene, &FloorTarget.obj[1].special, name2, 1);
        FloorTarget.obj[1].period = period2;
        FloorTarget.obj[1].angle = qrand();
    } else {
        memset(&FloorTarget.obj[1], 0, sizeof(FLOORTARGETOBJ));
    }
    if (cycle > 0.0f) {
        FloorTarget.cycle = cycle;
    }
    FloorTarget.timer = 0.0f;
}

void FloorTarget_Update(void) {
    for (i32 i = 0; i < 2; i++) {
        if (FloorTarget.obj[i].period != 0.0f) {
            FloorTarget.obj[i].angle += (u16)((1.0f / FloorTarget.obj[i].period) * 65536.0f * FRAMETIME);
        }
    }
    FloorTarget.timer += FRAMETIME;
    if (FRAMETIME > 0.0f) {
        while (FloorTarget.timer > FloorTarget.cycle) {
            FloorTarget.timer -= FloorTarget.cycle;
        }
    }
}

// Only the position, the colour and the 0x24 stride are known.
struct nuvtx_tc1_s {
    nuvec_s pnt; // 0x00
    u32 pad0c[(0x18 - 0xc) / 4];
    i32 colour; // 0x18
    u32 pad1c[(0x24 - 0x1c) / 4];
};

i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);

extern "C" void NuRndrCurve(f32 *points, i32 count, i32 a, f32 b, f32 c, numtl_s *material, u32 colour, f32 d);

extern variptr_u permbuffer_end;
extern void *things_terrain;

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" void edbitsRegisterThingsScene(struct nugscn_s *scene);
extern "C" void terrainpickupinit(char *path, void **terrain);

u8 StreakTimeCharFromFloat(f32 time) {
    if (time < 0.0f) {
        time = 0.0f;
    } else if (time > 1.0f) {
        time = 1.0f;
    }
    return (u8)(time * 128.0f);
}

f32 StreakTimeFloatFromChar(u8 time) {
    return time * 0.0078125f;
}

extern TERRSURFACE_s SurfaceTypes[32];

extern f32 g_unk009ca98c;

extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);

void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);

// from lij1 gameapi/unk_005e27d0.cpp
#include <xmmintrin.h>
struct numtl_s;
typedef void *(*GIZMOALLOCATEPROGRESSDATAFN)(VARIPTR *buffer, VARIPTR *buffer_end);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct numtx_sLij1 {
    u8 pad00[0x40];
} NUMTXLij1;

struct Unk5e2ae0Mtl {
    u8 pad00[0x40];
    u32 flags40; // 0x40
    u8 pad44[0x2c];
    f32 f70; // 0x70
    i16 s74; // 0x74
    u8 pad76[0x2];
};

extern Unk5e2ae0Mtl *g_unk010598b0;
struct numtl_s;
extern "C" i32 NuTexRead(char *path, VARIPTR *buffer, void *tex);

struct numtx_s;

extern f32 g_unk00ec74b8;
extern f32 g_unk00ec74bc;
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

f32 FUN_007c40e0(f32 t, f32 a) {
    if (t > 0.0f) {
        f32 total = g_unk00ec74b8 + (g_unk00ec74b8 + a) + g_unk00ec74bc;
        if (total > t) {
            if (t < g_unk00ec74b8) {
                return t / g_unk00ec74b8;
            }
            f32 u = g_unk00ec74b8 + a;
            if (u > t) {
                return 1.0f;
            }
            f32 v = u + g_unk00ec74b8;
            if (v > t) {
                return 1.0f - (t - u) / (v - u);
            }
        }
    }
    return 0.0f;
}

void FUN_007c4250(char *name, VARIPTR *buffer, void **tex) {
    char path[0x40] = "stuff\\";
    g_unk010598b0 = 0;
    if (name != 0) {
        NuStrCat(path, name);
        buffer->addr = (buffer->addr + 0xf) & ~0xf;
        i32 id = NuTexRead(path, buffer, *tex);
        if (id == 0) {
            g_unk010598b0 = 0;
            return;
        }
        g_unk010598b0 = (Unk5e2ae0Mtl *)NuMtlCreate3D(1);
        g_unk010598b0->flags40 &= 0xfffffcff;
        g_unk010598b0->flags40 &= 0xfffff3ff;
        g_unk010598b0->f70 = 1.0f;
        g_unk010598b0->flags40 &= 0xffff3fff;
        g_unk010598b0->flags40 &= 0xfffffff0;
        g_unk010598b0->flags40 = (g_unk010598b0->flags40 & 0xffffffdf) | 0x10;
        g_unk010598b0->flags40 &= 0xfffcffff;
        g_unk010598b0->s74 = (i16)id;
        NuMtlUpdate((numtl_s *)g_unk010598b0);
    }
}

// from lij1 legoapi/utilities.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct numtx_sLij1_7c4ba0;

typedef struct NUVEC4 { // size 0x10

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

typedef struct numtx_sLij1_7c4ba0 { // size 0x40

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
} NUMTXLij1_7c4ba0;

struct NUVEC4;
extern "C" void CalculateInterceptVector(NUVEC *, NUVEC *, NUVEC *, f32, NUVEC *, NUVEC *);

static f32 UtilitiesFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// from saga-pc nu2api/nufloat_pc.cpp
#include <float.h>
extern "C" f32 FUN_007c43b0(f32 a, f32 b);

f32 FUN_007c43b0(f32 a, f32 b) {
    return a > b ? a : b;
}

void FUN_007c4ba0(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate) {
    f32 blend;

    blend = rate * FRAMETIME;
    if ((f32)(blend - 1.0) >= 0.0f) {
        blend = 1.0f;
    }
    result->x = current->x + (target->x - current->x) * blend;
    result->y = current->y + (target->y - current->y) * blend;
    result->z = current->z + (target->z - current->z) * blend;
}

// from saga-pc legoapi/utilities.cpp
#include <new>
typedef void (*NuVecRotateX_fn_7c4ca0)(NUVEC *out, NUVEC *input, NUANG angle);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
void FindAnglesZX(NUVEC *, u16 *, u16 *);
extern u16 temp_xrot;
extern "C" NUANG FUN_007c4700(f32 dx, f32 dy);

void FindAnglesZX(NUVEC *normal, u16 *x_rotation, u16 *z_rotation) {
    u16 x_angle = (u16)FUN_007c4700(normal->z, normal->y);
    NUVEC rotated;
    u16 z_angle;

    if (x_rotation != NULL) {
        *x_rotation = x_angle;
    }
    temp_xrot = x_angle;
    ((NuVecRotateX_fn_7c4ca0)NuVecRotateX)(&rotated, normal, 0 - x_angle);
    z_angle = (u16)FUN_007c4700(rotated.x, rotated.y);
    if (z_rotation != NULL) {
        *z_rotation = (u16)-z_angle;
    }
    (*(u16 *)&(*(i16 *)&temp_zrot)) = (u16)-z_angle;
}

// from saga-pc legoapi/utilities.cpp
typedef void (*NuVecRotateY_fn_7c4e40)(NUVEC *out, NUVEC *input, NUANG angle);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void GetRotationAngles(NUVEC *, u16 *, u16 *);
extern "C" NUANG FUN_007c4700(f32 dx, f32 dy);

extern "C" void GetRotationAngles(NUVEC *direction, u16 *x_rotation, u16 *y_rotation) {
    NUVEC rotated;
    NUVEC copy = *direction;
    u16 y_angle = (u16)-FUN_007c4700(copy.z, copy.x);
    ((NuVecRotateY_fn_7c4e40)NuVecRotateY)(&rotated, &copy, -y_angle);
    *x_rotation = (u16)-FUN_007c4700(rotated.x, rotated.y);
    *y_rotation = y_angle;
}

extern "C" void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity, f32 speed, NUVEC *direction, NUVEC *intercept) {
    NUVEC prediction = *target;
    i32 i;
    for (i = 0; i < 3; ++i) {
        f32 distance;
        f32 time;
        NuVecSub(direction, &prediction, origin);
        distance = NuVecMag(direction);
        time = UtilitiesFdiv(distance, speed);
        NuVecAddScale(&prediction, target, velocity, time);
    }
    NuVecSub(direction, &prediction, origin);
    if (intercept != NULL) {
        *intercept = prediction;
    }
}

extern "C" void InterpolateRotationMatrix(NUMTXLij1_7c4ba0 *result, NUMTXLij1_7c4ba0 *first, NUMTXLij1_7c4ba0 *second, float fraction) {
    FUN_007c4ba0(((NUVEC *)&((result)[0].m00)), ((NUVEC *)&((first)[0].m00)), ((NUVEC *)&((second)[0].m00)), fraction);
    FUN_007c4ba0(((NUVEC *)&((result)[0].m10)), ((NUVEC *)&((first)[0].m10)), ((NUVEC *)&((second)[0].m10)), fraction);
    FUN_007c4ba0(((NUVEC *)&((result)[0].m20)), ((NUVEC *)&((first)[0].m20)), ((NUVEC *)&((second)[0].m20)), fraction);
    NuVecNorm(((NUVEC *)&((result)[0].m00)), ((NUVEC *)&((result)[0].m00)));
    NuVecNorm(((NUVEC *)&((result)[0].m10)), ((NUVEC *)&((result)[0].m10)));
    NuVecNorm(((NUVEC *)&((result)[0].m20)), ((NUVEC *)&((result)[0].m20)));
}

// from lij1 nu2api/nu3d/unk_00705050.cpp
#include <stdio.h>
struct numtx_s;
typedef void (*Unk00703010RootFn)(NUMTX *matrix, void *dataLij1_7c5340, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);

extern "C" void NuMtxCalcCheapFaceY(NUMTX *m, NUVEC *position) {
    NUMTX *view = &vmtx;
    NUVEC right;
    NUVEC forward;

    right.x = -view->m00;
    right.y = 0.0f;
    right.z = -view->m20;
    NuVecNorm(&right, &right);
    m->m00 = right.x;
    m->m01 = right.y;
    m->m02 = right.z;
    m->m10 = 0.0f;
    m->m11 = 1.0f;
    m->m12 = 0.0f;
    forward.x = -view->m02;
    forward.y = 0.0f;
    forward.z = -view->m22;
    NuVecNorm(&forward, &forward);
    m->m20 = forward.x;
    m->m21 = forward.y;
    m->m22 = forward.z;
    m->m23 = 0.0f;
    m->m13 = 0.0f;
    m->m03 = 0.0f;
    m->m33 = 1.0f;
    m->m30 = position->x;
    m->m31 = position->y;
    m->m32 = position->z;
}

// from lij1 legoapi/utilities.cpp
struct numtx_sLij1_7c5560;

typedef struct NUVEC4Lij1_7c5560 {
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
} NUVEC4Lij1_7c5560;

typedef struct numtx_sLij1_7c5560 {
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

        NUVEC4Lij1_7c5560 rows[4];
    }; // 0x00
} NUMTXLij1_7c5560;

struct nucamera_sLij1_7c5560;
struct NUVEC4Lij1_7c5560;

typedef struct nucamera_sLij1_7c5560 {
    // size 0x78
    NUMTXLij1_7c5560 mtx;
    u8 pad40[0x38];
} NUCAMERALij1_7c5560;

extern unsigned char *g_unk01059d1c;

// from saga-pc legoapi/utilities.cpp
#include <new>
struct WORLDINFO_sTcs;
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x28];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad50[0x1ca4];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 pad1d00[0x1d8];
    i16 level_object_index; // 0x1ed8
    u8 pad1eda[0xf6];
    struct characterdata_s *character_data; // 0x1fd0
} GAMEOBJECT;

extern i32 VehicleArea;
typedef struct CHARPLATFORMSYS_sTcs CHARPLATFORMSYS_sTcs;
typedef struct CHARPLATFORM_sTcs CHARPLATFORM_sTcs;

struct CHARPLATFORM_sTcs {
    u8 pad00[0x10];
    struct gameobject_s *object; // 0x10
    u8 pad14[0x4];
};

struct CHARPLATFORMSYS_sTcs {
    u8 pad00[0x4];
    i32 platform_count; // 0x4
    u8 pad08[0x4];
    struct CHARPLATFORM_sTcs platforms[1]; // 0xc
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x28];
    f32 hover_height; // 0x28
    u8 pad2c[0xf4];
} PLAYERCHARACTERCONFIG;

typedef struct characterdata_s {
    u8 pad00[0x2c];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0x1c];
} CHARACTERDATA;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x2adc];
    struct CHARPLATFORMSYS_sTcs *shadow_platform_list; // 0x2adc
    u8 pad2ae0[0x26cc];
} WORLDINFO;

extern "C" WORLDINFO *WorldInfo_CurrentlyActiveTcs(void);
float GameShadow(struct GameObject_s *, struct nuvec_s *, float, int);
extern "C" f32 NewShadowEx(NUVEC *position, f32 unused, f32 height_above, f32 roof_range, i32 mask);
extern "C" void PlatOnOff(i32 platform_index, i32 enabled);
extern u32 LAYER_HOVERIGNORE;

f32 GameShadow(struct GameObject_s *object_, struct nuvec_s *position_, f32 probe, i32 mask) {
    GAMEOBJECT *object = (GAMEOBJECT *)object_;
    NUVEC *position = (NUVEC *)position_;
    i32 handles[16];
    i32 handle_count = 0;
    i32 i;
    f32 height;

    if (object != NULL) {
        WORLDINFO *world = WorldInfo_CurrentlyActiveTcs();
        if (object->level_object_index != -1) {
            handles[handle_count++] = object->level_object_index;
        }
        if (world != NULL && world->shadow_platform_list != NULL && VehicleArea == 0 &&
            (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
            CHARPLATFORMSYS_sTcs *list = world->shadow_platform_list;
            for (i = 0; i < list->platform_count; ++i) {
                if (list->platforms[i].object != NULL) {
                    handles[handle_count++] = list->platforms[i].object->level_object_index;
                }
            }
        }
        for (i = 0; i < handle_count; ++i) {
            PlatOnOff(handles[i], 0);
        }
        if (LAYER_HOVERIGNORE != 0xffffffffu && object->character_data->game_character->hover_height == 0.0f) {
            mask &= (i32)~LAYER_HOVERIGNORE;
        }
    }

    height = NewShadowEx(position, 0.0f, probe, probe, mask);
    if (object != NULL && object->level_object_index != -1) {
        PlatOnOff(object->level_object_index, 1);
    }
    for (i = 0; i < handle_count; ++i) {
        PlatOnOff(handles[i], 1);
    }
    return height;
}

f32 BlobShadowFade(NUVEC *position, f32 fade_start, f32 fade_end, f32 alpha) {
    NUVEC delta;
    f32 distance_squared;
    if (alpha <= 0.0f) {
        return 0.0f;
    }
    NuVecSub(&delta, position, &(*(struct nucamera_sLij1_7c5560 **)&g_unk01059d1c)->mtx.translation);
    distance_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (distance_squared < fade_end * fade_end) {
        if (distance_squared > fade_start * fade_start) {
            return (1.0f - (NuFsqrt(distance_squared) - fade_start) / (fade_end - fade_start)) * alpha;
        }
        return alpha;
    }
    return 0.0f;
}

// from lij1 legoapi/utilities.cpp
f32 NuVecXZDist(NUVEC *, NUVEC *, NUVEC *);
static f32 UtilitiesFabs(f32 value);

// from lij1 legoapi/utilities.cpp
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" NUANG FUN_007c4700(f32 dx, f32 dy);
f32 NuSinApproxLb1(i32 angle);

static f32 NuCosApproxLb1(i32 angle) {
    return NuSinApproxLb1(angle + 0x4000);
}

f32 RatioAlongLineXZ(nuvec_s *point, nuvec_s *start, nuvec_s *end) {
    f32 dx = end->x - start->x;
    f32 dz = end->z - start->z;
    u16 angle = -FUN_007c4700(dx, dz);
    f32 sine = NuSinApproxLb1(angle);
    f32 cosine = NuCosApproxLb1(angle);
    f32 along = (point->z - start->z) * cosine - (point->x - start->x) * sine;
    if (along <= 0.0f) {
        return 0.0f;
    }
    f32 length = dz * cosine - dx * sine;
    if (along >= length) {
        return 1.0f;
    }
    return along / length;
}

static f32 NuSinApproxLb1(i32 angle) {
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

// from lij1 legoapi/utilities.cpp
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 XZLinesIntersect(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, float *first, float *second);
extern "C" f32 FUN_0061d530(f32 value);
extern "C" NUANG NuAtan2DLb1(f32 dx, f32 dy);
static f32 UtilitiesFabs(f32 value);

i32 XZLinesIntersect(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, float *first, float *second) {
    i32 angle;
    NUVEC ac;
    NUVEC bc;
    NUVEC ca;
    NUVEC da;
    NUVEC direction;
    NuVecSub(&direction, b, a);
    angle = NuAtan2DLb1(direction.x, direction.z);
    NuVecSub(&ca, c, a);
    NuVecRotateY(&ca, &ca, -angle);
    NuVecSub(&da, d, a);
    NuVecRotateY(&da, &da, -angle);
    if (FUN_0061d530(ca.x) != FUN_0061d530(da.x)) {
        NuVecSub(&direction, d, c);
        angle = NuAtan2DLb1(direction.x, direction.z);
        NuVecSub(&ac, a, c);
        NuVecRotateY(&ac, &ac, -angle);
        NuVecSub(&bc, b, c);
        NuVecRotateY(&bc, &bc, -angle);
        if (FUN_0061d530(ac.x) != FUN_0061d530(bc.x)) {
            if (first != NULL) {
                *first = UtilitiesFabs(ac.x) / (UtilitiesFabs(ac.x) + UtilitiesFabs(bc.x));
            }
            if (second != NULL) {
                *second = UtilitiesFabs(ca.x) / (UtilitiesFabs(ca.x) + UtilitiesFabs(da.x));
            }
            return 1;
        }
    }
    return 0;
}

f32 XZPointToSegment(NUVEC *point, f32 *fraction, NUVEC *start, NUVEC *end, f32 length) {
    if (point->z < 0.0f) {
        *fraction = 0.0f;
        return NuVecXZDist(start, point, NULL);
    }
    if (point->z > length) {
        *fraction = 1.0f;
        return NuVecXZDist(end, point, NULL);
    }
    *fraction = point->z / length;
    return UtilitiesFabs(point->x);
}

void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline, f32 distance, i32 looping) {
    nuvec_s delta;
    if (position == NULL) {
        return;
    }
    memset(position, 0, sizeof(*position));
    if (spline == NULL || spline->length <= 1) {
        return;
    }
    position->spline = spline;
    position->looping = (u8)looping;
    nuvec_s *first = spline->pts;
    nuvec_s *second = (nuvec_s *)((u8 *)spline->pts + (i16)spline->pt_size);
    position->segment_length = NuVecDist(second, first, &delta);
    if (distance > 0.0f) {
        MoveSplinePosition(position, distance);
    } else {
        position->position = *first;
        position->along = 0.0f;
    }
}

i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane, numtx_s *result) {
    if (override_plane != 2000000.0f && (MatrixReflection_CanOverrideFn == NULL || MatrixReflection_CanOverrideFn() != 0)) {
        plane = override_plane;
    }
    NuMtxCopyInline(&result->m00, &matrix->m00);
    result->m01 = -result->m01;
    result->m11 = -result->m11;
    result->m21 = -result->m21;
    result->m31 = plane - (result->m31 - plane);
    return 1;
}

void InitTexAnimScripts(char *dir, char *file, variptr_u *buffer, variptr_u end) {
    u32 count = 0;
    char names[32][64];
    if (dir == NULL || file == NULL) {
        return;
    }
    NuStrCpy(names[0], dir);
    NuStrCat(names[0], "\\");
    NuStrCat(names[0], file);
    NUFPAR *parser = NuFParCreate(names[0]);
    if (parser == NULL) {
        return;
    }
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
            NuStrCpy(names[count], dir);
            NuStrCat(names[count], "\\");
            NuStrCat(names[count], parser->word_buf);
            permbuffer_ptr.addr = (buffer->addr + 3) & ~3;
            count++;
        }
    }
    NuFParDestroy(parser);
    for (u32 i = 0; i < count; i++) {
        NuTexAnimProgReadScript(names[i], buffer, end, (i32)DEFAULTFPS);
    }
}
