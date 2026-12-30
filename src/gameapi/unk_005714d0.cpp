// from lb1 batman/unk_004b18d0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

struct PCSettingsView3 {
    void FUN_00631330(void);
};

struct Unk5a08a0Obj;
struct Unk5a0960Flag;
struct cutsys_s;
struct nufpar_s;
struct nupad_s;
struct nusound_filename_info_s;
struct Unk5a08a0Obj;
struct Unk5a0960Flag;
struct cutsys_s;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct FRAME_PAD {
    u8 pad00[0x8];
    // size 0xa4
    i32 device;
    u8 pad0c[0x7c];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad8c[0x18];
} FRAME_PAD;

extern struct TIMER_s g_unk00a95ff0;
extern i32 EPISODECOUNT;
struct GAMEPAD_s;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u32 buttons_held; // 0x4
    u8 pad08[0x4];
    u32 left_held;    // 0xc
    u32 left_pressed; // 0x10
    u8 pad14[0x8];
    u32 right_pressed; // 0x1c
    u8 pad20[0x4];
    u8 input_ready; // 0x24
    u8 pad25[0x35];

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
struct menu_s;

typedef struct menu_s {
    // size 0xe0
    f32 menu_time;
    f32 time_04; // 0x4
    u8 pad08[0x6];
    i16 first_row; // 0xe
    u8 pad10[0x4];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item;        // 0x34
    i32 selected_item_column; // 0x38
    u8 pad3c[0x4];
    u32 buttons_held; // 0x40
    u8 pad44[0x18];
    i32 left_pressed;    // 0x5c
    i32 right_pressed;   // 0x60
    i32 confirm_pressed; // 0x64
    i32 cancel_pressed;  // 0x68
    u8 pad6c[0x8];
    i32 left_held; // 0x74
    u8 pad78[0x20];
    f32 draw_y; // 0x98
    u8 pad9c[0x8];
    f32 centre_offset; // 0xa4
    u8 pada8[0x38];
} MENU;

typedef struct PLAYERPROGRESS_s {
    u8 pad00[0x6];
    u8 active; // 0x6
    u8 pad07[0xd];
} PLAYERPROGRESS;

extern PLAYERPROGRESS PlayerProgress[8];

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

struct D3DCOREVIEWPORT_s {
    // size 0x18
    u32 x, y;
    u8 pad08[0x10];
};

struct D3DCOREMODE_s {
    u8 pad00[0x10];
};

struct CD3DCoreGrab { // size 0x754
    u32 f0;
    u32 d3d;      // 0x004
    void *device; // 0x008
    i32 adapter;  // 0x00c

    struct { // D3DCAPS9
        u32 unknown_00[15];
        u32 texture_caps;        // 0x04c
        u32 texture_filter_caps; // 0x050
        u32 unknown_44[10];
        u32 max_anisotropy; // 0x07c
        u32 unknown_70[6];
        u32 stencil_caps; // 0x098
        u32 unknown_8c[3];
        u32 max_simultaneous_textures; // 0x0a8
        u32 unknown_9c[37];
    } caps; // 0x010

    struct {                    // D3DPRESENT_PARAMETERS
        u32 back_buffer_width;  // 0x140
        u32 back_buffer_height; // 0x144
        i32 back_buffer_format; // 0x148
        u32 unknown_0c[5];
        i32 windowed; // 0x160
        u32 unknown_24[5];
    } parameters; // 0x140

    D3DCOREVIEWPORT_s viewport; // 0x178
    u8 pad190[0x1a8 - 0x190];
    u32 f1a8;

    struct { // D3DADAPTER_IDENTIFIER9
        char driver[0x200];
        char description[0x200];
        char device_name[0x20];
        u32 driver_version[2];
        i32 vendor_id; // 0x5d4
        i32 device_id; // 0x5d8
        u32 unknown_430[7];
    } identifier; // 0x1ac

