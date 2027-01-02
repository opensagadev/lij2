// from lb1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include "gamelib/terrain_init.h"
#include <stddef.h>
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numusic/debris_types.h"
#include "edtools/edpp_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include <string.h>
struct PC_EDGRACLUMP;
i32 edgra_page_calculate_done[8] = {0};

NUMTX *edgra_page_matrix_stack[8] = {0};

i32 edgra_page_vectors_valid[8] = {0};

void *edgra_page_scene[8] = {0};

i32 EdgraMaxClumps = 0;

PC_EDGRACLUMP *GrassClumps = 0;

i32 *IndGrassClumpsUsed = 0;

i32 edgra_ind_clumps_used = 0;

i32 edgra_units_used = 0;

i32 edgra_clumps_used = 0;

struct NUSOUNDINFO;
extern "C" {
    NUSOUNDINFO *g_soundInfo;
}

void edgraStartPage(i8 page);

void NuFadeObjInit(void);

void NuWindInit(void);

struct EdgraClumpView {   // size 0x50
    i32 special_index;    // 0x00
    i32 element_count;    // 0x04
    NUVEC position;       // 0x08
    f32 size;             // 0x14
    f32 wind;             // 0x18
    i32 flags;            // 0x1c
    f32 bend_height;      // 0x20
    u8 page;              // 0x24
    u8 area_shape;        // 0x25
    u8 distribution;      // 0x26
    u8 kind;              // 0x27
    i32 seed;             // 0x28
    f32 min_model_size;   // 0x2c
    f32 max_model_size;   // 0x30
    i16 rotation_z;       // 0x34
    i16 rotation_y;       // 0x36
    f32 near_distance;    // 0x38
    f32 far_distance;     // 0x3c
    i16 individual_index; // 0x40
    u8 follow_terrain;    // 0x42
    u8 follow_slope;      // 0x43
    f32 terrain_offset;   // 0x44
    void *matrices;       // 0x48
    NUVEC *vector_buffer; // 0x4c
};

void edgraStartPage(i8 page);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edgraStopPage(i8 page) {
    i32 i;
    if (edgra_page_on[page]) {
        edgra_page_on[page] = 0;
        edgra_units_used = 0;
        NuWindInit();
        NuFadeObjInit();
        for (i = 0; i < 8; ++i) {
            if (edgra_page_on[i]) {
                edgra_page_on[i] = 0;
                edgraStartPage((i8)i);
            }
        }
    }
}

void edgraClearPage(i8 page) {
    i32 i;
    edgraStopPage(page);
    for (i = 0; i < EdgraMaxClumps; ++i) {
        if (((EdgraClumpView *)GrassClumps)[i].element_count && ((EdgraClumpView *)GrassClumps)[i].page == (u8)page) {
            if (((EdgraClumpView *)GrassClumps)[i].kind == 3) {
                IndGrassClumpsUsed[((EdgraClumpView *)GrassClumps)[i].individual_index] = 0;
                --edgra_ind_clumps_used;
            }
            ((EdgraClumpView *)GrassClumps)[i].element_count = 0;
            --edgra_clumps_used;
        }
    }
    edgra_page_used[page] = 0;
    edgra_page_scene[page] = NULL;
    ((void **)edgra_page_matrix_stack)[page] = NULL;
    edgra_page_vectors_valid[page] = 0;
    edgra_page_calculate_done[page] = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void edgraInitAllClumps(void) {
    i32 page;
    edgra_units_used = 0;
    NuWindInit();
    NuFadeObjInit();
    for (page = 0; page < 8; ++page) {
        edgra_page_on[page] = 0;
    }
    for (page = 0; page < 8; ++page) {
        if (edgra_page_used[page]) {
            edgra_page_calculate_done[page] = 0;
            edgra_page_vectors_valid[page] = 0;
            edgraStartPage((i8)page);
        }
    }
}

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position, NUVEC *emitter_momentum, NUVEC *particle_momentum, i32 count);

extern debris_key_s *debkeydata;

void AddDebrisEffect(i32 *, i32, f32, f32, f32);

extern void *edgra_page_terrain[8];

extern DEBRIS_INFO **debtab;

extern f32 globaltime;

extern f32 panelglobaltime;

struct DebEffectView {
    char pad0[0x2f2];
    u8 collision_flags;
};

struct nuvec_s;

extern nuvec_s *g_cameraEmitterPos;

extern "C" {}

void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

extern i32 debris_suspended;

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

extern "C" struct TERRAIN_SET *CurTerr;

struct FadeSource;

struct FadeMtx;

struct FadeGrpFull;

struct NuWSrc;

struct NuWMtx;

struct NuWNewGrp;

FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source, numtx_s *matrices, i16 count, f32 near_distance, f32 far_distance, i32 flags);

NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count, f32 value20, f32 value24, i32 flags, f32 near_distance,
                           f32 far_distance);

void edgraCalculatePage(i8 page, i32 arg);

// from saga-pc gameapi/gameliball.cpp
void edgraStartPage(i8 page);

struct Fse2Eff {
    char pad0[0x38];
    f32 clip_extent;
    f32 sound_range;
    f32 sound_range_override;
    char pad44[0x2f1 - 0x44];
    u8 time_group;
    char pad2f2[0x3e0 - 0x2f2];
    i32 sound_data[12];
};

struct Fse2Key {
    char pad0[0x184];
    u8 finite;
    char pad185[0x1d4 - 0x185];
    i32 finite_count;
    u16 emission_disabled;
    char pad1da[0x1e0 - 0x1da];
    f32 emission_time;
    f32 emission_end_time;
    char pad1e8[0x2f5 - 0x1e8];
    u8 process_collision_sound;
    char pad2f6[0x31c - 0x2f6];
    f32 cutoff_distance;
    f32 pad320;
    f32 emission_epoch;
    char pad328[0x330 - 0x328];
};

extern i32 update_debris_enabled;

void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z);

void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z);

#define KEY(h) (((Fse2Key *)debkeydata)[h])

#define EFF(e) (((Fse2Eff **)(DebEffectView **)debtab)[e])

// from lij1 gameapi/unk_005871d0.cpp
#include <new>

struct Unk005890d0Obj {
    virtual void Slot0();
    virtual bool Slot1();
    void FUN_00a21010(i32 a);
    void FUN_00a209d0(i32 b, i32 c);
    void Fn(i32 a, i32 b, i32 c);
};

void Unk005890d0Obj::Fn(i32 a, i32 b, i32 c) {
    if (Slot1()) {
        FUN_00a21010(a);
        FUN_00a209d0(b, c);
    }
}

// from lij1 gameapi/edtools/unk_0076b500.cpp
struct numtx_sLb1;

typedef struct nuvec4_sLb1 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Lb1;

typedef struct numtx_sLb1 { // size 0x40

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

        NUVEC4Lb1 rows[4];
    }; // 0x00
} NUMTXLb1;

struct VuMtx;
struct VuVec;

struct EdString { // size 0x4
    char *data;   // 0x0

    EdString() : data(NULL) {
    }

    void Set(const char *value);
    ~EdString();
    i32 RoundedCapacity(i32 size);
    char *GetText();
};

extern u8 Placeable_CurrentLedFile;

class Placeable { // size 0x18
  public:
    i16 scene_id;    // 0x04
    u8 led_file;     // 0x06
    i32 attributes;  // 0x08
    EdString name;   // 0x0c
    EdString params; // 0x10
    u32 reserved_14; // 0x14

    Placeable() : scene_id(0), led_file(Placeable_CurrentLedFile), attributes(0), reserved_14(0) {
    }

    virtual ~Placeable();

    virtual Placeable *Clone(i32) const;
    virtual void Reset();
    virtual const char *GetName() const;
    virtual void SetName(const char *value);
    virtual f32 GetRadius() const;
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void SetInitialTransform(const struct VuMtx *matrix);
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void SetCurrentTransform(const struct VuMtx *matrix);
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual void GetCurrentPosition(struct VuVec *out) const;
    virtual void SetCurrentPosition(const struct VuVec *position);
    virtual void Render(const struct VuMtx *matrix) const;

    i32 GetSceneId();
    i32 GetAttributes();
    void SetAttributes(i32 value);
    char *GetParams();
    void SetParams(const char *value);
};

struct VuVec { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;

    VuVec &operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    VuVec &operator/=(i32 scale);
    f32 Dot(const VuVec &other) const;
};

static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
    VuVec sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
    VuVec difference;
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
    return difference;
}

static inline VuVec operator*(const VuVec &a, f32 scale) {
    VuVec product;
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
    return product;
}

// from lij1 legoapi/snake.cpp
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0xc];
    struct snake_body_s *snake_body; // 0xc
    u8 pad10[0x15a0];
} GAMEOBJECT;

typedef struct snake_body_s {
    u8 pad00[0x110];
} SNAKE_BODY;

