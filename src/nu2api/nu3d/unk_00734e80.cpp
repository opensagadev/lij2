// from lb1 nu2api/nu3d/unk_00734e80.cpp

#include "../../batman/pcsettings_unk.h"
#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/numem.h"
#include "nu3d_types.h"
#include "nudisplaylist_unk.h"
#include "nudynamiclight_unk.h"
#include "nuqfnt.h"
#include "nurndr_dbg.h"
#include "nurndrlibscene.h"
#include "nurndrstat.h"
#include "pc/pc_types.h"
#include "shader_alloc_unk.h"
#include <stddef.h>
#include <string.h>
#include "numtl.h"
#include "../nucore/nuthread.h"
extern i32 g_unk029f45f4;
UnkAnimSceneList PCDisplaySceneList;

struct QFntLoadMtl;
struct NUMTL_PS;
extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;

// Empty varargs diagnostic hooks (0x006fceb0 to 0x006fced0): VC8 sees that they
// clobber nothing.
static void NuErrorUnk006fceb0(...) {
}

struct QFntLoadMtl {
    char pad0[0x40];
    u32 word;
    char pad1[0x54 - 0x44];
    f32 r, g, b;
    char pad2[0x70 - 0x60];
    f32 opacity;
    i16 tex;
    char pad3[0x2c0 - 0x76];
    u16 count;
};

struct QFntMtlFlags1f0 {
    u32 lo : 18;
    u32 is_2d : 1;
    u32 hi : 13;
};

struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);

// Stand-in for 0x00727b60 (lives in numtl_unk.cpp): gives the NuQFnt functions
// its register convention (count in ecx, plane in eax).
static __declspec(noinline) QFntLoadMtl *FUN_00727b60(i32 is_3d, i32 count, u32 plane) {
    QFntLoadMtl *m = NULL;
    QFntLoadMtl *prev = NULL;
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
            m = (QFntLoadMtl *)p;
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
                    (*(QFntLoadMtl ***)&PCDisplaySceneList.new_materials)[PCDisplaySceneList.new_material_count] = m;
                    PCDisplaySceneList.new_material_count++;
                    NuThreadCriticalSectionEnd(g_unk029f45f4);
                }
            } else {
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            ((QFntMtlFlags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
            *(QFntLoadMtl **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS((NUMTL_PS *)m, is_3d);
    return m;
}

struct numtx_s;
typedef void (*Unk0072eb50RootFn)(NUMTX *, void *, NUVEC *, void *, NUVEC *, f32);

struct Unk00731760Scene {
    i32 *table;
    i32 count;
    char pad8[0x110 - 8];
    i32 *p110;
};

__declspec(noinline) void NuTexAddReference(i32 tex_id, Unk00731760Scene *scene);

#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/numem.h"
#include "../nucore/nuthread.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nucamera.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
struct NuFramebuffer;
struct NuProxyAttachment;

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
  public:
    NuDataPort() : index(-1), manager(0) {
    }

    ~NuDataPort() {
        if (index >= 0) {
            unregister();
        }
    }

    NuDataPortEntry *unregister() {
        NuDataPortEntry *e = &manager->ports[index];
        e->refs += -1;
        return e;
    }

    void registerData(char const *name, T data, NuDataPortManager &mgr) {
        if (index >= 0) {
            unregister();
        }
        manager = &mgr;
        index = mgr.registerPort(name, data);
    }

    i32 index;                  // 0x00
    NuDataPortManager *manager; // 0x04
};

NuDataPortManager g_unk0103df80; // the data port manager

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
};

struct NuMotionFilterGen : NuPostFilterGen {
    NuMotionFilterGen();

    // The part of the constructor the post filter set-up inlines.
    __forceinline NuMotionFilterGen(int) {
        fb0 = 0.0f;
        fb4 = 0.0f;
    }

    // The destructor is implicit: a written one stores the class's own vtable
    // pointer, which the original does not.
    virtual void initResources();
    virtual void destroyResources();
    virtual void render();

    NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
    NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
    NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
    NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
    u8 pad28[0xb0 - 0x28];
    f32 fb0;
    f32 fb4;
    f32 fb8;
};

struct QFntLoadMtl;
extern i32 g_unk029f45f4;
struct numtl_s;

// Stand-in for 0x007055c0 (lives in unk_007040c0.cpp): a reduced body, shows
// FUN_00733bf0 that the call writes no global, so the set stays in ebx.
namespace {
    class Frustum00733bf0 {
      public:
        f32 planes[24];

        __declspec(noinline) bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index) {
            const f32 *p = &planes[group_index * 4];
            return p[0] * minimum->x + p[1] * minimum->y + p[2] * maximum->z + p[3] > 0.0f;
        }
    };
} // namespace

