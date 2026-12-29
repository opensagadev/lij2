// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp

#include "../../../batman/pcsettings_unk.h"
#include "../../nucore/common.h"
#include "../../nucore/nuapi_unk.h"
#include "../../nucore/numem.h"
#include "../../nucore/nustub.h"
#include "../../numath/numtx.h"
#include "../../numath/numtx_api.h"
#include "../../numath/nuvec.h"
#include "../../numath/nuvec4.h"
#include "../nu3d_types.h"
#include "../nudisplaylist_unk.h"
#include "../nurndrlibscene.h"
#include "../nurndrstat.h"
#include "pc_types.h"
#include <stdio.h>

f32 RndrStateTransformScale = 1.0f;
__declspec(align(16)) NUMTX RndrStateScaledTransform = {0};
i32 g_unk00b05984 = 0;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

typedef struct numoviegrabinfo_s {
    i32 width;    // 0x00
    i32 height;   // 0x04
    i32 bpp;      // 0x08
    void *buffer; // 0x0c
} NUMOVIEGRABINFO;

typedef struct NUDISPLAYMODE {
    i32 width;
    i32 height;
    i32 f8;
    i32 fc;
} NUDISPLAYMODE;

void NuEffectTexDestroy(struct nueffecttex_s *t_);

struct nueffecttex_s;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
struct nueffecttex_s;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

extern char g_nuScreenDumpPending;
extern char *g_nuScreenDumpName;
extern i32 g_nuScreenDumpIndex;
extern i32 g_nuScreenDumpUnk029d1050;
extern i32 g_nuScreenDumpUnk029d1054;

void NudxFw_GrabThumbnailScreenshotAsBMP(i32 a, i32 b);
int NuFileOpen(char *path, int mode);
i32 PcGetValue009d5900();
i32 PcGetValue009d58fc();
int NuFileWrite(int file, void *data, int size);
void NuFileClose(int file);
void NudxFw_ReleaseThumbnailScreenshotData();

extern i32 PCDeviceHardwareVertexProcessingPC;

struct MovieGrabChunk {
    i32 f0;
    i32 f4;
    i32 f8;
    i32 fc;
};

extern i32 g_unk029f1ab4[];
extern MovieGrabChunk g_unk029f1ac4[];

// The worker thread count, handles and work chunks are one object: writes to
// the chunks reload the count.
struct MovieGrabThreads {
    i32 count;
    i32 handles[4];
    MovieGrabChunk chunks[4];
};

MovieGrabThreads g_movieGrabThreads;
extern "C" __declspec(dllimport) i32 __stdcall CreateThread(i32 security, i32 stack, void *start, void *param, i32 flags, i32 id);
i32 FUN_006e8f40(i32 n, i32 *handles);

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForMultipleObjectsEx(unsigned long, void *const *, int, unsigned long, int);
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

i32 FUN_006e8f40(i32 n, i32 *handles);

// from lij1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
#include <xmmintrin.h>
void PCGraphicsError(...);
i32 FUN_006e8f40(i32 n, i32 *handles);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForMultipleObjectsEx(unsigned long, void *const *, int, unsigned long, int);
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

i32 FUN_006e8f40(i32 n, i32 *handles) {
    if (n > 1) {
        if (WaitForMultipleObjectsEx(n, (void *const *)handles, 1, 0xffffffff, 1)) {
            PCGraphicsError();
            return 0;
        }
        for (i32 i = 0; i < n; i++) {
            i32 code;
            if (GetExitCodeThread((void *)handles[i], (unsigned long *)&code) == 0x103 || !CloseHandle((void *)handles[i])) {
                PCGraphicsError();
                return 0;
            }
        }
    }
    return 1;
}

i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *fn)(void *)) {
    i32 n = g_movieGrabThreads.count;
    i32 chunk = (end - start) / n;
    if (chunk < minsz) {
        chunk = minsz;
    }
    if (chunk > end - start) {
        chunk = end - start;
    }
    i32 count = 0;
    i32 pos = 0;
    for (i32 i = 0; i < g_movieGrabThreads.count; i++) {
        g_movieGrabThreads.chunks[i].fc = -1;
        g_movieGrabThreads.chunks[i].f4 = pos;
        pos = pos += chunk;

        if (pos > end) {
            g_movieGrabThreads.chunks[i].f0 = -1;
            g_movieGrabThreads.chunks[i].f4 = 0;
            g_movieGrabThreads.chunks[i].f8 = 0;
            break;
        }
        g_movieGrabThreads.chunks[i].f0 = i;
        g_movieGrabThreads.chunks[i].f8 = pos;
        count++;
    }
    g_movieGrabThreads.chunks[count - 1].f8 = end;
    for (i32 i = 1; i < count; i++) {
        g_movieGrabThreads.handles[i] = CreateThread(0, 0, (void *)fn, &g_movieGrabThreads.chunks[i], 0, 0);
    }
    fn(&g_movieGrabThreads.chunks[0]);
    return FUN_006e8f40(count - 1, &g_movieGrabThreads.handles[1]) != 0;
}

