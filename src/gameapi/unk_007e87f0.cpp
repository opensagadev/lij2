// from lb1 batman/unk_004117f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);

struct LineVertex004148f0 {
    nuvec_s position; // 0x0
    u8 pad0c[0xc];
    u32 colour; // 0x18
    u8 pad1c[0x4];
    f32 v; // 0x20
};

void Batman_PathCnxCallback(nuvec_s *start, f32 size, nuvec_s *end, u32 flags, u32 colour) {
    nuvec_s direction;
    f32 length;
    LineVertex004148f0 vertices[2];

    if (flags == 0) {
        return;
    }
    length = NuVecXZDist(end, start, &direction);
    if (length > 0.0f) {
        direction.x /= length;
        direction.z /= length;
    }
    vertices[0].position = *start;
    vertices[0].colour = colour;
    vertices[1].position = *end;
    vertices[1].colour = colour;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    NuVecScale(&vertices[0].position, &direction, size * 0.5);
    vertices[0].position.y = 0.0f;
    NuVecAdd(&vertices[0].position, &vertices[0].position, start);
    vertices[1].position = *start;
    vertices[1].position.x += size * direction.z * 0.5;
    vertices[1].position.z -= size * direction.x * 0.5;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    vertices[1].position = *start;
    vertices[1].position.x -= size * direction.z * 0.5;
    vertices[1].position.z += size * direction.x * 0.5;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    if (flags & 2) {
        nuvec_s centre = vertices[0].position;
        NuVecScale(&vertices[0].position, &direction, size);
        vertices[0].position.y = 0.0f;
        NuVecAdd(&vertices[0].position, &vertices[0].position, start);
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.5;
        vertices[1].position.z -= size * direction.x * 0.5;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.5;
        vertices[1].position.z += size * direction.x * 0.5;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 4) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 8) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 0x10) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 0x40) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * (f64)0.15f;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * (f64)0.15f;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    }
}
