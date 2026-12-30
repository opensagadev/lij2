// from lb1 gameapi/gamestatus_lsw_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
struct AddPartParams;
class FadeBase;
struct GAMEMESSAGE_s;
struct nufpar_s;
struct nusound_filename_info_s;
struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_s {
    struct nugscn_s *scene;      // 0x0
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_s NUHSPECIAL;
float NuFmod(float a, float b);

static f32 FUN_008f0370(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return FUN_008f0370(angle + 0x4000);
}

struct nuvec_s;
struct numtx_s;

static void FUN_008f0410(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = FUN_008f0370(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

static void FUN_008f04e0(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = FUN_008f0370(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

static void FUN_008f05b0(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = FUN_008f0370(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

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

void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 angle);
void NuMtxScale(NUMTX *m, NUVEC *s);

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
    u8 pad08[0x8];
    u32 flags; // 0x10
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
typedef struct numtx_s NUMTX;

struct APIDEBRISSYS_s {
    u8 pad00[0xc];
};

struct FADETYPE {
    i32 type;
};

extern f32 g_unk00d141b4;
extern struct TIMER_s g_unk00a95ff0;

typedef struct nugscn_s {
    u8 pad00[0x18];
    struct nugobject_s **objects; // 0x18
    u8 pad1c[0x1f0];
} NUGSCN;

struct nuspecial_s {
    u8 pad00[0x48];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct nugobject_s {
    u8 pad00[0x50];
};

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    u8 pad00[0x4];
    nuvec_s *position;        // 0x4
    nuvec_s *target_position; // 0x8
    f32 scale;                // 0xc
    f32 target_scale;         // 0x10
    u8 red;                   // 0x14
    u8 green;                 // 0x15
    u8 blue;                  // 0x16
    u8 alpha;                 // 0x17
    u32 flags;                // 0x18
    f32 duration;             // 0x1c
    f32 delay;                // 0x20
    u8 pad24[0x2];
    i16 icon;              // 0x26
    nuhspecial_s *special; // 0x28
    u32 score;             // 0x2c
    u8 pad30[0x8];
    void (*delay_fn)(GAMEMESSAGE_s *); // 0x38
    u8 pad3c[0x4];
    void (*update_fn)(GAMEMESSAGE_s *);
    u8 pad44[0x4];
    void (*end_fn)(GAMEMESSAGE_s *); // 0x48
    i8 player;                       // 0x4c
    u8 pad4d;
    u8 b4e; // 0x4e
    u8 pad4f;
} ADDGAMEMSG;

struct GAMEPAD_s;

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    u8 pad40[0x40];
    nuvec_s velocity; // 0x80
    u8 pad8c[0x5c];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x46];
    i16 type; // 0x142
    u8 pad144[0xc];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xf4];
};

struct GAMEPAD_s {
    u8 pad00[0x8];
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x4];
    u32 left_pressed; // 0x10
    u8 pad14[0x46];

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u8 pad5c[0x4];
};

extern GAMEPAD_s GamePad[64];
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
extern TIMER_s GameTimer;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct StatusPacket64d2c0 {
    u8 pad00[0x20];
    struct StatusAreaData64d2c0 *area; // 0x20
    u8 pad24[0x4];
    u32 *score; // 0x28
    u8 pad2c[0x7c];
    i32 fa8; // 0xa8
    u8 padac[0x4];
    u8 player_active[2]; // 0xb0
    u8 padb2[0xa];

    union { // 0xbc

        struct {
            u32 init : 1;
            u32 f1 : 1;
            u32 true_hero : 1;
            u32 next_in_chapter : 1;
            u32 minikit_gold : 1;
            u32 bonus_winner : 1;
            u32 free_play : 1;
            u32 vehicle : 1;
            u32 bonus : 1;
            u32 super_bonus : 1;
            u32 super_story : 1;
            u32 paused : 1;
            u32 f12 : 1;
        } flags;

        u32 flag_bits;
    };

    u8 status_flags;  // 0xc0
    u8 minikit_count; // 0xc1
    u8 padc2[0x4];
    i8 current; // 0xc6
    u8 padc7[0x2];
    u8 newly_completed; // 0xc9
    u8 padca[0x5e];
    i16 area_id; // 0x128
    u8 pad12a[0x2];
    i8 episode_id; // 0x12c
    u8 pad12d[0xb];
    struct Unk432ff0Stage *stage; // 0x138
    u8 pad13c[0x4];
};

extern StatusPacket64d2c0 g_unk01060d8c;

struct Unk0064cdd0Entry {
    u8 pad00[0xc];
    i32 id; // 0xc
    u8 pad10[0x1c];
};

struct StatusMtx64 {
    f32 m[4][4];
};

struct StatusPiece64 {
    u8 pad00[0xc];
    StatusMtx64 matrix; // 0xc
    u8 pad4c[0x18];
    i8 direction; // 0x64
    u8 pad65[0x2];
    u8 direction_index; // 0x67
};

struct StatusMiniKitCache64 {
    StatusMtx64 matrix;   // 0x0
    StatusPiece64 *piece; // 0x40
    i32 active;           // 0x44
};

struct StatusLighting64 {
    u8 pad00[0xb0];
    NUVEC colour[3];    // 0xb0
    NUVEC direction[3]; // 0xd4
    NUVEC ambient;      // 0xf8
};

extern f32 g_unk00ed1100;
extern f32 g_unk00ed111c;
extern f32 g_unk00ed1120;
extern f32 g_unk00ed1124;
extern f32 g_unk00ed1130;
extern f32 g_unk00ed1144;
extern f32 g_unk00ed1148;
extern f32 g_unk01060c10;
extern i32 g_unk00ad1270;
extern f32 g_unk01060c34;
extern f32 g_unk01060c14;
extern f32 g_unk01060c0c;
extern i32 g_unk01060bfc;
extern i32 g_unk01060c00;
extern StatusLighting64 g_unk01060638;
extern i32 g_unk01060c2c;
extern StatusMiniKitCache64 g_unk01060928[10];
extern Unk0064cdd0Entry *g_unk01060bf8;
extern i32 g_unk01060ef8;
static f32 FUN_008f0370(i32 angle);
static f32 NuCosApprox(i32 angle);
static void FUN_008f0410(f32 *m, i32 a);
static void FUN_008f04e0(f32 *m, i32 a);
static void FUN_008f05b0(f32 *m, i32 a);
extern const char *g_pcStringTable[40];
extern i32 g_pcStringsInit;
void PCInitStrings(void);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 buzz, i32 priority);
struct StatusPacket64;

struct StatusStage64 {
    void (*draw_callback)(StatusStage64 *stage, StatusPacket64 *packet, i32 current);
    u8 pad04[0x8];
    i32 type; // 0xc
    u8 pad10[0x10];
    i32 step;      // 0x20
    f32 step_time; // 0x24
    f32 f28;       // 0x28
};

struct StatusPacket64 {
    u8 pad00[0x10];
    void (*draw_background_callback)(StatusPacket64 *packet); // 0x10
    u8 pad14[0xc];
    void *area; // 0x20
    u8 pad24[0x4c];
    f32 elapsed; // 0x70
    u8 pad74[0x48];
    u32 flags;       // 0xbc
    u8 status_flags; // 0xc0
    u8 padc1;
    u8 minikit_current; // 0xc2
    u8 padc3;
    u8 minikit_count; // 0xc4
    u8 padc5;
    i8 current; // 0xc6
    u8 padc7[0x2];
    u8 newly_completed; // 0xc9
    u8 padca[0x5e];
    i16 area_id; // 0x128
    u8 pad12a[0xe];
    StatusStage64 *stage; // 0x138
    u8 pad13c[0x4];
};

void Unk_UpdateAllRumble();

struct StatusAreaData64d2c0 {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x3c];
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct EDATA_s;
extern EDATA_s *EDataList;
extern f32 CoinTotalScale;
struct LEVELDATA_s;
extern LEVELDATA_s *NewLData;
struct HWND__;
extern HWND__ *g_hwnd;

extern "C" __declspec(dllimport) i32 __stdcall SendMessageA(void *hwnd, u32 msg, u32 wparam, i32 lparam);

struct Obj64e720 {
    u8 pad_pad00[0x28];
    u8 pad00[0xac];
    i16 anim[2]; // 0xac
    u8 flags[2]; // 0xb0
};

extern f32 MissionPlayerIconSize;
extern f32 ICONX;
extern i32 g_unk00ec8374;
extern i32 g_unk00ec8370;

void FUN_00810df0(int, struct IconDrawName *, float, float, float, float, int, float, float, int, struct nuhspecial_s *, int);
typedef void (*FUN_00810df0_fn)(i32 id, struct Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a,
                                f32 alpha_b, i32 draw_icon, NUHSPECIAL *special);

void FUN_008f0ee0(Obj64e720 *o, f32 a, f32 b) {
    for (i32 i = 0; i < 2; i++) {
        f32 x;
        i32 c;
        if (i == 0) {
            x = -ICONX;
            c = g_unk00ec8374;
        } else {
            x = ICONX;
            c = g_unk00ec8370;
        }
        f32 k;
        if (o->flags[i] != 0) {
            k = 1.0f;
        } else {
            k = 0.25f;
        }
        ((FUN_00810df0_fn)FUN_00810df0)(o->anim[i], 0, x, a, 0.0f, MissionPlayerIconSize, c, k * b, k * b, 1, 0);
    }
}

f32 FUN_008f0330(f32 blend);
struct nuhspecial_s;

struct StatusObject64 {
    u8 pad00[0xc];
    u8 exists; // 0xc
    u8 pad0d[0x7];
};

extern NUVEC v000;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
extern i32 g_unk00ed15fc;
extern "C" i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix);

