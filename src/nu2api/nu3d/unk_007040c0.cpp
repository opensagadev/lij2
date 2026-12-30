// from lb1 nu2api/nu3d/unk_007040c0.cpp

#include "../../batman/pcsettings_unk.h"
#include "../nucore/nuapi_unk.h"
#include "nurndrlibscene.h"
#include "pc/pc_types.h"
#include <stdlib.h>
#include <string.h>

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nuthread.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nuplane.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec.h"
#include "nu3d_types.h"
#include "nucamera.h"
#include "nudisplaylist_unk.h"
#include "pc/devicestatecache_unk.h"

u16 PostShadowCubeFaceIndices[6][4] = {{0, 1, 2, 3}, {3, 2, 6, 7}, {7, 6, 5, 4}, {4, 5, 1}, {1, 5, 6, 2}, {4, 0, 3, 7}};
u16 cubeEdgeIndices[12][2] = {{0, 1}, {1, 2}, {2, 3}, {3}, {4, 5}, {5, 6}, {6, 7}, {7, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
i32 cubeEdgeTopologies[12][2] = {{3}, {4}, {1}, {5}, {2, 3}, {2, 4}, {2, 1}, {2, 5}, {5, 3}, {3, 4}, {4, 1}, {1, 5}};
NUMTX g_unk00898390 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
i32 g_unk009a2348 = 10;
struct numtl_s *g_unk029f3e60 = 0;
struct numtl_s *g_unk029f3e64 = 0;
struct numtl_s *g_unk029f3e68 = 0;
struct numtl_s *g_unk029f3e6c = 0;

extern f32 PostShadowPlaneExtrusion;

static void OccluderVecSub(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

// saga-pc's VuVec
struct __declspec(align(16)) NUVEC4 {
    union {
        struct {
            f32 x, y, z;
        };

        NUVEC xyz;
    };

    f32 w;

    NUVEC4() {
    }

    NUVEC4(f32 x, f32 y, f32 z, f32 w);
    f32 Dot(const NUVEC4 &o) const;
    void Cross(const NUVEC4 &a, const NUVEC4 &b);

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }

    NUVEC4 &Set(const NUVEC4 &v) {
        SetXYZW(v.x, v.y, v.z, v.w);
        return *this;
    }

    NUVEC4 operator-(const NUVEC4 &o) const {
        NUVEC4 difference;
        OccluderVecSub(difference.xyz, xyz, o.xyz);
        return difference;
    }

    NUVEC4 operator+(const NUVEC4 &o) const {
        NUVEC4 result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    NUVEC4 operator-() const {
        NUVEC4 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        result.w = 1.0f;
        return result;
    }
};

struct nuvec4_s {
    f32 x, y, z, w;
};
struct nuvec_s;
struct numtx_s;
void NuVec4MtxTransform(nuvec4_s *out, const nuvec_s *v, const numtx_s *m);

struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuSSAOFilterGen : NuPostFilterGen {
    NuSSAOFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
};

NuSSAOFilterGen::NuSSAOFilterGen() {
}

struct Obj_007040d0 {
    char pad0[0x10];
    i32 v;
};

extern NuPostFilterGen *g_unk029f3e1c;

struct Unk_007041d0_s {
    u8 unk_00[0xc];
    i32 value; // 0xc
    i32 Get();
};

i32 Unk_007041d0_s::Get() {
    return value;
}

struct Unk_007041e0_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

i32 Unk_007041e0_s::Get() {
    return value;
}

struct Unk_007041f0_s {
    u8 unk_00[0x14];
    u8 value; // 0x14
    u8 Get();
};

u8 Unk_007041f0_s::Get() {
    return value;
}

struct Unk_00704200_s {
    u8 value; // 0x0
    u8 Get();
};

u8 Unk_00704200_s::Get() {
    return value;
}

struct Unk_00704260_s {
    u8 unk_00[0x1];
    u8 value; // 0x1
    void Set(u8 v);
};

void Unk_00704260_s::Set(u8 v) {
    value = v;
}

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OccluderSet { // size 0xa0
    OccluderSet();
    ~OccluderSet();
    static struct numtl_s *ms_pZOnlyMtl3D;
    static struct numtl_s *ms_pZOnlyMtl2D;
    static struct numtl_s *ms_pAlphaMtl2D;
    void Init(u32, VARIPTR *, VARIPTR);
    struct PC_OCCLUDER_RECORD *occluders; // 0x00
    u32 *indices;                         // 0x04
    u32 capacity;                         // 0x08
    u32 count;                            // 0x0c
    u32 valid_count;                      // 0x10
    bool queries_prepared;                // 0x14
    u8 unknown_15[11];                    // 0x15
    NUMTX projection_matrix;              // 0x20
    NUMTX query_matrix;                   // 0x60
    bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
    void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
    void RenderOccluders(bool) const;
    void OnCameraSet();
    bool IsOccludedSphere(const NUVEC *, f32);
    void PrepareForQueries(const NUMTX *, const NUMTX *);
    static i32 SortByDepth(const void *, const void *);
    u32 GetCount();
    u32 GetCapacity();
    bool QueriesPrepared();
    void ResetQueries();
    void Clear();
};

OccluderSet::OccluderSet() : occluders(0), indices(0), capacity(0), count(0), valid_count(0) {
}

OccluderSet::~OccluderSet() {
}

struct PC_OCCLUDER_RECORD { // size 0xa0
    NUVEC4 vertices[4];     // 0x00
    NUVEC4 transformed[4];  // 0x40
    f32 min_x;              // 0x80
    f32 max_x;              // 0x84
    f32 min_y;              // 0x88
    f32 max_y;              // 0x8c
    f32 min_depth;          // 0x90
    f32 depth;              // 0x94
    u8 unknown_98[8];       // 0x98
};

static inline void OccluderVertexSet(NUVEC4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void OccluderSet::Clear() {
    count = 0;
    valid_count = 0;
    queries_prepared = false;
}

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OcclusionManager { // size 0x170
    OcclusionManager();
    ~OcclusionManager();
    void Init(u32, VARIPTR *, VARIPTR);
    bool initialized;              // 0x000
    bool enabled;                  // 0x001
    u8 unknown_02[14];             // 0x002
    OccluderSet sets[2];           // 0x010
    OccluderSet *building_set;     // 0x150
    OccluderSet *current_set;      // 0x154
    f32 occluder_dot_threshold;    // 0x158
    f32 occluder_screen_threshold; // 0x15c
    u32 occluded_count;            // 0x160
    u32 query_count;               // 0x164
    u8 unknown_168[8];             // 0x168
    bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
    bool IsOccludedSphere(const NUVEC *, f32);
    void EndFrame();
    void BeginFrame();
    void OnCameraSet();
    void RenderZPass() const;
    void RenderStats() const;
    void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
    void AddOccluder(const NUVEC *, f32);
    void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
    bool IsInitialized();
    bool IsActive();
    void SetOccluderDotThreshold(f32 threshold);
    void SetOccluderScreenThreshold(f32 threshold);
    OccluderSet *GetCurrentSet();
    void SetEnabled(bool value);
    void FUN_0063ab10();
};

extern OcclusionManager g_OcclusionManager;

struct Cam00705500 {
    i32 f0;
    u8 b4, b5, b6;
    char pad7[0x30 - 7];
    f32 f30, f34, f38, f3c, f40;
    char pad44[0x54 - 0x44];
    f32 f54, f58, f5c;
    char pad60[0x160 - 0x60];
    f32 f160, f164, f168, f16c, f170, f174;
    char pad178[0x1260 - 0x178];
    i32 f1260;
    char pad1264[0x12e0 - 0x1264];
    i32 f12e0, f12e4;
    void Init();
};

struct Unk63dc90Obj {
    void SetParam(i32 parameter, f32 value);
};

extern UnkAnimSceneList PCDisplaySceneList;

extern i32 g_unk029ee87c;

struct DLVertexGroupCursor;
extern DLVertexGroupCursor *NuDisplayListStreamCursor;

// Display list item helpers (saga-pc nu2api/nu3d_includes.cpp). The
// Unk_InlineUser functions keep them alive and static until their callers are
// in this file.
struct DlItem {
    u8 type;      // 0x0
    u8 id;        // 0x1
    u8 pad_02[2]; // 0x2
    void *next;   // 0x4
};

static __declspec(noinline) void Nu3dIncludesItemSetNext(DlItem *item, void *next) {
    item->next = next;
}

void Unk_InlineUser_00705060(DlItem *item, void *next) {
    Nu3dIncludesItemSetNext(item, next);
}

static __declspec(noinline) void *Unk_00705070(DlItem *item) {
    return item->next;
}

void *Unk_InlineUser_00705070(DlItem *item) {
    return Unk_00705070(item);
}

static __declspec(noinline) void Unk_00705080(DlItem *item) {
    item->id = 3;
}

void Unk_InlineUser_00705080(DlItem *item) {
    Unk_00705080(item);
}

static __declspec(noinline) void Unk_00705090(DlItem *item) {
    item->id = 0;
}

void Unk_InlineUser_00705090(DlItem *item) {
    Unk_00705090(item);
}

static __declspec(noinline) void Unk_007050a0(DlItem *item) {
    item->id = 1;
}

void Unk_InlineUser_007050a0(DlItem *item) {
    Unk_007050a0(item);
}

static __declspec(noinline) void Unk_007050b0(DlItem *item) {
    item->id = 4;
}

void Unk_InlineUser_007050b0(DlItem *item) {
    Unk_007050b0(item);
}

static __declspec(noinline) void Unk_007050c0(DlItem *item, u8 mode) {
    switch (mode) {
        case 3:
            item->id = 3;
            break;
        case 0:
            item->id = 0;
            break;
        case 1:
            item->id = 1;
            break;
        case 4:
            item->id = 4;
            break;
    }
}

void Unk_InlineUser_007050c0(DlItem *item, u8 mode) {
    Unk_007050c0(item, mode);
}

struct DlCursor_00705100 {
    u8 pad_00[0x24];
    char *current; // 0x24
};

static __declspec(noinline) DlItem *Unk_00705100(DlCursor_00705100 *list, u8 type, void *next) {
    ((DlItem *)list->current)->type = type;
    ((DlItem *)list->current)->id = 3;
    ((DlItem *)list->current)->next = next;
    list->current += 0x10;
    return (DlItem *)(list->current - 0x10);
}

DlItem *Unk_InlineUser_00705100(DlCursor_00705100 *list, u8 type, void *next) {
    return Unk_00705100(list, type, next);
}

static __declspec(noinline) void Unk_00705130(DlItem *item, u8 type, u8 mode, void *next) {
    item->type = type;
    item->next = next;
    switch (mode) {
        case 3:
            item->id = 3;
            break;
        case 0:
            item->id = 0;
            break;
        case 1:
            item->id = 1;
            break;
        case 4:
            item->id = 4;
            break;
    }
}

void Unk_InlineUser_00705130(DlItem *item, u8 type, u8 mode, void *next) {
    Unk_00705130(item, type, mode, next);
}

__declspec(noinline) static void Nu3dIncludesAddMaterialState(DlItem *item, void *material);

static __declspec(noinline) void Unk_00705180(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

void Unk_InlineUser_00705180(DlItem *item) {
    Unk_00705180(item);
}

static __declspec(noinline) void Unk_00705190(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

void Unk_InlineUser_00705190(DlItem *item) {
    Unk_00705190(item);
}

static void Nu3dIncludesAddMaterialState(DlItem *item, void *material) {
    item->type = 0x80;
    item->next = material;
    item->id = 3;
}

void Unk_InlineUser_007051a0(DlItem *item, void *material) {
    Nu3dIncludesAddMaterialState(item, material);
}

static __declspec(noinline) void Unk_007051b0(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

void Unk_InlineUser_007051b0(DlItem *item) {
    Unk_007051b0(item);
}

static __declspec(noinline) void Unk_007051c0(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

void Unk_InlineUser_007051c0(DlItem *item) {
    Unk_007051c0(item);
}

static inline f32 PlnDot(const NUVEC *left, const NUVEC *right) {
    return left->x * right->x + left->y * right->y + left->z * right->z;
}

struct Unk_00705380_s {
    u8 unk_00[4];
    u8 value; // 0x4
};

typedef struct Unk_007053a0_s {
    u8 unk_00[0x1260];
    i32 value; // 0x1260
} Unk_007053a0_t;

// Lives in gameapi/lighting_unk.cpp.
struct Light63dba0 {
    void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

struct Unk_007053e0_s {
    u8 unk_000[0x268];
    u32 flags : 4; // 0x268
};

struct Unk_007053e0_entry {
    i32 value_404;
    i32 value_408;
    u8 unk_40c[0x2d0 - 8];
};

struct Unk_007053e0_owner {
    u8 unk_000[0x404];
    Unk_007053e0_entry entries[1]; // 0x404
};

struct NuPostFilterParams_fee10 {
    f32 Get(i32 which);
};

typedef struct Unk_007054b0_s {
    u8 unk_00[0x12e0];
    i32 value; // 0x12e0
} Unk_007054b0_t;

struct Unk007054d0 {
    ~Unk007054d0();
};

Unk007054d0::~Unk007054d0() {
}

// The explicit destructor call that leaves the deleting destructor above.
void Unk_InlineUser_007054d0(Unk007054d0 *p) {
    p->~Unk007054d0();
}

struct Unk_007054f0_s {
    Unk_007054f0_s *Get();
};

Unk_007054f0_s *Unk_007054f0_s::Get() {
    return this;
}

void Cam00705500::Init() {
    f30 = 1.0f;
    f0 = 0;
    f34 = 2.0f;
    b4 = 0;
    b5 = 1;
    f38 = 60.0f;
    b6 = 0;
    f1260 = 0;
    f12e0 = 0;
    f12e4 = 0;
    f40 = 1.0f;
    f3c = 1.0f;
    f54 = 0.0f;
    f5c = 0.0f;
    f58 = 1.0f;
    f164 = 100.0f;
    f168 = 0.0f;
    f160 = 0.8f;
    f16c = 0.0f;
    f170 = 100.0f;
    f174 = 110.0f;
}

// LB1 layout, from tools/disasm.py of 0x7055c0: groups start at 0x180, stride
// 0x2d0.
struct PcFrustumGroup07055c0 {
    u8 unknown_0000[0x180];
    NUPLANE planes[12]; // 0x180
    i32 plane_count;    // 0x240
    u8 unknown_0244[0x8c];
};

class PCFrustumClipSet {
  public:
    u8 unknown_0000[0x180];
    PcFrustumGroup07055c0 first_group; // 0x180
    bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

struct PlaneDotPoint {
    f32 x, y, z, w;
};

static inline f32 PlaneDot(const NUPLANE *plane, PlaneDotPoint p) {
    f32 y = p.y;
    return plane->a * p.x + plane->b * y + plane->c * p.z;
}

struct DynLight : Cam00705500 {
    char padx[0x12f0 - sizeof(Cam00705500)];
};

extern unsigned char g_dynamicLightUsed[20];
struct NuDynamicLight;
extern NuDynamicLight g_dynamicLights[20];

bool PCFrustumClipSet::TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index) {
    PcFrustumGroup07055c0 *group = &first_group + group_index;
    NUVEC4 corners[8];
    corners[0].x = minimum->x;
    corners[0].y = minimum->y;
    corners[0].z = minimum->z;
    corners[1].x = minimum->x;
    corners[1].y = maximum->y;
    corners[1].z = minimum->z;
    corners[2].x = maximum->x;
    corners[2].y = maximum->y;
    corners[2].z = minimum->z;
    corners[3].x = maximum->x;
    corners[3].y = minimum->y;
    corners[3].z = minimum->z;
    corners[4].x = minimum->x;
    corners[4].y = minimum->y;
    corners[4].z = maximum->z;
    corners[5].x = minimum->x;
    corners[5].y = maximum->y;
    corners[5].z = maximum->z;
    corners[6].x = maximum->x;
    corners[6].y = maximum->y;
    corners[6].z = maximum->z;
    corners[7].x = maximum->x;
    corners[7].y = minimum->y;
    corners[7].z = maximum->z;
    for (i32 plane_index = 0; plane_index < group->plane_count; ++plane_index) {
        const NUPLANE *plane = &group->planes[plane_index];
        i32 corner_index;
        for (corner_index = 0; corner_index < 8; ++corner_index) {
            f32 distance = PlaneDot(plane, *(PlaneDotPoint *)&corners[corner_index]);
            distance += plane->d;
            if (distance > 0.0f) {
                break;
            }
        }
        if (corner_index == 8) {
            return false;
        }
    }
    return true;
}

static inline void NuVec4Transform(NUVEC4 *out, const NUVEC4 *in, const NUMTX *matrix) {
    out->x = in->y * matrix->m10 + in->x * matrix->m00 + matrix->m20 * in->z + matrix->m30;
    out->y = in->y * matrix->m11 + matrix->m01 * in->x + in->z * matrix->m21 + matrix->m31;
    out->z = in->y * matrix->m12 + matrix->m02 * in->x + in->z * matrix->m22 + matrix->m32;
    out->w = in->y * matrix->m13 + matrix->m03 * in->x + in->z * matrix->m23 + matrix->m33;
}

extern f32 PostShadowSymmetricCorners[8][4];
extern f32 PostShadowPositiveCorners[8][4];

static inline void PostShadowDivide(NUVEC4 &v, f32 d) {
    f32 inverse = 1.0f / d;
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

// Register helper (eax source, ecx destination); its single caller is the
// frustum cube below.
static __declspec(noinline) void NuMtxCopyRaw(NUMTX *destination, const NUMTX *source) {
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

// Leaves w unwritten, and the copy below takes that word too.
static inline NUVEC4 operator*(f32 scale, const NUVEC4 &v) {
    NUVEC4 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

static inline f32 NuGeometryVecDot(const NUVEC *a, const NUVEC *b) {
    return a->y * b->y + a->x * b->x + a->z * b->z;
}

static inline f32 SscLenSq(const nuvec_s &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline void SscAdd(nuvec_s &o, const nuvec_s &a, const nuvec_s &b) {
    o.x = a.x + b.x;
    o.y = a.y + b.y;
    o.z = a.z + b.z;
}

static inline void SscScale(nuvec_s &o, const nuvec_s &v, f32 s) {
    o.x = v.x * s;
    o.y = v.y * s;
    o.z = v.z * s;
}

static inline f32 SscDot(const nuvec_s &a, const nuvec_s &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline void SscSub(nuvec_s &o, const nuvec_s &a, const nuvec_s &b) {
    o.x = a.x - b.x;
    o.y = a.y - b.y;
    o.z = a.z - b.z;
}

static i32 ShadowSegmentClip(const nuvec_s *start, const nuvec_s *end, const nuvec_s *point, f32 radius0, f32 radius1) {
    __declspec(align(16)) nuvec_s segment;
    nuvec_s delta;
    SscSub(segment, *end, *start);
    f32 length = SscLenSq(segment);
    SscSub(delta, *point, *start);
    f32 dot = SscDot(segment, delta);
    f32 inverse = 1.0f / length;
    f32 projection = inverse * dot;
    projection *= projection > 0.0f;
    projection = (projection > 1.0f) + projection * (projection <= 1.0f);
    f32 distance = SscLenSq(delta);
    distance = distance + length * projection * projection - dot * 2.0f * projection;
    f64 sum = (f64)radius0 + radius1;
    if (distance > (f32)(sum * sum)) {
        return 0;
    }
    f64 difference = (f64)radius0 - radius1;
    f32 difference_squared = difference * difference;
    return difference_squared > distance ? 1 : 2;
}

struct Unk00706b80Set { // stride 0x2d0
    nuvec_s endpoint0;  // 0x00
    f32 w0;
    nuvec_s endpoint1; // 0x10
    f32 w1;
    f32 shadow_radius; // 0x20
    u8 unknown_24[0x2d0 - 0x24];
};

class Unk00706b80Light {
  public:
    u8 unknown_0000[0x3e0];
    Unk00706b80Set sets[1]; // 0x3e0
    i32 TestSphere(const nuvec_s *center, f32 radius, i32 set);
};

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

struct Unk706c90Light {
    f32 m[4][4];
    f32 a[4];
    f32 b[4];
    f32 c[4];
};

struct Unk706c90 {
    char pad0[0x15c];
    Unk706c90Light lights[8];
};

struct UnkGraphicsRenderTexture;
struct PCEffectTexView;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

struct Unk006fe540Shaders {
    IDirect3DVertexShader9 *vertex;
    IDirect3DPixelShader9 *pixel;
};

extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives
// FUN_00706d40 its register convention.
static void Nu3dSetShaders(Unk006fe540Shaders *shaders) {
    if (shaders != 0) {
        if (g_nutex_029dcbec != shaders->vertex) {
            PCDeviceSetVertexShader(shaders->vertex);
            g_nutex_029dcbec = shaders->vertex;
        }
        if (g_nutex_029dcbf0 != shaders->pixel) {
            PCDeviceSetPixelShader(shaders->pixel);
            g_nutex_029dcbf0 = shaders->pixel;
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029dcbec = 0;
        g_nutex_029dcbf0 = 0;
    }
}

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
void FUN_00692d70(i32 a, i32 b, i32 c, i32 d);
void FUN_006ea560(char flag);
void FUN_006e84c0(char flag);
void FUN_006e84e0(i32 a, f32 x, f32 y, f32 z, f32 w, bool b);

extern u8 PCDeviceStateCacheEnabled;
extern i32 PCDeviceSamplerInvalidation[][2];
extern PCEffectTexView *g_unk029dcc0c;
extern Unk006fe540Shaders *g_unk029f3e50;
extern Unk006fe540Shaders *g_unk029f3e90;
extern Unk006fe540Shaders *g_unk029f3e94;

static void Unk_BindSampled706d40(PCEffectTexView *tex, u32 stage) {
    if (tex != 0) {
        u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
        if (PCDeviceSamplerInvalidation[stage][0] != (i32)s[0] || PCDeviceSamplerInvalidation[stage][1] != (i32)s[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex));
        }
    }
    PCGraphicsBindEffectTexture(tex, stage);
}

struct Unk706d40Light {
    i32 type; // 0x0
    u32 pad4[1];
    f32 f08, f0c, f10;
    u32 pad14[(0x44 - 0x14) / 4];
    f32 f44, f48, f4c, f50;
    u32 pad54[1];
    f32 f58;
    u32 pad5c[(0xb4 - 0x5c) / 4];
    f32 fb4;
};

struct Unk707da0Mtx {
    f32 f[16];
};

void NuMtxSetIdentity(numtx_s *m);
void NuMtxInv(numtx_s *m, numtx_s *m0);

void NuMtxTranspose(numtx_s *m, numtx_s *m0);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
numtx_s *NuMtxMulH(numtx_s *out, const numtx_s *a, const numtx_s *b);
void NuMtxInvH(numtx_s *mi, const numtx_s *m0);

// Views of the light and of the shader-constant block this fills.
struct Unk707840Face {
    Unk707da0Mtx m; // 0x0
    u8 pad40[0xc0 - 0x40];
    f32 f0c0;
    f32 f0c4;
    u8 pad0c8[0x2d0 - 0xc8];
};

struct Unk707840Light {
    i32 type; // 0x0
    u8 pad4;
    u8 f05;
    u8 pad6[0x60 - 6];
    Unk707da0Mtx m60;
    u8 pada0[0xe0 - 0xa0];
    Unk707da0Mtx me0;
    u8 pad120[0x160 - 0x120];
    f32 f160;
    f32 f164;
    f32 f168;
    f32 f16c;
    f32 f170;
    f32 f174;
    u8 pad178[8];
    Unk707840Face faces[5]; // 0x180
    u8 padf90[0x1268 - 0xf90];
    f32 f1268;
};

struct Unk707840View {
    u8 pad0[0x10];
    Unk707da0Mtx m10;
    Unk707da0Mtx m50;
};

struct Unk707840Entry {
    Unk707da0Mtx m;
    f32 a[4];
    f32 b[4];
    f32 c[4];
};

struct Unk707840Dest {
    u8 pad0[0x20];
    f32 f20, f24, f28, f2c;
    u8 pad30[0x40 - 0x30];
    f32 f40, f44;
    u8 pad48[4];
    f32 f4c;
    u8 pad50[0x124 - 0x50];
    i32 count;
    Unk707840View **views;
    f32 f12c, f130, f134, f138;
    f32 f13c;
    f32 f140, f144;
    f32 f148;
    f32 f14c, f150, f154, f158;
    Unk707840Entry entries[1]; // 0x15c
};

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);

class CD3DCore {
  public:
    void FUN_0052b370(char flag);
    void FUN_0052b3f0(char flag);
    void FUN_0052bb00(char a, char b, i32 mode);
};
struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;
extern i32 PCDeviceHardwareVertexProcessingPC;
struct NuTexMat16;
extern NuTexMat16 g_unk00b08080;

struct Unk7150Shaders {
    IDirect3DVertexShader9 *vs;
    IDirect3DPixelShader9 *ps;
};

struct Unk7150Ctl {
    i32 mode; // 0x0: 1 or 2
    u8 pad4[4];
    f32 f8, fc, f10;
    u8 pad14[0x40 - 0x14];
    f32 f40, f44, f48;
    u8 pad4c[0x58 - 0x4c];
    Unk707da0Mtx m58;
    u8 pad98[0xac - 0x98];
    f32 fac;
};

static void Unk7150BindShaders(Unk7150Shaders *s) {
    if (s != 0) {
        if (g_nutex_029dcbec != s->vs) {
            PCDeviceSetVertexShader(s->vs);
            g_nutex_029dcbec = s->vs;
        }
        if (g_nutex_029dcbf0 != s->ps) {
            PCDeviceSetPixelShader(s->ps);
            g_nutex_029dcbf0 = s->ps;
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029dcbec = 0;
        g_nutex_029dcbf0 = 0;
    }
}

static void FUN_00707840(Unk707840Dest *dest, Unk707840Light *light, i32 face) {
    Unk707da0Mtx inv;
    Unk707da0Mtx tmp;
    Unk707da0Mtx bias;
    i32 i;
    NUVEC *dir;
    f32 far_plane;
    Unk707840Face *src;
    if (light->type == 0) {
        NuMtxInv((numtx_s *)&inv, (numtx_s *)&light->me0);
        dest->f12c = 0.0f;
        dir = (NUVEC *)&dest->f12c;
        dest->f130 = 0.0f;
        dest->f134 = -1.0f;
        dest->f138 = 0.0f;
        NuVecMtxRotate(dir, dir, (numtx_s *)&inv);
        NuVecMtxRotate(dir, dir, (numtx_s *)&light->m60);
        NuVecNorm(dir, dir);
    } else {
        struct V4 {
            f32 x, y, z, w;
        };

        *(V4 *)&dest->f12c = *(V4 *)&dest->f20;
    }
    // Both arms are the same in the original: the flag is still tested.
    if (light->f05) {
        dest->f13c = light->f160;
    } else {
        dest->f13c = light->f160;
    }
    dest->f140 = light->f164 > 0.0f ? 1.0f / light->f164 : 0.0f;
    dest->f144 = 1.0f - light->f168;
    dest->f148 = light->f16c;
    far_plane = dest->count == 1 ? 1000.0f : light->f1268;
    dest->f14c = far_plane;
    dest->f150 = dest->f40;
    dest->f154 = 1.0f / (dest->f44 - dest->f40);
    dest->f158 = dest->f4c;
    bias.f[0] = 0.5f;
    bias.f[1] = 0.0f;
    bias.f[2] = 0.0f;
    bias.f[3] = 0.0f;
    bias.f[4] = 0.0f;
    bias.f[5] = -0.5f;
    bias.f[6] = 0.0f;
    bias.f[7] = 0.0f;
    bias.f[8] = 0.0f;
    bias.f[9] = 0.0f;
    bias.f[10] = 0.5f;
    bias.f[11] = 0.0f;
    bias.f[12] = 0.5f;
    bias.f[13] = 0.5f;
    bias.f[14] = 0.5f;
    bias.f[15] = 1.0f;
    for (i = 0; i < dest->count; i++) {
        Unk707840View *view = dest->views[i];
        src = light->type == 1 ? &light->faces[face] : &light->faces[i];
        NuMtxInv((numtx_s *)&tmp, (numtx_s *)&src->m);
        NuMtxTranspose((numtx_s *)&dest->entries[i].m, (numtx_s *)&view->m50);
        NuMtxMulH((NUMTX *)&inv, (const NUMTX *)&tmp, (const NUMTX *)&view->m10);
        NuMtxMulH((NUMTX *)&inv, (const NUMTX *)&inv, (const NUMTX *)&bias);
        NuMtxInvH((numtx_s *)&inv, (const numtx_s *)&inv);
        dest->entries[i].a[0] = inv.f[2];
        dest->entries[i].a[1] = inv.f[6];
        dest->entries[i].a[2] = inv.f[10];
        dest->entries[i].a[3] = inv.f[14];
        dest->entries[i].b[0] = inv.f[3];
        dest->entries[i].b[1] = inv.f[7];
        dest->entries[i].b[2] = inv.f[11];
        dest->entries[i].b[3] = inv.f[15];
        dest->entries[i].c[0] = src->f0c0;
        dest->entries[i].c[1] = 1.0f - src->f0c4;
        dest->entries[i].c[2] = light->f170;
        dest->entries[i].c[3] = 1.0f / (light->f174 - light->f170);
    }
}

// Keeps FUN_00707840 alive and static until its caller (0x739020) is in this
// file.
void Unk_InlineUser_00707840(Unk707840Light *light, Unk707840Dest *dest, i32 face) {
    FUN_00707840(dest, light, face);
    FUN_00707840(dest, light, -1);
}

struct VuVec00707bc0 {
    f32 x, y, z, w;

    VuVec00707bc0() {
    }

    VuVec00707bc0(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

static __declspec(noinline) NUMTX *Unk_00707b20(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
    NuMtxMulH(dst, a, b);
    return dst;
}

NUMTX *Unk_InlineUser_00707b20(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
    return Unk_00707b20(dst, a, b);
}

static __declspec(noinline) NUVEC *Unk_00707b30(NUVEC *out, NUVEC *v, NUMTX *m) {
    NuVecMtxTransformH(out, v, m);
    return out;
}

NUVEC *Unk_InlineUser_00707b30(NUVEC *out, NUVEC *v, NUMTX *m) {
    return Unk_00707b30(out, v, m);
}

static __declspec(noinline) Unk707da0Mtx *Unk_00707b40(Unk707da0Mtx *mi, Unk707da0Mtx *m0) {
    NuMtxInvH((numtx_s *)mi, (const numtx_s *)m0);
    return mi;
}

Unk707da0Mtx *Unk_InlineUser_00707b40(Unk707da0Mtx *mi, Unk707da0Mtx *m0) {
    return Unk_00707b40(mi, m0);
}

static __declspec(noinline) Unk707da0Mtx *Unk_00707b50(Unk707da0Mtx *m, Unk707da0Mtx *m0) {
    NuMtxInv((numtx_s *)m, (numtx_s *)m0);
    return m;
}

Unk707da0Mtx *Unk_InlineUser_00707b50(Unk707da0Mtx *m, Unk707da0Mtx *m0) {
    return Unk_00707b50(m, m0);
}

void Unk_0063a100(void) {
}

static __declspec(noinline) NUVEC *Unk_00707b70(NUVEC *out, NUVEC *v) {
    NuVecNeg(out, v);
    return out;
}

NUVEC *Unk_InlineUser_00707b70(NUVEC *out, NUVEC *v) {
    return Unk_00707b70(out, v);
}

static __declspec(noinline) NUVEC *Unk_00707b80(NUVEC *out, NUVEC *v) {
    NuVecNorm(out, v);
    return out;
}

NUVEC *Unk_InlineUser_00707b80(NUVEC *out, NUVEC *v) {
    return Unk_00707b80(out, v);
}

static __declspec(noinline) NUVEC *Unk_00707b90(NUVEC *out, const NUVEC *l, const NUVEC *r) {
    NuVecCross(out, l, r);
    return out;
}

NUVEC *Unk_InlineUser_00707b90(NUVEC *out, const NUVEC *l, const NUVEC *r) {
    return Unk_00707b90(out, l, r);
}

static __declspec(noinline) float Unk_00707ba0(nuvec_s *a, nuvec_s *b) {
    return NuVecDot(a, b);
}

float Unk_InlineUser_00707ba0(nuvec_s *a, nuvec_s *b) {
    return Unk_00707ba0(a, b);
}

static __declspec(noinline) NUVEC *Unk_00707bb0(NUVEC *out, NUVEC *a, NUVEC *b) {
    NuVecAdd(out, a, b);
    return out;
}

NUVEC *Unk_InlineUser_00707bb0(NUVEC *out, NUVEC *a, NUVEC *b) {
    return Unk_00707bb0(out, a, b);
}

static VuVec00707bc0 FUN_00707bc0(const VuVec00707bc0 &a, const VuVec00707bc0 &b) {
    return VuVec00707bc0(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z, 1.0f);
}

static VuVec00707bc0 FUN_00707c30(const VuVec00707bc0 &a, const VuVec00707bc0 &b) {
    return VuVec00707bc0(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z, 1.0f);
}

// Keeps FUN_00707bc0 and FUN_00707c30 alive and static; their callers are
// unknown.
void Unk_InlineUser_00707bc0(VuVec00707bc0 *out, const VuVec00707bc0 *a, const VuVec00707bc0 *b) {
    out[0] = FUN_00707bc0(a[0], b[0]);
    out[1] = FUN_00707c30(a[0], b[0]);
    out[2] = FUN_00707bc0(a[1], b[1]);
    out[3] = FUN_00707c30(a[1], b[1]);
}

void Unk_0063a170(void) {
}

static void FUN_00707da0(Unk707da0Mtx *in, char *out) {
    Unk707da0Mtx m;
    Unk707da0Mtx a;
    Unk707da0Mtx b;
    Unk707da0Mtx c;
    m.f[0] = 1.0f;
    m.f[1] = 0.0f;
    m.f[2] = 0.0f;
    m.f[3] = 0.0f;
    m.f[4] = 0.0f;
    m.f[5] = 1.0f;
    m.f[6] = 0.0f;
    m.f[7] = 0.0f;
    m.f[8] = 0.0f;
    m.f[9] = 0.0f;
    m.f[10] = 2.0f;
    m.f[11] = 0.0f;
    m.f[12] = 0.0f;
    m.f[13] = 0.0f;
    m.f[14] = -1.0f;
    m.f[15] = 1.0f;
    NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)(in + 1));
    b = a;
    NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
    *(Unk707da0Mtx *)(out + 0x10) = c;
}

static void FUN_00707e60(Unk707da0Mtx *in, char *out) {
    Unk707da0Mtx m;
    Unk707da0Mtx a;
    Unk707da0Mtx b;
    Unk707da0Mtx c;
    m.f[0] = 1.0f;
    m.f[1] = 0.0f;
    m.f[2] = 0.0f;
    m.f[3] = 0.0f;
    m.f[4] = 0.0f;
    m.f[5] = 1.0f;
    m.f[6] = 0.0f;
    m.f[7] = 0.0f;
    m.f[8] = 0.0f;
    m.f[9] = 0.0f;
    m.f[10] = 2.0f;
    m.f[11] = 0.0f;
    m.f[12] = 0.0f;
    m.f[13] = 0.0f;
    m.f[14] = -1.0f;
    m.f[15] = 1.0f;
    NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)(in + 1));
    b = a;
    NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
    *(Unk707da0Mtx *)(out + 0x10) = c;
}

// Stand-in callers (originals are in other TUs): keep the statics emitted.
void Unk_00707da0_Caller(Unk707da0Mtx *in, char *out) {
    FUN_00707da0(in, out);
    FUN_00707e60(in, out);
}

extern NUMTX g_unk00897df0;

static void FUN_00707f20(char *light, char *out) {
    NUMTX inv;
    NUMTX copy1;
    NUMTX product;
    NUMTX copy2;
    NUMTX result;
    NuMtxInvH(&inv, (const NUMTX *)(light + 0x60));
    copy1 = inv;
    NuMtxMulH(&product, &copy1, (NUMTX *)(out + 0x10));
    copy2 = product;
    NuMtxMulH(&result, &copy2, &g_unk00897df0);
    *(NUMTX *)(out + 0x50) = result;
}

void Unk_00707f20_Caller(char *light, char *out) {
    FUN_00707f20(light, out);
}

struct Unk_007080b0_item {
    u8 unk_00[0x10];
    i32 value_10;
    i32 value_14;
};

struct Unk_007080b0_s {
    Unk_007080b0_item *items[2];
    i32 count; // 0x8
};

static bool FUN_007080b0(Unk_007080b0_s *p) {
    if (p->count > 0) {
        return false;
    }
    for (i32 i = 0; i < 2; ++i) {
        Unk_007080b0_item *item = p->items[i];
        if (item != 0 && item->value_10 != item->value_14) {
            return false;
        }
    }
    return true;
}

// Keeps FUN_007080b0 alive and static; no caller of it exists in the exe.
bool Unk_InlineUser_007080b0(Unk_007080b0_s *p) {
    return FUN_007080b0(p);
}

void NuSSAOFilterGen::initResources() {
}

void NuSSAOFilterGen::destroyResources() {
}

void NuSSAOFilterGen::initTextureResources(i32 width, i32 height) {
}

void NuSSAOFilterGen::destroyTextureResources() {
}

void NuSSAOFilterGen::render() {
}

struct Unk_00704140_item {
    nuvec_s angle;    // 0x0
    nuvec_s velocity; // 0xc
};

struct Unk_00704140_buf {
    struct Unk_00704140_src *src;
    Unk_00704140_item items[0x100];
};

struct Unk_00704140_src {
    u8 pad0[0x168];
    i32 count;                      // 0x168
    struct Unk_00704140_bone *p16c; // 0x16c
    NUMTX *p170;                    // 0x170
    u8 pad174[0x1f0 - 0x174];
    struct Unk_00704140_params *p1f0; // 0x1f0
    i32 i1f4;                         // 0x1f4
};

struct Unk_00704140_bone {
    u8 pad0[0x50];
    u8 parent; // 0x50, 0xff for a root
    u8 pad51[0x60 - 0x51];
};

struct Unk_00704140_params {
    i32 unk0;
    f32 *stiffness; // 0x4
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
bool OcclusionManager::IsActive() {
    return initialized && enabled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void OcclusionManager::SetOccluderDotThreshold(f32 threshold) {
    occluder_dot_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void OcclusionManager::SetOccluderScreenThreshold(f32 threshold) {
    occluder_screen_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
OccluderSet *OcclusionManager::GetCurrentSet() {
    return current_set;
}

struct OccCorner {
    f32 x, y, z, w;
};

static f32 Nu3dIncludesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

static inline void OccluderCross(NUVEC *dst, const NUVEC4 &a, const NUVEC4 &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

void OccluderSet::PrepareForQueries(const NUMTX *query, const NUMTX *projection) {
    projection_matrix = *projection;
    query_matrix = *query;
    for (u32 index = 0; index != count; ++index) {
        PC_OCCLUDER_RECORD &record = occluders[index];
        record.min_x = 1000000.0f;
        record.min_y = 1000000.0f;
        record.min_depth = 1000000.0f;
        record.max_x = -1000000.0f;
        record.max_y = -1000000.0f;
        record.depth = -1000000.0f;
        bool valid = true;
        for (u32 vertex = 0; vertex != 4; ++vertex) {
            NuVec4MtxTransform((nuvec4_s *)&record.transformed[vertex], (NUVEC *)&record.vertices[vertex], &projection_matrix);
            if (!(record.transformed[vertex].w > 0.0f)) {
                valid = false;
                break;
            }
            record.transformed[vertex].x /= record.transformed[vertex].w;
            record.transformed[vertex].y /= record.transformed[vertex].w;
            record.transformed[vertex].z /= record.transformed[vertex].w;
            record.min_x = record.transformed[vertex].x < record.min_x ? record.transformed[vertex].x : record.min_x;
            record.min_y = record.transformed[vertex].y < record.min_y ? record.transformed[vertex].y : record.min_y;
            record.max_x = record.transformed[vertex].x > record.max_x ? record.transformed[vertex].x : record.max_x;
            record.max_y = record.transformed[vertex].y > record.max_y ? record.transformed[vertex].y : record.max_y;
            record.min_depth = record.transformed[vertex].w < record.min_depth ? record.transformed[vertex].w : record.min_depth;
            record.depth = record.transformed[vertex].w > record.depth ? record.transformed[vertex].w : record.depth;
        }
        if (valid && (record.depth < 0.0f || record.min_depth < 0.0f || record.max_x < -1.0f || record.min_x > 1.0f ||
                      record.max_y < -1.0f || record.min_y > 1.0f)) {
            valid = false;
        }
        if (valid) {
            indices[index] = index;
        } else {
            indices[index] = 0xffffffffu;
        }
    }
    qsort(indices, count, sizeof(*indices), SortByDepth);
    valid_count = count;
    for (u32 i = 0; i != count; ++i) {
        if (indices[i] == 0xffffffffu) {
            valid_count = i;
            break;
        }
    }
    queries_prepared = true;
}

static f32 OccluderDot(const NUVEC4 &a, const NUVEC4 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline NUVEC4::NUVEC4(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSet(this, x, y, z, w);
}

inline f32 NUVEC4::Dot(const NUVEC4 &o) const {
    return OccluderDot(*this, o);
}

inline void NUVEC4::Cross(const NUVEC4 &a, const NUVEC4 &b) {
    OccluderCross(&xyz, a, b);
}

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <stddef.h>
#include <stdarg.h>
#include <float.h>
struct IDirect3DPixelShader9;
struct IDirect3DVertexShader9;
struct PCEffectTexView;
struct UnkGraphicsRenderTexture;
struct nueffecttex_s;
struct IDirect3DPixelShader9;
struct IDirect3DVertexShader9;
struct PCEffectTexView;
struct UnkGraphicsRenderTexture;
struct nueffecttex_s;
struct numtx_s;

typedef struct nuvec4_sLb1 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} NUVEC4Lb1;

struct nushaderprogram_s;
struct UnkRenderTexFilter;
struct NU_POST_DOF_PARAMETERSLb1;

struct NuPostFilterGenLb1 {
    NuPostFilterGenLb1();

    virtual ~NuPostFilterGenLb1() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();
    void releaseAllResources();

    bool enabled; // 0x04
};

struct NuPostFilter : NuPostFilterGenLb1 {
    NuPostFilter();

    virtual ~NuPostFilter() {
    }

    i32 program; // 0x08
    static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, nushaderprogram_s *program,
                     nueffecttex_s *extra);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
};

struct NuBloomParameters {
    u8 pad00[0x4];
    f32 near_angle; // 0x4
    f32 near_scale; // 0x8
    f32 far_angle;  // 0xc
    f32 far_scale;  // 0x10
    f32 intensity;  // 0x14
    u8 pad18[0x8];
    f32 blend;                // 0x20
    f32 threshold;            // 0x24
    i32 directional;          // 0x28
    f32 direction[3];         // 0x2c
    f32 direction_near_angle; // 0x38
    f32 direction_far_scale;  // 0x3c
    f32 direction_far_angle;  // 0x40
    f32 direction_near_scale; // 0x44
    f32 direction_bias;       // 0x48
};

struct NuMainFilterGen : NuPostFilterGenLb1 {
    NuMainFilterGen();

    virtual ~NuMainFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void render();
    virtual bool isEnabled();
    void SetFilterEnabled(i32 filter, bool enable);
    void SetDofParameters(const NU_POST_DOF_PARAMETERSLb1 *parameters);
    void SetBloomParameters(NuBloomParameters *parameters);
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
    void Unk_006fdda0(i32 a, f32 b, f32 c, i32 d);
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void reset();
    void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
    void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

    i32 program; // 0x08
    // 0x0c .. 0x18: the dof / motion blur shader variants, then render's
    Unk006fe540Shaders *programs[14]; // 0x0c
    nushaderprogram_s *program44;     // 0x44
    nushaderprogram_s *program48;     // 0x48
    u8 pad4c[4];
    Unk006fe540Shaders *program50; // 0x50

    union {
        u16 u54; // 0x54, one word store in initResources

        struct {
            bool dof_enabled;   // 0x54
            bool bloom_enabled; // 0x55
        };
    };

    bool motion_blur_enabled;          // 0x56
    u8 u57;                            // 0x57
    i32 active_filter_count;           // 0x58
    nueffecttex_s *blur_texture;       // 0x5c
    nueffecttex_s *downsample_texture; // 0x60
    nueffecttex_s *texture64;          // 0x64
    i32 texture64_size;                // 0x68
    u32 texture64_levels;              // 0x6c
    f32 blur_gain;                     // 0x70
    u32 downsample_lod;                // 0x74
    f32 blur_radius;                   // 0x78
    NuBloomParameters *bloom;          // 0x7c
    f32 dof_strength;                  // 0x80
    f32 dof_near;                      // 0x84
    f32 dof_far;                       // 0x88
    f32 dof_blur;                      // 0x8c
    i32 dof_mode;                      // 0x90
    i32 dof_bias;                      // 0x94
    NUMTX motion_previous;             // 0x98
    NUMTX motion_current;              // 0xd8
    f32 motion_scale;                  // 0x118
    f32 motion_maximum;                // 0x11c
    f32 motion_falloff;                // 0x120
    i32 unk124;                        // 0x124
    f32 unk128;                        // 0x128
    f32 unk12c;                        // 0x12c
    i32 unk130;                        // 0x130
};

struct NuMotionAccumFilterGen : NuPostFilterGenLb1 {
    NuMotionAccumFilterGen();

    virtual ~NuMotionAccumFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    f32 FUN_005da780(i32 *out);
    f32 *FUN_00701810();

    i32 program;                         // 0x08
    nueffecttex_s *accumulation_texture; // 0x0c
    i32 f10;                             // 0x10
    f32 blend;                           // 0x14
    f32 f18;                             // 0x18
    i32 frames;                          // 0x1c
    i32 mode;                            // 0x20
    i32 current_frame;                   // 0x24
    bool b28;                            // 0x28
    bool b29;                            // 0x29
};

struct NuSpeedBlurCam {
    u8 pad00[0x4];
    NUMTX view; // 0x4
    NUMTX proj; // 0x44
    u8 pad84[0x4];
    f32 scale; // 0x88
};

struct NuSpeedBlurFilterGen : NuPostFilterGenLb1 {
    NuSpeedBlurFilterGen();

    virtual ~NuSpeedBlurFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    NUVEC4Lb1 computeBlurVec();

    i32 program; // 0x08
    u8 pad0c[0x14 - 0xc];
    nueffecttex_s *texture; // 0x14
    NuSpeedBlurCam *cam;    // 0x18
};

typedef struct NU_POST_DOF_PARAMETERSLb1 {
    // size 0x18
    i32 enabled;
    u8 pad04[0xc];
    i32 mode; // 0x10
    u8 pad14[0x4];
} NU_POST_DOF_PARAMETERSLb1;

void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *tex, u32 low, u32 high);

void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first, i32 second, i32 third);

void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first, i32 second);

void FUN_006e84b0();
void FUN_006f49e0(i32 mode);
extern struct NuPostFilterGen *g_v6ff600B;
extern nushaderprogram_s *g_unk029f3e2c;

struct nuvec_s;

struct nuvec4_sLb1;

inline void NuMainFilterGen::initResources() {
    u54 = 0;
    motion_blur_enabled = false;
    active_filter_count = 0;
}

inline void NuMainFilterGen::destroyResources() {
}

void AnimationDiagnosticNoOp(void);
void FUN_006ea620();

static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage);

struct Unk6f3d80Tex;
extern f32 g_unk009a779c;
extern i32 g_unk029dcc24;

inline void NuMainFilterGen::render() {
    i32 mode = g_unk029dcc24;
    UnkGraphicsRenderTexture *color = (UnkGraphicsRenderTexture *)((PCEffectTexView *)g_d3dCoreGrab.textures[0]);
    UnkGraphicsRenderTexture *normal = (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[1]);
    UnkGraphicsRenderTexture *depth = (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) != 0
                                          ? (UnkGraphicsRenderTexture *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2])
                                          : (UnkGraphicsRenderTexture *)((UnkRenderTexFilter *)g_d3dCoreGrab.textures[3]);
    if (bloom_enabled || dof_enabled) {
        preprocessBlurTextures((nueffecttex_s *)color, (UnkRenderTexFilter *)normal);
    }
    if (dof_enabled || motion_blur_enabled) {
        preprocessDofMotionBlur(depth);
    }
    Unk006fe540Shaders *program = 0;
    i32 selection = (bloom_enabled && bloom->directional ? 1 : 0) | (bloom_enabled && !bloom->directional ? 2 : 0) | (dof_enabled ? 4 : 0);
    switch (selection) {
        case 1:
            program = programs[7];
            break;
        case 2:
            program = programs[5];
            break;
        case 4:
            program = programs[4];
            break;
        case 5:
            program = programs[8];
            break;
        case 6:
            program = programs[6];
            break;
        case 9:
            program = programs[12];
            break;
        case 10:
            program = programs[10];
            break;
        case 12:
            program = programs[9];
            break;
        case 13:
            program = programs[13];
            break;
        case 14:
            program = programs[11];
            break;
        default:
            AnimationDiagnosticNoOp();
            break;
    }
    Nu3dSetShaders(program);
    if (dof_enabled) {
        f32 params[4] = {dof_blur, g_unk009a779c, 0.0f, 0.0f};
        f32 jitter[4] = {(f32)(rand() / 32767.0), (f32)(rand() / 32767.0), 0.0f, 0.0f};
        PCDeviceSetVertexShaderConstantsF(0x80, params, 1);
        PCDeviceSetVertexShaderConstantsF(0x81, jitter, 1);
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)blur_texture, 2, 2, 2);
        PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)blur_texture, 2, 2);
        PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)blur_texture, 0, 13);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)blur_texture, 1);
    }
    if (bloom_enabled) {
        f32 blend = bloom->blend / 10.0;
        f32 params[4] = {bloom->intensity * blur_gain, blend, 0.0f, 0.0f};
        PCDeviceSetVertexShaderConstantsF(0x82, params, 1);
        f32 scale_range = (bloom->far_scale - bloom->near_scale) * bloom->intensity;
        f32 angle_start = bloom->near_angle / 180.0;
        f32 angle_range = 180.0 / (bloom->far_angle - bloom->near_angle);
        f32 angle[4] = {bloom->near_scale * bloom->intensity, scale_range, angle_start, angle_range};
        PCDeviceSetVertexShaderConstantsF(0x88, angle, 1);
        if (bloom->directional) {
            f32 direction_scale_range = (bloom->direction_far_scale - bloom->direction_near_scale) * bloom->intensity;
            f32 direction_angle_start = bloom->direction_near_angle * 3.1415927410125732 / 180.0;
            f32 direction_angle_range = 180.0 / ((bloom->direction_far_angle - bloom->direction_near_angle) * 3.1415927410125732);
            f32 directional[4] = {bloom->direction_near_scale * bloom->intensity, direction_scale_range, direction_angle_start,
                                  direction_angle_range};
            PCDeviceSetVertexShaderConstantsF(0x89, directional, 1);
            const f32 *source = bloom->direction;
            f32 direction_y = source[1];
            f32 direction_z = source[2];
            __declspec(align(16)) NUVEC4Lb1 direction = {source[0], direction_y, direction_z, 1.0f};
            // Inlined in the original: the normalise leaves w at 1.
            NuVecNorm((nuvec_s *)(&direction), (nuvec_s *)(&direction));
            (&direction)->w = 1.0f;
            direction.w = bloom->direction_bias;
            PCDeviceSetVertexShaderConstantsF(0x8a, &direction.x, 1);
        }
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)downsample_texture, 2, 2, 0);
        PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)downsample_texture, 2, 2);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)downsample_texture, 3);
    }
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
    Nu3dIncludesBindEffectTexture(color, 0);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)texture64, 2, 2, 2);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)texture64, 2, 2);
    PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)texture64, 0, texture64_levels);
    Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)texture64, 4);
    if (normal != 0) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)normal, 2, 2, 0);
        PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)normal, 2, 2);
        Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029dcc0c, 5);
    }
    if (depth != 0) {
        PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 1, 1, 0);
        Nu3dIncludesBindEffectTexture(depth, 2);
    }
    if (mode != 3) {
        FUN_006ea620();
    }
    FUN_006f49e0(mode);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    FUN_006e84b0();
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 1);
    PCGraphicsBindEffectTexture(0, 2);
    PCGraphicsBindEffectTexture(0, 3);
    PCGraphicsBindEffectTexture(0, 4);
    PCGraphicsBindEffectTexture(0, 5);
}

