// from saga-pc legogame/gamehint.cpp

#include "../nu2api/nucore/common.h"
#include <new>
extern "C" f32 ICONX;
extern "C" f32 SmartTextLongestWidth;

typedef struct TIMER_s {
    // size 0x10
    f32 time_elapsed;
    u8 pad04[0x4];
    f32 time_elapsed_mod_seconds; // 0x8
    u8 pad0c[0x4];
} TIMER;

extern TIMER g_unk00a95ff0;
struct WORLDINFO_s;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct level_data_s;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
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

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

typedef struct HINT {
    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    u8 pad0c[0x10];
} HINT;

typedef struct HINTSYS {
    u8 pad00[0xd];
    u8 state; // 0xd
    u8 pad0e[0xe];
    f32 alpha; // 0x1c
} HINTSYS;

extern HINTSYS g_unk0105867c;
struct NUVEC4;
extern TIMER GameTimer;
extern "C" char **TTab;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct LEVEL_OBJECT_RUNTIME;

typedef struct WORLDINFO_s {
    u8 pad00[0x128];
    struct level_data_s *current_level; // 0x128
    u8 pad12c[0x2994];
    struct LEVEL_OBJECT_RUNTIME *level_objects; // 0x2ac0
    u8 pad2ac4[0x26e8];
} WORLDINFO;

extern WORLDINFO *WORLD;

enum FADETYPE_VALUE {
    FADE_TYPE_NONE = -1,
    FADE_TYPE_SCREEN = 0,
    FADE_TYPE_WIPE = 1,
    FADE_TYPE_STILL_WIPE = 2,
    FADE_TYPE_STILL = 3,
};

struct FADEINFO_s;

struct FADETYPE {        // size 0x4
    FADETYPE_VALUE type; // 0x0
};

class FadeBase {
  public:
    FADEINFO_s *info;

    FadeBase() : info(NULL) {
    }

    virtual ~FadeBase() {
    }

    virtual void Init(FADEINFO_s *info) = 0;
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual FADETYPE_VALUE GetFadeType() const = 0;
};

struct FADEINFO_s {
    u8 pad00[0x4];
    f32 fade; // 0x4
    u8 pad08[0x8];
    i32 stage; // 0x10
    u8 pad14[0x10];
    FADETYPE_VALUE pending_type; // 0x24
    i32 fade_started;            // 0x28
};

struct FadeSystem : public FADEINFO_s { // size 0x2c
  public:
    FadeSystem();
    ~FadeSystem();

    void SetFadeStarted(i32 started) {
        fade_started = started;
    }

    i32 GetFadeStarted() {
        return fade_started;
    }

    f32 GetFade() {
        return fade;
    }

    void SetFade(f32 value) {
        fade = value;
    }

    FADEINFO_s *GetInfo() {
        return this;
    }

    FADETYPE_VALUE GetPendingType() {
        return pending_type;
    }

    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 SetFade(FADETYPE const &type, u32 frames);
    i32 AddFade(FadeBase *fade);
};

#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;
extern "C" void DrawHint_LSW(HINT *, i32);
f32 CurrentHintAlpha(void);
#define TEXT_ALIGN_LEFT 0x2
extern "C" void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

typedef struct LEVEL_OBJECT_RUNTIME {
    // size 0x10
    nuhspecial_s special;
    u8 pad0c[0x2];
    u8 active; // 0xe
    u8 pad0f;
} LEVEL_OBJECT_RUNTIME;

