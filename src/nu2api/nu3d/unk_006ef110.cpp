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
extern UnkAnimSceneList PCDisplaySceneList;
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

struct vufnt_s;
extern vufnt_s *system_qfont;
extern u32 NuQFntMode;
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

struct QFntLoadMtl;
extern i32 g_unk029f45f4;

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
#include "../numath/numtx.h"
#include "nucamera.h"
#include <stddef.h>
// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags);

void NuMtxTranspose(numtx_s *m, numtx_s *m0);

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);

struct Unk707da0Mtx {
    f32 f[16];
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntPrintW(VUFNT *font, u16 *text) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL) {
        NuQFntPrintCharW(font, text, NuQFntMode);
    }
}

void NuQFntPrintU(VUFNT *font, char *text);

#include "nuspecial.h"
// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *, f32);

#include "nuhgobj_unk.h"

void NuQFntPrint2dW(VUFNT *font, u16 *text) {
    if (g_unk00fd6554 < 16) {
        g_unk00f3c888[g_unk00fd6554++] = NuQFntMode;
    }
    NuQFntMode = 2;
    NuQFntPrintW(font, text);
    if (g_unk00fd6554 > 0) {
        NuQFntMode = g_unk00f3c888[--g_unk00fd6554];
    }
}

void NuQFntPrint2dU(VUFNT *font, char *text) {
    if (g_unk00fd6554 < 16) {
        g_unk00f3c888[g_unk00fd6554++] = NuQFntMode;
    }
    NuQFntMode = 2;
    NuQFntPrintU(font, text);
    if (g_unk00fd6554 > 0) {
        NuQFntMode = g_unk00f3c888[--g_unk00fd6554];
    }
}

void NuQFntPrint3DW(VUFNT *font, u16 *text) {
    if (g_unk00fd6554 < 16) {
        g_unk00f3c888[g_unk00fd6554++] = NuQFntMode;
    }
    NuQFntMode = 4;
    NuQFntPrintW(font, text);
    if (g_unk00fd6554 > 0) {
        NuQFntMode = g_unk00f3c888[--g_unk00fd6554];
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntPrint3DU(VUFNT *font, char *text) {
    if (g_unk00fd6554 < 16) {
        g_unk00f3c888[g_unk00fd6554++] = NuQFntMode;
    }
    NuQFntMode = 4;
    NuQFntPrintU(font, text);
    if (g_unk00fd6554 > 0) {
        NuQFntMode = g_unk00f3c888[--g_unk00fd6554];
    }
}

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
// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNTRNDR;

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

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntPrintU(VUFNT *font, char *text) {
    u16 encoded[1024];
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL && text != NULL) {
        NuQFntUTF8toQCode(font, text, encoded);
        NuQFntPrintCharW(font, encoded, NuQFntMode);
    }
}

f32 NuQFntStringWidthUTF8Unk(VUFNT *font, char *text);

void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format, ...) {
    char text[1024];
    va_list arguments;
    i32 width;
    i32 left;

    if (g_unk00fd6554 < 16) {
        g_unk00f3c888[g_unk00fd6554++] = NuQFntMode;
    }
    NuQFntMode = 2;
    va_start(arguments, format);
    vsprintf(text, format, arguments);
    va_end(arguments);
    width = (i32)NuQFntStringWidthUTF8Unk(font, text);
    switch (alignment) {
        case 0x10:
            left = x;
            break;
        case 0x20:
            left = x - width;
            break;
        case 0x40:
            left = x - width / 2;
            break;
        default:
            left = x;
            break;
    }
    {
        VUFNT *f = font;
        if (f == NULL) {
            f = system_qfont;
        }
        if (f != NULL) {
            void *stream;
            if (NuQFntMode & 2) {
                stream = NULL;
            } else {
                stream = (char *)*(void **)((char *)f + 0x40) + 4;
            }
            NuQFntMoveRS(stream, (vufnt_s *)f, (f32)left, (f32)y, 0.0f);
        }
    }
    NuQFntPrintU(font, text);
    if (g_unk00fd6554 > 0) {
        NuQFntMode = g_unk00f3c888[--g_unk00fd6554];
    }
}

struct numtl_s;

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

// from lij1 nu2api/nu3d/unk_00705050.cpp
#include <xmmintrin.h>

typedef struct nuvec_sLij1 {
    u8 pad00[0xc];
} NUVECLij1;

typedef struct numtx_sLij1 {
    u8 pad00[0x40];
} NUMTXLij1;

extern struct numtx_s numtx_identity;
struct numtx_sLij1;
typedef struct numtx_sLij1 NUMTXLij1;

struct NUVISIOCTREENODE {
    NUVECLij1 minimum; // 0x0
    u8 pad0c[0x4];
    NUVECLij1 maximum; // 0x10
    u8 pad1c[0x4];
    NUVISIOCTREENODE *children[8]; // 0x20
    i32 child_count;               // 0x40
    i32 inside_count;              // 0x44
    i32 *inside_instances;         // 0x48
    i32 partial_count;             // 0x4c
    i32 *partial_instances;        // 0x50
    u8 pad54[0x4];
    f32 far_clip; // 0x58
};

struct OCTREE_STACK_ENTRY {
    NUVISIOCTREENODE *node; // 0x0
    i32 next_child;         // 0x4
};

extern i32 OctreeDrawBounds;
int FUN_00645110(struct nuvec_s *, struct nuvec_s *, struct numtx_s *, float, int, float *);
typedef i32 (*FUN_00645110_fn)(NUVECLij1 *, NUVECLij1 *, NUMTXLij1 *, f32, i32, f32 *);

static void OctreeSetClipResults(u8 *results, i32 *instances, i32 clip, i32 count) {
    i32 i;
    for (i = 0; i < count; ++i) {
        i32 instance = instances[i];
        results[instance >> 2] |= (u8)(clip << ((instance & 3) * 2));
    }
}

void NuRndrBoundingBox(NUVECLij1 *, NUVECLij1 *, NUMTXLij1 *, u32);

void OctreeRndr(u8 *results, NUVISIOCTREENODE *root, i32 instance_count) {
    OCTREE_STACK_ENTRY stack[128];
    i32 depth;
    if (root == NULL || instance_count == 0) {
        return;
    }
    depth = 0;
    stack[0].node = root;
    stack[0].next_child = 0;
    do {
        NUVISIOCTREENODE *node = stack[depth].node;
        f32 distance;
        i32 clip = ((FUN_00645110_fn)FUN_00645110)(&node->minimum, &node->maximum, &(*(numtx_sLij1 *)&numtx_identity), node->far_clip, 1,
                                                   &distance);
        if (clip != 0) {
            if (clip == 1) {
                if (OctreeDrawBounds != 0) {
                    NuRndrBoundingBox(&node->minimum, &node->maximum, &(*(numtx_sLij1 *)&numtx_identity), 0xff0000ff);
                }
                OctreeSetClipResults(results, node->inside_instances, 1, node->inside_count);
            } else {
                i32 child;
                OctreeSetClipResults(results, node->partial_instances, 2, node->partial_count);
                if (node->child_count == 0 && OctreeDrawBounds != 0) {
                    NuRndrBoundingBox(&node->minimum, &node->maximum, &(*(numtx_sLij1 *)&numtx_identity), 0xff00ff00);
                }
                child = stack[depth].next_child++;
                if (child != node->child_count) {
                    ++depth;
                    stack[depth].next_child = 0;
                    stack[depth].node = node->children[child];
                    continue;
                }
            }
        }
        --depth;
    } while (depth >= 0);
}

