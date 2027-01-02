// from lb1 nu2api/gamelib/unk_0067e270.cpp

#include "../nu3d/nuhspecial.h"
#include <xmmintrin.h>
#include "../nucore/common.h"
#include "../nucore/nustring.h"
#include "../nufile/nufpar.h"
#include "../numath/nuinline_fn_unk.h"
#include "../numath/numath_types.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec.h"
#include "socksys_unk.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

void SockParCircuit(NUFPAR *, void *);
void Unk_009b8ad0(NUFPAR *parser, void *);
void SockParMidRangeInner(NUFPAR *parser, void *);
void SockParMidRangeOuter(NUFPAR *parser, void *);
void Unk_009b8b50(NUFPAR *parser, void *);
void SockParMidforce(NUFPAR *parser);
void SockParMidForceDown(NUFPAR *, void *);
void Unk_009b8c10(NUFPAR *parser, void *);
void SockParCamScaleLateral(NUFPAR *, void *);
// from saga-pc nu2api/socksysall.c void SockParCamLookRatio(NUFPAR *parser,
// void *context);
void SockParCamLookRatio(NUFPAR *parser, void *);
void SockParCamLockRatioY(NUFPAR *parser, void *);
void SockParCamPosSeek(NUFPAR *parser, void *);
void SockParCamAngSeek(NUFPAR *parser, void *);
void SockParCamSegAhead(NUFPAR *parser, void *);
void SockParCamLateralRatio(NUFPAR *parser, void *);
void Unk_009b8e10(NUFPAR *parser, void *);
void SockParCamOffset(NUFPAR *parser, void *);
void Unk_009b8e70(NUFPAR *parser, void *);
void Unk_009b8e90(NUFPAR *parser, void *);
void Unk_009b8eb0(NUFPAR *parser, void *);
void Unk_009b8ed0(NUFPAR *parser, void *);
void Unk_009b8ef0(NUFPAR *parser, void *);
void SockParOffsetBlendRatio(NUFPAR *parser, void *);
void Unk_009b8f50(NUFPAR *parser, void *);
void Unk_009b8f70(NUFPAR *parser, void *);
void Unk_009b8f90(NUFPAR *parser, void *);
void SockParCamDistToTargetXZ(NUFPAR *parser, void *);
void SockParCamPullBackYRef(NUFPAR *, void *);
void SockParCamDistToTarget(NUFPAR *parser, void *);
void Unk_009b9020(NUFPAR *parser, void *);
void FUN_009b91e0(NUFPAR *parser, void *);
void SockParYLimits(NUFPAR *, void *);
void SockParTurnOff(NUFPAR *, void *);
i32 SockParseName(NUFPAR *parser, void *);
void SockParMoveAngle(NUFPAR *parser, void *);
void SockParCamBehind(NUFPAR *parser, void *);
void Unk_006806c0(NUFPAR *parser, void *);
void Unk_009b9110(NUFPAR *parser, void *);
void Unk_009b9130(NUFPAR *parser, void *);
void SockParPullbackRatioXZ(NUFPAR *parser, void *);
void SockParCamHeightAboveTerrain(NUFPAR *parser, void *);
void Unk_009b91a0(NUFPAR *parser, void *);
void SockParMisc1(NUFPAR *, void *);
void SockParMisc2(NUFPAR *, void *);
void SockParObj(NUFPAR *parser, void *);
void SockParBlend(NUFPAR *parser, void *);
void Unk_00680a10(NUFPAR *parser, void *);
void Unk_00680a30(NUFPAR *parser, void *);
void Unk_00680a50(NUFPAR *parser, void *);
void Unk_00680a70(NUFPAR *parser, void *);
void Unk_00680a90(NUFPAR *parser, void *);
void Unk_00680ab0(NUFPAR *parser, void *);
void SockCamATSTTILT(NUFPAR *parser, void *);
void SockCamATSTTILTRATE(NUFPAR *parser, void *);
void Unk_00680b10(NUFPAR *parser, void *);
void Unk_00680b30(NUFPAR *, void *);
void Unk_009b9460(NUFPAR *parser, void *);
i32 SockParCamCutPlayerReset(NUFPAR *parser, void *);
void Unk_009b95f0(NUFPAR *parser, void *);

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

static const char *tSockCAM = "sock_cam_";
static const char *tSockA = "sock_a_";
static const char *tSockB = "sock_b_";
static const char *tSockC = "sock_c_";
static const char *tSockD = "sock_d_";
static const char *tSockMID = "sock_mid_";
static const char *tSockLEFT = "sock_left_";
static const char *tSockRIGHT = "sock_right_";
static const char *tSockLOOK = "sock_look_";
static const char *tSockLATERAL = "sock_lateral_";
static const char *tSockTRACKIN = "sock_trackin_";
static const char *tSockLIMIT = "sock_limit_";
i32 complexsockposition_forcesock = -1;
i32 LastSingleSockWeWereIn = -1;
extern NUFPCOMJMP SockSys_ConfigKeywords[];
NUVEC NuPortalBoundsOne = {1.0f, 1.0f, 1.0f};
NUVEC NuPortalBoundsMinusOne = {-1.0f, -1.0f, -1.0f};
NUVEC LightingUnitDirection = {1.0f};
nuvec_s g_unk00969604 = {0.0f, 1.0f};
static VARIPTR *sockpar_buffer_ptr = 0;
u32 g_unk00ad39bc[1] = {0};
NUVEC temp_sockmidpos = {0};
static VARIPTR *sockpar_buffer_end = 0;
NUVEC temp_sockcampos = {0};
void *g_unk0109b420 = 0;
f32 NuPowKeyY[32] = {0};
f32 NuPowVal[32] = {0};
f32 NuPowKeyX[32] = {0};
nuvec_s APIObjectZeroMomentumPC = {0};

static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