enum LEVEL_FLAGS {
    LEVEL_CONFIG_LOADED = 0x1,                   /* set once the level's config file has been read */
    LEVEL_GAMEPLAY = 0x2,                        /* a playable level: AI and gizmos load (status_level clears it) */
    LEVEL_TERRAIN = 0x8,                         /* the level has terrain (status_level clears it) */
    LEVEL_FLAT_TERRAIN = 0x10,                   /* flat_terrain */
    LEVEL_INTRO = 0x20,                          /* intro_level */
    LEVEL_MIDTRO = 0x40,                         /* midtro_level, cutscene_level */
    LEVEL_OUTRO = 0x80,                          /* outro_level */
    LEVEL_FIX_STROBING_ANIMS = 0x100,            /* fix_strobing_anims */
    LEVEL_TEST = 0x200,                          /* test_level */
    LEVEL_STATUS = 0x400,                        /* status_level */
    LEVEL_DOUBLE_SCORE = 0x800,                  /* double_score */
    LEVEL_METAL = 0x1000,                        /* metal */
    LEVEL_SHOW_COIN_TOTAL = 0x2000,              /* story levels of an episode: Super Story draws the coin total */
    LEVEL_CAMERA_RAIN = 0x4000,                  /* camera_rain */
    LEVEL_TERRAIN_RAIN = 0x8000,                 /* terrain_rain */
    LEVEL_NEWGAME = 0x10000,                     /* newgame_level */
    LEVEL_LOADGAME = 0x20000,                    /* loadgame_level */
    LEVEL_IN_SPACE = 0x40000,                    /* in_space */
    LEVEL_PICKUPS_TO_PANEL = 0x80000,            /* pickups_to_panel */
    LEVEL_FORGET_TAKEOVERS = 0x100000,           /* forget_takeovers */
    LEVEL_NARROW_SOCKS = 0x200000,               /* narrow_socks */
    LEVEL_OVERRIDE_NO_PICKUP_GRAVITY = 0x400000, /* override_nopickupgravity */
    LEVEL_HIDE_ICONS = 0x800000                  /* hidden_icons off */
};

typedef struct level_data_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xc8];
} LEVELDATA;

extern FadeSystem FadeSys;
f32 NuFmod(f32 a, f32 b);
extern "C" f32 NuTrigTable[32768];
#define NU_SIN_LUT(ang) NuTrigTable[(i32)(ang) >> 1 & 0x7fff]
void FUN_00790c80(char *, char *);
f32 CurrentHintAlpha(void);
extern const u8 HintRGB[5][3];

void DrawHint_LSW(HINT *hint, i32 max_lines) {
    f32 alpha;
    NUVEC position;
    f32 icon_x;
    f32 pulse;
    f32 base;
    f32 wave_x;
    i32 alignment;
    i32 colour_index;
    i32 red;
    i32 green;
    i32 blue;
    char expanded[1024];
    if (hint == NULL || FadeSys.fade != 0.0f) {
        return;
    }
    alpha = CurrentHintAlpha();
    if (!(alpha > 0.0f)) {
        return;
    }
    position.y = (WORLD->current_level->flags & LEVEL_STATUS) != 0 ? 0.0f : -0.7f;
    if ((hint->flags & 4) != 0) {
        alignment = 0;
        position.x = 0.0f;
    } else {
        alignment = TEXT_ALIGN_LEFT;
        position.x = (f32)((f64)(-ICONX) + (f64)0.09f);
    }
    icon_x = -ICONX;
    if (TTab[hint->id] != NULL) {
        FUN_00790c80(TTab[hint->id], expanded);
        pulse = NU_SIN_LUT((u16)(i32)((f64)NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 0.5 + 0.5;
        colour_index = hint->colour_index;
        if (hint->colour_index == -1) {
            colour_index = g_unk0105867c.state;
        }
        base = (f32)HintRGB[colour_index][0];
        red = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        base = (f32)HintRGB[colour_index][1];
        green = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        base = (f32)HintRGB[colour_index][2];
        blue = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        if (max_lines == -1) {
            max_lines = 3;
        }
        if (alignment == 0) {
            SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, blue, 1.4f, max_lines, NULL, 0,
                        (u8)(i32)((f64)alpha * 128.0));
            icon_x = (f32)(-((f64)SmartTextLongestWidth * 0.5) - (f64)0.075f);
        } else {
            SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, alignment, red, green, blue,
                        (f32)(2.0 - (1.0 + (f64)position.x) - (f64)0.15f), max_lines, NULL, 0, (u8)(i32)((f64)alpha * 128.0));
        }
    }
    if (WORLD->level_objects[0xd4].active == 0) {
        return;
    }
    wave_x = (f32)(((f64)icon_x - (f64)-1.1f) * (f64)NU_SIN_LUT((i32)((f64)alpha * 16384.0)) - (f64)1.1f);
    DrawPanel3DObjectNoAlpha(wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                             (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0), 0, &WORLD->level_objects[0xd4].special,
                             2);
    if (alignment == 0) {
        DrawPanel3DObjectNoAlpha(-wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                                 (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0), 0,
                                 &WORLD->level_objects[0xd4].special, 2);
    }
}
