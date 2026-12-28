// from lb1 gameapi/unk_00659930.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <stdlib.h>
typedef void *(*Unk00659cc0Fn)(void *, void *);

Unk00659cc0Fn g_unk00ad1d58 = {0};

struct Unk00659cc0Sys;

struct Unk00659cc0World {
    u8 pad00[0x354 - 0x0];
    Unk00659cc0Sys *gizmoSys;
    u8 pad358[0x2b10 - 0x358];
};

struct Unk00659cc0Data {
    u8 pad00[0x15c - 0x0];
    char f_c4;
};

extern i32 obstacle_gizmotype_id;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type_id, void *data);

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);

extern i32 g_unk009604b4;
extern i32 g_unk009604bc;
struct GameObject_s;

struct Unk659d40Model {
    char pad0[0xc];
    void **anims; // 0x0c
};

struct Unk659d40Part {
    char pad0[0x24];

    struct {
        char pad0[0x14c];
        u8 f14c;
    } *f24;
};

struct Unk659d40Obj {
    char pad0[0x50];
    Unk659d40Model *f50;
    Unk659d40Part *f54;
    u16 f58;
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
    char pad248[0x998 - 0x248];
    f32 f998;
    char pad99c[0x9d0 - 0x99c];
    i16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    i8 b9db;
    char pad9dc[0x112c - 0x9dc];
    f32 *f112c;
    char pad1130[0x1440 - 0x1130];
    f32 f1440;
    char pad1444[0x1448 - 0x1444];
    f32 f1448;
    char pad144c[0x15c0 - 0x144c];
    u8 b15c0;
};

static void FUN_00659c90(Unk659d40Obj *obj) {
    if ((obj->f54->f24->f14c & 4) == 0) {
        obj->f5a = obj->f58 = obj->f246 = obj->f5a + 0x8000;
    }
    obj->b9db = (i8)0xff;
}

i32 FUN_0091b060(void *a, Unk00659cc0Data *data, void **out) {
    void **dst = out;
    if (dst == 0) {
        dst = (void **)&out;
    }
    if (g_unk00ad1d58 == 0 || (*dst = g_unk00ad1d58(a, data)) != 0) {
        if (GizmoGetOutput((GIZMOSYS_s *)((Unk00659cc0World *)WORLD)->gizmoSys,
                           GizmoFindByData((GIZMOSYS_s *)((Unk00659cc0World *)WORLD)->gizmoSys, obstacle_gizmotype_id, data), 0, 1) == 0 ||
            data->f_c4 != 0) {
            return 1;
        }
    }
    return 0;
}

struct Unk659fb0Info {
    char pad0[8];
    u64 flags;
};

struct Unk659fb0Inner {
    u8 pad00[0xb2 - 0x0];
    u8 faa;
};

struct Unk659fb0Obj {
    u8 pad00[0x830 - 0x0];
    Unk659fb0Inner *f9bc;
    u8 pad834[0x9db - 0x834];
    i8 b9db;
    u8 pad9dc[0x1250 - 0x9dc];
    f32 f1250;
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk009604bc;
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

static __inline void EndForce_0091c350(Unk659fb0Obj *obj) {
    obj->f1250 = 0.0f;
    obj->b9db = -1;
}

void FUN_0091c350(GameObject_s *object) {
    Unk659fb0Obj *obj = (Unk659fb0Obj *)object;
    i32 id = obj->b9db;
    if (((Unk659fb0Info *)CInfo)[id].flags & 0x2000) {
        if (g_unk009604bc != -1 && id == g_unk009604bc) {
            GameCam_Blend(0, 0.5f, 0.0f, 1);
        } else if (g_unk009604b4 != -1 && id == g_unk009604b4) {
            if (obj->f9bc && (obj->f9bc->faa & 0x80)) {
                GameCam_Blend(0, 1.0f, 0.0f, 1);
            }
        } else if (g_unk009604a4 != -1 && id == g_unk009604a4) {
            FUN_00659c90((Unk659d40Obj *)obj);
        }
        EndForce_0091c350(obj);
    }
}

extern i32 g_unk009604bc;
struct GameObject_s;
struct GAMECAMERA_s;