typedef struct nugscn_s NUGSCN;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushComCTX(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParInterpretWordCTX(NUFPAR *parser, void *ctx);
void NuFParDestroy(NUFPAR *parser);

NUGSCN *sockpar_scene;
SOCK *sockpar_sock;

// from saga-pc nu2api/socksysall.c
static i32 SockAngleDifference(u16 from, u16 to) {
    i32 difference = to - from;
    if (difference > 0x8000) {
        difference -= 0x10000;
    } else if (difference < -0x8000) {
        difference += 0x10000;
    }
    return difference;
}

// The out-of-line copy of SockAngleDifference; its own callers in this file
// expand it.
static __declspec(noinline) i32 Unk_0067e380(u16 from, u16 to) {
    return SockAngleDifference(from, to);
}

// Keeps Unk_0067e380 alive and static until its caller is in this file.
void Unk_InlineUser_0067e380(u16 *a, i32 *out) {
    *out = Unk_0067e380(a[0], a[1]);
}

static void AdjustMinMaxBox(NUVEC *pnt, NUVEC *min, NUVEC *max) {
    if (pnt->x < min->x) {
        min->x = pnt->x;
    }
    if (pnt->x > max->x) {
        max->x = pnt->x;
    }
    if (pnt->y < min->y) {
        min->y = pnt->y;
    }
    if (pnt->y > max->y) {
        max->y = pnt->y;
    }
    if (pnt->z < min->z) {
        min->z = pnt->z;
    }
    if (pnt->z > max->z) {
        max->z = pnt->z;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
f32 SockSplineLength(NUGSPLINE *spline, i32 closed) {
    i32 segment_count;
    i32 segment;
    i32 next;
    f32 length;
    NUVEC *previous;
    NUVEC *point;
    NUVEC difference;

    if (spline == NULL || spline->length < 2) {
        return 0.0f;
    }
    if (closed != 0) {
        segment_count = spline->length;
    } else {
        segment_count = spline->length - 1;
    }
    length = 0.0f;
    previous = spline->pts;
    for (segment = 0; segment < segment_count; ++segment) {
        if (segment == spline->length - 1) {
            next = 0;
        } else {
            next = segment + 1;
        }
        point = &spline->pts[next];
        NuVecSub(&difference, point, previous);
        length += NuVecMag(&difference);
        previous = point;
    }
    return length;
}

static i32 SockOnOrOutsidePlane(NUVEC *point, NUVEC *plane_point, NUVEC *normal) {
    return normal->x * (point->x - plane_point->x) + normal->y * (point->y - plane_point->y) + normal->z * (point->z - plane_point->z) >=
           0.0f;
}

int TriangleWindingTest(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy) {
    return ((ax - bx) * (cy - by) + (ay - by) * (bx - cx)) >= 0.0;
}

static f32 DistanceToPlane(NUVEC *point, NUVEC *plane_point, NUVEC *normal) {
    return normal->x * (point->x - plane_point->x) + normal->y * (point->y - plane_point->y) + normal->z * (point->z - plane_point->z);
}

// from saga-pc nu2api/socksysall.c
f32 RatioBetweenPlanes(NUVEC *point, NUVEC *point_a, NUVEC *normal_a, NUVEC *point_b, NUVEC *normal_b) {
    f32 distance_a;
    f32 distance_b;

    distance_a = DistanceToPlane(point, point_a, normal_a);
    distance_b = DistanceToPlane(point, point_b, normal_b);
    return distance_a / (distance_a + distance_b);
}

typedef i32 NUANG;

extern "C" int sprintf(char *, const char *, ...);
NUGSPLINE *NuSplineFind(NUGSCN *scene, char *name);
void Unk_0067e260(void);
#define SOCK_FLAG_NO_CD 1

f32 FUN_0067e680(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *e);

struct SockSysBlock {
    void *data;
    i32 f4;
    i32 f8;
    f32 fc, f10, f14, f18;
};

// from saga-pc nu2api/socksysall.c
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <stdio.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" f32 SockDistanceToLineXZ(NUVEC *point, NUVEC *line_a, NUVEC *line_b);

extern "C" f32 SockRatioBetweenEdgesXZ(NUVEC *point, NUVEC *edge_a0, NUVEC *edge_a1, NUVEC *edge_b0, NUVEC *edge_b1) {
    f32 distance_a;
    f32 distance_b;

    distance_a = SockDistanceToLineXZ(point, edge_a0, edge_a1);
    distance_b = SockDistanceToLineXZ(point, edge_b0, edge_b1);
    return distance_a / (distance_a + distance_b);
}

void Unk_009b7970(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
void SockSysPointAlongSpline(NUVEC *result, NUGSPLINE *spline, i32 segment, i32 next_segment, f32 ratio) {
    NUVEC *from;
    NUVEC *to;

    from = &spline->pts[segment];
    to = &spline->pts[next_segment];
    result->x = from->x + (to->x - from->x) * ratio;
    result->y = from->y + (to->y - from->y) * ratio;
    result->z = from->z + (to->z - from->z) * ratio;
}

i32 SockSysTrackInSplineInfo(SOCKSYS *system, SOCKPOSITION *position, NUVEC *point, f32 *distance) {
    if (position != NULL && position->sock_index != -1 && system != NULL && system->socks[position->sock_index].valid != 0 &&
        system->socks[position->sock_index].trackin != NULL) {
        NUVEC temporary;

        if (point == NULL) {
            point = &temporary;
        }
        SockSysPointAlongSpline(point, system->socks[position->sock_index].trackin, position->segment, position->next_segment,
                                position->ratio);
        if (distance != NULL) {
            *distance = NuVecDist(point, &position->midpoint, NULL);
        }
        return 1;
    }
    return 0;
}

static void FillSockPosition(SOCKSYS *sock_sys, SOCKPOSITION *position) {
    SOCK *sock;
    i32 segment;
    i32 next;
    i32 delta;

    if (sock_sys == NULL) {
        return;
    }
    sock = &sock_sys->socks[position->sock_index];
    segment = position->segment;
    next = position->next_segment;
    SockSysPointAlongSpline(&temp_sockcampos, sock->cam, segment, next, position->ratio);

    delta = SockAngleDifference(sock->cam_rotations[segment].x, sock->cam_rotations[next].x);
    position->camera_rotation.x = (u16)((f32)delta * position->ratio + sock->cam_rotations[segment].x);
    delta = SockAngleDifference(sock->cam_rotations[segment].y, sock->cam_rotations[next].y);
    position->camera_rotation.y = (u16)((f32)delta * position->ratio + sock->cam_rotations[segment].y);

    delta = SockAngleDifference(sock->mid_rotations[segment].x, sock->mid_rotations[next].x);
    position->midpoint_rotation.x = (u16)((f32)delta * position->ratio + sock->mid_rotations[segment].x);
    delta = SockAngleDifference(sock->mid_rotations[segment].y, sock->mid_rotations[next].y);
    position->midpoint_rotation.y = (u16)((f32)delta * position->ratio + sock->mid_rotations[segment].y);

    position->distance = (f32)position->segment + position->ratio;
    position->normalized_distance = position->distance / (f32)(sock->looped != 0 ? sock->length + 1 : sock->length);
}

static void SockSysPointAlongMID(SOCK *sock, SOCKPOSITION *position, NUVEC *result) {
    NUVEC *from;
    NUVEC *to;

    if (sock->mid != NULL) {
        from = &sock->mid->pts[position->segment];
        to = &sock->mid->pts[position->next_segment];
    } else {
        from = &sock->segments[position->segment].midpoint;
        to = &sock->segments[position->segment].next_midpoint;
    }
    if (result == NULL) {
        result = &temp_sockmidpos;
    }
    result->x = from->x + (to->x - from->x) * position->ratio;
    result->y = from->y + (to->y - from->y) * position->ratio;
    result->z = from->z + (to->z - from->z) * position->ratio;
}

i32 TriangleWindingTest(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy);
f32 FUN_0067e680(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *e);
extern u32 TempSLoc[2];

void MoveSockPosition(SOCKSYS *system, SOCKPOSITION *source, f32 distance, SOCKPOSITION *result) {
    i32 direction;
    i32 length;
    NUVEC *from;
    NUVEC *to;
    SOCK *sock;
    NUVEC *point;

    *result = *source;
    if (system == NULL || result->sock_index == -1 || distance == 0.0f) {
        return;
    }

    if (distance > 0.0f) {
        direction = 1;
    } else {
        direction = 2;
        distance = -distance;
    }

    sock = &system->socks[result->sock_index];
    point = &result->midpoint;
    if (sock->looped != 0) {
        length = sock->length + 1;
    } else {
        length = sock->length;
    }
    for (;;) {
        NUVEC *target;
        f32 remaining;

        result->next_segment = (i16)(result->segment + 1);
        if (result->next_segment == length && sock->looped != 0) {
            result->next_segment = 0;
        }
        if (sock->mid != NULL) {
            from = &sock->mid->pts[result->segment];
            to = &sock->mid->pts[result->next_segment];
        } else {
            from = &sock->segments[result->segment].midpoint;
            to = &sock->segments[result->segment].next_midpoint;
        }
        target = direction == 1 ? to : from;
        remaining = NuVecDist(point, target, NULL);
        if (distance > remaining) {
            *point = *target;
            result->ratio = 0.0f;
            distance -= remaining;
            if (direction == 1) {
                if (sock->looped != 0) {
                    ++result->segment;
                    if (result->segment == length) {
                        result->segment = 0;
                    }
                } else {
                    if (result->segment >= length) {
                        break;
                    }
                    ++result->segment;
                }
            } else {
                if (sock->looped != 0) {
                    --result->segment;
                    if (result->segment == -1) {
                        result->segment = sock->length;
                    }
                } else {
                    if (result->segment <= 0) {
                        break;
                    }
                    --result->segment;
                }
            }
            continue;
        }
        if (remaining > 0.0f && distance > 0.0f) {
            f32 ratio;

            ratio = distance / remaining;
            point->x += (target->x - point->x) * ratio;
            point->y += (target->y - point->y) * ratio;
            point->z += (target->z - point->z) * ratio;
            if (sock->mid != NULL) {
                from = &sock->mid->pts[result->segment];
                to = &sock->mid->pts[result->next_segment];
            } else {
                from = &sock->segments[result->segment].midpoint;
                to = &sock->segments[result->segment].next_midpoint;
            }
            result->ratio = NuVecDist(from, point, NULL) / NuVecDist(from, to, NULL);
        } else {
            result->ratio = 0.0f;
        }
        break;
    }
    FillSockPosition(system, result);
    result->camera_position = temp_sockcampos;
}

SOCKPOSITION *TempBestSPos;
SOCKPOSITION TempSPosList[4];
extern i32 TempSPosCount;
extern NUVEC temp_pos;

void ComplexSockAngles(SOCKROT *angles) {
    SOCKPOSITION *positions;
    i32 count;

    positions = TempSPosList;
    count = TempSPosCount;
    if (count > 0) {
        angles->x = positions[0].midpoint_rotation.x;
        angles->y = positions[0].midpoint_rotation.y;
        if (count > 1) {
            NUVEC midpoint;

            midpoint = positions[0].midpoint;
            {
                i32 i;

                for (i = 1; i < count; ++i) {
                    NUVEC from;
                    NUVEC to;
                    NUVEC direction;
                    NUVEC offset;
                    f32 distance;
                    f32 ratio;
                    f32 projection;

                    from = midpoint;
                    to = positions[i].midpoint;

                    NuVecSub(&direction, &to, &from);
                    distance = NuFsqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
                    ratio = NuFdiv(1.0f, distance);
                    direction.x *= ratio;
                    direction.y *= ratio;
                    direction.z *= ratio;
                    NuVecSub(&offset, &temp_pos, &from);
                    projection = offset.x * direction.x + offset.y * direction.y + offset.z * direction.z;
                    if (projection > 0.0f) {
                        if (projection >= 1.0f) {
                            angles->x = positions[i].midpoint_rotation.x;
                            angles->y = positions[i].midpoint_rotation.y;
                            midpoint = to;
                        } else {
                            ratio = projection / distance;
                            {
                                i32 difference = positions[i].midpoint_rotation.x - angles->x;
                                if (difference > 0x8000) {
                                    difference -= 0x10000;
                                } else if (difference < -0x8000) {
                                    difference += 0x10000;
                                }
                                angles->x += (u16)((f32)difference * ratio);
                            }
                            {
                                i32 difference = positions[i].midpoint_rotation.y - angles->y;
                                if (difference > 0x8000) {
                                    difference -= 0x10000;
                                } else if (difference < -0x8000) {
                                    difference += 0x10000;
                                }
                                angles->y += (u16)((f32)difference * ratio);
                            }
                            midpoint.x += (to.x - midpoint.x) * ratio;
                            midpoint.y += (to.y - midpoint.y) * ratio;
                            midpoint.z += (to.z - midpoint.z) * ratio;
                        }
                    }
                }
            }
        }
    }
}

void SetSockPostion(SOCKSYS *system, SOCKPOSITION *position, u32 index, i32 segment, f32 fraction) {
    SOCK *sock;
    i32 length;

    position->sock_index = -1;
    if (system == NULL) {
        return;
    }
    if (index > 0x7f) {
        return;
    }
    sock = &system->socks[index];
    if (sock->looped != 0) {
        length = sock->length + 1;
        if (segment > length) {
            segment = 0;
        }
    } else {
        length = sock->length;
        if (segment > length) {
            segment = length;
        }
    }
    if (segment < 0) {
        segment = 0;
    }
    if (fraction < 0.0f) {
        fraction = 0.0f;
    } else if (fraction > 1.0f) {
        fraction = 1.0f;
    }
    position->sock_index = (i8)index;
    position->segment = (i16)segment;
    position->ratio = fraction;
    position->next_segment = (i16)(segment + 1);
    if (position->next_segment == length && sock->looped != 0) {
        position->next_segment = 0;
    }
    position->candidate_count = 1;
    position->flags = 0;
    position->candidate_mask = 1u << index;
    FillSockPosition(system, position);
    position->camera_position = temp_sockcampos;
    SockSysPointAlongMID(sock, position, &position->midpoint);
}

void SetSockBit(SOCK *sock, i32 index) {
    sock->overlap_exclusion_mask[index / 32] |= 1 << (index & 31);
}

i32 SockBitSet(SOCK *sock, i32 index) {
    if (sock->overlap_exclusion_mask[index / 32] & (1 << (index & 31))) {
        return 1;
    }
    return 0;
}

f32 MidDistanceFromSockStart(SOCKSYS *system, SOCKPOSITION *position) {
    if (system != NULL && position->sock_index != -1) {
        SOCKSEGMENT *segment;

        segment = &system->socks[position->sock_index].segments[position->segment];
        return segment->distance_from_start + segment->length * position->ratio;
    }
    return 0.0f;
}

SOCK *FindSock(SOCKSYS *sys, char *name) {
    if (sys != NULL) {
        SOCK *sock = sys->socks;
        i32 index;
        for (index = 0; index < 128; ++index, ++sock) {
            if (sock->valid && NuStrICmp(name, sock->name) == 0) {
                return sock;
            }
        }
    }
    return NULL;
}

i32 SockSegmentsAhead(SOCK *sock, i32 segment, i32 *from_segment, i32 *to_segment) {
    i32 advanced = 0;
    i32 segments_ahead;
    if (sock->look_ahead_segments > 0) {
        *from_segment = segment;
        segments_ahead = sock->look_ahead_segments;
        if (sock->looping != 0) {
            for (; segments_ahead > 0; --segments_ahead) {
                ++*from_segment;
                if (*from_segment == sock->length + 1) {
                    *from_segment = 0;
                }
            }
            *to_segment = *from_segment + 1;
            if (*to_segment == sock->length + 1) {
                *to_segment = 0;
            }
            advanced = 1;
        } else {
            while (segments_ahead > 0 && *from_segment < sock->length - 1) {
                ++*from_segment;
                --segments_ahead;
                *to_segment = *from_segment + 1;
                advanced = 1;
            }
        }
    }
    return advanced;
}

f32 EnforceSockYLimits(f32 y, SOCKPOSITION *position, SOCKSYS *sock_sys) {
    if (sock_sys != NULL) {
        if (y < position->camera_position.y) {
            y = position->camera_position.y;
        } else if (sock_sys->socks[position->sock_index].mid != NULL && position->midpoint.y < y) {
            y = position->midpoint.y;
        }
    }
    return y;
}

// from saga-pc nu2api/socksysall.c
void SockParCircuit(NUFPAR *, void *) {
    sockpar_sock->looping = 1;
}

void Unk_009b8ad0(NUFPAR *parser, void *) {
    *(f32 *)sockpar_sock->pad70 = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockParMidRangeInner(NUFPAR *parser, void *) {
    sockpar_sock->mid_force_inner_radius = NuFParGetFloat(parser);
}

void Unk_009b8b50(NUFPAR *parser, void *) {
    sockpar_sock->look_scale = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c (exact there, same size)
void SockParMidRangeOuter(NUFPAR *parser, void *) {
    const f32 radius = NuFParGetFloat(parser);
    if (radius >= 0.0f && radius > sockpar_sock->mid_force_inner_radius) {
        sockpar_sock->mid_force_outer_radius = radius;
    } else {
        sockpar_sock->mid_force_outer_radius = sockpar_sock->mid_force_inner_radius;
    }
}

void SockParMidforce(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "y") == 0) {
            sockpar_sock->flags |= 2;
        } else if (NuStrICmp(parser->word_buf, "xz") == 0) {
            sockpar_sock->flags |= 4;
        } else if (NuStrICmp(parser->word_buf, "xyz") == 0) {
            sockpar_sock->flags |= 4;
            sockpar_sock->flags ^= 4;
        }
    }
}

// from saga-pc nu2api/socksysall.c
void SockParMidForceDown(NUFPAR *, void *) {
    sockpar_sock->flags |= 8;
}

void Unk_009b8c10(NUFPAR *parser, void *) {
    sockpar_sock->look_scale = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockParCamScaleLateral(NUFPAR *, void *) {
    sockpar_sock->flags |= 0x200;
}

// from saga-pc nu2api/socksysall.c
void SockParCamLookRatio(NUFPAR *parser, void *context) {
    f32 ratio = NuFParGetFloat(parser);
    if (ratio < 0.0f) {
        ratio = 0.0f;
    } else if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    sockpar_sock->look_width = ratio;
    sockpar_sock->look_height = ratio;
    sockpar_sock->look_ratio_xz = ratio;
    sockpar_sock->look_ratio_y = ratio;
}

void SockParCamLockRatioY(NUFPAR *parser, void *) {
    f32 ratio = NuFParGetFloat(parser);
    if (ratio < 0.0f) {
        ratio = 0.0f;
    } else if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    *(f32 *)((u8 *)sockpar_sock + 0x84) = ratio;
    *(f32 *)((u8 *)sockpar_sock + 0x8c) = ratio;
}

void SockParCamPosSeek(NUFPAR *parser, void *);

void SockParCamAngSeek(NUFPAR *parser, void *);

// from saga-pc nu2api/socksysall.c
void SockParCamSegAhead(NUFPAR *parser, void *) {
    sockpar_sock->look_ahead_segments = (u8)NuFParGetInt(parser);
}

// from saga-pc nu2api/socksysall.c
void SockParCamLateralRatio(NUFPAR *parser, void *) {
    const f32 ratio = NuFParGetFloat(parser);
    sockpar_sock->camera_local_x_ratio = ratio;
    sockpar_sock->camera_lateral_ratio = ratio;
}

void Unk_009b8e10(NUFPAR *parser, void *) {
    sockpar_sock->camera_vertical_ratio = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c (exact there, same size)
void SockParCamOffset(NUFPAR *parser, void *) {
    sockpar_sock->camera_arena_offset.x = NuFParGetFloat(parser);
    sockpar_sock->camera_arena_offset.y = NuFParGetFloat(parser);
    sockpar_sock->camera_arena_offset.z = NuFParGetFloat(parser);
}

void Unk_009b8e70(NUFPAR *parser, void *) {
    sockpar_sock->camera_arena_offset.x = NuFParGetFloat(parser);
}

void Unk_009b8e90(NUFPAR *parser, void *) {
    sockpar_sock->camera_arena_offset.y = NuFParGetFloat(parser);
}

void Unk_009b8eb0(NUFPAR *parser, void *) {
    sockpar_sock->camera_arena_offset.z = NuFParGetFloat(parser);
}

void Unk_009b8ed0(NUFPAR *parser, void *) {
    sockpar_sock->camera_rail_offset = NuFParGetFloat(parser);
}

void Unk_009b8ef0(NUFPAR *parser, void *) {
    sockpar_sock->camera_rail_offset = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c (exact there, same size)
void SockParOffsetBlendRatio(NUFPAR *parser, void *) {
    const f32 ratio = NuFParGetFloat(parser);
    sockpar_sock->camera_arena_blend.z = ratio;
    sockpar_sock->camera_arena_blend.y = ratio;
    sockpar_sock->camera_arena_blend.x = ratio;
}

void Unk_009b8f50(NUFPAR *parser, void *) {
    sockpar_sock->camera_arena_blend.x = NuFParGetFloat(parser);
}

void Unk_009b8f70(NUFPAR *parser, void *) {
    sockpar_sock->camera_arena_blend.y = NuFParGetFloat(parser);
}

void Unk_009b8f90(NUFPAR *parser, void *) {
    sockpar_sock->camera_arena_blend.z = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockParCamDistToTargetXZ(NUFPAR *parser, void *) {
    sockpar_sock->camera_distance_to_target = NuFParGetFloat(parser);
    sockpar_sock->flags |= 0x2000;
}

// from saga-pc nu2api/socksysall.c
void SockParCamPullBackYRef(NUFPAR *, void *) {
    sockpar_sock->flags |= 0x4000;
}

// from saga-pc nu2api/socksysall.c
void SockParCamDistToTarget(NUFPAR *parser, void *) {
    sockpar_sock->camera_distance_to_target = NuFParGetFloat(parser);
}

void Unk_009b9020(NUFPAR *parser, void *) {
    sockpar_sock->camera_pullback_ratio = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockParYLimits(NUFPAR *, void *) {
    sockpar_sock->flags |= 0x20;
}

// from saga-pc nu2api/socksysall.c
void SockParMoveAngle(NUFPAR *parser, void *) {
    i32 angle;

    sockpar_sock->flags |= 0x40;
    angle = NuFParGetInt(parser) % 360;
    angle <<= 16;
    sockpar_sock->input_yaw = (u16)(angle / 360);
}

void SockParCamBehind(NUFPAR *parser, void *) {
    const f32 ratio = NuFParGetFloat(parser);
    *(u16 *)((u8 *)sockpar_sock + 0x68) |= 0x80;
    sockpar_sock->camera_local_x_ratio = ratio;
    sockpar_sock->camera_vertical_ratio = ratio;
    sockpar_sock->camera_lateral_ratio = ratio;
}

void Unk_006806c0(NUFPAR *parser, void *);

void Unk_009b9110(NUFPAR *parser, void *) {
    sockpar_sock->single_player_pullback = NuFParGetFloat(parser);
}

void Unk_009b9130(NUFPAR *parser, void *) {
    sockpar_sock->two_player_pullback = NuFParGetFloat(parser);
}

int NuAToI(const char *s);

// from saga-pc nu2api/socksysall.c
void SockParPullbackRatioXZ(NUFPAR *parser, void *) {
    sockpar_sock->two_player_pullback = NuFParGetFloat(parser);
    sockpar_sock->flags |= 0x400;
}

// from saga-pc nu2api/socksysall.c
void SockParCamHeightAboveTerrain(NUFPAR *parser, void *) {
    sockpar_sock->camera_height_above_ground = NuFParGetFloat(parser);
}

void Unk_009b91a0(NUFPAR *parser, void *) {
    sockpar_sock->camera_shake = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockParMisc1(NUFPAR *, void *) {
    sockpar_sock->flags |= 0x800;
}

// from saga-pc nu2api/socksysall.c
void SockParMisc2(NUFPAR *, void *) {
    sockpar_sock->flags |= 0x1000;
}

void FUN_009b91e0(NUFPAR *parser, void *) {
    while (NuFParGetWord(parser) != 0) {
        int n = NuAToI(parser->word_buf);
        *(u32 *)((u8 *)sockpar_sock + 0xdc + (n / 32) * 4) |= 1 << (n & 31);
    }
}

// from saga-pc nu2api/socksysall.c
void SockParTurnOff(NUFPAR *, void *) {
    sockpar_sock->flags |= 0x100;
}

i32 SockParseName(NUFPAR *parser, void *) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x10) {
        return NuStrCpy((char *)sockpar_sock + 0xec, parser->word_buf);
    }
    // NOLINTNEXTLINE(clang-diagnostic-return-type)
}

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);

void SockParObj(NUFPAR *parser, void *);

// from saga-pc nu2api/socksysall.c
i32 GetSockEdgeEnum(char *name) {
    if (NuStrICmp(name, "SIDE") == 0) {
        return 0;
    }
    if (NuStrICmp(name, "END") == 0) {
        return 1;
    }
    return -1;
}

void SockParBlend(NUFPAR *parser, void *);

void Unk_00680a10(NUFPAR *parser, void *);

void Unk_00680a30(NUFPAR *parser, void *);

void Unk_00680a50(NUFPAR *parser, void *);

void Unk_00680a70(NUFPAR *parser, void *);

void Unk_00680a90(NUFPAR *parser, void *);

void Unk_00680ab0(NUFPAR *parser, void *);

struct SockEdgeView {
    u8 pad00[0x15c - 0x0];
    i32 count;

    // 0x138

    struct {
        i32 id;
        char name[0x20];
    } e[1]; // 0x13c
};

void SockCamATSTTILT(NUFPAR *parser, void *);

void SockCamATSTTILTRATE(NUFPAR *parser, void *);

void Unk_00680b10(NUFPAR *parser, void *);

void Unk_00680b30(NUFPAR *, void *);

// from saga-pc nu2api/socksysall.c
typedef struct nuhspecial_sTcs nuhspecial_sTcs;
struct nufpar_sTcs;
struct nugspline_s;
typedef i32 NUFILE;
struct nufpcomjmp_sTcs;
struct nufpcomjmpctx_s;

typedef struct nufpar_sTcs { // size 0x584
    char *file_buffer;       // 0x000
    NUFILE file_handle;      // 0x004
    char file_name[0x100];   // 0x008
    char line_buffer[0x202]; // 0x108
    char word_buffer[0x202]; // 0x30a
    char *line_buffer_ptr;   // 0x50c

    union { // size 0x4
        char *word_buffer_ptr;
        u16 *word_buffer_wide; // the word of a UTF-16 file
    }; // 0x510

    i32 line_buffer_size;   // 0x514
    i32 word_buffer_size;   // 0x518
    i32 line_number;        // 0x51c
    i32 line_position;      // 0x520
    i32 character_position; // 0x524
    i32 buffer_start;       // 0x528
    i32 buffer_end;         // 0x52c

    union { // size 0x20
        struct nufpcomjmp_sTcs *command_stack[8];
        struct nufpcomjmpctx_s *command_stack_ctx[8];
    }; // 0x530

    union { // size 0x20
        struct nufpcomjmp_sTcs *command_stack2[8];
        struct nufpcomjmpctx_s *command_stack2_ctx[8];
    }; // 0x550

    i32 command_position;   // 0x570
    i32 file_size;          // 0x574
    u8 is_utf16;            // 0x578
    u8 is_utf8;             // 0x579
    u8 unknown_057a[2];     // 0x57a
    char *separator_list;   // 0x57c
    char *separator_tokens; // 0x580
} NUFPARTcs;

typedef struct nufpcomjmp_sTcs {         // size 0x8
    char *keyword;                       // 0x0
    void (*callback)(NUFPARTcs *parser); // 0x4
} NUFPCOMJMPTcs;

typedef struct nufpcomjmpctx_s {                        // size 0x8
    char *keyword;                                      // 0x0
    void (*callback)(NUFPARTcs *parser, void *context); // 0x4
} NUFPCOMJMPCTX;

typedef float (*NuFParGetFloat_fn_9b9460)(struct nufpar_s *);
typedef f32 (*NuFParGetFloat_fn)(NUFPARTcs *parser);

typedef struct sockrot_s { // size 0x4
    u16 x;                 // 0x0
    u16 y;                 // 0x2
} SOCKROTTcs;

typedef struct socksegment_s { // size 0x80
    NUVEC min;                 // 0x00
    NUVEC max;                 // 0x0c
    NUVEC planes[6];           // 0x18
    NUVEC midpoint;            // 0x60
    NUVEC next_midpoint;       // 0x6c
    f32 length;                // 0x78
    f32 distance_from_start;   // 0x7c
} SOCKSEGMENTTcs;

typedef struct sock_s {          // size 0x13c
    struct nugspline_s *cam;     // 0x000
    struct nugspline_s *a;       // 0x004
    struct nugspline_s *b;       // 0x008
    struct nugspline_s *c;       // 0x00c
    struct nugspline_s *d;       // 0x010
    struct nugspline_s *mid;     // 0x014
    struct nugspline_s *left;    // 0x018
    struct nugspline_s *right;   // 0x01c
    struct nugspline_s *look;    // 0x020
    struct nugspline_s *lateral; // 0x024
    struct nugspline_s *trackin; // 0x028
    struct nugspline_s *limit;   // 0x02c
    u16 length;                  // 0x030
    u8 valid;                    // 0x032

    union { // size 0x1
        u8 looped;
        u8 looping;
    }; // 0x033
    struct socksegment_s *segments;  // 0x034
    struct sockrot_s *cam_rotations; // 0x038
    struct sockrot_s *mid_rotations; // 0x03c
    NUVEC min;                       // 0x040
    NUVEC max;                       // 0x04c
    NUVEC center;                    // 0x058
    f32 extent;                      // 0x064
    u16 flags;                       // 0x068
    u8 unknown_6a;                   // 0x06a
    u8 unknown_6b;                   // 0x06b
    u8 unknown_6c;                   // 0x06c
    u8 look_ahead_segments;          // 0x06d
    u16 input_yaw;                   // 0x06e

    union { // size 0x4

        struct {           // size 0x4
            u8 unknown_70; // 0x070
            u8 unknown_71; // 0x071
            u8 unknown_72; // 0x072
            u8 unknown_73; // 0x073
        };

        f32 current_speed;
    }; // 0x070

    union { // size 0x4

        struct {           // size 0x4
            u8 unknown_74; // 0x074
            u8 unknown_75; // 0x075
            u8 unknown_76; // 0x076
            u8 unknown_77; // 0x077
        };

        f32 mid_force_inner_radius;
    }; // 0x074

    union { // size 0x4

        struct {           // size 0x4
            u8 unknown_78; // 0x078
            u8 unknown_79; // 0x079
            u8 unknown_7a; // 0x07a
            u8 unknown_7b; // 0x07b
        };

        f32 mid_force_outer_radius;
    }; // 0x078

    union { // size 0x4
        f32 look_scale;
        f32 vertical_scale;
    }; // 0x07c

    f32 look_width;                  // 0x080
    f32 look_height;                 // 0x084
    f32 look_ratio_xz;               // 0x088
    f32 look_ratio_y;                // 0x08c
    f32 camera_position_seek;        // 0x090
    f32 camera_angle_seek;           // 0x094
    f32 loop_length;                 // 0x098
    f32 camera_local_x_ratio;        // 0x09c
    f32 camera_vertical_ratio;       // 0x0a0
    f32 camera_lateral_ratio;        // 0x0a4
    NUVEC camera_arena_offset;       // 0x0a8
    f32 camera_rail_offset;          // 0x0b4
    NUVEC camera_arena_blend;        // 0x0b8
    f32 camera_distance_to_target;   // 0x0c4
    f32 camera_pullback_ratio;       // 0x0c8
    f32 single_player_pullback;      // 0x0cc
    f32 two_player_pullback;         // 0x0d0
    f32 camera_height_above_ground;  // 0x0d4
    f32 camera_shake;                // 0x0d8
    u32 overlap_exclusion_mask[2];   // 0x0dc
    char name[16];                   // 0x0e4
    f32 overlap_blend_ratio;         // 0x0f4
    struct nuhspecial_sTcs *objects; // 0x0f8
    u16 object_count;                // 0x0fc
    u8 unknown_fe;                   // 0x0fe
    u8 unknown_ff;                   // 0x0ff

    struct {            // size 0x2
        u8 value;       // 0x100
        i8 edge;        // 0x101
    } blend_entries[8]; // 0x100

    union { // size 0x4
        u32 unknown_110;
        u32 blend_count;
    }; // 0x110

    union { // size 0x28
        u8 unknown_114[40];

        struct {                             // size 0x28
            f32 camera_character_close_lift; // 0x114
            f32 camera_min_distance;         // 0x118
            f32 camera_range_of_effect;      // 0x11c
            f32 camera_tilt_angle_change;    // 0x120
            f32 camera_tilt_angle_rate;      // 0x124
            f32 camera_tilt_distance;        // 0x128
            f32 camera_tilt_height;          // 0x12c
            f32 manual_camera_max_x;         // 0x130
            f32 manual_camera_max_y;         // 0x134
            i32 terrain_camera_inactive;     // 0x138
        };
    }; // 0x114
} SOCKTcs;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void SockCamATSTDIST(NUFPARTcs *parser, void *context);

extern "C" void SockCamATSTDIST(NUFPARTcs *parser, void *context) {
    (*(SOCKTcs **)&(*(struct SOCK_s **)&sockpar_sock))->camera_min_distance =
        ((NuFParGetFloat_fn)((NuFParGetFloat_fn_9b9460)NuFParGetFloat))(parser);
}

void Unk_009b9460(NUFPAR *parser, void *) {
    *(f32 *)((u8 *)sockpar_sock + 0x154) = NuFParGetFloat(parser);
}

i32 SockParCamCutPlayerReset(NUFPAR *parser, void *);

void Unk_009b95f0(NUFPAR *parser, void *) {
    if ((*(void (*(*))(NUFPAR *parser, SOCK *sock)) & g_unk0109b420)) {
        (*(void (*(*))(NUFPAR *parser, SOCK *sock)) & g_unk0109b420)(parser, sockpar_sock);
    }
}

struct SockParContext {
    u8 pad0[8];
    SOCKSYS *sock_sys; // 0x08
    SOCK *sock;        // 0x0c
};

void NuFParPopCom(NUFPAR *parser);
// Empty (folded) in this build; the call still passes the file name.
void Unk_0067e250(void);

struct Unk681ca0Sock {
    char pad0[0x68];
    i16 flags;
    char pad6a[0x184 - 0x6a];
    u8 pad_end[0x24];
};

struct Unk681ca0Sys {
    Unk681ca0Sock *socks;
};

// from lij1 nu2api/gamelib/unk_00655960.cpp
typedef struct nugspline_sLij1 NUGSPLINELij1;
typedef struct SOCKROT_sLij1 SOCKROTLij1;
typedef struct SOCKSEGMENT_sLij1 SOCKSEGMENTLij1;
i32 NuStrICmp(const char *a, const char *b);
struct nuvec_s;

typedef struct nufpar_sLij1 {
    u8 pad00[0x8];
    char file_name[0x100]; // 0x8
    u8 pad108[0x804];
    char *line_buf; // 0x90c
    u8 pad910[0x74];
} NUFPARLij1;

typedef struct SOCK_sLij1 {
    NUGSPLINELij1 *cam;
    // 0x0
    NUGSPLINELij1 *a;
    // 0x4
    NUGSPLINELij1 *b;
    // 0x8
    NUGSPLINELij1 *c;
    // 0xc
    NUGSPLINELij1 *d;
    // 0x10
    NUGSPLINELij1 *mid;
    u8 pad18[0x30 - 0x18];
    u16 length;
    // 0x30
    u8 valid;

    // 0x32

    union {
        u8 looped;
        u8 looping; // 0x33
    };

    SOCKSEGMENTLij1 *segments;
    // 0x34
    SOCKROTLij1 *cam_rotations;
    // 0x38
    SOCKROTLij1 *mid_rotations;
    // 0x3c
    NUVEC min;
    // 0x40
    NUVEC max;
    u8 pad58[0x68 - 0x58];
    u16 flags;
    u8 pad6a[0xfc - 0x6a];

    struct {
        u8 value;
        i8 edge;
    } blend_entries[4];

    u8 pad104[0x128 - 0x104];
    // 0xfc

    i32 blend_count;
    // 0x104
    f32 f108;
    // 0x108
    f32 f10c;
    // 0x10c
    f32 f110;
    // 0x110
    f32 f114;
    // 0x114
    f32 f118;
    // 0x118
    f32 f11c;
    // 0x11c
    f32 camera_tilt_angle_change;
    // 0x120
    f32 camera_tilt_angle_rate;
    // 0x124
    f32 f128;
    // 0x128
    i32 f12c;
    // 0x12c
    f32 f130;
    u8 pad158[0x15c - 0x158];
    i32 f138;
    u8 pad160[0x1a8 - 0x160];
} SOCKLij1;

typedef struct SOCKSYS_sLij1 {
    SOCKLij1 *socks; // 0x0
    u8 pad04[0x4];
} SOCKSYSLij1;

int NuFParPushComCTX(struct nufpar_s *, void *);
typedef i32 (*NuFParPushComCTX_fn)(NUFPARLij1 *parser, void *commands);
int NuFParGetLine(struct nufpar_s *);
typedef i32 (*NuFParGetLine_fn)(NUFPARLij1 *parser);
int NuFParGetWord(struct nufpar_s *);
typedef i32 (*NuFParGetWord_fn)(NUFPARLij1 *parser);
int NuFParGetInt(struct nufpar_s *);
typedef i32 (*NuFParGetInt_fn)(NUFPARLij1 *parser);
int NuFParInterpretWordCTX(struct nufpar_s *, void *);
typedef i32 (*NuFParInterpretWordCTX_fn)(NUFPARLij1 *parser, void *ctx);
extern NUGSCN *sockpar_scene;
extern struct SOCK_s *sockpar_sock;
extern struct nufpcomjmp_s SockSys_ConfigKeywords[];
struct nugscn_s;

struct SockParContextLij1 {
    u8 pad00[0x8];
    SOCKSYSLij1 *sock_sys; // 0x8
    SOCKLij1 *sock;        // 0xc
};

void NuFParPopCom(struct nufpar_s *);
typedef void (*NuFParPopCom_fn)(NUFPARLij1 *parser);
void lij1_fn_00655830(void);

void SockSysConfigureNuFPar(NUFPARLij1 *parser, void *data) {
    SockParContextLij1 *context = (SockParContextLij1 *)data;
    i32 sock_index;

    if (context->sock_sys == NULL) {
        return;
    }
    if (parser == NULL) {
        return;
    }

    sockpar_buffer_ptr = NULL;
    sockpar_buffer_end = NULL;
    sockpar_scene = NULL;
    sock_index = ((NuFParGetInt_fn)NuFParGetInt)(parser);
    if (sock_index < 0 || sock_index >= 32) {
        return;
    }

    context->sock = &context->sock_sys->socks[sock_index];
    (*(SOCKLij1 **)&sockpar_sock) = context->sock;
    (*(SOCKLij1 **)&sockpar_sock)->blend_count = 0;
    (*(SOCKLij1 **)&sockpar_sock)->f108 = -1.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f10c = -1.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f110 = -1.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f114 = -1.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f118 = -1.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f11c = -1.0f;
    (*(SOCKLij1 **)&sockpar_sock)->camera_tilt_angle_change = -1.0f;
    (*(SOCKLij1 **)&sockpar_sock)->camera_tilt_angle_rate = 0.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f128 = 0.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f12c = 0;
    (*(SOCKLij1 **)&sockpar_sock)->f130 = 40.0f;
    (*(SOCKLij1 **)&sockpar_sock)->f138 = 0;

    ((NuFParPushComCTX_fn)NuFParPushComCTX)(parser, ((u8 *)&SockSys_ConfigKeywords));
    while (NuStrICmp(parser->line_buf, "sock_end") != 0) {
        if (((NuFParGetWord_fn)NuFParGetWord)(parser) != 0) {
            ((NuFParInterpretWordCTX_fn)NuFParInterpretWordCTX)(parser, context);
        }
        if (((NuFParGetLine_fn)NuFParGetLine)(parser) == 0) {
            ((void (*)(char *))lij1_fn_00655830)(parser->file_name);
            return;
        }
    }
    ((NuFParPopCom_fn)NuFParPopCom)(parser);
}

void PerspectMidPoint(NUVEC *result, NUVEC *first, NUVEC *second, NUVEC *camera_position) {
    f32 distance[2];
    f32 ratio;

    distance[0] = NuVecDist(camera_position, first, NULL);
    distance[1] = NuVecDist(camera_position, second, NULL);
    ratio = distance[0] / (distance[0] + distance[1]);
    result->x = (second->x - first->x) * ratio + first->x;
    result->y = (second->y - first->y) * ratio + first->y;
    result->z = (second->z - first->z) * ratio + first->z;
}

f32 CalculateDistanceToNearestSide(NUVEC *position, SOCKPOSITION *resolved, i32 unused, SOCKSYS *system) {
    SOCK *sock;
    f32 distance;
    NUVEC *a0;
    NUVEC *a1;
    NUVEC *b0;
    NUVEC *b1;
    f32 distance_a;
    f32 distance_b;
    NUVEC *d0;
    NUVEC *d1;
    f32 distance_d;
    NUVEC a;
    NUVEC b;
    NUVEC d;
    NUVEC flat;
    flat = *position;
    sock = &system->socks[resolved->sock_index];
    distance = 0.0f;
    flat.y = 0.0f;
    if (sock->flags & SOCK_FLAG_NO_CD) {
        a0 = &sock->a->pts[resolved->next_segment - 1];
        a1 = &sock->a->pts[resolved->next_segment];
        a.x = a0->x + (a1->x - a0->x) * resolved->ratio;
        a.y = 0.0f;
        a.z = a0->z + (a1->z - a0->z) * resolved->ratio;
        b0 = &sock->b->pts[resolved->next_segment - 1];
        b1 = &sock->b->pts[resolved->next_segment];
        b.x = b0->x + (b1->x - b0->x) * resolved->ratio;
        b.y = 0.0f;
        b.z = b0->z + (b1->z - b0->z) * resolved->ratio;
        distance_a = NuVecDistSqr(&flat, &a, NULL);
        distance_b = NuVecDistSqr(&flat, &b, NULL);
        distance = distance_a < distance_b ? distance_a : distance_b;
    } else {
        a0 = &sock->a->pts[resolved->next_segment - 1];
        a1 = &sock->a->pts[resolved->next_segment];
        a.x = a0->x + (a1->x - a0->x) * resolved->ratio;
        a.y = 0.0f;
        a.z = a0->z + (a1->z - a0->z) * resolved->ratio;
        d0 = &sock->d->pts[resolved->next_segment - 1];
        d1 = &sock->d->pts[resolved->next_segment];
        d.x = d0->x + (d1->x - d0->x) * resolved->ratio;
        d.y = 0.0f;
        d.z = d0->z + (d1->z - d0->z) * resolved->ratio;
        distance_a = NuVecDistSqr(&flat, &a, NULL);
        distance_d = NuVecDistSqr(&flat, &d, NULL);
        distance = distance_a < distance_d ? distance_a : distance_d;
    }
    return distance > 0.0f ? NuFsqrt(distance) : 0.0f;
}

f32 NuVecMagVU0(NUVEC *v);

f32 CalculateDistanceToNearestEnd(NUVEC *position, SOCKPOSITION *resolved, i32 unused, SOCKSYS *system);

// from saga-pc nu2api/socksysall.c
f32 CalculateDistanceToSpecificSideOrEnd(i32 side, NUVEC *position, SOCKPOSITION *resolved, i32 unused, SOCKSYS *system) {
    switch (side) {
        case 0:
            return CalculateDistanceToNearestSide(position, resolved, unused, system);
        case 1:
            return CalculateDistanceToNearestEnd(position, resolved, unused, system);
        default:
            return 0.0f;
    }
}

void NuMtxToQuat(NUMTX *m, NUQUAT *out);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
void NuQuatLerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);
void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);
void NuQuatCubicInterpolation(NUQUAT *out, NUQUAT *q0, NUQUAT *q1, NUQUAT *q2, NUQUAT *q3, f32 t);
void NuQuatHermiteInterpolation(NUQUAT *out, NUQUAT *q0, NUQUAT *q1, NUQUAT *q2, NUQUAT *q3, f32 t);

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible, i32 unk);

extern "C" f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);

static f32 SockFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

struct SockCameraResult { // size 0x64
    SOCKPOSITION socket;  // 0x00
    NUVEC position;       // 0x38
    NUVEC target;         // 0x44
    f32 blend;            // 0x50
    f32 position_seek;    // 0x54
    f32 angle_seek;       // 0x58
    f32 shake;            // 0x5c
    f32 separation;       // 0x60
};

void Unk_009b90f0(NUFPAR *parser, void *);

void Unk_009b9440(NUFPAR *parser, void *);

void Unk_009b9480(NUFPAR *parser, void *);

void Unk_009b94a0(NUFPAR *parser, void *);

void Unk_009b94c0(NUFPAR *parser, void *);

void Unk_009b94e0(NUFPAR *parser, void *);

void Unk_009b9540(NUFPAR *parser, void *);

void Unk_009b9560(NUFPAR *, void *);

f32 FUN_0067e5f0(NUVEC *a, NUVEC *b, NUVEC *c);

// from saga-pc nu2api/socksysall.c
void SockSysFindInScene(SOCKSYS *sock_sys, NUGSCN *gscn) {
    i32 i;
    i32 j;
    SOCK *sock;
    i32 len;
    float extent_z;

    char name[256];

    if ((gscn != NULL) && (sock_sys != NULL)) {
        sock = sock_sys->socks;
        for (i = 0; i < 0x80; i++, sock++) {
            if (sock->cam != NULL) {
                continue;
            }
            sock->look_scale = 1.0f;
            sock->look_width = 1.0f;
            sock->look_height = 1.0f;
            sock->look_ratio_xz = 1.0f;
            sock->look_ratio_y = 1.0f;
            sock->camera_position_seek = 5.0f;
            sock->camera_angle_seek = 5.0f;
            sprintf(sock->name, "%.2i", i);
            sock->overlap_blend_ratio = 0.5f;
            sprintf(name, "%s%.2i", tSockCAM, i);
            sock->cam = NuSplineFind(gscn, name);
            if (sock->cam == NULL) {
                ((void (*)(char *))Unk_0067e260)(name);
                continue;
            }
            len = sock->cam->length;
            if (len >= 2) {
                sock->length = len - 1;
                sprintf(name, "%s%.2i", tSockA, i);
                sock->a = NuSplineFind(gscn, name);
                if (sock->a == NULL) {
                    continue;
                }
                if (sock->a->length != len) {
                    continue;
                }
                sprintf(name, "%s%.2i", tSockB, i);
                sock->b = NuSplineFind(gscn, name);
                if (sock->b == NULL) {
                    continue;
                }
                if (sock->b->length != len) {
                    continue;
                }
                sprintf(name, "%s%.2i", tSockC, i);
                sock->c = NuSplineFind(gscn, name);
                if (sock->c == NULL) {
                    sock->flags |= SOCK_FLAG_NO_CD;
                } else if (sock->c->length != len) {
                    sock->flags |= SOCK_FLAG_NO_CD;
                }
                if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
                    sprintf(name, "%s%.2i", tSockD, i);
                    sock->d = NuSplineFind(gscn, name);
                    if (sock->d == NULL) {
                        sock->flags |= SOCK_FLAG_NO_CD;
                    } else if (sock->d->length != len) {
                        sock->flags |= SOCK_FLAG_NO_CD;
                    }
                }
                sprintf(name, "%s%.2i", tSockMID, i);
                sock->mid = NuSplineFind(gscn, name);
                if ((sock->mid != NULL) && (sock->mid->length != len)) {
                    sock->mid = NULL;
                }
                sprintf(name, "%s%.2i", tSockLEFT, i);
                sock->left = NuSplineFind(gscn, name);
                if ((sock->left != NULL) && (sock->left->length != len)) {
                    sock->left = NULL;
                }
                sprintf(name, "%s%.2i", tSockRIGHT, i);
                sock->right = NuSplineFind(gscn, name);
                if ((sock->right != NULL) && (sock->right->length != len)) {
                    sock->right = NULL;
                }
                sprintf(name, "%s%.2i", tSockLOOK, i);
                sock->look = NuSplineFind(gscn, name);
                if ((sock->look != NULL) && (sock->look->length != len)) {
                    sock->look = NULL;
                }
                sprintf(name, "%s%.2i", tSockLATERAL, i);
                sock->lateral = NuSplineFind(gscn, name);
                if ((sock->lateral != NULL) && (sock->lateral->length != len)) {
                    sock->lateral = NULL;
                }
                sprintf(name, "%s%.2i", tSockTRACKIN, i);
                sock->trackin = NuSplineFind(gscn, name);
                if ((sock->trackin != NULL) && (sock->trackin->length != len)) {
                    sock->trackin = NULL;
                }
                sprintf(name, "%s%.2i", tSockLIMIT, i);
                sock->limit = NuSplineFind(gscn, name);
                sock->max = sock->a->pts[0];
                sock->min = sock->max;
                for (j = 0; j < len; j++) {
                    AdjustMinMaxBox(&sock->a->pts[j], &sock->min, &sock->max);
                    AdjustMinMaxBox(&sock->b->pts[j], &sock->min, &sock->max);
                    if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
                        AdjustMinMaxBox(&sock->c->pts[j], &sock->min, &sock->max);
                        AdjustMinMaxBox(&sock->d->pts[j], &sock->min, &sock->max);
                    }
                }
                sock->center.x = (sock->min.x + sock->max.x) * 0.5f;
                sock->center.y = (sock->min.y + sock->max.y) * 0.5f;
                sock->center.z = (sock->min.z + sock->max.z) * 0.5f;
                sock->extent = sock->max.x - sock->center.x;
                extent_z = sock->max.z - sock->center.z;
                if (extent_z < sock->extent) {
                    sock->extent = extent_z;
                }
                sock->valid = 1;
                sock_sys->count++;
            }
        }
    }
}

