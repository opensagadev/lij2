// from saga-pc gamelib/net/Transporter.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <string.h>
struct EdType;
struct FRAME_PAD;
class NOSFilter;
class NetHost;
struct nucamera_s;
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

struct ThingProcessData;
struct ThingRenderData;
struct ThingResetData;

struct ThingProcessData {
    u8 pad00[0x10];
};

struct EdClass;

class EdObjectNotifier {
  public:
    EdObjectNotifier();
    virtual void NotifyCreateObject(void *, struct EdClass *, void *, i32, i32, i32);

    virtual void NotifyDestroyObject(void *, struct EdClass *, i32, i32);

    virtual void NotifyDefunctObject(void *, struct EdClass *, i32);

    virtual void NotifyReviveObject(void *, struct EdClass *, i32);
};

typedef struct memorymanager_s { // size 0x248
    u32 buffer_start;            // 0x000
    u32 buffer_end;              // 0x004
    u32 *start_anchor;           // 0x008
    u32 *end_anchor;             // 0x00c
    u32 last_end;                // 0x010
    u32 allocated_bytes;         // 0x014
    u32 size;                    // 0x018
    void *free_lists[139];       // 0x01c
    memorymanager_s();
    void *AllocPool(u32 size, i32 clear);
    void FreePool(void *memory, u32 size);
    void *AllocLinear(u32 bytes, u32 alignment, i32 clear);
    void Init(VARIPTR *buffer, VARIPTR *end, u32 bytes);

    void ClearFreeLists() {
        memset(free_lists, 0, sizeof(free_lists));
    }
} MEMORYMANAGER;

struct eduiitem_s;
struct eduimenu_s;
extern "C" MEMORYMANAGER theMemoryManager;
struct ThingLevelData;
struct ThingRemoveData;

class BaseThing {
  public:
    BaseThing();
    virtual ~BaseThing();
    virtual char const *GetName() = 0;

    virtual i32 RemoveDependancies(ThingRemoveData *) {
        return 1;
    }

    virtual void EnterLevel(ThingLevelData *) {
    }

    virtual void ExitLevel(ThingLevelData *) {
    }

    virtual void Reset(ThingResetData *) {
    }

    virtual void Process(struct ThingProcessData *) {
    }

    virtual void ProcessEvenWhenPaused(struct ThingProcessData *);

    virtual void ProcessOnlyWhenPaused(struct ThingProcessData *) {
    }

    virtual void Render(ThingRenderData *) {
    }

    virtual void Display(ThingRenderData *);

    virtual void Effects(ThingRenderData *) {
    }

    /* A set flag bit switches the action off. */
    i32 IsActionEnabled(i32 action) {
        return (flags & (1 << action)) == 0;
    }

    i32 IsProfiling() {
        return profiling;
    }

    u32 id;
    u32 flags;
    i32 profiling;
};

struct EdInputContext;
struct FtpFile;
struct NETMESSAGE;
struct NetAddress;
struct NetworkObject;
struct VuVec;
struct EdMember;
class EdControl;
class EdRef;
class EdStream;
struct MemoryBuffer;
struct EdDefunctListEntry;

class EdClassInterface { // size 0x8
  public:
    EdClassInterface() : object_class(NULL) {
    }

    virtual ~EdClassInterface() {
    }

    virtual void ClearLevel(i32) {
    }

    virtual void Flush() = 0;
    virtual i32 GetNumObjects() = 0;
    virtual void *GetNextObject(void *object) = 0;
    virtual void *GetNextObject(void *object, i32 (*filter)(void *));
    virtual void *CreateObject(void *data, i32 guid, i32 flags) = 0;
    virtual void DestroyObject(void *object, i32 flags) = 0;

    virtual void DefunctObject(void *) {
    }

    virtual void ReviveObject(void *) {
    }

    virtual void SetObjectGuid(void *, i32) {
    }

    virtual i32 GetObjectGuid(void *) {
        return 0;
    }

    virtual i32 GetConstructorData(void *, void *, i32) {
        return 0;
    }

    virtual void Construct(void *, void *) {
    }

    virtual void Process(void *, EdInputContext &) {
    }

    virtual void Render(void *, i32) {
    }

    virtual void EnterEditor() {
    }

    virtual void ExitEditor() {
    }

    virtual void EnterLevel() {
    }

    virtual void ExitLevel() {
    }

    virtual void UpdateLists(MemoryBuffer *, MemoryBuffer *) {
    }

    virtual void PreLoadInitialisation(MemoryBuffer *, MemoryBuffer *) {
    }

    virtual void PostLoadInitialisation(MemoryBuffer *, MemoryBuffer *) {
    }

    virtual void PreSaveInitialisation() {
    }

    virtual void PostSaveInitialisation() {
    }

