// from lij1 gameapi/edtools/unk_00773c10.cpp

#include "../../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <d3d9.h>
#include <stddef.h>
#include <string.h>
struct ChainNodeB;
struct EdControl;
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);
char *NuStrIStr(char *str, char *sub);
struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct numtx_s NUMTX;
struct ChainNodeB;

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

    f32 w; // 0xc
};

struct VuMtx {
    NUMTX matrix;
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

extern char Placeable_CurrentLedFile;

struct EdString { // size 0x4
    char *data;   // 0x0

    EdString() : data(NULL) {
    }

    void Assign(char const *text); // 0x798d60
};

class Placeable { // size 0x18
  public:
    i16 scene_id;    // 0x04
    u8 led_file;     // 0x06
    i32 attributes;  // 0x08
    EdString name;   // 0x0c
    EdString params; // 0x10
    u32 reserved_14; // 0x14

    Placeable() : scene_id(0), led_file(Placeable_CurrentLedFile), attributes(0), reserved_14(0) {
    }

    virtual ~Placeable();
    virtual Placeable *Clone(i32) const;
    virtual void Reset();
    virtual const char *GetName() const;
    virtual void SetName(const char *value);
    virtual f32 GetRadius() const;
    virtual void GetInitialTransform(VuMtx *out) const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual void GetCurrentTransform(VuMtx *out) const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual void GetInitialPosition(VuVec *out) const;
    virtual void SetInitialPosition(const VuVec *position);
    virtual void GetCurrentPosition(VuVec *out) const;
    virtual void SetCurrentPosition(const VuVec *position);
    virtual void Render(const VuMtx *matrix) const;
    u8 pad_18[0x4];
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
    __forceinline void Free(void *memory, i32 size) {
        i32 slot = (size - 1) / 32;
        Unlink((char *)memory, size);
        *(ChainNodeB **)memory = bucket[slot];
        bucket[slot] = (ChainNodeB *)memory;
        count += 1;
        bucket_count[slot] += 1;
    }

