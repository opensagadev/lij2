// from saga-pc nu2api/cutscene_include.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct AISYS;
struct nuhspecial_s;
struct NUGSCN_s;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct state_anim_s {
    u8 pad00[0xc];
} STATE_ANIM;

typedef struct cut_scene_load_s CUT_SCENE_LOAD;

typedef struct cut_load_camera_s {
    u8 pad00[0x50];
} CUT_LOAD_CAMERA;

typedef struct cut_load_camera_system_s {
    u8 pad00[0x4];
    CUT_LOAD_CAMERA *cameras;    // 0x4
    void *animation;             // 0x8
    STATE_ANIM *state_animation; // 0xc
    u8 pad10[0xc];
    void *focus_animation;             // 0x1c
    STATE_ANIM *focus_state_animation; // 0x20
} CUT_LOAD_CAMERA_SYSTEM;

struct cut_scene_load_s {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x8];
    CUT_LOAD_CAMERA_SYSTEM *camera_system; // 0x10
    u8 pad14[0x14];
    i32 relocation_delta; // 0x28
    u8 pad2c[0x18];
    struct NUGSCN_s *scene; // 0x44
    u8 pad48[0x14];
};

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCN;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta);

struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *, unsigned int, int, unsigned int);
typedef void *(*FUN_0072c390_fn)(void *, i32, i32, i32);

#pragma pack(push, 1)
#pragma pack(pop)

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);

extern "C" void CutCameraFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CUT_LOAD_CAMERA_SYSTEM *system;
    if (scene->camera_system != NULL) {
        system = (CUT_LOAD_CAMERA_SYSTEM *)((u32)scene->camera_system + string_delta);
        scene->camera_system = system;
        system->cameras = system->cameras ? (CUT_LOAD_CAMERA *)((u32)system->cameras + string_delta) : NULL;
        if (relocation_delta != 0) {
            if ((scene->version & 0xff) >= 5) {
                if (system->focus_animation != NULL) {
                    system->focus_animation = ((FUN_0072c390_fn)FUN_0072c390)(system->focus_animation, relocation_delta, mode, 0);
                }
                system->focus_state_animation = StateAnimFixPtrs(system->focus_state_animation, relocation_delta);
            }
            if (system->animation != NULL) {
                system->animation = ((FUN_0072c390_fn)FUN_0072c390)(system->animation, relocation_delta, mode, 0);
            }
            system->state_animation = StateAnimFixPtrs(system->state_animation, relocation_delta);
        }
    }
}
