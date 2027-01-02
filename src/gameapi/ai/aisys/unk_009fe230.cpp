// from lb1 gameapi/ai/aisys/AIBugPit.cpp

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nu3d/nuspecial.h"
#include "../../../nu2api/nucore/common.h"
#include "../../../nu2api/nucore/nufile.h"
#include "../../../nu2api/nucore/nulist.h"
#include "../../../nu2api/nucore/numem.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../../../nu2api/nucore/nuthread.h"
#include "../../../nu2api/nufile/nufpar.h"
#include "../../../nu2api/numath/nufloat.h"
#include "../../../nu2api/numath/nuinline_unk.h"
#include "../../../nu2api/numath/numtx_inline_unk.h"
#include "../../../nu2api/numath/nuplane.h"
#include "../../../nu2api/numath/nurand.h"
#include "../../../nu2api/numath/nutrig.h"
#include "../../../nu2api/numath/nutrig_unk.h"
#include "../../emptystring_unk.h"
#include "../../gameapi_types.h"
#include "../ai_types.h"
#include "../aisys_alloc.h"
#include "../aisys_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

AISTATE *AIStateFind(char *name, AISCRIPT *script);

struct AICREATURE_s;

typedef struct AICONDITION_s {
    NULISTLNK list_node;      // 0x00
    f32 param_value;          // 0x08
    i8 comparison;            // 0x0c
    i8 param_index;           // 0x0d
    u16 flags;                // 0x0e
    char *complex_expression; // 0x10

    union {
        char *arg; // 0x14
        i32 argument;
    };

    i32 initialized_argument;                  // 0x18
    void *definition;                          // 0x1c
    char *next_state_name;                     // 0x20
    struct AISTATE_s *next_state;              // 0x24
    struct AICONDITION_s *parameter_condition; // 0x28
} AICONDITION;

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
AISTATE *AIStateFind(char *name, AISCRIPT *script);

f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS *processor, char *param);

struct AISYS_s;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
#undef BE0L

#undef BE0N

#undef BE0HEAD

#undef BEND

#undef BEEO

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

struct AISYS_s;
struct AISCRIPT_s;
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

void FUN_006b3b20(void *list, void *packet, void *proc);

static void FUN_006b3b20(NULISTHDR *conditions, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICONDITION *condition, i32 stack_index) {
    AICONDITION *remaining;

    if (processor->param_stack[stack_index].force_complex_eval != 0) {
        if (processor->param_stack[stack_index].is_first_time_state != 0) {
            remaining = (AICONDITION *)NuListGetNext(conditions, (NULISTLNK *)condition);
            while (remaining != NULL) {
                if ((remaining->flags & 8) != 0) {
                    processor->param_stack[stack_index].complex_params[remaining->param_index] =
                        AIParamToFloatEx(packet, processor, remaining->complex_expression);
                }
                remaining = (AICONDITION *)NuListGetNext(conditions, &remaining->list_node);
            }
        }
        processor->param_stack[stack_index].force_complex_eval = 0;
    }
}

static AICONDITION *FUN_006b3ba0(i32 stack_index, AISYS_s *system, NULISTHDR *conditions, AIPACKET_s *packet,
                                 AISCRIPTPROCESS_s *processor) {
    AICONDITION *condition;

    if (processor != NULL && conditions != NULL) {
        for (condition = (AICONDITION *)NuListGetHead(conditions); condition != NULL;
             condition = (AICONDITION *)NuListGetNext(conditions, &condition->list_node)) {
            if (condition->definition != NULL && FUN_006b2650((AISYS_s *)system, (AISCRIPTPROCESS_s *)processor, (AIPACKET_s *)packet,
                                                              (AICONDITION_s *)condition, stack_index) != 0) {
                if ((condition->flags & 1) == 0) {
                    FUN_006b3b20(conditions, packet, processor, condition, stack_index);
                    processor->param_stack[stack_index].is_first_time_state = 0;
                    return condition;
                }
            } else {
                while (condition != NULL && (condition->flags & 1) != 0) {
                    condition = (AICONDITION *)NuListGetNext(conditions, &condition->list_node);
                    if (condition == NULL) {
                        break;
                    }
                    if (processor->param_stack[stack_index].is_first_time_state != 0 && (condition->flags & 8) != 0) {
                        processor->param_stack[stack_index].complex_params[condition->param_index] =
                            AIParamToFloatEx(packet, processor, condition->complex_expression);
                        condition->param_value = processor->param_stack[stack_index].complex_params[condition->param_index];
                    }
                }
                if (condition == NULL) {
                    break;
                }
            }
        }
        FUN_006b3b20(conditions, packet, processor, condition, stack_index);
        processor->param_stack[stack_index].is_first_time_state = 0;
    }
    return NULL;
}

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);

struct BugPitScriptOwner {
    u8 pad0[8];
    char *list_owner;
    NULISTLNK *cur;
    u32 f10;
    u8 pad14[0x38 - 0x14];
    u8 f38;
    u8 pad39[0x50 - 0x39];
    u32 flags50;
    u8 pad54[0xb5 - 0x54];
    u8 flagsb5;
    u16 fb6;
};

void FUN_006b9720(BugPitScriptOwner *self, char *owner);

// from lij1 gameapi/edtools/unk_00773c10.cpp
#include <d3d9.h>
struct ChainNodeB;
struct EdControl;
union variptr_u;
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);
struct numtx_sLb1;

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

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXLb1;

typedef struct numtx_sLb1 NUMTXLb1;
struct ChainNodeB;
struct nuvec_s;

struct ChainOwnerBLb1 {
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
extern ChainOwnerBLb1 *g_chain_owner;

struct ScenePool : public ChainOwnerBLb1 {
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
    i32 FUN_009f8280(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);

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
                    __declspec(align(16)) NUMTXLb1 matrix;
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

struct ClassObject {
    // size 0xc
    EdClass *ed_class;
    void *object;              // 0x4
    EdRefAttribute *reference; // 0x8
    i32 GetAttributeData(i32 attribute, i32 requested_type, void *data, i32 data_size);
    void Set(char *name);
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

i32 EdClass::FUN_009f8280(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size) {
    return ForwardAttributeData(object, attribute, requested_type, data, data_size);
}

// from saga-pc gamelib/net/Ftp.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
struct FtpFile;
struct NETMESSAGE;
struct NetAddress;
extern "C" void EdFileSwapEndianess16(void *);
extern "C" void EdFileSwapEndianess32(void *);
void NetMessagePoolError(void);
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

struct NetAddress {
    NetAddress();
    u32 address; // 0x0
};

template <u32 SIZE> struct TData {
    u8 bytes[SIZE];

    ~TData() {
    }

    u8 *GetBytes() {
        return bytes;
    }

    i32 GetCapacity() const;
};

template <u32 SIZE> i32 TData<SIZE>::GetCapacity() const {
    return SIZE;
}

template <typename T, u32 COUNT> struct TPool {
    struct CSlot {
        T item;
        u32 references;

        CSlot() : references(0) {
        }

        ~CSlot() {
        }

        i32 IsAllocated() const {
            return references > 0;
        }

        T *GetItem() {
            return &item;
        }

        void *GetMemory() {
            return &item;
        }

        CSlot *Allocate();

        void Deallocate();

        u32 GetReferences() const {
            return references;
        }

        void AddReference() {
            references++;
        }

        void DropReference();
    };

    CSlot slots[COUNT];

    ~TPool();

    void Clear();

    CSlot *Begin() {
        return slots;
    }

    CSlot *End() {
        return slots + COUNT;
    }

    CSlot *Allocate();
};

template <typename T, u32 COUNT> typename TPool<T, COUNT>::CSlot *TPool<T, COUNT>::CSlot::Allocate() {
    references = 1;
    new (GetMemory()) T;
    return this;
}

template <typename T, u32 COUNT> void TPool<T, COUNT>::CSlot::Deallocate() {
    GetItem()->~T();
    references = 0;
}

template <typename T, u32 COUNT> void TPool<T, COUNT>::CSlot::DropReference() {
    if (references > 1) {
        references--;
    } else {
        Deallocate();
    }
}

template <typename T, u32 COUNT> TPool<T, COUNT>::~TPool() {
    Clear();
}

template <typename T, u32 COUNT> void TPool<T, COUNT>::Clear() {
    for (CSlot *slot = Begin(); slot != End(); ++slot) {
        if (slot->IsAllocated()) {
            slot->Deallocate();
        }
    }
}

template <typename T, u32 COUNT> typename TPool<T, COUNT>::CSlot *TPool<T, COUNT>::Allocate() {
    for (CSlot *slot = Begin(); slot != End(); ++slot) {
        if (!slot->IsAllocated()) {
            return slot->Allocate();
        }
    }
    return NULL;
}

struct NETMESSAGE { // size 0x10
    typedef TPool<TData<1200>, 512> MessagePool;

    static MessagePool sm_poolMessageData;
    i32 swap_endianness;      // 0x0
    MessagePool::CSlot *data; // 0x4
    u32 read_offset;          // 0x8
    u32 write_offset;         // 0xc

    NETMESSAGE(u32 offset) {
        data = sm_poolMessageData.Allocate();
        read_offset = offset;
        write_offset = offset;
        swap_endianness = 1;
    }

    NETMESSAGE(const NETMESSAGE &other) {
        data = other.data;
        read_offset = other.read_offset;
        write_offset = other.write_offset;
        swap_endianness = other.swap_endianness;
        if (data != NULL) {
            data->AddReference();
        } else {
            NetMessagePoolError();
        }
    }

    /* Drops this message's reference and shares other's buffer; the swap
     * flag is kept. */
    NETMESSAGE &operator=(const NETMESSAGE &other);

    /* Push messages come from theMemoryManager's pools. */
    static void *operator new(size_t size);

    static void operator delete(void *memory);

    ~NETMESSAGE() {
        if (data != NULL) {
            data->DropReference();
        }
    }

