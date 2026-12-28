// from lb1 nu2api/gamelib/unk_0067e270.cpp

#include "../nu3d/nuhspecial.h"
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
NUFPCOMJMP SockSys_ConfigKeywords[] = {
    {"circuit", (void (*)(NUFPAR *))SockParCircuit},
    {"current_speed", (void (*)(NUFPAR *))Unk_009b8ad0},
    {"mid_range_inner", (void (*)(NUFPAR *))SockParMidRangeInner},
    {"mid_range_outer", (void (*)(NUFPAR *))SockParMidRangeOuter},
    {"mid_force_yscale", (void (*)(NUFPAR *))Unk_009b8b50},
    {"mid_force", SockParMidforce},
    {"mid_force_down", (void (*)(NUFPAR *))SockParMidForceDown},
    {"mid_force_yscale", (void (*)(NUFPAR *))Unk_009b8c10},
    {"cam_scale_lateral", (void (*)(NUFPAR *))SockParCamScaleLateral},
    {"cam_look_ratio", (void (*)(NUFPAR *))SockParCamLookRatio},
    {"cam_look_ratio_y", (void (*)(NUFPAR *))SockParCamLockRatioY},
    {"campos_seek", (void (*)(NUFPAR *))SockParCamPosSeek},
    {"camang_seek", (void (*)(NUFPAR *))SockParCamAngSeek},
    {"cam_segments_ahead", (void (*)(NUFPAR *))SockParCamSegAhead},
    {"cam_lateral_ratio", (void (*)(NUFPAR *))SockParCamLateralRatio},
    {"cam_vertical_ratio", (void (*)(NUFPAR *))Unk_009b8e10},
    {"cam_offset", (void (*)(NUFPAR *))SockParCamOffset},
    {"cam_x_offset", (void (*)(NUFPAR *))Unk_009b8e70},
    {"cam_y_offset", (void (*)(NUFPAR *))Unk_009b8e90},
    {"cam_z_offset", (void (*)(NUFPAR *))Unk_009b8eb0},
    {"cam_rail_offset", (void (*)(NUFPAR *))Unk_009b8ed0},
    {"cam_arena_offset", (void (*)(NUFPAR *))Unk_009b8ef0},
    {"offset_blend_ratio", (void (*)(NUFPAR *))SockParOffsetBlendRatio},
    {"offset_blend_x_ratio", (void (*)(NUFPAR *))Unk_009b8f50},
    {"offset_blend_y_ratio", (void (*)(NUFPAR *))Unk_009b8f70},
    {"offset_blend_z_ratio", (void (*)(NUFPAR *))Unk_009b8f90},
    {"cam_dist_to_target_xz", (void (*)(NUFPAR *))SockParCamDistToTargetXZ},
    {"cam_pullback_yref", (void (*)(NUFPAR *))SockParCamPullBackYRef},
    {"cam_dist_to_target", (void (*)(NUFPAR *))SockParCamDistToTarget},
    {"cam_dist_ratio", (void (*)(NUFPAR *))Unk_009b9020},
    {"ignore_socks", (void (*)(NUFPAR *))FUN_009b91e0},
    {"y_limits", (void (*)(NUFPAR *))SockParYLimits},
    {"turn_off", (void (*)(NUFPAR *))SockParTurnOff},
    {"name", (void (*)(NUFPAR *))SockParseName},
    {"move_angle", (void (*)(NUFPAR *))SockParMoveAngle},
    {"cam_behind_setting", (void (*)(NUFPAR *))SockParCamBehind},
    {"cam_blend_time", (void (*)(NUFPAR *))Unk_006806c0},
    {"cam_1player_zoom", (void (*)(NUFPAR *))Unk_009b9110},
    {"cam_pullback_ratio", (void (*)(NUFPAR *))Unk_009b9130},
    {"cam_pullback_ratio_xz", (void (*)(NUFPAR *))SockParPullbackRatioXZ},
    {"cam_height_above_terrain", (void (*)(NUFPAR *))SockParCamHeightAboveTerrain},
    {"cam_shake", (void (*)(NUFPAR *))Unk_009b91a0},
    {"set_misc_1", (void (*)(NUFPAR *))SockParMisc1},
    {"set_misc_2", (void (*)(NUFPAR *))SockParMisc2},
    {"obj", (void (*)(NUFPAR *))SockParObj},
    {"blend", (void (*)(NUFPAR *))SockParBlend},
    {"CamCharCloseLift", (void (*)(NUFPAR *))Unk_00680a10},
    {"CamMinDist", (void (*)(NUFPAR *))Unk_00680a30},
    {"CamRangeOfEffect", (void (*)(NUFPAR *))Unk_00680a50},
    {"CamTiltAngChange", (void (*)(NUFPAR *))Unk_00680a70},
    {"CamTiltAngRate", (void (*)(NUFPAR *))Unk_00680a90},
    {"CamTiltDist", (void (*)(NUFPAR *))Unk_00680ab0},
    {"CamTiltHeight", (void (*)(NUFPAR *))SockCamATSTTILT},
    {"ManCam_MAX_X", (void (*)(NUFPAR *))SockCamATSTTILTRATE},
    {"ManCam_MAX_Y", (void (*)(NUFPAR *))Unk_00680b10},
    {"TerrainCamInActive", (void (*)(NUFPAR *))Unk_00680b30},
    {"MaxPoiCamBackoffDist", (void (*)(NUFPAR *))Unk_009b9460},
    {"CamCutPlayerReset", (void (*)(NUFPAR *))SockParCamCutPlayerReset},
    {"GAME", (void (*)(NUFPAR *))Unk_009b95f0},
    {0, 0},
};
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
};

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

