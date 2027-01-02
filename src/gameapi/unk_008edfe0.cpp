// from saga-pc legogame/panel.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <string.h>
struct AISYS;
struct nuhspecial_s;

struct WORLDINFO_s;
struct level_data_s;

typedef struct memorymanager_s { // size 0x248
    u32 buffer_start;            // 0x000
    u32 buffer_end;              // 0x004
    u32 *start_anchor;           // 0x008
    u32 *end_anchor;             // 0x00c
    u32 last_end;                // 0x010
    u32 allocated_bytes;         // 0x014
    u32 size;                    // 0x018
    void *free_lists[139];       // 0x01c
    memorymanager_s();
    void *AllocPool(u32 size, i32 clear);
    void FreePool(void *memory, u32 size);
    void *AllocLinear(u32 bytes, u32 alignment, i32 clear);
    void Init(VARIPTR *buffer, VARIPTR *end, u32 bytes);

    void ClearFreeLists() {
        memset(free_lists, 0, sizeof(free_lists));
    }
} MEMORYMANAGER;

struct numtl_s;
struct eduiitem_s;
struct eduimenu_s;
extern "C" MEMORYMANAGER theMemoryManager;
extern f32 g_unk00f1053c;
struct ThingProcessData;
struct ThingLevelData;
struct ThingRemoveData;
struct ThingRenderData;
struct ThingResetData;

class BaseThing {
  public:
    BaseThing();
    virtual ~BaseThing();
    virtual char const *GetName() = 0;

    virtual i32 RemoveDependancies(ThingRemoveData *) {
        return 1;
    }

    virtual void EnterLevel(ThingLevelData *) {
    }

    virtual void ExitLevel(ThingLevelData *) {
    }

    virtual void Reset(ThingResetData *) {
    }

    virtual void Process(struct ThingProcessData *) {
    }

    virtual void ProcessEvenWhenPaused(struct ThingProcessData *);

    virtual void ProcessOnlyWhenPaused(struct ThingProcessData *) {
    }

    virtual void Render(ThingRenderData *) {
    }

    virtual void Display(ThingRenderData *);

    virtual void Effects(ThingRenderData *) {
    }

    /* A set flag bit switches the action off. */
    i32 IsActionEnabled(i32 action) {
        return (flags & (1 << action)) == 0;
    }

    i32 IsProfiling() {
        return profiling;
    }

    u32 id;
    u32 flags;
    i32 profiling;
};

struct FRAME_PAD;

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

class FadeSystem : public FADEINFO_s { // size 0x2c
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

class ThingManager { // size 0x24
  public:
    ThingManager(i32 max_things);

    virtual ~ThingManager() {
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(ThingManager));
    }

    virtual BaseThing *AddThing(BaseThing *thing);
    virtual BaseThing *AddThingAfterThis(BaseThing *thing);
    virtual void RemoveTemporaryThings();
    virtual i32 RemoveDependanciesThings(ThingRemoveData *data);
    virtual void ResetThings(ThingResetData *data);
    virtual void EnterLevelThings(ThingLevelData *data);
    virtual void ExitLevelThings(ThingLevelData *data);
    virtual void ProcessThings(struct ThingProcessData *data);
    virtual void RenderThings(ThingRenderData *data);
    virtual void DisplayThings(ThingRenderData *data);
    virtual void EffectsThings(ThingRenderData *data);
    void EnableActions(u32 id, u32 flags, i32 clear);
    static void cbEdTrackCancel(struct eduimenu_s *menu, struct eduimenu_s *parent);
    static void cbEdTimingSelect(struct eduimenu_s *menu, struct eduiitem_s *item, u32 value);
    static void edTimingInit();
    static void edTimingEnter();
    static i32 edTimingProc(f32 delta_time, struct FRAME_PAD *pad);
    static void edTimingRender();

    i32 GetThingCount() {
        return count;
    }

    BaseThing **things;  // 0x04
    i32 max_things;      // 0x08
    i32 count;           // 0x0c
    i32 permanent_count; // 0x10
    i32 pending;         // 0x14
    i32 timebar;         // 0x18
    i32 timing_thing;    // 0x1c
    i32 timing_state;    // 0x20
};

class GameThingManager : public ThingManager {
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(GameThingManager));
    }

    GameThingManager(i32 max_things);
    virtual ~GameThingManager();
    void AddOnceOnlyThings();
};

typedef struct FRAME_PAD {
    u8 pad00[0x8];
    i32 stage; // 0x8
    i32 id;    // 0xc
    u8 pad10[0x70];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad84[0x20];
} FRAME_PAD;

typedef struct eduiitem_s eduiitem_s;
typedef struct eduimenu_s eduimenu_s;

struct eduiitem_s {
    u8 pad00[0x8];
    i32 type; // 0x8

    union { // size 0x4
        u32 data;
        void *data_ptr;
        u8 unknown_0c[4];
    }; // 0x0c

    u8 pad10;

    union { // size 0x1
        u8 flags;

        struct {                  // size 0x1
            u8 highlighted : 1;   // 0x11:0
            u8 disabled : 1;      // 0x11:1
            u8 unknown_flags : 6; // 0x11:2
        };
    }; // 0x11

    u8 pad12[0x36];
};

struct eduimenu_s {
    u8 pad00[0x38];

    union { // size 0x4

