// from lij1 gameapi/edtools/unk_00773c10.cpp

#include "../../nu2api/nucore/common.h"
#include <d3d9.h>
struct ChainNodeB;
struct EdControl;
union variptr_u;
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);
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
struct ChainNodeB;
struct nuvec_s;

struct ChainOwnerB {
    i32 count; // 0x0
    i32 peak;  // 0x4
    u8 pad08[0x4];
    i32 bucket_count[0x8b]; // 0xc
    u8 pad238[0x20];
    ChainNodeB *bucket[0x8b]; // 0x258
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
    void Unlink(char *arg, i32 unused);
    i32 Fn586bc0(ChainNodeB *node, i32 size);
    void Release(ChainNodeB *node, i32 size, char keep);
};

struct EdRef {
    virtual void *GetMemberObject(void *object);
    virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
    virtual void SetMemberData(void *object, i32 type, void *data, i32 size, i16 *changed);

    void CheckType(i32 requested_type);
    i32 GetTypeSize(i32 requested_type, i32 data_size);

    EdRef *next;           // 0x04
    EdRef *previous;       // 0x08
    i32 type_id;           // 0x0c
    char *name;            // 0x10
    i32 member_offset;     // 0x14
    i32 size;              // 0x18
    i32 attributes;        // 0x1c
    EdControl *control;    // 0x20
    i32 replication_group; // 0x24
};

struct VuVec {
    // size 0x10

    union {
        struct {
            f32 x;
            f32 y;
            f32 z;
        };

        NUVEC xyz;
    };

    u8 pad0c[0x4];
};

template <class T> class CSListLink {
  public:
    CSListLink() {
        CSListLink *link = this;
        if (link != NULL) {
            link->next = NULL;
            link->previous = NULL;
        }
    }

    T *next;
    T *previous;
};

template <class T> class CSList {
  public:
    CSList() : first(NULL), last(NULL), count(0) {
    }

    T *First();
    T *Last();

    void Clear() {
        last = NULL;
        first = NULL;
        count = 0;
    }

    void InsertBefore(T *entry, T *position);
    void InsertAfter(T *entry, T *position);
    void Remove(T *entry);
    i32 Count();

    T *first;
    T *last;
    i32 count;
};

struct EdClass;

template <class T> T *CSList<T>::First() {
    return first;
}

template <class T> T *CSList<T>::Last() {
    return last;
}

template <class T> void CSList<T>::Remove(T *entry) {
    if (entry->next != NULL) {
        entry->next->previous = entry->previous;
    } else {
        last = entry->previous;
    }
    if (entry->previous != NULL) {
        entry->previous->next = entry->next;
    } else {
        first = entry->next;
    }
    entry->next = NULL;
    entry->previous = NULL;
    count--;
}

template <class T> void CSList<T>::InsertAfter(T *entry, T *position) {
    if (position != NULL) {
        entry->previous = position;
        entry->next = position->next;
        if (position->next != NULL) {
            position->next->previous = entry;
        } else {
            last = entry;
        }
        position->next = entry;
        count++;
    } else {
        entry->next = NULL;
        entry->previous = last;
        if (last != NULL) {
            last->next = entry;
        }
        last = entry;
        if (first == NULL) {
            first = entry;
        }
        count++;
    }
}

struct EdFlagBits {
    u8 pad00[0x4];
};

struct EdClassEntry {
    char *name; // 0x0

    union {
        i32 flags; // 0x04
        EdFlagBits flag_bits;
    };

    u32 unknown_08;         // 0x8
    u32 members[6];         // 0xc
    void *object_interface; // 0x24
    void AddType(EdRef *member);
};

extern EdClassEntry *lij1_var_0097a78c;
extern i32 lij1_var_0097a7b0;
extern ChainOwnerB *g_chain_owner;

struct ScenePool : public ChainOwnerB {
    void Free(void *memory, i32 size) {
        i32 slot = (size - 1) / 32;
        Unlink((char *)memory, size);
        *(ChainNodeB **)memory = bucket[slot];
        bucket[slot] = (ChainNodeB *)memory;
        count += 1;
        bucket_count[slot] += 1;
    }

    // ChainOwnerB::Release, inlined with the size rounded at run time.
    void ReleaseBlock(void *memory, i32 size) {
        if (memory == NULL) {
            return;
        }
        i32 rounded = ((((size - 1) > 0 ? size - 1 : 0) / 32) + 1) * 32;
        i32 slot = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
        Unlink((char *)memory, rounded);
        if (slot < 0x8b) {
            *(ChainNodeB **)memory = bucket[slot];
            bucket[slot] = (ChainNodeB *)memory;
            count++;
            bucket_count[slot]++;
            return;
        }
        i32 used = Fn586bc0((ChainNodeB *)memory, rounded);
        if (used > peak) {
            peak = used;
        }
    }

    void Delete(void *memory, i32 size) {
        if (memory == NULL) {
            return;
        }
        Free(memory, size);
    }
};

class EdStream;

struct EdType {
    // size 0x10
    char *name;
    i32 size; // 0x4
    u8 pad08[0x8];
};

