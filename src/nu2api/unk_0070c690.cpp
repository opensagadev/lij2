// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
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

static void NuWarning(const char *format, ...) {
}

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

typedef i32 NUFILE;
extern "C" NUFILE NuFileOpen(const char *, i32);
extern "C" void NuFileClose(NUFILE file);
extern "C" i64 NuFileOpenSize(NUFILE file);
extern "C" i32 NuFileRead(NUFILE file, void *buffer, i32 size);
extern "C" i32 NuFileExtConvert(char *destination, char *path, i32 size);
struct nudisplaylist_s;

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
    u8 pad34[0x8];
    struct nudisplaylist_s *display_list; // 0x3c
    u8 pad40[0x280];
    u16 version; // 0x2c0
    u8 pad2c2[0x2];
} NUMTL;

struct NUGSCN_s;
struct nudisplay_list_s;

typedef struct nudisplaylist_s {
    // size 0x44
    struct nudisplay_list_s *scene;
    u8 pad04[0x40];
} NUDISPLAYLIST;

extern "C" void NuDisplaySceneAdd(struct nudisplay_list_s *);
struct nutexdim_s;

typedef struct NUGSCN_s {
    u8 pad00[0x4];
    // size 0x20c
    i32 *texture_ids;
    i32 texture_count;            // 0x8
    struct nutexdim_s **textures; // 0xc
    struct numtl_s **materials;   // 0x10
    u8 pad14[0x14];
    i32 special_count; // 0x28
    u8 pad2c[0x14];
    i32 frame_reset_marker;              // 0x40
    struct NUGSCN_s **additional_scenes; // 0x44
    u8 pad48[0x20];
    i32 num_texture_anims;                                     // 0x68
    struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x6c
    u16 *texture_anim_ids;                                     // 0x70
    u8 pad74[0xa4];
    struct nudisplay_list_s *display_list; // 0x118
    u8 pad11c[0x54];
    i32 character_version_selector; // 0x170
    u8 pad174[0x68];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e8[0x14];
    u32 legacy_format; // 0x1fc
    u8 pad200[0xc];
} NUGSCN;

extern "C" void NuGScnCreatePS(NUGSCN *, VARIPTR *, VARIPTR *);
extern "C" void NuGScnFixupTIDs(NUGSCN *);
extern "C" void NuGScnFixupPS(NUGSCN *);
extern "C" void NuTexAnimAddList(void *list);

typedef struct PC_TEXTURE_ANIM_ENV {
    // size 0xec
    void *program;
    u8 pad04[0xd8];
    struct numtl_s *material; // 0xdc
    u16 *texture_ids;         // 0xe0
    u8 pade4[0x4];
    u32 flags; // 0xe8
} PC_TEXTURE_ANIM_ENV;

extern "C" PC_TEXTURE_ANIM_ENV *NuTexAnimEnvCreate(VARIPTR *, struct numtl_s *, u16 *, void *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct nutexdim_s {
    u8 pad00[0x18];
    i32 ref_count; // 0x18
    u8 pad1c[0xc];
} NUTEXDIM;

typedef struct nudisplay_list_s {
    // size 0x90
    const char *name;
    u8 pad04[0x44];
    i8 *visibility_flags; // 0x48
    u8 pad4c[0x20];
    i32 special_count; // 0x6c
    u8 pad70[0x4];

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

typedef struct NUHGOBJ_TEXTURE_ANIM {
    // size 0x20
    char *name;
    u8 pad04[0xc];
    struct numtl_s *material; // 0x10
    u8 pad14[0xc];
} NUHGOBJ_TEXTURE_ANIM;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0xc];
    struct numtl_s **materials; // 0xc
    u8 pad10[0x50];
    i32 texture_count;              // 0x60
    NUHGOBJ_TEXTURE_ANIM *textures; // 0x64
    u8 pad68[0xa8];
    struct nudisplay_list_s *display_list; // 0x110
    u8 pad114[0xb0];
} NUHGOBJ_EVAL;

struct NUHGOBJ_EVAL;