extern "C" void DestroySnakeBody(GAMEOBJECT *);
#pragma pack(push, 1)
#pragma pack(pop)

// from lij1 gameapi/edtools/unk_0076b500.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <d3d9types.h>

struct VuMtx;
struct VuVec;
extern u8 Placeable_CurrentLedFile;

// from saga-pc editor/edlevelall.cpp
#include <stdio.h>
class EdObjectNotifier;
struct EdType;
typedef struct numtl_s NUMTL;
union variptr_u;
struct FRAME_PADTcs;
struct EdClass;
struct nuvec_s;
struct numtx_sTcs;
struct eduiitem_s;
struct eduimenu_s;

typedef struct FRAME_PADTcs {
    u8 pad00[0x80];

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
} FRAME_PADTcs;

typedef struct edui_prop_s edui_prop_s;
typedef struct eduiiattr_s eduiiattr_s;
typedef struct eduiitem_s eduiitem_s;
typedef struct eduimenu_s eduimenu_s;

struct eduiitem_s {
    // size 0x48
    struct eduiitem_s *next;
    struct eduiitem_s *previous; // 0x4
    u8 pad08[0x4];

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

    u8 pad12[0xa];
    i32 x;      // 0x1c
    i32 y;      // 0x20
    char *text; // 0x24
    u8 pad28[0x10];
    i32 (*input)(struct eduimenu_s *arg0, struct eduiitem_s *arg1, u32 arg2, u32 arg3); // 0x38
    u8 pad3c[0xc];
};

struct eduiiattr_s {
    u8 pad00[0x4];
    u32 text; // 0x4
    u8 pad08[0x8];
};

struct eduimenu_s {
    // size 0x44
    struct eduiitem_s *first;
    struct eduiitem_s *last;     // 0x4
    struct eduiitem_s *selected; // 0x8
    u8 pad0c[0x8];
    i32 x; // 0x14
    i32 y; // 0x18
    u8 pad1c[0x4];
    i32 height; // 0x20
    u8 pad24[0x14];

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

    u8 pad3c[0x8];
};

struct edui_prop_s {
    u8 pad00[0x4c];
    u32 editing : 1;                   // 0x4c
    u32 dragging_label : 1;            // 0x4c
    u32 divider_active : 1;            // 0x4c
    u32 button_held : 1;               // 0x4c
    u32 button_hover : 1;              // 0x4c
    u32 button_latched : 1;            // 0x4c
    u32 button_type : 3;               // 0x4c
    u32 remaining_property_flags : 23; // 0x4c
    u8 pad50[0x14];
    char *property_text; // 0x64
    u8 pad68[0x8];
    void (*selected)(struct eduimenu_s *arg0, struct eduiitem_s *arg1, u32 arg2); // 0x70
    u8 pad74[0xc];
};

extern "C" f32 eduiGetAnalougePadValue(FRAME_PADTcs *pad);
extern "C" i32 eduiItemPropSetText(edui_prop_s *item, char *text);
extern "C" void eduiGetCursorDelta(f32 *x, f32 *y);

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

typedef struct NUVEC4Tcs {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs;

typedef struct numtx_sTcs { // size 0x40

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

        NUVEC4Tcs rows[4];
    }; // 0x00
} NUMTXTcs;

struct nuhspecial_sTcs;
typedef struct nuhspecial_sTcs nuhspecial_sTcs;

