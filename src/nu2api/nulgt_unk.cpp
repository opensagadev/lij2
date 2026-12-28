// from lb1 nu2api/nulgt_unk.cpp

#include "nu3d/nudisplaylist_unk.h"
#include "nu3d/nurndrstat.h"
#include "nucore/common.h"
#include "nucore/nuapi_unk.h"
#include "numath/nutrig_unk.h"
#include <stddef.h>

#include "nucore/numem.h"
#include "nucore/nuthread.h"
#include "numath/nufloat.h"
#include "numath/nuvec.h"

#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

typedef struct nulgtlaser_s { // size 0x38
    NUVEC start;              // 0x00
    NUVEC end;                // 0x0c
    f32 width;                // 0x18
    f32 segment_length;       // 0x1c
    f32 width_wobble;         // 0x20
    f32 end_width_ratio;      // 0x24
    f32 length;               // 0x28
    u8 type;                  // 0x2c
    u8 arc;                   // 0x2d
    u8 padding[2];            // 0x2e
    u32 colour;               // 0x30
    i32 seed;                 // 0x34
} NULGTLASER;

extern i32 NuLgtSeed;

extern i32 NuLgtArcLaserCnt;

extern i32 NuLgtArcLaserFrame;

NULGTLASER NuLgtLaserData[64];

extern i32 NuLgtLaserCnt;

#define NUDLISTITEM_SKIP 0
#define NUDLISTITEM_CALL 3
#define NUDLISTITEM_END 4
#define NUDLISTITEM_JUMP 1 /* continue at the item `next` points to */

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylistitem_s { // size 0x10
    u8 type;                         // 0x0
    u8 id;                           // 0x1
    u8 unknown_02[2];                // 0x2
    void *next;                      // 0x4
    u32 data[2];                     // 0x8
} NUDISPLAYLISTITEM;

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylist_s {         // size 0x44
    struct nudisplay_list_s *scene;      // 0x00
    i32 material_id;                     // 0x04
    struct nurndrlibstate_s *state;      // 0x08
    NUDISPLAYLISTITEM *mtl_item;         // 0x0c
    NUDISPLAYLISTITEM *first;            // 0x10
    NUDISPLAYLISTITEM *mtl_last;         // 0x14
    NUDISPLAYLISTITEM *dynamic_geometry; // 0x18
    u32 texture_slots;                   // 0x1c
    u32 bitfield;                        // 0x20
    NUDISPLAYLISTITEM *items;            // 0x24
    NUDISPLAYLISTITEM *scene_first[2];   // 0x28
    NUDISPLAYLISTITEM *scene_next;       // 0x30
    i32 scene_buffer;                    // 0x34
    i32 scene_item_count;                // 0x38
    u8 unknown_003c[8];                  // 0x3c
} NUDISPLAYLIST;

extern i32 g_unk029f45f4;

typedef struct NUDISPLAYSORTNODE {
    i32 key;
    i32 unknown_04;
    struct NUDISPLAYSORTNODE *next;
} NUDISPLAYSORTNODE;

typedef struct nuwind_s { // size 0x68
    u8 pad0[0x54];
    f32 phase;                   // 0x54
    f32 phase_speed_scale;       // 0x58
    f32 accumulated_time;        // 0x5c
    f32 scaled_accumulated_time; // 0x60
    f32 scale64;                 // 0x64
} NUWIND;

const f64 nu_wind_phase_scale = 1.0 / 256.0;

struct Unk6eaf10;
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state);
void NuMemSet128(void *dst, u8 value, i32 count);

#include "nu3d/numtl.h"

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nusortpri_s {
    i32 sort_pri;                 // 0x00
    NUDISPLAYLISTITEM *items;     // 0x04
    struct nusortpri_s *sys_next; // 0x08
    u8 unknown_0c[0xc];
    u32 sort_flags;                         // 0x18
    struct nudisplay_list_s *display_scene; // 0x1c
    u16 nmtls;                              // 0x20
    u16 mtl_first;                          // 0x22
} NUSORTPRI;

f32 NuFloorF(f32 x);

extern f64 g_unk00851018;
extern f64 g_unk00851088;
extern f64 g_unk0085ad50;
extern f64 g_unk00898298;
extern f64 g_unk008982a0;

// Vertex-colour/normal lookup: reads the 256x256 table at +0x40 (+0x44 in
// the twin below) bilinearly at the wrapped (a, b) position.
struct Unk71f3f0View {
    i32 slots[16];
    f32 *tab40;
    f32 *tab44;
    i32 idx;
    f32 scale;
    i32 pad50;
    f32 off;
};