    i32 GetSize() {
        if (data == NULL) {
            return 0;
        }
        return write_offset - read_offset;
    }

    void MakeUnique();
    u32 GetReferenceCount() const;
    void SkipWrite(u32 size);
    void SkipRead(u32 size);

    template <class T> void Write(const T &value) {
        if (data != NULL) {
            PCByteCopy(data->GetItem()->GetBytes() + write_offset, &value, sizeof(T));
            if (swap_endianness) {
                if (sizeof(T) == 2) {
                    EdFileSwapEndianess16(data->GetItem()->GetBytes() + write_offset);
                } else if (sizeof(T) == 4) {
                    EdFileSwapEndianess32(data->GetItem()->GetBytes() + write_offset);
                }
            }
            write_offset += sizeof(T);
        }
    }

    void Write(const void *value, u32 size) {
        if (data != NULL) {
            PCByteCopy(data->GetItem()->GetBytes() + write_offset, value, size);
            write_offset += size;
        }
    }

    /* Writes count elements of size bytes, swapping each element's byte order. */
    void Write(const void *values, i32 size, i32 count) {
        if (data != NULL) {
            i32 bytes = size * count;
            PCByteCopy(data->GetItem()->GetBytes() + write_offset, values, bytes);
            if (swap_endianness && size > 1) {
                u8 *element = data->GetItem()->GetBytes() + write_offset;
                for (i32 i = 0; i < count; i++) {
                    switch (size) {
                        case 2:
                            EdFileSwapEndianess16(element);
                            break;
                        case 4:
                            EdFileSwapEndianess32(element);
                            break;
                    }
                    element += size;
                }
            }
            write_offset += bytes;
        }
    }

    void Read(void *values, i32 size, i32 count) {
        if (data != NULL) {
            i32 bytes = size * count;
            PCByteCopy(values, data->GetItem()->GetBytes() + read_offset, bytes);
            if (swap_endianness && size > 1) {
                u8 *element = (u8 *)values;
                for (i32 i = 0; i < count; i++) {
                    switch (size) {
                        case 2:
                            EdFileSwapEndianess16(element);
                            break;
                        case 4:
                            EdFileSwapEndianess32(element);
                            break;
                    }
                    element += size;
                }
            }
            read_offset += bytes;
        }
    }

    void Read(void *value, u32 size) {
        if (data != NULL) {
            PCByteCopy(value, data->GetItem()->GetBytes() + read_offset, size);
            read_offset += size;
        }
    }

    /* Prepend writes go in front of the unread data (used to add headers). */
    template <class T> void Prepend(const T &value) {
        if (data != NULL) {
            i32 size = sizeof(T);
            i32 count = 1;
            i32 bytes = size * count;
            read_offset -= bytes;
            PCByteCopy(data->GetItem()->GetBytes() + read_offset, &value, bytes);
            if (swap_endianness && size > 1) {
                u8 *element = data->GetItem()->GetBytes() + read_offset;
                for (i32 i = 0; i < count; i++) {
                    switch (size) {
                        case 2:
                            EdFileSwapEndianess16(element);
                            break;
                        case 4:
                            EdFileSwapEndianess32(element);
                            break;
                    }
                    element += size;
                }
            }
        }
    }

    template <class T> void Read(T &value) {
        if (data != NULL) {
            PCByteCopy(&value, data->GetItem()->GetBytes() + read_offset, sizeof(T));
            if (swap_endianness) {
                if (sizeof(T) == 2) {
                    EdFileSwapEndianess16(&value);
                } else if (sizeof(T) == 4) {
                    EdFileSwapEndianess32(&value);
                }
            }
            read_offset += sizeof(T);
        }
    }

    template <class T> void ReadCopy(T &value) {
        if (data != NULL) {
            PCByteCopy(&value, data->GetItem()->GetBytes() + read_offset, sizeof(T));
            if (swap_endianness) {
                if (sizeof(T) == 2) {
                    EdFileSwapEndianess16(&value);
                } else if (sizeof(T) == 4) {
                    EdFileSwapEndianess32(&value);
                }
            }
            read_offset += sizeof(T);
        }
    }

    void WriteString(char *text);
    void ReadString(char *text, i32 size);
    i32 FreeSpace();
};

struct FtpFile { // size 0xac
    ~FtpFile();
    i32 CompareAddress(const NetAddress &other) const;
    i32 MatchesAddress(const NetAddress &other) const;
    const u32 *GetAddress() const;
    i32 GetDirection() const;
    char *GetFileName();
    i32 GetBytesLeft() const;
    void RecvData(struct NETMESSAGE &message);
    void Init(i32 new_direction, const char *new_name, i32 new_size, const NetAddress &new_address, void *new_buffer, i32 new_capacity);
    i32 Accept(i32 new_capacity, void *new_buffer);
    i32 Accept(i32 new_size);
    i32 Accept();
    void Term();
    void Update();

    u32 address;        // 0x00
    i32 direction;      // 0x04
    i32 accepted;       // 0x08
    char name[0x80];    // 0x0c
    i32 size;           // 0x8c
    void *buffer;       // 0x90
    i32 capacity;       // 0x94
    i32 transferred;    // 0x98
    NETMESSAGE message; // 0x9c
};

i32 FtpFile::CompareAddress(const NetAddress &other) const {
    return memcmp(&other, &address, sizeof(address));
}

i32 ClassObject::GetAttributeData(i32 attribute, i32 requested_type, void *data, i32 data_size) {
    if (reference != NULL && reference->GetAttributeData(object, attribute, requested_type, data, data_size)) {
        return 1;
    }
    return ed_class->ForwardAttributeData(object, attribute, requested_type, data, data_size);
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

// from lij1 gameapi/unk_00581890.cpp
struct EdControl;
struct EdControl;
struct ChainNodeB;

struct ChainOwnerBLb1_9f8940 {
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
    void Release(ChainNodeB *node, i32 size, char keep);
    u8 pad00[0x484];
};

extern ChainOwnerBLb1_9f8940 *g_unk02a1220c;

struct EdRefConstruct : EdRef {
    EdRefConstruct(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *control, i32 group);

    static void *operator new(size_t) {
        return g_unk02a1220c->Alloc(0x28, 1, (i32) "EdRef", 0);
    }

    static void operator delete(void *p) {
        g_unk02a1220c->Release((ChainNodeB *)p, 0x28, 0);
    }
};

struct EdRefUnk009f8940 : EdRefConstruct {
    EdRefUnk009f8940(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *control);
    virtual void *GetMemberObject(void *object);
    virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
    virtual void SetMemberData(void *object, i32 type, void *data, i32 size, i16 *changed);
};

struct ChainNodeB {
    ChainNodeB *next;
};

EdRefUnk009f8940::EdRefUnk009f8940(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes,
                                   EdControl *control)
    : EdRefConstruct(type_name, member_name, offset, member_size, member_attributes, control, 0) {
}

i32 AIScriptSetStateByName(AISCRIPTPROCESS_s *processor, char *name) {
    AISTATE *state;

    if (name != NULL && processor != NULL && processor->script != NULL) {
        state = (AISTATE *)AIStateFind(name, (AISCRIPT_s *)processor->script);
        if (state != NULL) {
            FUN_006b9720((BugPitScriptOwner *)processor, (char *)state);
            return 1;
        }
    }
    return 0;
}

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);

static i32 FUN_009fe400(AISCRIPTPROCESS_s *processor, AISYS_s *system, AIPACKET_s *packet) {
    AIREFSCRIPT *reference;
    AISTATE *state_ref_owner;
    AICONDITION *entry_condition;

    if (system != NULL && processor != NULL && processor->script != NULL && processor->active_ref_count < 4) {
        for (reference = (AIREFSCRIPT *)NuListGetHead(&processor->script->ref_scripts); reference != NULL;
             reference = (AIREFSCRIPT *)NuListGetNext(&processor->script->ref_scripts, &reference->list_node)) {
            processor->param_stack[1].is_first_time_state = 1;
            processor->param_stack[1].force_complex_eval = 1;
            if ((NuListGetHead(&reference->conditions) == NULL ||
                 FUN_006b3ba0(1, system, &reference->conditions, packet, processor) != NULL) &&
                reference->script != NULL) {
                processor->param_stack[0].is_first_time_state = 1;
                processor->param_stack[0].force_complex_eval = 1;
                entry_condition = FUN_006b3ba0(0, system, &reference->script->base_state->conditions, packet, processor);
                if (entry_condition != NULL && entry_condition->next_state != reference->script->base_state) {
                    processor->active_refs[processor->active_ref_count] = reference;
                    processor->active_ref_count++;
                    AIScriptProcessorInit((AISYS_s *)system, (AIPACKET_s *)packet, (AISCRIPTPROCESS_s *)processor, NULL, NULL, NULL, 0,
                                          (AISCRIPT_s *)reference->script, (AISTATE_s *)entry_condition->next_state);
                    return 1;
                }
            }
        }
        if (processor->state != NULL) {
            state_ref_owner = processor->state;
            for (reference = (AIREFSCRIPT *)NuListGetHead(&state_ref_owner->ref_scripts); reference != NULL;
                 reference = (AIREFSCRIPT *)NuListGetNext(&state_ref_owner->ref_scripts, &reference->list_node)) {
                processor->param_stack[1].is_first_time_state = 1;
                processor->param_stack[1].force_complex_eval = 1;
                if ((NuListGetHead(&reference->conditions) == NULL ||
                     FUN_006b3ba0(1, system, &reference->conditions, packet, processor) != NULL) &&
                    reference->script != NULL) {
                    processor->param_stack[0].is_first_time_state = 1;
                    processor->param_stack[0].force_complex_eval = 1;
                    entry_condition = FUN_006b3ba0(0, system, &reference->script->base_state->conditions, packet, processor);
                    if (entry_condition != NULL && entry_condition->next_state != reference->script->base_state) {
                        processor->active_refs[processor->active_ref_count] = reference;
                        processor->active_ref_count++;
                        AIScriptProcessorInit((AISYS_s *)system, (AIPACKET_s *)packet, (AISCRIPTPROCESS_s *)processor, NULL, NULL, NULL, 0,
                                              (AISCRIPT_s *)reference->script, (AISTATE_s *)entry_condition->next_state);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);

void FUN_006b9720(BugPitScriptOwner *self, char *owner);

struct AiSlotOwner {
    char pad0[0x244];
    char *base;
};

struct AiSlot {
    char pad0[0x38];
    AiSlotOwner *owner;
};

struct AiMaskHolder {
    u8 pad00[0x80 - 0x0];
    __int64 mask;
    u8 pad88[0x280 - 0x88];
};

struct AiMaskCtx {
    u8 pad00[0x1720 - 0x0];
    AiMaskHolder *h1;
    AiMaskHolder *h2;
};

struct AiSlotSrc {
    char pad0[0xa4];
    AiSlot *slot;
};

struct Unk6a42c0Pos {
    char pad0[0x14];
    nuvec_s pos; // 0x14
};

struct Unk6a42c0Sys {
    u8 pad00[0x1720 - 0x0];
    Unk6a42c0Pos *p1698; // 0x1720
    Unk6a42c0Pos *p169c; // 0x1724
};

void *Condition_CurrentLocatorIsInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

f32 Condition_EitherPlayerInTriggerArea(AiMaskCtx *ctx, AiSlotSrc *src, int a2, int a3, AiSlot *slot);

f32 Condition_InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

struct AIPathSysIndy {
    u8 *FUN_009cc320(char *name, i32 unk);
};

static __forceinline void *FindLocatorIndy(AISYS_s *sys, char *arg) {
    if (arg != NULL && sys != NULL && *(AIPathSysIndy **)sys != NULL) {
        u8 *locator = (*(AIPathSysIndy **)sys)->FUN_009cc320(arg, 0);
        if (locator != NULL) {
            return locator + 0x1c;
        }
    }
    return NULL;
}

void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

f32 Condition_OpponentInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

void *Condition_OpponentToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

f32 Condition_OpponentToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

struct AISysIndy {
    AICREATURE_s *FUN_009d4bd0(i32 index);
};

f32 Condition_OriginRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_OriginRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_Player1InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_Player2InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

void *Condition_PlayerToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

f32 Condition_PlayerToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

i32 Action_Circle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                  f32 elapsed);

i32 Action_CircleOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);

i32 Action_CirclePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed);

i32 Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                       f32 elapsed);

i32 Action_FollowOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);

i32 Action_FollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed);

i32 Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                       f32 elapsed);

i32 Action_GoToNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed);