    u32 device_type;    // 0x5f8
    u32 creation_flags; // 0x5fc
    u8 f600;
    u32 present_result;         // 0x604
    D3DCOREMODE_s desktop_mode; // 0x608
    u32 mode_count;             // 0x618
    void *modes;                // 0x61c
    i32 current_mode;           // 0x620
    u32 aspect_mode;            // 0x624
    f32 aspect;                 // 0x628
    i32 aspect_mode2;           // 0x62c
    f32 aspect2;                // 0x630
    u8 f634;
    i32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    i32 quality[5];        // 0x640
    u8 pad654[4];
    u32 f658;
    u32 f65c;
    u32 f660;
    u8 requested_windowed;      // 0x664
    i32 next_mode;              // 0x668
    u8 next_vsync;              // 0x66c
    i32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 pad676[0x68c - 0x676];
    u32 buffers[12];        // 0x68c
    u32 grid_rows;          // 0x6bc
    u32 grid_columns;       // 0x6c0
    u32 counts[10];         // 0x6c4
    u32 textures[4];        // 0x6ec
    u32 target_surfaces[4]; // 0x6fc
    i32 target_kinds[4];    // 0x70c
    u16 target_count;       // 0x71c
    u32 surfaces[4];        // 0x720
    u32 target_cache[4];    // 0x730
    i32 f740;               // 0x740
    i32 f744;
    i32 f748;
    i32 f74c;
    u8 f750;
    char f751;

    CD3DCoreGrab();
    // noinline: the atexit stub jumps to 0x52d440.
    __declspec(noinline) ~CD3DCoreGrab();
};

extern CD3DCoreGrab g_unk0103eb98;
float NuFmod(float a, float b);