// One cell holds x in its integer part and z in its fraction.
static __forceinline void Unk71f3f0Lookup(f32 *table, f32 *out, f32 u, f32 v) {
    nuvec_s c0;
    nuvec_s c1;
    nuvec_s c2;
    nuvec_s c3;
    nuvec_s r0;
    nuvec_s r1;
    f32 cell;
    f64 t;
    f64 t2;
    i32 iy = (i32)(v * g_unk008982a0);
    i32 ix = (i32)(u * g_unk008982a0);
    f32 *p = table - (((iy << 8) + ix) << 2);
    cell = *p++;
    c0.x = NuFloorF(cell);
    c0.z = ((cell - c0.x) - g_unk00851018) * 2.0f;
    c0.x = c0.x * g_unk0085ad50 - g_unk00851088;
    cell = *p++;
    c1.x = NuFloorF(cell);
    c1.z = ((cell - c1.x) - g_unk00851018) * 2.0f;
    c1.x = c1.x * g_unk0085ad50 - g_unk00851088;
    cell = *p++;
    c2.x = NuFloorF(cell);
    c2.z = ((cell - c2.x) - g_unk00851018) * 2.0f;
    c2.x = c2.x * g_unk0085ad50 - g_unk00851088;
    cell = *p++;
    c3.x = NuFloorF(cell);
    c3.z = ((cell - c3.x) - g_unk00851018) * 2.0f;
    c3.x = c3.x * g_unk0085ad50 - g_unk00851088;
    t = u * g_unk00898298;
    f32 fu = t - NuFloorF(t);
    r0.x = c0.x * (1.0f - fu) + c1.x * fu;
    r0.z = c0.z * (1.0f - fu) + c1.z * fu;
    r1.x = c2.x * (1.0f - fu) + c3.x * fu;
    r1.z = c2.z * (1.0f - fu) + c3.z * fu;
    t2 = v * g_unk00898298;
    cell = t2 - NuFloorF(t2);
    ((nuvec_s *)out)->x = r0.x * (1.0f - cell) + r1.x * cell;
    ((nuvec_s *)out)->z = r0.z * (1.0f - cell) + r1.z * cell;
    out[1] = 0.0f;
}

extern char g_unk00f221c8[];

extern "C" void *memset(void *, int, unsigned int);
void Unk_006f1640(void);

extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer, u32 end, i32 item_count, i32 material_count, i32 unused5,
                                    i32 unused6, i32 sort_count, i32 unused8, i32 allocate_materials);

struct UnkAnimSceneList;
extern UnkAnimSceneList PCDisplaySceneList;

union MtlDlistPtr {
    NUDISPLAYLISTITEM *dlist_ptr;
    u32 addr;
};

struct DisplayListManagerView {
    i32 scene_count;
    void *scenes[256];
    NUDISPLAY_LIST_VIEW dynamic_scene; // 0x404
    u8 pad488[0x494 - 0x488];
    i32 new_material_count;      // 0x494
    NUMTL **new_materials;       // 0x498
    i32 deleted_material_count;  // 0x49c
    NUMTL **deleted_materials;   // 0x4a0
    u8 *material_used;           // 0x4a4
    u32 default_sort_flags;      // 0x4a8
    MtlDlistPtr material_buffer; // 0x4ac
    u8 *material_buffer_end;     // 0x4b0
    u8 *material_buffers_used;   // 0x4b4
    u8 pad4b8[0x510 - 0x4b8];
    i32 sort_count;       // 0x510
    NUSORTPRI *sort_list; // 0x514
};

struct MtlView74 {
    char pad0[0x74];
    i16 texture_id;
};

struct MtlCursor {
    u8 *addr;
};

static i32 g_unk009a7264 = 8;
void NuDisplayListAddCmd87(void *state, i32);
void NuDisplayListAddCmd87b(void *state, i32);
void NuDisplayListAddMaterialState(void *state, u32 value);
void NuDisplayListAddCmd87c(void *state, void *);
void NuDisplayListAddCmd87d(void *state, void *);

static void Nu3dIncludesItemSetNext(NUDISPLAYLISTITEM *item, void *next) {
    item->next = next;
}

static void *Nu3dIncludesItemGetNext(NUDISPLAYLISTITEM *item) {
    return item->next;
}

static void Nu3dIncludesItemSetCall(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_CALL;
}

static void Nu3dIncludesItemSetSkip(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_SKIP;
}

static void Nu3dIncludesItemSetJump(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_JUMP;
}

static void Nu3dIncludesItemSetEnd(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_END;
}

static void Nu3dIncludesItemSetOp(NUDISPLAYLISTITEM *item, u8 op) {
    switch (op) {
        case NUDLISTITEM_CALL:
            Nu3dIncludesItemSetCall(item);
            break;
        case NUDLISTITEM_SKIP:
            Nu3dIncludesItemSetSkip(item);
            break;
        case NUDLISTITEM_JUMP:
            Nu3dIncludesItemSetJump(item);
            break;
        case NUDLISTITEM_END:
            Nu3dIncludesItemSetEnd(item);
            break;
    }
}

static void Nu3dIncludesItemInit(NUDISPLAYLISTITEM *item, u8 type, u8 op, void *next) {
    item->type = type;
    Nu3dIncludesItemSetNext(item, next);
    Nu3dIncludesItemSetOp(item, op);
}

struct NUMTL_PS;
void AnimationDiagnosticNoOp(void);

struct nudisplay_list_s {
    u8 unknown_00[0x50];
    NUMTL **display_materials; // 0x50
    u8 unknown_54[0x60 - 0x54];
    i32 sort_count;       // 0x60
    NUSORTPRI *sort_pris; // 0x64
};