i32 Action_GoToNodeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);

i32 Action_GoToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);

i32 Action_MoveAwayFromNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                            f32 elapsed);

i32 Action_MoveAwayFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                i32 first_time, f32 elapsed);

i32 Action_ResetToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_RetreatFromNearestOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                      i32 first_time, f32 elapsed);

i32 Action_RetreatFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed);

i32 Action_SetHearDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);

i32 Action_SetMaxViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetMinViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetParam(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed);

i32 Action_SetRespawnLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 elapsed);

i32 Action_SetViewDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

extern f32 ai_moveradius;

extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern i32 (*AIBigJumpToDestinationFn)(APIOBJECT_s *, nuvec_s *);

extern f32 (*GetViewRangeFn)(i32 model_id);

extern f32 (*GetHearDistanceFn)(i32 model_id);

extern f32 (*GetMaxViewHeightFn)(i32 model_id);

extern f32 (*GetMinViewHeightFn)(i32 model_id);

extern nuvec_s *(*GetAICreatureOriginFn)(AISYS_s *sys, AIPACKET_s *packet);

struct AIPATH_s;

struct AIPATHNODE_s;

AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 check_level_scripts, i32 check_global_scripts);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 Condition_InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL) {
        AiMaskHolder *object = (AiMaskHolder *)packet->owner;
        if (object != NULL) {
            AIAREA_s *area = (AIAREA_s *)argument;
            if (area == NULL) {
                area = process->unknown_a0;
            }
            if (area != NULL && area->system != NULL) {
                i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->system)->base;
                __int64 mask = (i32)(1u << index);
                if (object->mask & mask) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

f32 Condition_Player1InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x1698: player 1; 0x244: the trigger areas.
    if (sys != NULL && ((AiMaskCtx *)sys)->h1 != NULL && *(void **)((u8 *)sys + 0x244) != NULL) {
        AiMaskHolder *object = ((AiMaskCtx *)sys)->h1;
        AIAREA_s *area = (AIAREA_s *)argument;
        if (area == NULL) {
            area = process->unknown_a0;
        }
        if (area != NULL && area->system != NULL) {
            i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->system)->base;
            __int64 mask = (i32)(1u << index);
            if (object->mask & mask) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_Player2InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (sys != NULL) {
        // 0x169c: player 2.
        AiMaskHolder *object = ((AiMaskCtx *)sys)->h2;
        if (object != NULL) {
            AIAREA_s *area = (AIAREA_s *)argument;
            if (area == NULL) {
                area = process->unknown_a0;
            }
            if (area != NULL && area->system != NULL) {
                i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->system)->base;
                __int64 mask = (i32)(1u << index);
                if (object->mask & mask) {
                    return 1.0f;
                }
            }
        }
    }
    return 0.0f;
}

f32 Condition_EitherPlayerInTriggerArea(AiMaskCtx *ctx, AiSlotSrc *src, int a2, int a3, AiSlot *slot) {
    if (ctx != 0) {
        if (slot == 0) {
            slot = src->slot;
            if (slot == 0) {
                return 0.0f;
            }
        }
        if (ctx->h1 != 0 && slot->owner != 0 && ((__int64)(1 << (((char *)slot - slot->owner->base) >> 6)) & ctx->h1->mask) != 0) {
            return 1.0f;
        }
        if (ctx->h2 != 0 && slot->owner != 0 && ((__int64)(1 << (((char *)slot - slot->owner->base) >> 6)) & ctx->h2->mask) != 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_OpponentInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL && packet->owner != NULL) {
        AiMaskHolder *object = (AiMaskHolder *)packet->opponent;
        AIAREA_s *area = (AIAREA_s *)argument;
        if (area == NULL) {
            area = process->unknown_a0;
        }
        if (area != NULL && area->system != NULL) {
            i32 index = area - (AIAREA_s *)((AiSlotOwner *)area->system)->base;
            __int64 mask = (i32)(1u << index);
            if (object->mask & mask) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

f32 Condition_OriginRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL) {
        nuvec_s *origin = GetAICreatureOriginFn != NULL ? GetAICreatureOriginFn(sys, packet) : NULL;
        if (origin != NULL) {
            return NuVecDist(&packet->terrain_origin, origin, NULL);
        }
        if (sys != NULL && packet->creature_index != 0xff) {
            AICREATURE_s *creature = ((AISysIndy *)sys)->FUN_009d4bd0(packet->creature_index);
            return NuVecDist(&packet->terrain_origin, &creature->position, NULL);
        }
    }
    return 0.0f;
}

f32 Condition_OriginRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL) {
        nuvec_s *origin = GetAICreatureOriginFn != NULL ? GetAICreatureOriginFn(sys, packet) : NULL;
        if (origin != NULL) {
            return NuVecXZDist(&packet->terrain_origin, origin, NULL);
        }
        if (sys != NULL && packet->creature_index != 0xff) {
            AICREATURE_s *creature = ((AISysIndy *)sys)->FUN_009d4bd0(packet->creature_index);
            return NuVecXZDist(&packet->terrain_origin, &creature->position, NULL);
        }
    }
    return 0.0f;
}

f32 Condition_OpponentToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        if (GetAICreatureOriginFn != NULL) {
            nuvec_s *origin = GetAICreatureOriginFn(sys, packet);
            if (origin != NULL) {
                return NuVecDist(&packet->opponent->position, origin, NULL);
            }
        }
        if (sys != NULL && packet->creature_index != 0xff) {
            AICREATURE_s *creature = ((AISysIndy *)sys)->FUN_009d4bd0(packet->creature_index);
            return NuVecDist(&packet->opponent->position, &creature->position, NULL);
        }
    }
    return FLT_MAX;
}

f32 Condition_PlayerToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && sys != NULL && ((Unk6a42c0Sys *)sys)->p1698 != NULL) {
        nuvec_s *origin;
        if (GetAICreatureOriginFn != NULL && (origin = GetAICreatureOriginFn(sys, packet)) != NULL) {
            return NuVecDist(&((Unk6a42c0Sys *)sys)->p1698->pos, origin, NULL);
        }
        if (packet->creature_index != 0xff) {
            AICREATURE_s *creature = ((AISysIndy *)sys)->FUN_009d4bd0(packet->creature_index);
            return NuVecDist(&((Unk6a42c0Sys *)sys)->p1698->pos, &creature->position, NULL);
        }
    }
    return FLT_MAX;
}

i32 Action_ResetToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || sys == NULL) {
        return 1;
    }
    nuvec_s *(*fn)(AISYS_s *, AIPACKET_s *) = GetAICreatureOriginFn;
    nuvec_s *origin = fn != NULL ? fn(sys, packet) : NULL;
    if (origin != NULL) {
        packet->owner->position = *origin;
    } else if (packet->owner != NULL && (packet->owner->motion_flags & 0x400) && packet->creature_index != 0xff) {
        packet->owner->position = sys->creatures[packet->creature_index].position;
    }
    return 1;
}

