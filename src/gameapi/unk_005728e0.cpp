// from lij1 legogame/menu.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct AISYS;
typedef struct nufpar_s NUFPAR;
struct Unk5a08a0Obj;
struct Unk5a0960Flag;
struct nuhspecial_s;
struct nusound_filename_info_s;
union variptr_u;

typedef struct TIMER_s {
    // size 0x10
    f32 time_elapsed;
    u8 pad04[0x4];
    f32 time_elapsed_mod_seconds; // 0x8
    u8 pad0c[0x4];
} TIMER;

extern "C" void ResetTimer(TIMER *timer, f32 reset_time);
struct WORLDINFO_s;
struct gameobject_s;

typedef struct optionssave_s {
    u8 pad00[0x4];
    u8 music_volume; // 0x4
    u8 pad05[0x8];
} OPTIONSSAVE;

extern "C" OPTIONSSAVE TempOptions;
extern "C" f32 GameGetMusicVolume(OPTIONSSAVE *options);
extern "C" void MusicClearAll(void);
void legoSetMusicVolume(f32);

struct menu_s;
struct nufpcomjmpctx_s;

typedef struct nufpcomjmpctx_s {
    u8 pad00[0x8];
} NUFPCOMJMPCTX;

extern TIMER GameTimer;
extern f32 g_unk00f1053c;

enum FADETYPE_VALUE {
    FADE_TYPE_NONE = -1,
    FADE_TYPE_SCREEN = 0,
    FADE_TYPE_WIPE = 1,
    FADE_TYPE_STILL_WIPE = 2,
    FADE_TYPE_STILL = 3,
};

struct FADEINFO_s;

class FadeBase {
  public:
    FADEINFO_s *info;

    FadeBase() : info(NULL) {
    }

    virtual ~FadeBase();
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual FADETYPE_VALUE GetFadeType() const = 0;
};

struct FADEINFO_s {
    u8 pad00[0x8];
    f32 rate; // 0x8
    u8 pad0c[0x20];
};

class Fade : public FadeBase {
  public:
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

extern "C" Fade fade;

struct cutsys_s {
    u8 pad00[0xc];
};

typedef struct menu_s {
    // size 0xe0
    f32 menu_time;
    f32 time_04; // 0x4
    u8 pad08[0xc];
    i16 menu; // 0x14
    u8 pad16[0xca];
} MENU;

extern f32 MenuTextScale;

void PcInput_SetCtrlStringPlayer(signed char);
typedef MENU *(*PcInput_SetCtrlStringPlayer_fn)(i32 menu_id, i32 remember, i32 argument);

extern i32 MenuA;
extern "C" void BackupMenu(void);
extern "C" i32 saveload_savepresent;
extern "C" i32 GetMenuID(void);
extern "C" void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;
struct cutsys_s;
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);

#pragma pack(push, 4)
#pragma pack(pop)
extern "C" void lij1_fn_PcInput_SetCtrlStringPlayer(i32);
i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind, i32 *value, i32 skip_active);
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 player);
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x15b0];
} GAMEOBJECT;

typedef struct WORLDINFO_s {
    // size 0x5330
    char name[0x80];
    u8 pad80[0x52b0];
} WORLDINFO;

extern "C" WORLDINFO *WORLD;
extern "C" GAMEOBJECT *player;
extern "C" void NuPadMapPlayerToPort(i32 player, i32 port);
extern "C" i32 NOMUSIC;

class NuMusic { // size 0x1e4
  public:
    class Track {
      public:
        char *filenames[2];
        char *ident;
        i32 file_indexes[2];
        u32 clazz;
        f32 *entry_times;
        i32 entry_count;
        i32 entry_index;
        f32 start_offset;
        i32 pitch;
        f32 duck_volume;
        f32 duck_fade;
        f32 attenuation;
        u32 flags;
        void ManageEntryTime(void);
        void SetEntryTime(f32 time);
    };

/* NuMusic::Voice.status: the NuMusicVoiceStatusText names. */
#define NUMUSIC_VOICE_IDLE_PENDING 0
#define NUMUSIC_VOICE_IDLE 1
#define NUMUSIC_VOICE_PAUSED_PENDING 2
#define NUMUSIC_VOICE_PAUSED 3
#define NUMUSIC_VOICE_SEEKING_PENDING 4
#define NUMUSIC_VOICE_SEEKING 5
#define NUMUSIC_VOICE_PLAYPENDING 6
#define NUMUSIC_VOICE_PLAYING 7

    class Voice { // size 0x34
      public:
        i32 stream_index; // 0x130
        Track *tracks[2]; // 0x134
        i32 track_sub[2]; // 0x13c
        i32 track_index;  // 0x144
        i32 status;       // 0x148
        f32 gain;         // 0x14c
        f32 volume;       // 0x150
        f32 last_volume;  // 0x154
        f32 fade_rate;    // 0x158
        f32 play_time;    // 0x15c