struct Unk71fe90Obj {
    char pad0[0x3c];
    i32 flag;
};

struct DLNode71ff40 {
    u8 op;
    u8 b;
    u8 pad[2];
    void *arg;
    u8 pad2[8];
};

struct DLState71ff40 {
    void *cur;
    i32 val;
};

struct DLCtx71ff40 {
    char pad0[8];
    DLState71ff40 *st;
    char pad1[8];
    DLNode71ff40 *last;
};

struct DLMtl71ff40 {
    char pad[0x74];
    i16 id;
};

struct DLVertexGroupCursor;
extern DLVertexGroupCursor *NuDisplayListStreamCursor;

// An empty function (0x006fceb0 is a lone `ret`), see nutexanm_gen.cpp.
static void NuErrorUnk006fceb0(...) {
}

// Keeps the calls to the empty hook alive.
void Unk_HookUser_006fceb0_007200b0(void *p) {
    NuErrorUnk006fceb0(p);
}

static i32 g_unk009a7268 = 6;
static i32 g_unk009a726c = 7;

extern "C" f32 NuFsqrt(f32 f);

struct Unk720790Entry {
    char pad0[8];
    i32 count;
};
struct DrawBucket007330f0;
extern DrawBucket007330f0 *g_unk029f4594[];

extern i32 numtl_renderplane;
extern int g_unk029f45f8;
struct NuDisplayScene;
void NuDisplaySceneAddPS(NuDisplayScene *scene);

struct Unk720810Node {
    i32 key;
    char pad4[0x20];
};

struct Unk720810Obj {
    char pad0[0x12c];
    u32 f12c;
};

struct Unk720810Tail {
    char pad0[0xc];
    u8 *next;
};

struct Unk720810Scene {
    char pad0[0x10];
    i32 f10;
    char pad14[0x60 - 0x14];
    i32 node_count;
    Unk720810Node *nodes;
    i32 f68;
    char pad6c[0x74 - 0x6c];
    u32 f74;
    Unk720810Obj *f78;
    char pad7c[0x8c - 0x7c];
    Unk720810Tail *f8c;
};

void Unk_006f1b50(void *scene);

// Empty varargs diagnostic hook (0x006fced0): VC8 sees that it clobbers
// nothing.
static void Unk_006fced0(...) {
}

void Unk_HookUser_006fced0_007200b0(void *p) {
    Unk_006fced0(p);
}

struct Unk720900Link {
    char pad0[0xc];
    Unk720900Link *next;
};

struct Unk720900Scene {
    i32 f0;
    char pad4[0x5c];
    i32 node_count;
    u8 *nodes;
    char pad68[0x8c - 0x68];
    Unk720900Link *f8c;
};

struct Unk720900Views {
    i32 count;
    NUDISPLAY_LIST_VIEW *views[0x100];
};

#define NU_FABS_STORE(destination, source)                                                                                                 \
    do {                                                                                                                                   \
        union {                                                                                                                            \
            f32 value;                                                                                                                     \
            u32 bits;                                                                                                                      \
        } storage;                                                                                                                         \
        u32 bits;                                                                                                                          \
        storage.value = (source);                                                                                                          \
        bits = storage.bits;                                                                                                               \
        bits &= 0x7fffffff;                                                                                                                \
        storage.bits = bits;                                                                                                               \
        (destination) = storage.value;                                                                                                     \
    } while (0)

#include "numath/numtx.h"
#include "numath/nuvec4.h"

struct Unk720f40Disp {
    char pad0[0x40];
    NUMTX mtx;
    f32 min_x, min_y, min_z;
    f32 padsix;
    f32 max_x, max_y, max_z;
    char pad9c[0xc0 - 0x9c];
    i32 ix;
    NUMTX *override;
};

struct Unk720f40Inst {
    char pad0[0x40];

    struct {
        char pad0[0x48];
        NUMTX *m;
    } *mtx;
};

struct Unk720f40List {
    char pad0[0x44];
    NUVEC4 *clip;
    char pad48[0x74 - 0x48];
    u32 render_flags;
};

struct Unk720f40Scene {
    char pad0[0x110];
    Unk720f40List *list;
};

struct Unk720f40Special {
    Unk720f40Scene *scene;
    Unk720f40Inst *inst;
    Unk720f40Disp *disp;
};

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void FUN_006f1bc0(Unk720f40Special *special, NUMTX *m);

static __declspec(noinline) void Unk720f40Abs(NUVEC4 *destination, NUVEC4 *source) {
    NU_FABS_STORE(destination->x, source->x);
    NU_FABS_STORE(destination->y, source->y);
    NU_FABS_STORE(destination->z, source->z);
    NU_FABS_STORE(destination->w, source->w);
}

void NuVecMin(nuvec_s *dst, nuvec_s *a, nuvec_s *b);
void NuVecMax(nuvec_s *dst, nuvec_s *a, nuvec_s *b);

struct nuhspecial_s;

extern i32 g_unk029f4530;
void FUN_006eb8a0(void);

struct Unk7216d0Node {
    char pad0[8];
    Unk7216d0Node *next;
    char padc[8];
    u32 flags;
};

