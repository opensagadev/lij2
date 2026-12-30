// from lb1 gameapi/unk_00651200.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
class FadeBase;
struct OPTIONSSAVE_s;
struct nusound_filename_info_s;

typedef struct nufpar_s {
    u8 pad00[0x984];
} NUFPAR;

static f32 FUN_008f31b0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

struct nuvec_s;

struct nufpar_s;

struct NuMusic {
    struct Track {
        char *filenames[2];  // 0x00, [1] from NOMUSIC
        char *ident;         // 0x08
        i32 file_indexes[2]; // 0x0c
        u32 clazz;           // 0x14
        f32 *entry_times;    // 0x18
        i32 entry_count;     // 0x1c
        i32 entry_index;     // 0x20
        f32 start_offset;    // 0x24
        i32 pitch;           // 0x28
        f32 duck_volume;     // 0x2c
        f32 duck_fade;       // 0x30
        f32 attenuation;     // 0x34
        u32 flags;           // 0x38, 1 = no duck, 2 = looping

        void ManageEntryTime();
        void SetEntryTime(f32 time);
    };

    struct Voice {        // size 0x34
        i32 stream_index; // 0x00
        Track *tracks[2]; // 0x04
        i32 track_sub[2]; // 0x0c
        i32 track_index;  // 0x14
        i32 status;       // 0x18
        f32 gain;         // 0x1c
        u8 pad20[4];      // 0x20, TCS volume: only Process (unported) uses it
        f32 last_volume;  // 0x24
        f32 fade_rate;    // 0x28
        f32 play_time;    // 0x2c
        u32 flags_word;   // 0x30, 1 = stop at fade-out, 2 = paused

        void SetStatusFn(i32 new_status, i32 tag);
        i32 Load(Track *track, i32 subtrack);
        i32 Cue();
        i32 Play();
        i32 Unload();
    };

    struct Album {            // size 0x24
        char *name;           // 0x00
        Track *tracks_source; // 0x04
        i32 tracks_count;     // 0x08
        Track *tracks[6];     // 0x0c, by class index

        Track *GetTrack(u32 class_mask);
        i32 GetTracks(u32 class_mask, Track **out_tracks);
        void Initialise();
    };

    Album *albums;                            // 0x000
    i32 album_count;                          // 0x004
    Track *tracks;                            // 0x008
    i32 track_count;                          // 0x00c
    f32 *indexes;                             // 0x010
    i32 index_count;                          // 0x014
    i32 pitch_default;                        // 0x018
    Album *current_album;                     // 0x01c
    Track *current_track;                     // 0x020
    char current_path[0x100];                 // 0x024
    u8 strict;                                // 0x124
    u8 pad125[3];                             // 0x125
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
    i32 track_index;                          // 0x1d0, picks Track::filenames[]
    char *language;                           // 0x1d4
    Album *album;                             // 0x1d8
    struct nusound_filename_info_s *fileinfo; // 0x1dc
    i32 file_count;                           // 0x1e0

    NuMusic();
    ~NuMusic();

    void InitVoiceManager();
    char *RemovePath(char *path);
    char *FindString(const char *str);
    char *AllocString(const char *str);
    void SubstituteString(char *dst, char *src, char *find, char *subst);
    i32 FindOrCreateSoundFile(struct nusound_filename_info_s *files, i32 *count, const char *name, i32 streaming, i32 pitch);
    void BuildSoundTable(VARIPTR *cursor, VARIPTR end);
    void InitData(const char *file, VARIPTR *cursor, VARIPTR end);
    i32 Initialise(const char *file, char *language, VARIPTR *cursor, VARIPTR end);

    static void GlobalParseErrorFn(struct nufpar_s *parser);
    static void TrackParseErrorFn(struct nufpar_s *parser);
    void ParseTrack(i32 track_class, struct nufpar_s *parser);

    void xIndex(struct nufpar_s *parser);
    void xNoDuck(struct nufpar_s *parser);
    void xLooping(struct nufpar_s *parser);
    void xNonLooping(struct nufpar_s *parser);
    void xPath(struct nufpar_s *parser);
    void xStrict(struct nufpar_s *parser);
    void xIdent(struct nufpar_s *parser);
    void xNoMusic(struct nufpar_s *parser);
    void xDuck(struct nufpar_s *parser);
    void xAttenuation(struct nufpar_s *parser);
    void xAlbum(struct nufpar_s *parser);
    void xAction(struct nufpar_s *parser);
    void xQuiet(struct nufpar_s *parser);
    void xOverlay(struct nufpar_s *parser);
    void xSignature(struct nufpar_s *parser);
    void xCutscene(struct nufpar_s *parser);
    void xNoMusicC(struct nufpar_s *parser);
    void xGlobalAttenuation(struct nufpar_s *parser);