i32 Action_SetParam(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed) {
    i32 index;
    i32 i;
    char *value;
    u8 *creature;

    if (packet == NULL || processor == NULL || processor->script == NULL) {
        return 1;
    }
    if (packet->creature_index == 0xff) {
        creature = NULL;
    } else {
        creature = (u8 *)&sys->creatures[packet->creature_index];
    }
    for (i = 0; i < param_count - 1; i++) {
        for (index = 0; index < 4; index++) {
            if (NuStrICmp(params[i], processor->script->params[index].name) == 0) {
                if (NuStrICmp(params[i + 1], "default") == 0) {
                    if (creature != NULL && (*(i32 *)(creature + 0x4c) & (2LL << index)) != 0) {
                        processor->params[index] = ((f32 *)(creature + 0x64))[index];
                    } else {
                        processor->params[index] = processor->script->params[index].default_val;
                    }
                } else if ((value = NuStrIStr(params[i + 1], "inc=")) != NULL) {
                    value += NuStrLen("inc=");
                    processor->params[index] += AIParamToFloatEx(packet, (AISCRIPTPROCESS *)packet, value);
                } else if ((value = NuStrIStr(params[i + 1], "dec=")) != NULL) {
                    value += NuStrLen("dec=");
                    processor->params[index] -= AIParamToFloatEx(packet, (AISCRIPTPROCESS *)packet, value);
                } else {
                    processor->params[index] = AIParamToFloatEx(packet, (AISCRIPTPROCESS *)packet, params[i + 1]);
                }
                i++;
                break;
            }
        }
    }
    return 1;
}

struct nuvec_s;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);

AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name) {
    if (sys != NULL) {
        for (i32 i = 0; i < sys->area_count; ++i) {
            AIAREA_s *area = &sys->areas[i];
            if (NuStrICmp(name, area->name) == 0) {
                return area;
            }
        }
    }
    return NULL;
}

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

f32 NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta);

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct nuvec_s;

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

struct nuvec_s;

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);

extern "C++" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// `inline`: FUN_009d5af0 only matches if VC8 does not rely on the registers
// this one leaves alone.
inline int AIBugPitGrid48::IndexOf(int ix, int iz) {
    if (clamp) {
        int cx;
        int cz;
        if (ix < 0) {
            cx = 0;
        } else if (ix > width - 1) {
            cx = width - 1;
        } else {
            cx = ix;
        }
        if (iz < 0) {
            cz = 0;
        } else if (iz > height - 1) {
            cz = height - 1;
        } else {
            cz = iz;
        }
        return width * cz + cx;
    }
    if (ix >= 0 && ix < width && iz >= 0 && iz < height) {
        return width * iz + ix;
    }
    return cellCount - 1;
}

i32 FUN_009ce600(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

i32 FUN_009ce600(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);

i32 NuRand(struct NURAND *rand);

#define RESPAWN_LOCATOR(packet) (*(void **)((u8 *)(packet) + 0x1c0))

void FUN_009cf8a0(void *list, void *packet, void *proc);

static void FUN_009cf8a0(NULISTHDR *conditions, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICONDITION *condition, i32 stack_index) {
    AICONDITION *remaining;

    if (processor->param_stack[stack_index].force_complex_eval != 0) {
        if (processor->param_stack[stack_index].is_first_time_state != 0) {
            remaining = (AICONDITION *)NuListGetNext(conditions, (NULISTLNK *)condition);
            while (remaining != NULL) {
                if ((remaining->flags & 8) != 0) {
                    processor->param_stack[stack_index].complex_params[remaining->param_index] =
                        AIParamToFloatEx(packet, processor, remaining->complex_expression);
                }
                remaining = (AICONDITION *)NuListGetNext(conditions, &remaining->list_node);
            }
        }
        processor->param_stack[stack_index].force_complex_eval = 0;
    }
}

static AICONDITION *FUN_009cf920(i32 stack_index, AISYS_s *system, NULISTHDR *conditions, AIPACKET_s *packet,
                                 AISCRIPTPROCESS_s *processor) {
    AICONDITION *condition;

    if (processor != NULL && conditions != NULL) {
        for (condition = (AICONDITION *)NuListGetHead(conditions); condition != NULL;
             condition = (AICONDITION *)NuListGetNext(conditions, &condition->list_node)) {
            if (condition->definition != NULL && FUN_009ce600((AISYS_s *)system, (AISCRIPTPROCESS_s *)processor, (AIPACKET_s *)packet,
                                                              (AICONDITION_s *)condition, stack_index) != 0) {
                if ((condition->flags & 1) == 0) {
                    FUN_009cf8a0(conditions, packet, processor, condition, stack_index);
                    processor->param_stack[stack_index].is_first_time_state = 0;
                    return condition;
                }
            } else {
                while (condition != NULL && (condition->flags & 1) != 0) {
                    condition = (AICONDITION *)NuListGetNext(conditions, &condition->list_node);
                    if (condition == NULL) {
                        break;
                    }
                    if (processor->param_stack[stack_index].is_first_time_state != 0 && (condition->flags & 8) != 0) {
                        processor->param_stack[stack_index].complex_params[condition->param_index] =
                            AIParamToFloatEx(packet, processor, condition->complex_expression);
                        condition->param_value = processor->param_stack[stack_index].complex_params[condition->param_index];
                    }
                }
                if (condition == NULL) {
                    break;
                }
            }
        }
        FUN_009cf8a0(conditions, packet, processor, condition, stack_index);
        processor->param_stack[stack_index].is_first_time_state = 0;
    }
    return NULL;
}

void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return FindLocatorIndy(sys, arg);
}

void *Condition_CurrentLocatorIsInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return FindLocatorIndy(sys, arg);
}

void *Condition_OpponentToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return FindLocatorIndy(sys, arg);
}

void *Condition_PlayerToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return FindLocatorIndy(sys, arg);
}

i32 Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                       f32 elapsed) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL && packet->path_info.path != NULL &&
        packet->path_info.connection != NULL) {
        if (first_time != 0) {
            processor->action_data_3 = processor->locator;
            i32 index;
            for (index = 0; index < param_count; ++index) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }
                char *value = NuStrIStr(params[index], "name");
                if (value != NULL) {
                    ++index;
                    char *name = value + NuStrLen("name") + 1;
                    processor->action_data_3 = AIPathFindLocator(sys, name);
                }
            }
        }
        AILOCATOR_s *locator = (AILOCATOR_s *)processor->action_data_3;
        if (locator != NULL) {
            packet->movement_look_target = &locator->position;
            return 1;
        }
        return 0;
    }
    return 1;
}

struct GTLCharacterData_s {
    u8 pad0[0xc];
    char *name; // 0x0c
};

// Action_GoToLocator's view of the object behind packet->pd0 / pe4.
struct GTLOwner_s {
    void *objptr;
    GTLCharacterData_s *character_data;
    u8 pad08[0x14 - 0x8];
    nuvec_s position;
    u8 pad20[0x50 - 0x20];
    f32 horizontal_velocity_magnitude;
    u8 pad54[0x6c - 0x54];
    i8 locator_name_index;
    // 0x24c
    u8 grounded;
    u8 pad70[0x250 - 0x70]; // 0x24d
};

#define GTL_OWNER(p) ((GTLOwner_s *)(p)->owner)

i32 Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed) {
    char *value;
    char buffer[64];
    i32 personal = 0;
    i32 indexed = 0;
    i32 random_count = 0;
    char *name = NULL;
    i32 index;

    if (packet == NULL || GTL_OWNER(packet) == NULL || GTL_OWNER(packet)->objptr == NULL || packet->path_info.path == NULL ||
        packet->path_info.connection == NULL || first_time == 0) {
        return 1;
    }

    processor->locator = NULL;
    for (index = 0; index < param_count; index++) {
        value = NuStrIStr(params[index], "name");
        if (value != NULL) {
            name = value + 5;
        } else if (NuStrIStr(params[index], "personal") != NULL) {
            personal = 1;
        } else if (NuStrIStr(params[index], "indexed") != NULL) {
            indexed = 1;
        } else {
            value = NuStrIStr(params[index], "random");
            if (value != NULL) {
                random_count = (i32)AIParamToFloatEx(packet, (AISCRIPTPROCESS_s *)packet, value + 7);
            }
        }
    }

    if (name != NULL) {
        if (indexed != 0 && GTL_OWNER(packet)->locator_name_index != -1) {
            sprintf(buffer, "%s_%d", name, GTL_OWNER(packet)->locator_name_index);
        } else if (personal != 0 && GTL_OWNER(packet)->character_data != NULL) {
            sprintf(buffer, "%s_%s", name, GTL_OWNER(packet)->character_data->name);
        } else if (random_count != 0) {
            sprintf(buffer, "%s_%d", name, NuRand(NULL) % random_count);
        } else {
            sprintf(buffer, name);
        }
        processor->locator = AIPathFindLocator(sys, buffer);
    }
    return 1;
}

i32 Action_SetRespawnLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 elapsed) {
    struct AILOCATOR_s *locators[32];
    if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
        return 1;
    }
    if (first_time != 0) {
        RESPAWN_LOCATOR(packet) = processor->locator;
        i32 count = 0;
        for (i32 i = 0; i < param_count; i++) {
            char *value = NuStrIStr(params[i], "locator");
            if (value != NULL) {
                if (count < 32) {
                    locators[count] = AIPathFindLocator(sys, value + 8);
                    if (locators[count] != NULL) {
                        count++;
                    }
                }
            } else if (NuStrICmp(params[i], "clear") == 0) {
                RESPAWN_LOCATOR(packet) = NULL;
                return 1;
            }
        }
        if (count != 0) {
            RESPAWN_LOCATOR(packet) = locators[NuRand(NULL) % count];
        }
    }
    return 1;
}

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

struct Unk006b93a0Grid : AIBugPitGrid48 {
    int IndexOfPos(const AIVec *pos);
};

int Unk006b93a0Grid::IndexOfPos(const AIVec *pos) {
    AIVec d;
    d.x = pos->x - originX;
    d.z = pos->z - originZ;
    float s = invCellSize;
    d.x *= s;
    d.z *= s;
    return IndexOf((int)d.x, (int)d.z);
}