extern "C" void NuVecNorm(nuvec_s *out, nuvec_s *v);

void NuMotionFilterGen::initResources() {
    out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk0103df80);
    color_buffer.registerData("postEffect.colorBuffer", 0, g_unk0103df80);
    velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk0103df80);
    depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk0103df80);
}

#include "../numath/numtx.h"
#include "nucamera.h"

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
    u8 unknown_10[4];                     // 0x10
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
    void Clear();
};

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
};

#include <stddef.h>

// from lij1 nu2api/nu3d/numotionaccumfilter_gen_unk.cpp
#include <xmmintrin.h>
struct nueffecttex_s;

struct NuPostFilterGenLij1 {
    NuPostFilterGenLij1() : enabled(false) {
    }

    virtual ~NuPostFilterGenLij1() {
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

struct NuMotionAccumFilterGen : NuPostFilterGenLij1 {
    NuMotionAccumFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    nueffecttex_s *accumulation_texture; // 0x0c
    i32 f10;                             // 0x10
    f32 blend;                           // 0x14
    f32 f18;                             // 0x18
    i32 frames;                          // 0x1c
    i32 mode;                            // 0x20
    i32 current_frame;                   // 0x24
    bool b28;                            // 0x28
    bool b29;                            // 0x29
    f32 FUN_006d8fd0(i32 *out);
    f32 *FUN_00669000();
};

void FUN_0064e140(i32 *width, i32 *height);
extern f32 g_unk00eb59a8;
extern f32 g_unk0104bd70[16];

f32 *NuMotionAccumFilterGen::FUN_00669000() {
    if (frames <= 1) {
        return 0;
    }
    f32 t;
    f32 dx = 0.0f;
    f32 dy = 0.0f;
    i32 idx = current_frame % frames;
    i32 n = frames;
    if (n == 1) {
    } else if (frames == 2) {
        switch (current_frame % (frames * 2)) {
            case 0:
                dx = -g_unk00eb59a8;
                dy = g_unk00eb59a8;
                break;
            case 1:
                dx = g_unk00eb59a8;
                dy = -g_unk00eb59a8;
                break;
            case 2:
                t = -g_unk00eb59a8;
                dx = t;
                dy = t;
                break;
            case 3: {
                f32 v = g_unk00eb59a8;
                dx = v;
                dy = v;
            } break;
        }
    } else if (frames == 3) {
        switch (current_frame % (frames * 2)) {
            case 0:
                t = -g_unk00eb59a8;
                dx = t;
                dy = t;
                break;
            case 1:
                dx = g_unk00eb59a8;
                dy = -g_unk00eb59a8;
                break;
            case 2:
                dx = 0.0f;
                dy = g_unk00eb59a8;
                break;
            case 3:
                dx = -g_unk00eb59a8;
                dy = g_unk00eb59a8;
                break;
            case 4: {
                f32 v = g_unk00eb59a8;
                dx = v;
                dy = v;
            } break;
            case 5:
                dx = 0.0f;
                dy = -g_unk00eb59a8;
                break;
        }
    } else if (frames == 4) {
        switch (idx) {
            case 0:
                dx = -g_unk00eb59a8;
                dy = g_unk00eb59a8;
                break;
            case 1: {
                f32 v = g_unk00eb59a8;
                dx = v;
                dy = v;
            } break;
            case 2:
                t = -g_unk00eb59a8;
                dx = t;
                dy = t;
                break;
            case 3:
                dx = g_unk00eb59a8;
                dy = -g_unk00eb59a8;
                break;
        }
    } else if (frames == 8) {
        switch (idx) {
            case 0:
                dx = -g_unk00eb59a8;
                dy = g_unk00eb59a8;
                break;
            case 1: {
                f32 v = g_unk00eb59a8;
                dx = v;
                dy = v;
            } break;
            case 2:
                t = -g_unk00eb59a8;
                dx = t;
                dy = t;
                break;
            case 3:
                dx = g_unk00eb59a8;
                dy = -g_unk00eb59a8;
                break;
            case 4:
                dx = g_unk00eb59a8 * -2.0;
                dy = 0.0f;
                break;
            case 5:
                dx = 0.0f;
                dy = g_unk00eb59a8 + g_unk00eb59a8;
                break;
            case 6:
                dx = g_unk00eb59a8 + g_unk00eb59a8;
                dy = 0.0f;
                break;
            case 7:
                dx = 0.0f;
                dy = g_unk00eb59a8 * -2.0;
                break;
        }
    } else if (frames == 16) {
        switch (idx) {
            case 0:
                dx = -g_unk00eb59a8;
                dy = 0.0f;
                break;
            case 1:
                dx = -g_unk00eb59a8;
                dy = g_unk00eb59a8;
                break;
            case 2:
                dx = 0.0f;
                dy = g_unk00eb59a8;
                break;
            case 3: {
                f32 v = g_unk00eb59a8;
                dx = v;
                dy = v;
            } break;
            case 4:
                dx = g_unk00eb59a8;
                dy = 0.0f;
                break;
            case 5:
                dx = g_unk00eb59a8;
                dy = -g_unk00eb59a8;
                break;
            case 6:
                dx = 0.0f;
                dy = -g_unk00eb59a8;
                break;
            case 7:
                t = -g_unk00eb59a8;
                dx = t;
                dy = t;
                break;
            case 8:
                dx = g_unk00eb59a8 * -2.0;
                dy = 0.0f;
                break;
            case 9:
                dx = g_unk00eb59a8 * -2.0;
                dy = g_unk00eb59a8 + g_unk00eb59a8;
                break;
            case 10:
                dx = 0.0f;
                dy = g_unk00eb59a8 + g_unk00eb59a8;
                break;
            case 11: {
                f32 v = g_unk00eb59a8 + g_unk00eb59a8;
                dx = v;
                dy = v;
            } break;
            case 12:
                dx = g_unk00eb59a8 + g_unk00eb59a8;
                dy = 0.0f;
                break;
            case 13:
                t = g_unk00eb59a8;
                dx = g_unk00eb59a8 + t;
                dy = g_unk00eb59a8 * -2.0;
                break;
            case 14:
                dx = 0.0f;
                dy = g_unk00eb59a8 * -2.0;
                break;
            case 15: {
                f32 v = g_unk00eb59a8 * -2.0;
                dx = v;
                dy = v;
            } break;
        }
    }
    u32 w = 0;
    u32 h = 0;
    FUN_0064e140((i32 *)&w, (i32 *)&h);
    memset(g_unk0104bd70, 0, 0x40);
    g_unk0104bd70[0] = 1.0f;
    g_unk0104bd70[5] = 1.0f;
    g_unk0104bd70[10] = 1.0f;
    g_unk0104bd70[15] = 1.0f;
    g_unk0104bd70[12] = dx / w;
    g_unk0104bd70[13] = dy / h;
    return g_unk0104bd70;
}

bool OcclusionManager::IsOccludedSphere(const NUVEC *center, f32 radius) {
    if (!initialized || !enabled) {
        return false;
    }
    if (!current_set->queries_prepared) {
        current_set->PrepareForQueries(&vmtx, &g_unk010495f0);
    }
    query_count++;
    bool r = current_set->IsOccludedSphere(center, radius);
    if (r) {
        occluded_count++;
    }
    return r;
}

bool OcclusionManager::IsOccludedOBB(const NUVEC *a, const NUVEC *b, const NUMTX *m) {
    if (!initialized || !enabled) {
        return false;
    }
    if (!current_set->queries_prepared) {
        current_set->PrepareForQueries(&vmtx, &g_unk010495f0);
    }
    query_count++;
    bool r = current_set->IsOccludedOBB(a, b, m);
    if (r) {
        occluded_count++;
    }
    return r;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
extern "C" i32 NuOcclusionManagerIsOccludedSphere(const NUVEC *center, f32 radius) {
    return g_OcclusionManager.IsOccludedSphere(center, radius) ? 1 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
extern "C" i32 NuOcclusionManagerIsOccludedOBB(const NUVEC *minimum, const NUVEC *maximum, const NUMTX *matrix) {
    return g_OcclusionManager.IsOccludedOBB(minimum, maximum, matrix) ? 1 : 0;
}

void NuMtxTranspose(numtx_s *m, numtx_s *m0);

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);

struct Unk707da0Mtx {
    f32 f[16];
};

#include "nuspecial.h"
// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *, f32);

#include "nuhgobj_unk.h"
struct numtx_s;

// Stand-in for 0x006fd7b0 (lives in numainfilter_gen_unk.cpp): gives
// NuGScnUpdate its register convention.
static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

struct NuPostFilterGen;
struct NuPostFilterGen;
struct NuPostFilterGen;
struct NuPostFilterGen;
struct NuPostFilterGen;
struct NuPostFilterGen;
struct NuPostFilterGen;
struct NuPostFilterGen;
struct NuPostFilterGen;

struct __declspec(align(16)) ClipV4 {
    f32 x, y, z, w;

    void SumTo(ClipV4 *r, const ClipV4 *o) const {
        r->x = x + o->x;
        r->y = y + o->y;
        r->z = z + o->z;
    }

    void Set(f32 v) {
        x = v;
        y = v;
        z = v;
        w = v;
    }

    ClipV4 &operator=(const ClipV4 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

// Local copies of the vec4 min/max statics of unk_007040c0.cpp (register
// convention only reproduces with a same-TU definition).
__declspec(noinline) static ClipV4 *ClipVec4Min(ClipV4 *out, const ClipV4 *a, const ClipV4 *b) {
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

__declspec(noinline) static ClipV4 *ClipVec4Max(ClipV4 *out, const ClipV4 *a, const ClipV4 *b) {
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

struct Unk707840Dest;
struct Unk707840Light;
static __declspec(noinline) void FUN_00707840(Unk707840Dest *dest, Unk707840Light *light, i32 face);

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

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

static __declspec(noinline) void FUN_00707840(Unk707840Dest *dest, Unk707840Light *light, i32 face) {
    Unk707da0Mtx inv;
    Unk707da0Mtx tmp;
    Unk707da0Mtx bias;
    i32 i;
    NUVEC *dir;
    f32 far_plane;
    Unk707840Face *src;
    if (light->type == 0) {
        NuMtxInvH((NUMTX *)&inv, (NUMTX *)&light->me0);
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
        NuMtxInvH((NUMTX *)&tmp, (NUMTX *)&src->m);
        NuMtxTranspose((numtx_s *)&dest->entries[i].m, (numtx_s *)&view->m50);
        NuMtxMulH((NUMTX *)&inv, (NUMTX *)&tmp, (NUMTX *)&view->m10);
        NuMtxMulH((NUMTX *)&inv, (NUMTX *)&inv, (NUMTX *)&bias);
        NuMtxInvH((NUMTX *)&inv, (NUMTX *)&inv);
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

#include "../nu2api_types.h"
#include "nu3d_types.h"
#include "nuspecial.h"
#include <stddef.h>
struct Unk707840Light;
struct Unk707840Dest;
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxTranspose(numtx_s *m, numtx_s *m0);

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);

extern "C" void NuVecNorm(nuvec_s *out, nuvec_s *v);
#include "../numath/nuvec4.h"
#include "nugscn_unk.h"

struct SscVec {
    f32 x, y, z;
};

static inline f32 SscLenSq(const SscVec &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline f32 SscDot(const SscVec &a, const SscVec &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline void SscSub(SscVec &o, const SscVec &a, const SscVec &b) {
    o.x = a.x - b.x;
    o.y = a.y - b.y;
    o.z = a.z - b.z;
}

// Stand-in for 0x005db8a0 (lives in unk_007040c0.cpp): gives
// FUN_0073b470 its register convention.
static __declspec(noinline) i32 ShadowSegmentClip(const SscVec *start, const SscVec *end, const SscVec *point, f32 radius0, f32 radius1) {
    __declspec(align(16)) SscVec segment;
    SscVec delta;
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