SockSysBlock *SockSysInit(u8 **cursor, u8 *end, void *scene) {
    SockSysBlock *blk = (SockSysBlock *)(((u32)*cursor + 3) & ~3);
    *cursor = (u8 *)blk;
    if ((u8 *)blk + 0xd41c >= end) {
        return NULL;
    }
    *cursor = (u8 *)blk + 28;
    blk->data = *cursor;
    *cursor += 0xd400;
    blk->f4 = 0;
    blk->f8 = 0;
    blk->fc = 0.0f;
    blk->f10 = 1.0f;
    blk->f14 = 1.0f;
    blk->f18 = 1.0f;
    memset(blk->data, 0, 0xd400);
    SockSysFindInScene((SOCKSYS *)blk, (NUGSCN *)scene);
    return blk;
}

// from saga-pc nu2api/socksysall.c
static void SockEdgeAnglesXY(NUVEC *from, NUVEC *to, u16 *x, u16 *y) {
    f32 dx;
    f32 dz;

    dx = to->x - from->x;
    dz = to->z - from->z;
    *x = (u16)-NuAtan2D(to->y - from->y, NuFsqrt(dx * dx + dz * dz));
    *y = (u16)NuAtan2D(dx, dz);
}

// from saga-pc nu2api/socksysall.c
SOCKROT *SockRailAngles(SOCK *sock, NUGSPLINE *spline, SOCKROT *rotations) {
    i32 point;
    i32 length;
    for (point = 0; point < (length = sock->cam->length); ++point, ++rotations) {
        i32 previous;
        i32 next;
        NUVEC previous_pos;
        NUVEC position;
        NUVEC next_pos;
        f32 midpoint_scale;
        u16 x[2];
        u16 y[2];
        i32 edge_count;

        previous = point - 1;
        if (previous < 0) {
            previous = length - 1;
        }
        next = point + 1;
        if (next >= length) {
            next = 0;
        }
        if (spline != NULL) {
            previous_pos = spline->pts[previous];
            position = spline->pts[point];
            next_pos = spline->pts[next];
        } else {
            NuVecAdd(&previous_pos, &sock->a->pts[previous], &sock->b->pts[previous]);
            if ((sock->flags & 1) == 0) {
                NuVecAdd(&previous_pos, &previous_pos, &sock->c->pts[previous]);
                NuVecAdd(&previous_pos, &previous_pos, &sock->d->pts[previous]);
                midpoint_scale = 0.25f;
            } else {
                midpoint_scale = 0.5f;
            }
            NuVecScale(&previous_pos, &previous_pos, midpoint_scale);
            NuVecAdd(&position, &sock->a->pts[point], &sock->b->pts[point]);
            if ((sock->flags & 1) == 0) {
                NuVecAdd(&position, &position, &sock->c->pts[point]);
                NuVecAdd(&position, &position, &sock->d->pts[point]);
                midpoint_scale = 0.25f;
            } else {
                midpoint_scale = 0.5f;
            }
            NuVecScale(&position, &position, midpoint_scale);
            NuVecAdd(&next_pos, &sock->a->pts[next], &sock->b->pts[next]);
            if ((sock->flags & 1) == 0) {
                NuVecAdd(&next_pos, &next_pos, &sock->c->pts[next]);
                NuVecAdd(&next_pos, &next_pos, &sock->d->pts[next]);
                midpoint_scale = 0.25f;
            } else {
                midpoint_scale = 0.5f;
            }
            NuVecScale(&next_pos, &next_pos, midpoint_scale);
        }
        x[0] = x[1] = 0;
        y[0] = y[1] = 0;
        edge_count = 2;
        if (point == 0) {
            if (sock->looping == 0) {
                SockEdgeAnglesXY(&position, &next_pos, &x[0], &y[0]);
                edge_count = 1;
            }
        } else if (point == sock->cam->length - 1 && sock->looping == 0) {
            SockEdgeAnglesXY(&previous_pos, &position, &x[0], &y[0]);
            edge_count = 1;
        }
        if (edge_count == 2) {
            SockEdgeAnglesXY(&previous_pos, &position, &x[0], &y[0]);
            SockEdgeAnglesXY(&position, &next_pos, &x[1], &y[1]);
        }
        rotations->x = x[0];
        rotations->y = y[0];
        if (edge_count > 1) {
            rotations->x += SockAngleDifference(x[0], x[1]) / 2;
            rotations->y += SockAngleDifference(y[0], y[1]) / 2;
        }
    }
    return rotations;
}