    virtual void SerialiseObject(EdStream &, void *) {
    }

    virtual f32 DistanceToObject(VuVec &start, VuVec &end, void *object, EdRef **reference);
    virtual f32 DistanceToObject(VuVec &position, void *object, EdRef **reference);

    virtual void AddMenuItems(struct eduimenu_s *) {
    }

    virtual void Import() {
    }

    EdClass *object_class; // 0x4
};

template <class T> class CSListLink {
  public:
    /* Retail's standalone copies of this constructor (0x6c1260, 0x6c6400, ...)
     * test this against NULL before clearing the links. */
    CSListLink() {
        CSListLink *link = this;
        if (link != NULL) {
            link->next = NULL;
            link->previous = NULL;
        }
    }

    T *Next() {
        return next;
    }

    T *Next() const {
        return next;
    }

    T *Previous() {
        return previous;
    }

    T *next;
    T *previous;
};

template <class T> class CSList {
  public:
    CSList() : first(NULL), last(NULL), count(0) {
    }

    T *First() {
        return first;
    }

    T *First() const {
        return first;
    }

    T *Last() {
        return last;
    }

    /* Forgets the entries without unlinking them. */
    void Clear() {
        last = NULL;
        first = NULL;
        count = 0;
    }

    /* A NULL position puts the entry at the head. */
    void InsertBefore(T *entry, T *position) {
        if (position != NULL) {
            entry->next = position;
            entry->previous = position->previous;
            if (position->previous != NULL) {
                position->previous->next = entry;
            } else {
                first = entry;
            }
            position->previous = entry;
            count++;
        } else {
            entry->next = first;
            entry->previous = NULL;
            if (first != NULL) {
                first->previous = entry;
            }
            if (last == NULL) {
                last = entry;
            }
            count++;
            first = entry;
        }
    }

    /* A NULL position appends the entry. */
    void InsertAfter(T *entry, T *position) {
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

    void Remove(T *entry) {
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

    i32 Count() {
        return count;
    }

    T *first;
    T *last;
    i32 count;
};

struct MemoryBuffer { // size 0x10

    MemoryBuffer() {
        position = NULL;
        end = NULL;
    }

    MemoryBuffer(VARIPTR *begin, VARIPTR *finish) {
        position = begin;
        end = finish;
        used = 0;
        remaining = finish->addr - begin->addr;
    }

    VARIPTR *position; // 0x0
    VARIPTR *end;      // 0x4
    u32 used;          // 0x8
    u32 remaining;     // 0xc

    VARIPTR *GetPosition() {
        return position;
    }

    VARIPTR *GetEnd() {
        return end;
    }

    u32 GetRemaining() {
        return remaining;
    }

    void Set(VARIPTR *begin, VARIPTR *finish) {
        position = begin;
        end = finish;
        used = 0;
        remaining = end->addr - position->addr;
    }

    void *Allocate(u32 size, u32 alignment = 16, i32 clear = 1) {
        void *allocation = NULL;
        if (size < end->addr - position->addr) {
            position->addr = (position->addr + alignment - 1) & ~(alignment - 1);
            allocation = position->void_ptr;
            position->addr += size;
            if (clear) {
                memset(allocation, 0, size);
            }
            used += size;
            remaining -= size;
        }
        return allocation;
    }
};

template <class T> T *CreateObject(MemoryBuffer *buffer) {
    T *object = NULL;
    void *memory = buffer->Allocate(sizeof(T));
    if (memory != NULL) {
        object = new (memory) T();
    }
    return object;
}

class EdStream { // size 0x20
  public:
    EdStream();

    EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary);

    virtual ~EdStream() {
    }

    virtual i32 Eat(i32, i32) = 0;
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
    /* MSVC lays overloaded virtuals out in reverse declaration order, so
     * SerialiseString(char *, i32) lands in slot 5 (+0x14). */
    virtual i32 SerialiseString(char *text, i32 count) = 0;
    virtual i32 SerialiseString(char **text) = 0;
    virtual i32 SerialiseString(char **text, i32 count) = 0;
    virtual char const *BeginBlock(char const *name) = 0;
    virtual void EndBlock() = 0;

    /* One value; inlined at every call. */
    template <class T> i32 Serialise(T &value) {
        return SerialiseBuffer(&value, sizeof(T), 1);
    }

    EdStream(MemoryBuffer *buffer);

    i32 GetMode() {
        return mode;
    }

    i32 GetVersion() {
        return version;
    }

    i32 HasFlags(i32 mask);
    void SetMemoryBuffer(MemoryBuffer *buffer);

    i32 version;                    // 0x04
    i32 mode;                       // 0x08
    i32 swap_endianness;            // 0x0c
    i32 led_file;                   // 0x10
    MemoryBuffer *memory_buffer;    // 0x14
    MemoryBuffer *secondary_buffer; // 0x18
    i32 flags;                      // 0x1c
};

struct EdRefList : public CSList<EdRef> {};

class EdRef : public CSListLink<EdRef> { // size 0x28
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void *operator new(size_t, void *memory) {
        return memory;
    }

    EdRef(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *member_control, i32 group);

    EdRef();

    virtual void *GetMemberObject(void *object) const;
    virtual void GetMemberData(void *object, i32 requested_type, void *data, i32 data_size) const;
    virtual void SetMemberData(void *object, i32 requested_type, void *data, i32 data_size, i16 *) const;

    i32 type_id;           // 0x0c
    char *name;            // 0x10
    i32 member_offset;     // 0x14
    i32 size;              // 0x18
    i32 attributes;        // 0x1c
    EdControl *control;    // 0x20
    i32 replication_group; // 0x24

    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    void CheckType(i32 requested_type) const;
    i32 GetTypeSize(i32 requested_type, i32 data_size) const;
    void Serialise(EdStream &stream, i32 *class_mapping);
};

struct EdMember {
    // size 0x8
    void *object;
    EdRef *reference; // 0x4
};

inline EdRef::EdRef() {
}

struct EdInputContext {
    u8 pad00[0x118];
    f32 values[40]; // 0x118
    EdInputContext();
    void Set(i32 input, f32 value, f32 repeat_delay);
    void Clear(i32 input);
    void Update(struct nucamera_s *camera, struct FRAME_PAD *new_pad, f32 elapsed, bool menu_active);
    u8 pad1b8[0xa8];
};

struct EdClass {                                                                // size 0x18
    char *name;                                                                 // 0x00
    i32 flags;                                                                  // 0x04
    EdRefList members;                                                          // 0x08
    EdClassInterface *object_interface; /* "interface" is an objbase.h macro */ // 0x14

    i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SerialiseObjectHeader(EdStream &stream, void *object);
    void CopyObject(void *destination, void *source);
    void AddType(EdRef *member);
    EdRef *FindTypeRef(char *member_name, i32 recursive);
    EdRef *FindTypeRef(i32 attributes, i32 recursive);
    void *FindObject(char *object_name);
    i32 GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count, i32 capacity);
    void Serialise(EdStream &stream, i32 *class_mapping);
    void SerialiseObject(EdStream &stream, void *object);
    void SerialiseObject(EdStream &stream, void *object, EdClass *schema, struct EdRegistry *registry);

    i32 HasFlags(i32 mask) {
        return (flags & mask) != 0;
    }
};