struct nuhspecial_sTcs {
    u8 pad00[0x4];
    NUMTXTcs *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4Tcs;
extern "C" MEMORYMANAGER theMemoryManager;
struct EdInputContext;
struct VuVecTcs;
struct VuMtx;
typedef struct VuVecTcs VuVecTcs;
static void VuVecSet(VuVecTcs *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVecTcs : NUVEC4Tcs { // size 0x10

    VuVecTcs();

    VuVecTcs(f32 x, f32 y, f32 z, f32 w);

    VuVecTcs(const VuVecTcs *v);

    VuVecTcs(const NUVEC4Tcs &v);

    VuVecTcs &SetPoint(const NUVEC &v);
    VuVecTcs &SetPoint(const NUVEC *v);
    VuVecTcs &Set(const VuVecTcs &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVecTcs &a, const VuVecTcs &b);
    f32 Dot(const VuVecTcs &other) const;
    void Transform(VuVecTcs *out, const struct numtx_sTcs *matrix) const;
    VuVecTcs &operator=(const VuVecTcs &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &operator[](i32 index);
    f32 operator[](i32 index) const;
    VuVecTcs DividedBy(f32 value) const;
    f32 DotPc(const VuVecTcs &other) const;
    VuVecTcs &operator*=(f32 scale);
    VuVecTcs &operator/=(f32 scale);
    VuVecTcs &operator+=(const VuVecTcs &other);
    VuVecTcs &operator-=(const VuVecTcs &other);
    VuVecTcs operator+(const VuVecTcs &other) const;
    VuVecTcs operator-(const VuVecTcs &other) const;
    VuVecTcs operator-() const;
    VuVecTcs operator*(f32 scale) const;
    VuVecTcs operator*(i32 scale) const;
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

inline memorymanager_s::memorymanager_s() : start_anchor(NULL), end_anchor(NULL), allocated_bytes(0), size(0) {
}

extern "C" void NuSpecialClear(nuhspecial_sTcs *special);

static void VuVecSet(VuVecTcs *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVecTcs::VuVecTcs(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

typedef struct VuMtx VuMtx;

struct __declspec(align(16)) VuMtx { // size 0x40

    NUMTXTcs matrix; // 0x00
    VuMtx();

    NUMTXTcs *GetMtx();

    VuMtx(const NUMTXTcs *other);

    VuMtx(const NUMTXTcs &other);

    VuMtx &Set(const NUMTXTcs *other);
    VuMtx &operator=(const NUMTXTcs &other);
    void SetTranslation(const VuVecTcs &translation);

    VuVecTcs &GetRow(i32 row);

    VuVecTcs &operator[](i32 row);

    VuMtx operator*(const VuMtx &other) const;
    VuVecTcs GetColumn(i32 column) const;
    void SetScale(const VuVecTcs &scale);
};

inline VuVecTcs::VuVecTcs() {
}

inline void VuVecTcs::SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
    x = new_x;
    y = new_y;
    z = new_z;
    w = new_w;
}

extern "C" i32 NuSPrintf(char *buffer, const char *format, ...);
extern "C" f32 NuAToF(char *text);
struct eduiiattr_s;
struct EdMember;
class EdControl;
class EdRef;
class SceneObject;
class PlaceableTcs;
class EdStream;
struct MemoryBuffer;
struct EdDefunctListEntry;
class SplineObject;
class SplinePointBlock;
class SceneInstance;
class EdSubSystem;
extern f32 SplineMinStep;

class EdClassInterface { // size 0x8
  public:
    EdClassInterface() : object_class(NULL) {
    }

    virtual ~EdClassInterface() {
    }

    virtual void ClearLevel(i32) {
    }

    virtual void Flush() = 0;
    virtual i32 GetNumObjects() = 0;
    virtual void *GetNextObject(void *object) = 0;
    virtual void *GetNextObject(void *object, i32 (*filter)(void *));
    virtual void *CreateObject(void *data, i32 guid, i32 flags) = 0;
    virtual void DestroyObject(void *object, i32 flags) = 0;

    virtual void DefunctObject(void *) {
    }

    virtual void ReviveObject(void *) {
    }

    virtual void SetObjectGuid(void *, i32) {
    }

    virtual i32 GetObjectGuid(void *) {
        return 0;
    }

    virtual i32 GetConstructorData(void *, void *, i32) {
        return 0;
    }

    virtual void Construct(void *, void *) {
    }

    virtual void Process(void *, EdInputContext &) {
    }

    virtual void Render(void *, i32) {
    }

    virtual void EnterEditor() {
    }

    virtual void ExitEditor() {
    }

    virtual void EnterLevel() {
    }

    virtual void ExitLevel() {
    }

    virtual void UpdateLists(MemoryBuffer *, MemoryBuffer *) {
    }

    virtual void PreLoadInitialisation(MemoryBuffer *, MemoryBuffer *) {
    }

    virtual void PostLoadInitialisation(MemoryBuffer *, MemoryBuffer *) {
    }

    virtual void PreSaveInitialisation() {
    }

    virtual void PostSaveInitialisation() {
    }

    virtual void SerialiseObject(EdStream &, void *) {
    }

    virtual f32 DistanceToObject(VuVecTcs &start, VuVecTcs &end, void *object, EdRef **reference);
    virtual f32 DistanceToObject(VuVecTcs &position, void *object, EdRef **reference);

    virtual void AddMenuItems(struct eduimenu_s *) {
    }

    virtual void Import() {
    }

    EdClass *object_class; // 0x4
};

template <class T> class CSListLink {
  public:
    /* Retail's standalone copies of this constructor (0x6c1260, 0x6c6400, ...)
     * test this against NULL before clearing the links. */
    CSListLink() {
        CSListLink *link = this;
        if (link != NULL) {
            link->next = NULL;
            link->previous = NULL;
        }
    }

    T *Next() {
        return next;
    }

    T *Next() const {
        return next;
    }

    T *Previous() {
        return previous;
    }

    T *next;
    T *previous;
};

template <class T> class CSList {
  public:
    CSList() : first(NULL), last(NULL), count(0) {
    }

    T *First() {
        return first;
    }

    T *First() const {
        return first;
    }

    T *Last() {
        return last;
    }

    /* Forgets the entries without unlinking them. */
    void Clear() {
        last = NULL;
        first = NULL;
        count = 0;
    }

    /* A NULL position puts the entry at the head. */
    void InsertBefore(T *entry, T *position) {
        if (position != NULL) {
            entry->next = position;
            entry->previous = position->previous;
            if (position->previous != NULL) {
                position->previous->next = entry;
            } else {
                first = entry;
            }
            position->previous = entry;
            count++;
        } else {
            entry->next = first;
            entry->previous = NULL;
            if (first != NULL) {
                first->previous = entry;
            }
            if (last == NULL) {
                last = entry;
            }
            count++;
            first = entry;
        }
    }

    /* A NULL position appends the entry. */
    void InsertAfter(T *entry, T *position) {
        if (position != NULL) {
            entry->previous = position;
            entry->next = position->next;
            if (position->next != NULL) {
                position->next->previous = entry;
            } else {
                last = entry;
            }
            position->next = entry;
            count++;
        } else {
            entry->next = NULL;
            entry->previous = last;
            if (last != NULL) {
                last->next = entry;
            }
            last = entry;
            if (first == NULL) {
                first = entry;
            }
            count++;
        }
    }

    void Remove(T *entry) {
        if (entry->next != NULL) {
            entry->next->previous = entry->previous;
        } else {
            last = entry->previous;
        }
        if (entry->previous != NULL) {
            entry->previous->next = entry->next;
        } else {
            first = entry->next;
        }
        entry->next = NULL;
        entry->previous = NULL;
        count--;
    }

    i32 Count() {
        return count;
    }

    T *first;
    T *last;
    i32 count;
};

static inline void NuMtxCopyElements(NUMTXTcs *destination, const NUMTXTcs *source);

static inline void NuMtxCopyElements(NUMTXTcs *destination, const NUMTXTcs *source) {
    destination->m00 = source->m00;
    destination->m01 = source->m01;
    destination->m02 = source->m02;
    destination->m03 = source->m03;
    destination->m10 = source->m10;
    destination->m11 = source->m11;
    destination->m12 = source->m12;
    destination->m13 = source->m13;
    destination->m20 = source->m20;
    destination->m21 = source->m21;
    destination->m22 = source->m22;
    destination->m23 = source->m23;
    destination->m30 = source->m30;
    destination->m31 = source->m31;
    destination->m32 = source->m32;
    destination->m33 = source->m33;
}

inline VuVecTcs::VuVecTcs(const VuVecTcs *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVecTcs::VuVecTcs(const NUVEC4Tcs &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuVecTcs &VuVecTcs::Set(const VuVecTcs &v) {
    SetXYZW(v.x, v.y, v.z, v.w);
    return *this;
}

inline VuMtx::VuMtx() {
}

inline VuMtx &VuMtx::Set(const NUMTXTcs *other) {
    NuMtxCopyElements(&matrix, other);
    return *this;
}

inline VuMtx::VuMtx(const NUMTXTcs &other) : matrix(other) {
}

inline VuVecTcs operator*(f32 scale, const VuVecTcs &v) {
    VuVecTcs result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

struct EdStringTcs { // size 0x4
    char *data;      // 0x0

    EdStringTcs();

    void Set(const char *value);
    ~EdStringTcs();

    /* The pool size Set allocates: the length rounded up to 32. */
    i32 RoundedCapacity(i32 size) {
        return ((size - 1) / 32 + 1) * 32;
    }

    /* The text after the capacity byte. */
    char *GetText() const;
};

struct MemoryBuffer { // size 0x10

    MemoryBuffer() {
        position = NULL;
        end = NULL;
    }

    MemoryBuffer(VARIPTR *begin, VARIPTR *finish) {
        position = begin;
        end = finish;
        used = 0;
        remaining = finish->addr - begin->addr;
    }

    VARIPTR *position; // 0x0
    VARIPTR *end;      // 0x4
    u32 used;          // 0x8
    u32 remaining;     // 0xc

    VARIPTR *GetPosition() {
        return position;
    }

    VARIPTR *GetEnd() {
        return end;
    }

    u32 GetRemaining() {
        return remaining;
    }

    void Set(VARIPTR *begin, VARIPTR *finish) {
        position = begin;
        end = finish;
        used = 0;
        remaining = end->addr - position->addr;
    }

    void *Allocate(u32 size, u32 alignment = 16, i32 clear = 1) {
        void *allocation = NULL;
        if (size < end->addr - position->addr) {
            position->addr = (position->addr + alignment - 1) & ~(alignment - 1);
            allocation = position->void_ptr;
            position->addr += size;
            if (clear) {
                memset(allocation, 0, size);
            }
            used += size;
            remaining -= size;
        }
        return allocation;
    }
};

template <class T> T *CreateObject(MemoryBuffer *buffer) {
    T *object = NULL;
    void *memory = buffer->Allocate(sizeof(T));
    if (memory != NULL) {
        object = new (memory) T();
    }
    return object;
}

inline EdStringTcs::EdStringTcs() : data(NULL) {
}

inline char *EdStringTcs::GetText() const {
    if (data != NULL) {
        return data + 1;
    }
    return NULL;
}

class EdStream { // size 0x20
  public:
    EdStream();

    EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary);

    virtual ~EdStream() {
    }

    virtual i32 Eat(i32, i32) = 0;
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
    /* MSVC lays overloaded virtuals out in reverse declaration order, so
     * SerialiseString(char *, i32) lands in slot 5 (+0x14). */
    virtual i32 SerialiseString(char *text, i32 count) = 0;
    virtual i32 SerialiseString(char **text) = 0;
    virtual i32 SerialiseString(char **text, i32 count) = 0;
    virtual char const *BeginBlock(char const *name) = 0;
    virtual void EndBlock() = 0;

    /* One value; inlined at every call. */
    template <class T> i32 Serialise(T &value) {
        return SerialiseBuffer(&value, sizeof(T), 1);
    }

    EdStream(MemoryBuffer *buffer);

    i32 GetMode() {
        return mode;
    }

    i32 GetVersion() {
        return version;
    }

    i32 HasFlags(i32 mask);
    void SetMemoryBuffer(MemoryBuffer *buffer);

    i32 version;                    // 0x04
    i32 mode;                       // 0x08
    i32 swap_endianness;            // 0x0c
    i32 led_file;                   // 0x10
    MemoryBuffer *memory_buffer;    // 0x14
    MemoryBuffer *secondary_buffer; // 0x18
    i32 flags;                      // 0x1c
};

struct EdRefList : public CSList<EdRef> {};

class EdRef : public CSListLink<EdRef> { // size 0x28
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void *operator new(size_t, void *memory) {
        return memory;
    }

    EdRef(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *member_control, i32 group);

    EdRef();

    virtual void *GetMemberObject(void *object) const;
    virtual void GetMemberData(void *object, i32 requested_type, void *data, i32 data_size) const;
    virtual void SetMemberData(void *object, i32 requested_type, void *data, i32 data_size, i16 *) const;

    i32 type_id;           // 0x0c
    char *name;            // 0x10
    i32 member_offset;     // 0x14
    i32 size;              // 0x18
    i32 attributes;        // 0x1c
    EdControl *control;    // 0x20
    i32 replication_group; // 0x24

    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    void CheckType(i32 requested_type) const;
    i32 GetTypeSize(i32 requested_type, i32 data_size) const;
    void Serialise(EdStream &stream, i32 *class_mapping);
};

struct EdMember {
    // size 0x8
    void *object;
    EdRef *reference; // 0x4
};

inline EdRef::EdRef() {
}

struct EdInputContext {
    u8 pad00[0x40];
    struct FRAME_PADTcs *pad; // 0x40
    EdInputContext();
    void Set(i32 input, f32 value, f32 repeat_delay);
    void Clear(i32 input);
    u8 pad44[0x21c];
};

struct EdClass {                                                                // size 0x18
    char *name;                                                                 // 0x00
    i32 flags;                                                                  // 0x04
    EdRefList members;                                                          // 0x08
    EdClassInterface *object_interface; /* "interface" is an objbase.h macro */ // 0x14

    i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SerialiseObjectHeader(EdStream &stream, void *object);
    void CopyObject(void *destination, void *source);
    void AddType(EdRef *member);
    EdRef *FindTypeRef(char *member_name, i32 recursive);
    EdRef *FindTypeRef(i32 attributes, i32 recursive);
    void *FindObject(char *object_name);
    i32 GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count, i32 capacity);
    void Serialise(EdStream &stream, i32 *class_mapping);
    void SerialiseObject(EdStream &stream, void *object);
    void SerialiseObject(EdStream &stream, void *object, EdClass *schema, struct EdRegistry *registry);

    i32 HasFlags(i32 mask) {
        return (flags & mask) != 0;
    }
};

class EdControl { // size 0x10
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(EdControl));
    }

    EdControl() {
    }

    virtual ~EdControl() {
    }

    virtual void Refresh();
    virtual void Process(EdInputContext &input);
    virtual void Render();
    virtual void AddMenuItem(struct eduimenu_s *menu, EdRef *reference, void *object);
    virtual void SetMenuItemAttr(i32 state, struct eduiitem_s *item, struct eduiiattr_s *normal, struct eduiiattr_s *highlighted);
    i32 SelectSubObject();
    static void cbSelected(struct eduimenu_s *menu, struct eduiitem_s *item, u32);
    struct eduiitem_s *item; // 0x4
    EdRef *reference;        // 0x8
    void *object;            // 0xc

    /* Drags the row's value by the cursor and analogue pad. */
    template <class T> static void Drag(eduiitem_s *item) {
        edui_prop_s *property = reinterpret_cast<edui_prop_s *>(item);
        property->button_latched = 1;
        FRAME_PADTcs *pad = T::Input->pad;
        f32 value = NuAToF(property->property_text);
        f32 dx;
        f32 dy;
        eduiGetCursorDelta(&dx, &dy);
        value -= dy * 100.0;
        dy = eduiGetAnalougePadValue(pad);
        value -= dy;
        char text[128];
        NuSPrintf(text, "%.2f", value);
        eduiItemPropSetText(property, text);
    }

    static EdInputContext *Input;
};

struct EdDefunctList : public CSList<EdDefunctListEntry> { // size 0xc
    void ReviveAll(i32 flags);
};

struct EdDefunctListEntry : public CSListLink<EdDefunctListEntry> { // size 0x10
    EdDefunctListEntry();
    EdClass *object_class; // 0x8
    void *object;          // 0xc
};

class PlaceableTcs { // size 0x18
  public:
    i16 scene_id;       // 0x04
    i16 led_file;       // 0x06
    i32 attributes;     // 0x08
    EdStringTcs name;   // 0x0c
    EdStringTcs params; // 0x10
    u32 reserved_14;    // 0x14

    static i16 CurrentLedFile;

    PlaceableTcs() : scene_id(0), led_file(CurrentLedFile), attributes(0), reserved_14(0) {
    }

    virtual ~PlaceableTcs() {
    }

    virtual PlaceableTcs *Clone(i32) const {
        return NULL;
    }

    virtual void Reset() {
    }

    virtual const char *GetName() const {
        const char *value = name.GetText();
        return value ? value : "No Name";
    }

    void SetParams(const char *value) {
        params.Set(value);
    }

    virtual void SetName(const char *value) {
        name.Set(value);
    }

    virtual f32 GetRadius() const {
        return 1.0f;
    }

    virtual const struct VuMtx *GetInitialTransform() const {
        return NULL;
    }

    virtual void SetInitialTransform(const struct VuMtx *) {
    }

    virtual const struct VuMtx *GetCurrentTransform() const {
        return NULL;
    }

    virtual void SetCurrentTransform(const struct VuMtx *) {
    }

    virtual const struct VuVecTcs *GetInitialPosition() const;
    virtual void SetInitialPosition(const struct VuVecTcs *position);
    virtual const struct VuVecTcs *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const struct VuVecTcs *position);

    virtual void Render(const struct VuMtx *) const {
    }

    i32 GetSceneId() {
        return scene_id;
    }

    i32 GetAttributes() {
        return attributes;
    }

    void SetAttributes(i32 value) {
        attributes = value;
    }

    char *GetParams() {
        return params.GetText();
    }

    i32 GetLedFile() {
        return led_file;
    }

    void SetLedFile(i16 value) {
        led_file = value;
    }
};

class PlaceableInterface : public EdClassInterface { // size 0xc
  public:
    PlaceableInterface() : scene_id(-1) {
    }

    i32 GetObjectTypeId() {
        return scene_id;
    }

    i32 OwnsObject(PlaceableTcs *object) {
        return scene_id == object->GetSceneId();
    }

    PlaceableTcs *Find(char *name);
    i32 Find(char *name, PlaceableTcs **objects, i32 capacity);
    i32 DebugOutputObjects();

    i32 scene_id; // 0x8
};

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory);
    SplinePointBlock();
    SplinePointBlock(i32 requested_capacity);
    void Draw();

    virtual ~SplinePointBlock();
    i32 capacity;     // 0x0c
    i32 point_count;  // 0x10
    VuVecTcs *points; // 0x14
};

struct SplinePointList : public CSList<SplinePointBlock> {
    SplinePointList();