struct EdNameMapping {
    char *source;      // 0x0
    char *destination; // 0x4
};

struct EdDefunctListEntry : public CSListLink<EdDefunctListEntry> {
    EdClass *object_class; // 0x8
    void *object;          // 0xc
};

struct EdDefunctInterfaceView;

struct EdRegistry { // size 0x60

    static void *operator new(size_t, void *memory) {
        return memory;
    }

    EdRegistry() {
        unknown_04 = 0x10;
        unknown_08 = 0x10;
        unknown_0c = 0x10;
    }

    i32 initialised; // 0x00
    i32 unknown_04;
    i32 unknown_08;
    i32 unknown_0c;
    u32 unknown_10[2];
    EdType *types;           // 0x18
    EdClassEntry *classes;   // 0x1c
    EdNameMapping *mappings; // 0x20
    u32 unknown_24[5];
    i32 type_count; // 0x38
    u32 unknown_3c;
    i32 class_count; // 0x40
    u32 unknown_44;
    i32 mapping_count; // 0x48
    u32 unknown_4c[2];
    CSList<EdDefunctListEntry> defunct_objects; // 0x54

    void GetStreamClassMapping(EdStream &stream, i32 *mapping, i32 &count, i32 capacity);
    u8 *FindTable1cEntry(char *name);
    char *MapName(char *name);
    u8 *FindTable18Entry(char *name);

    EdType *GetType(i32 id) {
        if (id >= 0 && id < type_count) {
            return &types[id];
        }
        return NULL;
    }

    EdClass *GetClass(i32 id) {
        if (id >= 0 && id < class_count) {
            return (EdClass *)&classes[id];
        }
        return NULL;
    }

    void Serialise(EdStream &stream);
    void SerialiseObjects(EdStream &stream, EdRegistry *source);
    void Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 table_1c_capacity, i32 table_18_capacity, i32 mapping_capacity,
                    i32 notifier_capacity, i32 table_14_capacity);
    void RegisterBaseTypes();
    void DefunctObject(EdDefunctInterfaceView *object_interface, void *object, i32 index, i32 flags);
    void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags);
    void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags);
    void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags);
    void *CreateObject(struct EdClassInterface *object_interface, void *source, i32 index, i32 guid, i32 flags); // 0x79da20
    void *Unk_00776010(struct EdClassInterface *object_interface, void *source, i32 flags);
};

extern struct LightMakerIndy g_unk00ed6630;

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
  public:
    static void *operator new(size_t size) {
        return g_chain_owner->Alloc(size, 1, (i32) "SplinePointBlock", 0);
    }

    SplinePointBlock();
    SplinePointBlock(i32 requested_capacity);

    virtual ~SplinePointBlock() {
        if (points != NULL) {
            g_chain_owner->Release((ChainNodeB *)points, capacity * sizeof(VuVec), 0);
        }
    }

    static void operator delete(void *memory) {
        ((ScenePool *)g_chain_owner)->Free(memory, 0x20);
    }

    i32 capacity;    // 0x0c
    i32 point_count; // 0x10
    VuVec *points;   // 0x14
};

struct SplinePointArray {
    i16 count; // 0x0
    u8 pad02[0x2];
    u32 unknown_04; // 0x4
    NUVEC *points;  // 0x8
};

struct SplinePointList : public CSList<SplinePointBlock> {
    i32 Count();
    void AddPoint(VuVec &point);
    void Clear();
    i32 GetPoint(i32 index, VuVec &point);

    SplinePointArray *array; // 0x0c
};

struct MemoryBuffer {  // size 0x10
    VARIPTR *position; // 0x0
    VARIPTR *end;      // 0x4
    u32 used;          // 0x8
    u32 remaining;     // 0xc

    MemoryBuffer() {
        position = NULL;
        end = NULL;
    }

    void *Allocate(u32 size) {
        void *allocation = NULL;
        if (size < end->addr - position->addr) {
            position->addr = (position->addr + 15) & ~15;
            allocation = position->void_ptr;
            position->addr += size;
            memset(allocation, 0, size);
            used += size;
            remaining -= size;
        }
        return allocation;
    }

    void Skip(u32 size) {
        if (size < end->addr - position->addr) {
            position->addr += size;
            used += size;
            remaining -= size;
        }
    }

    void Set(VARIPTR *start, VARIPTR *limit) {
        position = start;
        end = limit;
        used = 0;
        remaining = end->addr - position->addr;
    }
};

class EdStream { // size 0x24
  public:
    EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
        memory_buffer = buffer;
        secondary_buffer = secondary;
        version = 6;
        mode = 0;
        swap_endianness = 0;
        flags = 0;
    }

    virtual ~EdStream() {
    }

    virtual i32 Eat(i32, i32) = 0;
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
    // Overloaded virtuals are laid out in reverse declaration order.
    virtual i32 SerialiseString(char *text, i32 count) = 0;
    virtual i32 SerialiseString(char **text) = 0;
    virtual i32 SerialiseString(char **text, i32 count) = 0;
    virtual char const *BeginBlock(char const *name) = 0;
    virtual void EndBlock() = 0;

    i32 version;                    // 0x04
    i32 mode;                       // 0x08
    i32 swap_endianness;            // 0x0c
    i32 led_file;                   // 0x10
    i32 layer;                      // 0x14
    MemoryBuffer *memory_buffer;    // 0x18
    MemoryBuffer *secondary_buffer; // 0x1c

    union {
        i32 flags; // 0x20
        EdFlagBits flag_bits;
    };
};