struct EdDefunctList : public CSList<EdDefunctListEntry> { // size 0xc
    void ReviveAll(i32 flags);
};

struct EdDefunctListEntry : public CSListLink<EdDefunctListEntry> { // size 0x10
    EdDefunctListEntry();
    EdClass *object_class; // 0x8
    void *object;          // 0xc
};

struct nuvec_s;

struct EdRegistry { // size 0x44
    EdRegistry();

    struct NameMapping {
        char *source;
        char *destination;
    };

    i32 initialised;               // 0x00
    EdType *types;                 // 0x04
    EdClass *classes;              // 0x08
    NameMapping *mappings;         // 0x0c
    EdObjectNotifier **notifiers;  // 0x10
    i32 (*create_object_guid)();   // 0x14
    i32 type_capacity;             // 0x18
    i32 type_count;                // 0x1c
    i32 class_capacity;            // 0x20
    i32 class_count;               // 0x24
    i32 mapping_capacity;          // 0x28
    i32 object_count;              // 0x2c
    i32 notifier_capacity;         // 0x30
    i32 notifier_count;            // 0x34
    EdDefunctList defunct_objects; // 0x38

    void Initialise(VARIPTR &buffer, VARIPTR &, i32 max_classes, i32 max_types, i32 max_mappings, i32 max_notifiers);
    void Flush();
    i32 RegisterType(char *name, i32 size, void (*serialise)(EdStream &, void *, i32));
    void RegisterBaseTypes();
#pragma push_macro("RegisterClass")
    EdClass *RegisterClass(char *name, EdClassInterface *object_interface, i32 flags);
#pragma pop_macro("RegisterClass")
    i32 AddMapping(char *source, char *destination);
    char *MapName(char *name);
    i32 GetTypeId(char *name);
    EdType *GetType(char *name);
    EdType *GetType(i32 index);
    i32 GetClassId(char *name);
    i32 GetClassId(EdClass *object_class);
    EdClass *GetClass(char *name);
    EdClass *GetClass(i32 index);

    i32 GetClassCount();