#pragma pack(push, 1)
#pragma pack(pop)

struct VuVec;
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 NuStrICmp(const char *a, const char *b);
extern "C" i32 NuGScnUploadGfxDataFromFilePS(VARIPTR *, VARIPTR, NUFILE);
extern "C" i32 NuTexCreateNative(NUTEXDIM *);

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

typedef struct nuapi_s {
    u8 pad00[0x80];
    i32 loading_hgobj;               // 0x80
    i32 force_shadows_on_characters; // 0x84
    u8 pad88[0x8];
} NUAPI;

extern "C" NUAPI g_unk010497f8;
extern "C" void NuSevereWarning(const char *format, ...);
extern "C" NUHGOBJ_EVAL *NuGHGRead(char *, VARIPTR *, VARIPTR);
extern "C" void *NuPtrBlockFix(void *);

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

typedef struct SCENE_INGEST_FILE_HEADER { // size 0x8
    u8 unknown_00[8];                     // 0x0
} SCENE_INGEST_FILE_HEADER;

typedef struct SCENE_INGEST_SCENE_HEADER {
    // size 0x10
    i32 version;
    u8 pad04[0xc];
} SCENE_INGEST_SCENE_HEADER;

typedef struct SCENE_INGEST_FILE {
    // size 0x20
    SCENE_INGEST_FILE_HEADER file;
    u8 pad08[0x18];
} SCENE_INGEST_FILE;

typedef struct SCENE_INGEST_TEXTURE_ANIMATION {
    // size 0x20
    struct SCENE_INGEST_TEXTURE_ANIMATION *next;
    struct SCENE_INGEST_TEXTURE_ANIMATION *previous; // 0x4
    u16 *texture_ids;                                // 0x8
    i16 texture_count;                               // 0xc
    u8 flags;                                        // 0xe
    u8 pad0f;
    NUMTL *material;                  // 0x10
    PC_TEXTURE_ANIM_ENV *environment; // 0x14
    char *name;                       // 0x18
    char *program_name;               // 0x1c
} SCENE_INGEST_TEXTURE_ANIMATION;

typedef struct SCENE_INGEST_TEXTURE_PROGRAM {
    // size 0x28
    struct SCENE_INGEST_TEXTURE_PROGRAM *next;
    struct SCENE_INGEST_TEXTURE_PROGRAM *previous; // 0x4
    char name[32];                                 // 0x8
} SCENE_INGEST_TEXTURE_PROGRAM;

inline void *VirtualStackAllocator::Alloc(u32 size) {
    u8 *memory = cursor;
    cursor += size;
    return memory;
}

inline void *operator new(u32 size, VirtualStackAllocator &allocator) {
    return allocator.Alloc(size);
}

extern void *GHGTextureProgramsPC;
PC_TEXTURE_ANIM_ENV *NuTexAnimEnvCreate(VARIPTR *buffer, NUMTL *material, u16 *texture_ids, void *program);
void NuTexAnimAddList(void *animation);
extern "C" void NuGScnFixupTIDs(NUGSCN *scene);