struct Unk7216d0Scene {
    char pad0[0x78];
    struct Unk7216d0Sub *sub;
};

struct Unk7216d0Sub {
    char pad0[0x44];
    i32 f44;
};

struct Unk007213d0Entry {
    char pad0[8];
    u32 *idx;
};

struct Unk007213d0 {
    char pad0[8];
    char *verts;
    i32 padc;
    i32 count;
    Unk007213d0Entry *entries;
    u16 *counts;
    char pad1c[0x14];
    u8 *tab[2];
    char pad38[0x30];
    f32 *vals;
    char pad6c[8];
    u32 flags;
};

void NuSetInnerClamped(struct Unk006f1c80Obj *obj, i32, f32 v);

struct Unk007213b0Data {
    char pad0[0x12c];
    u8 *bits;
};

struct Unk007213b0Obj {
    char pad0[0x10];
    i32 count;
    char pad14[0x64];
    Unk007213b0Data *data; // 0x78
};

static void FUN_007213d0(Unk007213d0 *self) {
    if (self->vals == NULL) {
        return;
    }
    u8 *p = self->tab[(self->flags >> 15) & 1];
    u16 *cnt = self->counts;
    i32 groups = (self->count + 15) / 16;
    i32 i = 0;
    for (i32 g = 0; g < groups; g++) {
        if (((i32 *)p)[g] == 0) {
            i += 16;
            continue;
        }
        for (i32 k = 0; k < 4; k++) {
            u8 b = p[g * 4 + k];
            for (i32 sh = 0; sh < 8; sh += 2) {
                u32 *idx = self->entries[i].idx;
                f32 v = self->vals[i];
                if ((b >> sh) & 3) {
                    for (i32 s = 0; s < cnt[i]; s++) {
                        char *q = self->verts + idx[s] * 16;
                        NuSetInnerClamped((struct Unk006f1c80Obj *)(q - 0x10), (i32)q, v);
                    }
                }
                i++;
                if (i >= self->count) {
                    return;
                }
            }
        }
    }
}

extern i32 g_unk029f557c;
extern void Unk_0058fc70(i32 id);

static void FUN_00721520(Unk007213d0 *scene) {
    Unk_0058fc70(g_unk029f557c);
    u32 *current = (u32 *)scene->tab[(scene->flags >> 15) & 1];
    u32 *other = (u32 *)scene->tab[~(scene->flags >> 15) & 1];
    u16 *counts = scene->counts;
    i32 object = 0;
    i32 word;
    i32 byte_index;
    i32 shift;
    i32 index;
    i32 words = (scene->count + 15) / 16;
    u8 bits;
    u32 code;
    i32 *indices;
    NUDISPLAYLISTITEM *item;

    for (word = 0; word < words; word++) {
        if (current[word] == other[word]) {
            object += 16;
            continue;
        }
        for (byte_index = 0; byte_index < 4; byte_index++) {
            bits = ((u8 *)&current[word])[byte_index];
            for (shift = 0; shift < 8; shift += 2) {
                indices = (i32 *)scene->entries[object].idx;
                code = (bits >> shift) & 3;
                if (code == 0) {
                    for (index = 0; index < counts[object]; index++) {
                        item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
                        item->id = 0;
                        item[-1].id = 0;
                    }
                } else if (code == 1) {
                    for (index = 0; index < counts[object]; index++) {
                        item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
                        item->id = 3;
                        item[-1].id = 3;
                    }
                } else {
                    for (index = 0; index < counts[object]; index++) {
                        item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
                        item->id = 3;
                        item[-1].id = 3;
                    }
                }
                if (++object >= scene->count) {
                    return;
                }
            }
        }
    }
}

struct Unk721800Set {
    struct nudisplay_list_s *scene; // 0x00
    i32 material_count;             // 0x04
    i32 *material_indices;          // 0x08
    Unk721800Set *next;             // 0x0c
};

extern f32 g_unk02a10c44;
f32 NuFloorF(f32 x);
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nurndrlibstate_s { // size 0x34
    u32 unknown_00[2];            // 0x00
    struct numtl_s *mtl;          // 0x08
    u32 unknown_0c[2];            // 0x0c
    i32 tex_id;                   // 0x14
    u16 unknown_18;               // 0x18
    u16 unknown_1a;               // 0x1a
    u16 unknown_1c;               // 0x1c
    i16 konst_id;                 // 0x1e
    i32 global_id;                // 0x20
    i16 lights_id;                // 0x24
    u16 unknown_26;               // 0x26
    u16 unknown_28;               // 0x28
    u16 unknown_2a;               // 0x2a
    i16 camera_id;                // 0x2c
    i16 fog_id;                   // 0x2e
    i16 vertex_groups_id;         // 0x30
    i16 reflection_id;            // 0x32
} NURNDRLIBSTATE;

void NuDisplayListResetStateCache(NURNDRLIBSTATE *state);

struct Unk006f16d0Item;
struct DLVari;
struct DLMtx;
struct DLVec;
union SkinCursor;
struct SkinWeights;
struct SkinGeometry;
struct Unk006f1c80Obj;
struct Unk006f1cd0Obj;
struct numtx_s;