        struct {                    // size 0x4
            u32 flags : 3;          // 0x38:0
            u32 unknown_flags : 29; // 0x38:3
        };

        struct {                // size 0x4
            u32 : 1;            // 0x38:0
            i32 horizontal : 1; // 0x38:1
            i32 pinned : 1;     // 0x38:2
            u32 : 29;           // 0x38:3
        };
    }; // 0x38

    u8 pad3c[0x4];
    struct eduimenu_s *parent; // 0x40
};

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);

typedef struct numtl_s {
    // size 0x2c4

    union { // size 0x2
        u16 flags;

        struct {                // size 0x2
            i16 in_use : 1;     // 0x000:0 pool slot taken
            i16 flag_02 : 1;    // 0x000:1
            i16 flag_04 : 1;    // 0x000:2
            i16 flag_08 : 1;    // 0x000:3
            i16 sort_layer : 8; // 0x000:4 major display sort key
        };
    }; // 0x000

    u8 pad02[0x2c2];
} NUMTL;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void DrawPanel(void);
extern "C" void PanelRender(struct WORLDINFO_s *world);
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;

extern "C" GameThingManager *theGameThings;
void SetQFont2D(void);

typedef struct WORLDINFO_s {
    u8 pad00[0x104];
    void *buffer_start; // 0x104
    u8 pad108[0x4];
    VARIPTR buffer_end; // 0x10c
    u8 pad110[0x20];
    struct level_data_s *current_level; // 0x130
    u8 pad134[0x5078];
} WORLDINFO;

extern WORLDINFO *WORLD;
extern "C" void SetPanelLights(f32);

typedef struct level_data_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xc8];
} LEVELDATA;

extern struct LEVELDATA_s *TITLES_LDATA;
extern "C" FadeSystem FadeSys;
extern "C" i32 NuPrimCSPos;
extern "C" i32 NuPrimCoordSystemStack[];
extern "C" void FUN_005db870(i32 scale_mode);
void NuPrimFlushCount(void);

void FUN_006d4900(unsigned int, unsigned int, struct PrimMtl *);
typedef void (*FUN_006d4900_fn)(u32 primitive_type, u32 vertex_format, NUMTL *material);

extern "C" void FUN_008eceb0(f32 x, f32 y, f32 z);
extern "C" void NuRndrPrimSetColour(i32 colour);
extern "C" void NuRndrEndScene(void);

void NuPrimSetCoordinateSystem(int);
typedef i32 (*NuPrimSetCoordinateSystem_fn)(i32 begin_flags);

void FUN_0083c740(float);
typedef void (*FUN_0083c740_fn)(i32 clear_flags, i32 bg_colour, f32 alpha);

extern "C" u8 NuPrimNeedsOverbrightening;
extern "C" VARIPTR *NuPrimStreamBufferPointer;
extern "C" void DrawPauseFade(void);
extern "C" NUMTL *FadeMtl2;

typedef struct PANEL_PRIM_VERTEX {
    u8 pad00[0xc];
    u32 colour; // 0xc
} PANEL_PRIM_VERTEX;

static void NuRndrPrimSetColour(i32 colour) {
    i32 converted;
    if (NuPrimNeedsOverbrightening != 0) {
        converted = ((colour & 0xff) << 4) + ((colour >> 4) & 0xff) + (colour & 0xff00) + (colour & 0xff000000);
    } else {
        converted = ((colour & 0xfe) << 15) + ((colour >> 1) & 0x7f00) + ((colour >> 17) & 0x7f) + (colour & 0xff000000);
    }
    ((PANEL_PRIM_VERTEX *)NuPrimStreamBufferPointer->void_ptr)->colour = converted;
}

static void PanelPushCoordinateSystem(i32 system) {
    ++NuPrimCSPos;
    FUN_005db870(system);
}

static void PanelPopCoordinateSystem(void) {
    --NuPrimCSPos;
    FUN_005db870(NuPrimCoordSystemStack[NuPrimCSPos]);
}

extern "C" void PanelRender(WORLDINFO *world) {
    i32 colour;
    ((NuPrimSetCoordinateSystem_fn)NuPrimSetCoordinateSystem)(1);
    SetQFont2D();
    SetPanelLights(1.0f);
    ((FUN_0083c740_fn)FUN_0083c740)(0xe00, 0xff000000, 1.0f);
    DrawPauseFade();
    DrawPanel();
    FadeSys.Update();
    theGameThings->DisplayThings(NULL);
    NuRndrEndScene();
    FadeSys.Draw();
    if (WORLD != NULL && WORLD->current_level == (*(LEVELDATA **)&TITLES_LDATA)) {
        colour = (i32)((1.0f - g_unk00f1053c) * 255.0);
        ((NuPrimSetCoordinateSystem_fn)NuPrimSetCoordinateSystem)(1);
        PanelPushCoordinateSystem(2);
        ((FUN_006d4900_fn)FUN_006d4900)(0x4, 5, FadeMtl2);
        colour <<= 24;
        NuRndrPrimSetColour(colour);
        FUN_008eceb0(0.0f, 0.0f, 0.0f);
        NuRndrPrimSetColour(colour);
        FUN_008eceb0(1.0f, 1.0f, 0.0f);
        NuPrimFlushCount();
        PanelPopCoordinateSystem();
        NuRndrEndScene();
    }
}