struct MovieVtx {
    f32 x, y, z, rhw;
    u32 color;
    f32 u, v;
};

struct MovieVB;

struct MovieVBVtbl {
    void *pad0[2];
    u32(__stdcall *Release)(MovieVB *);
    void *pad1[8];
    i32(__stdcall *Lock)(MovieVB *, u32, u32, void **, u32);
    i32(__stdcall *Unlock)(MovieVB *);
};

struct MovieVB {
    MovieVBVtbl *vtbl;
};

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 pool, u32 fvf, void *out);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, struct HANDLE *shared_handle);

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

struct GeomStripEntry { // size 0x78
    u8 pad0[0x18];
    i32 segments; // 0x18
    u8 pad1c[0x78 - 0x1c];
};

struct GeomStripDesc {
    i32 f0;
    i32 count; // 0x04
    i32 f8;
    GeomStripEntry *entries; // 0x0c
};

struct GeomStrip {
    GeomStripDesc *desc; // 0x00
    u8 pad4[0x18 - 4];
    void *instances; // 0x18
    void *vertices;  // 0x1c
    void *indices;   // 0x20
};

struct GeomStripVtx { // size 0x10
    f32 u, v;
    f32 pad8[2];
};

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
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
#ifdef __cplusplus
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;
    f32 Dot(const VuVec &other) const;
#endif
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef __declspec(align(16)) VuVec PC_GEOMETRY_BASIS_VECTOR;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
    NUVEC position;                 // 0x0
    f32 w;                          // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nuinstsurfgeom_gen.h
struct PC_GEOMETRY_SORT_ITEM { // size 0xc
    u32 output_index;          // 0x0
    f32 distance_squared;      // 0x4
    u32 unknown_08;            // 0x8
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_OUTPUT { // size 0x50
    PC_GEOMETRY_CORNER corners[4];  // 0x00
    NUVEC basis_axis;               // 0x40
    f32 distance_squared;           // 0x4c
} PC_GEOMETRY_OUTPUT;

static f32 Nu3dPcIncludesVuVecLengthSq(const VuVec &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static void PcVecSub(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

extern "C" NUVEC4 PcGeometryDistanceOrigin;

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);

struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

struct RelObj {
    virtual void __stdcall v0();
    virtual void __stdcall v1();
    virtual void __stdcall Release();
};

struct RelHolder {
    char pad0[0x18];
    RelObj *a;
    RelObj *b;
    RelObj *c;
};

struct Unk006e94b0Arg {
    char pad0[4];
    u32 start;
    u32 end;
    u32 done;
};
struct Unk006f3fe0Out;
extern Unk006f3fe0Out *g_nuInstSurfGeomUnk029f3ecc;

struct Unk006e92e0Geom {
    char pad0[0x10];
    u32 *tris;
};

extern Unk006e92e0Geom *g_unk029f1b04;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
struct PC_GEOMETRY_INPUT {         // size 0x70
    PC_GEOMETRY_CORNER corners[4]; // 0x00
    NUVEC basis_weights;           // 0x40
    u32 pad4c;
    f32 output_w[4];     // 0x50
    i32 skin_indices[3]; // 0x60
    u8 skin_weights[4];  // 0x6c
};

struct PC_GEOMETRY_GROUP { // size 0xc
    u32 element_count;     // 0x0
    u32 first_element;     // 0x4
    u32 transform_index;   // 0x8
};

struct PC_DYNAMIC_GEOMETRY {
    u32 pad0[2];
    u32 matrix_count; // 0x08
    u32 padc[2];
    NUMTX *matrices; // 0x14
};

struct Unk006e9c90Arg {
    char pad0[8];
    i32 f8;
    PC_GEOMETRY_INPUT *elements; // 0x0c
    PC_GEOMETRY_GROUP *groups;   // 0x10
};

struct Unk006e9c90Item {
    i32 v;
    i32 pad[3];
};

extern PC_DYNAMIC_GEOMETRY *g_unk00fb44a4;
extern Unk006e9c90Arg *g_unk00fb44a8;
extern i32 g_unk00fb44ac;
extern PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk00fd64ec;
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *)(void *));