    ~SplinePointList();

    i32 GetNumPoints();
    i32 GetPoint(i32 index, VuVecTcs &point);
    void AddPoint(VuVecTcs &point);
    void Clear();
    void Draw();
};

struct SplineKnot : public CSListLink<SplineKnot> { // size 0x50

    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(SplineKnot));
    }

    VuVecTcs position;    // 0x10
    VuVecTcs in_tangent;  // 0x20
    VuVecTcs out_tangent; // 0x30
    SplineObject *spline; // 0x40
    i16 led_file;         // 0x44

    SplineKnot();

    void Smooth();
};

struct SplineKnotList : public CSList<SplineKnot> {
    SplineKnotList();

    ~SplineKnotList();

    i32 GetPoint(i32 index, VuVecTcs &point);
};

inline SplinePointList::SplinePointList() {
}

inline SplineKnot::SplineKnot() {
    led_file = PlaceableTcs::CurrentLedFile;
}

inline SplineKnotList::SplineKnotList() {
}

class SplineObject : public CSListLink<SplineObject> { // size 0x58
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(SplineObject));
    }

    SplineObject() {
        led_file = PlaceableTcs::CurrentLedFile;
    }

    virtual ~SplineObject() {
    }

    char *GetName() {
        return name;
    }

    char name[32];          // 0x0c
    SplineKnotList knots;   // 0x2c
    SplinePointList points; // 0x38
    i16 led_file;           // 0x44
    u16 reserved_46;        // 0x46
    f32 step;               // 0x48
    f32 height;             // 0x4c
    i32 drop;               // 0x50
    i32 closed;             // 0x54

    /* The terrain ray is never cast here; a dropping spline is just
     * lowered by 10. */
    void DropPoint(VuVecTcs &point);
    void Draw(i32 selected, i32 straight, i32 show_points, f32);
    void GenBezierPoints();
    void GenLinearPoints();

    void GenPoints();

    void ReverseKnots();
    void SmoothKnots();
    SplineObject *Clone();
};

struct MemBufferAllocator {};

class EdSubSystem : public MemBufferAllocator, public CSListLink<EdSubSystem> { // size 0xc
  public:
    EdSubSystem() {
    }

    virtual ~EdSubSystem() {
    }

    static void operator delete(void *) {
    }

    virtual void SubInitialise(variptr_u &, variptr_u &, i32) {
    }

    virtual void SubReset() {
    }

    virtual void SubProcess(f32) {
    }

    virtual void SubRender() {
    }
};

class SpecialObject : public PlaceableTcs { // size 0x24
  public:
    SpecialObject();
    virtual const char *GetName() const;
    virtual f32 GetRadius() const;
    virtual const VuMtx *GetInitialTransform() const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual const VuMtx *GetCurrentTransform() const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual const VuVecTcs *GetInitialPosition() const;
    virtual void SetInitialPosition(const VuVecTcs *position);
    virtual const VuVecTcs *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const VuVecTcs *position);
    virtual void Render(const VuMtx *matrix) const;
    virtual nuhspecial_sTcs *GetNuHSpecial();
    virtual i32 Exists() const;
    virtual i32 GetNumMtls() const;
    virtual NUMTL *GetMtl(i32 index) const;
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);
    virtual i32 GetCollision() const;
    virtual void SetCollision(i32 enabled);

    /* The engine's special handle; its accessors take a non-const pointer. */
    mutable nuhspecial_sTcs special; // 0x18
};

class SceneObject : public SpecialObject { // size 0x2c
  public:
    static void *operator new(size_t, void *memory) {
        return memory;
    }

    static void operator delete(void *memory);
    SceneObject();
    virtual ~SceneObject();
    virtual PlaceableTcs *Clone(i32 attributes) const;

    i32 IsEditorOwned() {
        return editor_owned;
    }

    i32 editor_owned; // 0x24
    i32 hidden;       // 0x28
};

struct SceneInstanceList : public CSList<SceneInstance> {};