    void ClassIFaceProcess(i32 class_id, void *object, EdInputContext &context);
    void ClassIFaceProcess(EdClass *object_class, void *object, EdInputContext &context);
    void ClassIFaceRender(i32 class_id, void *object, i32 flags);
    void ClassIFaceRender(EdClass *object_class, void *object, i32 flags);
    void AddObjectNotifier(EdObjectNotifier *notifier);
    void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags);
    void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags);
    void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags);
    void NotifyReviveObject(void *object, EdClass *object_class, i32 flags);
    void *CreateObject(EdClassInterface *object_interface, void *source, i32 index, i32 guid, i32 flags);
    void *CreateObject(EdClassInterface *object_interface, void *source, i32 flags);
    void DestroyObject(EdClassInterface *object_interface, void *object, i32 index, i32 flags);
    void DefunctObject(EdClassInterface *object_interface, void *object, i32 index, i32 flags);
    void GetStreamClassMapping(EdStream &stream, i32 *mapping, i32 &count, i32 capacity);
    void Serialise(EdStream &stream);
    void SerialiseObjects(EdStream &stream, EdRegistry *source_registry);
};

typedef struct eduiitem_s eduiitem_s;
typedef struct eduimenu_s eduimenu_s;

struct eduiitem_s {
    // size 0x48
    struct eduiitem_s *next;
    struct eduiitem_s *previous; // 0x4
    u8 pad08[0x4];

    union { // size 0x4
        u32 data;
        void *data_ptr;
        u8 unknown_0c[4];
    }; // 0x0c

    u8 pad10;

    union { // size 0x1
        u8 flags;

        struct {                  // size 0x1
            u8 highlighted : 1;   // 0x11:0
            u8 disabled : 1;      // 0x11:1
            u8 unknown_flags : 6; // 0x11:2
        };
    }; // 0x11

    u8 pad12[0xa];
    i32 x;      // 0x1c
    i32 y;      // 0x20
    char *text; // 0x24
    u8 pad28[0x20];
};

struct eduimenu_s {
    // size 0x44
    struct eduiitem_s *first;
    struct eduiitem_s *last; // 0x4
    u8 pad08[0xc];
    i32 x; // 0x14
    i32 y; // 0x18
    u8 pad1c[0x1c];

    union { // size 0x4

        struct {                    // size 0x4
            u32 flags : 3;          // 0x38:0
            u32 unknown_flags : 29; // 0x38:3
        };

        struct {                // size 0x4
            u32 : 1;            // 0x38:0
            i32 horizontal : 1; // 0x38:1
            i32 pinned : 1;     // 0x38:2
            u32 : 29;           // 0x38:3
        };
    }; // 0x38

    u8 pad3c[0x8];
};

void NetMessagePoolError(void);
extern "C" void EdFileSwapEndianess16(void *);
extern "C" void EdFileSwapEndianess32(void *);
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

template <u32 SIZE> class NetLogFile { // size 0x2114
  public:
    NetLogFile();

    ~NetLogFile() {
        Flush();
    }

    i32 Flush();

    i32 state;          // 0x0000
    char name[0x100];   // 0x0004
    i32 mode;           // 0x0104
    u32 unknown_108[2]; // 0x0108
    i32 count;          // 0x0110
    u8 buffer[SIZE];    // 0x0114
};

struct NetStatCounters { // size 0x10
    u32 values[4];       // 0x0

    NetStatCounters() {
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
    }

    void Clear();
    NetStatCounters &KeepMax(const NetStatCounters &other);
    NetStatCounters &operator+=(const NetStatCounters &other);
    NetStatCounters &operator-=(const NetStatCounters &other);
};

class NetSmallStats {
  public:
    enum eInfo { INFO_BYTES, INFO_PACKETS };

    NetSmallStats(const char *name);
    virtual void Update();
    virtual void Draw(f32 x, f32 y, f32 width, f32 height, eInfo info);

    const char *name;
    NetStatCounters totals;
};

class NetStats : public NetSmallStats { // size 0x220
  public:
    NetStats(const char *name);
    virtual void Update();
    virtual void Draw(f32 x, f32 y, f32 width, f32 height, eInfo info);

    i32 history_index;           // 0x018
    u32 last_time;               // 0x01c
    NetStatCounters peak;        // 0x020
    NetStatCounters previous;    // 0x030
    NetStatCounters history[30]; // 0x040
};

struct NetAddress {
    NetAddress();
    u32 address; // 0x0
};

struct ReplicatorData {
    template <class T> T *Allocate(u32 alignment);
    u8 *start; // 0x0
    u8 *end;   // 0x4
    u8 pad08[0x8];
};

class V2Peer;
class NetHost;

enum eHostVisibility { HOST_VISIBILITY_PUBLIC, HOST_VISIBILITY_PRIVATE };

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

class NetListenerInterface {
  public:
    virtual ~NetListenerInterface() {
    }

    NetListenerInterface() {
    }