// from saga-pc nu2api/socksysall.c
void SockParCamPosSeek(NUFPAR *parser, void *) {
    f32 value = NuFParGetFloat(parser);
    sockpar_sock->camera_position_seek = value >= 0.0f ? value : -value;
}

// from saga-pc nu2api/socksysall.c
void SockParCamAngSeek(NUFPAR *parser, void *) {
    f32 value = NuFParGetFloat(parser);
    sockpar_sock->camera_angle_seek = value >= 0.0f ? value : -value;
}

void Unk_009b90f0(NUFPAR *parser, void *) {
    sockpar_sock->overlap_blend_ratio = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockParObj(NUFPAR *parser, void *) {
    if (sockpar_buffer_ptr == NULL) {
        return;
    }
    if (sockpar_buffer_end == NULL) {
        return;
    }
    if (sockpar_scene == NULL) {
        return;
    }
    sockpar_buffer_ptr->addr = (sockpar_buffer_ptr->addr + 3) & ~3u;
    sockpar_sock->objects = (SockObject *)sockpar_buffer_ptr->void_ptr;
    sockpar_sock->object_count = 0;
    while (NuFParGetWord(parser) != 0) {
        if (NuSpecialFind(sockpar_scene, &((nuhspecial_s *)sockpar_sock->objects)[sockpar_sock->object_count], parser->word_buf, 1) != 0) {
            ++sockpar_sock->object_count;
        }
    }
    if (sockpar_sock->object_count > 0) {
        sockpar_buffer_ptr->addr += sockpar_sock->object_count * sizeof(nuhspecial_s);
    } else {
        sockpar_sock->objects = NULL;
    }
}

// from saga-pc nu2api/socksysall.c
void SockParBlend(NUFPAR *parser, void *) {
    i32 value = NuFParGetInt(parser);
    i32 edge;
    NuFParGetWord(parser);
    edge = GetSockEdgeEnum(parser->word_buf);
    sockpar_sock->blend_entries[sockpar_sock->blend_count].edge = (i8)edge;
    sockpar_sock->blend_entries[sockpar_sock->blend_count++].value = (u8)value;
}

void Unk_009b9440(NUFPAR *parser, void *) {
    sockpar_sock->f108 = NuFParGetFloat(parser);
}

void Unk_009b9480(NUFPAR *parser, void *) {
    sockpar_sock->f110 = NuFParGetFloat(parser);
}

void Unk_009b94a0(NUFPAR *parser, void *) {
    sockpar_sock->f114 = NuFParGetFloat(parser);
}

void Unk_009b94c0(NUFPAR *parser, void *) {
    sockpar_sock->f118 = NuFParGetFloat(parser);
}

void Unk_009b94e0(NUFPAR *parser, void *) {
    sockpar_sock->f11c = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockCamATSTTILT(NUFPAR *parser, void *) {
    sockpar_sock->camera_tilt_angle_change = NuFParGetFloat(parser);
}

// from saga-pc nu2api/socksysall.c
void SockCamATSTTILTRATE(NUFPAR *parser, void *) {
    sockpar_sock->camera_tilt_angle_rate = NuFParGetFloat(parser);
}

void Unk_009b9540(NUFPAR *parser, void *) {
    sockpar_sock->f128 = NuFParGetFloat(parser);
}

void Unk_009b9560(NUFPAR *, void *) {
    sockpar_sock->f12c = 1;
}

i32 SockParCamCutPlayerReset(NUFPAR *parser, void *) {
    SockEdgeView *v = (SockEdgeView *)sockpar_sock;
    v = (SockEdgeView *)sockpar_sock;
    ((SockEdgeView *)sockpar_sock)->e[((SockEdgeView *)sockpar_sock)->count].id = NuFParGetInt(parser);
    NuFParGetWord(parser);
    return NuStrCpy(((SockEdgeView *)sockpar_sock)->e[((SockEdgeView *)sockpar_sock)->count++].name, parser->word_buf);
}

// from saga legoapi/props/system/socksysall.cpp (32 socks here, not 64)
extern "C" void SockSys_Configure(SOCKSYS *sock_sys, char *config, i32 unused, VARIPTR *buf, VARIPTR *buf_end, NUGSCN *gscn) {
    NUFPAR *parser;
    i32 inside_sock;
    i32 sock_index;

    if (sock_sys == NULL || config == NULL || gscn == NULL) {
        return;
    }

    parser = NuFParCreateMem("socks", config, 0xffff);
    if (parser == NULL) {
        return;
    }

    sockpar_scene = gscn;
    sockpar_buffer_ptr = buf;
    sockpar_buffer_end = buf_end;
    NuFParPushComCTX(parser, SockSys_ConfigKeywords);

    inside_sock = 0;
    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (parser->word_buf[0] == '\0') {
            continue;
        }

        if (inside_sock) {
            if (NuStrICmp(parser->word_buf, "sock_end") == 0) {
                inside_sock = 0;
            } else {
                NuFParInterpretWordCTX(parser, NULL);
            }
        } else if (NuStrICmp(parser->word_buf, "sock_start") == 0) {
            sock_index = NuFParGetInt(parser);
            if ((u32)sock_index <= 0x7f) {
                inside_sock = 1;
                sockpar_sock = &sock_sys->socks[sock_index];
            }
        }
    }
    NuFParDestroy(parser);
}

f32 CalculateDistanceToNearestEnd(NUVEC *position, SOCKPOSITION *resolved, i32 unused, SOCKSYS *system);

void Unk_009b9dc0(Unk681ca0Sock **socks, u32 index) {
    g_unk00ad39bc[0] = 0;
    // NOLINTNEXTLINE(clang-diagnostic-array-bounds)
    g_unk00ad39bc[1] = 0;
    // NOLINTNEXTLINE(clang-diagnostic-array-bounds)
    g_unk00ad39bc[2] = 0;
    // NOLINTNEXTLINE(clang-diagnostic-array-bounds)
    g_unk00ad39bc[3] = 0;
    for (i32 i = 0; i < 0x80; i += 4) {
        if (!((*socks)[i].flags & 0x100)) {
            g_unk00ad39bc[(u32)(i) >> 5] |= 1 << ((i) & 0x1f);
        }
        (*socks)[i].flags |= 0x100;
        if (!((*socks)[i + 1].flags & 0x100)) {
            g_unk00ad39bc[(u32)(i + 1) >> 5] |= 1 << ((i + 1) & 0x1f);
        }
        (*socks)[i + 1].flags |= 0x100;
        if (!((*socks)[i + 2].flags & 0x100)) {
            g_unk00ad39bc[(u32)(i + 2) >> 5] |= 1 << ((i + 2) & 0x1f);
        }
        (*socks)[i + 2].flags |= 0x100;
        if (!((*socks)[i + 3].flags & 0x100)) {
            g_unk00ad39bc[(u32)(i + 3) >> 5] |= 1 << ((i + 3) & 0x1f);
        }
        (*socks)[i + 3].flags |= 0x100;
    }
    (*socks)[index].flags &= ~0x100;
}

void FUN_009b9f00(Unk681ca0Sock **socks) {
    for (i32 i = 0; i < 0x80; i += 4) {
        if (g_unk00ad39bc[(u32)i >> 5] & (1 << (i & 0x1f))) {
            (*socks)[i].flags &= ~0x100;
        }
        if (g_unk00ad39bc[(u32)(i + 1) >> 5] & (1 << ((i + 1) & 0x1f))) {
            (*socks)[i + 1].flags &= ~0x100;
        }
        if (g_unk00ad39bc[(u32)(i + 2) >> 5] & (1 << ((i + 2) & 0x1f))) {
            (*socks)[i + 2].flags &= ~0x100;
        }
        if (g_unk00ad39bc[(u32)(i + 3) >> 5] & (1 << ((i + 3) & 0x1f))) {
            (*socks)[i + 3].flags &= ~0x100;
        }
    }
}

#define SOCK_FLAG_SCALE_LATERAL_OFFSET 0x200

void SockRotationMatrix(SOCKSYS *system, SOCKPOSITION *position, NUMTX *out, i32 stride, i32 mode) {
    i32 first;
    i32 last;
    i32 i;
    SOCK *sock;
    i32 segment;
    NUVEC *a;
    NUVEC *b;
    NUVEC *c;
    NUVEC *d;
    f32 base_width;
    f32 base_height;
    f32 ratio;
    f32 first_width;
    f32 second_width;
    f32 width;
    f32 first_height;
    f32 second_height;
    f32 height;
    SOCKSEGMENT *segments[4];
    i32 samples[4];
    NUVEC right;
    NUVEC up;
    NUVEC forward;
    NUQUAT result;
    f32 widths[4];
    f32 heights[4];
    NUMTX matrices[4];
    NUQUAT quats[4];

    NuMtxSetIdentity(out);
    if (position->sock_index == -1) {
        return;
    }
    if (mode == 4 || mode == 5) {
        first = 0;
        last = 3;
    } else {
        first = 1;
        last = 2;
    }
    sock = &system->socks[position->sock_index];
    segment = position->segment;
    samples[1] = position->segment;
    samples[1] -= segment % stride;
    samples[2] = samples[1] + stride;
    samples[3] = samples[2] + stride;
    samples[0] = samples[1] - stride;
    if (samples[0] < 0) {
        samples[0] = 0;
    }
    if (samples[2] > sock->length) {
        samples[2] = sock->length;
    }
    if (samples[3] > sock->length) {
        samples[3] = sock->length;
    }
    for (i = first; i <= last; ++i) {
        segments[i] = &sock->segments[samples[i]];
    }
    for (i = first; i <= last; ++i) {
        NuMtxSetIdentity(&matrices[i]);
        a = &sock->a->pts[samples[i]];
        b = &sock->b->pts[samples[i]];
        c = &sock->c->pts[samples[i]];
        d = &sock->d->pts[samples[i]];
        right.x = (b->x - a->x) + (c->x - d->x);
        right.y = (b->y - a->y) + (c->y - d->y);
        right.z = (b->z - a->z) + (c->z - d->z);
        up.x = (b->x - c->x) + (a->x - d->x);
        up.y = (b->y - c->y) + (a->y - d->y);
        up.z = (b->z - c->z) + (a->z - d->z);
        widths[i] = NuVecMag(&right);
        heights[i] = NuVecMag(&up);
        NuVecNorm(&right, &right);
        NuVecNorm(&up, &up);
        NuVecCross(&forward, &right, &up);
        NuVecNorm(&forward, &forward);
        NuVecCross(&up, &forward, &right);
        NuVecNorm(&up, &up);
        *(NUVEC *)&matrices[i].m00 = right;
        *(NUVEC *)&matrices[i].m10 = up;
        *(NUVEC *)&matrices[i].m20 = forward;
        NuMtxToQuat(&matrices[i], &quats[i]);
    }
    a = &sock->a->pts[0];
    b = &sock->b->pts[0];
    c = &sock->c->pts[0];
    d = &sock->d->pts[0];
    right.x = (b->x - a->x) + (c->x - d->x);
    right.y = (b->y - a->y) + (c->y - d->y);
    right.z = (b->z - a->z) + (c->z - d->z);
    up.x = (b->x - c->x) + (a->x - d->x);
    up.y = (b->y - c->y) + (a->y - d->y);
    up.z = (b->z - c->z) + (a->z - d->z);
    base_width = NuVecMag(&right);
    base_height = NuVecMag(&up);
    ratio = position->ratio;
    ratio += (f32)(segment % stride);
    ratio /= (f32)stride;
    if (sock->flags & SOCK_FLAG_SCALE_LATERAL_OFFSET) {
        first_width = widths[1] / base_width;
        second_width = widths[2] / base_width;
        width = (1.0f - ratio) * first_width + second_width * ratio;
        if (width <= 1.0f) {
            sock->camera_local_x_ratio = sock->camera_lateral_ratio * width;
        } else {
            sock->camera_local_x_ratio = sock->camera_lateral_ratio + (1.0f - sock->camera_lateral_ratio) * (1.0f - 1.0f / width);
        }
        first_height = heights[1] / base_height;
        second_height = heights[2] / base_height;
        height = (1.0f - ratio) * first_height + second_height * ratio;
        if (height <= 1.0f) {
            sock->camera_vertical_ratio = sock->camera_lateral_ratio * height;
        } else {
            sock->camera_vertical_ratio = sock->camera_lateral_ratio + (1.0f - sock->camera_lateral_ratio) * (1.0f - 1.0f / height);
        }
        if (width > 1.0f) {
            sock->look_ratio_xz = sock->look_width / width;
        }
        if (height > 1.0f) {
            sock->look_ratio_y = sock->look_height / height;
        }
    } else {
        sock->camera_vertical_ratio = sock->camera_lateral_ratio;
        sock->camera_local_x_ratio = sock->camera_vertical_ratio;
    }
    if (mode == 1) {
        out->m00 = matrices[1].m00 + (matrices[2].m00 - matrices[1].m00) * ratio;
        out->m01 = matrices[1].m01 + (matrices[2].m01 - matrices[1].m01) * ratio;
        out->m02 = matrices[1].m02 + (matrices[2].m02 - matrices[1].m02) * ratio;
        out->m10 = matrices[1].m10 + (matrices[2].m10 - matrices[1].m10) * ratio;
        out->m11 = matrices[1].m11 + (matrices[2].m11 - matrices[1].m11) * ratio;
        out->m12 = matrices[1].m12 + (matrices[2].m12 - matrices[1].m12) * ratio;
        out->m20 = matrices[1].m20 + (matrices[2].m20 - matrices[1].m20) * ratio;
        out->m21 = matrices[1].m21 + (matrices[2].m21 - matrices[1].m21) * ratio;
        out->m22 = matrices[1].m22 + (matrices[2].m22 - matrices[1].m22) * ratio;
        NuVecNorm((NUVEC *)&out->m00, (NUVEC *)&out->m00);
        NuVecNorm((NUVEC *)&out->m10, (NUVEC *)&out->m10);
        NuVecNorm((NUVEC *)&out->m20, (NUVEC *)&out->m20);
    } else if (mode == 2) {
        NuQuatLerp(&result, &quats[1], &quats[2], ratio);
        NuQuatToMtx(&result, out);
    } else if (mode == 3) {
        NuQuatSlerp(&result, &quats[1], &quats[2], ratio);
        NuQuatToMtx(&result, out);
    } else if (mode == 4) {
        NuQuatCubicInterpolation(&result, &quats[0], &quats[1], &quats[2], &quats[3], ratio);
        NuQuatToMtx(&result, out);
    } else if (mode == 5) {
        NuQuatHermiteInterpolation(&result, &quats[0], &quats[1], &quats[2], &quats[3], ratio);
        NuQuatToMtx(&result, out);
    } else {
        *out = matrices[1];
    }
}

#define SOCK_FLAG_TURN_OFF 0x100

void SockOn(SOCKSYS *sys, i32 index) {
    if (sys != NULL && (u32)index <= 127 && (sys->socks[index].flags & SOCK_FLAG_TURN_OFF) != 0) {
        sys->socks[index].flags &= ~SOCK_FLAG_TURN_OFF;
    }
}

void SockOff(SOCKSYS *sys, i32 index) {
    if (sys != NULL && (u32)index <= 127 && (sys->socks[index].flags & SOCK_FLAG_TURN_OFF) == 0) {
        sys->socks[index].flags |= SOCK_FLAG_TURN_OFF;
    }
}

// from saga-pc nu2api/socksysall.c
void SockSysSetObjectVisibility(SOCKSYS *system, i32 index, i32 visible) {
    if (system != NULL) {
        SOCK *sock = &system->socks[index];
        if (sock->objects != NULL) {
            i32 i;

            for (i = 0; i < sock->object_count; ++i) {
                NuSpecialSetVisibility(&sock->objects[i], visible, 0);
            }
        }
    }
}