AIVec AIBugPitGrid48::CellCenterOf(const AIBugPitCell48 *cell) {
    int index = cell - cells;
    if (index >= 0 && index < cellCount) {
        int ix;
        int iz;
        CellOf(index, &ix, &iz);
        return CellCenter(ix, iz);
    }
    return AIVec(0.0f, 0.0f, 0.0f, 1.0f);
}

struct Unk006b94c0Grid : AIBugPitGrid32 {
    int IndexOfPos(const AIVec *pos);
};

int Unk006b94c0Grid::IndexOfPos(const AIVec *pos) {
    AIVec d;
    d.x = pos->x - originX;
    d.z = pos->z - originZ;
    float s = invCellSize;
    d.x *= s;
    d.z *= s;
    return IndexOf((int)d.x, (int)d.z);
}

AIVec AIBugPitGrid32::CellCenterOf(const AIBugPitCell32 *cell) {
    int index = cell - cells;
    if (index >= 0 && index < cellCount) {
        int ix;
        int iz;
        CellOf(index, &ix, &iz);
        return CellCenter(ix, iz);
    }
    return AIVec(0.0f, 0.0f, 0.0f, 1.0f);
}

void FollowAPIObject(APIOBJECT_s *api, void *target, u8 flags, f32 param, u8 unk);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

void FUN_009fe1e0(BugPitScriptOwner *self, char *owner);

AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 check_level_scripts, i32 check_global_scripts);

#define BP_PROC_B5(p) (((u8 *)(p))[0xb5])

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state) {
    i32 i;

    if (processor == NULL) {
        return;
    }
    BP_PROC_B5(processor) &= 0xfc;
    processor->unknown_flag_4 = 0;
    processor->unknown_b2 = 0;
    if (script == NULL) {
        script = AIScriptFind(system, script_name, can_use_default, 1, 1);
    }
    if (script != NULL) {
        processor->script = script;
        processor->next_state = NULL;
        if (processor->base_script == NULL) {
            processor->base_script = script;
        }
        if (creature != NULL) {
            for (i = 0; i < 4; i++) {
                processor->params[i] = creature->script_params[i];
            }
            for (i = 0; i < 4; i++) {
                if ((creature->flags & ((i64)2 << i)) == 0) {
                    processor->params[i] = script->params[i].default_val;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                processor->params[i] = script->params[i].default_val;
            }
        }
        if (start_state == NULL && start_state_name != NULL) {
            start_state = (AISTATE *)AIStateFind(start_state_name, (AISCRIPT_s *)script);
        }
        if (start_state != NULL) {
            FUN_009fe1e0((BugPitScriptOwner *)processor, (char *)start_state);
        } else {
            AIScriptSetStateByName(processor, "Base");
        }
    }
    processor->interrupt_timer = 0.0f;
    processor->interrupt_priority = 0;
    processor->interrupt_id = 0;
    processor->interrupt_state = NULL;
    processor->return_to_state = NULL;
}

void FollowAPIObject(APIOBJECT_s *api, void *target_, u8 flags, f32 movement_parameter);

i32 Action_FollowOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed) {
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 index = 0; index < param_count; ++index) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[index], "ignore_radius") == 0) {
                processor->action_data_1 |= 2;
            } else if (NuStrICmp(params[index], "can_go_off_path") == 0) {
                processor->action_data_1 |= 1;
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[index]);
            }
        }
    }
    APIOBJECT_s *target = packet->opponent;
    if (target != NULL && target->ai != NULL) {
        FollowAPIObject(packet->owner, target, processor->action_data_1, packet->movement_instruction_parameter, ((u8 *)sys)[4]);
    }
    return 0;
}

i32 Action_FollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed) {
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 index = 0; index < param_count; ++index) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[index], "ignore_radius") == 0) {
                processor->action_data_1 |= 2;
            } else if (NuStrICmp(params[index], "can_go_off_path") == 0) {
                processor->action_data_1 |= 1;
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[index]);
            }
        }
    }
    // 0x1698: sys->player_1
    APIOBJECT_s *player = *(APIOBJECT_s **)((u8 *)sys + 0x1720);
    if (player != NULL && player->ai != NULL) {
        FollowAPIObject(packet->owner, player, processor->action_data_1, packet->movement_instruction_parameter, ((u8 *)sys)[4]);
    }
    return 0;
}

// Inlined into its callers in this file; Batman drops saga's formation case.
static __forceinline void AIMoveInstructionInline(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info,
                                                  i32 mode, f32 movement_parameter) {
    if (destination != NULL) {
        *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
    }
    if (path_info != NULL) {
        *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
    }
    *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
    packet->flags = (packet->flags & ~7) | (mode & 7);
    *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// 0x1698/0x169c: sys->player_1/player_2
#define PLAYER(sys, n) (((APIOBJECT_s **)((u8 *)(sys) + 0x1698))[n])

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

i32 Action_Circle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                  f32 elapsed) {
    nuvec_s difference;
    if (packet == NULL || sys == NULL || PLAYER(sys, 0) == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
                continue;
            }
            char *value;
            if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0) {
                packet->circle_clockwise = 0;
            } else if (NuStrICmp(params[i], "CLOCKWISE") == 0) {
                packet->circle_clockwise = 1;
            } else if (NuStrICmp(params[i], "REVERSE") == 0) {
                packet->circle_clockwise = !packet->circle_clockwise;
            } else if (NuStrICmp(params[i], "facing") == 0) {
                processor->action_data_1 |= 1;
            } else if (NuStrICmp(params[i], "currentdist") == 0) {
                processor->action_data_1 |= 4;
            } else if ((value = NuStrIStr(params[i], "locator=")) != NULL) {
                processor->action_data_3 = AIPathFindLocator(sys, value + 8);
                if (processor->action_data_3 != NULL) {
                    processor->action_data_1 |= 0x10;
                }
            } else if (NuStrIStr(params[i], "current_position") != NULL) {
                processor->action_data_1 |= 8;
                processor->action_pos = *(nuvec_s *)((u8 *)packet + 0x14c);
            } else if (NuStrICmp(params[i], "origin") == 0) {
                if (packet->creature_index != 0xff) {
                    processor->action_data_1 |= 0x20;
                }
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
        if ((processor->action_data_1 & 0x38) == 0) {
            processor->action_data_1 |= 8;
            processor->action_pos = *(nuvec_s *)((u8 *)packet + 0x14c);
        }
    }
    nuvec_s *position = NULL;
    AIPATHINFO *path = NULL;
    if ((processor->action_data_1 & 8) != 0) {
        path = (AIPATHINFO *)((u8 *)packet + 0x158);
        position = &processor->action_pos;
    } else if ((processor->action_data_1 & 0x10) != 0) {
        u8 *locator = (u8 *)processor->action_data_3;
        path = (AIPATHINFO *)(locator + 0x20);
        position = (nuvec_s *)(locator + 0x10);
    } else if ((processor->action_data_1 & 0x20) != 0) {
        u8 *creature = *(u8 **)((u8 *)sys + 0x224) + packet->creature_index * 0xa8;
        path = (AIPATHINFO *)(creature + 0x30);
        position = GetAICreatureOriginFn != NULL ? GetAICreatureOriginFn(sys, packet) : NULL;
        if (position == NULL) {
            position = (nuvec_s *)(creature + 0x20);
        }
    }
    if (path != NULL && position != NULL) {
        if ((processor->action_data_1 & 4) != 0) {
            packet->movement_instruction_parameter = NuVecXZDist((nuvec_s *)((u8 *)packet + 0x14c), position, &difference);
        }
        AIMoveInstructionInline(packet, position, 0.0f, path, 3, packet->movement_instruction_parameter);
        if ((processor->action_data_1 & 1) != 0) {
            packet->movement_look_target = position;
        }
    }
    return 0;
}

i32 Action_CirclePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed) {
    nuvec_s difference;
    if (packet == NULL || sys == NULL || PLAYER(sys, 0) == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0) {
                packet->circle_clockwise = 0;
            } else if (NuStrICmp(params[i], "CLOCKWISE") == 0) {
                packet->circle_clockwise = 1;
            } else if (NuStrICmp(params[i], "REVERSE") == 0) {
                packet->circle_clockwise = !packet->circle_clockwise;
            } else if (NuStrICmp(params[i], "facing") == 0) {
                processor->action_data_1 |= 1;
            } else if (NuStrICmp(params[i], "can_go_off_path") == 0) {
                processor->action_data_1 |= 2;
            } else if (NuStrICmp(params[i], "currentdist") == 0) {
                processor->action_data_1 |= 4;
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
    }
    if (PLAYER(sys, 0) != NULL) {
        if ((processor->action_data_1 & 4) != 0) {
            packet->movement_instruction_parameter =
                NuVecXZDist((nuvec_s *)((u8 *)packet + 0x14c), (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x174), &difference);
        }
        nuvec_s *position = (processor->action_data_1 & 2) != 0 ? (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x14c)
                                                                : (nuvec_s *)((u8 *)PLAYER(sys, 0)->ai + 0x174);
        AIMoveInstructionInline(packet, position, *(f32 *)((u8 *)PLAYER(sys, 0)->ai + 0x120),
                                (AIPATHINFO *)((u8 *)PLAYER(sys, 0)->ai + 0x158), 3, packet->movement_instruction_parameter);
        if ((processor->action_data_1 & 1) != 0) {
            packet->movement_look_target = position;
        }
    }
    return 0;
}

