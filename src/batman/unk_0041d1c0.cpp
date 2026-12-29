// from lb1 batman/unk_0041d1c0.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/playplane_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
f32 ComplexShadowBase = 25.0f;

u8 g_unk00936b4c[4] = {2, 4, 6};

u8 g_unk00936b50[4] = {1, 3, 5};

u8 g_unk00936b54[4] = {8, 9, 10};

struct GameObject_s;
typedef struct COLLECTION_s COLLECTION;

struct HubCollectionView;
extern HubCollectionView MiniKitCollection;
extern COLLECTION g_unk009c5904;
extern COLLECTION g_unk009c5934;
extern COLLECTION g_unk009c58a0;

COLLECTION *VehicleArea_GetCollection(AREADATA *area) {
    if (area->flags & 4) {
        return (COLLECTION *)&MiniKitCollection;
    }
    if ((area->flags & 0x180001) == 0x80001) {
        return &g_unk009c5904;
    }
    if ((area->flags & 0x180001) == 0x100001) {
        return &g_unk009c5934;
    }
    return &g_unk009c58a0;
}

template <class T> static inline T &At(void *base, int off) {
    return *(T *)((char *)base + off);
}

i32 qrand(void);

struct nuvec_s;
void FUN_0041db30(GameObject_s *obj, void *unused);

void ScaleGameObject(GameObject_s *object);

typedef struct MISSIONSYS_s MISSIONSYS;

struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

void DeactivateGameObject(GameObject_s *obj);

extern i32 FreePlay;

void DeactivateCharacter(char *name) {
    if (Mission_Active(NULL) == NULL && name != NULL) {
        GameObject_s *obj = GetNamedGameObject(WORLD->aiSys2bf8, name);
        if (obj != NULL) {
            if (FreePlay == 0 || (*(u32 *)((char *)obj + 0x48) & 0x400) != 0) {
                DeactivateGameObject(obj);
            }
        }
    }
}

void FUN_00461cc0(char *obj) {
    char *src = *(char **)(obj + 0x1fd0);
    *(f32 *)(obj + 0x2018) = *(f32 *)(src + 0x40);
    *(f32 *)(obj + 0x1e34) = *(f32 *)(src + 0x34);
    *(f32 *)(obj + 0x1e28) = *(f32 *)(src + 0x38);
    *(f32 *)(obj + 0x1e2c) = *(f32 *)(src + 0x3c);
    ScaleGameObject((GameObject_s *)obj);
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
void FreeTorpedoPacket(struct TORPEDOPACKET **packet);

void RemoveGameObject(GameObject_s *object, i32 unused);

extern GameObject_s *Player[8];

struct Unk00f12148 {
    void FUN_0040233d();
};

extern Unk00f12148 *g_unk00f12148;

void FUN_00462840() {
    if (g_unk00f12148 != 0) {
        g_unk00f12148->FUN_0040233d();
    }
    char *obj = (char *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x22d0) {
        if ((*(u8 *)(obj + 0x4c) & 1) && (*(u32 *)(obj + 0x48) & 0x400)) {
            FreeTorpedoPacket((struct TORPEDOPACKET **)(obj + 0x1754));
            RemoveGameObject((GameObject_s *)obj, 1);
        }
    }
}

extern f32 FRAMETIME;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim);

struct CharAnimEnt41e930 {
    i32 f0;
    u32 flags;
};

struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;

extern i32 VehicleArea;
extern CHEAT_s g_unk00dfb180[71];
extern f32 FRAMETIME;
void FUN_00423780(char *obj, i32 a);

i32 Cheat_IsOn(CHEAT_s *cheat);

void FUN_00423780(char *obj, i32 flag);

#undef tp

#undef UNK423780_TBL

#undef UNK423780_SET

void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position, i32 snap_to_surface);

extern i32 g_unk01056ac0;

struct UnkShadowObj {
    u8 pad00[0x1ff4 - 0x0];
    f32 y;
    u8 pad1ff8[0x215c - 0x1ff8];
    f32 floor_height;
};

extern i32 VehicleArea;
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance, f32 far_distance);