struct StatusPart64 {
    u8 pad00[0x14];
    void *matrix; // 0x14
    u8 pad18[0x4];
    NUVEC *velocity; // 0x1c
    u8 pad20[0xc];
    f32 gravity; // 0x2c
    u8 pad30[0x8];
    void *special; // 0x38
    u8 pad3c[0x4];
    u32 flags; // 0x40
    u8 pad_pad44[0x44];
    u8 pad44[0x68];
    void *lighting; // 0xac
    f32 time_step;  // 0xb0
    u8 padb4[0x28];
};

struct StatusWorldObjects64 {
    u8 pad00[0x138];
    void *debris; // 0x138
    u8 pad13c[0x210];
    StatusObject64 *objects; // 0x34c
};

struct StatusMiniKitRow64 {
    u8 pad00[0x1f84];
    i16 icon;  // 0x1f84
    u16 score; // 0x1f86
};

extern nuvec_s PanelLightingColours[3];
extern NUVEC g_unk00eca74c[3];
extern nuvec_s PanelLightingAmbient;
struct AddPartParams;
extern struct MagicPartIndy g_unk00ed5a10;
extern struct AimMessageIndy g_unk00ecf930;
struct Unk0093e348;
extern Unk0093e348 lb1_var_0093e348[];
extern f32 lb1_var_00acd9c4[];
extern f32 g_unk00ecdaec;
extern f32 g_unk00ecda9c;
extern i32 g_unk0106041c;
extern f32 FRAMETIME;
i32 qrand(void);
struct PART_s;

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *part);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG_s *message);

