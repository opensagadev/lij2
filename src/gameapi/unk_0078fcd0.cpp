// from lsw2 legoapi/cutscenes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
typedef struct NUGCUTCHAR_s NUGCUTCHAR;
typedef struct NUGCUTLOCATOR_s NUGCUTLOCATOR;
typedef struct NUGCUTLOCATORSYS_s NUGCUTLOCATORSYS;
typedef struct NUGCUTSCENE_s NUGCUTSCENE;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
typedef struct instNUGCUTCHAR_s instNUGCUTCHAR;
typedef struct instNUGCUTLOCATOR_s instNUGCUTLOCATOR;
extern int texanimbits;
struct WORLDINFO_s;
struct instNUGCUTSCENE_s;
#define CUTINFO_STOP_GAME 0x1
#define CUTINFO_DRAW_WORLD 0x2
#define CUTINFO_TRANSLATE 0x4
#define CUTINFO_LOCK_FOG 0x8
#define CUTINFO_NO_FOG 0x10
#define CUTINFO_LOOPING 0x800
#define CUT_TEXANIMS 4

typedef struct CUTTEXANIM {
    u8 pad00[0x4];
    i32 index; // 0x4
} CUTTEXANIM;

typedef struct CUTINFO {
    u8 pad00[0x4];
    struct instNUGCUTSCENE_s *instance; // 0x4
    u8 pad08[0x40];
    u32 flags; // 0x48
    u8 pad4c[0x4];
    f32 frames_per_second; // 0x50
    u8 pad54[0x12];
    i16 music_index; // 0x66
    u8 pad68[0x2];
    u8 linked_audio; // 0x6a
    u8 pad6b[0x4];
    char debris_render_group; // 0x6f
    u8 pad70[0x50];
    CUTTEXANIM texture_animations[CUT_TEXANIMS]; // 0xc0
    u8 pade0[0x20];
} CUTINFO;

#define MAX_LEVEL_CUTSCENES 8
extern i32 CUTSTOPGAME;
extern "C" CUTINFO *CutStopInfo;
extern "C" i32 CUTNOFOG;
extern "C" i32 CUTTRANSLATE;
extern "C" i32 CutSceneWaiting;
extern "C" i32 CUTLOCKFOG;
extern "C" i32 CUTDRAWWORLD;
extern "C" f32 CutBorderScale;
extern "C" i32 cut_waiting_for_new_level;
extern "C" void StartNewCutScenes(void);
typedef void GLOBALCHARACTERRENDER(NUVEC *position, i16 angle, int character, int unused, struct EDCREATURE_s *creature);
typedef struct nuhgobj_s NUHGOBJ;

struct nuhgobj_s {
    u8 pad00[0xb8];
};

extern "C" int debris_render_group;

typedef void NUGCUTLOC_RESETFN(struct instNUGCUTSCENE_s *icutscene, NUGCUTLOCATORSYS *locatorsys, instNUGCUTLOCATOR *ilocator,
                               NUGCUTLOCATOR *locator);

typedef void NUGCUTLOC_UPDATEFN(struct instNUGCUTSCENE_s *icutscene, NUGCUTLOCATORSYS *locatorsys, instNUGCUTLOCATOR *ilocator,
                                NUGCUTLOCATOR *locator, float current_frame, NUMTX *wm, int paused);

typedef struct instNUGCUTSCENE_s {
    u8 pad00[0x88];
    int played_first_frame : 1; // 0x88
    int is_playing : 1;         // 0x88
    int is_paused : 1;          // 0x88
    int looping : 1;            // 0x88
    int oscillate : 1;          // 0x88
    int dont_stop_at_start : 1; // 0x88
    int autostart : 1;          // 0x88
    int has_mtx : 1;            // 0x88
    int checkbboxclip : 1;      // 0x88
    int checkmaxdist : 1;       // 0x88
    int is_visible : 1;         // 0x88
    int is_disabled : 1;        // 0x88
    int is_finished : 1;        // 0x88
    int repeat : 5;             // 0x88
    int inverted : 1;           // 0x88
    int synchro_counter : 8;    // 0x88
    int next_loaded : 1;        // 0x88
    int doublebuff : 1;         // 0x88
    int is_streaming : 1;       // 0x88
    int waitsoundstream : 1;    // 0x88
    u8 pad8c[0xc];
    float rate; // 0x98
    u8 pad9c[0x5c];
} instNUGCUTSCENE;

typedef NUHGOBJ *NUCUTSCENEGETHGOBJ(instNUGCUTSCENE *icutscene, int ix);

typedef void NUCUTSCENECHARACTERRENDER(instNUGCUTSCENE *icutscene, NUGCUTSCENE *cutscene, instNUGCUTCHAR *icutchar, NUGCUTCHAR *cutchar,
                                       float current_frame, int paused);

typedef void NUCUTSCENECHARACTEREVAL(instNUGCUTSCENE *icutscene, NUGCUTSCENE *cutscene, instNUGCUTCHAR *icutchar, NUGCUTCHAR *cutchar,
                                     float current_frame);

typedef void NUCUTSCENESFXUPDATE(NUGCUTLOCATORSYS *locatorsys, instNUGCUTLOCATOR *ilocator, NUGCUTLOCATOR *locator, float current_frame,
                                 NUMTX *wm, int paused);