static void PcVecAdd(NUVEC &result, const NUVEC &a, const NUVEC &b) {
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
}

static void PcVecScale(NUVEC &result, const NUVEC &v, f64 scale) {
    f32 s = (f32)scale;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
}

struct MovieGrabSrc {
    char pad0[0xc];
    i32 *indices;
};

struct MovieSortElem {
    int a;
    float key;
    int c;
};

int MovieQuickSort(MovieSortElem *items, int output, int left, int right) {
    MovieSortElem pivot;
    MovieSortElem swap;
    int first = left;
    int last = right;
    int middle = first + (last - first) / 2;
    swap = items[left];
    items[left] = items[middle];
    items[middle] = swap;
    pivot = items[left];
    while (left < right) {
        while (items[right].key < pivot.key && left < right) {
            right--;
        }
        if (left != right) {
            swap = items[left];
            items[left] = items[right];
            items[right] = swap;
            left++;
        }
        while (items[left].key > pivot.key && left < right) {
            left++;
        }
        if (left != right) {
            swap = items[right];
            items[right] = items[left];
            items[left] = swap;
            right--;
        }
        items[left] = pivot;
    }
    middle = left;
    left = first;
    right = last;
    if (left < middle) {
        MovieQuickSort(items, output, left, middle - 1);
    }
    if (right > middle) {
        MovieQuickSort(items, output, middle + 1, right);
    }
    return 1;
}

i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest, i32 count) {
    i32 i;
    for (i = 0; i < count; ++i) {
        dest[i] = g_nuInstSurfGeomUnk00fd64ec[src->indices[i * 3]];
    }
    return 1;
}

void NuScreenDumpRequest_005e9390(char *name, i32 index, i32 a, i32 b) {
    g_nuScreenDumpName = name;
    g_nuScreenDumpPending = 1;
    g_nuScreenDumpIndex = index;
    g_nuScreenDumpUnk029d1050 = a;
    g_nuScreenDumpUnk029d1054 = b;
}

extern CD3DCoreGrab g_d3dCoreGrab;

class CD3DCore {
  public:
    void FUN_0052b0e0(char flag);
    void FUN_0052bb00(char a, char b, i32 mode);
    void FUN_0052b1c0();
};

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
// (there the colour follows in the same struct; here it is its own variable)
union PC_HG_SHADOW_STATE { // size 0xc

    struct {        // size 0xc
        i32 state0; // 0x0
        i32 state1; // 0x4
        i32 state2; // 0x8
    };

    NUVEC direction;
};

extern f32 g_rndr_29f462c;

extern f32 g_rndr_29f4628;

struct RndrV3;
extern RndrV3 g_rndr_29dcc34;
extern u32 g_rndr_299658c;

void Unk_005e93d0(void) {
}

struct Unk006ea580Surface {
    char pad0[4];
    u16 width;
    u16 height;
};

extern i32 g_unk029dcc24;
struct GRAPHICS_RENDER_TEXTURE;
GRAPHICS_RENDER_TEXTURE *g_unk029dcc28;

struct Unk006ea3e0Surface {
    char pad0[0x34];
    i32 f34;
};

extern i32 g_unk029dcc2c;
extern "C" void PCDeviceClear(u32 count, const struct RECT *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil);

struct Unk006ea520Obj {
    char pad0[0x30];
    i32 f30;
};

extern i32 g_unk_009a2194;
struct nueffecttex_s;
extern nueffecttex_s *g_unk029dcc08;
void FUN_006ea4b0(Unk006ea520Obj *obj);

struct CD3DCoreStretch2 {
    void FUN_0052d240(GRAPHICS_RENDER_TEXTURE *texture);
};

struct CD3DCoreStretch {
    void FUN_0052d320(GRAPHICS_RENDER_TEXTURE *texture);
};

void Unk_006e40d0(...);

void FUN_006ea4b0(Unk006ea520Obj *obj);

struct PC_EFFECT_SURFACE {
    void Reset();
};

extern PC_EFFECT_SURFACE g_unk029dddd0;
extern PC_EFFECT_SURFACE g_unk029ddd94;