static f32 FUN_00571190(i32 angle) {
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
struct WORLDINFO_s;

typedef struct LEVELDATA_s {
    u8 pad00[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x2];
    i16 index; // 0x62
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATA;

struct OPTIONSSAVE_s {
    u8 pad00[0x4];
    u8 sfx_volume;    // 0x4
    u8 music_volume;  // 0x5
    u8 master_volume; // 0x6
    u8 music_enabled; // 0x7
    u8 pad08[0xc];
    u8 widescreen; // 0x14
    u8 brightness; // 0x15
    u8 pad16[0x2];
};

struct PCSettingsManager {
    u8 pad00[0x430];
    i32 widescreen; // 0x430
    u8 pad434[0xc];
    i32 sfxvolume;      // 0x440
    i32 music_volume;   // 0x444
    i32 master_volume;  // 0x448
    bool music_enabled; // 0x44c
    PCSettingsManager();

    void FUN_00524330() {
        ((PCSettingsView3 *)this)->FUN_00631330();
    }

    u8 pad44d[0x37];
};

extern PCSettingsManager g_PCSettings;

struct Save4_00434120 {
    // size 0x10
    i32 a;
    u8 pad04;
    u8 music_volume;  // 0x5
    u8 master_volume; // 0x6
    u8 music_enabled; // 0x7
    i32 c;            // 0x8
    u8 widescreen;    // 0xc
    u8 pad0d[0x3];
};

extern Save4_00434120 TempOptions;
extern u32 g_unk00ec63c0;
extern u32 g_unk00ec63c4;
extern u32 g_unk00ec63c8;
extern u32 g_unk00ec63cc;
void FUN_005714d0(MENU *menu);
void FUN_00571dc0(MENU *menu);
void FUN_005721e0(MENU *menu);
extern f32 g_unk00e08828;
extern f32 g_unk00e08840;
extern i32 g_unk00e08844;
extern f32 g_unk00e08848;
extern f32 g_unk00e0884c;
extern i32 g_unk00f10538;
extern f32 g_unk00f10540;
extern f32 g_unk00f1053c;
extern i32 g_unk00f106cc;
extern i32 g_unk00f106d0;
extern i32 startnewgame_initiated;
extern i32 startnewgame;
extern i32 g_unk00f106dc;
extern f32 g_unk00f106e0;
extern f32 g_unk00f106e4;
static f32 FUN_00571190(i32 angle);
extern i32 MenuLoadOccurred;
i32 GetMenuID();
extern TIMER g_unk00a95ff0;
extern i32 MenuA;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

void PCInitStrings(void);
extern i32 g_pcStringsInit;
extern const char *g_pcStringTable[40];
extern char **TTab;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern "C" int memcmp(const void *a, const void *b, unsigned int n);
void legoSetMusicVolume(float v);
f32 GameGetMusicVolume(OPTIONSSAVE_s *options);

#define OPTIONSMUSICVOLUME004B2250(options)                                                                                                \
    ((options)->music_enabled == 0 ? 0.0f : GameGetMusicVolume((OPTIONSSAVE_s *)((char *)&TempOptions)))

struct CD3DCoreGrab;
extern "C" f32 GameSetSoundVolume(OPTIONSSAVE_s *options);
extern "C" f32 GameSetMusicVolume(OPTIONSSAVE_s *options);
i32 GameAudio_GetSfxId(i32 sfx);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void BackupMenu(void);
extern i32 pause_i_pad;
extern WORLDINFO_s *WORLD;
extern LEVELDATA_s *TITLES_LDATA;
extern f32 FRAMETIME;
extern i32 MenuSFX;
extern i32 g_unk00fd78f4;

#define WIDESCREEN004B2300 (g_PCSettings.widescreen == 3 ? g_unk0103eb98.aspect_mode2 : g_PCSettings.widescreen)

void FUN_005714d0(MENU *menu) {
    OPTIONSSAVE_s *options = (OPTIONSSAVE_s *)((char *)&TempOptions);

    GameSetSoundVolume(options);
    if (*(i32 *)(((char *)WORLD) + 0x130) == (i32)TITLES_LDATA) {
        f64 volume = OPTIONSMUSICVOLUME004B2250(options);
        legoSetMusicVolume(volume);
    } else {
        GameSetMusicVolume(options);
    }

    g_unk00e08840 -= FRAMETIME;
    if (g_unk00e08840 <= 0.0f) {
        g_unk00e08840 += 1.5;
        g_unk00f106cc++;
        if (g_unk00f106cc == 1) {
            g_unk00f106cc = 0;
        }
    }

    if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = GameAudio_GetSfxId(0x46);
    } else if (menu->selected_item == 0) {
        menu->selected_item_column = options->master_volume;
        if (menu->left_pressed != 0 && options->master_volume > 0) {
            --options->master_volume;
        } else if (menu->right_pressed != 0 && options->master_volume < 10) {
            ++options->master_volume;
        }
    } else if (menu->selected_item == 1) {
        if (menu->confirm_pressed != 0) {
            options->music_enabled = options->music_enabled == 0;
            MenuSFX = GameAudio_GetSfxId(0x45);
        }
    } else if (menu->selected_item == 2) {
        if (menu->confirm_pressed != 0) {
            NewMenuBatte(0x26, 0, -1);
        }
    } else if (menu->selected_item == 3 && menu->confirm_pressed != 0) {
        NewMenuBatte(0x402, 0, -1);
    } else if (menu->selected_item == 4 && menu->confirm_pressed != 0) {
        NewMenuBatte(0x403, 0, -1);
    } else if (menu->selected_item == 5 && menu->confirm_pressed != 0) {
        i32 different = memcmp(options, (char *)Game_ + 4, sizeof(OPTIONSSAVE_s));
        i32 sound = GameAudio_GetSfxId(different == 0 ? 0x46 : 0x45);
        *(OPTIONSSAVE_s *)((char *)Game_ + 4) = *options;
        g_unk00fd78f4 = ((u8 *)options)[pause_i_pad] == 0;
        g_PCSettings.sfxvolume = options->sfx_volume;
        g_PCSettings.music_volume = options->music_volume;
        g_PCSettings.master_volume = options->master_volume;
        g_PCSettings.music_enabled = options->music_enabled != 0;
        g_PCSettings.FUN_00524330();
        BackupMenu();
        MenuSFX = sound;
    }

    ((char *)Game_)[0x10] = WIDESCREEN004B2300 != 0;
    ((char *)&TempOptions)[0xc] = WIDESCREEN004B2300 != 0;
}

struct Unk004b2a10CutObj {
    u8 pad00[0x88];
    u8 flags; // 0x88
    u8 pad89[0x7];
    f32 speed; // 0x90
    u8 pad94[0x8];
    f32 rate; // 0x9c
};

struct CUTINFO_s {
    u8 pad00[0x4];
    Unk004b2a10CutObj *object; // 0x4
    u8 pad08[0x58];
    f32 speed; // 0x60
    f32 time;  // 0x64
    u8 pad68[0x4];
    f32 frames; // 0x6c
};

struct TIMER_s;
struct OPTIONSSAVE_s;
CUTINFO_s *CutScene_Find(cutsys_s *system, char *name);
void ResetTimer(TIMER_s *timer, f32 reset_time);
extern "C" void MusicClearAll(void);
void FUN_00988740(void);
void FinishLoop(i32 frames);
void FUN_00786280(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);

i32 FUN_0080b980(const char *name, void *buffer, void **end, f32 frameTime, i32 (*callback)(void), f32 volume, i32 flag);

struct Unk004b2a10Trailer {
    char *name; // 0x0
    u8 pad04[0x4];
};

struct Trailer004b01d0;
extern Trailer004b01d0 lb1_var_00936e80[];
extern variptr_u characterbuffer_ptr;
extern variptr_u characterbuffer_end;
extern f32 g_unk010585c4;
extern i32 lb1_var_00a28b4c;
extern i32 NOMUSIC;

static i32 FUN_00571900(MENU *menu) {
    f32 music_volume;
    if (((char *)Game_)[0xb] == 0) {
        music_volume = 0.0f;
    } else {
        music_volume = GameGetMusicVolume((OPTIONSSAVE_s *)((char *)&TempOptions));
    }
    if (g_unk00f10538 != 0) {
        if (g_unk00f10538 == 1) {
            if (g_unk00f10540 > 0.0f) {
                g_unk00f10540 -= FRAMETIME;
            } else {
                g_unk00f1053c += FRAMETIME * 2.0f;
                if (g_unk00f1053c > 1.0f) {
                    g_unk00f1053c = 1.0f;
                    g_unk00f10538 = 0;
                }
            }
        } else if (g_unk00f10540 > 0.0f) {
            music_volume = 0.0f;
            g_unk00f10540 -= FRAMETIME;
            if (g_unk00f10540 <= 0.0f) {
                if (lb1_var_00a28b4c == 0) {
                    music_man.StopAll(0);
                    MusicClearAll();
                    FUN_00988740();
                }
                FUN_0080b980((const char *)(((Unk004b2a10Trailer *)lb1_var_00936e80)[g_unk00f106dc].name), &characterbuffer_ptr,
                             (void **)&characterbuffer_end, g_unk010585c4, 0, (f32)(u8)((char *)Game_)[0x10] / 10.0f,
                             (u8)((char *)Game_)[0x10]);
                FinishLoop(2);
                g_unk00f106dc = 0;
                ResetTimer(&GameTimer, 0.0f);
                CUTINFO_s *cut = CutScene_Find(*(cutsys_s **)(((char *)WORLD) + 0x2af0), "titles");
                if (cut != 0 && cut->object != 0 && (cut->object->flags & 2) != 0) {
                    cut->object->speed = 1.0f;
                    cut->speed = cut->object->speed;
                    cut->time = 0.0f;
                    cut->object->rate = cut->frames * g_unk010585c4;
                }
                menu->menu_time = 0.0f;
                menu->time_04 = 0.0f;
                if (GetMenuID() == 1) {
                    BackupMenu();
                }
                g_unk00f1053c = 0.0f;
                g_unk00f10538 = 1;
                g_unk00f10540 = 0.5f;
                if (lb1_var_00a28b4c == 0 && NOMUSIC == 0) {
                    music_man.StopAll(0);
                    FUN_00786280(*(Unk5a08a0Obj **)(((char *)WORLD) + 0x130), 0, (Unk5a0960Flag *)((char *)Game_ + 4), 0);
                }
            }
        } else if (g_unk00f10538 == 2) {
            g_unk00f1053c -= FRAMETIME * 2.0f;
            if (g_unk00f1053c <= 0.0f) {
                g_unk00f1053c = 0.0f;
                g_unk00f10540 = 0.1f;
            }
            music_volume *= g_unk00f1053c;
        }
        legoSetMusicVolume(music_volume);
        return 1;
    }
    legoSetMusicVolume(music_volume);
    return 0;
}

struct Unk004b2d90Opts {
    u8 pad00[0xc];
    u8 flag; // 0xc
};

extern "C" OPTIONSSAVE_s *Game_OptionsSave;
struct GIZMOBLOWUP_s;
extern GIZMOBLOWUP_s *g_unk00f0f434[9];
extern f32 g_unk00f0ece0;
extern i16 lb1_var_009cd85c;

static void FUN_00571c70(void) {
    f32 v[3]; // v[2] pulse, v[0] and v[1] the two screen offsets
    v[2] = FUN_00571190((i32)(NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.25f) * 4.0 * 65536.0)) * 0.25 + 0.75;
    v[0] = ((Unk004b2d90Opts *)Game_OptionsSave != 0 && ((Unk004b2d90Opts *)Game_OptionsSave)->flag != 0) ? g_unk00f106e4 : g_unk00f106e0;
    v[1] = ((Unk004b2d90Opts *)Game_OptionsSave != 0 && ((Unk004b2d90Opts *)Game_OptionsSave)->flag != 0) ? g_unk00e0884c : g_unk00e08848;
    SmartTextEx(TTab[lb1_var_009cd85c], v[1], v[0], 1.0f, 0.6f, 0.6f, 0.6f, 0, 0xff, 0xff, 0xff, 1.0f, 1, 0, 0,
                (i32)(g_unk00f1053c * 128.0 * v[2] * (*(f32 *)&g_unk00f0f434[8]) * g_unk00f0ece0));
}