static NUGSCN *NuReadGraphicsData(VARIPTR *buffer, VARIPTR *buffer_end, char *path, SCENE_INGEST_FILE *scene_data) {
    NUGSCN *scene;
    void *data;
    SCENE_INGEST_TEXTURE_PROGRAM *program;
    i32 version;
    i32 i;
    u32 texture_count;
    u32 end;
    if (scene_data == NULL) {
        char converted_path[1024 + 1];
        NUFILE file;
        i32 remaining;
        i32 uploaded;
        NuFileExtConvert(converted_path, path, sizeof(converted_path) - 1);
        file = NuFileOpen(converted_path, 0);
        if (file == 0) {
            NuWarning("%s", path);
            return NULL;
        }
        remaining = (i32)NuFileOpenSize(file);
        buffer->addr = (buffer->addr + 31) & ~31u;
        uploaded = NuGScnUploadGfxDataFromFilePS(buffer, *buffer_end, file);
        remaining -= uploaded;
        buffer->addr = (buffer->addr + 31) & ~31u;
        data = buffer->void_ptr;
        buffer->addr += remaining;
        NuFileRead(file, data, remaining);
        NuFileClose(file);
    } else {
        data = scene_data;
    }
    data = (SCENE_INGEST_FILE_HEADER *)data + 1;
    version = ((SCENE_INGEST_SCENE_HEADER *)data)->version;
    data = (SCENE_INGEST_SCENE_HEADER *)data + 1;
    scene = *(NUGSCN **)NuPtrBlockFix(data);
    if (scene->character_version_selector > 0) {
        if (version < 0 || version > 2) {
            NuSevereWarning("Your Character version is %d, whereas the Engine only accepts Character versions from %d to %d", version, 0,
                            2);
        }
    } else if (version < 0 || version > 2) {
        NuSevereWarning("Your Scene version is %d, whereas the Engine only accepts Scene versions from %d to %d", version, 0, 2);
    }
    if (version < 2) {
        scene->legacy_format = 1;
    }
    NuGScnCreatePS(scene, buffer, buffer_end);
    for (i = 0; i < scene->texture_count; ++i) {
        NUTEXDIM *texture = scene->textures[i];
        if (texture->ref_count < 0) {
            scene->texture_ids[i] = (i32)0xabcdabcd;
        } else {
            scene->texture_ids[i] = NuTexCreateNative(texture);
        }
    }
    NuGScnFixupTIDs(scene);
    texture_count = 0;
    for (i = 0; i < scene->num_texture_anims; ++i) {
        end = (u32)scene->texture_animations[i].texture_ids + scene->texture_animations[i].texture_count;
        if (end > texture_count) {
            texture_count = end;
        }
    }
    for (end = 0; end < texture_count; ++end) {
        u16 index = scene->texture_anim_ids[end];
        scene->texture_anim_ids[end] = (u16)scene->texture_ids[index];
    }
    for (i = 0; i < scene->num_texture_anims; ++i) {
        SCENE_INGEST_TEXTURE_ANIMATION *animation = &scene->texture_animations[i];
        animation->next = NULL;
        animation->previous = NULL;
        animation->texture_ids = scene->texture_anim_ids + (u32)animation->texture_ids;
        animation->flags = 0;
        animation->material = scene->materials[(u32)animation->material];
        char *name = animation->program_name;
        program = (SCENE_INGEST_TEXTURE_PROGRAM *)GHGTextureProgramsPC;
        while (program != NULL) {
            if (NuStrICmp(name, program->name) == 0) {
                break;
            }
            program = program->next;
        }
        animation->environment = NuTexAnimEnvCreate(buffer, animation->material, animation->texture_ids, program);
    }
    for (i = 0; i < scene->num_texture_anims - 1; ++i) {
        scene->texture_animations[i].next = &scene->texture_animations[i + 1];
        scene->texture_animations[i + 1].previous = &scene->texture_animations[i];
    }
    NuTexAnimAddList(scene->texture_animations);
    if (scene->display_list != NULL) {
        NuDisplaySceneAdd(scene->display_list);
    }
    NuGScnFixupPS(scene);
    scene->additional_scenes = NULL;
    scene->frame_reset_marker = 0;
    return scene;
}

extern "C" NUHGOBJ_EVAL *NuGHGRead(char *path, VARIPTR *buffer, VARIPTR end) {
    NUGSCN *scene;
    i32 i;
    g_unk010497f8.loading_hgobj = 1;
    scene = NuReadGraphicsData(buffer, &end, path, NULL);
    if (scene != NULL && g_unk010497f8.force_shadows_on_characters != 0) {
        for (i = 0; i != scene->display_list->special_count; ++i) {
            scene->display_list->visibility_flags[i] |= 0x20;
        }
    }
    g_unk010497f8.loading_hgobj = 0;
    return (NUHGOBJ_EVAL *)scene;
}

extern "C" void NuDisplaySceneAdd(NUDISPLAY_LIST *scene);
extern "C" i32 NuTexCreateNative(NUTEXDIM *texture);