i32 Action_CircleOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed) {
    nuvec_s difference;
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[i], "ANTICLOCKWISE") == 0) {
                packet->circle_clockwise = 0;
            } else if (NuStrICmp(params[i], "CLOCKWISE") == 0) {
                packet->circle_clockwise = 1;
            } else if (NuStrICmp(params[i], "REVERSE") == 0) {
                packet->circle_clockwise = !packet->circle_clockwise;
            } else if (NuStrICmp(params[i], "RANDOM") == 0) {
                if (NuRandFloat() < 0.5f) {
                    packet->circle_clockwise = 0;
                } else {
                    packet->circle_clockwise = 1;
                }
            } else if (NuStrICmp(params[i], "facing") == 0) {
                processor->action_data_1 |= 1;
            } else if (NuStrICmp(params[i], "can_go_off_path") == 0) {
                processor->action_data_1 |= 2;
            } else if (NuStrICmp(params[i], "currentdist") == 0) {
                processor->action_data_1 |= 4;
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
    }
    if (packet->opponent != NULL && packet->opponent->ai != NULL) {
        if ((processor->action_data_1 & 4) != 0) {
            packet->movement_instruction_parameter =
                NuVecXZDist((nuvec_s *)((u8 *)packet + 0x14c), (nuvec_s *)((u8 *)packet->opponent->ai + 0x174), &difference);
        }
        nuvec_s *position = (processor->action_data_1 & 2) != 0 ? (nuvec_s *)((u8 *)packet->opponent->ai + 0x14c)
                                                                : (nuvec_s *)((u8 *)packet->opponent->ai + 0x174);
        AIMoveInstructionInline(packet, position, *(f32 *)((u8 *)packet->opponent->ai + 0x120),
                                (AIPATHINFO *)((u8 *)packet->opponent->ai + 0x158), 3, packet->movement_instruction_parameter);
        if ((processor->action_data_1 & 1) != 0) {
            packet->movement_look_target = position;
        }
    }
    return 0;
}

i32 Action_MoveAwayFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                i32 first_time, f32 elapsed) {
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[i], "face") == 0) {
                processor->action_data_1 = 1;
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
    }
    APIOBJECT_s *target = packet->opponent;
    if (target != NULL && target->ai != NULL) {
        AIMoveInstructionInline(packet, (nuvec_s *)((u8 *)target->ai + 0x174), *(f32 *)((u8 *)target->ai + 0x120),
                                (AIPATHINFO *)((u8 *)target->ai + 0x158), 2, packet->movement_instruction_parameter);
        if (processor->action_data_1 != 0) {
            packet->movement_look_target = &target->position;
        }
    }
    return 0;
}

i32 Action_RetreatFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed) {
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        packet->movement_instruction_parameter = 1.0f;
        for (i32 i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn == NULL || AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) == 0) {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
    }
    if (packet->opponent != NULL && packet->opponent->ai != NULL) {
        AIMoveInstructionInline(packet, (nuvec_s *)((u8 *)packet->opponent->ai + 0x174), *(f32 *)((u8 *)packet->opponent->ai + 0x120),
                                (AIPATHINFO *)((u8 *)packet->opponent->ai + 0x158), 2, packet->movement_instruction_parameter);
    }
    return 0;
}

// the out-of-line copy (0x006b7110)
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct AIPATHNODE_s *AIPathFindNode(AISYS_s *system, struct AIPATH_s *path, char *name);

struct GTNPATHCNX_s {
    u8 pad0[0x10];
    u8 node_indices[2]; // 0x10
};

struct GTNPATHNODE_s {
    char *name;       // 0x00
    nuvec_s position; // 0x04
    u8 pad10[4];
    f32 radius_squared; // 0x14
    u8 pad18[0x28 - 0x18];
    u8 connection_count; // 0x28
    u8 pad29[0x34 - 0x29];
    GTNPATHCNX_s **connections; // 0x34
    u8 pad38[0x5c - 0x38];
};

struct GTNPATH_s {
    u8 pad0[0x7c];
    GTNPATHNODE_s *nodes; // 0x7c
};

// processor +0x84
struct GTNPATHINFO_s {
    GTNPATH_s *path;          // 0x00
    GTNPATHCNX_s *connection; // 0x04
    u8 direction;             // 0x08
    u8 pad9[0xe - 9];
    u16 flags; // 0x0e
    f32 dist;  // 0x10
    f32 width; // 0x14
};

#define GTN_PATHINFO(p) ((GTNPATHINFO_s *)((u8 *)(p) + 0x84))

i32 Action_RetreatFromNearestOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                      i32 first_time, f32 elapsed) {
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        packet->movement_instruction_parameter = 1.0f;
        for (i32 i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn == NULL || AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) == 0) {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
    }
    if (packet->nearest_opponent != NULL) {
        u8 *target = (u8 *)packet->nearest_opponent->ai;
        AIMoveInstructionInline(packet, (nuvec_s *)(target + 0x174), *(f32 *)(target + 0x120), (AIPATHINFO *)(target + 0x158), 2,
                                packet->movement_instruction_parameter);
    }
    return 0;
}

i32 Action_GoToNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed) {
    nuvec_s difference;
    i32 index;
    GTNPATHNODE_s *node;
    i32 node_index;
    GTNPATHNODE_s *node_2;
    f32 distance_squared;

    if (packet == NULL || packet->owner == NULL || packet->path_info.path == NULL || packet->path_info.connection == NULL) {
        return 1;
    }

    if (first_time != 0) {
        if (param_count != 0) {
            for (index = 1; index < param_count; ++index) {
                if (AIActionParseSpeedFn == NULL || AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) == 0) {
                    packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[index]);
                }
            }
            processor->action_data_3 = AIPathFindNode(sys, (struct AIPATH_s *)packet->path_info.path, params[0]);
            node = (GTNPATHNODE_s *)processor->action_data_3;
            if (node != NULL && node->connection_count != 0) {
                GTNPATH_s *path = (GTNPATH_s *)packet->path_info.path;
                node_index = node - path->nodes;
                GTN_PATHINFO(processor)->path = path;
                GTN_PATHINFO(processor)->connection = node->connections[0];
                if (GTN_PATHINFO(processor)->connection->node_indices[0] == node_index) {
                    GTN_PATHINFO(processor)->dist = 0.0f;
                } else {
                    GTN_PATHINFO(processor)->dist = 1.0f;
                }
                GTN_PATHINFO(processor)->direction = 0;
                GTN_PATHINFO(processor)->flags |= 1;
                GTN_PATHINFO(processor)->width = 0.0f;
                AIMoveInstruction(packet, &node->position, 0.0f, (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                                  packet->movement_instruction_parameter);
            } else {
                return 1;
            }
        }
        return 0;
    }

    node_2 = (GTNPATHNODE_s *)processor->action_data_3;
    if (node_2 == NULL) {
        return 1;
    }
    distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &node_2->position, &difference);
    AIMoveInstruction(packet, &node_2->position, 0.0f, (AIPATHINFO *)GTN_PATHINFO(processor), 1, packet->movement_instruction_parameter);
    if (!(distance_squared < node_2->radius_squared)) {
        return 0;
    }
    return 1;
}

i32 Action_GoToNodeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed) {
    nuvec_s difference;
    i32 selected;
    GTNPATHNODE_s *node;
    i32 node_index;
    GTNPATHNODE_s *node_2;
    f32 distance_squared;

    if (packet == NULL || packet->owner == NULL || packet->path_info.path == NULL || packet->path_info.connection == NULL) {
        return 1;
    }
    if (first_time != 0) {
        if (param_count != 0) {
            selected = (i32)(NuRandFloat() * param_count);
            if (selected >= param_count) {
                selected = param_count - 1;
            }
            processor->action_data_3 = AIPathFindNode(sys, (struct AIPATH_s *)packet->path_info.path, params[selected]);
            node = (GTNPATHNODE_s *)processor->action_data_3;
            if (node != NULL && node->connection_count != 0) {
                GTNPATH_s *path = (GTNPATH_s *)packet->path_info.path;
                node_index = node - path->nodes;
                GTN_PATHINFO(processor)->path = path;
                GTN_PATHINFO(processor)->connection = node->connections[0];
                if (GTN_PATHINFO(processor)->connection->node_indices[0] == node_index) {
                    GTN_PATHINFO(processor)->dist = 0.0f;
                } else {
                    GTN_PATHINFO(processor)->dist = 1.0f;
                }
                GTN_PATHINFO(processor)->direction = 0;
                GTN_PATHINFO(processor)->flags |= 1;
                GTN_PATHINFO(processor)->width = 0.0f;
                AIMoveInstruction(packet, &node->position, 0.0f, (AIPATHINFO *)GTN_PATHINFO(processor), 1,
                                  packet->movement_instruction_parameter);
            } else {
                return 1;
            }
        }
        return 0;
    }
    node_2 = (GTNPATHNODE_s *)processor->action_data_3;
    if (node_2 == NULL) {
        return 1;
    }
    distance_squared = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &node_2->position, &difference);
    AIMoveInstruction(packet, &node_2->position, 0.0f, (AIPATHINFO *)GTN_PATHINFO(processor), 1, packet->movement_instruction_parameter);
    if (!(distance_squared < node_2->radius_squared)) {
        return 0;
    }
    return 1;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// Batman's path cursor is a dword longer, so the timer sits at +0xa0.
#define GTO_TIMER(p) (*(f32 *)((u8 *)(p) + 0xa0))

// AISYS_s +0x224 entries
struct GTOCREATURE_s {
    u8 pad0[0x20];
    nuvec_s pos;          // 0x20
    i32 y_rot;            // 0x2c
    AIPATHINFO path_info; // 0x30
    u8 pad4c[0xa8 - 0x4c];
};