void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

void FUN_0083c740(f32 intensity);
void FUN_008f15d0(void *message);
void GameMsg_DrawAdjustNewPos_CoinToTotal(struct Unk00636060Msg *msg);
void EndScoreMessage(struct Unk48bf70Msg *message);

void FUN_008f1600(i32 count, i32 id) {
    i32 icon;
    f32 delay = 0.0f;
    NUVEC target = {0.0f, g_unk00d141b4, 1.0f};
    g_unk01060638.colour[0] = PanelLightingColours[0];
    g_unk01060638.direction[0] = g_unk00eca74c[0];
    g_unk01060638.colour[1] = PanelLightingColours[1];
    g_unk01060638.direction[1] = g_unk00eca74c[1];
    g_unk01060638.colour[2] = PanelLightingColours[2];
    g_unk01060638.direction[2] = g_unk00eca74c[2];
    g_unk01060638.ambient = PanelLightingAmbient;
    for (i32 i = 0; i < count; ++i) {
        if (g_unk01060928[i].active == 0 && count <= 10) {
            continue;
        }
        if (i < 10 && count >= 10) {
            NUVEC velocity;
            velocity.x = velocity.z = 0.0f;
            velocity.y = (f32)qrand() * (1.0f / 65535.0f) * 0.25f + 0.25f;
            NuVecRotateZ(&velocity, &velocity, qrand());
            StatusPart64 part = (*(StatusPart64 *)&(*(AddPartParams *)&g_unk00ed5a10));
            part.matrix = &g_unk01060928[i];
            part.velocity = &velocity;
            part.lighting = &g_unk01060638;
            part.special = g_unk01060928[i].piece;
            part.flags = 0x480;
            part.gravity = 0.0f;
            part.time_step = FRAMETIME;
            ((FUN_00a830b0_fn)FUN_00a830b0)((AddPartParams *)&part);
        }
        if (id != -1) {
            icon = qrand() / 0x4000 + ((StatusMiniKitRow64 *)((char *)lb1_var_0093e348 + 0x10))[id].icon;
        }
        if (icon == -1 || ((StatusWorldObjects64 *)WORLD)->objects[icon].exists == 0) {
            continue;
        }
        for (i32 coin = 0; coin < 5; ++coin) {
            NUVEC position = {0.0f, (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f), 1.0f};
            NuVecRotateZ(&position, &position, qrand());
            ADDGAMEMSG message = (*(ADDGAMEMSG *)&g_unk00ecf930);
            message.position = &position;
            message.target_scale = 0.75f;
            message.player = (i8)(qrand() / 0x8000);
            target.x = lb1_var_00acd9c4[message.player];
            message.target_position = &target;
            message.target_scale = g_unk00ecdaec;
            message.icon = icon;
            message.special = (nuhspecial_s *)&((StatusWorldObjects64 *)WORLD)->objects[message.icon];
            message.flags = 0x112d;
            message.duration = g_unk00ecda9c;
            message.b4e = 1;
            message.score = ((StatusMiniKitRow64 *)((char *)lb1_var_0093e348 + 0x10))[id].score;
            message.delay_fn = (void (*)(GAMEMESSAGE_s *))FUN_008f15d0;
            message.delay = delay;
            if (!(delay > 0.0f)) {
                message.delay_fn = 0;
            }
            message.end_fn = (void (*)(GAMEMESSAGE_s *))EndScoreMessage;
            message.update_fn = (void (*)(GAMEMESSAGE_s *))GameMsg_DrawAdjustNewPos_CoinToTotal;
            ((FUN_008dd1d0_fn)FUN_008dd1d0)(&message);
            if (delay == 0.0f) {
                NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 1);
                ((FUN_008eb690_fn)FUN_008eb690)((APIDEBRISSYS_s *)(((StatusWorldObjects64 *)WORLD)->debris), g_unk0106041c,
                                                (nuvec_s *)&position);
            }
            delay = (f64)delay + (f64)0.1f;
        }
    }
    FUN_0083c740(1.0f);
}