        union { // size 0x4

            struct {                // size 0x4
                u8 flags;           // 0x160
                u8 unknown_0031[3]; // 0x161
            };

            u32 flags_word;
        }; // 0x160

        void SetStatusFn(i32 new_status, i32 tag);
        i32 Load(Track *track, i32 subtrack);
        i32 Cue(void);
        i32 Play(void);
        i32 Unload(void);
    };

    struct Album {
        char *name;
        Track *tracks_source;
        i32 tracks_count;
        Track *tracks[6];
        Track *GetTrack(u32 class_mask);
        i32 GetTracks(u32 class_mask, Track **out_tracks);
        void Initialise(void);
    };

    Album *albums;                            // 0x000
    i32 album_count;                          // 0x004
    Track *extra_tracks;                      // 0x008
    i32 extra_track_count;                    // 0x00c
    f32 *indexes;                             // 0x010
    i32 index_count;                          // 0x014
    i32 pitch_default;                        // 0x018
    Album *current_album;                     // 0x01c
    Track *current_track;                     // 0x020
    char current_path[256];                   // 0x024
    u8 strict_mode;                           // 0x124
    u8 unknown_125[3];                        // 0x125
    char *string_pool_start;                  // 0x128
    char *string_pool_end;                    // 0x12c
    Voice voices[2];                          // 0x130
    f32 master_volume;                        // 0x198
    f32 fader_current;                        // 0x19c
    f32 fader_target;                         // 0x1a0
    f32 fader_rate;                           // 0x1a4
    f32 duck_gain;                            // 0x1a8
    f32 duck_current;                         // 0x1ac
    f32 duck_rate;                            // 0x1b0
    f32 class_volumes[6];                     // 0x1b4
    f32 global_attenuation;                   // 0x1cc
    i32 track_index;                          // 0x1d0
    char *language;                           // 0x1d4
    Album *album;                             // 0x1d8
    struct nusound_filename_info_s *fileinfo; // 0x1dc
    i32 file_count;                           // 0x1e0

    void InitVoiceManager(void);
    char *RemovePath(char *);
    char *FindString(const char *);
    char *AllocString(const char *);
    void SubstituteString(char *src, char *dst, char *find, char *subst);
    i32 FindOrCreateSoundFile(struct nusound_filename_info_s *, i32 *, const char *, i32, i32);
    void BuildSoundTable(VARIPTR *, VARIPTR);
    void InitData(const char *, VARIPTR *, VARIPTR);
    i32 Initialise(const char *, char *, VARIPTR *, VARIPTR);
    void ParseTrack(u32, NUFPAR *);
    void xAlbum(NUFPAR *);
    static void xsAlbum(NUFPAR *, void *);
    void xAction(NUFPAR *);
    static void xsAction(NUFPAR *, void *);
    void xQuiet(NUFPAR *);
    static void xsQuiet(NUFPAR *, void *);
    void xOverlay(NUFPAR *);
    static void xsOverlay(NUFPAR *, void *);
    void xSignature(NUFPAR *);
    static void xsSignature(NUFPAR *, void *);
    void xCutscene(NUFPAR *);
    static void xsCutscene(NUFPAR *, void *);
    void xNoMusicC(NUFPAR *);
    static void xsNoMusicC(NUFPAR *, void *);
    void xGlobalAttenuation(NUFPAR *);
    static void xsGlobalAttenuation(NUFPAR *, void *);
    void xPath(NUFPAR *);
    static void xsPath(NUFPAR *, void *);
    void xStrict(NUFPAR *);
    static void xsStrict(NUFPAR *, void *);
    void xIdent(NUFPAR *);
    static void xsIdent(NUFPAR *, void *);
    void xIndex(NUFPAR *);
    static void xsIndex(NUFPAR *, void *);
    void xNoMusic(NUFPAR *);
    static void xsNoMusic(NUFPAR *, void *);
    void xNoDuck(NUFPAR *);
    static void xsNoDuck(NUFPAR *, void *);
    void xDuck(NUFPAR *);
    static void xsDuck(NUFPAR *, void *);
    void xLooping(NUFPAR *);
    static void xsLooping(NUFPAR *, void *);
    void xNonLooping(NUFPAR *);
    static void xsNonLooping(NUFPAR *, void *);
    void xAttenuation(NUFPAR *);
    static void xsAttenuation(NUFPAR *, void *);
    static void GlobalParseErrorFn(NUFPAR *);
    static void TrackParseErrorFn(NUFPAR *);
    static NUFPCOMJMPCTX top_jmp_tab[11];
    static NUFPCOMJMPCTX track_jmp_tab[15];

