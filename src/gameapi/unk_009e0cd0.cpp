// from saga-pc editor/edlevelall.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <new>
class EdObjectNotifier;
struct EdType;
typedef struct numtl_s NUMTL;
union variptr_u;
struct FRAME_PAD;
struct EdClass;
struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct eduiitem_s;
struct eduimenu_s;

typedef struct FRAME_PAD {
    u8 pad00[0x80];

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 pad84[0x20];
} FRAME_PAD;

typedef struct edui_prop_s edui_prop_s;
typedef struct eduiiattr_s eduiiattr_s;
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
    u8 pad28[0x10];
    i32 (*input)(struct eduimenu_s *arg0, struct eduiitem_s *arg1, u32 arg2, u32 arg3); // 0x38
    u8 pad3c[0xc];
};

struct eduiiattr_s {
    u8 pad00[0x4];
    u32 text; // 0x4
    u8 pad08[0x8];
};

struct eduimenu_s {
    // size 0x44
    struct eduiitem_s *first;
    struct eduiitem_s *last;     // 0x4
    struct eduiitem_s *selected; // 0x8
    u8 pad0c[0x8];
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

    u8 pad3c[0x4];
    struct eduimenu_s *parent; // 0x40
};

struct edui_prop_s {
    u8 pad00[0x4c];
    u32 editing : 1;                   // 0x4c
    u32 dragging_label : 1;            // 0x4c
    u32 divider_active : 1;            // 0x4c
    u32 button_held : 1;               // 0x4c
    u32 button_hover : 1;              // 0x4c
    u32 button_latched : 1;            // 0x4c
    u32 button_type : 3;               // 0x4c
    u32 remaining_property_flags : 23; // 0x4c
    u8 pad50[0x14];
    char *property_text; // 0x64
    u8 pad68[0x8];
    void (*selected)(struct eduimenu_s *arg0, struct eduiitem_s *arg1, u32 arg2); // 0x70
    u8 pad74[0xc];
};

extern "C" f32 eduiGetAnalougePadValue(FRAME_PAD *pad);
extern "C" i32 eduiItemPropSetText(edui_prop_s *item, char *text);
extern "C" void eduiGetCursorDelta(f32 *x, f32 *y);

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

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;
extern "C" MEMORYMANAGER theMemoryManager;
struct ClassObject;
struct EdInputContext;
struct VuVec;
struct VuMtx;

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

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

inline memorymanager_s::memorymanager_s() : start_anchor(NULL), end_anchor(NULL), allocated_bytes(0), size(0) {
}

extern "C" void NuSpecialClear(nuhspecial_s *special);

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

typedef struct VuMtx VuMtx;

struct __declspec(align(16)) VuMtx { // size 0x40

    NUMTX matrix; // 0x00
    VuMtx();

    NUMTX *GetMtx();

    VuMtx(const NUMTX *other);

    VuMtx(const NUMTX &other);

    VuMtx &Set(const NUMTX *other);
    VuMtx &operator=(const NUMTX &other);
    void SetTranslation(const VuVec &translation);

    VuVec &GetRow(i32 row);

    VuVec &operator[](i32 row);

    VuMtx operator*(const VuMtx &other) const;
    VuVec GetColumn(i32 column) const;
    void SetScale(const VuVec &scale);
};

inline VuVec::VuVec() {
}

inline void VuVec::SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
    x = new_x;
    y = new_y;
    z = new_z;
    w = new_w;
}

extern "C" i32 NuSPrintf(char *buffer, const char *format, ...);
extern "C" f32 NuAToF(char *text);

struct eduiiattr_s;
struct EdMember;
class EdControl;
class EdRef;
struct ClassObjectListEntry;
class SceneObject;
class Placeable;
class EdStream;
struct MemoryBuffer;
struct EdDefunctListEntry;
class SceneInstance;
class EdSubSystem;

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

static inline void NuMtxCopyElements(NUMTX *destination, const NUMTX *source);

