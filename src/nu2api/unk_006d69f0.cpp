// from saga-pc nu2api/nu3d_pc_includes.cpp

#include "../nu2api/nucore/common.h"
#include <vector>
struct AISYS;
struct nuhspecial_s;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);

typedef struct NUVEC4 {
    u8 pad00[0x1f7c];

    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0x1f88
} NUVEC4;

extern "C" void NuVec4MtxTransformVU0(NUVEC4 *, NUVEC4 *, struct numtx_s *);
extern "C" void NuVec4ScaleXYZVU0(NUVEC4 *, NUVEC4 *, f32);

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

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
struct numtl_s;
struct NUVEC4;
extern "C" void NuCameraGetClipMtx(NUMTX *viewport, NUMTX *scissor);

typedef struct numtl_s {
    u8 pad00[0x2c4];
} NUMTL;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct nulgtlaser_s {
    // size 0x38
    NUVEC start;
    NUVEC end;           // 0xc
    f32 width;           // 0x18
    f32 segment_length;  // 0x1c
    f32 width_wobble;    // 0x20
    f32 end_width_ratio; // 0x24
    f32 length;          // 0x28
    u8 pad2c;
    u8 arc; // 0x2d
    u8 pad2e[0x2];
    i32 colour; // 0x30
    i32 seed;   // 0x34
} NULGTLASER;

typedef struct nulgtarcmaterial_s {
    // size 0x14
    NUMTL *material;
    f32 u0; // 0x4
    f32 v0; // 0x8
    f32 u1; // 0xc
    f32 v1; // 0x10
} NULGTARCMATERIAL;

extern "C" void NuLgtLaserDraw(i32 paused);
extern i32 NuLgtLaserCnt;
extern "C" i32 NuLgtLaserOldCnt;
extern i32 NuLgtSeed;
extern struct Unk007233b0Slot g_arr00f51b80[];
extern NULGTLASER NuLgtLaserData[64];
#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))
extern "C" i32 NuPrimCoordSystemStack[];
extern "C" void NuPrimSetCoordinateSystem(i32 scale_mode);
extern "C" void NuPrim2DBegin(u32 primitive_type, u32 vertex_format, NUMTL *material);
extern "C" void FUN_006a13f0(f32 x, f32 y, f32 z);

typedef struct nulgtvertex_s {
    // size 0x18

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x00
            f32 y; // 0x04
            f32 z; // 0x08
        };

        NUVEC position;
    }; // 0x00

    i32 colour; // 0xc
    f32 u;      // 0x10
    f32 v;      // 0x14
} NULGTVERTEX;

extern "C" i32 NuPrimVertexCount;
extern "C" i32 *NuPrimVertexCountPointer;
extern "C" u8 NuPrimNeedsOverbrightening;
extern "C" VARIPTR *NuPrimStreamBufferPointer;
extern "C" i32 PS2_REZ_W;
extern "C" i32 PS2_REZ_H;
extern "C" f32 NuFsqrt(f32 f);
extern "C" void *NuScratchAlloc32(i32);
extern "C" void NuScratchRelease(void);
extern "C" i32 NuPrimCoordSystemStack[2];

static void NuLgtSetVertexColor(i32 colour) {
    i32 converted;
    if (NuPrimNeedsOverbrightening) {
        converted = ((colour & 0xff) << 16) + ((colour >> 16) & 0xff) + (colour & 0xff00) + (colour & 0xff000000);
    } else {
        converted = ((colour & 0xfe) << 15) + ((colour >> 1) & 0x7f00) + ((colour >> 17) & 0x7f) + (colour & 0xff000000);
    }
    NuPrimStreamBufferPointer->vertex_ptr->colour = converted;
}

extern "C" i32 NuPrimCSPos;

static void NuPrimPushCoordinateSystem2(i32 system) {
    ++NuPrimCSPos;
    NuPrimSetCoordinateSystem(system);
}