class SceneInstance : public SceneObject, public CSListLink<SceneInstance> { // size 0xd0
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory);
    SceneInstance();
    virtual const char *GetName() const;
    virtual void SetName(const char *value);
    virtual const VuMtx *GetInitialTransform() const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual const VuMtx *GetCurrentTransform() const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual const VuVecTcs *GetInitialPosition() const;
    virtual void SetInitialPosition(const VuVecTcs *position);
    virtual const VuVecTcs *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const VuVecTcs *position);
    virtual void Render(const VuMtx *matrix) const;
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);

    VuMtx initial_transform; // 0x40
    VuMtx current_transform; // 0x80
    i32 visibility;          // 0xc0
};

class SceneObjectHelper : public PlaceableInterface, public EdSubSystem { // size 0xb0
  public:
    SceneObjectHelper() : show_hidden_wire(1) {
    }

    virtual void ClearLevel(i32 level);
    virtual void Flush();
    virtual i32 GetNumObjects();
    virtual void *GetNextObject(void *object);
    virtual void *CreateObject(void *data, i32 guid, i32 flags);
    virtual void DestroyObject(void *object, i32 flags);
    virtual void UpdateLists(MemoryBuffer *first, MemoryBuffer *second);
    virtual void PreLoadInitialisation(MemoryBuffer *first, MemoryBuffer *second);
    virtual void PostLoadInitialisation(MemoryBuffer *, MemoryBuffer *);
    virtual void AddMenuItems(eduimenu_s *menu);
    virtual void SubRender();
    void SetSceneFilter(char *filter);
    void Initialise();
    using EdClassInterface::GetNextObject;

    static void cbEdSceneObjectShowHiddenSolid(eduimenu_s *, eduiitem_s *item, u32);
    static void cbEdSceneObjectShowHiddenWire(eduimenu_s *, eduiitem_s *item, u32);
    static void cbEdSceneObjectShowOwnedObjects(eduimenu_s *, eduiitem_s *item, u32);

    u32 reserved_18;            // 0x18
    SceneObject *scenes[10];    // 0x1c
    i32 scene_counts[10];       // 0x44
    i32 scene_object_count;     // 0x6c
    i32 iteration_object_index; // 0x70
    i32 iteration_scene_index;  // 0x74
    char scene_filter[32];      // 0x78
    SceneInstanceList owned;    // 0x98
    i32 show_hidden_solid;      // 0xa4
    i32 show_hidden_wire;       // 0xa8
    i32 show_owned_objects;     // 0xac
};

struct EdRegistry { // size 0x44
    EdRegistry();

    struct NameMapping {
        char *source;
        char *destination;
    };

    i32 initialised;               // 0x00
    EdType *types;                 // 0x04
    EdClass *classes;              // 0x08
    NameMapping *mappings;         // 0x0c
    EdObjectNotifier **notifiers;  // 0x10
    i32 (*create_object_guid)();   // 0x14
    i32 type_capacity;             // 0x18
    i32 type_count;                // 0x1c
    i32 class_capacity;            // 0x20
    i32 class_count;               // 0x24
    i32 mapping_capacity;          // 0x28
    i32 object_count;              // 0x2c
    i32 notifier_capacity;         // 0x30
    i32 notifier_count;            // 0x34
    EdDefunctList defunct_objects; // 0x38

    void Initialise(VARIPTR &buffer, VARIPTR &, i32 max_classes, i32 max_types, i32 max_mappings, i32 max_notifiers);
    void Flush();
    i32 RegisterType(char *name, i32 size, void (*serialise)(EdStream &, void *, i32));
    void RegisterBaseTypes();
#pragma push_macro("RegisterClass")
    EdClass *RegisterClass(char *name, EdClassInterface *object_interface, i32 flags);
#pragma pop_macro("RegisterClass")
    i32 AddMapping(char *source, char *destination);
    char *MapName(char *name);
    i32 GetTypeId(char *name);
    EdType *GetType(char *name);
    EdType *GetType(i32 index);
    i32 GetClassId(char *name);
    i32 GetClassId(EdClass *object_class);
    EdClass *GetClass(char *name);
    EdClass *GetClass(i32 index);

    i32 GetClassCount();

    void ClassIFaceProcess(i32 class_id, void *object, EdInputContext &context);
    void ClassIFaceProcess(EdClass *object_class, void *object, EdInputContext &context);
    void ClassIFaceRender(i32 class_id, void *object, i32 flags);
    void ClassIFaceRender(EdClass *object_class, void *object, i32 flags);
    void AddObjectNotifier(EdObjectNotifier *notifier);
    void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags);
    void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags);
    void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags);
    void NotifyReviveObject(void *object, EdClass *object_class, i32 flags);
    void *CreateObject(EdClassInterface *object_interface, void *source, i32 index, i32 guid, i32 flags);
    void *CreateObject(EdClassInterface *object_interface, void *source, i32 flags);
    void DestroyObject(EdClassInterface *object_interface, void *object, i32 index, i32 flags);
    void DefunctObject(EdClassInterface *object_interface, void *object, i32 index, i32 flags);
    void GetStreamClassMapping(EdStream &stream, i32 *mapping, i32 &count, i32 capacity);
    void Serialise(EdStream &stream);
    void SerialiseObjects(EdStream &stream, EdRegistry *source_registry);
};

void SerialiseString(EdStream &stream, void *data, i32 count);
extern SceneObjectHelper theSceneObjectHelper;

inline EdDefunctListEntry::EdDefunctListEntry() {
}

inline SpecialObject::SpecialObject() {
    NuSpecialClear(&special);
}

inline SceneObject::SceneObject() {
    scene_id = (i16)theSceneObjectHelper.GetObjectTypeId();
    editor_owned = 0;
}

inline const char *SceneInstance::GetName() const {
    return name.GetText();
}

inline void SceneInstance::SetName(const char *value) {
    name.Set(value);
}

// from lsw2 nu2api/gamelib/gcutscn.c
#include <float.h>
typedef struct nuanimdata2_s NUANIMDATA2;
typedef struct NUGCUTCAM_s NUGCUTCAM;
typedef struct NUGCUTCAMTGT_s NUGCUTCAMTGT;
typedef struct NUSTATEANIM_s NUSTATEANIM;

typedef struct instNUGCUTCAM_s {
    unsigned char flags;
    unsigned char tgt_ix;
    char pad[2];
} instNUGCUTCAM;

typedef struct NUGCUTCAMSYS_s {
    unsigned int ncutcams;
    NUGCUTCAM *cutcams;
    NUANIMDATA2 *camanim;
    NUSTATEANIM *camchanges;
    char initial_camid;
    char remap_table[10];
    unsigned char pad;
    NUANIMDATA2 *camanim2;
    NUSTATEANIM *camfocuschanges;
    int Unused[2];
} NUGCUTCAMSYS;

typedef struct instNUGCUTCAMSYS_s {
    NUGCUTCAMTGT *tgts;
    instNUGCUTCAM *icutcams;
    unsigned char next_switch;
    char current_camera;
    unsigned char next_tgt_ix;
    unsigned char tgtarraysize;
    unsigned char ntgts;
    unsigned char next_focusswitch;
    char current_focusid;
    char pad[1];
} instNUGCUTCAMSYS;

extern "C" instNUGCUTCAMSYS *instNuCGutCamSysCreate(NUGCUTCAMSYS *cameras, VARIPTR *buff) {
    instNUGCUTCAMSYS *icameras;

    icameras = NULL;
    if (cameras != NULL && cameras->ncutcams != 0 && buff != NULL) {
        buff->addr = (buff->addr + 0xf) & ~0xf;
        icameras = (instNUGCUTCAMSYS *)buff->addr;
        buff->addr += sizeof(instNUGCUTCAMSYS);
        memset(icameras, 0, sizeof(instNUGCUTCAMSYS));
        buff->addr = (buff->addr + 0xf) & ~0xf;
        icameras->icutcams = (instNUGCUTCAM *)(buff->void_ptr);
        buff->addr += cameras->ncutcams * sizeof(instNUGCUTCAM);
        memset(icameras->icutcams, 0, cameras->ncutcams * sizeof(instNUGCUTCAM));
    }
    return icameras;
}

void SplineObject::GenLinearPoints() {
    points.Clear();
    VuVecTcs point;
    SplineKnot *knot;
    for (knot = knots.First(); knot != NULL; knot = knot->Next()) {
        point = knot->position;
        DropPoint(point);
        point.y += height;
        points.AddPoint(point);
    }
    if (closed != 0 && knots.First() != NULL) {
        knot = knots.First();
        point = knot->position;
        DropPoint(point);
        point.y += height;
        points.AddPoint(point);
    }
}

inline void SplineObject::GenPoints() {
    if (step < SplineMinStep) {
        GenLinearPoints();
    } else {
        GenBezierPoints();
    }
}