extern i32 menu_flash;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1B;
extern char **TTab;

struct Unk0064f480Info {
    u8 pad00[0xc0];
    u32 flags; // 0x7c
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern u32 g_itemMask;
extern u32 *g_unk0105ff28;

struct Unk0064f480Obj {
    u8 pad00[0xd0];
    u32 fa8; // 0xa8
    u8 padac[0x1d];
    u8 count; // 0xf1
    u8 padf2[0x10];
    u8 state[0x28]; // 0x102
    u8 timer[0x28]; // 0x12a
    u8 pad152[0x2];
};

i32 FUN_0064f480(Unk0064f480Obj *o) {
    Unk0064f480Info *info = *(Unk0064f480Info **)((u8 *)WorldInfo_CurrentlyActive() + 0x134);
    if ((info == 0 || (info->flags & 0x4000)) && g_unk0105ff28 != 0 && *g_unk0105ff28 != g_itemMask) {
        o->fa8 = *g_unk0105ff28;
        *g_unk0105ff28 = g_itemMask;
        o->state[o->count] = 5;
        o->timer[o->count] = 0;
        o->count++;
        return 1;
    }
    return 0;
}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

extern "C" void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);

extern i16 *lb1_var_00a95834;
extern f32 MENUDY;
extern f32 MenuTextScale;
extern i32 g_unk00ed15f8;
extern TIMER g_unk00a95ff0;
extern const i32 lb1_var_0085ad44;
extern "C" i32 GAMEDEMO;
extern i32 g_unk00ec7a94;
void NuRndrEndScene(void);
i32 NuRndrBeginScene(i32);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

