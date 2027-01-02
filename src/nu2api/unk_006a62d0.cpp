// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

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

    f32 w; // 0xc
} NUVEC4;

struct numtl_s;
struct NUVEC4;
typedef struct VuVec VuVec;
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVec : NUVEC4 { // size 0x10

    VuVec();

    VuVec(f32 x, f32 y, f32 z, f32 w);

    VuVec(const VuVec *v);

    VuVec(const NUVEC4 &v);

    VuVec &SetPoint(const NUVEC &v);
    VuVec &SetPoint(const NUVEC *v);
    VuVec &Set(const VuVec &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVec &a, const VuVec &b);
    f32 Dot(const VuVec &other) const;
    void Transform(VuVec *out, const struct numtx_s *matrix) const;
    VuVec &operator=(const VuVec &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &operator[](i32 index);
    f32 operator[](i32 index) const;
    VuVec DividedBy(f32 value) const;
    f32 DotPc(const VuVec &other) const;
    VuVec &operator*=(f32 scale);
    VuVec &operator/=(f32 scale);
    VuVec &operator+=(const VuVec &other);
    VuVec &operator-=(const VuVec &other);
    VuVec operator+(const VuVec &other) const;
    VuVec operator-(const VuVec &other) const;
    VuVec operator-() const;
    VuVec operator*(f32 scale) const;
    VuVec operator*(i32 scale) const;
};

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

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

struct nudisplaylist_s;

typedef struct nushadermtldesc_s {
    // size 0x208
    u32 flags;
    u8 pad04[0x40];
    u8 blend_ops[3]; // 0x44
    u8 pad47[0x1c1];
} NUSHADERMTLDESC;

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

    u8 pad02[0x2e];
    struct numtl_s *next; // 0x30
    u8 pad34[0x80];
    NUSHADERMTLDESC shader; // 0xb4
    u8 pad2bc[0x8];
} NUMTL;

struct nudisplay_list_s;
#define NUDLIST_GEOMCALL 0x82
#define NUDLISTITEM_SKIP 0
#define NUDLISTITEM_JUMP 1
#define NUDLISTITEM_CALL 3

typedef struct nudisplaylistitem_s {
    // size 0x10
    u8 type;
    u8 id; // 0x1
    u8 pad02[0x2];
    void *next; // 0x4
    u8 pad08[0x8];
} NUDISPLAYLISTITEM;

extern "C" void DisplayListLinkDynamicMtls(void);
extern "C" void DisplayListSetAlphaPS(NUDISPLAYLISTITEM *, NUDISPLAYLISTITEM *, f32);
extern "C" void DisplayListSwapBuffersPS(void);
extern "C" void NuDisplayListSwapBuffersEndFrame(void);

typedef struct nudisplaylist_s {
    // size 0x44
    struct nudisplay_list_s *scene;
    i32 material_id; // 0x4
    u8 pad08[0x4];
    NUDISPLAYLISTITEM *mtl_item; // 0xc
    u8 pad10[0x14];
    NUDISPLAYLISTITEM *items; // 0x24
    u8 pad28[0x1c];
} NUDISPLAYLIST;

typedef struct nudisplaylistrenderscene_s {
    u8 pad00[0x18];
} NUDISPLAYLISTRENDERSCENE;

#pragma pack(push, 4)
#pragma pack(pop)
#define PC_SHADER_MODEL_1_1 1
extern "C" i32 PCDeviceHardwareVertexProcessingPC;
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct pc_display_clip_object_s {
    // size 0xc
    i32 material_count;
    u8 pad04[0x4];
    i32 *item_indices; // 0x8
} PC_DISPLAY_CLIP_OBJECT;

typedef struct nudisplay_list_s {
    u8 pad00[0x8];
    struct nudisplaylistitem_s *items; // 0x8
    u8 pad0c[0x4];
    i32 clip_count;                       // 0x10
    PC_DISPLAY_CLIP_OBJECT *clip_objects; // 0x14
    u16 *clip_counts;                     // 0x18
    u8 pad1c[0x14];
    u8 *clip_used[2]; // 0x30
    u8 pad38[0x14];
    u32 material_count;                      // 0x4c
    NUMTL **display_materials;               // 0x50
    struct nudisplaylist_s **material_lists; // 0x54
    u8 *material_used[2];                    // 0x58
    u8 pad60[0x8];
    f32 *alpha_values; // 0x68
    u8 pad6c[0x8];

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

    u8 pad78[0x18];
} NUDISPLAY_LIST;