// from saga-pc gameapi/objectsall.cpp
#include <float.h>
struct numtx_sTcs_a4efc0;

typedef struct NUVEC4Tcs_a4efc0 {
    u8 pad00[0x10];
} NUVEC4Tcs_a4efc0;

typedef struct numtx_sTcs_a4efc0 { // size 0x40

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

        NUVEC4Tcs_a4efc0 rows[4];
    }; // 0x00
} NUMTXTcs_a4efc0;

struct nuhspecial_sTcs_a4efc0;
typedef struct nuhspecial_sTcs_a4efc0 nuhspecial_sTcs_a4efc0;

struct nuhspecial_sTcs_a4efc0 {
    u8 pad00[0x1f7c];
    // size 0xc
    struct NUGSCN_s *scene;
    NUMTXTcs_a4efc0 *special; // 0x1f80
};

struct NUGSCN_s;
struct PART;
struct NUVEC4Tcs_a4efc0;
#define PART_IN_USE 0x1

typedef struct PART {
    u8 pad00[0x144];

    union { // size 0x4
        u32 active;

        struct {                        // size 0x4
            u32 : 1;                    // 0x144:0
            u32 stopped : 1;            // 0x144:1 it has stopped moving
            u32 impact_pending : 1;     // 0x144:2 CastPart found an impact within this step
            u32 : 1;                    // 0x144:3
            u32 impact_on_platform : 1; // 0x144:4 the pending impact is on a platform (platform_id)
            u32 scale_state : 2;        // 0x144:5 1: growing, 2: shrinking
            u32 : 1;                    // 0x144:7
            u32 below_cutoff : 1;       // 0x144:8 fell below its cutoff height
            u32 : 23;                   // 0x144:9
        };
    }; // 0x144

    nuhspecial_sTcs_a4efc0 special;         // 0x148
    nuhspecial_sTcs_a4efc0 *source_special; // 0x154
    u8 pad158[0xc8];
} PART;

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCN;

struct nuvec_s;
void KillPartsByScene(int);
extern struct PART_s *Part;
extern i32 MAXPARTS;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

void KillPartsByScene(int scene_) {
    NUGSCN *scene = (NUGSCN *)scene_;
    PART *part = (*(PART **)&Part);
    i32 index;
    for (index = 0; index < MAXPARTS; ++index, ++part) {
        if ((part->active & PART_IN_USE) != 0 && part->source_special != NULL && part->special.scene == scene) {
            memset(&part->special, 0, sizeof(part->special));
            part->source_special = NULL;
            part->active &= ~PART_IN_USE;
        }
    }
}

// from saga-pc gameapi/gameliball.cpp
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 g_unk010937f0[8];
void FUN_00a4f030(char);
typedef void (*FUN_00a4f030_fn)(i32 page);
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void edbriStartUsedPages(void) {
    i32 page;
    for (page = 0; page < 8; ++page) {
        if (g_unk010937f0[page]) {
            ((FUN_00a4f030_fn)FUN_00a4f030)(page);
        }
    }
}

void DestroySnakeBody(GAMEOBJECT *object) {
    if (object != NULL && object->snake_body != NULL) {
        memset(object->snake_body, 0, sizeof(*object->snake_body));
        object->snake_body = NULL;
    }
}

// from saga-pc nu2api/cutscene_include.cpp
struct AISYS;
union variptr_u;
struct numtx_sTcs_a5eee0;

typedef struct cut_load_bounds_s {
    // size 0x18
    NUVEC min;
    NUVEC max; // 0xc
} CUT_LOAD_BOUNDS;

typedef struct NUVEC4Tcs_a5eee0 {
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
} NUVEC4Tcs_a5eee0;

struct NUGSCN_sTcs_a5eee0;
struct NUVEC4Tcs_a5eee0;
struct nuhspecial_sTcs_a5eee0;

typedef struct numtx_sTcs_a5eee0 { // size 0x40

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

        NUVEC4Tcs_a5eee0 rows[4];
    }; // 0x00
} NUMTXTcs_a5eee0;

typedef struct nuhspecial_sTcs_a5eee0 nuhspecial_sTcs_a5eee0;