void FUN_005e9400(void) {
    g_unk029dddd0.Reset();
    g_unk029ddd94.Reset();
}

void Unk_005e9420(void) {
}

void Unk_005e9430(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance, f32 far_distance) {
    (*(union PC_HG_SHADOW_STATE *)&g_rndr_29dcc34).direction = *direction;
    g_rndr_29f4628 = near_distance;
    g_rndr_29f462c = far_distance;
    g_rndr_299658c = ((colour >> 1) & 0x007f7f7fu) + (colour & 0xff000000u) * 2u;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_PACKET { // size 0x68
    NUMTX matrix;            // 0x00
    void *ellipse;           // 0x40
    void *cylinder;          // 0x44
    void *third_shape;       // 0x48
    i32 state0;              // 0x4c
    i32 state1;              // 0x50
    i32 state2;              // 0x54
    i32 state_byte;          // 0x58
    f32 near_value;          // 0x5c
    f32 far_value;           // 0x60
    u8 ellipse_count;        // 0x64
    u8 cylinder_count;       // 0x65
    u8 third_count;          // 0x66
    u8 sequence;             // 0x67
};

extern i32 PCShadowPacketSequence;

struct PC_HG_SHADOW_PACKET PCShadowPackets[280];

extern i32 PCShadowPacketCount;

extern i32 g_unk029dcc50;
extern "C" void PCDeviceReleaseTexture(void **texture);
struct UnkIBuf;
extern UnkIBuf *g_unk029dcc44;

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, void *data, u32 stride);
extern i32 g_unk029f4634;
extern u32 g_unk029f4638;
extern u32 g_unk029f463c;
extern u32 *g_unk029e3c58;
extern i32 *g_unk029ee870;

extern "C" void PCDeviceSetVertexShader(struct IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceSetPixelShader(struct IDirect3DPixelShader9 *shader);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);
extern "C" void PCDeviceSetVertexDeclaration(void *decl);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);
extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
MovieVB *g_unk029dcc30_vb;

void MovieGrab_CreateQuadVB();

extern "C" void PCDeviceSetWorldIdentity(void);
extern void *g_unk029dcc40;
extern void *g_unk029dcc40;
void FUN_00727880(i32 a, i32 b);

void MovieGrab_CreateQuadVB(void);

void FUN_005e9490(i32 v) {
    g_unk029dcc50 = v;
}

struct Unk6eaf10 {
    i32 f0;
    i32 f4;
    char pad8[2];
    i16 fa;
    i32 fc;
    i16 f10;
    char pad12[6];
    i16 f18;
    i16 f1a;
    char pad1c[4];
    i16 f20;
};

struct Unk6eac90Group {
    void *ellipse;
    void *cylinder;
    void *third;
    u8 ellipse_count;
    u8 cylinder_count;
    u8 third_count;
    u8 joint;
};

struct Unk6eac90Obj {
    char pad0[0x19c];
    Unk6eac90Group *groups;
    u8 disabled;
};

extern i32 g_unk009a727c;

extern UnkAnimSceneList PCDisplaySceneList;

extern i32 g_unk029ee87c;
extern i32 g_unk00fd50a4;
struct DLVertexGroupCursor;
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern char g_unk00f221c8[];
void Unk_006e40e0(void);

i32 Unk_005e95f0(void) {
    return g_unk029ee87c;
}

struct Unk006eae00Obj {
    i32 f0;
    i32 f4;
};

static __declspec(noinline) void Unk_006eae00(Unk006eae00Obj *o, i32 v) {
    o->f4 = v;
}

// Keeps Unk_006eae00 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae00(Unk006eae00Obj *o, i32 v) {
    Unk_006eae00(o, v);
}

struct Unk006eae10Obj {
    u8 f0;
    u8 f1;
};

static __declspec(noinline) void Unk_006eae10(Unk006eae10Obj *o) {
    o->f1 = 3;
}

// Keeps Unk_006eae10 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae10(Unk006eae10Obj *o) {
    Unk_006eae10(o);
}

static __declspec(noinline) void Unk_006eae20(Unk006eae10Obj *o) {
    o->f1 = 0;
}

// Keeps Unk_006eae20 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae20(Unk006eae10Obj *o) {
    Unk_006eae20(o);
}

static __declspec(noinline) void Unk_006eae30(Unk006eae10Obj *o) {
    o->f1 = 1;
}

// Keeps Unk_006eae30 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae30(Unk006eae10Obj *o) {
    Unk_006eae30(o);
}