    // NOLINTNEXTLINE(performance-unnecessary-value-param): the original copies the message, its mangled name says so
    virtual void Receive(NETMESSAGE message, u8 channel, const V2Peer &peer) {
    }

    virtual i32 PeerRequest(const V2Peer &peer) {
        return 1;
    }

    virtual void PeerJoined(const V2Peer &peer) {
    }

    virtual void PeerLeft(const V2Peer &peer, i32 reason) {
    }

    virtual void PeerDead(const V2Peer &peer) {
    }

    virtual void FtpUpload(FtpFile *file) {
    }

    virtual void FtpDownload(FtpFile *file) {
    }

    virtual void FtpComplete(FtpFile *file, i32 result) {
    }

    virtual i32 NosAcquire(NetworkObject *object, const V2Peer &peer) {
        return 1;
    }

    virtual void NosAdopted(NetworkObject *object, const V2Peer &peer) {
    }
};

class NetTransportEntry : public CSListLink<NetTransportEntry> { // size 0x250
  public:
    NetTransportEntry(NetListenerInterface *client, u8 channel, const char *name);
    static void *operator new(u32 size);
    static void operator delete(void *memory);
    NetTransportEntry &operator=(const NetTransportEntry &other);
    i32 operator==(const NetTransportEntry &other);

    NetListenerInterface *client; // 0x008
    u8 channel;                   // 0x00c
    char name[0x21];              // 0x00d
    NetStats stats;               // 0x030

    NetStats *GetStats();
};

class NetTransportList : public CSList<NetTransportEntry> {
  public:
    NetTransportList();

    NetTransportEntry *Find(const NetTransportEntry &key);
};

class NetTransporterInterface {
  public:
    NetTransporterInterface();

    virtual void Send(NETMESSAGE message, u8 channel, V2Peer *peer) = 0;
    virtual void SendEx(NETMESSAGE message, u8 channel, V2Peer *peer, i32 arg0, i32 arg1) = 0;
    virtual void Broadcast(NETMESSAGE message, u8 channel) = 0;
    virtual void BroadcastEx(NETMESSAGE message, u8 channel) = 0;
    virtual void AddListener(NetListenerInterface *client, u8 channel, const char *name) = 0;
    virtual void RemoveListener(NetListenerInterface *client, u8 channel) = 0;
    virtual ~NetTransporterInterface();
};

class NetTransporter : public NetTransporterInterface { // size 0x10
  public:
    NetTransporter() {
    }

    ~NetTransporter();
    virtual void AddListener(NetListenerInterface *client, u8 channel, const char *name);
    virtual void RemoveListener(NetListenerInterface *client, u8 channel);

    NetTransportList clients; // 0x4
};

class V2SessionManager { // size 0x2c0
  public:
    V2SessionManager(const char *name);

    virtual void Init(char *address);

    virtual void Start();

    virtual void Update();

    virtual void Leave();

    virtual void Close();

    virtual i32 SignIn();

    virtual void RemovePeer(V2Peer *peer, i32 reason);

    virtual void Render();

    virtual bool IsChatRestricted();

    virtual bool IsAgeRestricted();

    virtual void GetLocalAddress(NetAddress *address);

    virtual bool IsSearchingForHosts();

    virtual void Join(NetHost *host);

    virtual void Host(eHostVisibility visibility);

    virtual void SearchForHosts(i32 count, i32 *data);

    virtual void SetHostVisibility(eHostVisibility visibility);

    virtual void SetNumLocalPlayers(i32 count);

    virtual void RemoveRemotePlayer(V2Peer &peer);

    virtual void AcceptInvitation();

    virtual void SendInvitation(char *name);

    virtual void ViewInvitations();

    virtual i32 VerifyStrings(u8 **source, u8 **destination, i32 count, u8 *replacement);

    static void Log(const char *format, ...);

    i32 fun_00611a30();
    V2Peer *fun_00611a50();

    void SetHostGameData(const i32 *data, i32 count);
    void Reset();
    void RemoveAllPeers(i32 reason);

    i32 state;                 // 0x004
    u32 unknown_08[3];         // 0x008
    char name[0x20];           // 0x014
    i32 error;                 // 0x034
    i32 host_visibility;       // 0x038
    i32 num_local_players;     // 0x03c
    i32 slot_mode;             // 0x040
    i32 local_slot;            // 0x044
    i32 player_slots[8];       // 0x048
    f32 timer_68;              // 0x068
    f32 timer_6c;              // 0x06c
    u32 unknown_70;            // 0x070
    f32 timer_74;              // 0x074
    u8 joining;                // 0x078
    u8 unknown_79[3];          // 0x079
    i32 host_lost;             // 0x07c
    u32 unknown_80;            // 0x080
    V2Peer *local_peer;        // 0x084
    CSList<NetHost> host_list; // 0x088
    CSList<V2Peer> peer_list;  // 0x094
    NetStats stats;            // 0x0a0