struct nuhspecial_sTcs_a5eee0 {
    // size 0xc
    struct NUGSCN_sTcs_a5eee0 *scene;
    NUMTXTcs_a5eee0 *special;                    // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

#pragma pack(push, 1)
#pragma pack(pop)
struct cut_load_locator_instance_system_s;
struct cut_load_locator_instance_s;
struct instnugcutscene_s;
typedef struct cut_scene_load_s CUT_SCENE_LOAD;
typedef struct cut_load_character_s CUT_LOAD_CHARACTER;
typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;
typedef struct cut_load_locator_s CUT_LOAD_LOCATOR;
typedef struct cut_load_locator_type_s CUT_LOAD_LOCATOR_TYPE;
typedef struct cut_load_locator_system_s CUT_LOAD_LOCATOR_SYSTEM;
struct cut_load_rigid_s;
#define CUTLOC_PERSISTENT 0x20

typedef struct cut_load_locator_s {
    u8 pad00[0x58];
    u8 flags;      // 0x58
    u8 type_index; // 0x59
    u8 pad5a;
    u8 tracks_self; // 0x5b
    u8 pad5c[0x8];
} CUT_LOAD_LOCATOR;

#define CUTLOCATOR_DEBRIS 0x1
#define CUTLOCATOR_FUNCTION 0x2
#define CUTLOCATOR_SFX 0x4
#define CUTLOCATOR_LOOK_AT 0x8
#define CUTLOCATOR_VFX 0x10

typedef struct cut_load_locator_type_s {
    // size 0xc
    char *name;
    u8 flags; // 0x4
    u8 pad05[0x7];
} CUT_LOAD_LOCATOR_TYPE;

typedef struct cut_load_locator_system_s {
    // size 0xc
    CUT_LOAD_LOCATOR *locators;
    CUT_LOAD_LOCATOR_TYPE *types; // 0x4
    u8 count;                     // 0x8
    u8 pad09[0x3];
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_load_rigid_s {
    u8 pad00[0x40];
    char *name;                       // 0x40
    struct NUGSCN_sTcs_a5eee0 *scene; // 0x44
    void *special;                    // 0x48
    u8 pad4c[0x8];

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    u8 flags; // 0x58
    u8 pad59[0x3];
} CUT_LOAD_RIGID;

#define CUTRIGID_VISIBLE 0x1
#define CUTRIGID_INSTANCED 0x2

typedef struct cut_load_rigid_system_s {
    CUT_LOAD_RIGID *rigids; // 0x0
    u16 count;              // 0x4
    u8 pad06[0x2];
} CUT_LOAD_RIGID_SYSTEM;

struct cut_load_character_s {
    u8 pad00[0x40];
    char *name; // 0x40
    u8 pad44[0xc];
    void *model; // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    u8 pad58[0x4];
    u8 flags; // 0x5c
    u8 pad5d[0x7];
};

struct cut_load_character_instance_s {
    // size 0x18
    void *model;
    u8 pad04[0x10];
    u8 flags;             // 0x14
    u8 current_animation; // 0x15
    u8 animation_a;       // 0x16
    u8 pad17;
};

typedef struct cut_load_character_system_s {
    CUT_LOAD_CHARACTER *characters; // 0x0
    u16 count;                      // 0x4
    u8 pad06[0x2];
} CUT_LOAD_CHARACTER_SYSTEM;

typedef struct cut_load_camera_system_s {
    // size 0x24
    i32 count;
    u8 pad04[0x20];
} CUT_LOAD_CAMERA_SYSTEM;

typedef struct cut_load_trigger_system_s {
    i32 count; // 0x0
    u8 pad04[0x4];
} CUT_LOAD_TRIGGER_SYSTEM;

struct cut_scene_load_s {
    u8 pad00[0x10];
    CUT_LOAD_CAMERA_SYSTEM *camera_system;       // 0x10
    CUT_LOAD_RIGID_SYSTEM *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEM *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEM *locator_system;     // 0x1c
    CUT_LOAD_BOUNDS *bounds;                     // 0x20
    CUT_LOAD_TRIGGER_SYSTEM *trigger_system;     // 0x24
    u8 pad28[0x1c];
    struct NUGSCN_sTcs_a5eee0 *scene; // 0x44
    void *extra_scene;                // 0x48
    u8 pad4c[0x10];
};

typedef struct cut_load_camera_state_s {
    // size 0x4
    u8 flags;
    u8 pad01[0x3];
} CUT_LOAD_CAMERA_STATE;

typedef struct cut_load_camera_instance_s {
    u8 pad00[0x4];
    CUT_LOAD_CAMERA_STATE *states; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CAMERA_INSTANCE;

typedef struct cut_load_rigid_instance_s {
    // size 0x10
    nuhspecial_sTcs_a5eee0 special;
    u8 pad0c;
    u8 visible; // 0xd
    u8 pad0e[0x2];
} CUT_LOAD_RIGID_INSTANCE;

typedef struct cut_load_rigid_instance_system_s {
    CUT_LOAD_RIGID_INSTANCE *rigids;
} CUT_LOAD_RIGID_INSTANCE_SYSTEM;

typedef struct cut_load_character_instance_system_s {
    CUT_LOAD_CHARACTER_INSTANCE *characters;
} CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;

typedef struct cut_load_focus_target_s {
    u8 pad00[0x14];
    CUT_LOAD_LOCATOR *self; // 0x14
} CUT_LOAD_FOCUS_TARGET;

typedef struct cut_load_sound_state_s {
    u32 unknown_00[4];
} CUT_LOAD_SOUND_STATE;

typedef struct cut_load_locator_instance_s {
    u8 pad00[0x4];

    union { // size 0x4
        i32 index;
        CUT_LOAD_FOCUS_TARGET *focus;
        CUT_LOAD_SOUND_STATE *sound;
    } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;

typedef struct cut_load_locator_instance_system_s {
    CUT_LOAD_LOCATOR_INSTANCE *locators;
} CUT_LOAD_LOCATOR_INSTANCE_SYSTEM;

typedef struct cut_load_trigger_owner_s {
    u8 pad00[0x8];
    i32 count; // 0x8
    u8 pad0c[0x4];
} CUT_LOAD_TRIGGER_OWNER;

typedef struct cut_load_trigger_state_s {
    u8 pad00[0x4];
} CUT_LOAD_TRIGGER_STATE;

typedef struct cut_load_trigger_instance_s {
    CUT_LOAD_TRIGGER_OWNER *owner;  // 0x0
    CUT_LOAD_TRIGGER_STATE *states; // 0x4
} CUT_LOAD_TRIGGER_INSTANCE;

struct nudisplay_list_s;

struct nuinstance_sTcs_a5eee0;
struct nuspecial_legacy_s;

typedef struct NUGSCN_sTcs_a5eee0 {
    u8 pad00[0x28];
    struct nuspecial_legacy_s *specials; // 0x28
    u8 pad2c[0xe4];
    struct nudisplay_list_s *display_list; // 0x110
    u8 pad114[0xf8];
} NUGSCNTcs_a5eee0;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct nuspecial_legacy_s {
    u8 pad00[0x40];
    struct nuinstance_sTcs_a5eee0 *instance; // 0x40
    char *name;                              // 0x44
    u32 flags;                               // 0x48
} NUSPECIAL_LEGACY;

typedef struct nudisplay_special_s {
    u8 pad00[0xa0];
    NUVEC center; // 0xa0
    u8 padac[0x8];
    char *name; // 0xb4
    u32 flags;  // 0xb8
    u8 padbc[0x14];
} NUDISPLAY_SPECIAL;

typedef struct nuinstance_sTcs_a5eee0 {
    u8 pad00[0x44];

    union { // size 0x4
        u32 flags;

        struct {                        // size 0x4
            u32 visible : 1;            // 0x44:0
            u32 flags_low : 2;          // 0x44:1
            u32 no_visibility_test : 1; // 0x44:3
            u32 flags_high : 28;        // 0x44:4
        };
    }; // 0x44

    u8 pad48[0x8];
} NUINSTANCE;

typedef struct nudisplay_list_s {
    // size 0x90
    const char *name;
    u8 pad04[0x6c];
    NUDISPLAY_SPECIAL *specials; // 0x70

    union { // size 0x4
        u32 render_flags;

        struct {                               // size 0x4
            u32 used_this_frame : 1;           // 0x74:0
            u32 dynamic_used_this_frame : 1;   // 0x74:1 a material of the scene was given dynamic geometry
            u32 scene_used_this_frame : 1;     // 0x74:2 the visible instances were clipped this frame
            u32 sorted_this_frame : 1;         // 0x74:3
            u32 scene_supports_instancing : 1; // 0x74:4
            u32 material_layer_mask : 8;       // 0x74:5
            u32 is_a_clone : 1;                // 0x74:13
            u32 center_extent_bounds : 1;      // 0x74:14 portal boxes hold centre and half extent, not minimum and maximum
            u32 buffer : 1;                    // 0x74:15 index of the material_used and clip_used pair in use
            u32 scene_specials : 1;            // 0x74:16 the specials are not drawn with the scene
        };
    }; // 0x74
    struct NUGSCN_sTcs_a5eee0 *gscene; // 0x78
    u8 pad7c[0x14];
} NUDISPLAY_LIST;

typedef struct instnugcutscene_s {
    u8 pad00[0x8];
    char name[16]; // 0x8
    u8 pad18[0x40];
    CUT_SCENE_LOAD *scene;       // 0x58
    CUT_SCENE_LOAD *saved_scene; // 0x5c
    NUVEC center;                // 0x60
    u8 pad6c[0x1c];
    i32 advancing : 1;            // 0x88
    i32 playing : 1;              // 0x88
    i32 paused : 1;               // 0x88
    i32 loop : 1;                 // 0x88
    i32 ping_pong : 1;            // 0x88
    i32 hold_first_frame : 1;     // 0x88
    i32 auto_start : 1;           // 0x88
    i32 own_matrix : 1;           // 0x88
    i32 clip_bounds : 1;          // 0x88
    i32 clip_radius : 1;          // 0x88
    i32 visible : 1;              // 0x88
    i32 suspended : 1;            // 0x88
    i32 ended : 1;                // 0x88
    i32 repeat_count : 5;         // 0x88
    i32 reversed : 1;             // 0x88
    i32 synchro : 8;              // 0x88
    i32 next_stream_ready : 1;    // 0x88
    i32 active_stream_buffer : 1; // 0x88
    i32 streamed : 1;             // 0x88
    i32 skipping : 1;             // 0x88
    u8 pad8c[0xc];
    f32 rate;                                                    // 0x98
    CUT_LOAD_CAMERA_INSTANCE *camera_instance;                   // 0x9c
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;              // 0xa0
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;      // 0xa4
    struct cut_load_locator_instance_system_s *locator_instance; // 0xa8
    CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;                 // 0xac
    u8 padb0[0x48];
} INSTNUGCUTSCENE;

extern "C" void (*NuCutSceneCharacterCreateData)(CUT_LOAD_CHARACTER *, CUT_LOAD_CHARACTER_INSTANCE *, VARIPTR *);
#pragma pack(push, 1)
#pragma pack(pop)

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_sTcs_a5eee0 *special);

extern "C" void CutSceneLoadDiagnostic(void *unused, ...);
extern "C" void CutSceneMissingObjectDiagnostic(char *format, ...);

static CUT_LOAD_CAMERA_INSTANCE *CutCameraInstanceCreate(CUT_LOAD_CAMERA_SYSTEM *system, VARIPTR *buffer) {
    CUT_LOAD_CAMERA_INSTANCE *instance = NULL;
    if (system != NULL && system->count != 0 && buffer != NULL) {
        buffer->addr = (buffer->addr + 15) & ~15;
        instance = (CUT_LOAD_CAMERA_INSTANCE *)buffer->void_ptr;
        buffer->addr += 16;
        memset(instance, 0, sizeof(*instance));
        buffer->addr = (buffer->addr + 15) & ~15;
        instance->states = (CUT_LOAD_CAMERA_STATE *)buffer->void_ptr;
        buffer->addr += system->count * 4;
        memset(instance->states, 0, system->count * 4);
    }
    return instance;
}

static CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *CutLocatorInstanceCreate(CUT_LOAD_LOCATOR_SYSTEM *system, VARIPTR *buffer) {
    CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance = NULL;
    i32 i;
    if (system != NULL && system->count != 0 && buffer != NULL) {
        buffer->addr = (buffer->addr + 15) & ~15;
        instance = (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)buffer->void_ptr;
        buffer->addr += 4;
        instance->locators = NULL;
        buffer->addr = (buffer->addr + 15) & ~15;
        instance->locators = (CUT_LOAD_LOCATOR_INSTANCE *)buffer->void_ptr;
        buffer->addr += system->count * 8;
        memset(instance->locators, 0, system->count * 8);
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_LOCATOR *locator = &system->locators[i];
            CUT_LOAD_LOCATOR_INSTANCE *target = &instance->locators[i];
            CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
            if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
                if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
                    target->effect.index = -1;
                }
            } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
                /* This type has no per-instance allocation. */
            } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
                target->effect.index = -1;
            } else if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
                buffer->addr = (buffer->addr + 3) & ~3;
                target->effect.focus = (CUT_LOAD_FOCUS_TARGET *)buffer->void_ptr;
                buffer->addr += 24;
                memset(target->effect.focus, 0, sizeof(*target->effect.focus));
                if (locator->tracks_self != 0) {
                    target->effect.focus->self = locator;
                }
            } else if ((type->flags & CUTLOCATOR_SFX) != 0) {
                buffer->addr = (buffer->addr + 15) & ~15;
                target->effect.sound = (CUT_LOAD_SOUND_STATE *)buffer->void_ptr;
                buffer->addr += 16;
                memset(target->effect.sound, 0, sizeof(*target->effect.sound));
            }
        }
    }
    return instance;
}