    // ChainOwnerB::Release, inlined with the size rounded at run time.
    __forceinline void ReleaseBlock(void *memory, i32 size) {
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

    __forceinline void Delete(void *memory, i32 size) {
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

class SplineObject;

struct SplineKnot : public CSListLink<SplineKnot> { // size 0x50

    static void *operator new(size_t size) {
        return g_chain_owner->Alloc(size, 1, (i32) "SplineKnot", 0);
    }

    static void operator delete(void *memory);

    SplineKnot() {
        led_file = Placeable_CurrentLedFile;
    }

    void Smooth();

    __declspec(align(16)) VuVec position; // 0x10
    VuVec in_tangent;                     // 0x20
    VuVec out_tangent;                    // 0x30
    SplineObject *spline;                 // 0x40
    i16 led_file;                         // 0x44
};

struct SplineKnotList : public CSList<SplineKnot> {
    i32 GetPoint(i32 index, VuVec &point);
    ~SplineKnotList() throw();
};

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

class SplineObject : public Placeable, // size 0x60
                     public CSListLink<SplineObject> {
  public:
    static void *operator new(size_t size) {
        return g_chain_owner->Alloc(size, 1, (i32) "SplineObject", 0);
    }

    SplineObject() throw();
    virtual ~SplineObject();
    virtual Placeable *Clone(i32) const;
    virtual void GetInitialTransform(VuMtx *out) const;
    virtual void GetCurrentTransform(VuMtx *out) const;
    virtual void GetInitialPosition(VuVec *out) const;
    virtual void GetCurrentPosition(VuVec *out) const;
    SplineKnotList knots;   // 0x20
    SplinePointList points; // 0x2c
    u32 unknown_3c;         // 0x3c
    VuVec centre;           // 0x40
    f32 step;               // 0x50
    f32 height;             // 0x54
    u8 pad_drop[0x6c];
    i32 drop;   // 0x58
    i32 closed; // 0x5c

    void DropPoint(VuVec &point);
    i32 ContainsPoint(VuVec *point);
    void GenBezierPoints();
    void GenLinearPoints();
    void ReverseKnots();
    void GenPointsAndCentre();
    void SmoothKnots();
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

    __forceinline i32 GetAttributeValue(i32 attribute, i32 requested_type, void *data, i32 data_size) {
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

    __forceinline i32 ForwardAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size) {
        EdMember member;
        if (FindMember(&member, object, attribute, 1)) {
            return member.GetAttributeValue(attribute, requested_type, data, data_size);
        }
        return 0;
    }

    __forceinline i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size) {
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

struct SplineObjectList : public CSList<SplineObject> {};

struct EdClassInterface {
    EdClassInterface();

    virtual ~EdClassInterface() {
    }

    f32 DistanceToObject(VuVec &origin, VuVec &direction, void *object, EdRef **reference);
    f32 DistanceToObject(VuVec &origin, void *object, EdRef **reference);

    EdClass *object_class; // 0x04
};

struct SplineHelper : public EdClassInterface { // size 0x20
    SplineHelper();

    virtual ~SplineHelper() {
    }

    virtual void ClearScene();
    virtual void Unk08();
    virtual void Unk0c();
    virtual void *GetNextObject(void *current);
    virtual SplineObject *CreateObject(i32 a, i32 b, i32 c);
    virtual void DestroyObject(void *object, i32 flags);
    virtual void Unk1c();
    virtual void Unk20();
    virtual void Unk24(void *object, i32 flags);
    virtual void Unk28();
    virtual void Unk2c();
    virtual void Unk30();
    virtual void Unk34();
    virtual void Unk38();
    virtual void Unk3c();
    virtual void Unk40();
    virtual void Unk44();
    virtual void Unk48();
    virtual void Unk4c();
    virtual void ClearLevel(i32 level);
    virtual void Unk54(i32 a, i32 b);
    virtual void Unk58();
    virtual void GeneratePoints(i32 a, i32 b);

    u32 unknown_08;
    SplineObjectList objects; // 0x0c
    i32 auto_generate_points; // 0x18
    u32 unknown_1c;

    void SerialiseObject(EdStream &stream, void *object);
    i32 GetObjectCount() const;
    void Initialise();
    void LoadSceneSplines(u32 slot);
    SplineObject *Unk_00775850(const char *name);
    i32 FUN_009deb40(char *name, SplineObject **found, i32 capacity);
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

i32 SplinePointList::GetPoint(i32 index, VuVec &point) {
    if (array != NULL) {
        if (index >= 0 && index < array->count) {
            NUVEC *source = &array->points[index];
            *(NUVEC *)&point = *source;
            return 1;
        }
    } else {
        for (SplinePointBlock *block = first; block != NULL; block = block->next) {
            if (index < block->point_count) {
                VuVec *source = &block->points[index];
                point.x = source->x;
                point.y = source->y;
                point.z = source->z;
                point.w = source->w;
                return 1;
            }
        }
    }
    return 0;
}

static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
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

static inline f32 SplineSafeDivide(f32 numerator, f32 denominator) {
    if (numerator == 0.0f || denominator == 0.0f) {
        return 0.0f;
    }
    return numerator / denominator;
}

#define SPLINE_CROSSING(a, b)                                                                                                              \
    if ((a.x < px && b.x >= px) || (a.x > px && b.x <= px)) {                                                                              \
        if (a.z >= pz && b.z >= pz) {                                                                                                      \
            crossings++;                                                                                                                   \
        } else if (a.z >= pz || b.z >= pz) {                                                                                               \
            t = SplineSafeDivide(px - a.x, b.x - a.x);                                                                                     \
            f32 hit = (b.z - a.z) * t + a.z;                                                                                               \
            if (hit >= pz) {                                                                                                               \
                crossings++;                                                                                                               \
            }                                                                                                                              \
        }                                                                                                                                  \
    }

i32 SplineObject::ContainsPoint(VuVec *point) {
    SplinePointList *list = &points;
    i32 i = 0;
    i32 crossings = 0;
    f32 t;
    i32 last = list->Count();
    f32 px = point->x;
    f32 pz = point->z;
    __declspec(align(16)) VuVec a;
    VuVec b;
    list->GetPoint(i, a);
    list->GetPoint(i + 1, b);
    last--;
    while (i < last) {
        SPLINE_CROSSING(a, b);
        i++;
        list->GetPoint(i, a);
        list->GetPoint(i + 1, b);
    }
    if (closed == 0) {
        list->GetPoint(last, a);
        if (list->array != NULL) {
            if (list->array->count > 0) {
                NUVEC *first_point = list->array->points;
                *(NUVEC *)&b = *first_point;
            }
        } else {
            for (SplinePointBlock *block = list->first; block != NULL; block = block->next) {
                if (block->point_count > 0) {
                    VuVec *first_point = block->points;
                    b.x = first_point->x;
                    b.z = first_point->z;
                    break;
                }
            }
        }
        SPLINE_CROSSING(a, b);
    }
    return crossings & 1;
}

i32 SplineHelper::FUN_009deb40(char *name, SplineObject **found, i32 capacity) {
    i32 count = 0;
    for (SplineObject *spline = objects.first; spline != NULL && count < capacity; spline = spline->next) {
        if (NuStrIStr((char *)spline->GetName(), name) != NULL) {
            found[count++] = spline;
        }
    }
    return count;
}

struct EdSubSystem : CSListLink<EdSubSystem> {
    virtual void Unk00();
    virtual void SubInitialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front);
    virtual void SubReset();
    virtual void Unk0c(f32 value);
    virtual void Unk10(f32 value);
    virtual void Unk14();
};

struct EdSystem {
    CSList<EdSubSystem> subsystems; // 0x0
    void Initalise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front);
    void Reset();
};

void EdSystem::Initalise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front) {
    for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL; subsystem = subsystem->next) {
        subsystem->SubInitialise(buffer, buffer_end, from_front);
    }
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

void SplineKnot::Smooth() {
    VuVec before;
    VuVec after;
    VuVec centre;
    __declspec(align(16)) VuVec out;
    VuVec in;
    before.x = 0.0f;
    before.y = 0.0f;
    before.z = 0.0f;
    after.x = 0.0f;
    after.y = 0.0f;
    after.z = 0.0f;
    VuVecCopy(centre, position);
    if (previous != NULL && next != NULL) {
        VuVecCopy(before, next->position);
        VuVecCopy(after, previous->position);
    } else {
        if (next != NULL) {
            VuVecCopy(before, next->position);
            VuVecCopy(after, position);
        }
        if (previous != NULL) {
            VuVecCopy(before, position);
            VuVecCopy(after, previous->position);
        }
    }
    VuVec delta = (before - after) * 0.1f;
    VuVecCopy(out, delta + centre);
    VuVecCopy(in, centre - delta);
    if (spline != NULL) {
        if (spline->drop) {
            out.y = out.y - 10.0;
        }
        if (spline->drop) {
            in.y = in.y - 10.0;
        }
    }
    VuVecCopy(out_tangent, out);
    VuVecCopy(in_tangent, in);
}

namespace {
    struct EdClassAddStandIn : EdClass {
        void AddType(EdRef *member);
    };

    // Out of class: VC8 takes no register summary from an inline function.
    __declspec(noinline) void EdClassAddStandIn::AddType(EdRef *member) {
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