    static void xsIndex(struct nufpar_s *parser, void *thisptr);
    static void xsNoDuck(struct nufpar_s *parser, void *thisptr);
    static void xsLooping(struct nufpar_s *parser, void *thisptr);
    static void xsNonLooping(struct nufpar_s *parser, void *thisptr);
    static void xsPath(struct nufpar_s *parser, void *thisptr);
    static void xsStrict(struct nufpar_s *parser, void *thisptr);
    static void xsIdent(struct nufpar_s *parser, void *thisptr);
    static void xsNoMusic(struct nufpar_s *parser, void *thisptr);
    static void xsDuck(struct nufpar_s *parser, void *thisptr);
    static void xsAttenuation(struct nufpar_s *parser, void *thisptr);
    static void xsAlbum(struct nufpar_s *parser, void *thisptr);
    static void xsAction(struct nufpar_s *parser, void *thisptr);
    static void xsQuiet(struct nufpar_s *parser, void *thisptr);
    static void xsOverlay(struct nufpar_s *parser, void *thisptr);
    static void xsSignature(struct nufpar_s *parser, void *thisptr);
    static void xsCutscene(struct nufpar_s *parser, void *thisptr);
    static void xsNoMusicC(struct nufpar_s *parser, void *thisptr);
    static void xsGlobalAttenuation(struct nufpar_s *parser, void *thisptr);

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
    Voice *FindIdleVoice();
    i32 StopAll(i32 mode);
    i32 StopTrack(u32 class_mask, i32 fade);
    i32 SetTrackEntryTimeByClass(u32 class_mask, f32 time);
    i32 PlayTrack(u32 class_mask);
    i32 PlayTrack(u32 class_mask, u32 prepare_only);
    i32 PlayTrackI(u32 class_mask, u32 prepare_only);
    i32 CueTrack(u32 class_mask);
    void Process(f32 delta);
    f32 GetDuck();
    static NuMusic *GetPlayer();
    void NoMusic(i32 no_music);
};

extern NuMusic music_man;
struct FADETYPE;

struct FADEINFO_s {
    u8 pad00[0x4];
    f32 fade; // 0x4
    u8 pad08[0xc];
};

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct FADETYPE {
    i32 type;
};

extern i32 g_unk00ec63e8;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 g_unk01060f50;
extern f32 CreditsTime;
extern f32 CreditsFinishedTime;
extern i32 CreditsFlag;
extern f32 CreditsAlpha;
static f32 FUN_008f31b0(i32 angle);
struct LEVELDATA_s;

struct MENU_s {
    u8 pad00[0x44];
    u32 buttons_pressed; // 0x44
};

struct OPTIONSSAVE_s;
extern "C" OPTIONSSAVE_s *Game_OptionsSave;
extern LEVELDATA_s *NewLData;
extern "C" LEVELDATA_s *HUB_LDATA;
extern LEVELDATA_s *g_unk0105d5c0;
extern "C" f32 GameSetMusicVolume(OPTIONSSAVE_s *options);
void legoSetMusicVolume(float v);
extern "C" void MusicClearAll(void);
void FUN_00988740(void);

void Credits_UpdateMenu(MENU_s *menu) {
    f32 volume = Game_OptionsSave != NULL ? GameSetMusicVolume(Game_OptionsSave) : 1.0f;
    f32 previous_time = CreditsTime;
    if (CreditsFlag != 0) {
        f32 progress;
        legoSetMusicVolume(0.0f);
        CreditsTime += g_unk01060f50;
        switch (CreditsFlag) {
            case 1:
                if (previous_time < (f64)0.1f && CreditsTime >= (f64)0.1f) {
                    music_man.StopAll(0);
                    MusicClearAll();
                    FUN_00988740();
                }
                if (CreditsTime >= 1.0f) {
                    CreditsFlag = 2;
                    GameAudio_PlaySfx(0x40, NULL, 0, 0);
                    progress = 1.0f;
                } else {
                    progress = CreditsTime;
                }
                break;
            case 2:
                if (CreditsTime >= 3.0f) {
                    CreditsFlag = 3;
                    CreditsTime = 0.0f;
                }
                progress = 1.0f;
                break;
            default:
                if (CreditsTime >= 1.1f) {
                    FADETYPE fade_type;
                    if (g_unk0105d5c0 != NULL) {
                        (*(LEVELDATA_s **)&NewLData) = g_unk0105d5c0;
                        g_unk0105d5c0 = NULL;
                    } else {
                        (*(LEVELDATA_s **)&NewLData) = HUB_LDATA;
                    }
                    fade_type.type = 3;
                    FadeSys.SetFade(fade_type, 0);
                }
                progress = 1.0f - CreditsTime;
                if (progress < 0.0f) {
                    progress = 0.0f;
                }
                break;
        }
        CreditsAlpha = FUN_008f31b0((i32)(progress * 16384.0));
    } else {
        if (FadeSys.fade == 0.0f) {
            CreditsTime += g_unk01060f50;
        }
        if (CreditsFinishedTime > 0.0f) {
            CreditsFinishedTime += g_unk01060f50;
            if (CreditsFinishedTime >= 1.1f) {
                CreditsFlag = 1;
                CreditsAlpha = 0.0f;
                CreditsTime = 0.0f;
            }
            if (CreditsAlpha > 0.0f) {
                CreditsAlpha -= g_unk01060f50;
                if (CreditsAlpha < 0.0f) {
                    CreditsAlpha = 0.0f;
                }
            }
        } else if ((menu->buttons_pressed & g_unk00ec63e8) != 0 || CreditsTime >= g_unk01060f50) {
            CreditsFinishedTime = 0.001f;
        }
        legoSetMusicVolume(CreditsAlpha * volume);
    }
}
