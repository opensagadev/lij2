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
extern i32 LastSingleSockWeWereIn;

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

void SockSysPointAlongSpline(NUVEC *result, NUGSPLINE *spline, i32 segment, i32 next_segment, f32 ratio);

extern SOCKPOSITION TempSPosList[4];
extern i32 TempSPosCount;
i32 SockBitSet(SOCK *sock, i32 index);

i32 SockSegmentsAhead(SOCK *sock, i32 segment, i32 *from_segment, i32 *to_segment);

f32 EnforceSockYLimits(f32 y, SOCKPOSITION *position, SOCKSYS *sock_sys);

struct Unk681ca0Sock {
    char pad0[0x68];
    i16 flags;
    char pad6a[0x184 - 0x6a];
};

void PerspectMidPoint(NUVEC *result, NUVEC *first, NUVEC *second, NUVEC *camera_position);

f32 CalculateDistanceToSpecificSideOrEnd(i32 side, NUVEC *position, SOCKPOSITION *resolved, i32 unused, SOCKSYS *system);

void Unk_009b9dc0(Unk681ca0Sock **socks, u32 index);

void FUN_009b9f00(Unk681ca0Sock **socks);

void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION *result);

extern "C" f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);

static f32 SockFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

i32 SockSysCamera(SOCKSYS *sock_sys, NUVEC *fallback_camera_position, i32 socket_changed, NUVEC *player_camera_positions,
                  NUVEC *player_positions, i32 player_count, SOCKPOSITION *camera_socket_position, NUVEC *camera_position,
                  NUVEC *camera_target, f32 *overlap_blend, f32 *position_seek, f32 *angle_seek, f32 *camera_shake, f32 *separation_scale) {
    NUVEC average_camera_position;
    NUVEC average_player_position;
    NUVEC accumulated_target;
    NUVEC candidate_camera;
    NUVEC look_position;
    NUVEC displacement;
    NUVEC local_right;
    NUVEC local_x;
    NUVEC local_y;
    i32 i;
    f32 magnitude;
    f32 side;
    f32 half_width;
    f32 height_sum;
    f32 pair_offset;
    f32 working_scale;
    f32 two_player_pullback;
    f32 single_player_pullback;
    f32 camera_height_above_ground;
    i32 contributing_sockets;
    SOCKPOSITION *candidate;
    SOCK *sock;
    f32 projection_x;
    f32 projection_y;
    f32 lateral_ratio;
    i32 have_limit;
    i32 changed = socket_changed;
    u16 pitch;
    u16 yaw;
    NUVEC scratch;
    i32 player;
    f32 rounded_player_count;

    scratch.x = 0.0f;
    scratch.y = 0.0f;
    scratch.z = 0.0f;
    if (sock_sys == NULL) {
        return 0;
    }

    average_camera_position.x = average_camera_position.y = average_camera_position.z = 0.0f;
    average_player_position.x = average_player_position.y = average_player_position.z = 0.0f;
    for (player = 0; player < player_count; ++player) {
        NuVecAdd(&average_camera_position, &average_camera_position, &player_camera_positions[player]);
        NuVecAdd(&average_player_position, &average_player_position, &player_positions[player]);
    }
    rounded_player_count = (f32)player_count;
    working_scale = 1.0f / rounded_player_count;
    NuVecScale(&average_camera_position, &average_camera_position, working_scale);
    NuVecScale(&average_player_position, &average_player_position, working_scale);

    if (player_count == 2 && changed == 0) {
        PerspectMidPoint(camera_target, &player_camera_positions[0], &player_camera_positions[1], fallback_camera_position);
    } else {
        *camera_target = average_camera_position;
    }

    ComplexSockPosition(sock_sys, &average_camera_position, camera_socket_position->sock_index, camera_socket_position->segment,
                        camera_socket_position);
    if (camera_socket_position->sock_index == -1) {
        *camera_position = *fallback_camera_position;
        return 0;
    }

    camera_position->x = camera_position->y = camera_position->z = 0.0f;
    accumulated_target.x = accumulated_target.y = accumulated_target.z = 0.0f;
    contributing_sockets = 0;
    if (overlap_blend != NULL) {
        *overlap_blend = 0.0f;
    }
    if (position_seek != NULL) {
        *position_seek = 0.0f;
    }
    if (angle_seek != NULL) {
        *angle_seek = 0.0f;
    }
    if (camera_shake != NULL) {
        *camera_shake = 0.0f;
    }
    if (separation_scale != NULL) {
        *separation_scale = 0.0f;
    }

    single_player_pullback = 0.0f;
    two_player_pullback = 0.0f;
    camera_height_above_ground = 0.0f;
    for (i = 0; i < TempSPosCount; ++i) {
        candidate = &TempSPosList[i];
        if (socket_changed == 0 || candidate->sock_index == camera_socket_position->sock_index ||
            SockBitSet(&sock_sys->socks[camera_socket_position->sock_index], candidate->sock_index) == 0) {
            sock = &sock_sys->socks[candidate->sock_index];

            if ((sock->flags & 0x80) != 0) {
                local_x.x = 1.0f;
                local_x.y = 0.0f;
                local_x.z = 0.0f;
                local_y.x = 0.0f;
                local_y.y = 1.0f;
                local_y.z = 0.0f;
                NuVecSub(&scratch, &average_camera_position, &candidate->midpoint);
                NuVecRotateX(&local_x, &local_x, candidate->camera_rotation.x);
                NuVecRotateY(&local_x, &local_x, candidate->camera_rotation.y);
                NuVecRotateX(&local_y, &local_y, candidate->camera_rotation.x);
                NuVecRotateY(&local_y, &local_y, candidate->camera_rotation.y);
                projection_x = NuVecDot(&scratch, &local_x);
                projection_y = NuVecDot(&scratch, &local_y);
                projection_x *= sock->camera_local_x_ratio;
                projection_y *= sock->camera_vertical_ratio;
                NuVecScale(&local_x, &local_x, projection_x);
                NuVecScale(&local_y, &local_y, projection_y);
                NuVecAdd(&candidate_camera, &local_x, &local_y);
                NuVecAdd(&candidate_camera, &candidate_camera, &candidate->camera_position);
            } else {
                candidate_camera = candidate->camera_position;
            }

            if (sock->camera_rail_offset != 0.0f) {
                scratch.x = scratch.y = 0.0f;
                scratch.z = 1.0f;
                NuVecRotateX(&scratch, &scratch, candidate->camera_rotation.x);
                NuVecRotateY(&scratch, &scratch, candidate->camera_rotation.y);
                working_scale = sock->camera_rail_offset;
                candidate_camera.x = (f64)scratch.x * working_scale + candidate_camera.x;
                candidate_camera.y = (f64)scratch.y * working_scale + candidate_camera.y;
                candidate_camera.z = (f64)scratch.z * working_scale + candidate_camera.z;
            }

            if (sock->lateral != NULL) {
                SockSysPointAlongSpline(&scratch, sock->lateral, candidate->segment, candidate->next_segment, candidate->ratio);
                local_right.x = 1.0f;
                local_right.z = 0.0f;
                local_right.y = 0.0f;
                NuVecRotateY(&local_right, &local_right, candidate->midpoint_rotation.y);
                displacement.x = scratch.x - candidate->midpoint.x;
                displacement.z = scratch.z - candidate->midpoint.z;
                side = (f64)local_right.x * displacement.x + (f64)local_right.z * displacement.z;
                magnitude = side;

                SockSysPointAlongSpline(&scratch, sock->a, candidate->segment, candidate->next_segment, candidate->ratio);
                displacement.x = scratch.x - candidate->midpoint.x;
                displacement.z = scratch.z - candidate->midpoint.z;
                half_width = NuFsqrt((f64)displacement.x * displacement.x + (f64)displacement.z * displacement.z);
                SockSysPointAlongSpline(&scratch, sock->b, candidate->segment, candidate->next_segment, candidate->ratio);
                displacement.x = scratch.x - candidate->midpoint.x;
                displacement.z = scratch.z - candidate->midpoint.z;
                half_width += NuFsqrt((f64)displacement.x * displacement.x + (f64)displacement.z * displacement.z);
                half_width = (f64)half_width * 0.5;
                if (half_width > 0.0f) {
                    lateral_ratio = (f64)magnitude / half_width * working_scale;
                } else {
                    lateral_ratio = 0.0f;
                }
            } else {
                lateral_ratio = sock->camera_lateral_ratio;
            }

            if (lateral_ratio != 0.0f && (sock->flags & 0x80) == 0) {
                displacement.x = ((f64)average_camera_position.x - candidate->midpoint.x) * lateral_ratio;
                displacement.z = ((f64)average_camera_position.z - candidate->midpoint.z) * lateral_ratio;
                if (sock->left != NULL || sock->right != NULL) {
                    magnitude = NuFsqrt((f64)displacement.x * displacement.x + (f64)displacement.z * displacement.z);
                    local_right.x = 1.0f;
                    local_right.z = 0.0f;
                    local_right.y = 0.0f;
                    NuVecRotateY(&local_right, &local_right, candidate->midpoint_rotation.y);
                    side = (f64)local_right.x * displacement.x + (f64)local_right.z * displacement.z;
                    have_limit = 0;
                    if (side < 0.0f) {
                        if (sock->left != NULL) {
                            SockSysPointAlongSpline(&scratch, sock->left, candidate->segment, candidate->next_segment, candidate->ratio);
                            have_limit = 1;
                        }
                    } else if (sock->right != NULL) {
                        SockSysPointAlongSpline(&scratch, sock->right, candidate->segment, candidate->next_segment, candidate->ratio);
                        have_limit = 1;
                    }
                    if (have_limit) {
                        NUVEC limit_offset;

                        limit_offset.x = scratch.x - candidate->camera_position.x;
                        limit_offset.z = scratch.z - candidate->camera_position.z;
                        half_width = NuFsqrt((f64)limit_offset.x * limit_offset.x + (f64)limit_offset.z * limit_offset.z);
                        if (magnitude > half_width) {
                            working_scale = (f64)half_width / magnitude;
                            displacement.x = (f64)displacement.x * working_scale;
                            displacement.z = (f64)displacement.z * working_scale;
                        }
                    }
                }
                candidate_camera.x += displacement.x;
                candidate_camera.z += displacement.z;
            }

            if (sock->camera_vertical_ratio != 0.0f && (sock->flags & 0x80) == 0) {
                displacement.y = (f64)sock->camera_vertical_ratio * ((f64)average_camera_position.y - candidate->midpoint.y);
                candidate_camera.y += displacement.y;
            }

            if ((sock->camera_arena_blend.x > 0.0f || sock->camera_arena_blend.y > 0.0f || sock->camera_arena_blend.z > 0.0f) &&
                (sock->camera_arena_offset.x != 0.0f || sock->camera_arena_offset.y != 0.0f || sock->camera_arena_offset.z != 0.0f)) {
                NuVecAdd(&scratch, &average_player_position, &sock->camera_arena_offset);
                if (sock->camera_arena_blend.x < 1.0f) {
                    candidate_camera.x = ((f64)scratch.x - candidate_camera.x) * sock->camera_arena_blend.x + candidate_camera.x;
                } else {
                    candidate_camera.x = scratch.x;
                }
                if (sock->camera_arena_blend.y < 1.0f) {
                    candidate_camera.y = ((f64)scratch.y - candidate_camera.y) * sock->camera_arena_blend.y + candidate_camera.y;
                } else {
                    candidate_camera.y = scratch.y;
                }
                if (sock->camera_arena_blend.z < 1.0f) {
                    candidate_camera.z = ((f64)scratch.z - candidate_camera.z) * sock->camera_arena_blend.z + candidate_camera.z;
                } else {
                    candidate_camera.z = scratch.z;
                }
                if ((sock->flags & 0x24) != 0) {
                    candidate_camera.y = EnforceSockYLimits(candidate_camera.y, candidate, sock_sys);
                }
            } else if (sock->camera_arena_offset.y != 0.0f) {
                height_sum = 0.0f;
                for (player = 0; player < player_count; ++player) {
                    height_sum += player_camera_positions[player].y;
                    height_sum += sock->camera_arena_offset.y;
                }
                candidate_camera.y = (f64)height_sum / rounded_player_count;
                if ((sock->flags & 0x20) != 0) {
                    candidate_camera.y = EnforceSockYLimits(candidate_camera.y, candidate, sock_sys);
                }
            }

            if (sock->camera_distance_to_target != 0.0f) {
                if ((sock->flags & 0x2000) != 0) {
                    scratch.x = camera_target->x - candidate_camera.x;
                    scratch.y = 0.0f;
                    scratch.z = camera_target->z - candidate_camera.z;
                } else {
                    NuVecSub(&scratch, camera_target, &candidate_camera);
                }
                NuVecNorm(&scratch, &scratch);
                f32 *pd = &sock->camera_distance_to_target;
                candidate_camera.x = (f64)camera_target->x - *pd * scratch.x;
                candidate_camera.z = (f64)camera_target->z - *pd * scratch.z;
                if ((sock->flags & 0x2000) == 0) {
                    candidate_camera.y = (f64)camera_target->y - *pd * scratch.y;
                }
            } else {
                if (sock->camera_pullback_ratio != 0.0f) {
                    candidate_camera.x = ((f64)camera_target->x - candidate_camera.x) * sock->camera_pullback_ratio + candidate_camera.x;
                    candidate_camera.y = ((f64)camera_target->y - candidate_camera.y) * sock->camera_pullback_ratio + candidate_camera.y;
                    candidate_camera.z = ((f64)camera_target->z - candidate_camera.z) * sock->camera_pullback_ratio + candidate_camera.z;
                }
            }

            if (!(sock->look_ratio_xz == 1.0f && sock->look_ratio_y == 1.0f && sock->look_ahead_segments == 0)) {
                f32 target_z;
                if (sock->look != NULL) {
                    SockSysPointAlongSpline(&look_position, sock->look, candidate->segment, candidate->next_segment, candidate->ratio);
                } else {
                    i32 look_from;
                    i32 look_to;

                    look_position.x = look_position.y = 0.0f;
                    look_position.z = NuVecDist(&candidate_camera, camera_target, NULL);
                    if (SockSegmentsAhead(sock, candidate->segment, &look_from, &look_to) != 0) {
                        {
                            i32 difference = sock->cam_rotations[look_to].x - sock->cam_rotations[look_from].x;
                            if (difference > 0x8000) {
                                difference -= 0x10000;
                            } else if (difference < -0x8000) {
                                difference += 0x10000;
                            }
                            pitch = (u16)(i32)(sock->cam_rotations[look_from].x + difference * candidate->ratio);
                        }
                        {
                            i32 difference = sock->cam_rotations[look_to].y - sock->cam_rotations[look_from].y;
                            if (difference > 0x8000) {
                                difference -= 0x10000;
                            } else if (difference < -0x8000) {
                                difference += 0x10000;
                            }
                            yaw = (u16)(i32)(sock->cam_rotations[look_from].y + difference * candidate->ratio);
                        }
                        NuVecRotateX(&look_position, &look_position, pitch);
                        NuVecRotateY(&look_position, &look_position, yaw - 0x1555);
                    } else {
                        NuVecRotateX(&look_position, &look_position, candidate->camera_rotation.x);
                        NuVecRotateY(&look_position, &look_position, candidate->camera_rotation.y);
                    }
                    NuVecAdd(&look_position, &look_position, &candidate_camera);
                }
                accumulated_target.x =
                    ((f64)camera_target->x - look_position.x) * sock->look_ratio_xz + look_position.x + accumulated_target.x;
                accumulated_target.y =
                    ((f64)camera_target->y - look_position.y) * sock->look_ratio_y + look_position.y + accumulated_target.y;
                target_z = camera_target->z;
                accumulated_target.z = ((f64)target_z - look_position.z) * sock->look_ratio_xz + look_position.z + accumulated_target.z;
            } else {
                NuVecAdd(&accumulated_target, &accumulated_target, camera_target);
            }

            NuVecAdd(camera_position, camera_position, &candidate_camera);
            if (overlap_blend != NULL) {
                *overlap_blend += sock->overlap_blend_ratio;
            }
            if (position_seek != NULL) {
                *position_seek += sock->camera_position_seek;
            }
            if (angle_seek != NULL) {
                *angle_seek += sock->camera_angle_seek;
            }
            if (camera_shake != NULL) {
                *camera_shake += sock->camera_shake;
            }
            single_player_pullback += sock->single_player_pullback;
            two_player_pullback += sock->two_player_pullback;
            camera_height_above_ground += sock->camera_height_above_ground;
            ++contributing_sockets;
        }
    }

    if (contributing_sockets > 0) {
        working_scale = 1.0 / (f64)contributing_sockets;
        NuVecScale(camera_position, camera_position, working_scale);
        if (overlap_blend != NULL) {
            *overlap_blend *= working_scale;
        }
        if (position_seek != NULL) {
            *position_seek *= working_scale;
        }
        if (angle_seek != NULL) {
            *angle_seek *= working_scale;
        }
        if (camera_shake != NULL) {
            *camera_shake *= working_scale;
        }
        single_player_pullback *= working_scale;
        two_player_pullback *= working_scale;
        if (separation_scale != NULL) {
            *separation_scale = two_player_pullback * working_scale;
        }
        NuVecScale(camera_target, &accumulated_target, working_scale);
        camera_height_above_ground *= working_scale;
    }

    if (camera_height_above_ground > 0.0f) {
        height_sum = NewShadow(camera_position, 0.0f, 5.0f, -1);
        if (height_sum != 2000000.0f && camera_position->y < (f64)height_sum + camera_height_above_ground) {
            camera_position->y = (f64)height_sum + camera_height_above_ground;
        }
    }

    if (player_count == 1 && single_player_pullback != 0.0f) {
        working_scale = NuVecDist(camera_target, camera_position, &scratch);
        if (working_scale > 1.0f) {
            NuVecNorm(&scratch, &scratch);
            if ((f64)working_scale - single_player_pullback < 1.0) {
                single_player_pullback = working_scale - 1.0f;
            }
            camera_position->x = (f64)scratch.x * single_player_pullback + camera_position->x;
            camera_position->y = (f64)scratch.y * single_player_pullback + camera_position->y;
            camera_position->z = (f64)scratch.z * single_player_pullback + camera_position->z;
        }
    }
    if (player_count == 2 && two_player_pullback != 0.0f) {
        // The reference has distinct spatial and planar pullback blocks.
        if (camera_socket_position->sock_index != -1 && (sock_sys->socks[camera_socket_position->sock_index].flags & 0x400) != 0) {
            if ((sock_sys->socks[camera_socket_position->sock_index].flags & 0x4000) != 0) {
                pair_offset = SockFabs(player_camera_positions[0].y - player_camera_positions[1].y);
            } else {
                pair_offset = NuVecXZDist(&player_camera_positions[0], &player_camera_positions[1], NULL);
            }
            pair_offset *= -two_player_pullback;
            working_scale = NuVecXZDist(camera_target, camera_position, &scratch);
            NuVecNorm(&scratch, &scratch);
            if ((f64)working_scale - pair_offset < 1.0) {
                pair_offset = working_scale - 1.0f;
            }
            camera_position->x = (f64)scratch.x * pair_offset + camera_position->x;
            camera_position->z = (f64)scratch.z * pair_offset + camera_position->z;
        } else {
            if ((sock_sys->socks[camera_socket_position->sock_index].flags & 0x4000) != 0) {
                pair_offset = SockFabs(player_camera_positions[0].y - player_camera_positions[1].y);
            } else {
                pair_offset = NuVecDist(&player_camera_positions[0], &player_camera_positions[1], NULL);
            }
            pair_offset *= -two_player_pullback;
            working_scale = NuVecDist(camera_target, camera_position, &scratch);
            NuVecNorm(&scratch, &scratch);
            if ((f64)working_scale - pair_offset < 1.0) {
                pair_offset = working_scale - 1.0f;
            }
            camera_position->x = (f64)scratch.x * pair_offset + camera_position->x;
            camera_position->y = (f64)scratch.y * pair_offset + camera_position->y;
            camera_position->z = (f64)scratch.z * pair_offset + camera_position->z;
        }
    }
    return 1;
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

// from saga-pc nu2api/socksysall.c
i32 SockSysCameraWithOverlapBlend(SOCKSYS *sock_sys, NUVEC *fallback_camera_position, i32 socket_changed, NUVEC *player_camera_positions,
                                  NUVEC *player_positions, i32 player_count, SOCKPOSITION *camera_socket_position, NUVEC *camera_position,
                                  NUVEC *camera_target, f32 *overlap_blend, f32 *position_seek, f32 *angle_seek, f32 *camera_shake,
                                  f32 *separation_scale) {
    f32 blend;
    SockCameraResult *from;
    SockCameraResult *to;
    i32 i;
    i32 j;
    i32 found_first = 0;
    i32 found_second = 0;

    ComplexSockPosition(sock_sys, player_camera_positions, camera_socket_position->sock_index, camera_socket_position->segment,
                        camera_socket_position);
    if (TempSPosCount > 1) {
        i32 first_index = TempSPosList[0].sock_index;
        i32 second_index = TempSPosList[1].sock_index;
        SOCK *first_sock = &sock_sys->socks[first_index];
        SOCK *second_sock = &sock_sys->socks[second_index];
        i32 reverse;
        f32 distances[2];
        SockCameraResult first;
        SockCameraResult second;

        first.socket = second.socket = *camera_socket_position;
        for (i = 0; i < first_sock->blend_count; ++i) {
            if (first_sock->blend_entries[i].value == TempSPosList[1].sock_index) {
                distances[0] = CalculateDistanceToSpecificSideOrEnd((u8)first_sock->blend_entries[i].edge, player_camera_positions,
                                                                    TempSPosList, 0, sock_sys);
                found_first = 1;
            }
        }
        for (j = 0; j < second_sock->blend_count; ++j) {
            if (second_sock->blend_entries[j].value == TempSPosList[0].sock_index) {
                distances[1] = CalculateDistanceToSpecificSideOrEnd((u8)second_sock->blend_entries[j].edge, player_camera_positions,
                                                                    &TempSPosList[1], 0, sock_sys);
                found_second = 1;
            }
        }
        if (found_first && found_second) {
            Unk_009b9dc0((Unk681ca0Sock **)sock_sys, first_index);
            SockSysCamera(sock_sys, fallback_camera_position, socket_changed, player_camera_positions, player_positions, player_count,
                          &first.socket, &first.position, &first.target, &first.blend, &first.position_seek, &first.angle_seek,
                          &first.shake, &first.separation);
            FUN_009b9f00((Unk681ca0Sock **)sock_sys);
            Unk_009b9dc0((Unk681ca0Sock **)sock_sys, second_index);
            SockSysCamera(sock_sys, fallback_camera_position, socket_changed, player_camera_positions, player_positions, player_count,
                          &second.socket, &second.position, &second.target, &second.blend, &second.position_seek, &second.angle_seek,
                          &second.shake, &second.separation);
            FUN_009b9f00((Unk681ca0Sock **)sock_sys);
            reverse = LastSingleSockWeWereIn != first_index;
            blend = distances[reverse] / (distances[1] + distances[0]);
            if (blend < 0.5f) {
                blend = (blend * blend) * 2.0f;
            } else {
                blend = 1.0f - blend;
                blend = 1.0f - (blend * blend) * 2.0f;
            }
            if (reverse == 0) {
                from = &second;
                to = &first;
            } else {
                from = &first;
                to = &second;
            }
            camera_position->x = (to->position.x - from->position.x) * blend + from->position.x;
            camera_position->y = (to->position.y - from->position.y) * blend + from->position.y;
            camera_position->z = (to->position.z - from->position.z) * blend + from->position.z;
            camera_target->x = (to->target.x - from->target.x) * blend + from->target.x;
            camera_target->y = (to->target.y - from->target.y) * blend + from->target.y;
            camera_target->z = (to->target.z - from->target.z) * blend + from->target.z;
            *overlap_blend = (to->blend - from->blend) * blend + from->blend;
            *position_seek = (to->position_seek - from->position_seek) * blend + from->position_seek;
            *angle_seek = (to->angle_seek - from->angle_seek) * blend + from->angle_seek;
            *camera_shake = (to->shake - from->shake) * blend + from->shake;
            if (separation_scale) {
                *separation_scale = (to->separation - from->separation) * blend + from->separation;
            }
            return 1;
        }
    }
    LastSingleSockWeWereIn = TempSPosCount > 0 ? TempSPosList[0].sock_index : -1;
    return SockSysCamera(sock_sys, fallback_camera_position, socket_changed, player_camera_positions, player_positions, player_count,
                         camera_socket_position, camera_position, camera_target, overlap_blend, position_seek, angle_seek, camera_shake,
                         separation_scale);
}