extern "C" void NuLgtLaserDraw(i32 paused) {
    i32 i;
    i32 k;
    f32 tex_v[4];
    f32 tex_u[4];
    u32 saved_seed;
    NUVEC4 *vertices;
    NUMTX clip_matrix;
    f32 aspect;
    i32 red;
    i32 green;
    i32 blue;
    i32 alpha;
    i32 reds[2];
    i32 greens[2];
    i32 blues[2];
    i32 alphas[2];
    f32 remaining;
    NUVEC perpendicular;
    f32 step;
    f32 width_scale;
    f32 next_width_scale;
    f32 fraction;
    f64 next_fraction;
    f64 wobble_limit;
    NUVEC offset;
    f32 wobble_x;
    f32 wobble_y;
    f32 neg_y;
    NULGTVERTEX *vertex;
    if (paused) {
        NuLgtLaserCnt = NuLgtLaserOldCnt;
    }
    if (((NULGTARCMATERIAL *)&g_arr00f51b80)[0].material == NULL || NuLgtLaserCnt == 0) {
        NuLgtLaserOldCnt = 0;
        return;
    }

    tex_v[0] = ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].v0;
    tex_v[1] = ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].v0;
    tex_v[2] = ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].v1;
    tex_v[3] = ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].v1;
    saved_seed = NuLgtSeed;
    // Four strip corners, two projected endpoints, and two clipped world endpoints.
    vertices = (NUVEC4 *)NuScratchAlloc32(0x80);
    NuCameraGetClipMtx(&clip_matrix, NULL);
    aspect = (f32)PS2_REZ_W / PS2_REZ_H;

    for (i = 0; i < NuLgtLaserCnt; ++i) {
        vertices[4].x = NuLgtLaserData[i].start.x;
        vertices[4].y = NuLgtLaserData[i].start.y;
        vertices[4].z = NuLgtLaserData[i].start.z;
        vertices[4].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &clip_matrix);
        vertices[5].x = NuLgtLaserData[i].end.x;
        vertices[5].y = NuLgtLaserData[i].end.y;
        vertices[5].z = NuLgtLaserData[i].end.z;
        vertices[5].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &clip_matrix);
        if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
            continue;
        }

        if (vertices[4].w < 0.5f) {
            if (NuLgtLaserData[i].arc == 0) {
                red = NuLgtLaserData[i].colour & 0xff;
                green = (NuLgtLaserData[i].colour >> 8) & 0xff;
                blue = (NuLgtLaserData[i].colour >> 16) & 0xff;
                alpha = (NuLgtLaserData[i].colour >> 24) & 0xff;
            } else {
                red = (i32)((NuLgtLaserData[i].colour & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
                green = (i32)(((NuLgtLaserData[i].colour >> 8) & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
                blue = (i32)(((NuLgtLaserData[i].colour >> 16) & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
                alpha = (i32)(((NuLgtLaserData[i].colour >> 24) & 0xff) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
            }
            vertices[6].x =
                (NuLgtLaserData[i].start.x - NuLgtLaserData[i].end.x) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                NuLgtLaserData[i].end.x;
            vertices[6].y =
                (NuLgtLaserData[i].start.y - NuLgtLaserData[i].end.y) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                NuLgtLaserData[i].end.y;
            vertices[6].z =
                (NuLgtLaserData[i].start.z - NuLgtLaserData[i].end.z) * (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w) +
                NuLgtLaserData[i].end.z;
        } else {
            red = NuLgtLaserData[i].colour & 0xff;
            green = (NuLgtLaserData[i].colour >> 8) & 0xff;
            blue = (NuLgtLaserData[i].colour >> 16) & 0xff;
            alpha = (NuLgtLaserData[i].colour >> 24) & 0xff;
            vertices[6].x = NuLgtLaserData[i].start.x;
            vertices[6].y = NuLgtLaserData[i].start.y;
            vertices[6].z = NuLgtLaserData[i].start.z;
        }
        vertices[6].w = 1.0f;

        remaining = (vertices[6].x - NuLgtLaserData[i].end.x) * (vertices[6].x - NuLgtLaserData[i].end.x) +
                    (vertices[6].y - NuLgtLaserData[i].end.y) * (vertices[6].y - NuLgtLaserData[i].end.y) +
                    (vertices[6].z - NuLgtLaserData[i].end.z) * (vertices[6].z - NuLgtLaserData[i].end.z);
        remaining = NuFsqrt(remaining);
        if (vertices[5].w < 0.5f) {
            vertices[7].x =
                (NuLgtLaserData[i].end.x - NuLgtLaserData[i].start.x) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                NuLgtLaserData[i].start.x;
            vertices[7].y =
                (NuLgtLaserData[i].end.y - NuLgtLaserData[i].start.y) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                NuLgtLaserData[i].start.y;
            vertices[7].z =
                (NuLgtLaserData[i].end.z - NuLgtLaserData[i].start.z) * (vertices[4].w - 0.5) / (vertices[4].w - vertices[5].w) +
                NuLgtLaserData[i].start.z;
        } else {
            vertices[7].x = NuLgtLaserData[i].end.x;
            vertices[7].y = NuLgtLaserData[i].end.y;
            vertices[7].z = NuLgtLaserData[i].end.z;
        }
        vertices[7].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[4], &vertices[6], &clip_matrix);
        width_scale = 1.0f / vertices[4].w;
        NuVec4ScaleXYZVU0(&vertices[4], &vertices[4], width_scale);
        NuVec4MtxTransformVU0(&vertices[5], &vertices[7], &clip_matrix);
        width_scale = 1.0f / vertices[5].w;
        NuVec4ScaleXYZVU0(&vertices[5], &vertices[5], width_scale);
        if (vertices[4].x < -1.0f && vertices[5].x < -1.0f) {
            continue;
        }
        if (vertices[4].x > 1.0f && vertices[5].x > 1.0f) {
            continue;
        }
        if (vertices[4].y < -1.0f && vertices[5].y < -1.0f) {
            continue;
        }
        if (vertices[4].y > 1.0f && vertices[5].y > 1.0f) {
            continue;
        }

        perpendicular.x = (vertices[5].y - vertices[4].y) * aspect;
        perpendicular.y = vertices[4].x - vertices[5].x;
        perpendicular.z = 0.0f;
        NuVecNorm(&perpendicular, &perpendicular);
        perpendicular.x *= aspect * NuLgtLaserData[i].width;
        perpendicular.y = NuLgtLaserData[i].width * perpendicular.y;
        vertices[7].x -= vertices[6].x;
        vertices[7].y -= vertices[6].y;
        vertices[7].z -= vertices[6].z;
        vertices[7].w -= vertices[6].w;
        step = NuFsqrt(vertices[7].x * vertices[7].x + vertices[7].y * vertices[7].y + vertices[7].z * vertices[7].z);
        if (!(step > 0.0f)) {
            continue;
        }

        step = NuLgtLaserData[i].segment_length / step;
        // Per-laser seeds make repeated and paused rendering deterministic.
        NuLgtSeed = NuLgtLaserData[i].seed;
        if (step > 1.0f) {
            step = 1.0f;
        }

        tex_u[0] = tex_u[2] = ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].u0;
        tex_u[1] = tex_u[3] = ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].u1;
        vertices[4].x = vertices[6].x;
        vertices[4].y = vertices[6].y;
        vertices[4].z = vertices[6].z;
        vertices[4].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &clip_matrix);
        width_scale = 1.0f / vertices[4].w;
        NuVec4ScaleXYZVU0(&vertices[4], &vertices[4], width_scale);
        if (remaining < NuLgtLaserData[i].length) {
            if (remaining < 0.0f) {
                width_scale *= NuLgtLaserData[i].end_width_ratio;
            } else {
                width_scale += (NuLgtLaserData[i].end_width_ratio * width_scale - width_scale) * (NuLgtLaserData[i].length - remaining) /
                               NuLgtLaserData[i].length;
            }
        }
        reds[0] = reds[1] = red;
        greens[0] = greens[1] = green;
        blues[0] = blues[1] = blue;
        alphas[0] = alphas[1] = alpha;
        offset.x = width_scale * perpendicular.x;
        offset.y = width_scale * perpendicular.y;
        vertices[1].x = vertices[4].x - offset.x;
        vertices[1].y = vertices[4].y - offset.y;
        vertices[3].x = vertices[4].x + offset.x;
        vertices[3].y = vertices[4].y + offset.y;
        vertices[1].z = vertices[4].z;
        vertices[3].z = vertices[4].z;
        remaining -= NuLgtLaserData[i].segment_length;

        fraction = 0.0f;
        wobble_limit = 1.0 - 1.5 * step;
        while (fraction < 1.0f) {
            next_fraction = fraction + step;
            if (next_fraction >= 1.0f) {
                if (NuLgtLaserData[i].arc) {
                    alphas[1] = 0;
                }
                vertices[5].x = vertices[7].x + vertices[6].x;
                vertices[5].y = vertices[6].y + vertices[7].y;
                vertices[5].z = vertices[7].z + vertices[6].z;
                tex_u[0] = tex_u[2] =
                    ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].u1 +
                    (1.0f - fraction) * (((NULGTARCMATERIAL *)&g_arr00f51b80)[0].u0 - ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].u1) / step;
            } else {
                if (NuLgtLaserData[i].arc) {
                    alphas[1] = (i32)((1.0f - fraction - step) * alpha);
                }
                vertices[5].x = vertices[7].x * next_fraction + vertices[6].x;
                vertices[5].y = vertices[7].y * next_fraction + vertices[6].y;
                vertices[5].z = vertices[7].z * next_fraction + vertices[6].z;
            }
            vertices[5].w = 1.0f;
            NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &clip_matrix);
            next_width_scale = 1.0f / vertices[5].w;
            NuVec4ScaleXYZVU0(&vertices[5], &vertices[5], next_width_scale);
            if (remaining < NuLgtLaserData[i].length) {
                if (remaining < 0.0f) {
                    next_width_scale *= NuLgtLaserData[i].end_width_ratio;
                } else {
                    next_width_scale += (next_width_scale * NuLgtLaserData[i].end_width_ratio - next_width_scale) *
                                        (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
                }
            }

            if (fraction < wobble_limit && NuLgtLaserData[i].seed != 0) {
                wobble_y = (f32)((NU_LGT_RAND() & 0xff) - 128);
                wobble_x = wobble_y * perpendicular.x * NuLgtLaserData[i].width_wobble * next_width_scale;
                wobble_y = wobble_y * perpendicular.y * NuLgtLaserData[i].width_wobble * next_width_scale;
            } else {
                wobble_y = wobble_x = 0.0f;
            }
            offset.x = next_width_scale * perpendicular.x;
            offset.y = next_width_scale * perpendicular.y;
            vertices[0].x = vertices[5].x - offset.x + wobble_x;
            vertices[0].y = vertices[5].y - offset.y + wobble_y;
            vertices[2].x = vertices[5].x + offset.x + wobble_x;
            vertices[2].y = vertices[5].y + offset.y + wobble_y;
            vertices[0].z = vertices[5].z;
            vertices[2].z = vertices[5].z;
            NuPrimPushCoordinateSystem2(1);
            NuPrim2DBegin(13, 7, ((NULGTARCMATERIAL *)&g_arr00f51b80)[0].material);
            for (k = 0; k < 4; ++k) {
                NuLgtSetVertexColor((alphas[1 - (k & 1)] << 24) | ((blues[1 - (k & 1)] & 0xff) << 16) |
                                    ((greens[1 - (k & 1)] & 0xff) << 8) | (reds[1 - (k & 1)] & 0xff));
                vertex = NuPrimStreamBufferPointer->vertex_ptr;
                vertex->u = tex_u[k];
                vertex->v = tex_v[k];
                neg_y = vertices[k].y * -1.0;
                FUN_006a13f0(vertices[k].x, neg_y, vertices[k].z);
            }
            // NuPrim2DEnd.
            *NuPrimVertexCountPointer = NuPrimVertexCount;
            NuPrimVertexCount = 0;
            NuPrimSetCoordinateSystem(NuPrimCoordSystemStack[--NuPrimCSPos]);
            vertices[1].x = vertices[0].x;
            vertices[1].y = vertices[0].y;
            vertices[1].z = vertices[0].z;
            vertices[3].x = vertices[2].x;
            vertices[3].y = vertices[2].y;
            vertices[3].z = vertices[2].z;
            alphas[0] = alphas[1];
            fraction = (f32)next_fraction;
            remaining -= NuLgtLaserData[i].segment_length;
        }
    }
    NuLgtSeed = saved_seed;
    NuLgtLaserOldCnt = NuLgtLaserCnt;
    NuLgtLaserCnt = 0;
    NuScratchRelease();
}