struct Unk00705d60Octree {
    NUVISIOCTREENODE *root;
};

struct Unk00705d60Result {
    i32 instance_count;        // 0x0
    Unk00705d60Octree *octree; // 0x4
    u8 pad08[0x18];
    u8 *clip_results; // 0x20
    u8 pad24[0x4];
    u32 flags; // 0x28
};

extern i32 do_octree;

void NuVisiOctree(Unk00705d60Result *result) {
    if (result->octree != NULL && do_octree != 0) {
        OctreeRndr(result->clip_results, result->octree->root, result->instance_count);
        result->flags |= 4;
    } else {
        result->flags &= ~4u;
    }
}

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
struct nuvec_s;

struct Unk00706b50Vert {
    f32 x, y, z, w; // 0x0
    u32 col;        // 0x10
    u8 pad14[0x8];
};

i32 FUN_006d9480(f32 *p, void *material, i32 count);

void drawPortalRectangle(NUVEC *minimum, NUVEC *maximum, i32 colour) {
    Unk00706b50Vert vertices[8];
    vertices[0].x = minimum->x * 0.5 + 0.5;
    vertices[0].y = 0.5 - minimum->y * 0.5;
    vertices[0].z = 1.0f;
    vertices[0].col = (u32)colour;
    vertices[1].x = minimum->x * 0.5 + 0.5;
    vertices[1].y = 0.5 - maximum->y * 0.5;
    vertices[1].z = 1.0f;
    vertices[1].col = (u32)colour;
    vertices[2].x = minimum->x * 0.5 + 0.5;
    vertices[2].y = 0.5 - maximum->y * 0.5;
    vertices[2].z = 1.0f;
    vertices[2].col = (u32)colour;
    vertices[3].x = maximum->x * 0.5 + 0.5;
    vertices[3].y = 0.5 - maximum->y * 0.5;
    vertices[3].z = 1.0f;
    vertices[3].col = (u32)colour;
    vertices[4].x = maximum->x * 0.5 + 0.5;
    vertices[4].y = 0.5 - maximum->y * 0.5;
    vertices[4].z = 1.0f;
    vertices[4].col = (u32)colour;
    vertices[5].x = maximum->x * 0.5 + 0.5;
    vertices[5].y = 0.5 - minimum->y * 0.5;
    vertices[5].z = 1.0f;
    vertices[5].col = (u32)colour;
    vertices[6].x = maximum->x * 0.5 + 0.5;
    vertices[6].y = 0.5 - minimum->y * 0.5;
    vertices[6].z = 1.0f;
    vertices[6].col = (u32)colour;
    vertices[7].x = minimum->x * 0.5 + 0.5;
    vertices[7].y = 0.5 - minimum->y * 0.5;
    vertices[7].z = 1.0f;
    vertices[7].col = (u32)colour;
    FUN_006d9480((f32 *)vertices, 0, 8);
}

inline void *operator new(size_t sz, char **cur) {
    u32 p = ((u32)*cur + 15) & ~15;
    *cur = (char *)(p + sz);
    return (void *)p;
}

inline void *operator new(size_t, void *p) {
    return p;
}

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
typedef struct NUGSCNROOM_s NUGSCNROOM;
struct NUPORTAL;
struct nuvec_s;

typedef struct PortalScene {
    u8 pad00[0x78];
    NUPORTAL *portals; // 0x78
    u8 pad7c[0x4];
    NUGSCNROOM *rooms; // 0x80
    u8 pad84[0x68];
    i32 portal_depth; // 0xec
    u8 padf0[0x8];
    i32 sphere_count; // 0xf8
    u8 padfc[0x4];
    char *spheres; // 0x100
} PortalScene;

void NuRndrSphere(nuvec_s *center, f32 radius, i32 colour, f32 a);

void drawSceneSphere(PortalScene *scene, i32 sphere_index) {
    if (sphere_index != -1 && sphere_index < scene->sphere_count) {
        char *sphere = scene->spheres + sphere_index * 16;
        NuRndrSphere((nuvec_s *)sphere, *(f32 *)(sphere + 0xc), 0x400000, 1.0f);
    }
}

struct PortalScene;

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
#include <stdlib.h>
struct numtl_sLij1_6f6ab0;
struct numtx_sLij1_6f6ab0;
struct vufnt_sLij1_6f6ab0;
typedef struct numtx_sLij1_6f6ab0 NUMTXLij1_6f6ab0;
typedef struct vufnt_sLij1_6f6ab0 VUFNTLij1_6f6ab0;
extern struct vufnt_s *system_qfont;

typedef struct numtx_sLij1_6f6ab0 {
    u8 pad00[0x40];
} NUMTXLij1_6f6ab0;

struct OcclusionManager;
typedef struct numtx_sLij1_6f6ab0 NUMTXLij1_6f6ab0;
extern i32 g_unk00f3c888[16];
extern i32 g_unk00fd6554;
extern u32 NuQFntMode;

typedef struct numtl_sLij1_6f6ab0 {
    u8 pad00[0x2c4];
} NUMTLLij1_6f6ab0;

typedef struct QFntFile_s {
    u8 pad00[0x44];
} QFNTFILE;

void NuQFntMove2d(QFNTFILE *font, f32 x, f32 y, f32 z);

struct OccluderSetLij1_6f6ab0 { // size 0xa0
    OccluderSetLij1_6f6ab0();
    ~OccluderSetLij1_6f6ab0();
    static struct numtl_sLij1_6f6ab0 *ms_pZOnlyMtl3D;
    static struct numtl_sLij1_6f6ab0 *ms_pZOnlyMtl2D;
    static struct numtl_sLij1_6f6ab0 *ms_pAlphaMtl2D;
    void Init(u32, VARIPTR *, VARIPTR);
    struct PC_OCCLUDER_RECORD *occluders; // 0x00
    u32 *indices;                         // 0x04
    u32 capacity;                         // 0x08
    u32 count;                            // 0x0c
    u8 unknown_10[4];                     // 0x10
    bool queries_prepared;                // 0x14
    u8 unknown_15[11];                    // 0x15
    NUMTXLij1_6f6ab0 projection_matrix;   // 0x20
    NUMTXLij1_6f6ab0 query_matrix;        // 0x60
    bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTXLij1_6f6ab0 *);
    void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
    void RenderOccluders(bool) const;
    void OnCameraSet();
    bool IsOccludedSphere(const NUVEC *, f32);
    void PrepareForQueries(const NUMTXLij1_6f6ab0 *, const NUMTXLij1_6f6ab0 *);
    static i32 SortByDepth(const void *, const void *);
    u32 GetCount();
    u32 GetCapacity();
    bool QueriesPrepared();
    void Clear();
};