static inline void NuMtxCopyElements(NUMTX *destination, const NUMTX *source) {
    destination->m00 = source->m00;
    destination->m01 = source->m01;
    destination->m02 = source->m02;
    destination->m03 = source->m03;
    destination->m10 = source->m10;
    destination->m11 = source->m11;
    destination->m12 = source->m12;
    destination->m13 = source->m13;
    destination->m20 = source->m20;
    destination->m21 = source->m21;
    destination->m22 = source->m22;
    destination->m23 = source->m23;
    destination->m30 = source->m30;
    destination->m31 = source->m31;
    destination->m32 = source->m32;
    destination->m33 = source->m33;
}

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

inline VuVec &VuVec::Set(const VuVec &v) {
    SetXYZW(v.x, v.y, v.z, v.w);
    return *this;
}

inline VuMtx::VuMtx() {
}

inline VuMtx &VuMtx::Set(const NUMTX *other) {
    NuMtxCopyElements(&matrix, other);
    return *this;
}

inline VuMtx::VuMtx(const NUMTX &other) : matrix(other) {
}

inline VuVec operator*(f32 scale, const VuVec &v) {
    VuVec result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

struct EdString { // size 0x4
    char *data;   // 0x0

    EdString();

    void Set(const char *value);
    ~EdString();

    /* The pool size Set allocates: the length rounded up to 32. */
    i32 RoundedCapacity(i32 size) {
        return ((size - 1) / 32 + 1) * 32;
    }

    /* The text after the capacity byte. */
    char *GetText() const;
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

inline EdString::EdString() : data(NULL) {
}

inline char *EdString::GetText() const {
    if (data != NULL) {
        return data + 1;
    }
    return NULL;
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
    u8 pad00[0x40];
    struct FRAME_PAD *pad; // 0x40
    EdInputContext();
    void Set(i32 input, f32 value, f32 repeat_delay);
    void Clear(i32 input);
    u8 pad44[0x21c];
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

class EdControl { // size 0x10
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(EdControl));
    }

    EdControl() {
    }

    virtual ~EdControl() {
    }

    virtual void Refresh();
    virtual void Process(EdInputContext &input);
    virtual void Render();
    virtual void AddMenuItem(struct eduimenu_s *menu, EdRef *reference, void *object);
    virtual void SetMenuItemAttr(i32 state, struct eduiitem_s *item, struct eduiiattr_s *normal, struct eduiiattr_s *highlighted);
    i32 SelectSubObject();
    static void cbSelected(struct eduimenu_s *menu, struct eduiitem_s *item, u32);
    struct eduiitem_s *item; // 0x4
    EdRef *reference;        // 0x8
    void *object;            // 0xc

    /* Drags the row's value by the cursor and analogue pad. */
    template <class T> static void Drag(eduiitem_s *item) {
        edui_prop_s *property = reinterpret_cast<edui_prop_s *>(item);
        property->button_latched = 1;
        FRAME_PAD *pad = T::Input->pad;
        f32 value = NuAToF(property->property_text);
        f32 dx;
        f32 dy;
        eduiGetCursorDelta(&dx, &dy);
        value -= dy * 100.0;
        dy = eduiGetAnalougePadValue(pad);
        value -= dy;
        char text[128];
        NuSPrintf(text, "%.2f", value);
        eduiItemPropSetText(property, text);
    }

    static EdInputContext *Input;
};

class EdTool : public CSListLink<EdTool> { // size 0xc
  public:
    EdTool() {
    }

    virtual ~EdTool() {
    }

    virtual void Initialise(variptr_u &, variptr_u &, i32) {
    }

    virtual char const *GetName() {
        return "";
    }

    virtual i32 Process(struct EdInputContext &) {
        return 0;
    }

    virtual void Render() {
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

struct ClassObject {   // size 0xc
    EdClass *ed_class; // 0x0
    void *object;      // 0x4
    EdRef *reference;  // 0x8

    ClassObject() : ed_class(NULL), object(NULL), reference(NULL) {
    }

    ClassObject(EdClass *object_class, void *object_data) : ed_class(object_class), object(object_data), reference(NULL) {
    }

    i32 GetAttributeData(i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SetAttributeData(i32 attribute, i32 requested_type, void *data, i32 data_size);
    void CopyObject(ClassObject &source);

    void Assign(EdClass *object_class, void *object_data) {
        ed_class = object_class;
        object = object_data;
    }

    void ClearObject() {
        ed_class = NULL;
        object = NULL;
    }

    i32 IsValid() {
        return object != NULL;
    }

    bool IsSameObject(ClassObject &other) {
        return object == other.object && reference == other.reference;
    }

    bool IsDifferentObject(ClassObject &other) {
        if (object != other.object) {
            return true;
        }
        return false;
    }

    void Set(char *name);
    void GetName(char *destination, i32 size);
};

struct ClassObjectListEntry : public CSListLink<ClassObjectListEntry> { // size 0x14
    ClassObject item;                                                   // 0x08

    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(ClassObjectListEntry));
    }

    ClassObjectListEntry();
};

class PropertyMenu : public CSListLink<PropertyMenu> { // size 0x78
  public:
    PropertyMenu();

    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(PropertyMenu));
    }

    eduimenu_s *menu;       // 0x08
    EdControl *control;     // 0x0c
    ClassObject objects[8]; // 0x10
    i32 object_count;       // 0x70
    i32 order;              // 0x74

    ~PropertyMenu();

    void Destroy();
    i32 ContainsObject(ClassObject &object);
    i32 ContainsObject(void *object);
    void AddObject(ClassObject &object);
    void ClearObjecs();
    void SelectAttr(i32 selected);
};

