// from lb1 nu2api/nusound/nusound3_include_unk.cpp

#include "../../batman/leveldata_unk.h"
#include "../../batman/worldinfo_unk.h"
#include "../../gameapi/gamecamera_unk.h"
#include "../gamelib/socksys_unk.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nurand.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec_api.h"
#include "../numusic/numusic_unk.h"
#include "../numusic/sfx_id.h"
#include "nusound_types.h"
struct nucamera_s;
extern GAMECAMERA_s *GameCam;
extern WORLDINFO_s *WORLD;

static inline f32 NuFabs(f32 f) {
    *(u32 *)&f &= 0x7fffffff;
    return f;
}

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source) {
    if (camera == 0) {
        camera = GameCam;
    }
    f32 absolute_amount = NuFabs(amount);
    if (!(absolute_amount > camera->judder_time)) {
        return;
    }
    if (source != 0) {
        f32 distance = NuVecDist(&camera->position, source, 0);
        f32 maximum_distance = (f32)(u8)WORLD->current_level->reflect_range;
        if (distance < maximum_distance) {
            f32 attenuated_amount = ((maximum_distance - distance) / maximum_distance) * absolute_amount;
            if (attenuated_amount > camera->judder_time) {
                camera->judder_duration = attenuated_amount;
                camera->judder_time = attenuated_amount;
                if (amount < 0.0f) {
                    camera->judder_reverse = 1;
                } else {
                    camera->judder_reverse = 0;
                }
            }
        }
    } else {
        camera->judder_duration = absolute_amount;
        camera->judder_time = absolute_amount;
        if (amount < 0.0f) {
            camera->judder_reverse = 1;
        } else {
            camera->judder_reverse = 0;
        }
    }
    camera->judder_axis = (u8)axis;
}

struct SceNumtx {
    f32 m[4][4];
};

extern "C" nucamera_s global_camera;
void NuMtxInvR(numtx_s *m, numtx_s *m0);

void NuMtxScale(numtx_s *m, nuvec_s *s);

i32 Unk_ReturnOne_005ea050(SceNumtx *m);

void SetCameraEffectMatrix(void) {
    SceNumtx effect_matrix;
    nuvec_s scale;
    scale.x = 0.5f;
    scale.y = 0.5f;
    scale.z = 0.5f;
    NuMtxInvR((numtx_s *)&effect_matrix, (numtx_s *)&global_camera);
    NuMtxScale((numtx_s *)&effect_matrix, &scale);
    effect_matrix.m[3][0] = 0.5f;
    effect_matrix.m[3][1] = 0.5f;
    effect_matrix.m[3][2] = 0.0f;
    effect_matrix.m[3][3] = 1.0f;
    effect_matrix.m[2][3] = 0.0f;
    effect_matrix.m[1][3] = 0.0f;
    effect_matrix.m[0][3] = 0.0f;
    Unk_ReturnOne_005ea050(&effect_matrix);
}

extern i32 g_unk00fb4ba8;
extern i32 g_unk00fb4bbc;
struct nuvec_s;
struct nuvec4_s;
i32 NuRndrSetSpecularLightPS(const nuvec_s *direction, const nuvec4_s *intensity);

void SetCameraMatrices(void) {
    g_unk00fb4ba8 = 1;
    g_unk00fb4bbc = 0;
    NuRndrSetSpecularLightPS(0, 0);
    SetCameraEffectMatrix();
}

struct CamResetLevel {
    u8 pad0[0xdb];
    u8 b0db;
    u8 b0dc;
};

struct CamResetWorld {
    u8 pad0[0x12c];
    CamResetLevel *level;
};

extern i32 MiniCutCam;
struct Unk41a080Spline;
extern Unk41a080Spline *ObstacleCamSpl;
extern void CamResetFloats_007f3220(GAMECAMERA_s *cam);
extern void FUN_00616390(void);

void GameCam_Reset(GAMECAMERA_s *cam_) {
    GAMECAMERA_s *cam = cam_;
    if (cam == 0) {
        cam = GameCam;
    }
    cam->judder_time = 0.0f;
    cam->previous_mode = -1;
    cam->shake_amplitude = 0.0f;
    cam->mode = -1;
    cam->shake_intensity = 0.0f;
    cam->sock_position.segment = -1;
    cam->shake_decay = 0.0f;
    cam->sock_position.sock_index = -1;
    cam->shake_freq = 1.0f;
    cam->blend_duration = 0.0f;
    cam->blend_time = 0.0f;
    ObstacleCamSpl = 0;
    MiniCutCam = 0;
    cam->position_seek = (f32)((CamResetWorld *)WORLD)->level->b0db;
    cam->angle_seek = (f32)((CamResetWorld *)WORLD)->level->b0dc;
    cam->seek_override = 0;
    cam->pullback = 0.0f;
    cam->pullback_target = 0.0f;
    cam->lateral = 0.0f;
    cam->lateral_target = 0.0f;
    CamResetFloats_007f3220(cam);
    FUN_00616390();
}