typedef struct vufnt_sLij1_6f6ab0 VUFNTLij1_6f6ab0;
void NuQFntPrint2dU(struct vufnt_s *, char *);
typedef void (*NuQFntPrint2dU_fn)(VUFNTLij1_6f6ab0 *font, char *text);
extern f32 nuqfnt_space_width;
extern f32 qfnt_len_scale;
extern f32 qfnt_height_scale;
extern f32 qfnt_rezscale_w;
extern f32 qfnt_rezscale_h;
extern f32 qfnt_offscale_x;
extern f32 qfnt_offscale_y;
extern i32 nuqfnt_cs_mode;
extern i32 g_unk00e0e750;
extern i32 NuRndrDoingScreenGrab;
extern i32 NuQFntCSModeStack[16];
extern i32 NuQFntCSModeStackIndex;
void NuQFntPushPrintMode(u32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSetScale(struct vufnt_s *, float, float);
typedef void (*NuQFntSetScale_fn)(VUFNTLij1_6f6ab0 *font, f32 x_scale, f32 y_scale);
void NuQFntSetPointSize(struct vufnt_s *, float, float);
typedef void (*NuQFntSetPointSize_fn)(VUFNTLij1_6f6ab0 *fontp, f32 width, f32 height);
void NuQFntSetColour2d(struct vufnt_s *, unsigned int);
typedef void (*NuQFntSetColour2d_fn)(VUFNTLij1_6f6ab0 *font, u32 colour);

struct VuFntHead00738b90 {
    u8 pad00[0x1c];
    f32 space_width; // 0x1c
    i32 mode;        // 0x20
};

static __forceinline void PushCoordinateSystemSixteenths0070e970() {
    if (NuQFntCSModeStackIndex < 16) {
        NuQFntCSModeStack[NuQFntCSModeStackIndex++] = nuqfnt_cs_mode;
    }
    nuqfnt_cs_mode = 1;
    qfnt_rezscale_h = qfnt_rezscale_w = 0.0625f;
    qfnt_offscale_y = qfnt_offscale_x = 0.0f;
    qfnt_height_scale = qfnt_len_scale = 16.0f;
}

static inline void SetFont0070e970(VUFNTLij1_6f6ab0 *font) {
    if (font == NULL) {
        font = (*(VUFNTLij1_6f6ab0 **)&system_qfont);
    }
    if (font != NULL) {
        ((VuFntHead00738b90 *)font)->mode = 1;
        nuqfnt_space_width = ((VuFntHead00738b90 *)font)->space_width;
    }
}

// from lb1 nu2api/nu3d/unk_00528e10.cpp
struct numtx_s;
struct nuvec_s;
struct vufnt_s;
extern VUFNT *system_qfont;

extern "C" void NuVecCross(struct nuvec_s *out, const struct nuvec_s *left, const struct nuvec_s *right);

void NuQFntPrintV(VUFNT *font, const char *format, char *arguments);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntMoveRS(void *, struct vufnt_s *, float, float, float);
typedef void (*NuQFntMoveRS_fn)(VUFNT *font, f32 x, f32 y, f32 z);
f32 NuQFntGetHeightScale(void);
f32 NuQFntGetLengthScale(void);
float NuQFntStringWidthUTF8Unk(struct vufnt_s *, char *);
typedef f32 (*NuQFntStringWidthUTF8Unk_fn)(VUFNT *font, const char *format, char *arguments);

void PCDebugPrintAligned(u32 colour, f32 x, f32 y, i32 align, const char *format, ...) {
    va_list args;
    f32 width;
    va_start(args, format);
    width = ((NuQFntStringWidthUTF8Unk_fn)NuQFntStringWidthUTF8Unk)(system_qfont, format, args);
    switch (align) {
        case 0x10:
            ((NuQFntMoveRS_fn)NuQFntMoveRS)(system_qfont, x, y, 0.0f);
            break;
        case 0x20:
            ((NuQFntMoveRS_fn)NuQFntMoveRS)(system_qfont, x - width, y, 0.0f);
            break;
        case 0x40:
            ((NuQFntMoveRS_fn)NuQFntMoveRS)(system_qfont, x - width * 0.5, y, 0.0f);
            break;
    }
    NuQFntSetColour(system_qfont, 0x80000000);
    NuQFntPrintV(system_qfont, format, args);
    x += NuQFntGetLengthScale();
    y = y - NuQFntGetHeightScale() * 0.5;
    switch (align) {
        case 0x10:
            ((NuQFntMoveRS_fn)NuQFntMoveRS)(system_qfont, x, y, 0.0f);
            break;
        case 0x20:
            ((NuQFntMoveRS_fn)NuQFntMoveRS)(system_qfont, x - width, y, 0.0f);
            break;
        case 0x40:
            ((NuQFntMoveRS_fn)NuQFntMoveRS)(system_qfont, x - width * 0.5, y, 0.0f);
            break;
    }
    NuQFntSetColour(system_qfont, colour);
    NuQFntPrintV(system_qfont, format, args);
}

// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
typedef struct vufnt_sTcs VUFNTTcs;

struct vufnt_sTcs {
    u8 pad00[0x4c];
};

#define NUQFNT_MODE_2D 0x2
#define NUQFNT_CS_SIXTEENTHS 1
extern "C" void saga_fn_NuQFntPushCoordinateSystem(i32 mode);
void NuQFntPopCoordinateSystem(void);
float NuQFntHeight(struct vufnt_s *);
typedef f32 (*NuQFntHeight_fn)(VUFNTTcs *font);
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
void NuQFntSet(struct vufnt_s *);
typedef void (*NuQFntSet_fn)(VUFNTTcs *font);
void NuQFntSetPointSize(struct vufnt_s *, float, float);
typedef void (*NuQFntSetPointSize_fn_6f46a0)(VUFNTTcs *font, f32 width, f32 height);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct PC_FRAME_STATS {
    u8 pad00[0x4];
    u32 scene_gobjs;       // 0x4
    u32 scene_gobjs_drawn; // 0x8
    u32 blank_gobjs_drawn; // 0xc
    u32 geoms_drawn;       // 0x10
    u8 pad14[0x10];
    u32 opaque_geoms_drawn;      // 0x24
    u32 trans_geoms_drawn;       // 0x28
    u32 primitive_calls;         // 0x2c
    u32 indexed_primitive_calls; // 0x30
    u8 pad34[0x18];
} PC_FRAME_STATS;

extern "C" PC_FRAME_STATS PcFrameStats;
extern "C" void PcFrameStatsReset(void);

typedef struct nuapi_sTcs {
    u8 pad00[0x20];
    f32 fps; // 0x20
    u8 pad24[0x18];
    f32 frame_time; // 0x3c
    u8 pad40[0x50];
} NUAPITcs;

extern "C" NUAPITcs g_unk010497e8;
extern "C" void PCDebugDrawFrameStats(f32, f32);
struct vufnt_sTcs;
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void PcDrawDebugTextf(u32 colour, f32 x, f32 y, i32 align, const char *format, ...);

extern "C" void PCDebugDrawFrameStats(f32 x, f32 y) {
    f32 line_height;
    f32 fps;
    NuQFntPushPrintMode(NUQFNT_MODE_2D);
    saga_fn_NuQFntPushCoordinateSystem(NUQFNT_CS_SIXTEENTHS);
    ((NuQFntSet_fn)NuQFntSet)((*(VUFNTTcs **)&(*(struct vufnt_s **)&system_qfont)));
    ((NuQFntSetPointSize_fn_6f46a0)NuQFntSetPointSize)((*(VUFNTTcs **)&(*(struct vufnt_s **)&system_qfont)), 1.0f, 1.0f);
    line_height = ((NuQFntHeight_fn)NuQFntHeight)((*(VUFNTTcs **)&(*(struct vufnt_s **)&system_qfont))) * 0.800000011920929;
    if (g_unk010497e8.frame_time > 0.0f) {
        fps = 1.0f / g_unk010497e8.frame_time;
    } else {
        fps = 0.0f;
    }
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "FPS %3.1f", fps);
    y += line_height;
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "Scene Gobj drawn %d of %d", PcFrameStats.scene_gobjs_drawn, PcFrameStats.scene_gobjs);
    y += line_height;
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "Opaque Geoms drawn %d", PcFrameStats.opaque_geoms_drawn);
    y += line_height;
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "Trans Geoms drawn %d", PcFrameStats.trans_geoms_drawn);
    y += line_height;
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total 3d geoms drawn %d", PcFrameStats.geoms_drawn);
    y += line_height;
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DIP calls %d", PcFrameStats.indexed_primitive_calls);
    y += line_height;
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DP calls %d", PcFrameStats.primitive_calls);
    y += line_height;
    PcDrawDebugTextf(0x80008080, x, y, 0x10, "Blank 3d Gobjs drawn %d", PcFrameStats.blank_gobjs_drawn);
    NuQFntPopPrintMode();
    NuQFntPopCoordinateSystem();
    PcFrameStatsReset();
}