class PropertyMenuList : public CSList<PropertyMenu> {
  public:
    /* Keeps the list ordered by PropertyMenu::order. */
    void InsertSorted(PropertyMenu *menu);
};

struct PropertyMenuMetrics {
    i32 x; // 0x0
    i32 y; // 0x4
    u8 pad08[0x8];
};

class PropertyTool : public EdTool { // size 0x4c
  public:
    PropertyTool();

    virtual ~PropertyTool() {
    }

    virtual void Initialise(variptr_u &, variptr_u &, i32);

    virtual char const *GetName() {
        return "Property Tool";
    }

    virtual i32 Process(EdInputContext &input);
    virtual void Render();
    void SelectAttr(i32 selected);
    void GetTypeName(EdRef *reference, char *name);
#pragma push_macro("GetClassName")
    void GetClassName(EdRef *reference, char *name);
#pragma pop_macro("GetClassName")

    PropertyMenuList menus;      // 0x0c
    i32 show_type_names;         // 0x18
    eduiiattr_s menu_attr;       // 0x1c
    eduiiattr_s selected_attr;   // 0x2c
    eduiiattr_s unselected_attr; // 0x3c

    void AddPropertyMenuItems(eduimenu_s *menu, EdClass *ed_class, void *object, eduiitem_s *parent);
    void AutoLocateMenu(PropertyMenu *property_menu);
    PropertyMenuMetrics ediGetMenuStartMetrics();
    void SetMenuControl(eduimenu_s *menu, EdControl *control);
    bool HasActiveMenu();
    void ediMenuStoreMetrics(eduimenu_s *menu);
    void ediMenuRetrieveMetrics(eduimenu_s *menu);
    PropertyMenu *CreatePropertyMenu(ClassObject &object);
    PropertyMenu *CreateMenuFor(ClassObject &object, i32);
    PropertyMenu *FindItemMenu(PropertyMenu *menu, ClassObjectListEntry *entry);
    void BringToFront(PropertyMenu *menu);
    PropertyMenu *GetActiveMenu(PropertyMenu *menu);
    PropertyMenu *GetNextActiveMenu();
    eduimenu_s *GetNextDefaultActiveMenu(eduimenu_s *menu);
    i32 ProcessControls(EdInputContext &input);
    i32 ProcessMenu(EdInputContext &input);
    void RefreshMenuControls(PropertyMenu *property_menu);
    void RenderMenu(PropertyMenu *property_menu);
    void SetDefaultActiveMenu(PropertyMenu *menu);
    void ToggleActiveMenu();
};