struct EdRefAttribute : EdRef {
    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
};

struct EdMember { // size 0x8
    void *object;
    EdRefAttribute *reference;

    i32 GetAttributeValue(i32 attribute, i32 requested_type, void *data, i32 data_size) {
        return reference->GetAttributeData(object, attribute, requested_type, data, data_size);
    }
};

struct EdClass { // size 0x28
    char *name;

    union {
        i32 flags;
        EdFlagBits flag_bits;
    };

    u32 unknown_08;
    CSList<EdRef> members;  // 0x0c
    u32 unknown_18[3];      // 0x18
    void *object_interface; // 0x24

    void Serialise(EdStream &stream, i32 *class_mapping);
    void SerialiseObject(EdStream &stream, void *object, EdClass *stream_class, EdRegistry *source);
    void AddType(EdRef *member);
    EdRef *FindTypeRef(char *member_name, i32 recursive);
    i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
    i32 GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count, i32 capacity);
    void SerialiseObject(EdStream &stream, void *object);
    void CopyObject(void *destination, void *source);
    void *FindObject(char *object_name);
    i32 Unk_00775fc0(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);

    i32 ForwardAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size) {
        EdMember member;
        if (FindMember(&member, object, attribute, 1)) {
            return member.GetAttributeValue(attribute, requested_type, data, data_size);
        }
        return 0;
    }

    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size) {
        EdMember member;
        if (FindMember(&member, object, attribute, 1)) {
            EdRef *reference = (EdRef *)member.reference;
            if ((reference->attributes & attribute) != 0) {
                // Attribute 8 asks a matrix member for its translation.
                if ((attribute & 8) != 0) {
                    __declspec(align(16)) NUMTX matrix;
                    reference->GetMemberData(member.object, requested_type, &matrix, 0);
                    memcpy(data, &matrix.m30, 4 * sizeof(float));
                    return 1;
                }
                reference->GetMemberData(member.object, requested_type, data, data_size);
                return 1;
            }
        }
        return 0;
    }
};

struct EdClassInterface {
    EdClassInterface();

    virtual ~EdClassInterface() {
    }

    f32 DistanceToObject(VuVec &origin, VuVec &direction, void *object, EdRef **reference);
    f32 DistanceToObject(VuVec &origin, void *object, EdRef **reference);

    EdClass *object_class; // 0x04
};

inline i32 SplinePointList::Count() {
    i32 total = 0;
    if (array != NULL) {
        total = array->count;
    } else {
        for (SplinePointBlock *block = first; block != NULL; block = block->next) {
            total += block->point_count;
        }
    }
    return total;
}

inline void EdRef::GetMemberData(void *object, i32 requested_type, void *data, i32 data_size) {
    void *member = (u8 *)object + member_offset;
    i32 type_size = GetTypeSize(requested_type, data_size);
    if (member != 0) {
        if (attributes & 0x40000000) {
            member = *(void **)member;
        }
        PCByteCopy(data, member, type_size);
    }
}

struct Unk00776280Obj {
    virtual ~Unk00776280Obj();
    virtual void Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 unused);
};

void Unk00776280Obj::Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32) {
    (*(EdRegistry *)&g_unk00ed6630).Initialise(buffer, buffer_end, 0x100, 0x20, 0xa, 16, 16);
    (*(EdRegistry *)&g_unk00ed6630).RegisterBaseTypes();
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
    VuVec difference;
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
    return difference;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
    VuVec sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

static inline VuVec operator*(const VuVec &a, f32 scale) {
    VuVec product;
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
    return product;
}

struct EdDefunctInterfaceView {
    virtual void Unk00();
    virtual void Unk04();
    virtual void Unk08();
    virtual void Unk0c();
    virtual void Unk10();
    virtual void Unk14();
    virtual void Unk18();
    virtual void DefunctObject(void *object);

    EdClass *object_class; // 0x04
};

namespace {
    struct EdClassAddStandIn : EdClass {
        void AddType(EdRef *member);
    };

    // Out of class: VC8 takes no register summary from an inline function.
    void EdClassAddStandIn::AddType(EdRef *member) {
        member->next = NULL;
        member->previous = members.last;
        if (members.last != NULL) {
            members.last->next = member;
        }
        if (members.first == NULL) {
            members.first = member;
        }
        members.last = member;
        members.count++;
        flags |= member->attributes & 0x17a;
        if (member->attributes & 0x80000000) {
            i32 id = member->type_id;
            EdClassEntry *member_class = id >= 0 && id < lij1_var_0097a7b0 ? &lij1_var_0097a78c[id] : NULL;
            flags |= member_class->flags & 0x17a;
        }
    }
} // namespace
