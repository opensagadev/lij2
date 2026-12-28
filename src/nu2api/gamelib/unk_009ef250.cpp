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
extern i32 complexsockposition_forcesock;
extern NUVEC temp_sockmidpos;
extern NUVEC temp_sockcampos;

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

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

f32 SockSplineLength(NUGSPLINE *spline, i32 closed);

static i32 SockOnOrOutsidePlane(NUVEC *point, NUVEC *plane_point, NUVEC *normal) {
    return normal->x * (point->x - plane_point->x) + normal->y * (point->y - plane_point->y) + normal->z * (point->z - plane_point->z) >=
           0.0f;
}

int TriangleWindingTest(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy);

f32 RatioBetweenPlanes(NUVEC *point, NUVEC *point_a, NUVEC *normal_a, NUVEC *point_b, NUVEC *normal_b);

#define SOCK_FLAG_NO_CD 1

f32 FUN_0067e680(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d, NUVEC *e);

SOCKROT *SockRailAngles(SOCK *sock, NUGSPLINE *spline, SOCKROT *rotations);

void SockSysPointAlongSpline(NUVEC *result, NUGSPLINE *spline, i32 segment, i32 next_segment, f32 ratio);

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

extern SOCKPOSITION *TempBestSPos;
extern SOCKPOSITION TempSPosList[4];
extern i32 TempSPosCount;
extern NUVEC temp_pos;
void SetSockBit(SOCK *sock, i32 index);

i32 SockBitSet(SOCK *sock, i32 index);

#define SOCK_FLAG_TURN_OFF 0x100