inline PropertyMenu::~PropertyMenu() {
    Destroy();
}

class Placeable { // size 0x18
  public:
    i16 scene_id;    // 0x04
    i16 led_file;    // 0x06
    i32 attributes;  // 0x08
    EdString name;   // 0x0c
    EdString params; // 0x10
    u32 reserved_14; // 0x14

    static i16 CurrentLedFile;

    Placeable() : scene_id(0), led_file(CurrentLedFile), attributes(0), reserved_14(0) {
    }

    virtual ~Placeable() {
    }

    virtual Placeable *Clone(i32) const {
        return NULL;
    }

    virtual void Reset() {
    }

    virtual const char *GetName() const {
        const char *value = name.GetText();
        return value ? value : "No Name";
    }

    void SetParams(const char *value) {
        params.Set(value);
    }

    virtual void SetName(const char *value) {
        name.Set(value);
    }

    virtual f32 GetRadius() const {
        return 1.0f;
    }

    virtual const struct VuMtx *GetInitialTransform() const {
        return NULL;
    }

    virtual void SetInitialTransform(const struct VuMtx *) {
    }

    virtual const struct VuMtx *GetCurrentTransform() const {
        return NULL;
    }

    virtual void SetCurrentTransform(const struct VuMtx *) {
    }

    virtual const struct VuVec *GetInitialPosition() const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual const struct VuVec *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const struct VuVec *position);

    virtual void Render(const struct VuMtx *) const {
    }

    i32 GetSceneId() {
        return scene_id;
    }

    i32 GetAttributes() {
        return attributes;
    }

    void SetAttributes(i32 value) {
        attributes = value;
    }

    char *GetParams() {
        return params.GetText();
    }

    i32 GetLedFile() {
        return led_file;
    }

    void SetLedFile(i16 value) {
        led_file = value;
    }
};

class PlaceableInterface : public EdClassInterface { // size 0xc
  public:
    PlaceableInterface() : scene_id(-1) {
    }

    i32 GetObjectTypeId() {
        return scene_id;
    }

    i32 OwnsObject(Placeable *object) {
        return scene_id == object->GetSceneId();
    }

    Placeable *Find(char *name);
    i32 Find(char *name, Placeable **objects, i32 capacity);
    i32 DebugOutputObjects();

    i32 scene_id; // 0x8
};

struct MemBufferAllocator {};

class EdSubSystem : public MemBufferAllocator, public CSListLink<EdSubSystem> { // size 0xc
  public:
    EdSubSystem() {
    }

    virtual ~EdSubSystem() {
    }

    static void operator delete(void *) {
    }

    virtual void SubInitialise(variptr_u &, variptr_u &, i32) {
    }

    virtual void SubReset() {
    }

    virtual void SubProcess(f32) {
    }

    virtual void SubRender() {
    }
};

class SpecialObject : public Placeable { // size 0x24
  public:
    SpecialObject();
    virtual const char *GetName() const;
    virtual f32 GetRadius() const;
    virtual const VuMtx *GetInitialTransform() const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual const VuMtx *GetCurrentTransform() const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual const VuVec *GetInitialPosition() const;
    virtual void SetInitialPosition(const VuVec *position);
    virtual const VuVec *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const VuVec *position);
    virtual void Render(const VuMtx *matrix) const;
    virtual nuhspecial_s *GetNuHSpecial();
    virtual i32 Exists() const;
    virtual i32 GetNumMtls() const;
    virtual NUMTL *GetMtl(i32 index) const;
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);
    virtual i32 GetCollision() const;
    virtual void SetCollision(i32 enabled);

    /* The engine's special handle; its accessors take a non-const pointer. */
    mutable nuhspecial_s special; // 0x18
};

