// from lb1 gameapi/unk_005a1700.cpp

#include <xmmintrin.h>
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "gamecamera_unk.h"
#include "playplane_unk.h"
NUVEC PlayPlaneCorners[4] = {{-0.85f, 0.85f, 1.0f}, {0.85f, 0.85f, 1.0f}, {-0.85f, -0.85f, 1.0f}, {0.85f, -0.85f, 1.0f}};

f32 PP_dist = 5.0f;

struct GAMECAMERA_s;

void CamResetFloats_007f3220(GAMECAMERA_s *cam_) {
    GAMECAMERA_s *cam = (GAMECAMERA_s *)cam_;
    if (cam == 0) {
        cam = GameCam;
    }
    cam->adjusted_pitch_offset = 0.0f;
    cam->adjusted_yaw_offset = 0.0f;
    cam->look_pitch = 0.0f;
    cam->look_yaw = 0.0f;
    cam->look_pitch_target = 0.0f;
    cam->look_yaw_target = 0.0f;
    cam->unknown_218[0] = 0.0f;
    cam->unknown_218[1] = 0.0f;
    cam->unknown_218[2] = 0.0f;
    cam->unknown_218[3] = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/camera.cpp
static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
    NUVEC first_edge;
    NUVEC second_edge;
    plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
    plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
    plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
    NuVecSub(&first_edge, b, a);
    NuVecSub(&second_edge, c, a);
    NuVecCross(&plane->normal, &first_edge, &second_edge);
    NuVecNorm(&plane->normal, &plane->normal);
}

struct PlayCorner {
    NUVEC near_point;
    NUVEC far_point;
};

extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
extern i32 PlayPlanesUseRenderMtx;
KEEP_SCREEN_PLANE PlayPlane[6];

void MakePlayPlanes(GAMECAMERA_s *camera) {
    NUVEC ray;
    PlayCorner corners[4];
    i32 i;
    for (i = 0; i < 4; i++) {
        ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
        ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
        ray.z = PlayPlaneCorners[i].z;
        NuVecMtxRotate(&ray, &ray, PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx : &camera->target_mtx);
        NuVecAdd(&corners[i].near_point, &ray, &camera->position);
        NuVecNorm(&ray, &ray);
        corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
        corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
        corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
    }
    // Plane order is near, left, right, top, bottom, far.
    MakePlayPlane(&PlayPlane[1], &corners[0].near_point, &corners[0].far_point, &corners[2].far_point, &corners[2].near_point);
    MakePlayPlane(&PlayPlane[2], &corners[1].far_point, &corners[1].near_point, &corners[3].near_point, &corners[3].far_point);
    MakePlayPlane(&PlayPlane[3], &corners[0].near_point, &corners[1].near_point, &corners[1].far_point, &corners[0].far_point);
    MakePlayPlane(&PlayPlane[4], &corners[2].near_point, &corners[2].far_point, &corners[3].far_point, &corners[3].near_point);
    MakePlayPlane(&PlayPlane[0], &corners[0].near_point, &corners[2].near_point, &corners[3].near_point, &corners[1].near_point);
    MakePlayPlane(&PlayPlane[5], &corners[0].far_point, &corners[1].far_point, &corners[3].far_point, &corners[2].far_point);
}