void NuDisplayListLinkItems(Unk006f16d0Item *item, i32 count);
void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix, void *material, void *geometry, void *existing);
i32 Unk_006f18b0(i32 a, i32 b);
void *FUN_006f18c0(SkinCursor *buffer, NUMTX *skin, SkinWeights *weights, SkinGeometry *geometry_in, void **render_geometry, void *unused);
DLMtx *FUN_006f17b0(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag);
i32 Unk_006f1b10(i32 a, i32 b, i32 c);

void Unk_006f1cd0(Unk006f1cd0Obj *obj, i32 b, i32 c);

static __forceinline NUDISPLAYLISTITEM *DisplayListAppendCall(NUDISPLAYLIST *list, u8 type, void *next) {
    list->items->type = type;
    list->items->id = 3;
    list->items->next = next;
    list->items++;
    return list->items - 1;
}

static __forceinline void *DisplayListItemGetNext(NUDISPLAYLISTITEM *item) {
    return item->next;
}

#define DisplayListMaterial(list) (((NUDISPLAY_LIST_VIEW *)(list)->scene)->display_materials[(list)->material_id])

#define DisplayListSetAlphaPS(first, last, alpha) NuSetInnerClamped((Unk006f1c80Obj *)(first), (i32)((i32)(last)), alpha)

#define DisplayListSetShadowCasterFlagPS(first, last, shadow) Unk_006f1cd0((Unk006f1cd0Obj *)(first), (i32)(last), shadow)
struct PartList_s;
void FUN_006f4d60(PartList_s *list, void *state);
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip, i32 clip_screen);

// The fields NuDisplayListBurstRndrSpecial reads.
struct Unk721a80ClipObject { // size 0xc
    i32 material_count;      // 0x00
    i32 *material_ids;       // 0x04
    i32 *item_indices;       // 0x08
};

struct Unk721a80Special {
    u8 pad00[0x80];
    NUVEC bounds_min; // 0x80
    u8 pad8c[4];
    NUVEC bounds_max; // 0x90
    u8 pad9c[0x14];
    Unk721a80ClipObject *clip_objects; // 0xb0
    u8 padb4[8];
    f32 *clip_range;    // 0xbc
    i32 material_index; // 0xc0
};

struct Unk721a80Scene {
    u8 pad00[0x110];
    NUDISPLAY_LIST_VIEW *display_list; // 0x110
};

#include "nu3d/nuhspecial.h"

extern i32 g_unk009a7274;

static void DisplayListProcessGeomPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, f32 alpha, i32 shadow) {
    VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32)) NuDisplayListLinkItems)((Unk006f16d0Item *)list, 2);
    void *next = geometry->next;
    void *prepared = (void *)((i32(*)(i32, i32, i32))Unk_006f18b0)((i32)buffer, (i32)next, (i32)DisplayListMaterial(list));
    void *transform = DisplayListCreateGeomTransformPS((DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), prepared, *packet);
    *packet = transform;
    output[0] = DisplayListAppendCall(list, 0x8c, transform);
    output[1] = DisplayListAppendCall(list, 0x82, prepared);
    DisplayListSetAlphaPS(output[0], output[1], alpha);
    DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

static void DisplayListProcessLightmappedPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                            void **packet, f32 alpha) {
    *(char **)NuDisplayListStreamCursor = (char *)(((u32) * (char **)NuDisplayListStreamCursor + 15) & ~15);
    VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32)) NuDisplayListLinkItems)((Unk006f16d0Item *)list, 3);
    void *next = geometry->next;
    void *lightmap = geometry[-2].next;
    output[0] = DisplayListAppendCall(list, geometry[-2].type, lightmap);
    void *transform = DisplayListCreateGeomTransformPS((DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), next, *packet);
    *packet = transform;
    output[1] = DisplayListAppendCall(list, 0x8c, transform);
    output[2] = DisplayListAppendCall(list, 0x82, next);
    DisplayListSetAlphaPS(output[1], output[2], alpha);
}

static void DisplayListProcessSkinPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, numtx_s *skin, void *weights, i32 shadow) {
    *(char **)NuDisplayListStreamCursor = (char *)(((u32) * (char **)NuDisplayListStreamCursor + 15) & ~15);
    VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32)) NuDisplayListLinkItems)((Unk006f16d0Item *)list, 3);
    void *next = geometry->next;
    void *render_geometry;
    void *skin_packet =
        FUN_006f18c0((SkinCursor *)buffer, skin, (SkinWeights *)weights, (SkinGeometry *)next, &render_geometry, output + 2);
    void *transform =
        DisplayListCreateGeomTransformPS((DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), render_geometry, *packet);
    *packet = transform;
    output[0] = DisplayListAppendCall(list, 0x8c, transform);
    output[1] = DisplayListAppendCall(list, 0x99, skin_packet);
    output[1] = DisplayListAppendCall(list, 0x98, render_geometry);
    DisplayListSetAlphaPS(output[0], output[1], 1.0f);
    DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

static void DisplayListProcessFaceonPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                       f32 alpha) {
    VARIPTR *buffer = ((VARIPTR * (*)(Unk006f16d0Item *, i32)) NuDisplayListLinkItems)((Unk006f16d0Item *)list, 2);
    void *packet =
        FUN_006f17b0((DLVari *)buffer, (DLMtx *)matrix, (DLVec *)DisplayListMaterial(list), (i32 *)DisplayListItemGetNext(geometry));
    output[0] = DisplayListAppendCall(list, 0x90, packet);
    packet = (void *)Unk_006f1b10((i32)buffer, (i32)DisplayListItemGetNext(geometry), (i32)matrix);
    output[1] = DisplayListAppendCall(list, 0x8f, packet);
    DisplayListSetAlphaPS(output[0], output[1], alpha);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
static void DisplayListProcessSpecialItemPC(NUMTL *material, NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, i32 index,
                                            NUDISPLAYLISTITEM **output, void *matrix, void **packet, numtx_s *skin, void *weights,
                                            f32 alpha, i32 shadow) {
    if (geometry->type != 0x8f) {
        if (skin == NULL) {
            if ((*(u32 *)((u8 *)material + 0xb4) & 0x80000000u) != 0 && index > 1 &&
                (geometry[-2].type == 0xb0 || geometry[-2].type == 0xae || geometry[-2].type == 0xaf)) {
                DisplayListProcessLightmappedPC(list, geometry, output, matrix, packet, alpha);
            } else {
                DisplayListProcessGeomPC(list, geometry, output, matrix, packet, alpha, shadow);
            }
        } else {
            DisplayListProcessSkinPC(list, geometry, output, matrix, packet, skin, weights, shadow);
        }
    } else {
        DisplayListProcessFaceonPC(list, geometry, output, matrix, alpha);
    }
}

// Keeps DisplayListProcessSpecialItemPC alive and static until its callers
// (0x0073a000, 0x0073a020) are in this file.
void Unk_InlineUser_00722190(NUMTL *material, NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, i32 count, NUDISPLAYLISTITEM **output,
                             numtx_s *matrix, void **packet, numtx_s *skin, void *weights, f32 alpha) {
    for (i32 i = 0; i < count; i++) {
        DisplayListProcessSpecialItemPC(material, list, &geometry[i], i, output, &matrix[i], packet, skin, weights, alpha, 0);
        DisplayListProcessSpecialItemPC(material, &list[i], &geometry[i], i, output, matrix, packet, skin, weights, alpha, 1);
    }
}

struct Unk722300Tex {
    char pad0[0xf8];
    u8 f8;
    u8 f9;
    u8 fa;
};

struct Unk722300Flag {
    char pad0[1];
    u8 vis;
};

struct Unk722300Item {
    char pad0[4];
    i32 idx;
    char pad8[4];
    Unk722300Flag *flag;
};

struct Unk722300 {
    char pad0[0x4c];
    i32 count;
    Unk722300Tex **table;
    Unk722300Item **items;
    u8 *buf[2];
    char pad60[0x74 - 0x60];
    u32 flags;
};

extern i32 PCDeviceHardwareVertexProcessingPC;

static void FUN_00722300(Unk722300 *s) {
    if (s == 0 || s->table == 0 || s->table[0] == 0) {
        return;
    }
    u32 flags = s->flags >> 15;
    u8 *current = s->buf[flags & 1];
    Unk722300Item **items = s->items;
    i32 bytes = (i32)((u32)(s->count + 7) >> 3);
    u8 *other = s->buf[~flags & 1];
    i32 material_index = 0;
    for (i32 byte_index = 0; byte_index < bytes; ++byte_index) {
        u8 value = current[byte_index];
        if (value == other[byte_index]) {
            material_index += 8;
        } else {
            i32 bit;
            for (bit = 0; bit < 8; ++bit) {
                i32 enabled = (value >> bit) & 1;
                Unk722300Item *item = items[material_index];
                Unk722300Tex *material = s->table[item->idx];
                if (material != 0 && enabled != 0) {
                    if (PCDeviceHardwareVertexProcessingPC != 1) {
                        enabled = material->f8 != 0xff;
                    } else {
                        enabled = material->f8 == 0xff || material->f8 + material->f9 + material->fa == 0;
                    }
                }
                if (enabled) {
                    item->flag->vis = 0;
                } else {
                    item->flag->vis = 1;
                }
                ++material_index;
                if (material_index >= (i32)s->count) {
                    return;
                }
            }
        }
    }
}

// Keeps FUN_007213d0, FUN_00721520 and FUN_00722300 alive and static until
// their caller (0x733f50) is in this file.
void Unk_InlineUser_00733f50(void) {
    FUN_00722300((Unk722300 *)&PCDisplaySceneList.dynamic_scene);
    for (i32 i = 0; i < (*(i32 *)&PCDisplaySceneList); i++) {
        Unk007213d0 *v = (Unk007213d0 *)PCDisplaySceneList.scenes[i];
        if (v->flags & 4) {
            FUN_00721520(v);
            FUN_007213d0(v);
        }
        if (v->flags & 6) {
            FUN_00722300((Unk722300 *)v);
        }
    }
}

struct PartList_s;
void FUN_006f4d60(PartList_s *list, void *state);
void FUN_006eb840(char *p);
void Unk_005e9600(void);

struct Unk722430Node {
    char pad0[8];
    Unk722430Node *next;
    char padc[0x10];
    NUDISPLAY_LIST_VIEW *scene;
    u16 nmtls;
    u16 mtl_first;
};

struct Unk722430State {
    u32 words[9];
};

struct Unk722430Mtl {
    char pad0[0x44];
    u32 word2;
};

void Unk_005e4c40(void) {
    NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble, NUVEC *start, NUVEC *delta, i32 colour, f32 end_width,
                f32 length) {
    i32 i;
    if (NuLgtLaserCnt >= 64) {
        return;
    }

    NuLgtLaserData[NuLgtLaserCnt].arc = 0;
    NuLgtLaserData[NuLgtLaserCnt].type = (u8)type;
    NuLgtLaserData[NuLgtLaserCnt].width = width;
    NuLgtLaserData[NuLgtLaserCnt].width_wobble = width_wobble;
    NuLgtLaserData[NuLgtLaserCnt].segment_length = segment_length;
    NuLgtLaserData[NuLgtLaserCnt].end_width_ratio = end_width / width;
    NuLgtLaserData[NuLgtLaserCnt].length = length;
    NuLgtLaserData[NuLgtLaserCnt].start = *start;
    NuLgtLaserData[NuLgtLaserCnt].end.x = delta->x + start->x;
    NuLgtLaserData[NuLgtLaserCnt].end.y = delta->y + start->y;
    NuLgtLaserData[NuLgtLaserCnt].end.z = delta->z + start->z;
    NuLgtLaserData[NuLgtLaserCnt].colour = colour;
    // The original tests the arc cursor here, even for a straight laser.
    if ((NuLgtArcLaserFrame & 1) == 0 || NuLgtLaserData[NuLgtArcLaserCnt].seed == 0) {
        NuLgtLaserData[NuLgtLaserCnt].seed = NU_LGT_RAND();
    }
    for (i = 0; i < 6; ++i) {
        NU_LGT_RAND();
    }
    ++NuLgtLaserCnt;
}

struct Unk00723da0Entry {
    NUVEC a;
    NUVEC b;
    NUVEC c;
    f32 f4, f5, f6, f7;
    u8 t;
    char pad35[3];
    u32 color;
    u32 k9;
    i32 rnd;
};

Unk00723da0Entry g_unk00f31d48[16];

extern i32 g_unk029e3ad4;

struct Unk007233b0Slot {
    i32 material;
    f32 u0, v0, u1, v1;
};

Unk007233b0Slot g_arr00f51b80[4];
extern numtx_s vpc_vport_mtx;
extern NUMTX g_unk009a6f90;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;
// Two of the header's statics, renamed: this file also defines the global
// NuPrim2DAddCLR (0x723fc0), and calls an external NuASin.
#define NuPrim2DAddCLR NuPrim2DAddCLRLocal
#define NuASin NuASinLocal
#include "numath/nuinline_fn_unk.h"
#undef NuASin
#undef NuPrim2DAddCLR
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, struct PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void *NuScratchAlloc128(i32 size);
extern "C" void NuScratchRelease(void);
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m);
void Unk_00691d80(NUVEC4 *out, NUVEC4 *input, f32 scale);
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" f32 NuFsqrt(f32 f);