static CUT_LOAD_RIGID_INSTANCE_SYSTEM *CutRigidInstanceCreate(CUT_SCENE_LOAD *scene, VARIPTR *buffer, NUGSCNTcs_a5eee0 *gscene) {
    CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *instance = NULL;
    i32 i;
    if (system != NULL && system->count != 0 && buffer != NULL) {
        buffer->addr = (buffer->addr + 15) & ~15;
        instance = (CUT_LOAD_RIGID_INSTANCE_SYSTEM *)buffer->void_ptr;
        buffer->addr += 4;
        instance->rigids = NULL;
        buffer->addr = (buffer->addr + 15) & ~15;
        instance->rigids = (CUT_LOAD_RIGID_INSTANCE *)buffer->void_ptr;
        buffer->addr += system->count * 16;
        memset(instance->rigids, 0, system->count * 16);
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_RIGID *rigid = &system->rigids[i];
            CUT_LOAD_RIGID_INSTANCE *target = &instance->rigids[i];
            if (gscene != NULL && gscene != rigid->scene) {
                if (rigid->special != NULL) {
                    NUDISPLAY_LIST *display_list;
                    target->special.scene = gscene;
                    display_list = gscene->display_list;
                    if (display_list != NULL) {
                        i32 index = ((i32)rigid->special - (i32)rigid->scene->display_list->specials) / 0xd0;
                        target->special.display_special = &display_list->specials[index];
                        target->special.special = NULL;
                    } else {
                        i32 index = ((i32)rigid->special - (i32)rigid->scene->specials) / 0x4c;
                        target->special.special = (NUMTXTcs_a5eee0 *)&gscene->specials[index];
                        target->special.display_special = NULL;
                    }
                    if ((rigid->flags & CUTRIGID_INSTANCED) != 0) {
                        target->visible = rigid->flags & CUTRIGID_VISIBLE;
                    }
                } else {
                    CutSceneMissingObjectDiagnostic(rigid->name);
                }
            } else {
                NUGSCNTcs_a5eee0 *owner = rigid->scene;
                target->special.scene = owner;
                if (owner != NULL && owner->display_list != NULL) {
                    target->special.special = NULL;
                    target->special.display_special = (nudisplay_special_s *)rigid->special;
                } else {
                    target->special.special = (NUMTXTcs_a5eee0 *)rigid->special;
                    target->special.display_special = NULL;
                }
            }
        }
    }
    return instance;
}

static CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *CutCharacterInstanceCreate(CUT_SCENE_LOAD *scene, VARIPTR *buffer) {
    CUT_LOAD_CHARACTER_SYSTEM *system = scene->character_system;
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *instance = NULL;
    i32 i;
    if (system != NULL && system->count != 0 && buffer != NULL) {
        buffer->addr = (buffer->addr + 15) & ~15;
        instance = (CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *)buffer->void_ptr;
        buffer->addr += 4;
        instance->characters = NULL;
        buffer->addr = (buffer->addr + 15) & ~15;
        instance->characters = (CUT_LOAD_CHARACTER_INSTANCE *)buffer->void_ptr;
        buffer->addr += system->count * 24;
        memset(instance->characters, 0, system->count * 24);
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_CHARACTER *character = &system->characters[i];
            CUT_LOAD_CHARACTER_INSTANCE *target = &instance->characters[i];
            target->animation_a = 255;
            target->current_animation = 255;
            if ((character->flags & 2) != 0) {
                if (NuCutSceneCharacterCreateData != NULL) {
                    NuCutSceneCharacterCreateData(character, target, buffer);
                }
            } else {
                target->model = character->model;
            }
        }
    }
    return instance;
}

static CUT_LOAD_TRIGGER_INSTANCE *CutTriggerInstanceCreate(CUT_SCENE_LOAD *scene, VARIPTR *buffer, CUT_LOAD_TRIGGER_OWNER *owner) {
    i32 count = scene->trigger_system->count;
    CUT_LOAD_TRIGGER_INSTANCE *instance;
    buffer->addr = (buffer->addr + 15) & ~15;
    instance = (CUT_LOAD_TRIGGER_INSTANCE *)buffer->void_ptr;
    buffer->addr += 8;
    memset(instance, 0, sizeof(*instance));
    instance->owner = owner;
    instance->states = (CUT_LOAD_TRIGGER_STATE *)buffer->void_ptr;
    buffer->addr += count * sizeof(CUT_LOAD_TRIGGER_STATE);
    memset(instance->states, 0, count * sizeof(CUT_LOAD_TRIGGER_STATE));
    return instance;
}

extern "C" void CutSceneCreateContents(VARIPTR *buffer, char *name, INSTNUGCUTSCENE *instance, CUT_SCENE_LOAD *scene,
                                       NUGSCNTcs_a5eee0 *gscene, CUT_LOAD_TRIGGER_OWNER *extra_scene, VARIPTR *end) {
    if (scene != NULL) {
        instance->scene = scene;
        instance->saved_scene = scene;
        if (name != NULL) {
            sprintf(instance->name, name);
        }
        if (scene->camera_system != NULL) {
            instance->camera_instance = CutCameraInstanceCreate(scene->camera_system, buffer);
        }
        if (scene->rigid_system != NULL) {
            instance->rigid_instance = CutRigidInstanceCreate(scene, buffer, gscene);
        }
        if (scene->character_system != NULL) {
            instance->character_instance = CutCharacterInstanceCreate(scene, buffer);
        }
        if (scene->locator_system != NULL) {
            instance->locator_instance = CutLocatorInstanceCreate(scene->locator_system, buffer);
        }
        if (scene->trigger_system != NULL && extra_scene != NULL) {
            instance->trigger_instance = CutTriggerInstanceCreate(scene, buffer, extra_scene);
        }
        if (instance->scene->bounds != NULL) {
            instance->center.x = (f32)((instance->scene->bounds->min.x + instance->scene->bounds->max.x) * 0.5);
            instance->center.y = (f32)((instance->scene->bounds->min.y + instance->scene->bounds->max.y) * 0.5);
            instance->center.z = (f32)((instance->scene->bounds->min.z + instance->scene->bounds->max.z) * 0.5);
        } else {
            instance->center.x = 0.0f;
            instance->center.y = 0.0f;
            instance->center.z = 0.0f;
        }
        instance->rate = 1.0f;
        if (end != NULL && buffer->addr > end->addr) {
            ((void (*)(void))CutSceneLoadDiagnostic)();
        }
    }
}

// from saga legoapi/render/fx/parts.cpp
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, NUVEC *position, i32 count) {
    AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
}

i32 CreateScaledEffect(i32 effect_index, f32 requested_scale);

void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position, NUVEC *orientation, NUVEC *momentum, i32 count, f32 scale);

void AddFiniteShotDebrisEffectUserData(i32 *handle, i32 effect, NUVEC *position, i32 count, void *user_data);

// from lij1 gameapi/unk_0057a8f0.cpp
struct PARTTYPE_s {
    u8 pad00[0xb2];
    i8 page; // 0xb2
    u8 padb3[0x109];
};

extern PARTTYPE_s part_types[128];
extern i32 g_unk0109b3bc;
extern i32 part_emits_used;
extern i32 g_unk010937f0[8];
extern i32 edpart_page_stop[8];
extern i32 g_unk010763f8[32];
extern i32 g_unk01093f60[32];

struct PARTEMIT_s {
    u8 pad00[0x26];
    char page; // 0x26
    u8 pad27[0xc9];
};

extern PARTEMIT_s part_slots[40];
void KillPartsByScene(void *scene);
void KillPartsByScene(i32 a);

void FUN_00a4f030(char page) {
    i32 pg = page;
    if (edpart_page_stop[pg] != 0) {
        edpart_page_stop[pg] = 0;
    }
    char *p = (char *)part_types;
    while ((i32)p < (i32)&part_types[128]) {
        if (p[0xba] == page && p[0] != 0) {
            p[0] = 0;
            *(i16 *)(p + 0x90) = -1;
            g_unk0109b3bc--;
        }
        p += 0x1bc;
    }
    char *s = (char *)part_slots;
    while ((i32)s < (i32)&part_slots[40]) {
        if (s[0x26] == page && *(i32 *)s != -1) {
            *(i32 *)s = -1;
            part_emits_used--;
        }
        s += 0xf0;
    }
    for (i32 i = 0; i < 32; i++) {
        if (g_unk010763f8[i] == pg) {
            KillPartsByScene(g_unk01093f60[i]);
            g_unk01093f60[i] = 0;
            g_unk010763f8[i] = -1;
        }
    }
    g_unk010937f0[pg] = 0;
}