    static V2SessionManager *GetInstance();

    /* The network message pool ran out of messages. */
    void SetMessagePoolError();

    V2Peer *GetFirstPeer();

    NetStats *GetStats();

    static V2SessionManager *mpSessionManager;
};

class V2Peer : public CSListLink<V2Peer> { // size 0x2a0
  public:
    virtual ~V2Peer();
    virtual void Disconnect();
    virtual void Send(NETMESSAGE message);
    virtual void SendEx(NETMESSAGE message, i32 arg0, i32 arg1);
    virtual void unknown_slot_10();
    virtual i32 GetAvailableMessages();

    u8 local;            // 0x00c
    u8 unknown_0d[3];    // 0x00d
    NetStats stats;      // 0x010
    u32 unknown_230[27]; // 0x230
    i32 time_offset;     // 0x29c

    u8 IsLocalPeer() const;
    i32 ToLocalTime(i32 time) const;

    NetStats *GetStats();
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

template <typename T> struct TSlot {
    typedef T Item;

    u32 storage[sizeof(T) / sizeof(u32)];
    u32 used;

    TSlot() {
        used = 0;
    }

    ~TSlot() {
    }

    bool InUse() const {
        return used > 0;
    }

    T *GetItem() {
        return (T *)storage;
    }

    const T *GetItem() const {
        return (const T *)storage;
    }

    void Close() {
        if (InUse()) {
            GetItem()->~T();
        }
        used = 0;
    }
};

template <typename SLOT, u32 COUNT> struct TSlotArray {
    TSlotArray();

    ~TSlotArray();

    void Clear() {
        for (SLOT *slot = items; slot != items + COUNT; ++slot) {
            if (slot->InUse()) {
                slot->Close();
            }
        }
    }

    SLOT *Begin() {
        return items;
    }

    const SLOT *Begin() const {
        return items;
    }

    SLOT *End() {
        return items + COUNT;
    }

    const SLOT *End() const {
        return items + COUNT;
    }

    SLOT items[COUNT];
};

template <typename SLOT, u32 COUNT> TSlotArray<SLOT, COUNT>::TSlotArray() {
}

template <typename SLOT, u32 COUNT> TSlotArray<SLOT, COUNT>::~TSlotArray() {
    Clear();
}

typedef TSlot<FtpFile> FtpFileSlot;
typedef TSlotArray<FtpFileSlot, 32> FtpFileArray;

class NetFtpManager : public NetListenerInterface { // size 0x1608
  public:
    NetFtpManager();
    ~NetFtpManager();
    virtual void Receive(NETMESSAGE message, u8 channel, const NetAddress &address);
    virtual void PeerLeft(const NetAddress &address, i32 reason);
    void Init();
    i32 Send(const char *name, const void *data, i32 size, const NetAddress &address);
    i32 Get(const char *name, void *buffer, i32 capacity, const NetAddress &address);
    i32 Abort(const char *name, const NetAddress &address, i32 direction, i32 reason);
    void Reset();
    void Term();
    void Update();
    FtpFileSlot::Item *FindTransfer(const char *name, const NetAddress &address, i32 direction);
    const FtpFile *FindTransfer(const char *name, const NetAddress &address, i32 direction) const;
    const FtpFileSlot *GetTransfers() const;
    void SetTransferId(i32 value);

    FtpFileArray files; // 0x0004
    i32 transfer_id;    // 0x1604
};

struct NOSContext {
    NOSContext();

    NOSContext &operator=(const NOSContext &other);
    bool operator==(const NOSContext &other) const;

    u8 bytes[0x10];
};

class NetReplicator : public CSListLink<NetReplicator> { // size 0x18
  public:
    NetReplicator(i32 group, f32 minimum_seconds, f32 maximum_seconds);
    virtual i32 AllowPush(const struct EdClass *object_class, const void *object, ReplicatorData &data, i32 force, i32 check_only) = 0;
    virtual i32 SerialiseObject(EdStream &stream, V2Peer *peer, const struct EdClass *object_class, void *object, ReplicatorData &data,
                                i16 *flags);

    virtual i32 DoPrediction(const struct EdClass *object_class, void *object, ReplicatorData &data, i32 check_only) {
        return 0;
    }

    i32 GetId() const;
    i32 InGroups(i32 groups) const;
    i32 AddGroups(u16 groups);
    i32 RemoveGroups(u16 groups);
    i32 GetDataSize() const;
    void SetDataSize(u16 size);
    i32 GetMessageSize() const;
    void SetMessageSize(u16 size);

