// from lb1 gameapi/supercounter_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct GIZMOSYS_s;
struct GIZMO_s;
struct nuhspecial_s;

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct SOCKPOSITION_s {
    u8 pad00[0x2b];
    u8 flags; // 0x2b
    u8 pad2c[0xc];
} SOCKPOSITION;

struct WORLDINFO_s;
struct GIZMO_s;
struct GIZMOSYS_s;
struct nuhspecial_s;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0x118];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;

struct SCPickupView {
    u8 pad00[0x4];
    void *position_gizmo;   // 0x4
    u8 position_special[1]; // 0x8
    u8 pad09[0x3];
};

struct SCGizmoPickup {
    u8 pad00[0x8];
    nuvec_s position; // 0x8
    u8 pad14[0x4];
    u16 flags; // 0x18
    u8 pad1a[0x2];
};

struct SCCounterView {
    u8 pad00[0x8fe];
    u16 collected_count; // 0x8fe
    u8 pad900;
    u8 red, green, blue; // 0x901
    u16 pickup_count;    // 0x905
    u8 pad907[0x5];
};

struct SCWorldView {
    u8 pad00[0x2b0c];
    void *gizmo_sys; // 0x2b0c
};

extern WORLDINFO_s *WORLD;
struct SOCKPOSITION_s;
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);

extern "C" u8 *SuperCounters_FindPickup(u8 *world, void *gizmo, nuvec_s *position, u8 **out);

extern "C" void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

void FUN_008f9480(nuvec_s *position, i32 count, i32 total, u8 red, u8 green, u8 blue, f32 scale);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern "C" void SuperCounter_ActivateGizmoPickup(void *gizmo, SCGizmoPickup *gizmo_pickup) {
    nuvec_s position;
    if (Players_AveragePos(&position, NULL) == 0) {
        position = GameCam->position;
    }
    SCPickupView *pickup;
    SCCounterView *counter = (SCCounterView *)SuperCounters_FindPickup((u8 *)(((SCWorldView *)WORLD)), gizmo, &position, (u8 **)&pickup);
    if (counter != NULL) {
        gizmo_pickup->flags &= (u16)~6;
        if (counter->collected_count < counter->pickup_count) {
            ++counter->collected_count;
            if (counter->collected_count == counter->pickup_count) {
                gizmo_pickup->flags |= 6;
            }
            nuvec_s *message_position;
            void *special;
            if (pickup->position_gizmo != NULL) {
                message_position =
                    (nuvec_s *)GizmoGetPos((GIZMOSYS_s *)((SCWorldView *)WORLD)->gizmo_sys, (GIZMO_s *)pickup->position_gizmo);
            } else if (special = &pickup->position_special, NuSpecialExistsFn((nuhspecial_s *)special) != 0) {
                message_position = NuSpecialGetDrawPos((nuhspecial_s *)special);
            } else {
                message_position = &gizmo_pickup->position;
            }
            FUN_008f9480(message_position, counter->collected_count, counter->pickup_count, counter->red, counter->green, counter->blue,
                         0.75f);
            GameAudio_PlaySfx(0x7e, NULL, 0, 0);
        }
    }
}