    void SetFader(f32 target, f32 fade_seconds);
    void SetMasterVolume(f32 volume);
    i32 GetAlbumHandle(const char *name);
    i32 SetAlbum(i32 handle);
    i32 SetAlbum(const char *name);
    static i32 ClassToIX(u32 class_mask);
    const char *ClassToName(u32 class_mask);
    void SetClassVolume(u32 class_mask, f32 volume);
    void Debug(i32 unused, i32 y);
    void GetSoundFiles(struct nusound_filename_info_s **files, i32 *count);
    i32 PauseTrack(u32 class_mask);
    i32 ResumeTrack(u32 class_mask);
    i32 SelectTrackByHandle(u32 class_mask, i32 handle);
    i32 GetTrackHandle(u32 class_mask, const char *name);
    i32 GetStatus(u32 class_mask, i32 *per_class_status);
    i32 SelectTrack(u32 class_mask, const char *name);
    Voice *FindVoiceByTrack(Track *track);
    Voice *FindVoiceByClass(u32 class_mask);
    Voice *FindVoiceByClassAndStatus(u32 class_mask, u32 status);
    Voice *FindIdleVoice(void);
    i32 StopAll(i32 mode);
    i32 StopTrack(u32 class_mask, i32 fade);
    i32 SetTrackEntryTimeByClass(u32 class_mask, f32 time);
    i32 PlayTrack(u32 class_mask);
    i32 PlayTrack(u32 class_mask, u32 unused);
    i32 PlayTrackI(u32 class_mask, u32 prepare_only);
    i32 CueTrack(u32 class_mask);
    void Process(f32 delta);
    NuMusic();
    ~NuMusic();
    f32 GetDuck();
    static NuMusic *GetPlayer();
    void NoMusic(i32 no_music);
};

extern NuMusic music_man;
void NuPadSetConnected(i32 port, char connected);
struct GAMESAVE_s;
extern "C" GAMESAVE_s *Game_;

struct OPTIONSSAVE_s {
    u8 pad00[0x4];
    u8 music_volume; // 0x4
    u8 pad05[0xb];
};

extern i32 g_unk00f10538;
extern "C" f32 lij1_var_009cace4;
extern "C" f32 FRAMETIME;
extern "C" f32 lij1_var_009cadec;
extern "C" i32 lij1_var_00a28b4c;
extern "C" void lij1_fn_0055acd0(void);
extern "C" i32 lij1_fn_00674a00(const char *name, void *buffer, void **end, f32 frameTime, i32 (*callback)(void), f32 volume, i32 flag);

struct Unk004b2f00Trailer {
    char *name; // 0x0
    u8 pad04[0x4];
};

struct Trailer004b01d0;
extern "C" Trailer004b01d0 lij1_var_00936e80[];
extern "C" i32 lij1_var_009cae68;
extern "C" variptr_u characterbuffer_ptr;
extern "C" variptr_u characterbuffer_end;
extern "C" f32 lij1_var_00a95fe4;
extern "C" void FinishLoop(i32 frames);

struct Unk004b2a10CutObj {
    u8 pad00[0x88];
    u8 flags; // 0x88
    u8 pad89[0x7];
    f32 speed; // 0x90
    u8 pad94[0x4];
    f32 rate; // 0x98
};

struct CUTINFO_s {
    u8 pad00[0x4];
    Unk004b2a10CutObj *object; // 0x4
    u8 pad08[0x4c];
    f32 speed; // 0x54
    f32 time;  // 0x58
    u8 pad5c[0x4];
    f32 frames; // 0x60
};

extern "C" CUTINFO_s *CutScene_Find(cutsys_s *system, char *name);
struct Unk5a08a0Obj;
struct Unk5a0960Flag;
extern "C" void lij1_fn_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);

