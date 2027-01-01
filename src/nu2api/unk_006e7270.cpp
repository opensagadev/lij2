// from lij1 nu2api/nusound_music.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
struct nusound_filename_info_s;
union variptr_u;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

struct nufpcomjmpctx_s;

typedef struct nufpar_s {
    u8 pad00[0x50c];
    char *line_buffer_ptr; // 0x50c
    u8 pad510[0x474];
} NUFPAR;

typedef struct nufpcomjmpctx_s {
    u8 pad00[0x8];
} NUFPCOMJMPCTX;

NUFPAR *NuFParCreate(char *file_name);

void NuFileClose(int);
typedef void (*NuFileClose_fn)(NUFPAR *parser);

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
extern "C" i32 lij1_fn_NuFParPushComCTX(NUFPAR *parser, NUFPCOMJMPCTX *commands);
i32 NuFParInterpretWordCTX(NUFPAR *parser, void *context);
typedef void (*NUFPCOMFN)(struct nufpar_s *parser);
extern "C" NUFPCOMFN NuFParSetInterpreterErrorHandler(NUFPCOMFN handler);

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

struct nufpar_s;

struct ParserView_52d530 {
    u8 pad00[0x90c];
    char *line_buffer_ptr; // 0x90c
    u8 pad910[0x10];
};

void NuMusic::InitData(const char *file, VARIPTR *cursor, VARIPTR end) {
    VARIPTR original = *cursor;
    string_pool_start = string_pool_end = (char *)cursor->void_ptr;
    cursor->addr += 0x10000;
    albums = (Album *)((cursor->addr + 3) & ~3u);
    cursor->addr = (cursor->addr + 3) & ~3u;
    cursor->addr += 0x4800;
    extra_tracks = (Track *)((cursor->addr + 3) & ~3u);
    cursor->addr = (cursor->addr + 3) & ~3u;
    cursor->addr += 0x1e000;
    indexes = (f32 *)((cursor->addr + 3) & ~3u);
    cursor->addr = (cursor->addr + 3) & ~3u;
    cursor->addr += 0x2000;
    index_count = extra_track_count = album_count = 0;
    NuFParSetInterpreterErrorHandler(NULL);
    NUFPAR *parser = NuFParCreate((char *)file);
    if (parser != NULL) {
        lij1_fn_NuFParPushComCTX(parser, top_jmp_tab);
        NuFParGetLine(parser);
        while (*((ParserView_52d530 *)parser)->line_buffer_ptr != 0) {
            NuFParGetWord(parser);
            NuFParInterpretWordCTX(parser, this);
            NuFParGetLine(parser);
        }
        ((NuFileClose_fn)NuFileClose)(parser);
    }
    NuFParSetInterpreterErrorHandler(NULL);
    if (album_count == 0 || extra_track_count == 0) {
        *cursor = original;
        albums = NULL;
        album_count = 0;
        extra_tracks = NULL;
        extra_track_count = 0;
        return;
    }
    Album *new_albums = (Album *)(((u32)string_pool_end + 3) & ~3u);
    if (new_albums != albums) {
        memcpy(new_albums, albums, album_count * sizeof(Album));
        albums = new_albums;
    }
    Track *old_tracks = extra_tracks;
    Track *new_tracks = (Track *)(((u32)(albums + album_count) + 3) & ~3u);
    if (new_tracks != old_tracks) {
        if (extra_track_count != 0) {
            memcpy(new_tracks, old_tracks, extra_track_count * sizeof(Track));
        }
        i32 delta = (char *)new_tracks - (char *)old_tracks;
        extra_tracks = new_tracks;
        for (i32 i = 0; i < album_count; ++i) {
            if (albums[i].tracks_source != NULL) {
                albums[i].tracks_source = (Track *)((char *)albums[i].tracks_source + delta);
            }
        }
    }
    f32 *old_indexes = indexes;
    f32 *new_indexes = (f32 *)(((u32)(extra_tracks + extra_track_count) + 3) & ~3u);
    if (new_indexes != old_indexes) {
        if (index_count != 0) {
            memcpy(new_indexes, old_indexes, index_count * sizeof(f32));
        }
        i32 delta = (char *)new_indexes - (char *)old_indexes;
        indexes = new_indexes;
        for (i32 i = 0; i < extra_track_count; ++i) {
            if (extra_tracks[i].entry_times != NULL) {
                extra_tracks[i].entry_times = (f32 *)((char *)extra_tracks[i].entry_times + delta);
            }
        }
    }
    cursor->void_ptr = indexes + index_count;
    for (i32 i = 0; i < album_count; ++i) {
        albums[i].Initialise();
    }
    BuildSoundTable(cursor, end);
}