static __declspec(noinline) void Unk_006eae40(Unk006eae10Obj *o) {
    o->f1 = 4;
}

// Keeps Unk_006eae40 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae40(Unk006eae10Obj *o) {
    Unk_006eae40(o);
}

struct PcDlItem { // size 0x10
    u8 type;      // 0x0
    u8 id;        // 0x1
    u8 pad2[2];
    void *next; // 0x4
    u32 data[2];
};

static __forceinline void PcItemSetOpCases(PcDlItem *item, u8 op) {
    switch (op) {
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

static __declspec(noinline) void PcItemSetOp(PcDlItem *item, u8 op) {
    PcItemSetOpCases(item, op);
}

// Keeps PcItemSetOp alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae50(PcDlItem *item, u8 *op) {
    PcItemSetOp(item, op[0]);
    PcItemSetOp(item + 1, op[1]);
}

static __declspec(noinline) void PcItemInit(PcDlItem *item, u8 type, u8 op, void *next) {
    item->type = type;
    item->next = next;
    PcItemSetOpCases(item, op);
}

struct PcDlStream {
    u8 pad0[0x24];
    PcDlItem *cursor; // 0x24
};

static __declspec(noinline) PcDlItem *PcStreamAdd(PcDlStream *s, u8 type, void *next) {
    s->cursor->type = type;
    s->cursor->id = 3;
    s->cursor->next = next;
    s->cursor++;
    return s->cursor - 1;
}

// Keeps PcStreamAdd alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae90(PcDlStream *s, u8 *type, void **next) {
    PcStreamAdd(s, type[0], next[0]);
    PcStreamAdd(s + 1, type[1], next[1]);
}

// Keeps PcItemInit alive and static; the exe has no reference to it.
void Unk_InlineUser_006eaec0(PcDlItem *item, u8 *op, void **next) {
    PcItemInit(item, op[0], op[1], next[0]);
    PcItemInit(item + 1, op[2], op[3], next[1]);
}

// write it here

void Unk_005e9600(void) {
}

void NuRndrSetAmbientLightPS(NUVEC *colour) {
    render_state.ambient_intensity.x = colour->x;
    render_state.ambient_intensity.y = colour->y;
    render_state.ambient_intensity.z = colour->z;
    render_state.global_id++;
    render_state.lights_id++;
    render_state.light_packet_cache = 0;
}

struct SpecState {
    numtx_s mtx;
    NUVEC colour;
    NUVEC direction;
};

struct numtx_s;
numtx_s *NuCameraGetViewportMtx(void);

struct Unk_b1038c {
    nuvec_s pos;
    f32 invw;
};

i32 NuRndrStateSetSpecularLight(const numtx_s *matrix, const NUVEC *colour) {
    (*(SpecState *)&render_state.specular_mtx).mtx = *matrix;
    (*(SpecState *)&render_state.specular_mtx).colour = *colour;
    ++render_state.global_id;
    ++render_state.lights_id;
    render_state.light_packet_cache = 0;
    return 1;
}

void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const numtx_s *matrix, const NUVEC *colour) {
    (*(SpecState *)&render_state.specular_mtx).mtx = *matrix;
    (*(SpecState *)&render_state.specular_mtx).colour = *colour;
    (*(SpecState *)&render_state.specular_mtx).direction = *direction;
    ++render_state.global_id;
    ++render_state.lights_id;
    render_state.light_packet_cache = 0;
}

struct DLVertexGroupCursor {
    union {
        u32 addr;
        u32 *u32_ptr;
        f32 *f32_ptr;
        void *void_ptr;
    };
};

// The render state as 0x006eb680 and 0x006eb840 see it.
struct DLVertexGroupSource {
    u8 count;
    u8 pad1;
    u8 flags;
    u8 pad3;
    i8 *values;
};

extern void *nuspecial_vertex_states;

extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
numtx_s *NuCameraGetScissorMtx(void);
void NuVpGetPosition2(f32 *x, f32 *y);
void NuVpGetSize2(f32 *width, f32 *height);

struct Unk6eb4c0Out {
    VuVec pos;
    VuVec a[3];
    VuVec b[3];
    VuVec c[3];
    VuVec d[3];
    numtx_s mtx;
    NUVEC t;
};