class SceneObject : public SpecialObject { // size 0x2c
  public:
    static void *operator new(size_t, void *memory) {
        return memory;
    }

    static void operator delete(void *memory);
    SceneObject();
    virtual ~SceneObject();
    virtual Placeable *Clone(i32 attributes) const;

    i32 IsEditorOwned() {
        return editor_owned;
    }

    i32 editor_owned; // 0x24
    i32 hidden;       // 0x28
};

struct SceneInstanceList : public CSList<SceneInstance> {};

class SceneInstance : public SceneObject, public CSListLink<SceneInstance> { // size 0xd0
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory);
    SceneInstance();
    virtual const char *GetName() const;
    virtual void SetName(const char *value);
    virtual const VuMtx *GetInitialTransform() const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual const VuMtx *GetCurrentTransform() const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual const VuVec *GetInitialPosition() const;
    virtual void SetInitialPosition(const VuVec *position);
    virtual const VuVec *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const VuVec *position);
    virtual void Render(const VuMtx *matrix) const;
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);

    VuMtx initial_transform; // 0x40
    VuMtx current_transform; // 0x80
    i32 visibility;          // 0xc0
};

class SceneObjectHelper : public PlaceableInterface, public EdSubSystem { // size 0xb0
  public:
    SceneObjectHelper() : show_hidden_wire(1) {
    }

    virtual void ClearLevel(i32 level);
    virtual void Flush();
    virtual i32 GetNumObjects();
    virtual void *GetNextObject(void *object);
    virtual void *CreateObject(void *data, i32 guid, i32 flags);
    virtual void DestroyObject(void *object, i32 flags);
    virtual void UpdateLists(MemoryBuffer *first, MemoryBuffer *second);
    virtual void PreLoadInitialisation(MemoryBuffer *first, MemoryBuffer *second);
    virtual void PostLoadInitialisation(MemoryBuffer *, MemoryBuffer *);
    virtual void AddMenuItems(eduimenu_s *menu);
    virtual void SubRender();
    void SetSceneFilter(char *filter);
    void Initialise();
    using EdClassInterface::GetNextObject;

    static void cbEdSceneObjectShowHiddenSolid(eduimenu_s *, eduiitem_s *item, u32);
    static void cbEdSceneObjectShowHiddenWire(eduimenu_s *, eduiitem_s *item, u32);
    static void cbEdSceneObjectShowOwnedObjects(eduimenu_s *, eduiitem_s *item, u32);

    u32 reserved_18;            // 0x18
    SceneObject *scenes[10];    // 0x1c
    i32 scene_counts[10];       // 0x44
    i32 scene_object_count;     // 0x6c
    i32 iteration_object_index; // 0x70
    i32 iteration_scene_index;  // 0x74
    char scene_filter[32];      // 0x78
    SceneInstanceList owned;    // 0x98
    i32 show_hidden_solid;      // 0xa4
    i32 show_hidden_wire;       // 0xa8
    i32 show_owned_objects;     // 0xac
};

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

void SerialiseString(EdStream &stream, void *data, i32 count);
extern SceneObjectHelper theSceneObjectHelper;

void PropertyTool::SetMenuControl(eduimenu_s *menu, EdControl *control) {
    for (PropertyMenu *property_menu = menus.First(); property_menu != NULL; property_menu = property_menu->Next()) {
        if (property_menu->menu == menu) {
            property_menu->control = control;
            return;
        }
    }
}

inline PropertyMenu::PropertyMenu() {
}

inline EdDefunctListEntry::EdDefunctListEntry() {
}

inline SpecialObject::SpecialObject() {
    NuSpecialClear(&special);
}

inline SceneObject::SceneObject() {
    scene_id = (i16)theSceneObjectHelper.GetObjectTypeId();
    editor_owned = 0;
}

inline const char *SceneInstance::GetName() const {
    return name.GetText();
}

inline void SceneInstance::SetName(const char *value) {
    name.Set(value);
}