inline NuPostFilterGenLb1::NuPostFilterGenLb1() : enabled(false) {
}

static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage) {
    if (texture != 0) {
        u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
        if ((u32)((u32(*)[2])PCDeviceSamplerInvalidation)[stage][0] != sampler_tuple[0] ||
            (u32)((u32(*)[2])PCDeviceSamplerInvalidation)[stage][1] != sampler_tuple[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
        }
    }
    PCGraphicsBindEffectTexture((struct PCEffectTexView *)texture, stage);
}

template <class T, int N> struct NuStaticPool {
    T items[N];
    i8 occupied[(N + 7) / 8];
    i32 cursor;

    NuStaticPool();
    bool Contains(const T *item) const;
    bool IsOccupied(i32 index) const;
    void SetOccupied(i32 index, bool set);
    void Free(T *item);
    T *Alloc();
};

template <class T, int N> NuStaticPool<T, N>::NuStaticPool() {
    memset(occupied, 0, sizeof(occupied));
    cursor = 0;
}

template <class T, int N> bool NuStaticPool<T, N>::Contains(const T *item) const {
    i32 index = item - items;
    return index >= 0 && index < N;
}

template <class T, int N> bool NuStaticPool<T, N>::IsOccupied(i32 index) const {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, int N> void NuStaticPool<T, N>::SetOccupied(i32 index, bool set) {
    i32 bit = index & 7;
    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

template <class T, int N> void NuStaticPool<T, N>::Free(T *item) {
    i32 index = item - items;
    SetOccupied(index, false);
    cursor = index;
}

template <class T, int N> T *NuStaticPool<T, N>::Alloc() {
    i32 i;
    for (i = cursor; i < N; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    for (i = 0; i < cursor; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    return 0;
}

template <class T, int N> inline void *operator new(size_t size, NuStaticPool<T, N> &pool) {
    return pool.Alloc();
}

extern i32 motionBlurAccumActiveThisFrame;

f32 NuPostEffectTiming(i32 *last_frame) {
    if ((NuMotionAccumFilterGen *)(*(NuPostFilterGenLb1 **)&g_v6ff600B) != 0 && motionBlurAccumActiveThisFrame != 0) {
        motionBlurAccumActiveThisFrame = 0;
        return ((NuMotionAccumFilterGen *)(*(NuPostFilterGenLb1 **)&g_v6ff600B))->FUN_005da780(last_frame);
    }
    *last_frame = 1;
    return 0.0f;
}

inline NuMotionAccumFilterGen::NuMotionAccumFilterGen() {
    f10 = 0;
    blend = 1.0f;
    f18 = 0.0f;
    frames = 1;
    mode = 0;
    current_frame = 0;
    b28 = false;
    b29 = false;
}

inline NuSpeedBlurFilterGen::NuSpeedBlurFilterGen() {
}

extern f32 g_unk009a22e0;

struct __declspec(align(16)) NuSpeedBlurConstants {
    NuSpeedBlurConstants(NuSpeedBlurFilterGen *filter)
        : zero(0.0f), scale(filter->cam->scale * g_unk009a22e0), blur(filter->computeBlurVec()) {
    }

    f32 zero;
    f32 scale;
    f32 pad[2];
    NUVEC4Lb1 blur;
};

inline void NuSpeedBlurFilterGen::render() {
    i32 mode = g_unk029dcc24;
    UnkGraphicsRenderTexture *color = (UnkGraphicsRenderTexture *)g_d3dCoreGrab.textures[0];
    UnkGraphicsRenderTexture *depth = (UnkGraphicsRenderTexture *)g_d3dCoreGrab.surfaces[2] != 0
                                          ? (UnkGraphicsRenderTexture *)g_d3dCoreGrab.surfaces[2]
                                          : (UnkGraphicsRenderTexture *)g_d3dCoreGrab.textures[3];
    NuSpeedBlurConstants values(this);
    if (texture != 0) {
        NuPostFilter::copy(texture, 0, (nueffecttex_s *)color, 0, g_unk029f3e2c, 0);
    }
    Unk006fe540Shaders *shaders = (Unk006fe540Shaders *)program;
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    Nu3dSetShaders(shaders);
    PCDeviceSetVertexShaderConstantsF(0x80, &values.zero, 2);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)color, 2, 2, 1);
    PCGraphicsEffectTextureSetLowNibbles((nueffecttex_s *)color, 0, 2);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)color, 2, 2);
    Nu3dIncludesBindEffectTexture(color, 0);
    PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)depth, 2, 2, 1);
    PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)depth, 2, 2);
    Nu3dIncludesBindEffectTexture(depth, 4);
    Nu3dIncludesBindEffectTexture(texture != 0 ? (UnkGraphicsRenderTexture *)texture : color, 9);
    FUN_006f49e0(mode);
    FUN_006e84b0();
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 1);
    PCGraphicsBindEffectTexture(0, 4);
    PCGraphicsBindEffectTexture(0, 9);
}