extern NUMTX g_unk009a70d0;
extern i32 g_unk029e6408;
#define e (&g_unk00f31d48[j])
#undef e

void NuLgtArcLaserEx(u8 t, NUVEC *a, NUVEC *b, NUVEC *c, f32 f4, f32 f5, f32 f6, f32 f7, i32 colour, u32 k9) {
    i32 i;
    u32 red;
    u32 green;
    u32 blue;
    u32 alpha;
    u32 channel;
    u8 *bytes = (u8 *)&colour;

    channel = ((u32)colour >> 24) * 2;
    if (channel > 255) {
        channel = 255;
    }
    alpha = channel << 24;
    blue = bytes[2] * 2;
    if (blue > 255) {
        blue = 255;
    }
    green = ((u32)colour & 0xff00) * 2;
    if (green > 0xff00) {
        green = 0xff00;
    }
    red = (colour & 0xff) * 2;
    if (red > 255) {
        red = 255;
    }

    if (NuLgtArcLaserCnt >= 16) {
        return;
    }

    g_unk00f31d48[NuLgtArcLaserCnt].t = t;
    g_unk00f31d48[NuLgtArcLaserCnt].a = *a;
    g_unk00f31d48[NuLgtArcLaserCnt].b = *b;
    g_unk00f31d48[NuLgtArcLaserCnt].c = *c;
    g_unk00f31d48[NuLgtArcLaserCnt].f4 = f4;
    g_unk00f31d48[NuLgtArcLaserCnt].f5 = f5;
    g_unk00f31d48[NuLgtArcLaserCnt].f6 = f6;
    g_unk00f31d48[NuLgtArcLaserCnt].f7 = f7;
    g_unk00f31d48[NuLgtArcLaserCnt].color = (red << 16) | green | blue | alpha;
    g_unk00f31d48[NuLgtArcLaserCnt].k9 = k9;
    if ((NuLgtArcLaserFrame & 1) == 0 || g_unk00f31d48[NuLgtArcLaserCnt].rnd == 0) {
        g_unk00f31d48[NuLgtArcLaserCnt].rnd = (NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff);
    }
    for (i = 0; i < 6; ++i) {
        NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff;
    }
    ++NuLgtArcLaserCnt;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuLgtArcLaser(u8 type, NUVEC *start, NUVEC *end, NUVEC *bend, f32 width, f32 segment_length, f32 wobble, f32 bend_amount, i32 colour) {
    NuLgtArcLaserEx(type, start, end, bend, width, segment_length, wobble, bend_amount, colour, 0);
}

void Unk_005e4fe0(void) {
}

void Unk_005e4ff0(void) {
}

void Unk_005e5000(void) {
}

i32 Unk_005e5010(void) {
    return NuLgtLaserCnt + NuLgtArcLaserCnt > 0;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuLgtSetArcMatEx(i32 type, i32 material, f32 u0, f32 v0, f32 u1, f32 v1) {
    if (type >= 4) {
        return;
    }
    g_arr00f51b80[type].material = material;
    g_arr00f51b80[type].u0 = u0;
    g_arr00f51b80[type].v0 = v0;
    g_arr00f51b80[type].u1 = u1;
    g_arr00f51b80[type].v1 = v1;
}

extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d) {
    g_arr00f51b80[0].u0 = a;
    (*(i32 *)g_arr00f51b80) = mat;
    g_arr00f51b80[0].v0 = b;
    g_arr00f51b80[0].u1 = c;
    g_arr00f51b80[0].v1 = d;
}

#include "nu3d/nucamera.h"

struct NU_POST_BLOOM_PARAMETERS { // size 0x54
    i32 enabled;                  // 0x00
    f32 near_angle;               // 0x04
    f32 near_scale;               // 0x08
    f32 far_angle;                // 0x0c
    f32 far_scale;                // 0x10
    f32 intensity;                // 0x14
    i32 clear_screen;             // 0x18
    f32 blur_iterations;          // 0x1c
    f32 blend;                    // 0x20
    f32 threshold;                // 0x24
    i32 directional;              // 0x28
    NUVEC direction;              // 0x2c
    f32 direction_near_angle;     // 0x38
    f32 direction_far_scale;      // 0x3c
    f32 direction_far_angle;      // 0x40
    f32 direction_near_scale;     // 0x44
    f32 direction_bias;           // 0x48
    f32 unknown_4c;               // 0x4c
    f32 unknown_50;               // 0x50
};

extern "C" NUCAMERA global_camera;
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuPow(f32 x, f32 y);
i16 NuASin(f32 sin);

extern u32 g_unk029f4638;
extern u32 *g_unk029e3c58;
extern i32 *g_unk029ee870;

struct Unk726b80Vtx {
    f32 x, y, z;
};

extern i32 g_unk029f4634;
extern u32 g_unk029f463c;
extern NUVEC g_NumtlUnk_29f1968[8];
extern i32 g_unk029f2b14;

static f32 Unk726b80Fdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

struct Unk7258f0Cyl {
    f32 centre[3];
    f32 axis[3];
    f32 side[3];
    f32 unk24;
    f32 up[3];
};

struct Unk7272d0Face {
    f32 x, y, z;
    i32 count; // vertices in the face
};

void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);