    u16 id;                // 0x0c
    u16 replication_group; // 0x0e
    u16 minimum_interval;  // 0x10
    u16 maximum_interval;  // 0x12
    u16 data_size;         // 0x14
    u16 message_size;      // 0x16
    static i32 smNextId;
};

struct NetworkObject {
    i16 flags; // 0x0
    i16 id;    // 0x2
    u8 pad04[0x8];
    void *object;                 // 0xc
    struct EdClass *object_class; // 0x10
    u8 pad14[0x4];
};

class NetworkObjectManager : public NetListenerInterface, public EdObjectNotifier { // size 0xd970
  public:
    struct NetPeerPush { // size 0x14
        void FlushMessages();
#pragma push_macro("GetMessage")
        struct NETMESSAGE *GetMessage(i32 size);
#pragma pop_macro("GetMessage")
        struct NETMESSAGE *GetReliableMessage(i32 size);
        void NextStage();
        void Stop();
        void Sync();
        i32 IsReady() const;
        i32 IsSyncing() const;
        i32 GetStage() const;
        i32 GetNextObject() const;
        void SetNextObject(i32 index);

        V2Peer *peer;                        // 0xd838
        struct NETMESSAGE *message;          // 0xd83c
        struct NETMESSAGE *reliable_message; // 0xd840
        i32 stage;                           // 0xd844
        i32 next_object;                     // 0xd848
    };

    struct PendingObject {     // size 0xc
        i32 requested;         // 0xd034
        u32 request_time;      // 0xd038
        NetworkObject *object; // 0xd03c
    };

    struct ReplicatorList : public CSList<NetReplicator> { // size 0xc

        ReplicatorList();
    };

    struct RegisteredCall { // size 0xc
        i32 type;           // 0xd6b4
        i32 flags;          // 0xd6b8
        void *callback;     // 0xd6bc
    };

    NetworkObjectManager();
    ~NetworkObjectManager();
    virtual void Receive(NETMESSAGE message, u8 channel, const V2Peer &peer);
    virtual void PeerJoined(const V2Peer &peer);
    virtual void PeerLeft(const V2Peer &peer, i32 reason);
    virtual void NotifyCreateObject(void *object, struct EdClass *object_class, void *data, i32 size, i32 guid, i32 flags);
    virtual void NotifyDestroyObject(void *object, struct EdClass *object_class, i32 guid, i32 flags);

    i32 Acquire(i32 id);
    void AddToLocalObjectList(NetworkObject *object);
    void BindFilter(NOSFilter *filter, const struct EdClass *object_class);
    void BindReplicator(NetReplicator *replicator, const struct EdClass *object_class);
    void CalcReplicatorDataSize(NetReplicator *replicator, const struct EdClass *object_class, i32 &data_size, i32 &message_size);
    void ChangeContext(NOSContext &new_context);
    void ConstructObject(NetworkObject *object, NetPeerPush *push);
    void ContinuityBreak(i32 id, f32 time);
    NetworkObject *FindNetworkObject(i32 id);
    NetworkObject *FindNetworkObject(void *object);
    PendingObject *FindPendingObject(NetworkObject *object);
    i32 GetGuid(void *object);
    i32 GetNextGuid();
#pragma push_macro("GetObject")
    void *GetObject(i32 id);
#pragma pop_macro("GetObject")
    i32 GetPeerStatus();
    void FlushObjects(i32 flush_level_editor);
    void ImportObjects();
    void Init();
    void InitClassStats();
    i32 IsLocal(i32 id);
    i32 IsPeerReady(const V2Peer &peer) const;
    i32 IsPeerStarted(const V2Peer &peer) const;
    const V2Peer *Owner(i32 id);
    void ReceiveAcquireMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveAcquiredMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveAdoptedMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveConstructorMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveContinuityBreak(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveObjectCallMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveReleaseMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveReplicaMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveRemoteCallMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveStartMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveStatusMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void ReceiveStopMessage(struct NETMESSAGE &message, const V2Peer &peer);
    void Recover(NetworkObject *object);
    i32 RegisterObject(void *object, struct EdClass *object_class, i32 guid);
    i32 RegisterObjectCall(void (*callback)(void *, struct NETMESSAGE &), i32 flags);
    i32 RegisterRemoteCall(void (*callback)(struct NETMESSAGE &), i32 flags);
    i32 RemoteCall(i32 call_id, NETMESSAGE message, const V2Peer *peer);
    i32 ReleaseObject(void *object, struct EdClass *object_class, i32 guid);
    void RemoveFromLocalObjectList(NetworkObject *object);
    void RemovePendingObject(NetworkObject *object);
    void Reset();
    void SendAcquireMessage(NetworkObject *object);
    void SendAcquiredMessage(i16 id, const V2Peer &peer);
    void SendAdoptedMessage(i16 id);
    i32 ObjectCall(void *instance, i32 call_id, NETMESSAGE message, const V2Peer *peer);
    i32 ObjectOtherCall(void *instance, i32 call_id, NETMESSAGE message);
    i32 ObjectOwnerCall(void *instance, i32 call_id, NETMESSAGE message);
    i32 Push(const NetworkObject *object, NetReplicator *replicator, ReplicatorData &data, NetPeerPush *push);
    i32 PushObject(NetworkObject *object, NetPeerPush *push, i32 force);
    i32 SendPushMessage(struct NETMESSAGE *message, const NetPeerPush *push, i32 flags);
    void Start(const NOSContext &new_context);
    PendingObject *StealPendingObject();
    void Stop();
    void Term();
    void Update();
    void UpdateLocalObjectList();
    NetStats *GetClassStats(i32 class_id);

    void SetPushOwner(i32 value);

    i32 push_owner;                      // 0x0008
    i32 active;                          // 0x000c
    NOSContext context;                  // 0x0010
    const V2Peer *guid_peers[2];         // 0x0020
    i32 guid_group;                      // 0x0028
    i32 next_guid;                       // 0x002c
    NetworkObject objects[2048];         // 0x0030
    i32 local_object_count;              // 0xc030
    NetworkObject *local_objects[1024];  // 0xc034
    PendingObject pending_objects[32];   // 0xd034
    ReplicatorList replicators[64];      // 0xd1b4
    i32 replicator_data_sizes[64];       // 0xd4b4
    NOSFilter *filters[64];              // 0xd5b4
    RegisteredCall registered_calls[32]; // 0xd6b4
    i32 registered_call_count;           // 0xd834
    NetPeerPush peer_push[8];            // 0xd838
    NetPeerPush default_push;            // 0xd8d8
    NetStats *class_stats[32];           // 0xd8ec
    u8 allow_duplicates;                 // 0xd96c
};

class TTNetwork : public NetTransporter, public BaseThing { // size 0x110f4
  public:
    TTNetwork();
    ~TTNetwork();
    virtual void ProcessEvenWhenPaused(struct ThingProcessData *data);
    virtual void Display(ThingRenderData *data);
    void Start();
    void Update();
    void Shutdown();
    virtual void Send(NETMESSAGE message, u8 channel, V2Peer *peer);
    virtual void SendEx(NETMESSAGE message, u8 channel, V2Peer *peer, i32 arg0, i32 arg1);
    virtual void Broadcast(NETMESSAGE message, u8 channel);
    virtual void BroadcastEx(NETMESSAGE message, u8 channel);

