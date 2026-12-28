// from lb1 gameapi/edtools/unk_0079e2d0.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_fn_unk.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../basething_unk.h"
#include "../gameapi_types.h"
#include "baseeditor_unk.h"
#include "edclass_unk.h"
#include "edref_unk.h"
#include "knothelper_unk.h"
#include <d3d9.h>
#include <stddef.h>
#include <string.h>
#include "../../nu2api/nu3d/nuhspecial.h"

// Types for the editor classes below (saga edlevelall.cpp / edlevelall.h);
// LB1's layouts, from the disassembly. Placeable is private to this file: its
// led_file is a byte here.
struct VuVec { // size 0x10

    union {
        struct {
            f32 x;
            f32 y;
            f32 z;
        };

        NUVEC xyz;
    };

    f32 w;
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

class EdFileInputStream;

class EdFileOutputStream;

// theSceneObjectHelper.object_class is its registered class.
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

// A NULL position appends at the tail.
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

// The registered editor classes (saga EdClassInterface); only slot 1 is
// evidenced here.
class SceneClassInterface {
  public:
    virtual void Unk00(void *object, i32 scene_id, i32 a, i32 b, i32 c, i32 d);
    virtual void DefunctObject(void *object, i32 scene_id, i32 a, i32 b);
};

// The flag word of an editor class, an object or a stream, tested bit by bit.
struct EdFlagBits {
    u32 unknown_0 : 22;
    u32 not_in_state : 1; // 0x400000, for a stream: this is a state stream
    u32 unknown_23 : 2;
    u32 named : 1;      // 0x2000000, the object is found by name
    u32 clone_only : 1; // 0x4000000
    u32 unknown_27 : 1;
    u32 not_in_file : 1; // 0x10000000
    u32 unknown_29 : 3;
};

// LB1 theRegistry class table entry, 0x28 bytes.
struct EdClassEntry {
    char *name; // 0x00

    union {
        i32 flags; // 0x04
        EdFlagBits flag_bits;
    };

    u32 unknown_08;         // 0x08
    u32 members[6];         // 0x0c
    void *object_interface; // 0x24
};

// theEdRegistry (0x799ce0 is NotifyDestroyObject, see unk_007994c0.cpp).
class EdStream;

struct EdClass;

// theRegistry's type table entry (saga EdType).
struct EdType {                                                             // size 0x10
    char *name;                                                             // 0x0
    i32 size;                                                               // 0x4
    void (*serialise)(EdStream &stream, void *data, i32 size, i32 type_id); // 0x8
    void (*extra)();                                                        // 0xc
};

struct EdNameMapping {
    char *source;
    char *destination;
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
    u32 unknown_10[1];
    char *table_14;                  // 0x14, 0x20-byte entries, inline name
    EdType *types;                   // 0x18
    EdClassEntry *classes;           // 0x1c
    EdNameMapping *mappings;         // 0x20
    SceneClassInterface **notifiers; // 0x24
    i32 (*create_object_guid)(i32);  // 0x28
    u32 unknown_2c;
    i32 table_14_count; // 0x30
    u32 unknown_34;
    i32 type_count; // 0x38
    u32 unknown_3c;
    i32 class_count; // 0x40
    u32 unknown_44;
    i32 mapping_count; // 0x48
    u32 unknown_4c;
    i32 notifier_count;                         // 0x50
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
    void *Unk_007a06d0(struct EdClassInterface *object_interface, void *source, i32 flags);
};

extern EdRegistry theRegistry;
extern ChainOwnerB *g_unk02a125cc;

// The pool as the class deletes use it: returns a block of an already rounded
// size to the free list for that size.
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
        i32 used = Fn590ca0((ChainNodeB *)memory, rounded);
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

struct EdClass;
class EdStream;

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
  public:
    static void *operator new(size_t size) {
        return g_unk02a125cc->Alloc(size, 1, (i32) "SplinePointBlock", 0);
    }

    SplinePointBlock();
    SplinePointBlock(i32 requested_capacity);

    virtual ~SplinePointBlock() {
        if (points != NULL) {
            g_unk02a125cc->Release((ChainNodeB *)points, capacity * sizeof(VuVec), 0);
        }
    }

    static void operator delete(void *memory) {
        ((ScenePool *)g_unk02a125cc)->Free(memory, 0x20);
    }

    i32 capacity;    // 0x0c
    i32 point_count; // 0x10
    VuVec *points;   // 0x14
};

// An alternative, flat point array: i16 count at +0, 12-byte points at +8.
struct SplinePointArray {
    i16 count; // 0x00
    i16 unknown_02;
    u32 unknown_04;
    NUVEC *points; // 0x08
};

struct SplinePointList : public CSList<SplinePointBlock> {
    i32 Count();
    void AddPoint(VuVec &point);
    void Clear();
    i32 GetPoint(i32 index, VuVec &point);

    SplinePointArray *array; // 0x0c
};

// Editor streams (saga edlevelall.h); LB1's EdStream is 0x24 bytes.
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

class EdOutputStream : public EdStream {
  public:
    EdOutputStream() : EdStream(NULL, NULL) {
        mode = 2;
    }

    virtual i32 SerialiseString(char *text, i32 count);
    virtual i32 SerialiseString(char **text);
    virtual i32 SerialiseString(char **text, i32 count);
};

