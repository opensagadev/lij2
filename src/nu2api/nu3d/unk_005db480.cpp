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

struct nuvec_s;
struct numtx_s;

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
extern UnkAnimSceneList PCDisplaySceneList;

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

static __declspec(noinline) void *Unk_00705070(DlItem *item) {
    return item->next;
}

static __declspec(noinline) void Unk_00705080(DlItem *item) {
    item->id = 3;
}

static __declspec(noinline) void Unk_00705090(DlItem *item) {
    item->id = 0;
}

static __declspec(noinline) void Unk_007050a0(DlItem *item) {
    item->id = 1;
}

static __declspec(noinline) void Unk_007050b0(DlItem *item) {
    item->id = 4;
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

__declspec(noinline) static void Nu3dIncludesAddMaterialState(DlItem *item, void *material);

static __declspec(noinline) void Unk_00705180(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

static __declspec(noinline) void Unk_00705190(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

static void Nu3dIncludesAddMaterialState(DlItem *item, void *material) {
    item->type = 0x80;
    item->next = material;
    item->id = 3;
}

static __declspec(noinline) void Unk_007051b0(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

static __declspec(noinline) void Unk_007051c0(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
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

static inline f32 SscLenSq(const nuvec_s &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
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

void FUN_005dc410(f32 *m, f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23,
                  f32 m30, f32 m31, f32 m32, f32 m33) {
    m[0] = m00;
    m[1] = m01;
    m[2] = m02;
    m[3] = m03;
    m[4] = m10;
    m[5] = m11;
    m[6] = m12;
    m[7] = m13;
    m[8] = m20;
    m[9] = m21;
    m[10] = m22;
    m[11] = m23;
    m[12] = m30;
    m[13] = m31;
    m[14] = m32;
    m[15] = m33;
}

struct Unk707da0Mtx {
    f32 f[16];
};

void NuMtxInv(numtx_s *m, numtx_s *m0);

numtx_s *NuMtxMulH(numtx_s *out, const numtx_s *a, const numtx_s *b);

void NuMtxInvH(numtx_s *mi, const numtx_s *m0);

static __declspec(noinline) NUMTX *Unk_00707b20(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
    NuMtxMulH(dst, a, b);
    return dst;
}

static __declspec(noinline) NUVEC *Unk_00707b30(NUVEC *out, NUVEC *v, NUMTX *m) {
    NuVecMtxTransformH(out, v, m);
    return out;
}

static __declspec(noinline) Unk707da0Mtx *Unk_00707b40(Unk707da0Mtx *mi, Unk707da0Mtx *m0) {
    NuMtxInvH((numtx_s *)mi, (const numtx_s *)m0);
    return mi;
}

static __declspec(noinline) Unk707da0Mtx *Unk_00707b50(Unk707da0Mtx *m, Unk707da0Mtx *m0) {
    NuMtxInv((numtx_s *)m, (numtx_s *)m0);
    return m;
}

static __declspec(noinline) NUVEC *Unk_00707b70(NUVEC *out, NUVEC *v) {
    NuVecNeg(out, v);
    return out;
}

static __declspec(noinline) NUVEC *Unk_00707b80(NUVEC *out, NUVEC *v) {
    NuVecNorm(out, v);
    return out;
}

static __declspec(noinline) NUVEC *Unk_00707b90(NUVEC *out, const NUVEC *l, const NUVEC *r) {
    NuVecCross(out, l, r);
    return out;
}

static __declspec(noinline) float Unk_00707ba0(nuvec_s *a, nuvec_s *b) {
    return NuVecDot(a, b);
}

static __declspec(noinline) NUVEC *Unk_00707bb0(NUVEC *out, NUVEC *a, NUVEC *b) {
    NuVecAdd(out, a, b);
    return out;
}

i32 OccluderSet::SortByDepth(const void *left, const void *right) {
    i32 a = *static_cast<const i32 *>(left);
    i32 b = *static_cast<const i32 *>(right);
    if (a == -1) {
        return 1;
    }
    if (b == -1) {
        return -1;
    }
    PC_OCCLUDER_RECORD *records = g_OcclusionManager.current_set->occluders;
    return records[a].depth < records[b].depth ? -1 : 1;
}

inline NUVEC4::NUVEC4(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSet(this, x, y, z, w);
}

extern OcclusionManager g_OcclusionManager;

extern "C" i32 NuOcclusionManagerIsEnabled(void) {
    // The int ternary narrowed to bool gives `mov eax, 1` / `test al, al`.
    return (bool)(g_OcclusionManager.initialized && g_OcclusionManager.enabled ? 1 : 0) != 0;
}

// What 0x00727b60 (lives in numtl_unk.cpp) reads.
struct NUMTL_PS;

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);

extern i32 g_unk029f45f4;
extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;

struct MtlPSFlags1f0 {
    u32 lo : 18;
    u32 is_2d : 1;
    u32 hi : 13;
};

static void NuErrorUnk006fceb0(...) {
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

typedef struct numtl_s NUMTL;

// Below the constructor so that it is inlined into the dynamic initialiser.
extern OcclusionManager g_OcclusionManager;

// from saga-pc nu2api/nu3d_includes.cpp
void OccluderSet::AddOccluder(const NUVEC *a, const NUVEC *b, const NUVEC *c, const NUVEC *d) {
    if (count < capacity) {
        queries_prepared = false;
        OccluderVertexSet(&occluders[count].vertices[0], a->x, a->y, a->z, 1.0f);
        OccluderVertexSet(&occluders[count].vertices[1], b->x, b->y, b->z, 1.0f);
        OccluderVertexSet(&occluders[count].vertices[2], c->x, c->y, c->z, 1.0f);
        OccluderVertexSet(&occluders[count].vertices[3], d->x, d->y, d->z, 1.0f);
        ++count;
    }
}

struct Unk00706b80Set {
    // stride 0x2d0
    nuvec_s endpoint0;
    // 0x00
    f32 w0;
    nuvec_s endpoint1;
    // 0x10
    f32 w1;
    u8 pad20[0x240 - 0x20];
    f32 shadow_radius;
    // 0x20
    u8 unknown_24[0x2d0 - 0x24];
};

class Unk00706b80Light {
  public:
    u8 unknown_0000[0x3e0];
    Unk00706b80Set sets[1]; // 0x3e0
    i32 TestSphere(const nuvec_s *center, f32 radius, i32 set);
};

i32 Unk00706b80Light::TestSphere(const nuvec_s *center, f32 radius, i32 set) {
    return ShadowSegmentClip(&sets[set].endpoint0, &sets[set].endpoint1, center, sets[set].shadow_radius, radius);
}