typedef struct nudisplaylistmanager_s {
    // size 0x5f4
    i32 scene_count;
    NUDISPLAY_LIST *scenes[256];  // 0x4
    NUDISPLAY_LIST dynamic_scene; // 0x404
    u8 pad494[0x10];
    u8 *material_used; // 0x4a4
    u8 pad4a8[0x74];
    NUDISPLAYLISTRENDERSCENE *render_scenes[2][24]; // 0x51c
    u8 pad5dc[0x10];
    i32 loading_critical_section; // 0x5ec
    u8 pad5f0[0x4];
} NUDISPLAYLISTMANAGER;

extern "C" NUDISPLAYLISTMANAGER display_list_manager;
#pragma pack(push, 1)
#pragma pack(pop)
struct VuVec;
#pragma pack(push, 1)
#pragma pack(pop)

inline VuVec::VuVec() {
}

template <class T, i32 COUNT> class NuObjectPool {
  public:
    struct Slot {
        u8 storage[(sizeof(T) + 15) & ~15];
    };

    NuObjectPool();

    i32 GetSize() {
        return COUNT;
    }

    T *Get(i32 index) {
        return reinterpret_cast<T *>(&slots[index]);
    }

    bool Contains(T *object);
    i32 IsOccupied(i32 index);
    void SetOccupied(i32 index, bool used);
    void Free(T *object);
    T *Allocate();
    Slot slots[COUNT];
    i8 occupied[(COUNT + 7) / 8];
    i32 next;
};

template <class T, i32 COUNT> NuObjectPool<T, COUNT>::NuObjectPool() {
    memset(occupied, 0, sizeof(occupied));
    next = 0;
}

template <class T, i32 COUNT> bool NuObjectPool<T, COUNT>::Contains(T *object) {
    i32 index = reinterpret_cast<Slot *>(object) - slots;
    return index >= 0 && index < COUNT;
}

template <class T, i32 COUNT> i32 NuObjectPool<T, COUNT>::IsOccupied(i32 index) {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, i32 COUNT> void NuObjectPool<T, COUNT>::SetOccupied(i32 index, bool used) {
    i32 bit = index & 7;
    if (used) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

template <class T, i32 COUNT> void NuObjectPool<T, COUNT>::Free(T *object) {
    i32 index = reinterpret_cast<Slot *>(object) - slots;
    SetOccupied(index, false);
    next = index;
}

template <class T, i32 COUNT> T *NuObjectPool<T, COUNT>::Allocate() {
    i32 i;
    for (i = next; i < COUNT; ++i) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            next = (i + 1) % COUNT;
            return reinterpret_cast<T *>(&slots[i]);
        }
    }
    for (i = 0; i < next; ++i) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            next = (i + 1) % COUNT;
            return reinterpret_cast<T *>(&slots[i]);
        }
    }
    return NULL;
}

template <class T, i32 COUNT> void *operator new(size_t, NuObjectPool<T, COUNT> &pool) {
    return pool.Allocate();
}

struct VirtualStackAllocator { // size 0x10
    u8 owns_memory;            // 0x0
    u8 *cursor;                // 0x4
    u8 *end;                   // 0x8
    u8 *base;                  // 0xc
    VirtualStackAllocator();
    VirtualStackAllocator(i32);
    VirtualStackAllocator(void *, u32);
    VirtualStackAllocator(VirtualStackAllocator &, u32);
    ~VirtualStackAllocator();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocator &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(u32 size);

    void Reset();
};

extern "C" void NuThreadCriticalSectionBegin(i32);
extern "C" void NuThreadCriticalSectionEnd(i32);