class EdInputStream : public EdStream {
  public:
    EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary) : EdStream(buffer, secondary) {
        mode = 1;
    }

    virtual i32 SerialiseString(char *text, i32 count);
    virtual i32 SerialiseString(char **text);
    virtual i32 SerialiseString(char **text, i32 count);
};

void Unk007958f0(char *a, ...);

// Stand-in for 0x007958e0 (lives in batman/job_occlusion.cpp), same reason.
static void Unk007958e0(...) {
}

template <class T, i32 N> class EdStack {
  public:
    EdStack() {
        EdStack *stack = this;
        if (stack != NULL) {
            stack->count = 0;
        }
    }

    i32 Count() {
        return count;
    }

    void Push(T item) {
        if (count < N) {
            items[count++] = item;
        } else {
            Unk007958e0();
        }
    }

    T Pop() {
        if (count < 1) {
            Unk007958e0();
        }
        return items[--count];
    }

    T &Top() {
        if (count < 1) {
            Unk007958e0();
        }
        return items[count - 1];
    }

    T items[N];
    i32 count;
};

class EdFileOutputStream : public EdOutputStream {
  public:
    EdFileOutputStream() {
        file = 0;
    }

    void Open(i32 handle);

    void Close() {
        file = 0;
    }

    virtual i32 Eat(i32 size, i32 count);
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
    virtual char const *BeginBlock(char const *name);
    virtual void EndBlock();

    EdStack<i32, 8> block_positions; // 0x24
    i32 file;                        // 0x48
};

class EdFileInputStream : public EdInputStream {
  public:
    struct Block { // size 0xc
        i32 position;
        i32 size;
        i32 name_offset;
    };

    EdFileInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary) : EdInputStream(buffer, secondary) {
        file = 0;
        name_length = 0;
        pending = 0;
    }

    void Close() {
        file = 0;
    }

    virtual i32 Eat(i32 size, i32 count);
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
    virtual char const *BeginBlock(char const *name);
    virtual void EndBlock();
    void Open(i32 handle);

    EdStack<Block, 8> blocks; // 0x24
    char block_names[256];    // 0x88
    i32 name_length;          // 0x188
    Block pending_block;      // 0x18c
    i32 pending;              // 0x198
    i32 file;                 // 0x19c
};

__int64 NuFilePos(int file);

__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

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

struct EdClass;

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
    i32 Unk_009f8280(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);

    // saga-pc's EdClass::GetAttributeData with 0x7994f0 left out of line.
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

// EdRef::GetMemberData (0x79d600), visible here so it is inlined.
inline void EdRef::GetMemberData(void *object, i32 requested_type, void *data, i32 data_size) {
    void *member = (u8 *)object + member_offset;
    i32 type_size = GetTypeSize(requested_type, data_size);
    if (member != 0) {
        if (attributes & 0x40000000) {
            member = *(void **)member;
        }
        NuMemCpy(data, member, type_size);
    }
}

i32 EdOutputStream::SerialiseString(char *text, i32) {
    i32 length;
    i32 written;
    if (text == NULL) {
        text = (char *)"(NULL)";
    }
    length = NuStrLen(text) + 1;
    written = SerialiseBuffer(&length, sizeof(length), 1);
    return written + SerialiseBuffer(text, 1, length);
}

char const *EdFileInputStream::BeginBlock(char const *name) {
    i32 position = ((i32(*)(i32))NuFilePos)(file);
    char *block_name;
    if (blocks.Count() > 0) {
        Block &parent = blocks.Top();
        if (position >= parent.position + parent.size) {
            Unk007958f0(block_names + parent.name_offset);
            return NULL;
        }
    }
    if (!pending) {
        pending_block.position = position;
        pending_block.name_offset = name_length;
        pending = 1;
        SerialiseBuffer(&pending_block.size, sizeof(pending_block.size), 1);
        block_name = block_names + name_length;
        SerialiseString(block_name, sizeof(block_names) - name_length);
        name_length += NuStrLen(block_name) + 1;
    } else {
        block_name = block_names + pending_block.name_offset;
    }
    if (name != NULL && NuStrICmp(name, block_name)) {
        Unk007958f0((char *)name, block_name);
        return NULL;
    }
    blocks.Push(pending_block);
    pending = 0;
    return block_name;
}

void EdFileInputStream::EndBlock() {
    Block block = blocks.Pop();
    i32 end = block.position + block.size;
    if (((i32(*)(i32))NuFilePos)(file) != end) {
        NuFileSeek(file, end, 0);
    }
    name_length = block.name_offset;
}

void EdFileOutputStream::Open(i32 handle) {
    file = handle;
    version = 18;
    if (BeginBlock("StreamInfo")) {
        SerialiseBuffer(&version, sizeof(version), 1);
        EndBlock();
    }
}

// Stand-in for 0x00795b00 (lives in unk_00795900.cpp): gives SetMemberData its
// out-of-line third row test.
__declspec(noinline) static f32 NuVecMagSqrOutline(f32 *v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

// The object-class interface as far as DefunctObject needs it.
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

// Stand-in for 0x0079df00 (lives in unk_0079d510.cpp): its body shows the
// caller below that ECX survives the call.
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
            EdClassEntry *member_class = id >= 0 && id < theRegistry.class_count ? &theRegistry.classes[id] : NULL;
            flags |= member_class->flags & 0x17a;
        }
    }
} // namespace

static __declspec(noinline) void Unk_007a4640(f32 *out, f32 x, f32 y, f32 z, f32 w);

static __declspec(noinline) void Unk_007a4640(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