extern LEVELDATA *NewLData;
extern LEVELDATA *g_unk0105b580;
extern i32 UsePlayerList;
struct SUPERCOUNTER;
extern SUPERCOUNTER *lb1_var_00ab096c;
extern "C" u32 GAMEPAD_START;
extern u32 GAMEPAD_TOGGLELEFT;
extern u32 g_unk00ec63d4;
extern unsigned int *g_unk01056bb0;
extern u32 g_unk00ec63d8;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_DLEFT;
extern i32 lb1_var_00960310;
extern "C" i32 GAMEDEMO;
void SuperCounters_SetFromSave(char *obj, u16 *mask, i32 n);
void FUN_007a8380();
void FUN_0047f270(i32);
void FUN_0080ec50();
void NuVideoSetBrightness(float value);
void NuPadSetStatus(int slot, int state);

void FUN_00571dc0(MENU *menu) {
    if (MenuLoadOccurred != 0) {
        MenuLoadOccurred = 0;
        (*(i32 *)&NewLData) = (i32)g_unk0105b580;
        UsePlayerList = 2;
        GameSetSoundVolume((OPTIONSSAVE_s *)((char *)Game_ + 4));
        f32 volume = OPTIONSMUSICVOLUME004B2250((OPTIONSSAVE_s *)((char *)Game_ + 4));
        legoSetMusicVolume(volume);
        FUN_007a8380();
        g_unk00f1053c = 0.0f;
        if ((u8)((char *)Game_)[0x11] > 20) {
            ((char *)Game_)[0x11] = 10;
        }
        f32 brightness = (f32)((u8)((char *)Game_)[0x11] / 10.0);
        NuVideoSetBrightness(((f32)((u8)((char *)Game_)[0x11] / 10.0)));
        SuperCounters_SetFromSave((char *)lb1_var_00ab096c, (u16 *)((char *)Game_ + 0x7e10), 1);
        return;
    }
    if (FUN_00571900(menu)) {
        return;
    }
    if (menu->time_04 >= 30.0) {
        g_unk00f10538 = 2;
        return;
    }
    if (GameTimer.time_elapsed < 4.0f) {
        return;
    }

    for (i32 player = 0; player < 2; ++player) {
        if ((GamePad[player].buttons_held & GAMEPAD_START) != 0) {
            NuPadSetStatus(GamePad[player].bound_pad->device, 1);
        }
        if (GamePad[player].input_ready == 0 || (GamePad[player].bound_pad->flags & 4) == 0) {
            PlayerProgress[player].active = 0;
        } else if ((GamePad[player].buttons_held &
                    ((*(u32 *)&g_unk01056bb0) | g_unk00ec63d8 | GAMEPAD_DDOWN | GAMEPAD_DLEFT | GAMEPAD_START | g_unk00ec63c0 |
                     g_unk00ec63c4 | g_unk00ec63c8 | g_unk00ec63cc | GAMEPAD_TOGGLELEFT | g_unk00ec63d4)) != 0 ||
                   (GamePad[player].left_held & ((*(u32 *)&g_unk01056bb0) | g_unk00ec63d8 | GAMEPAD_DDOWN | GAMEPAD_DLEFT)) != 0) {
            PlayerProgress[player].active = 1;
        }
    }
    startnewgame = 0;
    if (startnewgame_initiated != 0) {
        startnewgame = 1;
        startnewgame_initiated = 0;
    }
    if (menu->confirm_pressed != 0 && startnewgame == 0) {
        MenuSFX = GameAudio_GetSfxId(0x45);
        i32 index = 1;
        if (menu->selected_item == 0) {
            if (GAMEDEMO == 0) {
                NewMenuBatte(0x3ff, -1, -1);
                startnewgame_initiated = 1;
            } else {
                startnewgame = 1;
            }
        } else {
            if (GAMEDEMO == 0) {
                if (menu->selected_item == index++) {
                    NewMenuBatte(0x3f4, -1, -1);
                    goto done;
                }
                if (g_unk00e08844 != -1) {
                    if (menu->selected_item == index++) {
                        g_unk00f106dc = g_unk00e08844;
                        g_unk00f10538 = 2;
                        goto done;
                    }
                }
            }
            if (menu->selected_item == index) {
                NewMenuBatte(4, -1, -1);
            } else if (menu->selected_item == ++index) {
                if (GAMEDEMO != 0 && lb1_var_00960310 != 0) {
                    GAMEDEMO = 2;
                } else {
                    NewMenuBatte(0x406, -1, -1);
                }
            }
        }
    }
done:
    if (startnewgame != 0) {
        startnewgame = 0;
        FUN_0047f270(0);
        FUN_0080ec50();
        UsePlayerList = 2;
    }
}