void ConfigureComplexShadow(UnkShadowObj *object) {
    NUVEC direction;
    f32 distance;
    if (object != NULL) {
        direction.x = 65536.0f;
        direction.y = object->y;
        direction.z = object->floor_height - 0.1f;
    } else {
        direction.x = 0.0f;
        direction.y = -ComplexShadowBase * 0.25;
        direction.z = 0.0f;
    }
    distance = VehicleArea != 0 ? 150.0f : 30.0f;
    NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;

struct Unk426f80Obj {
    u8 pad00[0x18d4 - 0x0];
    f32 powerup_time;
};

struct GameObject_s;

static void FUN_00465250(char *obj) {
    *(u32 *)(obj + 0x1584) = 0x81;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b54[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b50[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b4c[qrand() / 21846];
}

i32 FUN_00465310(Unk426f80Obj *obj) {
    if (Cheat_IsOn(&g_unk00dfb180[CHEAT_SUPERSABRES])) {
        return 1;
    }
    if (obj != NULL && obj->powerup_time > 0.0f) {
        return 1;
    }
    return 0;
}

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

extern nuvec_s v000;
extern f32 TOGGLEHOLDTIME;
void FUN_00423780(char *object, i32 a);

void FUN_0041db30(GameObject_s *obj, void *unused);

void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim);

void FUN_004b8c10(GameObject_s *object, i32 a);

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet);

void SetFlicker(GameObject_s *object, f32 duration);

void ResetCoinPacket(COINPACKET_s *packet);

void ResetPlayerMoves(GameObject_s *object_) {
    char *object = (char *)object_;
    char *character_data;
    FUN_00423780(object, 1);
    FUN_0041db30((GameObject_s *)object, OF(char *, object, 0x1fd0));
    OF(f32, object, 0x1e80) = 0.0f;
    OF(nuvec_s, object, 0x214c) = v000;
    OF(f32, object, 0x1848) = 0.0f;
    OF(f32, object, 0x1878) = TOGGLEHOLDTIME;
    OF(u32, object, 0x1410) |= 0x800;
    ResetCharacterIdle((GameObject_s *)object, 2, OF(i16, object, 0x1f68));
    if (OF(void *, OF(char *, OF(char *, object, 0x1fcc), 0xc), OF(i16, object, 0x1f68) * 4) != NULL) {
        ResetAnimPacket((ANIMPACKET_s *)(object + 0x1fa8), OF(i16, object, 0x1f68));
        SetAnimTimeRandom((CHARACTERMODEL_s *)OF(void *, object, 0x1fcc), (ANIMPACKET_s *)(object + 0x1fa8));
    } else {
        ResetAnimPacket((ANIMPACKET_s *)(object + 0x1fa8), -1);
    }
    character_data = OF(char *, object, 0x1fd0);
    OF(u8, object, 0x2184) = 0;
    OF(u8, object, 0x6d) = 0;
    OF(f32, object, 0x2018) = OF(f32, character_data, 0x40);
    OF(f32, object, 0x1e34) = OF(f32, character_data, 0x34);
    OF(f32, object, 0x1e28) = OF(f32, character_data, 0x38);
    OF(f32, object, 0x1528) = OF(f32, character_data, 0x38);
    ScaleGameObject((GameObject_s *)object);
    OF(f32, object, 0x1534) = 0.0f;
    SetFlicker((GameObject_s *)object, 0.0f);
    ResetCoinPacket((COINPACKET_s *)OF(void *, object, 0xb88));
    OF(u32, object, 0x1fc) &= ~0x2000u;
    OF(f32, object, 0x1d8) = 0.0f;
    FUN_004b8c10((GameObject_s *)object, 1);
    OF(u32, object, 0x1598) = 0;
}

struct AISYS_s;
struct GameObject_s;
extern i32 HIGHGAMEOBJECT;
extern WORLDINFO_s *WORLD;
extern nuvec_s v000;
void ResetPlayerMoves(GameObject_s *object);

extern i32 FreePlay;
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position, i32 snap_to_surface);

// from saga-pc legogame/creature.cpp
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
    i32 i;
    NUVEC offset = {0.0f, 0.0f, 0.2f};
    for (i = 0; i < g_unk01056ac0; i++) {
        NUVEC position = {x, y, z};
        NuVecAdd(&position, &position, &offset);
        ResetPlayer((char *)Player[i], 1, &position, 1);
        NuVecRotateY(&offset, &offset, 0x2000);
    }
}

void FUN_00461cc0(char *object);

extern f32 FRAMETIME;
i32 FUN_00465310(Unk426f80Obj *obj);

struct ANIMPACKET_s;
typedef void (*PostAnimateFn)(char *);