void OcclusionManager::RenderStats() const {
    if (!initialized || !enabled || NuRndrDoingScreenGrab != 0) {
        return;
    }
    NuQFntPushPrintMode(2);
    PushCoordinateSystemSixteenths0070e970();
    SetFont0070e970((*(VUFNTLij1_6f6ab0 **)&system_qfont));
    ((NuQFntSetScale_fn)NuQFntSetScale)((*(VUFNTLij1_6f6ab0 **)&system_qfont), 0.7f, 0.7f);
    ((NuQFntSetPointSize_fn)NuQFntSetPointSize)((*(VUFNTLij1_6f6ab0 **)&system_qfont), 0.7f, 0.7f);
    NuQFntMove2d((QFNTFILE *)(*(VUFNTLij1_6f6ab0 **)&system_qfont), 112.0f, 112.0f, 0.0f);
    ((NuQFntSetColour2d_fn)NuQFntSetColour2d)((*(VUFNTLij1_6f6ab0 **)&system_qfont), 0x80000000);
    char text[256];
    sprintf(text, "Occluders : %2d, Queries : %2d, Occluded : %2d, Visible : %2d", current_set->count, query_count, occluded_count,
            query_count - occluded_count);
    ((NuQFntPrint2dU_fn)NuQFntPrint2dU)((*(VUFNTLij1_6f6ab0 **)&system_qfont), text);
    NuQFntMove2d((QFNTFILE *)(*(VUFNTLij1_6f6ab0 **)&system_qfont), 112.0 - qfnt_len_scale, 112.0 - qfnt_height_scale, 0.0f);
    ((NuQFntSetColour2d_fn)NuQFntSetColour2d)((*(VUFNTLij1_6f6ab0 **)&system_qfont), 0xff00ffff);
    ((NuQFntPrint2dU_fn)NuQFntPrint2dU)((*(VUFNTLij1_6f6ab0 **)&system_qfont), text);
    if (NuQFntCSModeStackIndex > 0) {
        NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
    }
    if (g_unk00fd6554 > 0) {
        NuQFntMode = g_unk00f3c888[--g_unk00fd6554];
    }
    if (g_unk00e0e750 != 0) {
        current_set->RenderOccluders(false);
    }
}

struct vufnt_sLij1_6f6ab0 {
    u8 pad00[0x1c];
    f32 space_width; // 0x1c
    i32 mode;        // 0x20
    u8 pad24[0x28];
};

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
struct numtx_sLij1_6f6da0;
typedef struct numtx_sLij1_6f6da0 NUMTXLij1_6f6da0;

typedef struct numtx_sLij1_6f6da0 {
    u8 pad00[0x40];
} NUMTXLij1_6f6da0;

typedef struct numtx_sLij1_6f6da0 NUMTXLij1_6f6da0;
struct nugscn_sLij1_6f6da0;
struct nuspecial_sLij1_6f6da0;
struct NUDISPLAYSPECIALLij1_6f6da0;

struct nuhspecial_sLij1_6f6da0 {
    nugscn_sLij1_6f6da0 *scene;                   // 0x0
    nuspecial_sLij1_6f6da0 *special;              // 0x4
    NUDISPLAYSPECIALLij1_6f6da0 *display_special; // 0x8
};

typedef struct nuhspecial_sLij1_6f6da0 NUHSPECIALLij1_6f6da0;

struct nuspecial_sLij1_6f6da0 {
    u8 pad00[0x50];
};

struct NUDISPLAYSPECIALLij1_6f6da0 {
    u8 pad00[0xd0];
};

struct nugscn_sLij1_6f6da0 {
    u8 pad00[0x114];
};

int NuDisplayListRndrSpecial(nuhspecial_sLij1_6f6da0 *sp, numtx_sLij1_6f6da0 *mtx, int a, int b, int c, int, int);
int NuDisplayListRndrSpecial(nuhspecial_sLij1_6f6da0 *sp, numtx_sLij1_6f6da0 *matrix, int skinned, int skin, int weights, int, int);

i32 NuSpecialDrawSmoothSkin(nuhspecial_sLij1_6f6da0 *special, numtx_sLij1_6f6da0 *skin_matrices, numtx_sLij1_6f6da0 *world_matrix) {
    if (special->scene == NULL) {
        return 0;
    }
    if (special->display_special == NULL) {
        return 0;
    }
    return NuDisplayListRndrSpecial(special, world_matrix, 2, (int)skin_matrices, 0, 0, 0);
}

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
struct QfRender70f7f0;
typedef struct vucharidx_sLij1_6f7370 VUCHARIDXLij1_6f7370;
struct numtl_sLij1_6f7370;
struct numtx_sLij1_6f7370;
struct vufnt_sLij1_6f7370;
typedef struct numtx_sLij1_6f7370 NUMTXLij1_6f7370;
typedef struct vufnt_sLij1_6f7370 VUFNTLij1_6f7370;
extern struct vufnt_s *system_qfont;

typedef struct numtx_sLij1_6f7370 {
    u8 pad00[0x40];
} NUMTXLij1_6f7370;

typedef struct numtx_sLij1_6f7370 NUMTXLij1_6f7370;

typedef struct numtl_sLij1_6f7370 {
    // size 0x2c4

    union {
        u16 flags;

        struct {
            i16 in_use : 1;
            i16 flag_02 : 1;
            i16 flag_04 : 1;
            i16 flag_08 : 1;
            i16 sort_layer : 8; // major display sort key
        };
    }; // 0x000

    u8 pad02[0x2c2];
} NUMTLLij1_6f7370;

typedef struct vufnt_sLij1_6f7370 VUFNTLij1_6f7370;

struct vufnt_sLij1_6f7370 {
    u8 pad00[0x10];
    i32 unicode_count; // 0x10
    f32 height;        // 0x14
    f32 baseline;      // 0x18
    f32 space_width;   // 0x1c
    u8 pad20[0x4];
    f32 ic_gap; // 0x24
    u8 pad28[0x4];
    f32 *x_scale; // 0x2c
    f32 *y_scale; // 0x30
    u8 pad34[0x4];
    VUCHARIDXLij1_6f7370 *unicode_map; // 0x38
    u8 pad3c[0x4];
    struct numtl_sLij1_6f7370 *material; // 0x40
    u8 pad44[0x4];
    QfRender70f7f0 *render_data; // 0x48
};