struct Unk6eb4c0Src {
    u8 pad0[0x28];
    NUVEC pos;  // 0x28
    NUVEC b[3]; // 0x34
    NUVEC a[3]; // 0x58
    NUVEC d[3]; // 0x7c
    NUVEC c[3]; // 0xa0
    u8 pad_c4[0x180 - 0xc4];
    numtx_s mtx; // 0x180
    NUVEC t;     // 0x1c0
};

void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, u32 colour, f32 density, f32 a, f32 b) {
    render_state.fog_values[0] = near_distance;
    render_state.fog_values[1] = far_distance;
    render_state.fog_colour = colour;
    render_state.unknown_260[0] = density;
    render_state.fog_packet_cache = 0;
    render_state.unknown_260[1] = a;
    render_state.unknown_260[2] = b;
    ++render_state.global_id;
    ++render_state.fog_id;
}

// from lij1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp
struct DLVertexGroupSourceLij1 {
    u8 count; // 0x0
    u8 pad01;
    u8 flags; // 0x2
    u8 pad03;
    i8 *values; // 0x4
};

extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern void *nuspecial_vertex_states;

void *DisplayListBuildVertexGroupPacket(void *unused) {
    DLVertexGroupCursor *cursor;
    u32 *packet;
    f32 *output;
    i8 *values;
    i32 i;

    if (((DLVertexGroupSourceLij1 *)nuspecial_vertex_states) != 0) {
        NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
        cursor = NuDisplayListStreamCursor;
        packet = cursor->u32_ptr;
        *packet = ((DLVertexGroupSourceLij1 *)nuspecial_vertex_states)->count;
        cursor->addr += sizeof(u32);
        *cursor->u32_ptr = ((DLVertexGroupSourceLij1 *)nuspecial_vertex_states)->flags;
        cursor->addr += sizeof(u32);
        output = cursor->f32_ptr;
        cursor->addr += ((((DLVertexGroupSourceLij1 *)nuspecial_vertex_states)->count + 3) / 4) * 0x10;
        values = ((DLVertexGroupSourceLij1 *)nuspecial_vertex_states)->values;
        for (i = 0; i < ((DLVertexGroupSourceLij1 *)nuspecial_vertex_states)->count; ++i) {
            *output++ = (f32)*values++;
        }
        return packet;
    }
    return 0;
}

void FUN_005e9de0(NUGLOBALRNDRSTATE *p) {
    *p = render_state;
    p->fog_packet_cache = 0;
    p->camera_packet_cache = 0;
    p->light_packet_cache = 0;
    p->konst_packet_cache = 0;
    p->reflection_packet_cache = 0;
    p->p1dc = 0;
}

extern i32 nuspecial_vertex_noffsets;
extern u32 nuspecial_vertex_offsets;

void FUN_006eb840(char *p);

extern NUMTX RndrStateTransform;

u8 *Unk_005e9e20(void) {
    return ((u8 *)&render_state);
}

void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, nuvec_s *v_) {
    f32 *v = (f32 *)v_;
    render_state.const_alpha = c;
    render_state.const_alpha_enabled = a;
    render_state.const_tint_enabled = b;
    if (v) {
        render_state.const_tint.x = v[0];
        render_state.const_tint.y = v[1];
        render_state.const_tint.z = v[2];
    }
    i32 one = 1;
    render_state.global_id += one;
    render_state.konst_id += one;
    render_state.konst_packet_cache = 0;
}

struct NuRndrStateMtl {
    u8 pad0[0x30];
    NuRndrStateMtl *next; // 0x30
    u8 pad34[0x60 - 0x34];
    f32 transform_scale; // 0x60
    u8 pad64[0x99 - 0x64];
    u8 material_kind; // 0x99
};

void NuRndrStateSetTransform(const NUMTX *matrix) {
    f32 temporary;

    RndrStateTransformScale = 1.0f;
    RndrStateTransform = *matrix;
    temporary = RndrStateTransform.m01;
    RndrStateTransform.m01 = RndrStateTransform.m10;
    RndrStateTransform.m10 = temporary;
    temporary = RndrStateTransform.m02;
    RndrStateTransform.m02 = RndrStateTransform.m20;
    RndrStateTransform.m20 = temporary;
    temporary = RndrStateTransform.m21;
    RndrStateTransform.m21 = RndrStateTransform.m12;
    RndrStateTransform.m12 = temporary;
    RndrStateScaledTransform = RndrStateTransform;
}

void FUN_006eb840(char *p);

i32 NuInstSurfGeom::DestroyPS() {
    NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b38);
    NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b3c);
    return 1;
}
