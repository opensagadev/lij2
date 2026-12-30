// from lb1 gameapi/cutscene_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct CutEvalCharacterInstance;
struct CutEvalObject;
struct CutLoadSys;
struct CutResetInstance;
struct GCutscene;
struct GameObject_s;
struct Unk0061b460Inner;
struct Unk0061b460List;
struct instnugcutscene_s;
struct WORLDINFO_s;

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

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct nuinstance_s {
    u8 pad00[0x44];

    union {
        unsigned int flags; // 0x44, bit 0 = visible

        struct {
            unsigned int visible : 1;            // bit 0
            unsigned int on_screen : 1;          // bit 1
            unsigned int bit2 : 1;               // bit 2
            unsigned int no_visibility_test : 1; // bit 3
        };
    };

    u8 pad48[0x8];
};

struct nuspecial_s {
    u8 pad00[0x40];
    struct nuinstance_s *instance; // 0x40
    u8 pad44[0x4];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct nuvec_s;
struct numtx_s;

float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
typedef struct numtx_s NUMTX;

struct TERRSURFACE_s {
    u8 pad00[0x14];
    u32 flags; // 0x14
    u8 pad18[0x4];
};

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

struct DcoCutScene {
    u8 pad00[0x8];
    i16 object_id; // 0x8
    u8 pad0a[0x2];
};

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0x94];
    f32 blend_time; // 0x1bc
    u8 pad1c0[0x80];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;

typedef struct cut_locator_function_entry_s {
    u8 pad00[0x14];
} CUT_LOCATOR_FUNCTION_ENTRY;

extern DcoCutScene *CutSceneSys;
extern CUT_LOCATOR_FUNCTION_ENTRY g_unk00ecabf4[2];
extern f32 g_unk0105c20c;
extern i32 (*lb1_var_00acb800)();
void FUN_008459b0(CutLoadSys *scene);
typedef struct cut_load_character_s CUT_LOAD_CHARACTER;

struct cut_load_character_s {
    u8 pad00[0x50];
    struct CutEvalObject *model; // 0x50
    u8 pad54[0x8];
    u8 flags; // 0x5c
    u8 pad5d[0x3];
};

void CutScene_EvalCharacter(instnugcutscene_s *owner, void *load, CutEvalCharacterInstance *instance, CUT_LOAD_CHARACTER *character,
                            f32 frame);

void CutScene_CreateCharacterInstance(CUT_LOAD_CHARACTER *character, CutEvalCharacterInstance *instance);

struct Unk0061b460World {
    u8 pad00[0x1c];
    Unk0061b460Inner *inner; // 0x1c
    u8 pad20[0x29b8];
    Unk0061b460List *list; // 0x29d8
    u8 pad29dc[0x118];
};

struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void CutScene_ResetCharacters(CutResetInstance *instance);
typedef void (*GCutsceneCallback)(void *);

typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);

void FUN_009dab30(i32 v);
void GCutsceneSetCallback_ad7590(GCutsceneItemCallback fn);
void GCutsceneSetCallback_ad7598(GCutsceneCallback fn);
void GCutsceneSetCallback_ad759c(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a4(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a8(GCutsceneCallback fn);
void FUN_00991c50(GCutsceneCallback fn);
void FUN_0084c000(int index, GCutscene *cs, float t, i32 paused);
void FUN_0084bec0(void *rigid, nuhspecial_s *instance, NUMTX *matrix);
struct GAMECAMERA_s;
struct TERRSURFACE_s;
extern TERRSURFACE_s SurfaceTypes[32];
extern f32 g_unk009ca98c;

struct CutLevelObject {
    u8 pad00[0x1f84];
    nuhspecial_s special; // 0x1f84
};

struct CutReflectWorld {
    u8 pad00[0x2b04];
    CutLevelObject *level_objects; // 0x2b04
};

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 mask);

extern "C" i32 ShadowInfo(void);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 LevelObject_FindIndexFromName_RefOnly(char *name);
i32 LevelObject_GetReflection(i32 index);
void FUN_00644990(i32 value);
void FUN_006449c0(void);

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *sp, numtx_s *mtx);

void FUN_0084bec0(void *rigid, nuhspecial_s *instance, NUMTX *matrix) {
    CutReflectWorld *world = (CutReflectWorld *)((Unk0061b460World * (*)()) WorldInfo_CurrentlyActive)();
    if (lb1_var_00acb800 == 0 || lb1_var_00acb800() == 0) {
        return;
    }
    NUVEC *position = (NUVEC *)&matrix->m30;
    if (!(NuVecDistSqr(position, (nuvec_s *)((char *)GameCam + 0xe8), 0) < g_unk0105c20c)) {
        return;
    }
    f32 ground = GameShadow(0, position, g_unk009ca98c, -1);
    if ((f64)ground == 2000000.0) {
        return;
    }
    i32 surface = ShadowInfo();
    if (static_cast<u32>(surface) > 0x20 || (SurfaceTypes[surface].flags & 2) == 0) {
        return;
    }
    NUMTX reflection = *matrix;
    reflection.m01 = -reflection.m01;
    reflection.m11 = -reflection.m11;
    reflection.m21 = -reflection.m21;
    reflection.m31 = ground - (reflection.m31 - ground);
    nuhspecial_s *special = NULL;
    i32 index = LevelObject_FindIndexFromName_RefOnly(NuSpecialGetName(instance));
    if (index != -1) {
        index = LevelObject_GetReflection(index);
        if (index != -1) {
            special = &world->level_objects[index].special;
        }
    }
    if (special == NULL) {
        special = instance;
    }
    FUN_00644990(0);
    ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(special, &reflection);
    FUN_006449c0();
}

void CutScenes_InitSystem(i32 system) {
    (*(i32 *)&CutSceneSys) = system;
    FUN_009dab30((i32)g_unk00ecabf4);
    GCutsceneSetCallback_ad7590((GCutsceneItemCallback)FUN_0084c000);
    GCutsceneSetCallback_ad759c((GCutsceneCallback)FUN_008459b0);
    GCutsceneSetCallback_ad75a8((GCutsceneCallback)CutScene_CreateCharacterInstance);
    GCutsceneSetCallback_ad75a4(((void (*)(void *))CutScene_ResetCharacters));
    GCutsceneSetCallback_ad7598(((void (*)(void *))CutScene_EvalCharacter));
    FUN_00991c50((GCutsceneCallback)FUN_0084bec0);
}