f32 NuQFntPrintJustifiedRSW(void *stream, VUFNTLij1_6f7370 *font, u16 *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 width,
                            f32 line_spacing, u32 colour, NUMTXLij1_6f7370 *matrix);

struct vufntrndr_s {
    u8 pad00[0x6];
    u16 flags; // 0x6
    u8 pad08[0x8];
    i32 unicode_count; // 0x10
    f32 height;        // 0x14
    f32 baseline;      // 0x18
    f32 space_width;   // 0x1c
    u8 pad20[0x4];
    f32 ic_gap; // 0x24
    u8 pad28[0x4];
    f32 *x_scale; // 0x2c
    f32 *y_scale; // 0x30
    u8 pad34[0x4];
    VUCHARIDXLij1_6f7370 *unicode_map; // 0x38
    u8 pad3c[0x4];
    struct numtl_sLij1_6f7370 *material; // 0x40
    u8 pad44[0x8];
};

typedef struct font_stream_anchor_s {
    u8 pad00[0x4];
    u8 stream_anchor; // 0x4
} FONT_STREAM_ANCHOR;

typedef struct vufntrndr_s VUFNTRNDRLij1_6f7370;

f32 NuQFntPrintJustifiedW(struct vufnt_s *font_, u16 *text_, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 width, f32 line_spacing,
                          unsigned int colour_, struct numtx_s *matrix_) {
    VUFNTRNDRLij1_6f7370 *font = (VUFNTRNDRLij1_6f7370 *)font_;
    u16 *text = (u16 *)text_;
    u32 colour = (u32)colour_;
    NUMTXLij1_6f7370 *matrix = (NUMTXLij1_6f7370 *)matrix_;
    if (font == NULL) {
        font = (VUFNTRNDRLij1_6f7370 *)(*(VUFNTLij1_6f7370 **)&system_qfont);
    }
    if (font == NULL) {
        return 0.0f;
    }
    return NuQFntPrintJustifiedRSW(NULL, (VUFNTLij1_6f7370 *)font, text, x, y, z, sx, sy, width, line_spacing, colour, matrix);
}

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
struct numtx_sLij1_6f7440;
typedef struct numtx_sLij1_6f7440 NUMTXLij1_6f7440;

typedef struct numtx_sLij1_6f7440 {
    u8 pad00[0x40];
} NUMTXLij1_6f7440;

typedef struct numtx_sLij1_6f7440 NUMTXLij1_6f7440;
extern i32 g_unk009a7214;
extern i32 g_ShadowDirty;
struct nugscn_sLij1_6f7440;
struct DynLight70ebd0;
extern DynLight70ebd0 *nuspecial_shadow_manager;

struct DynLight70ebd0 {
    u8 pad00[0x12f0];
};

struct nuspecial_sLij1_6f7440;

