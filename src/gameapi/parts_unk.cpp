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

void DestroySnakeBody(GAMEOBJECT *object) {
    if (object != NULL && object->snake_body != NULL) {
        memset(object->snake_body, 0, sizeof(*object->snake_body));
        object->snake_body = NULL;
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