void SockSys_GenerateData(SOCKSYS *sock_sys, VARIPTR *buf, VARIPTR buf_end) {
    SOCK *sock;
    i32 sock_index;

    if (sock_sys == NULL) {
        return;
    }

    sock = sock_sys->socks;
    for (sock_index = 0; sock_index < 0x80; ++sock_index, ++sock) {
        SOCKSEGMENT *segment;
        i32 segment_index;
        f32 distance_from_start;

        if (sock->valid == 0) {
            continue;
        }

        if (buf->addr + sock->cam->length * sizeof(SOCKROT) >= buf_end.addr) {
            return;
        }
        sock->cam_rotations = (SOCKROT *)buf->void_ptr;
        buf->void_ptr = SockRailAngles(sock, sock->cam, sock->cam_rotations);

        if (buf->addr + sock->cam->length * sizeof(SOCKROT) >= buf_end.addr) {
            return;
        }
        sock->mid_rotations = (SOCKROT *)buf->void_ptr;
        buf->void_ptr = SockRailAngles(sock, sock->mid, sock->mid_rotations);

        if (buf->addr + sock->cam->length * sizeof(SOCKSEGMENT) >= buf_end.addr) {
            return;
        }
        sock->segments = (SOCKSEGMENT *)buf->void_ptr;
        segment = sock->segments;
        distance_from_start = 0.0f;
        for (segment_index = 0; segment_index < sock->cam->length; ++segment_index, ++segment) {
            i32 next = (segment_index + 1) % sock->cam->length;

            if ((sock->flags & SOCK_FLAG_NO_CD) == 0) {
                NuVecSurfaceNormal(&segment->planes[0], &sock->a->pts[segment_index], &sock->b->pts[segment_index],
                                   &sock->d->pts[segment_index]);
                NuVecSurfaceNormal(&segment->planes[1], &sock->a->pts[next], &sock->b->pts[next], &sock->b->pts[segment_index]);
                NuVecSurfaceNormal(&segment->planes[2], &sock->b->pts[next], &sock->c->pts[next], &sock->c->pts[segment_index]);
                NuVecSurfaceNormal(&segment->planes[3], &sock->c->pts[next], &sock->d->pts[next], &sock->d->pts[segment_index]);
                NuVecSurfaceNormal(&segment->planes[4], &sock->d->pts[next], &sock->a->pts[next], &sock->a->pts[segment_index]);
                NuVecSurfaceNormal(&segment->planes[5], &sock->b->pts[next], &sock->a->pts[next], &sock->c->pts[next]);
                NuVecAdd(&segment->midpoint, &sock->a->pts[segment_index], &sock->b->pts[segment_index]);
                NuVecAdd(&segment->midpoint, &segment->midpoint, &sock->c->pts[segment_index]);
                NuVecAdd(&segment->midpoint, &segment->midpoint, &sock->d->pts[segment_index]);
                NuVecScale(&segment->midpoint, &segment->midpoint, 0.25f);
                NuVecAdd(&segment->next_midpoint, &sock->a->pts[next], &sock->b->pts[next]);
                NuVecAdd(&segment->next_midpoint, &segment->next_midpoint, &sock->c->pts[next]);
                NuVecAdd(&segment->next_midpoint, &segment->next_midpoint, &sock->d->pts[next]);
                NuVecScale(&segment->next_midpoint, &segment->next_midpoint, 0.25f);
                segment->max = sock->a->pts[segment_index];
                segment->min = segment->max;
                AdjustMinMaxBox(&sock->b->pts[segment_index], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->c->pts[segment_index], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->d->pts[segment_index], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->a->pts[next], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->b->pts[next], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->c->pts[next], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->d->pts[next], &segment->min, &segment->max);
            } else {
                NuVecAdd(&segment->midpoint, &sock->a->pts[segment_index], &sock->b->pts[segment_index]);
                NuVecScale(&segment->midpoint, &segment->midpoint, 0.5f);
                NuVecAdd(&segment->next_midpoint, &sock->a->pts[next], &sock->b->pts[next]);
                NuVecScale(&segment->next_midpoint, &segment->next_midpoint, 0.5f);
                segment->max = sock->a->pts[segment_index];
                segment->min = segment->max;
                AdjustMinMaxBox(&sock->b->pts[segment_index], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->a->pts[next], &segment->min, &segment->max);
                AdjustMinMaxBox(&sock->b->pts[next], &segment->min, &segment->max);
            }

            if (sock->mid != NULL) {
                segment->length = NuVecDist(&sock->mid->pts[segment_index], &sock->mid->pts[next], NULL);
            } else {
                segment->length = NuVecDist(&sock->segments[segment_index].midpoint, &sock->segments[segment_index].next_midpoint, NULL);
            }
            segment->distance_from_start = distance_from_start;
            distance_from_start += segment->length;
        }

        if (sock->mid != NULL) {
            sock->loop_length = SockSplineLength(sock->mid, sock->looped);
        } else {
            i32 segment_count;

            sock->loop_length = 0.0f;
            segment_count = sock->length;
            if (sock->looped != 0) {
                ++segment_count;
            }
            for (segment_index = 0; segment_index < segment_count; ++segment_index) {
                sock->loop_length += NuVecDist(&sock->segments[segment_index].midpoint, &sock->segments[segment_index].next_midpoint, NULL);
            }
        }
        buf->void_ptr = segment;
    }

    buf->addr = (buf->addr + 15) & ~15u;
    sock = sock_sys->socks;
    for (sock_index = 0; sock_index < 0x80; ++sock_index, ++sock) {
        SOCK *other;
        i32 other_index;

        if (sock->valid == 0) {
            continue;
        }
        other = sock_sys->socks;
        for (other_index = 0; other_index < 0x80; ++other, ++other_index) {
            i32 ignore_y;
            i32 segment_count;
            i32 other_segment_count;
            i32 segment;
            i32 overlap;

            if (other_index == sock_index || other->valid == 0) {
                continue;
            }
            if ((sock->flags & SOCK_FLAG_NO_CD) != 0 || (other->flags & SOCK_FLAG_NO_CD) != 0) {
                ignore_y = 1;
            } else {
                ignore_y = 0;
            }
            if (sock->max.x < other->min.x || sock->min.x > other->max.x || sock->max.z < other->min.z || sock->min.z > other->max.z ||
                (!ignore_y && (sock->max.y < other->min.y || sock->min.y > other->max.y))) {
                SetSockBit(sock, other_index);
            } else {
                segment_count = sock->length;
                if (sock->looped != 0) {
                    ++segment_count;
                }
                other_segment_count = other->length;
                if (other->looped != 0) {
                    ++other_segment_count;
                }
                overlap = 0;
                for (segment = 0; segment < segment_count; ++segment) {
                    i32 other_segment;

                    for (other_segment = 0; other_segment < other_segment_count; ++other_segment) {
                        if (sock->segments[segment].max.x >= other->segments[other_segment].min.x &&
                            sock->segments[segment].min.x <= other->segments[other_segment].max.x &&
                            sock->segments[segment].max.z >= other->segments[other_segment].min.z &&
                            sock->segments[segment].min.z <= other->segments[other_segment].max.z &&
                            (ignore_y || (sock->segments[segment].max.y >= other->segments[other_segment].min.y &&
                                          sock->segments[segment].min.y <= other->segments[other_segment].max.y))) {
                            overlap = 1;
                            break;
                        }
                    }
                    if (overlap) {
                        break;
                    }
                }
                if (!overlap) {
                    SetSockBit(sock, other_index);
                }
            }
        }
    }
}

