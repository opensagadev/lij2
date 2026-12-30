// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>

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

struct nugspline_s {
    u8 pad00[0xc];
};

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct nugspline_s;

typedef struct SOCK_s {
    u8 pad00[0x4];
    struct nugspline_s *a; // 0x4
    struct nugspline_s *b; // 0x8
    struct nugspline_s *c; // 0xc
    struct nugspline_s *d; // 0x10
    u8 pad14[0x54];
    u16 flags; // 0x68
    u8 pad6a[0xa];
    f32 mid_force_inner_radius; // 0x74
    f32 mid_force_outer_radius; // 0x78
    f32 look_scale;             // 0x7c
    u8 pad80[0x128];
} SOCK;

typedef struct SOCKSYS_s {
    SOCK *socks; // 0x0
    u8 pad04[0x4];
} SOCKSYS;

extern "C" f32 FUN_007f4660(f32 f);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void lb1_fn_NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void lb1_fn_NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);

struct WORLDINFO_s {
    u8 pad00[0x29cc];
    struct SOCKSYS_s *sock_sys; // 0x29cc
    u8 pad29d0[0x29f8];
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct WORLDINFO_s;
struct JGameChar;
struct JCharData;
struct SOCK_s;
struct SOCKSYS_s;
struct JWorld;
struct JObj;

struct JGameChar {
    u8 pad00[0xb0];
    f32 run_speed; // 0xb0
    u8 padb4[0x184];
};

struct JCharData {
    u8 pad00[0x24];
    JGameChar *game_character; // 0x24
    u8 pad28[0x8];
    f32 collision_radius; // 0x30
    u8 pad34[0x8];
    f32 model_scale; // 0x3c
};

struct JWorld {
    u8 pad00[0x29cc];
    SOCKSYS_s *sock_sys; // 0x29cc
};

struct JObj {
    u8 pad00[0x14];
    nuvec_s position; // 0x14
    u8 pad20[0x6c1];
    i8 sock_index; // 0x6e1
    u8 pad6e2[0x6];
    nuvec_s sock_midpoint; // 0x6e8
    u8 pad6f4[0x10];
    u16 sock_pitch;   // 0x704
    u16 sock_heading; // 0x706
    u8 pad708[0x2];
    u8 candidate_count; // 0x70a
    u8 pad70b[0xf89];
    u8 vehicle_orientation[0x40]; // 0x1694
    u8 pad16d4[0x670];
    nuvec_s target_velocity; // 0x1d44
    u8 pad1d50[0x192];
    u8 movement_mode; // 0x1ee2
    u8 pad1ee3[0xed];
    JCharData *character_data; // 0x1fd0
};

static f32 NuFabs(f32 f);
i32 RotDiff(u16 current, u16 target);

f32 FUN_007f5720(JObj *object) {
    JWorld *world = (JWorld *)WorldInfo_CurrentlyActive();
    SOCK_s *sock;
    f32 inner;
    f32 outer;
    f32 amount;
    i32 planar;
    i32 index;
    f32 ratio;
    if (world->sock_sys == NULL) {
        return 0.0f;
    }
    index = object->sock_index;
    if (index == -1) {
        return 0.0f;
    }
    sock = &world->sock_sys->socks[index];
    if ((u8)object->candidate_count > 1) {
        return 0.0f;
    }
    inner = sock->mid_force_inner_radius;
    outer = sock->mid_force_outer_radius;
    amount = 0.0f;
    if (sock->flags & 2) {
        f32 dy;
        if (object->movement_mode == 4) {
            return 0.0f;
        }
        if (inner > 0.0f && outer > 0.0f) {
            dy = object->sock_midpoint.y - object->position.y;
            if (dy * dy >= inner * inner) {
                ratio = (NuFabs(dy) - inner) / (outer - inner);
                object->target_velocity.y += (dy * object->character_data->game_character->run_speed) * ratio;
                amount = ratio;
            }
        }
    } else {
        planar = sock->flags & 4;
        if (inner > 0.0f && outer > 0.0f) {
            nuvec_s delta;
            f32 distance_squared;
            f32 inner_squared = inner * inner;
            if (planar != 0) {
                delta.x = object->sock_midpoint.x - object->position.x;
                delta.y = 0.0f;
                delta.z = object->sock_midpoint.z - object->position.z;
                distance_squared = delta.x * delta.x + delta.z * delta.z;
            } else {
                NuVecSub((nuvec_s *)&delta, (nuvec_s *)&object->sock_midpoint, (nuvec_s *)&object->position);
                distance_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            }
            if (distance_squared >= inner_squared) {
                f32 inverse;
                f32 speed;
                ratio = (FUN_007f4660(distance_squared) - inner) / (outer - inner);
                if (ratio > 3.0f) {
                    ratio = 3.0f;
                }
                if (ratio >= 0.0f) {
                    if (planar == 0 && sock->look_scale != 1.0f) {
                        if (object->movement_mode == 4) {
                            lb1_fn_NuVecInvMtxRotate(&delta, &delta, (numtx_s *)object->vehicle_orientation);
                            delta.y *= 1.0f / sock->look_scale;
                            lb1_fn_NuVecMtxRotate(&delta, &delta, (numtx_s *)object->vehicle_orientation);
                        } else {
                            i32 pitch = RotDiff(0, object->sock_pitch);
                            i32 yaw = RotDiff(0, object->sock_heading);
                            NuVecRotateY(&delta, &delta, -yaw);
                            NuVecRotateX(&delta, &delta, -pitch);
                            delta.y *= 1.0f / sock->look_scale;
                            NuVecRotateX(&delta, &delta, pitch);
                            NuVecRotateY(&delta, &delta, yaw);
                        }
                    }
                    inverse = 1.0f / FUN_007f4660(distance_squared);
                    delta.x *= inverse;
                    if (planar == 0) {
                        delta.y *= inverse;
                    }
                    delta.z *= inverse;
                    speed = object->character_data->game_character->run_speed * ratio;
                    object->target_velocity.x += delta.x * speed;
                    if (planar == 0) {
                        object->target_velocity.y += delta.y * speed;
                    }
                    object->target_velocity.z += delta.z * speed;
                    amount = ratio;
                }
            }
            if (planar == 0) {
                goto done; // leaves through the single return, not its own epilogue
            }
        }
        if ((sock->flags & 8) != 0 && object->position.y >= object->sock_midpoint.y) {
            JCharData *data = object->character_data;
            f32 ceiling = data->model_scale * data->collision_radius * 3.0 + object->sock_midpoint.y;
            if (object->position.y < ceiling) {
                ratio = (object->position.y - object->sock_midpoint.y) / (ceiling - object->sock_midpoint.y);
            } else {
                ratio = 1.0f;
            }
            object->target_velocity.y -= ratio * data->game_character->run_speed;
        }
    }
done:
    return amount;
}