static i32 FUN_00571900(MENU *menu) {
    f32 music_volume;
    if (((char *)Game_)[0xb] == 0) {
        music_volume = 0.0f;
    } else {
        music_volume = GameGetMusicVolume((OPTIONSSAVE *)((char *)&TempOptions));
    }
    if (g_unk00f10538 != 0) {
        if (g_unk00f10538 == 1) {
            if (lij1_var_009cace4 > 0.0f) {
                lij1_var_009cace4 -= FRAMETIME;
            } else {
                lij1_var_009cadec += FRAMETIME * 2.0f;
                if (lij1_var_009cadec > 1.0f) {
                    lij1_var_009cadec = 1.0f;
                    g_unk00f10538 = 0;
                }
            }
        } else if (lij1_var_009cace4 > 0.0f) {
            music_volume = 0.0f;
            lij1_var_009cace4 -= FRAMETIME;
            if (lij1_var_009cace4 <= 0.0f) {
                if (lij1_var_00a28b4c == 0) {
                    music_man.StopAll(0);
                    MusicClearAll();
                    lij1_fn_0055acd0();
                }
                lij1_fn_00674a00((const char *)(((Unk004b2f00Trailer *)lij1_var_00936e80)[lij1_var_009cae68].name), &characterbuffer_ptr,
                                 (void **)&characterbuffer_end, lij1_var_00a95fe4, 0, (f32)(u8)((char *)Game_)[0xa] / 10.0f,
                                 (u8)((char *)Game_)[0x10]);
                FinishLoop(2);
                lij1_var_009cae68 = 0;
                ResetTimer(&GameTimer, 0.0f);
                CUTINFO_s *cut = CutScene_Find(*(cutsys_s **)(((char *)WORLD) + 0x2af0), "titles");
                if (cut != 0 && cut->object != 0 && (cut->object->flags & 2) != 0) {
                    cut->object->speed = 1.0f;
                    cut->speed = cut->object->speed;
                    cut->time = 0.0f;
                    cut->object->rate = cut->frames * lij1_var_00a95fe4;
                }
                menu->menu_time = 0.0f;
                menu->time_04 = 0.0f;
                if (GetMenuID() == 1) {
                    BackupMenu();
                }
                lij1_var_009cadec = 0.0f;
                g_unk00f10538 = 1;
                lij1_var_009cace4 = 0.5f;
                if (lij1_var_00a28b4c == 0 && NOMUSIC == 0) {
                    music_man.StopAll(0);
                    lij1_fn_005a0960(*(Unk5a08a0Obj **)(((char *)WORLD) + 0x12c), 0, (Unk5a0960Flag *)((char *)Game_ + 4), 0);
                }
            }
        } else if (g_unk00f10538 == 2) {
            lij1_var_009cadec -= FRAMETIME * 2.0f;
            if (lij1_var_009cadec <= 0.0f) {
                lij1_var_009cadec = 0.0f;
                lij1_var_009cace4 = 0.1f;
            }
            music_volume *= lij1_var_009cadec;
        }
        legoSetMusicVolume(music_volume);
        return 1;
    }
    legoSetMusicVolume(music_volume);
    return 0;
}

extern "C" OPTIONSSAVE_s *Game_OptionsSave;
void FUN_00571c70(void);
extern "C" i32 GAMEDEMO;
extern "C" void PcInput_SelectConfiguration(i32 a, i32 b, i32 c);

extern "C" void FUN_005728e0(MENU *menu) {
    i32 kind;
    i32 value;
    if (FUN_00571900(menu)) {
        return;
    }
    if (menu->menu_time >= 30.0) {
        g_unk00f10538 = 2;
        return;
    }
    if (!(GameTimer.time_elapsed >= 3.0f)) {
        return;
    }
    lij1_fn_PcInput_SetCtrlStringPlayer(0);
    i32 port = PcInput_ScanForAnyInput(0, 26, &kind, &value, 1);
    if (port < 0) {
        return;
    }
    port = PcInput_RemapVirtualKeyboard(port, 0);
    NuPadMapPlayerToPort(0, port);
    NuPadSetConnected(port, 1);
    lij1_fn_PcInput_SetCtrlStringPlayer(0);
    if (((char (*)(i32, i32, i32))PcInput_SelectConfiguration)(port, 0, -1)) {
        ((PcInput_SetCtrlStringPlayer_fn)PcInput_SetCtrlStringPlayer)(1, saveload_savepresent != 0, -1);
    } else {
        ((PcInput_SetCtrlStringPlayer_fn)PcInput_SetCtrlStringPlayer)(0x18, 0, -1);
    }
}

struct Unk004b2d90Opts {
    u8 pad00[0xb];
    u8 flag; // 0xb
};

extern "C" f32 g_unk00e08854;
extern "C" f32 g_unk00e08850;
extern "C" u16 *g_txt_GEN_PCPRESSSTARTFE;

extern "C" void FUN_00572990(MENU *menu) {
    if (GameTimer.time_elapsed >= 3.0f && GameTimer.time_elapsed_mod_seconds < 0.666f) {
        f32 y =
            (Unk004b2d90Opts *)Game_OptionsSave != 0 && ((Unk004b2d90Opts *)Game_OptionsSave)->flag != 0 ? g_unk00e08854 : g_unk00e08850;
        SmartTextEx((char *)g_txt_GEN_PCPRESSSTARTFE, 0.0f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, 255, 255, 255, 1.7f, 1,
                    0, 0, (i32)((f32)MenuA * g_unk00f1053c));
    }
    if (GAMEDEMO != 0 && GameTimer.time_elapsed >= 3.0f) {
        FUN_00571c70();
    }
}

extern i32 MenuA;
extern f32 MenuTextScale;
