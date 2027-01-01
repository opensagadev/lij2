// from lij1 gameapi/edtools/unk_0076ee00.cpp

#include "../../nu2api/nucore/common.h"
union variptr_u;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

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

typedef struct numtx_s NUMTX;
struct nuvec_s;
struct EdClass;

struct EdClass {
    u8 pad00[0x28];
};

struct EdObjectNotifier {
    virtual void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags) = 0;
    virtual void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags) = 0;
    virtual void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags) = 0;
    virtual void NotifyReviveObject(void *object, EdClass *object_class, i32 flags) = 0;
};

struct EdRegistryNameMapping {
    char *source; // 0x0
    u8 pad04[0x4];
};

struct EdRegistry {
    i32 initialised; // 0x0
    u32 unknown_04[4];
    u8 *table_14;                    // 0x14, 0x20-byte entries, inline name
    u8 *table_18;                    // 0x18, 0x10-byte entries, name first
    u8 *table_1c;                    // 0x1c, 0x28-byte entries, name first
    EdRegistryNameMapping *mappings; // 0x20
    EdObjectNotifier **notifiers;    // 0x24
    u32 unknown_28;
    i32 table_14_capacity; // 0x2c
    i32 table_14_count;    // 0x30
    i32 table_18_cap;      // 0x34
    i32 table_18_count;    // 0x38
    i32 table_1c_cap;      // 0x3c
    i32 table_1c_count;    // 0x40
    i32 mapping_cap;       // 0x44
    i32 mapping_count;     // 0x48
    i32 notifier_cap;      // 0x4c
    i32 notifier_count;    // 0x50
    i32 AddTable14Name(char *name);
    u32 *AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name);

    void Initialise(VARIPTR &buffer, VARIPTR &unused, i32 table_1c_capacity, i32 table_18_capacity, i32 mapping_capacity,
                    i32 notifier_capacity, i32 table_14_capacity);
    char *MapName(char *name);
    i32 FindTable14Index(char *name);
    u8 *FindTable14Entry(char *name);
    i32 FindTable18Index(char *name);
    u8 *FindTable18Entry(char *name);
    i32 FindTable1cIndex(char *name);
    u8 *FindTable1cEntry(char *name);
    void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags);
    void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags);
    void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags);
    void NotifyReviveObject(void *object, EdClass *object_class, i32 flags);

    EdClass *GetClass(i32 id) {
        if (id >= 0 && id < table_1c_count) {
            return &((EdClass *)table_1c)[id];
        }
        return 0;
    }

    EdClass *Unk_0076f4b0(i32 id);
    void ClassIFaceRender(i32 class_id, void *object, i32 flags);
    void Unk_0076f540(i32 class_id, void *object, i32 flags);
    void Unk_0076f510(EdClass *object_class, void *object, i32 flags);
    void Unk_0076f580(EdClass *object_class, void *object, i32 flags);
    i32 AddTable18Entry(u32 a, u32 b, u32 c, u32 d);
    u8 *GetTable14Entry(i32 index);
    u8 *GetTable18Entry(i32 index);
    i32 GetClassIndex(EdClass *object_class);
    void AddNotifier(EdObjectNotifier *notifier);
};

void EdRegistry::NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags) {
    for (i32 i = 0; i < notifier_count; i++) {
        notifiers[i]->NotifyDestroyObject(object, object_class, index, flags);
    }
}