void DrawStatusScreen(void) {
    if (lb1_var_0085ad44 != 0) {
        return;
    }
    g_unk01060c0c = -1.0f;
    memset(g_unk01060928, 0, sizeof(StatusMiniKitCache64) * 10);
    if (GAMEDEMO != 0) {
        if (GAMEDEMO != 1 || g_unk00ec7a94 == 0 || FadeSys.fade != 0.0f) {
            return;
        }
        char *labels[2];
        labels[0] = TTab[*lb1_var_00a95834];
        if (g_pcStringsInit == 0) {
            PCInitStrings();
        }
        labels[1] = (char *)g_pcStringTable[1];
        f32 y = g_unk00ed1148 - MENUDY * 0.5;
        for (i32 option = 0; option < 2; ++option) {
            i32 red;
            i32 green;
            i32 blue;
            if (option == g_unk01060ef8) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                    green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
            Text3D(labels[option], g_unk00ed1144, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue);
            y += MENUDY;
        }
        return;
    }
    if (FadeSys.fade > 0.0f) {
        return;
    }
    StatusPacket64 &packet = *(StatusPacket64 *)&g_unk01060d8c;
    if (packet.status_flags != 0) {
        NuRndrEndScene();
        NuRndrBeginScene(1);
        if (packet.draw_background_callback != NULL) {
            packet.draw_background_callback(&packet);
        }
        NuRndrEndScene();
        NuRndrBeginScene(1);
        if (g_unk01060c00 != -1 && g_unk01060bfc != -1 && packet.stage->step == g_unk01060c00 && packet.current == g_unk01060bfc) {
            f32 duration;
            if (g_unk01060c00 == 4) {
                if (packet.stage->step_time >= 5.5f) {
                    goto draw_stages;
                }
                duration = 5.5f;
            } else {
                duration = packet.stage->f28;
            }
            u16 rotation = (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25f * 65536.0f);
            u16 tilt = (u16)(FUN_008f0370(rotation * 2) * 1820.0f);
            f32 quarter = duration * 0.25f;
            f32 three_quarters = duration * 0.75f;
            f32 alpha;
            if (packet.stage->step_time < quarter) {
                alpha = FUN_008f0370((i32)(packet.stage->step_time / quarter * 16384.0f));
            } else if (packet.stage->step_time < three_quarters) {
                alpha = 1.0f;
            } else {
                alpha = FUN_008f0370((i32)((1.0f - (packet.stage->step_time - three_quarters) / (duration - three_quarters)) * 16384.0f));
            }
            f32 scale = g_unk00ed1124 * alpha;
            DrawPanel3DObjectNoAlpha(g_unk00ed111c, g_unk00ed1120, 1.0f, scale, scale, scale, tilt, rotation, 0,
                                     (nuhspecial_s *)&((StatusWorldObjects64 *)WORLD)->objects[g_unk00ed15f8], 2);
            Text3DEx((char *)"+1", g_unk00ed111c, g_unk00ed1120 - 0.15f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 0, 255, (u8)(alpha * 128.0f));
        }
    draw_stages:
        for (i32 i = 0; ((StatusStage64 *)g_unk01060bf8)[i].type != -1; i++) {
            StatusStage64 *stage = &((StatusStage64 *)g_unk01060bf8)[i];
            if (stage->draw_callback != NULL) {
                if (stage == packet.stage) {
                    packet.stage->draw_callback(packet.stage, &packet, 1);
                } else {
                    stage->draw_callback(stage, &packet, 0);
                }
            }
        }
        f32 alpha;
        if (packet.stage->type == 0xb) {
            return;
        }
        if (packet.stage->type == 0xc) {
            alpha = 0.0f;
        } else if (packet.stage->type == 0xa) {
            if (packet.stage->step_time < 1.0f) {
                alpha = 1.0f - packet.stage->step_time;
            } else {
                alpha = 0.0f;
            }
        } else if (packet.stage->type == 0x13) {
            if (packet.stage->step == 0) {
                alpha = 1.0f;
            } else if (packet.stage->step_time < 1.0f) {
                alpha = 1.0f - packet.stage->step_time;
            } else {
                f32 fade_start = packet.stage->f28 - 1.0;
                if (packet.stage->step_time >= fade_start) {
                    alpha = (packet.stage->step_time - fade_start) / (packet.stage->f28 - fade_start);
                } else {
                    alpha = 0.0f;
                }
            }
        } else {
            alpha = 1.0f;
        }
        if (g_unk01060c34 > 0.0f) {
            FUN_008f0ee0((Obj64e720 *)&packet, g_unk01060c10, g_unk01060c0c >= 0.0f ? g_unk01060c0c : alpha);
        }
    } else {
        char time[256];
        f32 remaining = g_unk00ed1100 - GameTimer.time_elapsed;
        if (remaining < 0.0f) {
            remaining = 0.0f;
        }
        Text_MakeTime(remaining, 0, 0, 0, time);
        Text3D(time, FUN_008f0370((u16)(NuFmod(GameTimer.time_elapsed, 0.432f) / 0.432f * 65536.0f)) * 0.01f,
               FUN_008f0370((u16)(NuFmod(GameTimer.time_elapsed, 0.5f) * 2.0f * 65536.0f)) * 0.01f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 255, 191, 0);
    }
}