inline VuVec::VuVec(const VuVec *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVec::VuVec(const NUVEC4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuVec operator*(f32 scale, const VuVec &v) {
    VuVec result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

static void UpdateMaterialClipBitsPC(NUDISPLAY_LIST *scene);
extern "C" void DisplayProcessMaterialRenderStatesPC(void);

inline void *VirtualStackAllocator::Alloc(u32 size) {
    u8 *memory = cursor;
    cursor += size;
    return memory;
}

inline void *operator new(u32 size, VirtualStackAllocator &allocator) {
    return allocator.Alloc(size);
}

extern NUDISPLAYLISTMANAGER display_list_manager;

static void DisplayUpdateAlphaPC(NUDISPLAY_LIST *scene) {
    i32 object;
    i32 item_index;
    u16 *counts = scene->clip_counts;
    if (scene->alpha_values == NULL) {
        return;
    }
    for (object = 0; object < scene->clip_count; ++object, ++counts) {
        i32 *indices = scene->clip_objects[object].item_indices;
        for (item_index = 0; item_index < *counts; ++item_index) {
            NUDISPLAYLISTITEM *item = &scene->items[indices[item_index]];
            if (item->id != NUDLISTITEM_SKIP && item->type == NUDLIST_GEOMCALL) {
                DisplayListSetAlphaPS(item - 1, item, scene->alpha_values[object]);
            }
        }
    }
}

static void DisplayUpdateClipWordsPC(NUDISPLAY_LIST *scene) {
    u32 *current = (u32 *)scene->clip_used[(scene->render_flags >> 15) & 1];
    u32 *other = (u32 *)scene->clip_used[~(scene->render_flags >> 15) & 1];
    u16 *counts = scene->clip_counts;
    i32 object = 0;
    i32 word;
    i32 byte_index;
    i32 shift;
    i32 index;
    i32 words = (scene->clip_count + 15) / 16;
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
                indices = scene->clip_objects[object].item_indices;
                code = (bits >> shift) & 3;
                if (code == 0) {
                    for (index = 0; index < counts[object]; index++) {
                        item = &scene->items[indices[index]];
                        item->id = NUDLISTITEM_SKIP;
                        item[-1].id = NUDLISTITEM_SKIP;
                    }
                } else if (code == 1) {
                    for (index = 0; index < counts[object]; index++) {
                        item = &scene->items[indices[index]];
                        item->id = NUDLISTITEM_CALL;
                        item[-1].id = NUDLISTITEM_CALL;
                    }
                } else {
                    for (index = 0; index < counts[object]; index++) {
                        item = &scene->items[indices[index]];
                        item->id = NUDLISTITEM_CALL;
                        item[-1].id = NUDLISTITEM_CALL;
                    }
                }
                if (++object >= scene->clip_count) {
                    return;
                }
            }
        }
    }
}

extern "C" void NuDisplayListSwapBuffersEndFrame(void) {
    i32 i;
    NUDISPLAYLISTMANAGER *manager = &display_list_manager;
    NuThreadCriticalSectionBegin(manager->loading_critical_section);
    DisplayListLinkDynamicMtls();
    DisplayListSwapBuffersPS();
    UpdateMaterialClipBitsPC(&manager->dynamic_scene);
    i = 0;
    if (manager->scene_count > 0) {
        NUDISPLAY_LIST **scenes = manager->scenes;
        do {
            NUDISPLAY_LIST *scene = *scenes;
            if ((scene->render_flags & 4) != 0) {
                DisplayUpdateClipWordsPC(scene);
                DisplayUpdateAlphaPC(scene);
            }
            if ((scene->render_flags & 6) != 0) {
                UpdateMaterialClipBitsPC(scene);
            }
            ++i;
            ++scenes;
        } while (i < manager->scene_count);
    }
    for (i = 0; i < 24; ++i) {
        manager->render_scenes[1][i] = manager->render_scenes[0][i];
    }
    DisplayProcessMaterialRenderStatesPC();
    NuThreadCriticalSectionEnd(manager->loading_critical_section);
}

static void UpdateMaterialClipBitsPC(NUDISPLAY_LIST *scene) {
    if (scene == NULL || scene->display_materials == NULL || scene->display_materials[0] == NULL) {
        return;
    }
    u32 flags = scene->render_flags >> 15;
    u8 *current = scene->material_used[flags & 1];
    NUDISPLAYLIST **lists = scene->material_lists;
    i32 bytes = (i32)((scene->material_count + 7) >> 3);
    u8 *other = scene->material_used[~flags & 1];
    i32 material_index = 0;
    for (i32 byte_index = 0; byte_index < bytes; ++byte_index) {
        u8 value = current[byte_index];
        if (value == other[byte_index]) {
            material_index += 8;
        } else {
            i32 bit;
            for (bit = 0; bit < 8; ++bit) {
                i32 enabled = (value >> bit) & 1;
                NUDISPLAYLIST *list = lists[material_index];
                NUMTL *material = scene->display_materials[list->material_id];
                if (material != NULL && enabled != 0) {
                    if (PCDeviceHardwareVertexProcessingPC != PC_SHADER_MODEL_1_1) {
                        enabled = material->shader.blend_ops[0] != 0xff;
                    } else {
                        enabled = material->shader.blend_ops[0] == 0xff ||
                                  material->shader.blend_ops[0] + material->shader.blend_ops[1] + material->shader.blend_ops[2] == 0;
                    }
                }
                if (enabled) {
                    list->mtl_item->id = NUDLISTITEM_SKIP;
                } else {
                    list->mtl_item->id = NUDLISTITEM_JUMP;
                }
                ++material_index;
                if (material_index >= (i32)scene->material_count) {
                    return;
                }
            }
        }
    }
}