struct Unk00ad11c0 {
    u8 pad00[0xc];
    i16 area; // 0xc
    u8 pad0e[0xa2];
};

struct EDATA_s;
extern EDATA_s *EDataList;

struct Unk00aca554Area {
    u8 pad00[0x78];
    i16 name; // 0x78
    u8 pad7a[0x7ae];
};

struct AREADATA_s;
extern AREADATA_s *ADataList;
extern "C" i16 lb1_var_009cd858;
extern "C" i16 lb1_var_009cd938;
extern "C" i16 lb1_var_009cda98;
extern "C" i16 lb1_var_009cd884;
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

void FUN_005721e0(MENU *menu) {
    i32 menu_alpha = (i32)((f32)MenuA * g_unk00f1053c);
    if (MenuLoadOccurred != 0 || g_unk00f106d0 != 0) {
        return;
    }
    f32 title_alpha;
    if (GameTimer.time_elapsed < 3.5) {
        title_alpha = 0.0f;
    } else if (GameTimer.time_elapsed < 4.0f) {
        title_alpha = FUN_00571190((i32)((GameTimer.time_elapsed - 3.5) * 16384.0 * 2.0));
    } else {
        title_alpha = 1.0f;
    }
    menu->draw_y = g_unk00e08828 - menu->centre_offset;
    i32 alpha = (i32)((f32)menu_alpha * title_alpha);
    _DrawMenuEntryEx(menu,
                     TTab[GAMEDEMO != 0 && EPISODECOUNT > 0 ? (i32)((Unk00aca554Area *)ADataList)[((Unk00ad11c0 *)EDataList)->area].name
                                                            : (i32)lb1_var_009cd858],
                     alpha);
    if (GAMEDEMO == 0) {
        _DrawMenuEntryEx(menu, TTab[lb1_var_009cd938], alpha);
    }
    if (GAMEDEMO == 0 && g_unk00e08844 != -1) {
        _DrawMenuEntryEx(menu, TTab[lb1_var_009cda98], alpha);
    }
    _DrawMenuEntryEx(menu, TTab[lb1_var_009cd884], alpha);
    if (g_pcStringsInit == 0) {
        PCInitStrings();
    }
    _DrawMenuEntryEx(menu, (char *)g_pcStringTable[1], alpha);
    if (GAMEDEMO != 0) {
        FUN_00571c70();
    }
}

extern i32 MenuA;
struct LEVELDATA_s;