    virtual char const *GetName() {
        return "Network";
    }

    i32 PeerRequest(const V2Peer &peer);
    void PeerJoined(const V2Peer &peer);
    void PeerLeft(const V2Peer &peer, i32 reason);
    void PeerDead(const V2Peer &peer);
    void FtpUpload(struct FtpFile *file);
    void FtpDownload(struct FtpFile *file);
    void FtpComplete(struct FtpFile *file, i32 result);
    i32 NosAcquire(struct NetworkObject *object, const V2Peer &peer);
    void NosAdopted(struct NetworkObject *object, const V2Peer &peer);
    void UpdateClientStats();
    void DeliverMessage(struct NETMESSAGE &message, u8 channel, const V2Peer &peer);
    void RecordSent(NETMESSAGE message, u8 channel);
    void RecordReceived(NETMESSAGE message, u8 channel);
    void Resume();
    i32 Suspend();
    struct NetAddress *GetMyAddress();
    struct NetAddress *GetMyHostAddress();
    void SetMyHostAddress(struct NetAddress *address);
    void ClearMyHostAddress();
    i32 GetActiveTransfer() const;

    NetLogFile<0x2000> log;            // 0x00020
    u32 frame_count;                   // 0x02134
    i32 elapsed_frames;                // 0x02138
    i32 connect_attempts;              // 0x0213c
    i32 state;                         // 0x02140
    i32 error_count;                   // 0x02144
    i32 active_transfer;               // 0x02148
    i32 unknown_214c;                  // 0x0214c
    i32 display_page;                  // 0x02150
    f32 display_x;                     // 0x02154
    f32 display_y;                     // 0x02158
    f32 display_width;                 // 0x0215c
    f32 display_height;                // 0x02160
    u32 unknown_2164[2];               // 0x02164
    NetAddress my_address;             // 0x0216c
    NetAddress my_host_address;        // 0x02170
    i32 has_my_host_address;           // 0x02174
    NetFtpManager ftp;                 // 0x02178
    NetworkObjectManager nos;          // 0x03780
    V2SessionManager *session_manager; // 0x110f0
};

void TTNetwork::PeerJoined(const V2Peer &peer) {
    for (NetTransportEntry *entry = clients.First(); entry != NULL; entry = entry->Next()) {
        entry->client->PeerJoined(peer);
    }
}