struct NUDISPLAY_LIST_VIEW;
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer, u32 end, i32 item_count, i32 material_count, i32 unused5,
                                    i32 unused6, i32 sort_count, i32 unused8, i32 unused9);

// 16-byte display-list item.
struct DynItem732a40 {
    u8 type;
    u8 id;
    u8 *next; // 0x04
    u32 pad8[2];
};

// Display-list special material, saga NUDISPLAYLISTSPECIAL.
struct DynList732a40 {
    void *scene;     // 0x00
    i32 material_id; // 0x04
    u32 pad8;
    DynItem732a40 *mtl_item; // 0x0c
    u32 pad10[2];
    DynItem732a40 *dynamic_geometry; // 0x18
};

struct Unk6eaf10;
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state);

extern char *g_unk009a7830;
struct Unk71fe90Obj;
struct QFntLoadMtl;
struct NUMTL_PS;

extern f64 g_unk00851088;
extern f64 g_unk0085ad50;
extern f64 g_unk00898298;
extern f64 g_unk008982a0;
extern i32 g_unk009a7270;
extern i32 g_unk009a7274;
extern i32 NuLgtSeed;
extern i32 g_unk009a727c;
extern f32 g_unk02a10c44;

f64 g_unk00851088 = 1.0;
f64 g_unk0085ad50 = 0.0078125;
f64 g_unk00898298 = 256.0;
f64 g_unk008982a0 = -256.0;
i32 g_unk009a7270 = 1;
i32 g_unk009a7274 = 1;
i32 NuLgtSeed = 12345;
i32 g_unk009a727c = 1;
f32 g_unk02a10c44 = 0.0f;