static f32 BestSockPosition(SOCKSYS *sock_sys, NUVEC *point, SOCKPOSITION *result, i32 sock_index, i32 prior_segment) {
    NUVEC *a0 = NULL;
    NUVEC *b0 = NULL;
    NUVEC *c0 = NULL;
    NUVEC *d0 = NULL;
    NUVEC *a1 = NULL;
    NUVEC *b1 = NULL;
    NUVEC *c1 = NULL;
    NUVEC *d1 = NULL;
    i32 segment = 0;
    i32 next = 0;
    i32 initial_segment = 0;
    i32 ascending_segment = 0;
    i32 descending_segment = 0;
    i32 direction = 0;
    i32 exhausted_directions = 0;
    i32 segment_count = 0;
    SOCK *sock = NULL;
    f32 distance_squared = 0.0f;
    SOCKSEGMENT *segment_data = NULL;
    i32 inside;
    sock = &sock_sys->socks[sock_index];
    result->sock_index = -1;
    if (sock->valid == 0) {
        return 0.0f;
    }

    if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
        if (point->x < sock->min.x || point->x > sock->max.x || point->y < sock->min.y || point->y > sock->max.y ||
            point->z < sock->min.z || point->z > sock->max.z) {
            return 0.0f;
        }
    } else {
        if (point->x < sock->min.x || point->x > sock->max.x || point->z < sock->min.z || point->z > sock->max.z) {
            return 0.0f;
        }
    }

    if (sock->looping != 0) {
        segment_count = sock->length + 1;
    } else {
        segment_count = sock->length;
    }
    if (prior_segment == -1) {
        initial_segment = segment_count / 2;
    } else {
        initial_segment = prior_segment;
    }
    ascending_segment = initial_segment + 1;
    descending_segment = initial_segment - 1;
    direction = 0;
    exhausted_directions = 0;

    for (;;) {
        if (direction == 0) {
            segment = initial_segment;
        } else if (direction == 1) {
            segment = ascending_segment;
            ++ascending_segment;
        } else {
            segment = descending_segment;
            --descending_segment;
        }

        if (segment >= 0 && segment < segment_count) {
            next = segment + 1;
            if (next == segment_count && sock->looping != 0) {
                next = 0;
            }
            a0 = &sock->a->pts[segment];
            b0 = &sock->b->pts[segment];
            a1 = &sock->a->pts[next];
            b1 = &sock->b->pts[next];
            segment_data = &sock->segments[segment];
            inside = 0;
            if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
                c0 = &sock->c->pts[segment];
                d0 = &sock->d->pts[segment];
                c1 = &sock->c->pts[next];
                d1 = &sock->d->pts[next];
                if (point->x >= segment_data->min.x && point->x <= segment_data->max.x && point->y >= segment_data->min.y &&
                    point->y <= segment_data->max.y && point->z >= segment_data->min.z && point->z <= segment_data->max.z) {
                    if (SockOnOrOutsidePlane(point, a0, &segment_data->planes[0]) &&
                        SockOnOrOutsidePlane(point, a1, &segment_data->planes[1]) &&
                        SockOnOrOutsidePlane(point, b1, &segment_data->planes[2]) &&
                        SockOnOrOutsidePlane(point, c1, &segment_data->planes[3]) &&
                        SockOnOrOutsidePlane(point, d1, &segment_data->planes[4]) &&
                        SockOnOrOutsidePlane(point, b1, &segment_data->planes[5])) {
                        inside = 1;
                    }
                }
            } else if (point->x >= segment_data->min.x && point->x <= segment_data->max.x && point->z >= segment_data->min.z &&
                       point->z <= segment_data->max.z) {
                if (TriangleWindingTest(point->x, point->z, b0->x, b0->z, a0->x, a0->z) &&
                    TriangleWindingTest(point->x, point->z, a0->x, a0->z, a1->x, a1->z) &&
                    TriangleWindingTest(point->x, point->z, a1->x, a1->z, b1->x, b1->z) &&
                    TriangleWindingTest(point->x, point->z, b1->x, b1->z, b0->x, b0->z)) {
                    inside = 1;
                }
            }
            if (inside != 0) {
                result->sock_index = (i8)sock_index;
                result->segment = (i16)segment;
                if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
                    result->ratio = RatioBetweenPlanes(point, a0, &segment_data->planes[0], c1, &segment_data->planes[5]);
                } else {
                    result->ratio = FUN_0067e680(point, b0, a0, b1, a1);
                }
                result->next_segment = (i16)next;
                SockSysPointAlongMID(sock, result, &temp_sockmidpos);
                distance_squared = NuVecDistSqr(point, &temp_sockmidpos, NULL);
                FillSockPosition(sock_sys, result);
                memcpy(TempSLoc, result, sizeof(TempSLoc));
                return distance_squared;
            }
        } else {
            exhausted_directions |= direction;
        }
        if (exhausted_directions == 3) {
            return 1000000.0f;
        }
        if (direction == 1) {
            direction = 2;
        } else {
            direction = 1;
        }
    }
}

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
    if (index > 0x1f) {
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
        for (index = 0; index < 32; ++index, ++sock) {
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

// does not compile yet: C2039: 'look_width' : is not a member of 'SOCK_s'

// from saga-pc nu2api/socksysall.c
void SockParCamLookRatio(NUFPAR *parser, void *context) {
    f32 ratio = NuFParGetFloat(parser);
    if (ratio < 0.0f) {
        ratio = 0.0f;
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
        return NuStrCpy((char *)sockpar_sock + 0xe0, parser->word_buf);
    }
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
    char pad0[0x138];
    i32 count; // 0x138

    struct {
        i32 id;
        char name[0x20];
    } e[1]; // 0x13c
};

void SockCamATSTTILT(NUFPAR *parser, void *);

void SockCamATSTTILTRATE(NUFPAR *parser, void *);

void Unk_00680b10(NUFPAR *parser, void *);

void Unk_00680b30(NUFPAR *, void *);

void Unk_009b9460(NUFPAR *parser, void *) {
    sockpar_sock->f130 = NuFParGetFloat(parser);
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
};

struct Unk681ca0Sys {
    Unk681ca0Sock *socks;
};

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

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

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