void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result) {
    f32 best_distance;
    SOCKPOSITION *best;
    i32 checked;
    i32 candidate_count;
    i32 sockets_to_check;
    i32 forced_sock;
    u32 candidate_mask;
    i32 fallback_search;
    i32 excluded_socket_seen;
    i32 original_prior_sock;
    SOCKPOSITION *positions;
    f32 distance;

    fallback_search = 0;
    if (sock_sys == NULL) {
        result->sock_index = -1;
        result->segment = -1;
        result->flags = 0;
        return;
    }

    original_prior_sock = prior_sock;
    forced_sock = complexsockposition_forcesock;
    complexsockposition_forcesock = -1;
    positions = TempSPosList;
    memset(positions, 0, sizeof(SOCKPOSITION) * 4);
    candidate_count = 0;
    best = NULL;
    best_distance = 1000000.0f;
    temp_pos = *position;

    sockets_to_check = 0x80;
    if (forced_sock != -1) {
        prior_sock = forced_sock;
        prior_segment = -1;
        sockets_to_check = 1;
    }
    if (prior_sock == -1) {
        prior_sock = 0;
        prior_segment = -1;
    }

retry:
    candidate_mask = 0;
    excluded_socket_seen = 0;

    for (checked = 0; checked < sockets_to_check; ++checked) {
        if ((sock_sys->socks[prior_sock].flags & SOCK_FLAG_TURN_OFF) == 0) {
            if (forced_sock == -1 && !fallback_search && original_prior_sock != -1 && prior_sock != original_prior_sock &&
                SockBitSet(&sock_sys->socks[original_prior_sock], prior_sock)) {
                excluded_socket_seen = 1;
            } else {
                distance = BestSockPosition(sock_sys, position, &positions[candidate_count], prior_sock, prior_segment);
                if (positions[candidate_count].sock_index != -1) {
                    positions[candidate_count].midpoint = temp_sockmidpos;
                    positions[candidate_count].camera_position = temp_sockcampos;
                    if (best == NULL || distance < best_distance) {
                        best = &positions[candidate_count];
                        best_distance = distance;
                    }
                    candidate_mask |= 1U << prior_sock;
                    ++candidate_count;
                    if (candidate_count == 4) {
                        break;
                    }
                }
            }
        }
        prior_sock = (prior_sock + 1) % 0x80;
        prior_segment = -1;
    }

    if (best != NULL) {
        *result = *best;
        result->candidate_mask = candidate_mask;
        result->flags = 0;
        if (fallback_search) {
            result->flags |= 1;
        }
    } else if (excluded_socket_seen) {
        fallback_search = 1;
        prior_sock = 0;
        prior_segment = -1;
        forced_sock = -1;
        candidate_count = 0;
        sockets_to_check = 0x80;
        goto retry;
    } else {
        result->sock_index = -1;
        result->segment = -1;
        result->flags = 0;
    }
    result->candidate_count = (i8)candidate_count;
    TempBestSPos = best;
    TempSPosCount = candidate_count;
    memcpy(TempSLoc, result, sizeof(TempSLoc));
}