i32 Action_GoToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed) {
    nuvec_s difference;
    GTOCREATURE_s *creature;
    nuvec_s *origin;
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    i32 index;
    char *value;
    f32 distance_squared;
    f32 range;

    if (packet == NULL || packet->owner == NULL || packet->path_info.path == NULL || packet->path_info.connection == NULL ||
        (packet->owner->motion_flags & 0x400) == 0 || packet->creature_index == 0xff) {
        return 1;
    }
    creature = &(*(GTOCREATURE_s **)((u8 *)sys + 0x224))[packet->creature_index];
    origin = GetAICreatureOriginFn != NULL ? GetAICreatureOriginFn(sys, packet) : NULL;
    if (origin == NULL) {
        origin = &creature->pos;
    }

    if (first_time != 0) {
        packet->movement_instruction_parameter = 0.2f;
        if (param_count != 0) {
            for (index = 0; index < param_count; ++index) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }
                value = NuStrIStr(params[index], "waittime");
                if (value != NULL) {
                    value += NuStrLen("waittime") + 1;
                    GTO_TIMER(processor) = AIParamToFloatEx(packet, processor, value);
                } else if ((value = NuStrIStr(params[index], "mintime")) != NULL) {
                    value += NuStrLen("mintime") + 1;
                    min_time = AIParamToFloatEx(packet, processor, value);
                } else if ((value = NuStrIStr(params[index], "maxtime")) != NULL) {
                    value += NuStrLen("maxtime") + 1;
                    max_time = AIParamToFloatEx(packet, processor, value);
                } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
                    processor->action_data_2 = 1;
                } else if ((value = NuStrIStr(params[index], "goalrange")) != NULL) {
                    value += NuStrLen("goalrange") + 1;
                    packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, value);
                } else {
                    packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[index]);
                }
            }
        }
        if (GTO_TIMER(processor) == 0.0f) {
            if (max_time > min_time) {
                GTO_TIMER(processor) = NuRandFloat() * (max_time - min_time) + min_time;
            } else {
                GTO_TIMER(processor) = 0.01f;
            }
        }
        AIMoveInstruction(packet, origin, 0.0f, &creature->path_info, 1, packet->movement_instruction_parameter);
        processor->action_pos.x = 0.0f;
        processor->action_pos.y = 0.0f;
        processor->action_pos.z = 1.0f;
        NuVecRotateY(&processor->action_pos, &processor->action_pos, creature->y_rot);
        NuVecAdd(&processor->action_pos, &processor->action_pos, origin);
        return 0;
    }

    AIMoveInstruction(packet, origin, 0.0f, &creature->path_info, 1, packet->movement_instruction_parameter);
    distance_squared = processor->action_data_2 != 0 ? NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c), origin, &difference)
                                                     : NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c), origin, &difference);
    range = packet->movement_instruction_parameter + ai_moveradius;
    range = elapsed * *(f32 *)((u8 *)packet->owner + 0x50) + range;
    if (distance_squared < range * range) {
        packet->movement_look_target = &processor->action_pos;
        if (GTO_TIMER(processor) > 0.0f) {
            GTO_TIMER(processor) -= elapsed;
            if (GTO_TIMER(processor) < 0.0f) {
                GTO_TIMER(processor) = 0.0f;
            }
        } else {
            return 1;
        }
    }
    return 0;
}

#define GTL_OPPONENT(p) ((GTLOwner_s *)(p)->opponent)

i32 Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                       f32 elapsed) {
    AILOCATOR_s *locator;
    nuvec_s distance_vector;
    f32 distance_squared;
    f32 reach_distance;
    i32 use_personal_name = 0;
    i32 use_indexed_name = 0;
    i32 random_locator_count = 0;
    f32 minimum_time = 0.0f;
    f32 maximum_time = 0.0f;
    char locator_name[56];
    i32 index;
    char *value;

    if (packet == NULL || GTL_OWNER(packet) == NULL || GTL_OWNER(packet)->objptr == NULL || packet->path_info.path == NULL ||
        packet->path_info.connection == NULL) {
        return 1;
    }

    if (is_first_time != 0) {
        processor->action_data_1 = 0;
        processor->action_data_3 = processor->locator;

        if (param_count != 0) {
            for (index = 0; index < param_count; ++index) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }

                if (NuStrIStr(params[index], "name") != NULL || NuStrIStr(params[index], "teleport") != NULL) {
                    ++index;
                    if (index < param_count) {
                        if (use_indexed_name != 0 && GTL_OWNER(packet)->locator_name_index != -1) {
                            sprintf(locator_name, "%s_%d", params[index], GTL_OWNER(packet)->locator_name_index);
                        } else if (use_personal_name != 0 && GTL_OWNER(packet)->character_data != NULL) {
                            sprintf(locator_name, "%s_%s", params[index], GTL_OWNER(packet)->character_data->name);
                        } else if (random_locator_count != 0) {
                            sprintf(locator_name, "%s_%d", params[index], NuRand(NULL) % random_locator_count);
                        } else {
                            sprintf(locator_name, params[index]);
                        }

                        processor->action_data_3 = (AILOCATOR_s *)AIPathFindLocator(sys, locator_name);
                    }
                    if (NuStrIStr(params[index - 1], "teleport") != NULL) {
                        locator = (AILOCATOR_s *)processor->action_data_3;
                        if (locator != NULL) {
                            GTL_OWNER(packet)->position = locator->position;
                        }
                        return 1;
                    }
                    continue;
                }

                if (NuStrIStr(params[index], "personal") != NULL) {
                    use_personal_name = 1;
                    continue;
                }
                if (NuStrIStr(params[index], "indexed") != NULL) {
                    use_indexed_name = 1;
                    continue;
                }

                value = NuStrIStr(params[index], "random");
                if (value != NULL) {
                    value += NuStrLen("random") + 1;
                    random_locator_count = AIParamToFloatEx(packet, processor, value);
                    continue;
                }
                value = NuStrIStr(params[index], "waittime");
                if (value != NULL) {
                    value += NuStrLen("waittime") + 1;
                    GTO_TIMER(processor) = AIParamToFloatEx(packet, processor, value);
                    continue;
                }
                value = NuStrIStr(params[index], "mintime");
                if (value != NULL) {
                    value += NuStrLen("mintime") + 1;
                    minimum_time = AIParamToFloatEx(packet, processor, value);
                    continue;
                }
                value = NuStrIStr(params[index], "maxtime");
                if (value != NULL) {
                    value += NuStrLen("maxtime") + 1;
                    maximum_time = AIParamToFloatEx(packet, processor, value);
                    continue;
                }
                value = NuStrIStr(params[index], "goalrange");
                if (value != NULL) {
                    value += NuStrLen("goalrange") + 1;
                    packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, value);
                    continue;
                }

                if (NuStrICmp(params[index], "on_ground") == 0) {
                    processor->action_data_1 |= 1;
                } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
                    processor->action_data_1 |= 2;
                } else if (NuStrICmp(params[index], "face_opponent") == 0) {
                    processor->action_data_1 |= 4;
                } else if (NuStrICmp(params[index], "ignore_path") == 0) {
                    processor->action_data_1 |= 20;
                } else if (NuStrICmp(params[index], "must_reach_destination") == 0) {
                    processor->action_data_1 |= 0x10;
                } else {
                    packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[index]);
                }
            }
        }

        if (GTO_TIMER(processor) == 0.0f) {
            if (maximum_time > minimum_time) {
                GTO_TIMER(processor) = NuRandFloat() * (maximum_time - minimum_time) + minimum_time;
            } else {
                GTO_TIMER(processor) = 0.01f;
            }
        }

        locator = (AILOCATOR_s *)processor->action_data_3;
        if (locator == NULL) {
            return 1;
        }

        if ((processor->action_data_1 & 8) != 0) {
            AIMoveInstruction(packet, &locator->position, 0.0f, (AIPATHINFO *)&locator->path_info, 7,
                              packet->movement_instruction_parameter);
        } else {
            AIMoveInstruction(packet, &locator->position, 0.0f, (AIPATHINFO *)&locator->path_info, 1,
                              packet->movement_instruction_parameter);
        }

        processor->action_pos.x = 0.0f;
        processor->action_pos.y = 0.0f;
        processor->action_pos.z = 1.0f;
        NuVecRotateY(&processor->action_pos, &processor->action_pos, locator->rotation);
        NuVecAdd(&processor->action_pos, &processor->action_pos, &locator->position);
    } else {
        locator = (AILOCATOR_s *)processor->action_data_3;
        if (locator == NULL) {
            return 1;
        }

        if ((processor->action_data_1 & 8) != 0) {
            AIMoveInstruction(packet, &locator->position, 0.0f, (AIPATHINFO *)&locator->path_info, 7,
                              packet->movement_instruction_parameter);
        } else {
            AIMoveInstruction(packet, &locator->position, 0.0f, (AIPATHINFO *)&locator->path_info, 1,
                              packet->movement_instruction_parameter);
        }

        if ((processor->action_data_1 & 4) != 0 && packet->opponent != NULL) {
            packet->movement_look_target = &GTL_OPPONENT(packet)->position;
        }
        if ((processor->action_data_1 & 1) == 0 || GTL_OWNER(packet)->grounded != 0) {
            distance_squared = (processor->action_data_1 & 2) != 0
                                   ? NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &locator->position, &distance_vector)
                                   : NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &locator->position, &distance_vector);
            reach_distance = packet->movement_instruction_parameter + ai_moveradius;
            reach_distance = elapsed * GTL_OWNER(packet)->horizontal_velocity_magnitude + reach_distance;
            if (distance_squared < reach_distance * reach_distance) {
                if ((processor->action_data_1 & 4) == 0 || packet->opponent == NULL) {
                    packet->movement_look_target = &processor->action_pos;
                }
                if (GTO_TIMER(processor) > 0.0f) {
                    GTO_TIMER(processor) -= elapsed;
                    if (GTO_TIMER(processor) < 0.0f) {
                        GTO_TIMER(processor) = 0.0f;
                    }
                } else {
                    return 1;
                }
            } else if ((*(u32 *)((u8 *)packet + 0x1f0) & 0x400000) != 0 && (processor->action_data_1 & 0x10) != 0 &&
                       AIBigJumpToDestinationFn != NULL &&
                       AIBigJumpToDestinationFn((APIOBJECT_s *)GTL_OWNER(packet), &locator->position) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

i32 Action_MoveAwayFromNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                            f32 elapsed) {
    nuvec_s difference;
    if (packet == NULL || packet->owner == NULL || packet->path_info.path == NULL || packet->path_info.connection == NULL) {
        return 1;
    }
    if (first_time != 0) {
        if (param_count == 0) {
            return 0;
        }
        for (i32 index = 1; index < param_count; ++index) {
            if (AIActionParseSpeedFn == NULL || AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) == 0) {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[index]);
            }
        }
        GTNPATHNODE_s *node = (GTNPATHNODE_s *)AIPathFindNode(sys, (struct AIPATH_s *)packet->path_info.path, params[0]);
        processor->action_data_3 = node;
        if (node == NULL || node->connection_count == 0) {
            return 1;
        }
        i32 node_index = node - ((GTNPATH_s *)packet->path_info.path)->nodes;
        AISysCharacterSetPath((AIPACKET_s *)packet, (AIPATH_s *)packet->path_info.path);
        GTN_PATHINFO(processor)->connection = node->connections[0];
        if (GTN_PATHINFO(processor)->connection->node_indices[0] == node_index) {
            GTN_PATHINFO(processor)->dist = 0.0f;
        } else {
            GTN_PATHINFO(processor)->dist = 1.0f;
        }
        GTN_PATHINFO(processor)->flags |= 1;
        GTN_PATHINFO(processor)->width = 0.0f;
        GTN_PATHINFO(processor)->direction = 0;
        AIMoveInstructionInline(packet, &node->position, 0.0f, (AIPATHINFO *)GTN_PATHINFO(processor), 2,
                                packet->movement_instruction_parameter);
        return 0;
    }
    GTNPATHNODE_s *node = (GTNPATHNODE_s *)processor->action_data_3;
    if (node != NULL) {
        f32 distance = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &node->position, &difference);
        if (!(distance < node->radius_squared)) {
            AIMoveInstructionInline(packet, &node->position, 0.0f, (AIPATHINFO *)GTN_PATHINFO(processor), 2,
                                    packet->movement_instruction_parameter);
            return 0;
        }
    }
    return 1;
}

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