struct __declspec(align(16)) PostVuVec {
    union {
        struct {
            f32 x, y, z;
        };

        NUVEC xyz;
    };

    f32 w;

    PostVuVec() {
    }

    PostVuVec(f32 x, f32 y, f32 z, f32 w);
    f32 Dot(const PostVuVec &o) const;
    void Cross(const PostVuVec &a, const PostVuVec &b);

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }

    PostVuVec &Set(const PostVuVec &v) {
        SetXYZW(v.x, v.y, v.z, v.w);
        return *this;
    }

    PostVuVec operator-(const PostVuVec &o) const {
        PostVuVec difference;
        {
            NUVEC &difference_ = difference.xyz;
            const NUVEC &a = xyz;
            const NUVEC &b = o.xyz;
            difference_.x = a.x - b.x;
            difference_.y = a.y - b.y;
            difference_.z = a.z - b.z;
        }
        return difference;
    }

    PostVuVec operator+(const PostVuVec &o) const {
        PostVuVec result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    PostVuVec operator-() const {
        PostVuVec result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        result.w = 1.0f;
        return result;
    }
};

static inline void OccluderVertexSetLb1(PostVuVec *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void OccluderCrossLb1(NUVEC *dst, const PostVuVec &a, const PostVuVec &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

inline PostVuVec::PostVuVec(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSetLb1(this, x, y, z, w);
}

inline f32 PostVuVec::Dot(const PostVuVec &o) const {
    return x * o.x + y * o.y + z * o.z;
}

inline void PostVuVec::Cross(const PostVuVec &a, const PostVuVec &b) {
    OccluderCrossLb1(&xyz, a, b);
}

static inline PostVuVec operator*(f32 scale, const PostVuVec &v) {
    PostVuVec result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

#pragma pack(push, 2)
#pragma pack(pop)
struct NuPostFilterGenLb1;

void PCGraphicsEffectTextureSetFilterFields(struct nueffecttex_s *tex, i32 first, i32 second, i32 third);

bool OccluderSet::IsOccludedSphere(const NUVEC *center, f32 radius) {
    if (!queries_prepared || valid_count == 0) {
        return false;
    }
    NUVEC4 projected;
    NuVec4MtxTransform((nuvec4_s *)&projected, center, &projection_matrix);
    if (projected.w < radius) {
        return false;
    }
    projected.x /= projected.w;
    projected.y /= projected.w;
    projected.z /= projected.w;
    f32 screen_radius = radius / projected.w;
    i32 limit = static_cast<i32>(count) > 100 ? 100 : static_cast<i32>(count);
    for (i32 i = 0; i != limit; ++i) {
        if (indices[i] == 0xffffffffu) {
            continue;
        }
        PC_OCCLUDER_RECORD &record = occluders[indices[i]];
        if (record.depth > projected.w - radius - 2.0) {
            return false;
        }
        if (projected.x - screen_radius > record.max_x || projected.y - screen_radius > record.max_y ||
            projected.x + screen_radius < record.min_x || projected.y + screen_radius < record.min_y) {
            continue;
        }
        NUVEC4 cross;
        cross.Cross(record.transformed[2] - record.transformed[0], record.transformed[1] - record.transformed[0]);
        bool clockwise = cross.z > 0.0f;
        bool inside = true;
        for (i32 edge = 0; edge != 4; ++edge) {
            i32 start = edge;
            i32 end = (edge + 1) % 4;
            if (!clockwise) {
                start = 3 - edge;
                end = 3 - (edge + 1) % 4;
            }
            const NUVEC4 &first = record.transformed[start];
            const NUVEC4 &second = record.transformed[end];
            NUVEC4 normal(second.y - first.y, -(second.x - first.x), 0.0f, 0.0f);
            NuVecNorm(&normal.xyz, &normal.xyz);
            normal.z = normal.w = 0.0f;
            NUVEC4 delta = projected - first;
            delta.z = 0.0f;
            f32 distance = normal.Dot(delta);
            if (distance - screen_radius < 0.0) {
                inside = false;
                break;
            }
        }
        if (inside) {
            return true;
        }
    }
    return false;
}

bool OccluderSet::IsOccludedOBB(const NUVEC *minimum, const NUVEC *maximum, const NUMTX *matrix) {
    f32 min_x = 1000000.0f;
    f32 min_y = 1000000.0f;
    f32 max_x = -1000000.0f;
    f32 max_y = -1000000.0f;
    f32 min_depth = 1000000.0f;
    if (!valid_count || !queries_prepared) {
        return false;
    }
    NUVEC4 corners[8];
    OccluderVertexSet(&corners[0], minimum->x, maximum->y, minimum->z, 1.0f);
    OccluderVertexSet(&corners[1], minimum->x, maximum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[2], maximum->x, maximum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[3], maximum->x, maximum->y, minimum->z, 1.0f);
    OccluderVertexSet(&corners[4], minimum->x, minimum->y, minimum->z, 1.0f);
    OccluderVertexSet(&corners[5], minimum->x, minimum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[6], maximum->x, minimum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[7], maximum->x, minimum->y, minimum->z, 1.0f);
    NUMTX transform;
    if (matrix) {
        NuMtxMulH(&transform, (NUMTX *)matrix, &projection_matrix);
    } else {
        NuMtxCopyRaw(&transform, &projection_matrix);
    }
    for (u32 i = 0; i != 8; ++i) {
        NuVec4MtxTransform((nuvec4_s *)&corners[i], (NUVEC *)&corners[i], &transform);
        if (corners[i].w <= 0.0f) {
            return false;
        }
        corners[i].x /= corners[i].w;
        corners[i].y /= corners[i].w;
        corners[i].z /= corners[i].w;
        if (corners[i].x < min_x) {
            min_x = corners[i].x;
        }
        if (corners[i].y < min_y) {
            min_y = corners[i].y;
        }
        if (corners[i].x > max_x) {
            max_x = corners[i].x;
        }
        if (corners[i].y > max_y) {
            max_y = corners[i].y;
        }
        if (corners[i].w < min_depth) {
            min_depth = corners[i].w;
        }
    }
    i32 limit = 100;
    if (static_cast<i32>(count) <= 100) {
        limit = static_cast<i32>(count);
    }
    for (i32 i = 0; i != limit; ++i) {
        if (indices[i] == 0xffffffffu) {
            continue;
        }
        PC_OCCLUDER_RECORD &record = occluders[indices[i]];
        if (record.depth > min_depth - 2.0) {
            return false;
        }
        if (min_x > record.max_x || min_y > record.max_y || max_x < record.min_x || max_y < record.min_y) {
            continue;
        }
        NUVEC4 cross;
        cross.Cross(record.transformed[2] - record.transformed[0], record.transformed[1] - record.transformed[0]);
        bool clockwise = cross.z > 0.0f;
        bool separated = false;
        for (i32 edge = 0; edge != 4; ++edge) {
            i32 start = edge;
            i32 end = (edge + 1) % 4;
            if (!clockwise) {
                start = 3 - edge;
                end = 3 - (edge + 1) % 4;
            }
            const NUVEC4 &first = record.transformed[start];
            const NUVEC4 &second = record.transformed[end];
            NUVEC4 normal(second.y - first.y, -(second.x - first.x), 0.0f, 0.0f);
            NuVecNorm(&normal.xyz, &normal.xyz);
            normal.z = normal.w = 0.0f;
            for (i32 corner = 0; corner != 8; ++corner) {
                NUVEC4 delta = corners[corner] - first;
                delta.z = 0.0f;
                f32 distance = normal.Dot(delta);
                if (distance < 0.01f) {
                    separated = true;
                    break;
                }
            }
            if (separated) {
                break;
            }
        }
        if (!separated) {
            return true;
        }
    }
    return false;
}

// Prim state shared with nuinline_unk.h (declared locally; this TU needs
// only a few of its statics).
struct Unk029dcd34V {
    f32 x, y, z;
    u32 colour;
    f32 u, v;
};

extern u8 g_unk029dcc13;
extern struct Unk029dcd34 **g_unk029dcd34;
extern i32 g_unk029dcd38;
extern i32 g_unk029dcd40;
extern i32 g_unk00b0bab8[];

void FUN_006ef3d0(i32 cs);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, struct PrimMtl *material);
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, struct PrimMtl *material, struct DLMtx *world_matrix);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void NuPrimFlushCount2(void);
u32 NuRandInt(void);

static void NuPrim2DAddCLR(u32 c) {
    if (g_unk029dcc13) {
        (*(struct Unk029dcd34V **)g_unk029dcd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) + (c & 0xff000000) + (c & 0xff00);
    } else {
        (*(struct Unk029dcd34V **)g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) + ((c >> 17) & 0x7f) + (c & 0xff000000);
    }
}

static void NuPrim3DAddXYZInline(f32 x, f32 y, f32 z) {
    (*(struct Unk029dcd34V **)g_unk029dcd34)->x = x;
    (*(struct Unk029dcd34V **)g_unk029dcd34)->y = y;
    (*(struct Unk029dcd34V **)g_unk029dcd34)->z = z;
    (*(struct Unk029dcd34V **)g_unk029dcd34)++;
    g_unk029dcd38++;
}

void OccluderSet::RenderOccluders(bool depth_only) const {
    struct numtl_s *material;
    if (depth_only) {
        material = queries_prepared ? g_unk029f3e64 : g_unk029f3e60;
    } else {
        material = queries_prepared ? g_unk029f3e68 : g_unk029f3e6c;
    }
    u32 colour;
    if (queries_prepared) {
        g_unk029dcd40++;
        FUN_006ef3d0(1);
        FUN_006f5b20(12, 5, (struct PrimMtl *)material);
        for (u32 i = 0; i != count; ++i) {
            if (indices[i] == 0xffffffffu) {
                continue;
            }
            const PC_OCCLUDER_RECORD &record = occluders[indices[i]];
            if (record.min_depth < 0.0f || record.depth < 0.0f) {
                continue;
            }
            colour = NuRandInt() | 0xff000000u;
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y, record.transformed[0].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[1].x, record.transformed[1].y, record.transformed[1].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y, record.transformed[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y, record.transformed[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[3].x, record.transformed[3].y, record.transformed[3].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y, record.transformed[0].z);
        }
        NuPrimFlushCount();
        g_unk029dcd40--;
        FUN_006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
    } else {
        FUN_006f5cc0(12, 5, (struct PrimMtl *)material, 0);
        for (u32 i = 0; i != count; ++i) {
            const PC_OCCLUDER_RECORD &record = occluders[i];
            colour = NuRandInt() | 0xff000000u;
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y, record.vertices[0].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[1].x, record.vertices[1].y, record.vertices[1].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y, record.vertices[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y, record.vertices[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[3].x, record.vertices[3].y, record.vertices[3].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y, record.vertices[0].z);
        }
        NuPrimFlushCount2();
    }
}

void OccluderSet::ResetQueries() {
    queries_prepared = false;
}

extern OcclusionManager g_OcclusionManager;

static NUVEC4 *NuVec4Min(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
    struct {
        f32 x, y, z, w;
    } r;

    r.w = a->w < b->w ? a->w : b->w;
    r.z = a->z < b->z ? a->z : b->z;
    r.y = a->y < b->y ? a->y : b->y;
    r.x = a->x < b->x ? a->x : b->x;
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
    out->w = r.w;
    return out;
}

static NUVEC4 *NuVec4Max(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
    struct {
        f32 x, y, z, w;
    } r;

    r.w = a->w > b->w ? a->w : b->w;
    r.z = a->z > b->z ? a->z : b->z;
    r.y = a->y > b->y ? a->y : b->y;
    r.x = a->x > b->x ? a->x : b->x;
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
    out->w = r.w;
    return out;
}

struct PcShadowLight00705330 {
    i32 parameter_4; // 0x000
    u8 unknown_004[0x120 - 4];
    NUMTX projection; // 0x120
};

void Unk_NuVec4MinMax_Caller(NUVEC4 *o, NUVEC4 *a, NUVEC4 *b) {
    NuVec4Min(o, a, b);
    NuVec4Max(o + 1, a, b);
}

OcclusionManager::~OcclusionManager() {
}

void OcclusionManager::BeginFrame() {
    if (initialized && enabled) {
        OccluderSet *previous = building_set;
        building_set = current_set;
        current_set = previous;
        building_set->Clear();
        occluded_count = 0;
        query_count = 0;
    }
}

void OcclusionManager::FUN_0063ab10() {
    if (initialized && enabled) {
        current_set->queries_prepared = false;
    }
}

void OcclusionManager::AddOccluder(const NUVEC *a, const NUVEC *b, const NUVEC *c, const NUVEC *d) {
    if (!initialized || !enabled || building_set->count >= building_set->capacity) {
        return;
    }
    if (occluder_dot_threshold > 0.0f || occluder_screen_threshold > 0.0f) {
        __declspec(align(16)) NUVEC4 projected[4];
        NuVec4MtxTransform((nuvec4_s *)&projected[0], a, &g_unk010495f0);
        NuVec4MtxTransform((nuvec4_s *)&projected[1], b, &g_unk010495f0);
        NuVec4MtxTransform((nuvec4_s *)&projected[2], c, &g_unk010495f0);
        if (occluder_dot_threshold > 0.0f) {
            __declspec(align(16)) NUVEC normal;
            OccluderCross(&normal, projected[1] - projected[0], projected[2] - projected[0]);
            NuVecNorm(&normal, &normal);
            if (Nu3dIncludesFabs(normal.z) < occluder_dot_threshold) {
                return;
            }
        }
        NuVec4MtxTransform((nuvec4_s *)&projected[3], d, &g_unk010495f0);
        f32 min_x = 1000000.0f;
        f32 min_y = 1000000.0f;
        f32 max_x = -1000000.0f;
        f32 max_y = -1000000.0f;
        f32 min_depth = 1000000.0f;
        for (u32 i = 0; i != 4; ++i) {
            if (projected[i].w < 0.001f) {
                return;
            }
            projected[i].x /= projected[i].w;
            projected[i].y /= projected[i].w;
            projected[i].z /= projected[i].w;
            if (min_x > projected[i].x) {
                min_x = projected[i].x;
            }
            if (projected[i].y < min_y) {
                min_y = projected[i].y;
            }
            if (max_x < projected[i].x) {
                max_x = projected[i].x;
            }
            if (max_y < projected[i].y) {
                max_y = projected[i].y;
            }
            if (projected[i].w < min_depth) {
                min_depth = projected[i].w;
            }
        }
        if (occluder_screen_threshold > 0.0f) {
            f32 area = (max_y - min_y) * (max_x - min_x);
            if (area * 0.25 < occluder_screen_threshold) {
                return;
            }
        }
    }
    building_set->AddOccluder(a, b, c, d);
}

void OcclusionManager::AddOccluder(const NUVEC *center, f32 radius) {
    if (initialized && enabled) {
        __declspec(align(16)) OccCorner v[4];
        __declspec(align(16)) f32 m[16];
        NuMtxCopyInline(m, (f32 *)&vmtx);
        OccCorner r;
        OccCorner u;
        OccCorner f;
        r.x = m[0] * radius, r.y = m[4] * radius, r.z = m[8] * radius;
        u.x = m[1] * radius, u.y = m[5] * radius, u.z = m[9] * radius;
        f.x = m[2] * radius, f.y = m[6] * radius, f.z = m[10] * radius;
        v[0].x = center->x;
        v[0].y = center->y;
        v[0].z = center->z;
        v[0].w = 1.0f;
        v[1].x = center->x;
        v[1].y = center->y;
        v[1].z = center->z;
        v[1].w = 1.0f;
        v[2].x = center->x;
        v[2].y = center->y;
        v[2].z = center->z;
        v[2].w = 1.0f;
        v[3].x = center->x;
        v[3].y = center->y;
        v[3].z = center->z;
        v[3].w = 1.0f;
        v[0].x += u.x;
        v[0].y += u.y;
        v[0].z += u.z;
        v[0].x -= r.x;
        v[0].y -= r.y;
        v[0].z -= r.z;
        v[0].x -= f.x;
        v[0].y -= f.y;
        v[0].z -= f.z;
        v[1].x += u.x;
        v[1].y += u.y;
        v[1].z += u.z;
        v[1].x += r.x;
        v[1].y += r.y;
        v[1].z += r.z;
        v[1].x += f.x;
        v[1].y += f.y;
        v[1].z += f.z;
        v[2].x -= u.x;
        v[2].y -= u.y;
        v[2].z -= u.z;
        v[2].x += r.x;
        v[2].y += r.y;
        v[2].z += r.z;
        v[2].x += f.x;
        v[2].y += f.y;
        v[2].z += f.z;
        v[3].x -= u.x;
        v[3].y -= u.y;
        v[3].z -= u.z;
        v[3].x -= r.x;
        v[3].y -= r.y;
        v[3].z -= r.z;
        v[3].x -= f.x;
        v[3].y -= f.y;
        v[3].z -= f.z;
        AddOccluder((const NUVEC *)&v[0], (const NUVEC *)&v[1], (const NUVEC *)&v[2], (const NUVEC *)&v[3]);
    }
}

void OcclusionManager::AddOccluder(const NUVEC *min, const NUVEC *max, const NUMTX *mtx) {
    OccCorner la;
    OccCorner lb;
    if (initialized && enabled) {
        __declspec(align(16)) OccCorner c[8];
        OccCorner *p = c;
        OcclusionManager *self = this;
        la.x = min->x;
        la.y = min->y;
        la.z = min->z;
        lb.x = max->x;
        lb.y = max->y;
        lb.z = max->z;
        f32 ax = la.x;
        f32 ay = la.y;
        f32 az = la.z;
        f32 bx = lb.x;
        f32 by = lb.y;
        f32 bz = lb.z;
        c[0].x = ax;
        c[0].y = by;
        c[0].z = az;
        c[0].w = 1.0f;
        c[1].x = bx;
        c[1].y = by;
        c[1].z = bz;
        c[1].w = 1.0f;
        c[2].x = bx;
        c[2].y = ay;
        c[2].z = bz;
        c[2].w = 1.0f;
        c[3].x = ax;
        c[3].y = ay;
        c[3].z = az;
        c[3].w = 1.0f;
        c[4].x = ax;
        c[4].y = by;
        c[4].z = bz;
        c[4].w = 1.0f;
        c[4].x = bx;
        c[5].y = by;
        c[5].z = az;
        c[5].w = 1.0f;
        c[6].x = bx;
        c[6].y = ay;
        c[6].z = az;
        c[6].w = 1.0f;
        c[7].x = ax;
        c[7].y = ay;
        c[7].z = bz;
        c[7].w = 1.0f;
        i32 i = 8;
        do {
            NuVecMtxTransform((nuvec_s *)p, (nuvec_s *)p, (numtx_s *)mtx);
            ++p;
        } while (--i != 0);
        self->AddOccluder((const NUVEC *)&c[0], (const NUVEC *)&c[1], (const NUVEC *)&c[2], (const NUVEC *)&c[3]);
        self->AddOccluder((const NUVEC *)&c[4], (const NUVEC *)&c[5], (const NUVEC *)&c[6], (const NUVEC *)&c[7]);
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
void OcclusionManager::RenderZPass() const {
    if (initialized && enabled) {
        current_set->RenderOccluders(true);
    }
}

// What 0x00727b60 (lives in numtl_unk.cpp) reads.
struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern i32 g_unk029f45f4;
extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;
extern i32 numtl_renderplane;

struct MtlPSFlags1f0 {
    u32 lo : 18;
    u32 is_2d : 1;
    u32 hi : 13;
};

static void NuErrorUnk006fceb0(...) {
}

// Keeps the calls to the empty hook alive.
void Unk_HookUser_006fceb0_007040c0(void *p) {
    NuErrorUnk006fceb0(p);
}

// Stand-in for 0x00727b60 (lives in numtl_unk.cpp): gives OccluderSet::Init
// its register convention.
static __declspec(noinline) NUMTL_PS *FUN_00727b60(i32 is_3d, i32 count, u32 plane) {
    NUMTL_PS *m = NULL;
    NUMTL_PS *prev = NULL;
    i32 i;
    if (count > 0) {
        i32 planebits = (plane & 0xff) << 4;
        i32 n = count;
        do {
            u8 *p = NULL;
            u8 *q = g_unk029ee864;
            for (i = 0; i < g_unk029f189c; i++) {
                if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
                    p = g_unk029ee864 + i * 0x2c4;
                    break;
                }
                q += 0x2c4;
            }
            if (p == NULL) {
                NuErrorUnk006fceb0();
            }
            m = (NUMTL_PS *)p;
            memset(p, 0, 0x2c4);
            *(f32 *)(p + 0x54) = 1.0f;
            *(f32 *)(p + 0x58) = 1.0f;
            *(f32 *)(p + 0x5c) = 1.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(u32 *)(p + 0x44) |= 0x10;
            *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
            *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
            if (is_3d != 0) {
                NuThreadCriticalSectionBegin(g_unk029f45f4);
                if (PCDisplaySceneList.new_material_count == 0x80) {
                    NuErrorUnk006fceb0();
                } else {
                    PCDisplaySceneList.new_materials[PCDisplaySceneList.new_material_count] = m;
                    PCDisplaySceneList.new_material_count++;
                    NuThreadCriticalSectionEnd(g_unk029f45f4);
                }
            } else {
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            ((MtlPSFlags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
            *(NUMTL_PS **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS(m, is_3d);
    return m;
}

struct MtlShaderDescBlob {
    u32 w[0x82];
};

// The same 0x208 bytes.
struct OccluderShaderDesc {
    u32 flags;          // 0x000
    u32 diffuse_map_id; // 0x004
    char pad8[0x13c - 8];
    u32 vertex_format; // 0x13c
    char pad140[0x208 - 0x140];
};
struct MtlColourView;
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);
typedef struct numtl_s NUMTL;
extern "C" void NuMtlUpdatePS(NUMTL *material);

// The fields of a material OccluderSet::Init sets.
struct OccluderMtlView {
    u8 pad0[0x40];
    u32 alpha_mode : 4;
    u32 attribs4 : 8;
    u32 cull_mode : 2;
    u32 z_mode : 2;
    u32 attribs16 : 3;
    u32 alpha_write : 1;
    u32 attribs20 : 12;
    u8 pad44[0x2c0 - 0x44];
    u16 version; // 0x2c0
};

static inline void OccluderMtlUpdate(struct numtl_s *material) {
    NuMtlUpdatePS(material);
    ((OccluderMtlView *)material)->version++;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void OccluderSet::Init(u32 max_occluders, VARIPTR *buffer, VARIPTR buffer_end) {
    capacity = max_occluders;
    count = 0;
    valid_count = 0;
    occluders = (PC_OCCLUDER_RECORD *)((buffer->addr + 15) & ~15);
    buffer->addr = (buffer->addr + 15) & ~15;
    buffer->addr += capacity * 0xa0;
    indices = (u32 *)((buffer->addr + 3) & ~3);
    buffer->addr = (buffer->addr + 3) & ~3;
    buffer->addr += capacity * sizeof(u32);
    if (g_unk029f3e60 == NULL) {
        g_unk029f3e60 = (struct numtl_s *)FUN_00727b60(1, 1, numtl_renderplane);
        g_unk029f3e64 = (struct numtl_s *)FUN_00727b60(0, 1, numtl_renderplane);
        g_unk029f3e68 = (struct numtl_s *)FUN_00727b60(0, 1, numtl_renderplane);
        g_unk029f3e6c = (struct numtl_s *)FUN_00727b60(1, 1, numtl_renderplane);
        OccluderShaderDesc desc2d;
        memset(&desc2d, 0, sizeof(desc2d));
        desc2d.flags = 0x1000;
        desc2d.diffuse_map_id = 0;
        desc2d.vertex_format |= 0x40001;
        NuMtlSetShaderDesc((MtlColourView *)g_unk029f3e64, (MtlShaderDescBlob *)&desc2d);
        ((OccluderMtlView *)g_unk029f3e64)->z_mode = 0;
        ((OccluderMtlView *)g_unk029f3e64)->alpha_mode = 13;
        ((OccluderMtlView *)g_unk029f3e64)->alpha_write = 0;
        ((OccluderMtlView *)g_unk029f3e64)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3e64);
        OccluderShaderDesc desc3d;
        memset(&desc3d, 0, sizeof(desc3d));
        desc3d.flags = 0x1000;
        desc3d.diffuse_map_id = 0;
        desc3d.vertex_format |= 1;
        NuMtlSetShaderDesc((MtlColourView *)g_unk029f3e60, (MtlShaderDescBlob *)&desc3d);
        ((OccluderMtlView *)g_unk029f3e60)->z_mode = 0;
        ((OccluderMtlView *)g_unk029f3e60)->alpha_mode = 13;
        ((OccluderMtlView *)g_unk029f3e60)->alpha_write = 0;
        ((OccluderMtlView *)g_unk029f3e60)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3e60);
        ((OccluderMtlView *)g_unk029f3e68)->z_mode = 1;
        ((OccluderMtlView *)g_unk029f3e68)->alpha_mode = 1;
        ((OccluderMtlView *)g_unk029f3e68)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3e68);
        ((OccluderMtlView *)g_unk029f3e6c)->z_mode = 1;
        ((OccluderMtlView *)g_unk029f3e6c)->alpha_mode = 1;
        ((OccluderMtlView *)g_unk029f3e6c)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3e6c);
    }
}

void NuOcclusionManagerBeginFrame(void) {
    if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
        OccluderSet *old_building = g_OcclusionManager.building_set;
        OccluderSet *s = g_OcclusionManager.current_set;
        g_OcclusionManager.building_set = s;
        g_OcclusionManager.current_set = old_building;
        s->count = 0;
        s->valid_count = 0;
        s->queries_prepared = false;
        g_OcclusionManager.occluded_count = 0;
        g_OcclusionManager.query_count = 0;
    }
}

void Unk_0063bd40(void) {
    if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
        g_OcclusionManager.current_set->queries_prepared = false;
    }
}

void Unk_0063bd60(const NUVEC *a, const NUVEC *b, const NUVEC *c, const NUVEC *d) {
    g_OcclusionManager.AddOccluder(a, b, c, d);
}

struct Unk_00729d50_wind {
    u8 pad0[0x50];
    f32 speed; // 0x50
    u8 pad54[0x6c - 0x54];
    f32 damping; // 0x6c
    f32 drag;    // 0x70
    f32 weight;  // 0x74
};
struct nuwind_s;
struct NUWIND;

struct Unk71f3f0View;
void FUN_0071f3f0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b);
void FUN_0071f6b0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b);

struct NuAngVecUnk {
    i32 x, y, z;
};

void NuMtxSetRotateXYZUnk(numtx_s *m, struct CutAngVec3 *angles);

static __forceinline i32 Unk_00729d50_Ang(f32 turns) {
    return (i32)(turns * 10430.378f);
}

OcclusionManager::OcclusionManager() : initialized(false), enabled(true) {
    occluder_dot_threshold = 0.3f;
    building_set = 0;
    current_set = 0;
    occluder_screen_threshold = -1.0f;
}

// Below the constructor so that it is inlined into the dynamic initialiser.
OcclusionManager g_OcclusionManager;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuOcclusionManagerAddOccluderSphere(const NUVEC *center, f32 radius) {
    g_OcclusionManager.AddOccluder(center, radius);
}

// Lives in nuanim_gen.cpp under another type.
struct Unk0072ffc0Occlusion;

void FUN_0063bda0(const NUVEC *min, const NUVEC *max, const NUMTX *mtx) {
    ((OcclusionManager *)&g_OcclusionManager)->AddOccluder(min, max, mtx);
}

struct InstSurfSlot;

struct ShadowSlotView {
    char pad0[6];
    char flag;
    char pad1[0x12e8 - 7];
    int value;
};
struct NuShadowLightManagerUnk;
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

extern unsigned char g_dynamicLightsInit;
void AnimationDiagnosticNoOp(void);

extern f32 g_unk009a782c;
extern f32 g_unk009a7828;

struct Vec4Copy007287d0 {
    f32 x, y, z, w;
};

void FUN_007287d0(Vec4Copy007287d0 *dst, Vec4Copy007287d0 *src, i32 n);
void NuMtxSetFrustumBlend(NUMTX *m, f32 left, f32 right, f32 bottom, f32 top, f32 znear, f32 zfar);

// Copied float by float, unlike NUVEC4.
struct __declspec(align(16)) ShadowVec4 {
    union {
        struct {
            f32 x, y, z, w;
        };

        NUVEC xyz;
    };

    ShadowVec4() {
    }

    ShadowVec4(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }

    ShadowVec4(const NUVEC &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = 1.0f;
    }

    void Set(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }

    ShadowVec4 &operator=(const ShadowVec4 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }

    ShadowVec4 operator+(const ShadowVec4 &o) const {
        ShadowVec4 result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    ShadowVec4 operator-(const ShadowVec4 &o) const {
        ShadowVec4 result;
        result.x = x - o.x;
        result.y = y - o.y;
        result.z = z - o.z;
        return result;
    }
};

struct Out00737320;
struct Src00737320;
struct Item00737320;

struct ShadowLightView { // Src00737320
    u8 pad00[0x20];
    NUVEC direction; // 0x20
    u8 pad2c[0x60 - 0x2c];
    NUMTX view;       // 0x60
    NUMTX projection; // 0xa0
};

struct ShadowSetView { // Item00737320
    NUMTX view;
    NUMTX projection; // 0x40
    u8 pad80[0xd0 - 0x80];
    f32 near_scale; // 0xd0
    u8 padd4[0xe0 - 0xd4];
    Vec4Copy007287d0 corners[8]; // 0xe0
    NUVEC box_min;               // 0x160
    f32 pad16c;
    NUVEC box_max; // 0x170
};

struct ShadowOutView { // Out00737320
    u8 pad00[0x10];
    NUMTX matrix; // 0x10
};

static inline ShadowVec4 ShadowVecMin(const ShadowVec4 &a, const ShadowVec4 &b) {
    return ShadowVec4(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z, 1.0f);
}

static inline ShadowVec4 ShadowVecMax(const ShadowVec4 &a, const ShadowVec4 &b) {
    return ShadowVec4(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z, 1.0f);
}

static inline NUMTX ShadowMtxMul(const NUMTX &a, const NUMTX &b) {
    NUMTX result;
    NuMtxMulH(&result, &a, &b);
    return result;
}

static inline NUMTX ShadowMtxInvH(const NUMTX &m) {
    NUMTX result;
    NuMtxInvH(&result, &m);
    return result;
}

static inline NUVEC ShadowVecTransformH(const NUVEC &v, const NUMTX &m) {
    NUVEC result;
    NuVecMtxTransformH(&result, (NUVEC *)&v, (NUMTX *)&m);
    return result;
}

static inline NUMTX ShadowMtxInv(const NUMTX &m) {
    NUMTX result;
    NuMtxInv((numtx_s *)&result, (numtx_s *)&m);
    return result;
}

static inline NUVEC ShadowVecNeg(NUVEC &v) {
    NUVEC result;
    NuVecNeg(&result, &v);
    return result;
}

static inline ShadowVec4 ShadowVecScale(const NUVEC &v, f64 s) {
    ShadowVec4 result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    return result;
}