void FUN_00650410(i32 choice);

struct StatusMiniKitSet64 {
    void *scene;           // 0x0
    StatusPiece64 *pieces; // 0x4
    u8 piece_count;        // 0x8
    u8 pad09[0xf];
};

struct StatusWorldMiniKitSets64 {
    u8 pad00[0x1d8];
    StatusMiniKitSet64 minikit[1]; // 0x1d8
    u8 pad1f0[0x27bc];
};

struct Unk47e300Player;

void FUN_008f2200(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale, i32 max_pieces, Unk47e300Player *player, f32 phase, i32 area) {
    StatusPacket64 *packet = (StatusPacket64 *)player;
    if (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].scene == 0 || ((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces == 0) {
        return;
    }
    NUVEC offset = v000;
    NUVEC done;
    done.x = done.y = done.z = scale;
    NUVEC growing;
    growing.x = growing.y = growing.z = collected_scale;
    switch (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[g_unk01060c2c].direction) {
        case 0:
            offset.x += FUN_008f0370((i32)(phase * 32768.0)) * g_unk00ed1130;
            break;
        case 1:
            offset.x -= FUN_008f0370((i32)(phase * 32768.0)) * g_unk00ed1130;
            break;
        case 2:
            offset.y += FUN_008f0370((i32)(phase * 32768.0)) * g_unk00ed1130;
            break;
        case 3:
            offset.y -= FUN_008f0370((i32)(phase * 32768.0)) * g_unk00ed1130;
            break;
        case 4:
            offset.z -= FUN_008f0370((i32)(phase * 32768.0)) * g_unk00ed1130;
            break;
        case 5:
            offset.z += FUN_008f0370((i32)(phase * 32768.0)) * g_unk00ed1130;
            break;
    }
    for (i32 index = 0; index < packet->minikit_count; index++) {
        if (index >= ((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].piece_count || index >= max_pieces) {
            break;
        }
        StatusMtx64 matrix = ((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].matrix;
        if (index >= packet->minikit_current) {
            NuMtxScale((numtx_s *)&matrix, (nuvec_s *)&growing);
            f32 reveal = index == packet->minikit_current ? g_unk01060c14 : 1.0f;
            reveal = NuCosApprox((i32)(reveal * 16384.0 + 49152.0));
            switch (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].direction) {
                case 0:
                    matrix.m[3][0] -=
                        (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 1:
                    matrix.m[3][0] +=
                        (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 2:
                    matrix.m[3][1] -=
                        (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 3:
                    matrix.m[3][1] +=
                        (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 4:
                    matrix.m[3][2] +=
                        (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].direction_index * 0.025f + 0.25) * reveal;
                    break;
                case 5:
                    matrix.m[3][2] -=
                        (((StatusWorldMiniKitSets64 *)WORLD)->minikit[area].pieces[index].direction_index * 0.025f + 0.25) * reveal;
                    break;
            }
        } else {
            NuMtxScale((numtx_s *)&matrix, (nuvec_s *)&done);
        }
        if (index <= g_unk01060c2c) {
            matrix.m[3][0] += offset.x;
            matrix.m[3][1] += offset.y;
            matrix.m[3][2] += offset.z;
        }
        FUN_008f04e0(&matrix.m[0][0], (u16)(NuFmod(GameTimer.time_elapsed, 2.0f) * 0.5 * 65536.0));
        FUN_008f05b0(&matrix.m[0][0], (u16)(FUN_008f0370((u16)(NuFmod(GameTimer.time_elapsed, 2.24f) / 2.24f * 65536.0)) * 2730.0));
        FUN_008f0410(&matrix.m[0][0],
                     (u16)(FUN_008f0370((u16)(NuFmod(GameTimer.time_elapsed, 1.87f) / 1.87f * 65536.0)) * 2730.0 - 5461.0));
        StatusWorldMiniKitSets64 *world = (StatusWorldMiniKitSets64 *)WORLD;
        matrix.m[3][0] += PANEL3DMULX * x;
        matrix.m[3][1] += PANEL3DMULY * y;
        matrix.m[3][2] += z;
        if (index < 10) {
            g_unk01060928[index].matrix = matrix;
            g_unk01060928[index].piece = &world->minikit[area].pieces[index];
            g_unk01060928[index].active = 1;
        }
        if (((StatusWorldObjects64 *)world)->objects[g_unk00ed15fc].exists != 0) {
            DrawPanel3DObjectMtxNoAlpha((nuhspecial_s *)&world->minikit[area].pieces[index], (numtx_s *)&matrix);
        }
    }
}

extern LEVELDATA_s *TITLES_LDATA;
extern u32 g_unk00ec63d8;
extern int g_unk01056b88;
extern u32 g_unk00ec6410;
extern u32 g_unk00ec63c0;
struct Unk432ff0Stage;
extern i32 Text_Language;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void FUN_00650410(i32 a);

struct StatusArea650df0 {
    u8 pad00[0x4];
    u16 id; // 0x4
};

struct StatusStage650df0 {
    u8 pad00[0x4];
    void (*update)(StatusStage650df0 *stage, void *packet, f32 elapsed); // 0x4
    void (*skip)(StatusStage650df0 *stage, void *packet);                // 0x8
};

void UpdateStatusScreen(void) {
    f32 elapsed = FRAMETIME;
    i32 select = 0;
    i32 up = 0;
    i32 down = 0;
    i32 player;
    StatusStage650df0 *stage;
    if (lb1_var_0085ad44 != 0) {
        (*(i32 *)&NewLData) = (i32)TITLES_LDATA;
    }
    CoinTotalScale = SeekLinearF(CoinTotalScale, 1.0f, FRAMETIME * 3.0);
    g_unk01060c00 = -1;
    g_unk01060bfc = -1;
    if (GAMEDEMO != 0) {
        if (g_unk00ec7a94 != 0) {
            switch (GAMEDEMO) {
                case 1:
                    if (FadeSys.fade != 0.0f || (*(i32 *)&NewLData) != 0) {
                        return;
                    }
                    for (player = 0; player < 2; ++player) {
                        if (select != 0 || up != 0 || down != 0) {
                            break;
                        }
                        if (g_unk01060d8c.player_active[player] == 0) {
                            continue;
                        }
                        if ((GamePad[player].buttons_pressed & g_unk00ec6410) != 0) {
                            select = 1;
                        } else if ((GamePad[player].left_pressed & g_unk00ec63d8) != 0 ||
                                   (GamePad[player].buttons_pressed & g_unk00ec63d8) != 0) {
                            up = 1;
                        } else if ((GamePad[player].left_pressed & (*(u32 *)&g_unk01056b88)) != 0 ||
                                   (GamePad[player].buttons_pressed & (*(u32 *)&g_unk01056b88)) != 0) {
                            down = 1;
                        }
                    }
                    if (select != 0) {
                        GameAudio_PlaySfx(0x43, 0, 0, 0);
                        switch (g_unk01060ef8) {
                            case 1:
                                SendMessageA(g_hwnd, 0x10, 0, 0);
                                break;
                        }
                    } else if (up != 0) {
                        if (g_unk01060ef8 > 0) {
                            --g_unk01060ef8;
                            GameAudio_PlaySfx(0x42, 0, 0, 0);
                        }
                    } else if (down != 0) {
                        if (g_unk01060ef8 < 1) {
                            ++g_unk01060ef8;
                            GameAudio_PlaySfx(0x42, 0, 0, 0);
                        }
                    }
                    break;
                case 2:
                    if (GameTimer.time_elapsed >= 8.0f) {
                        SendMessageA(g_hwnd, 0x10, 0, 0);
                    }
                    break;
            }
        } else {
            if (GameTimer.last_time_elapsed < 8.0f && GameTimer.time_elapsed >= 8.0f) {
                music_man.SetFader(0.0f, 1.75f);
            }
            if (GameTimer.time_elapsed >= 10.0f) {
                (*(i32 *)&NewLData) = (i32)TITLES_LDATA;
            }
        }
        return;
    }
    if (g_unk01060d8c.status_flags == 0) {
        if (GameTimer.time_elapsed >= 15.0) {
            FUN_00650410(0);
        }
        if (g_unk01060d8c.status_flags == 0) {
            return;
        }
    }
    if (!(g_unk01060d8c.newly_completed != 0 && (u8)g_unk01060d8c.episode_id == 0 && ((StatusArea650df0 *)(u8 *)EDataList) != NULL &&
          &((StatusArea650df0 *)(u8 *)EDataList)->id != NULL && (u16)g_unk01060d8c.area_id == ((StatusArea650df0 *)(u8 *)EDataList)->id)) {
        u32 button = Text_Language == 0 ? g_unk00ec6410 : g_unk00ec63c0;
        if ((g_unk01060d8c.player_active[0] != 0 && (GamePad[0].buttons_pressed & button) != 0) ||
            (g_unk01060d8c.player_active[1] != 0 && (GamePad[1].buttons_pressed & button) != 0) || (g_unk01060d8c.flag_bits & 2) != 0) {
            if ((g_unk01060d8c.flag_bits & 0x2000) == 0) {
                stage = (StatusStage650df0 *)g_unk01060d8c.stage;
                if (stage != NULL && stage->skip != NULL) {
                    stage->skip(stage, &g_unk01060d8c);
                }
            }
        }
    }
    g_unk00ad1270 = 0;
    stage = (StatusStage650df0 *)g_unk01060d8c.stage;
    if (stage != NULL && stage->update != NULL) {
        if ((g_unk01060d8c.flag_bits & 0x2000) != 0) {
            stage->update(stage, &g_unk01060d8c, 0.0f);
        } else {
            stage->update(stage, &g_unk01060d8c, elapsed);
        }
    }
    if (g_unk00ad1270 != 0) {
        g_unk01060c34 += elapsed;
        if (g_unk01060c34 > 1.0f) {
            g_unk01060c34 = 1.0f;
        }
    } else {
        g_unk01060c34 -= elapsed;
        if (g_unk01060c34 < 0.0f) {
            g_unk01060c34 = 0.0f;
        }
    }
    g_unk01060c10 = FUN_008f0330(g_unk01060c34 != 0.0f ? g_unk01060c34 : 0.0f);
    Unk_UpdateAllRumble();
}