void FUN_009fe1e0(BugPitScriptOwner *self, char *owner);

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

extern void (*ScriptProcessFirstTimeActionFn)(AISYS_s *, AIPACKET_s *, AISCRIPTPROCESS_s *);

void AIScriptRelinkGlobal(AISCRIPT **ref);

i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

void AIScriptProcess(AISYS_s *system_, GameObject_s *object, AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor, f32 elapsed);

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

struct BugPitScriptEntry {
    u8 pad0[4];
    void *fn;
};

struct BugPitScriptLink {
    u8 pad0[0x10];
    BugPitScriptEntry *entry;
};

static __forceinline NULISTLNK *BugPitSkipToElse(BugPitScriptOwner *self, NULISTLNK *node) {
    if ((self->flagsb5 & 3) != 0) {
        do {
            void *fn = ((BugPitScriptLink *)node)->entry->fn;
            if (fn == (void *)Action_Else || fn == (void *)Action_ElseIf || fn == (void *)Action_OrIf || fn == (void *)Action_AndIf ||
                fn == (void *)Action_EndIf) {
                return node;
            }
            node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), node);
        } while (node != 0);
    }
    return node;
}

static i32 FUN_006b9670(BugPitScriptOwner *self) {
    NULISTLNK *node;
    if (self != 0) {
        if (self->cur != 0) {
            node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), self->cur);
        } else {
            node = NuListGetHead((NULISTHDR *)(self->list_owner + 0x10));
        }
        if (node != 0) {
            node = BugPitSkipToElse(self, node);
            if (node != 0) {
                self->flags50 |= 1;
                self->cur = node;
                return 1;
            }
        }
        self->cur = 0;
        return 1;
    }
    return 0;
}

void AIScriptRelinkGlobal(AISCRIPT **ref);

struct AIACTIONDEF {
    char pad0[4];
    i32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, char **, i32, i32, f32); // 0x04
};

struct AIACTION {
    NULISTLNK link;          // 0x00
    char **params;           // 0x08
    i32 param_count;         // 0x0c
    AIACTIONDEF *definition; // 0x10
};

static inline void BugPitVecClear(NUVEC *v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

static NULISTLNK *NuListGetHead(NULISTHDR *list) {
    return list->head;
}

void AIScriptProcess(AISYS_s *system_, GameObject_s *object, AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor, f32 elapsed) {
    i32 index;
    AIREFSCRIPT *reference;
    AIREFSCRIPT **reference_p;
    AICREATURE_s *creature;
    AIACTION *action;
    i32 first_time;
    f32 old_interrupt_timer;
    AICONDITION *transition;

    if (processor == NULL || processor->script == NULL) {
        return;
    }
    if (*(u16 *)((u8 *)processor->script + 0xc) == 1) {
        AIScriptRelinkGlobal(&processor->script);
        FUN_006b9720((BugPitScriptOwner *)processor, (char *)NuListGetHead(&processor->script->states));
    }
    processor->script_timer += elapsed;
    for (index = 0; index < processor->active_ref_count; index++) {
        reference = processor->active_refs[index];
        if (NuListGetHead(&reference->conditions) != NULL &&
            FUN_006b3ba0(1, (AISYS_s *)system_, &reference->conditions, (AIPACKET_s *)packet_, processor) == NULL) {
            processor->active_ref_count = index;
            if (index != 0) {
                AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_, (AISCRIPTPROCESS_s *)processor, NULL, NULL, NULL, 0,
                                      (AISCRIPT_s *)processor->active_refs[index - 1]->script, (AISTATE_s *)reference->return_state);
            } else {
                creature = packet_->creature_index == 0xff ? NULL : &system_->creatures[packet_->creature_index];
                AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_, (AISCRIPTPROCESS_s *)processor, (AICREATURE_s *)creature,
                                      NULL, NULL, 0, (AISCRIPT_s *)processor->base_script, (AISTATE_s *)reference->return_state);
            }
            break;
        }
    }
    if (processor->active_ref_count != 0 && processor->next_state == NULL && processor->script->base_state == processor->state) {
        index = processor->active_ref_count - 1;
        reference = processor->active_refs[index];
        processor->active_ref_count = index;
        if (index != 0) {
            AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_, (AISCRIPTPROCESS_s *)processor, NULL, NULL, NULL, 0,
                                  (AISCRIPT_s *)processor->active_refs[index - 1]->script, (AISTATE_s *)reference->return_state);
        } else {
            creature = packet_->creature_index == 0xff ? NULL : &system_->creatures[packet_->creature_index];
            AIScriptProcessorInit((AISYS_s *)system_, (AIPACKET_s *)packet_, (AISCRIPTPROCESS_s *)processor, (AICREATURE_s *)creature, NULL,
                                  NULL, 0, (AISCRIPT_s *)processor->base_script, (AISTATE_s *)reference->return_state);
        }
    }
    if (processor->next_state != NULL) {
        FUN_006b9720((BugPitScriptOwner *)processor, (char *)processor->next_state);
        processor->next_state = NULL;
    } else if (processor->state == NULL) {
        FUN_006b9720((BugPitScriptOwner *)processor, (char *)NuListGetHead(&processor->script->states));
    }
    if (processor->state != NULL) {
        while (processor->action_node != NULL) {
            action = (AIACTION *)processor->action_node;
            if (action->definition != NULL && action->definition->eval_fn != NULL) {
                first_time = 0;
                if (processor->is_first_time_action) {
                    processor->action_data_1 = 0;
                    processor->action_data_2 = 0;
                    processor->action_data_3 = NULL;
                    processor->action_data_6 = 0;
                    processor->action_data_4 = 0.0f;
                    processor->action_data_5 = 0.0f;
                    processor->action_data_7 = 0;
                    processor->action_timer = 0.0f;
                    BugPitVecClear(&processor->action_pos);
                    memset(&processor->path_info, 0, sizeof(processor->path_info));
                    if (packet_ != NULL) {
                        *((u8 *)packet_ + 0x13f) = 0;
                        packet_->goal_path_node = NULL;
                        packet_->movement_instruction_parameter = 0.0f;
                        packet_->movement_look_target = NULL;
                        if (ScriptProcessFirstTimeActionFn != NULL) {
                            ScriptProcessFirstTimeActionFn((AISYS_s *)system_, (AIPACKET_s *)packet_, processor);
                        }
                    }
                    processor->is_first_time_action = 0;
                    first_time = 1;
                }
                if (action->definition->eval_fn((AISYS_s *)system_, processor, (AIPACKET_s *)packet_, action->params, action->param_count,
                                                first_time, elapsed) == 0) {
                    break;
                }
            } else {
                processor->is_first_time_action = 0;
            }
            if (processor->is_first_time_action) {
                continue;
            }
            if (FUN_006b9670((BugPitScriptOwner *)processor) == 0) {
                break;
            }
        }
    }
    if (FUN_009fe400(processor, (AISYS_s *)system_, (AIPACKET_s *)packet_) != 0) {
        return;
    }
    old_interrupt_timer = processor->interrupt_timer;
    if (processor->interrupt_timer > 0.0f) {
        processor->interrupt_timer -= elapsed;
    }
    if (old_interrupt_timer > 0.0f && processor->interrupt_timer <= 0.0f && processor->interrupt_state != NULL) {
        FUN_006b9720((BugPitScriptOwner *)processor, (char *)processor->interrupt_state);
        processor->interrupt_priority = 0;
        processor->interrupt_state = NULL;
        return;
    }
    if (processor->state != NULL) {
        transition = FUN_006b3ba0(0, (AISYS_s *)system_, &processor->state->conditions, (AIPACKET_s *)packet_, processor);
        if (transition != NULL) {
            processor->unknown_flag_4 = transition->flags >> 1;
            FUN_006b9720((BugPitScriptOwner *)processor, (char *)transition->next_state);
        }
    }
}