struct nuhspecial_sLij1_6f7440 {
    nugscn_sLij1_6f7440 *scene;      // 0x0
    nuspecial_sLij1_6f7440 *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_sLij1_6f7440 NUHSPECIALLij1_6f7440;

struct nuspecial_sLij1_6f7440 {
    u8 pad00[0x48];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct nugscn_sLij1_6f7440 {
    u8 pad00[0x114];
};

void *FUN_006f73e0(void *scene_in, void *context);
int NuDisplayListRndrSpecial(struct nuhspecial_sLij1_6f6da0 *, struct numtx_sLij1_6f6da0 *, int, int, int, int, int);
typedef int (*NuDisplayListRndrSpecial_fn)(nuhspecial_sLij1_6f7440 *sp, numtx_sLij1_6f7440 *mtx, int a, int b, int c, int d, int e);

struct Unk73b110Entry {
    u8 pad00[0xb8];
    u8 flags; // 0xb8
    u8 padb9[0x7];
    i32 idx;    // 0xc0
    i32 handle; // 0xc4
    u8 padc8[0x8];
};

struct Unk710ec0Item {
    u8 pad00[0x48];
    u8 *bits; // 0x48
    u8 pad4c[0x20];
    i32 count;               // 0x6c
    Unk73b110Entry *entries; // 0x70
    u8 pad74[0x2];
    u8 flags; // 0x76
    u8 pad77;
    void *vis; // 0x78
};

struct Unk710ec0Vis {
    u8 pad00[0x18];
    i32 f18;  // 0x18
    u8 *bits; // 0x1c
};

struct Unk710ec0Local {
    u8 pad_pad00[0xc];
    u8 pad00[0x110];
    Unk710ec0Item *item; // 0x110
    u8 pad114[0x148];
};

extern i32 g_unk00e1941c;
extern i32 lij1_var_029f4270;

void FUN_006f7440(Unk710ec0Item *item, Unk710ec0Vis *vis, i32 param3) {
    i32 a;
    i32 b;
    i32 i;
    Unk710ec0Local local;
    void *p;
    Unk73b110Entry *e;

    struct {
        void *scene;
        void *special;
        void *e;
    } h;

    vis = (Unk710ec0Vis *)FUN_006f73e0(item->vis, &param3);
    a = (vis != 0 && g_unk00e1941c != 0 && vis->f18 != 0 && g_unk009a7214 != 0);
    b = (g_ShadowDirty != 0 && nuspecial_shadow_manager != 0);
    if ((item->flags & 1) == 0 && lij1_var_029f4270 == 0) {
        p = item->vis;
        if (p == 0) {
            local.item = item;
            h.scene = &local;
        } else {
            h.scene = p;
        }
        for (i = 0; i < item->count; i++) {
            if ((item->entries[i].flags & 2) == 0) {
                continue;
            }
            e = &item->entries[i];
            h.e = e;
            if (b != 0 && (item->bits[e->idx] & 0x20) == 0) {
                continue;
            }
            if (a != 0 && (item->bits[e->idx] & 8) == 0 && ((vis->bits[e->idx >> 3] >> (e->idx & 7)) & 1) == 0) {
                continue;
            }
            if (e != 0 && e->handle != -1 && e->handle != 0) {
                ((NuDisplayListRndrSpecial_fn)NuDisplayListRndrSpecial)((nuhspecial_sLij1_6f7440 *)&h, (numtx_sLij1_6f7440 *)e->handle, 0,
                                                                        0, 0, 0, 0);
            } else {
                ((NuDisplayListRndrSpecial_fn)NuDisplayListRndrSpecial)((nuhspecial_sLij1_6f7440 *)&h,
                                                                        (numtx_sLij1_6f7440 *)((char *)e + 0x40), 0, 0, 0, 0, 0);
            }
        }
    }
}

// from lij1 nu2api/nu3d/unk_00702760.cpp
struct QFntGlyphView;

struct QFntView {
    u8 pad00[0x10];
    i32 count;  // 0x10
    f32 height; // 0x14
    u8 pad18[0x1c];
    QFntGlyphView *glyphs; // 0x34
    void *unicode_map;     // 0x38
};

extern struct vufnt_s *system_qfont;

struct QFntLoadResult {
    u8 pad00[0x24];
    f32 scale; // 0x24
};

extern char g_unk00e0e8f0[];
QFntLoadResult *FUN_006fa9f0(const char **path, i32 a, i32 b);
__declspec(noinline) QFntLoadResult *FUN_006fa9f0(const char **path, i32 a, i32 b);

void FUN_006fade0(i32 a, i32 b) {
    const char *path = g_unk00e0e8f0;
    QFntLoadResult *font = FUN_006fa9f0(&path, a, b);
    *(QFntLoadResult **)&(*(QFntView **)&system_qfont) = font;
    if (font != NULL) {
        font->scale = 1.0f;
    }
}

// from lij1 nu2api/nu3d/unk_00704160.cpp
#include <math.h>
struct NUMTL_PS;
union variptr_u;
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

struct numtl_sLb1;
typedef struct numtx_sLb1 NUMTXLb1;
extern i32 numtl_renderplane;

typedef struct numtlattrib_sLb1 {
    union {
        struct {
            u32 alpha_mode : 4; // bit 0
            u32 filter_mode : 2;
            u32 mip_mode : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2; // bit 14
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 13;
        };

        u32 word;
    };

    u8 pad04[0x4];
} NUMTLATTRIBLb1;

typedef struct numtl_sLb1 {
    // size 0x2c4

    union {
        u16 flags;

        struct {
            i16 in_use : 1;
            i16 flag_02 : 1;
            i16 flag_04 : 1;
            i16 flag_08 : 1;
            i16 sort_layer : 8; // major display sort key
        };
    }; // 0x000

    u8 pad02[0x3e];
    NUMTLATTRIBLb1 attribs; // 0x40
    u8 pad48[0x28];
    f32 opacity; // 0x70
    u8 pad74[0x24c];
    u16 version; // 0x2c0
    u8 pad2c2[0x2];
} NUMTLLb1;

extern "C" void lij1_fn_NuMtlUpdatePS(NUMTLLb1 *material);
extern "C" void NuThreadCriticalSectionBegin(i32 cs);
extern "C" void NuThreadCriticalSectionEnd(i32 cs);
extern i32 lij1_var_029f424c;
extern i32 lij1_var_029f4104;
struct QFntLoadMtlLb1;
extern QFntLoadMtlLb1 **lij1_var_029f4108;
extern u8 *lij1_var_029ef2e8;
extern i32 lij1_var_029f2320;

static void AnimationDiagnosticNoOp(...) {
}

static void FUN_006d46e0(...) {
}

struct QFntLoadMtlLb1 {
    u8 pad00[0x498];
    u32 word; // 0x498
    u8 pad49c[0x10];
    f32 r, g, b; // 0x4ac
    u8 pad4b8[0x10];
    f32 opacity; // 0x4c8
    i16 tex;     // 0x4cc
    u8 pad4ce[0x24a];
    u16 count; // 0x718
    u8 pad71a[0x2];
};

struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);

static QFntLoadMtlLb1 *FUN_006932f0(i32 is_3d, i32 count, u32 plane) {
    QFntLoadMtlLb1 *m = NULL;
    QFntLoadMtlLb1 *prev = NULL;
    i32 i;
    if (count > 0) {
        i32 planebits = (plane & 0xff) << 4;
        i32 n = count;
        do {
            u8 *p = NULL;
            u8 *q = lij1_var_029ef2e8;
            for (i = 0; i < lij1_var_029f2320; i++) {
                if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
                    p = lij1_var_029ef2e8 + i * 0x2c4;
                    break;
                }
                q += 0x2c4;
            }
            if (p == NULL) {
                AnimationDiagnosticNoOp();
            }
            m = (QFntLoadMtlLb1 *)p;
            memset(p, 0, 0x2c4);
            *(f32 *)(p + 0x54) = 1.0f;
            *(f32 *)(p + 0x58) = 1.0f;
            *(f32 *)(p + 0x5c) = 1.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(u32 *)(p + 0x44) |= 0x10;
            *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
            *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
            if (is_3d != 0) {
                NuThreadCriticalSectionBegin(lij1_var_029f424c);
                if (lij1_var_029f4104 == 0x80) {
                    AnimationDiagnosticNoOp();
                } else {
                    lij1_var_029f4108[lij1_var_029f4104] = m;
                    lij1_var_029f4104++;
                    NuThreadCriticalSectionEnd(lij1_var_029f424c);
                }
            } else {
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            ((QFntMtlFlags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
            *(QFntLoadMtlLb1 **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS((NUMTL_PS *)m, is_3d);
    return m;
}

static inline NUMTLLb1 *NuMtlCreate(i32 count) {
    return (NUMTLLb1 *)FUN_006932f0(0, count, numtl_renderplane);
}

static inline void NuMtlUpdate(NUMTLLb1 *mtl) {
    lij1_fn_NuMtlUpdatePS(mtl);
    mtl->version++;
}

struct QFntRenderData {
    u32 colour; // 0x0
    u8 pad04[0x4c];
    f32 x_scale; // 0x50
    f32 y_scale; // 0x54
};

struct QFntLoadView {
    u8 pad00[0x2c];
    f32 *x_scale;    // 0x2c
    f32 *y_scale;    // 0x30
    u32 glyphs;      // 0x34
    u32 unicode_map; // 0x38
    u8 pad3c[0x4];
    QFntLoadMtlLb1 *mtl;           // 0x40
    u32 *color_abgr;               // 0x44
    QFntRenderData *platform_data; // 0x48
};

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
struct QFntLoadResult *FUN_006faa70(char *name, u32 *cursor, u32 limit);
i32 FUN_006c81e0(char *path, u32 *cursor, u32 limit);
void NuTexDestroy(int);

// from lsw2 nu2api/nu3d/nuqfnt.c
typedef struct nudisplaylist_sLsw2 NUDISPLAYLIST;
typedef struct numtlgeomref_s NUMTLGEOMREF;
typedef struct nurndritem_s NURNDRITEM;

typedef struct numtx_sLsw2 {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTXLsw2;

typedef u16 NUWCHAR;
typedef struct numtl_sLsw2 NUMTLLsw2;

typedef struct nucolour3_s {
    float r;
    float g;
    float b;
} NUCOLOUR3;

typedef struct vuchar_s {
    float u;
    float v;
    float w;
} VUCHAR;

typedef struct nufntchar_s {
    float x1;
    float y1;
    float x2;
    float y2;
    unsigned char w;
    unsigned char h;
} NUFNTCHAR;

typedef struct nufnt_s {
    struct nufnt_s *next;
    struct nufnt_s *last;
    float h;
    i16 hi;
    char version;
    char nualloced;
    float b;
    i16 bi;
    i16 icgap;
    NUMTLLsw2 *mtl;
    int nchars;
    unsigned char chrix[256];
    NUFNTCHAR chars[1];
} NUFNT;

typedef struct vucharidx_sLsw2 {
    NUWCHAR unicode;
    NUWCHAR index;
} VUCHARIDXLsw2;

typedef struct vufnt_sLsw2 {
    int version;
    i16 type;
    i16 flags;
    int size;
    int numchars;
    int unicodetablesize;
    float height;
    float baseline;
    float spacewidth;
    int sendid;
    float icgap;
    NUFNT *fnt;
    float *scale_x;
    float *scale_y;
    VUCHAR *chars;

    union {
        unsigned char *a;
        VUCHARIDXLsw2 *w;
    } index_table;

    VARIPTR header;
    NUMTLLsw2 *mtl;
    unsigned int *abgr;
    struct vufnt_pc_s *psdata;
} VUFNTLsw2;

typedef struct vufnt_pc_s {
    unsigned int abgr;
    float x;
    float y;
    float z;
    NUMTXLsw2 mtxLsw2;
    float scale_x;
    float scale_y;
} VUFNT_PC;

#define NUQFNT_OPAQUE 0x2
#define NUQFNT_3D 0x8
#define NUQFNT_Z_READ_ONLY 0x20
#define NUQFNT_Z_BUFFERED 0x40
extern "C" VUFNTLsw2 *NuQFntCreate(NUFNT *font, int flags, int options, VARIPTR *buffer, VARIPTR end);
typedef struct rndrstream_s RNDRSTREAM;

typedef struct numtlattrib_sLsw2 {
    unsigned int alpha : 4;
    unsigned int filter : 2;
    unsigned int fx : 2;
    unsigned int utc : 2;
    unsigned int vtc : 2;
    unsigned int cull : 2;
    unsigned int zmode : 2;
    unsigned int lighting : 2;
    unsigned int colour : 1;
    unsigned int fill : 1;
    unsigned int atst : 3;
    unsigned int aref : 8;
    unsigned int afail : 2;
    unsigned int uvmode : 1;
    unsigned int ot : 1;
    unsigned int shade : 1;
    unsigned int date : 1;
    unsigned int datm : 1;
    unsigned int trackskin : 1;
    unsigned int only2d : 1;
    unsigned int fastblend : 1;
    unsigned int sortpri : 1;
    unsigned int stencil_shadows : 2;
    unsigned int sticky : 1;
    unsigned int mtl_layers : 8;
    unsigned int unknown_54 : 1;
    unsigned int pad : 9;
} NUMTLATTRIBLsw2;

struct numtl_sLsw2 {
    i16 used : 1;
    i16 fromblock : 1;
    i16 intalloc : 1;
    i16 zupd : 1;
    i16 renderplane : 8;
    i16 pad : 4;
    i16 unknown_02;
    NURNDRITEM *rs;
    NUMTLGEOMREF *unknown_08;
    NUMTLGEOMREF *unknown_0c;
    NUMTLGEOMREF *unknown_10; /* a list of them */
    int unknown_14[(0x24 - 0x14) / 4];
    unsigned char unknown_24; /* copied to render items (NuMtlAddRndrItemEx) */
    unsigned char unknown_25;
    i16 unknown_26;
    struct numtl_sLsw2 *snext;
    struct numtl_sLsw2 *slast;
    struct numtl_sLsw2 *next; /* the next pass of a multi-pass material */
    int unknown_34[2];
    NUDISPLAYLIST *dlist_mtl; /* the material's list in a dynamic scene */
    NUMTLATTRIBLsw2 attrib;
    NUCOLOUR3 ambient;
    NUCOLOUR3 diffuse;
    float power;

    union {
        int unknown_64;
        float unknown_64f;
    };

    float unknown_68; /* scaled for "misc/things.nup" (NuGScnLoadFix) */
    float unknown_6c;
    void **anim_textures;
    float alpha;
    i16 tid;
    i16 sort_pri;
    i16 K;
    unsigned char L;
    unsigned char uanmmode;
    unsigned char vanmmode;
    unsigned char unknown_81[3];
    float du;
    float dv;
    float su;
    float sv;
    int unknown_94[(0x9c - 0x94) / 4];
    char context;
    unsigned char fxid;       /* the shader effect: 0x81 and 0x85 are specular */
    unsigned char special_id; /* index into nurndr_forced_mtl_table */
    unsigned char unknown_9f;
    unsigned int fb_mask;
    int unknown_a4[(0xac - 0xa4) / 4];
    float uoffset;
    float voffset;
};

typedef void (*NuMtlUpdate_fn_6fae10)(struct numtl_s *);
typedef void (*NuMtlUpdate_fn)(NUMTLLsw2 *mtl);
extern "C" void NuMtlAddEx(NUMTLLsw2 *mtl, int renderplane);
typedef void nurndrburst_fn(RNDRSTREAM *rs, NUMTXLsw2 *mtxLsw2, int outcode);
extern "C" int NuTexWidth(int tid);
extern "C" int NuTexHeight(int tid);

extern "C" VUFNTLsw2 *NuQFntCreate(NUFNT *font, int flags, int options, VARIPTR *buffer, VARIPTR end) {
    int sort_priority = options >> 16;
    float width;
    float height;
    VUFNTLsw2 *result;
    int i;
    int index;
    options &= 0xffff;
    width = (float)NuTexWidth(font->mtl->tid);
    height = (float)NuTexHeight(font->mtl->tid);
    result = (VUFNTLsw2 *)((buffer->addr + 15) & ~15U);
    buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(*result) + sizeof(VUFNT_PC);
    memset(result, 0, sizeof(*result) + sizeof(VUFNT_PC));
    result->psdata = (VUFNT_PC *)(result + 1);
    result->numchars = font->nchars;
    result->fnt = font;
    result->height = font->hi;
    result->baseline = font->bi;
    result->icgap = font->icgap;
    result->spacewidth = font->chars[0].x2 * width - font->chars[0].x1 * width;
    result->header.void_ptr = buffer->void_ptr;
    *buffer->f32_ptr = result->icgap;
    buffer->addr += 4;
    *buffer->f32_ptr = result->height;
    buffer->addr += 4;
    *buffer->f32_ptr = 1.0f / width;
    buffer->addr += 4;
    *buffer->f32_ptr = 1.0f / height;
    buffer->addr += 4;
    /* The zero words are stored as integers. */
    *buffer->i32_ptr = 0;
    buffer->addr += 4;
    *buffer->i32_ptr = 0;
    buffer->addr += 4;
    *buffer->f32_ptr = result->spacewidth;
    buffer->addr += 4;
    *buffer->i32_ptr = 0;
    buffer->addr += 4;
    result->scale_x = buffer->f32_ptr;
    *buffer->f32_ptr = 1.0f;
    buffer->addr += 4;
    result->scale_y = buffer->f32_ptr;
    *buffer->f32_ptr = 0.5f;
    buffer->addr += 4;
    result->chars = (VUCHAR *)buffer->void_ptr;
    for (i = 0; i < (font->nchars < 256 ? font->nchars : 256); ++i) {
        float x = font->chars[i].x1 * width;
        *buffer->f32_ptr = x;
        buffer->addr += 4;
        *buffer->f32_ptr = font->chars[i].y1 * height;
        buffer->addr += 4;
        *buffer->f32_ptr = font->chars[i].x2 * width - font->chars[i].x1 * width;
        buffer->addr += 4;
    }
    result->index_table.w = (VUCHARIDXLsw2 *)buffer->void_ptr;
    for (i = 0; i < 256; ++i) {
        index = font->chrix[i];
        if (index == 255) {
            index = 0;
        }
        *buffer->char_ptr++ = (char)(i == 32 ? font->nchars : index);
    }
    result->mtl = (NUMTLLsw2 *)((buffer->addr + 15) & ~15U);
    buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(NUMTLLsw2);
    memcpy(result->mtl, font->mtl, sizeof(NUMTLLsw2));
    NuMtlAddEx(result->mtl, options);
    if (flags & NUQFNT_3D) {
        result->mtl->attrib.uvmode = 0;
    } else {
        result->mtl->attrib.uvmode = 1;
    }
    result->mtl->attrib.lighting = 2;
    if (flags & NUQFNT_OPAQUE) {
        result->mtl->attrib.alpha = 0;
    } else {
        result->mtl->attrib.alpha = 1;
    }
    if (flags & NUQFNT_Z_BUFFERED) {
        result->mtl->attrib.zmode = 0;
    } else if (flags & NUQFNT_Z_READ_ONLY) {
        result->mtl->attrib.zmode = 1;
    } else {
        result->mtl->attrib.zmode = 3;
    }
    if (flags & 4) {
        result->mtl->attrib.filter = 1;
    } else if (flags & 0x10) {
        result->mtl->attrib.filter = 2;
    } else {
        result->mtl->attrib.filter = 0;
    }
    result->mtl->sort_pri = (i16)sort_priority;
    ((NuMtlUpdate_fn)((NuMtlUpdate_fn_6fae10)NuMtlUpdate))(result->mtl);
    result->psdata->x = result->psdata->y = result->psdata->z = 0.0f;
    return result;
}

struct vufnt_s *NuQFntLoadPtr(char *name, char *texture_path, i32 flags, i32 plane, union variptr_u *buffer_, union variptr_u *end_) {
    VARIPTR *buffer = (VARIPTR *)buffer_;
    VARIPTR *end = (VARIPTR *)end_;
    VARIPTR saved;
    i32 texture_id;
    char filename[1024];
    QFntRenderData *platform;
    QFntLoadView *reader;
    i32 size;
    QFntLoadView *font = (QFntLoadView *)FUN_006faa70(name, (u32 *)buffer, end->addr);
    u32 address;
    char unused;
    if (font != NULL) {
        return (struct vufnt_s *)(font);
    }
    saved = *buffer;
    buffer->addr = (buffer->addr + 15) & ~15U;
    sprintf(filename, "%s.qfn", name);
    address = buffer->addr;
    size = NuFileLoadBuffer(filename, buffer->void_ptr, end->addr - address);
    if (size != 0) {
        u32 unicode_map;
        u32 relocated;
        font = (QFntLoadView *)buffer->void_ptr;
        reader = font;
        reader->glyphs = reader->glyphs + (u32)font;
        relocated = reader->unicode_map + (u32)font;
        unicode_map = relocated;
        reader->unicode_map = unicode_map;
        buffer->addr = (buffer->addr + size + 15) & ~15U;
        platform = (QFntRenderData *)buffer->void_ptr;
        reader->platform_data = platform;
        buffer->addr += sizeof(*platform);
        platform = reader->platform_data;
        reader->x_scale = &platform->x_scale;
        reader->y_scale = &platform->y_scale;
        reader->color_abgr = &platform->colour;
        if (texture_path == NULL) {
            sprintf(filename, "%s", name);
        } else {
            sprintf(filename, "%s", texture_path);
        }
        texture_id = FUN_006c81e0(filename, (u32 *)buffer, end->addr);
        if (texture_id != 0) {
            font->mtl = (QFntLoadMtlLb1 *)NuMtlCreate(1);
            if (font->mtl != NULL) {
                u32 attribs;
                QFntLoadMtlLb1 *material;
                font->mtl->r = 1.0f;
                font->mtl->g = 1.0f;
                font->mtl->b = 1.0f;
                material = font->mtl;
                material->word = (font->mtl->word & ~0x1000U) | 0x2000U;
                attribs = font->mtl->word;
                font->mtl->word = attribs | 0xc000U;
                font->mtl->opacity = 1.0f;
                font->mtl->word = (font->mtl->word & ~14U) | 1U;
                font->mtl->word |= 0x40000U;
                font->mtl->tex = (i16)texture_id;
                NuMtlUpdate((NUMTLLb1 *)font->mtl);
                return (struct vufnt_s *)(font);
            }
            NuTexDestroy(texture_id);
        }
    }
    FUN_006d46e0(name);
    *buffer = saved;
    return (struct vufnt_s *)(NULL);
}

struct nuvec_s;
struct PrimMtl;

struct PrimMtl {
    u8 pad00[0x74];
    i16 texture_id; // 0x74
    u8 pad76[0x24a];
    u16 version; // 0x2c0
    u8 pad2c2[0x2];
};

static inline void NuMtlUpdate(PrimMtl *material) {
    lij1_fn_NuMtlUpdatePS((numtl_sLb1 *)material);
    ++material->version;
}

// from saga-pc nu2api/nu3d_includes.cpp
void OcclusionManager::Init(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end) {
    if (capacity != 0) {
        sets[0].Init(capacity, buffer, buffer_end);
        sets[1].Init(capacity, buffer, buffer_end);
        occluder_dot_threshold = 0.3f;
        building_set = &sets[0];
        current_set = &sets[1];
        occluder_screen_threshold = -1.0f;
        initialized = true;
        enabled = true;
    }
}

extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end) {
    g_OcclusionManager.Init(capacity, buffer, buffer_end);
}

void NuQFntPrintV(VUFNT *font, const char *fmt, va_list args) {
    char buf[0x400];
    vsprintf(buf, fmt, args);
    NuQFntPrintU(font, buf);
}

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
#include <float.h>
struct numtx_s;

struct nuvec_s;

typedef struct nugscn_sLb1_6f6dd0 {
    u8 pad00[0x1d4];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCNLb1_6f6dd0;

struct nugscn_sLb1_6f6dd0;
struct nuspecial_sLb1_6f6dd0;
struct NUDISPLAYSPECIALLb1_6f6dd0;

struct nuhspecial_sLb1_6f6dd0 {
    struct nugscn_sLb1_6f6dd0 *scene;                   // 0x0
    struct nuspecial_sLb1_6f6dd0 *special;              // 0x4
    struct NUDISPLAYSPECIALLb1_6f6dd0 *display_special; // 0x8
};

struct nuspecial_sLb1_6f6dd0 {
    u8 pad00[0x50];
};

struct NUDISPLAYSPECIALLb1_6f6dd0 {
    u8 pad00[0xd0];
};

struct nuhspecial_sLb1_6f6dd0;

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

static inline void OccluderVertexSet(PostVuVec *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void OccluderCross(NUVEC *dst, const PostVuVec &a, const PostVuVec &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

inline PostVuVec::PostVuVec(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSet(this, x, y, z, w);
}

inline f32 PostVuVec::Dot(const PostVuVec &o) const {
    return x * o.x + y * o.y + z * o.z;
}

inline void PostVuVec::Cross(const PostVuVec &a, const PostVuVec &b) {
    OccluderCross(&xyz, a, b);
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

struct Unk00723da0Entry {
    NUVEC a; // 0x0
    NUVEC b; // 0xc
    NUVEC c; // 0x18
    u8 pad24[0x10];
    u8 t; // 0x34
    u8 pad35[0xf];
};

extern Unk00723da0Entry g_unk029e6520[16];
#define e (&g_unk029e6520[j])
typedef int (*NuDisplayListRndrSpecial_fn_6f6dd0)(nuhspecial_sLb1_6f6dd0 *sp, numtx_s *mtx, int a, int b, int c);

i32 NuSpecialDrawSmoothSkinDwa(nuhspecial_sLb1_6f6dd0 *special, numtx_s *skin_matrices, numtx_s *world_matrix, void *blend_values) {
    if (special->scene == NULL) {
        return 0;
    }
    if (special->display_special == NULL) {
        return 0;
    }
    return ((NuDisplayListRndrSpecial_fn_6f6dd0)NuDisplayListRndrSpecial)(special, world_matrix, 2, (int)skin_matrices, (int)blend_values);
}