void instNuGCutScenePause(struct instnugcutscene_s *, int);
typedef void (*instNuGCutScenePause_fn)(instNUGCUTSCENE *icutscene, int pause);

void instNuGCutSceneStop(struct instnugcutscene_s *);
typedef void (*instNuGCutSceneStop_fn)(instNUGCUTSCENE *icutscene);

void instNuGCutSceneStart(struct instnugcutscene_s *);
typedef void (*instNuGCutSceneStart_fn)(instNUGCUTSCENE *icutscene);

extern "C" void instNuGCutSceneReset(instNUGCUTSCENE *icutscene);

int PlayCutMusic(int, int, void *);
typedef void (*PlayCutMusic_fn)(int Sfx, int Mode, instNUGCUTSCENE *inst);

void SetLinkedCutSceneMusic(void *, int);
typedef void (*SetLinkedCutSceneMusic_fn)(instNUGCUTSCENE *inst, int Mode);

typedef struct WORLDINFO_s {
    u8 pad00[0x8a8];
    CUTINFO cutscenes[MAX_LEVEL_CUTSCENES]; /* 0x08a8 */ // 0x8a8
    int cutscene_count; /* 0x10a8 */                     // 0x10a8
    u8 pad10ac[0xa0c];
} WORLDINFO;

extern WORLDINFO *WORLD;
extern float FRAMETIME;
extern "C" void PauseGameAudio(int pause);
extern "C" void DebrisSetRenderGroup(int group);
extern "C" void ResetPanelPositions(void);
extern "C" void ResetGameFog(void);
extern CUTINFO *NewCutInfo[8];
extern int cutaudiopaused;
extern int CutFrame;
extern int ACTIVECUTCOUNT;
extern float CutBorderScale;
extern int cut_waiting_for_new_level;
extern "C" int readpads_always;

static void SetStopCutFlags(CUTINFO *cut) {
    CUTSTOPGAME = 1;
    CutStopInfo = cut;
    CUTDRAWWORLD = cut->flags & CUTINFO_DRAW_WORLD;
    CUTTRANSLATE = cut->flags & CUTINFO_TRANSLATE;
    CUTLOCKFOG = cut->flags & CUTINFO_LOCK_FOG;
    CUTNOFOG = cut->flags & CUTINFO_NO_FOG;
    DebrisSetRenderGroup(cut->debris_render_group);
}

static void ResetCutTexAnims(CUTINFO *cut) {
    int i;

    for (i = 0; i < CUT_TEXANIMS; i++) {
        if (cut->texture_animations[i].index != -1) {
            (*(unsigned int *)&texanimbits) &= ~(1 << cut->texture_animations[i].index);
        }
    }
}

static int ReadPad(CUTINFO *cut, int unused) {
    int i;

    if (cut == NULL || cut->instance == NULL) {
        return 0;
    }
    instNuGCutSceneReset(cut->instance);
    cut->instance->rate = cut->frames_per_second * FRAMETIME;
    ((instNuGCutSceneStart_fn)instNuGCutSceneStart)(cut->instance);
    if (cut->flags & CUTINFO_LOOPING) {
        cut->instance->looping = 1;
    } else {
        cut->instance->looping = 0;
    }
    if (cut->music_index != -1) {
        ((PlayCutMusic_fn)PlayCutMusic)(cut->music_index, cut->linked_audio ? 0xd : 0xb, cut->instance);
        cut->instance->rate = 0.0f;
        if (cut->flags & CUTINFO_STOP_GAME) {
            CutSceneWaiting = 1;
            PauseGameAudio(0);
            cutaudiopaused = 1;
        } else {
            cutaudiopaused = 0;
        }
    } else {
        PauseGameAudio(0);
        ((SetLinkedCutSceneMusic_fn)SetLinkedCutSceneMusic)(cut->instance, cut->linked_audio ? 0xd : 0xb);
        cut->instance->rate = cut->frames_per_second * FRAMETIME;
        if (cut->flags & CUTINFO_STOP_GAME) {
            CutSceneWaiting = 0;
            cutaudiopaused = 0;
        }
    }
    if (cut->flags & CUTINFO_STOP_GAME) {
        ResetPanelPositions();
        CutFrame = 0;
        for (i = 0; i < WORLD->cutscene_count; i++) {
            if (WORLD->cutscenes[i].instance->is_playing) {
                if (&WORLD->cutscenes[i] != cut && WORLD->cutscenes[i].instance && (WORLD->cutscenes[i].flags & CUTINFO_STOP_GAME)) {
                    WORLD->cutscenes[i].instance->rate = 0.0f;
                    ((instNuGCutSceneStop_fn)instNuGCutSceneStop)(WORLD->cutscenes[i].instance);
                } else {
                    WORLD->cutscenes[i].instance->rate = 0.0f;
                    ((instNuGCutScenePause_fn)instNuGCutScenePause)(WORLD->cutscenes[i].instance, 1);
                }
            }
        }
        SetStopCutFlags(cut);
        ACTIVECUTCOUNT = 1;
        CutBorderScale = 1.0f;
        cut_waiting_for_new_level = 0;
        ResetGameFog();
        ResetCutTexAnims(cut);
    }
    return 1;
}

extern "C" void StartNewCutScenes(void) {
    int i;

    for (i = 0; i < readpads_always; i++) {
        ReadPad(NewCutInfo[i], 0);
    }
    readpads_always = 0;
}
