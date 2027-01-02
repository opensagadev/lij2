// from lb1 gameapi/edtools/unk_007994c0.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "baseeditor_unk.h"
#include "edref_unk.h"

#include <string.h>

#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuvec.h"

#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../gameapi_types.h"
#include "edtools_types.h"
#include <stddef.h>

f32 BezierLineTolerance = 0.01f;
i32 BezierLineMaxDepth = 2;

// TCS layout, from saga-pc editor/edlevelall.cpp

struct EdClass;
struct numtx_s;
extern "C" struct numtx_s vumtx_identity;

// LB1 view of the editor object-class interface (saga EdClassInterface).
class EdClassInterface {
  public:
    virtual ~EdClassInterface();
    virtual void ClearLevel(i32);
    virtual void Flush() = 0;
    virtual i32 GetNumObjects() = 0;
    virtual void *GetNextObject(void *object, i32 (*filter)(void *));
    virtual void *GetNextObject(void *object) = 0;
    EdClass *object_class; // 0x4
};

// LB1 editor object class; only the interface pointer is evidenced here.
struct EdClass { // size 0x28
    u8 unknown_00[0x24];
    EdClassInterface *object_interface; // 0x24
};

// The two render slots of the interface (vtable offsets 0x34 and 0x38).
struct EdClassRenderSlots {
    virtual void unknown_slot0();
    virtual void unknown_slot1();
    virtual void unknown_slot2();
    virtual void unknown_slot3();
    virtual void unknown_slot4();
    virtual void unknown_slot5();
    virtual void V6();
    virtual void unknown_slot7();
    virtual void unknown_slot8();
    virtual void unknown_slot9();
    virtual void unknown_slot10();
    virtual void unknown_slot11();
    virtual void unknown_slot12();
    virtual void Render(void *object, i32 flags);
    virtual void Unk_Slot14(void *object, i32 flags);
};

struct EdObjectNotifier {
    virtual void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags) = 0;
    virtual void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags) = 0;
    virtual void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags) = 0;
    virtual void NotifyReviveObject(void *object, EdClass *object_class, i32 flags) = 0;
};

struct EdRegistryNameMapping {
    char *source;
    char *destination;
};

// LB1 view of the editor registry: tables of (pointer, count); only offsets
// used by the ported functions are evidenced.
struct EdRegistry {
    i32 initialised; // 0x0
    u32 unknown_04[4];
    u8 *table_14; // 0x14, 0x20-byte entries, inline name
    u8 *table_18; // 0x18, 0x10-byte entries, name first
    u8 pad_table_1c[0x4];
    u8 *table_1c; // 0x1c, 0x28-byte entries, name first
    u8 pad_mappings[0x4];
    EdRegistryNameMapping *mappings; // 0x28
    EdObjectNotifier **notifiers;    // 0x2c
    i32 table_14_capacity;
    i32 table_14_count; // 0x30
    i32 table_18_cap;   // 0x34
    i32 table_18_count; // 0x38
    i32 table_1c_cap;   // 0x3c
    u8 pad_table_1c_count[0x8];
    i32 table_1c_count;
    i32 mapping_cap;
    i32 mapping_count;  // 0x48
    i32 notifier_cap;   // 0x4c
    i32 notifier_count; // 0x50
    u32 unknown_54[3];  // 0x54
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

    EdClass *Unk_00799b70(i32 id);
    void ClassIFaceRender(i32 class_id, void *object, i32 flags);
    void Unk_00799c00(i32 class_id, void *object, i32 flags);
    void Unk_00799bd0(EdClass *object_class, void *object, i32 flags);
    void Unk_00799c40(EdClass *object_class, void *object, i32 flags);
    i32 AddTable18Entry(u32 a, u32 b, u32 c, u32 d);
    u8 *GetTable14Entry(i32 index);
    u8 *GetTable18Entry(i32 index);
    i32 GetClassIndex(EdClass *object_class);
    void AddNotifier(EdObjectNotifier *notifier);
};

// TCS layout, from saga-pc editor/edlevelall.h

void SerialiseString(EdStream &stream, void *data, i32 count);

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
char *NuSpecialGetName(nuhspecial_s *sp);

struct BaseEditor;

// from saga-pc editor/edlevelall.cpp
class LevelEditor {
  public:
    u32 unknown_00[12];
    i32 reset_pending; // 0x30

    struct SceneEntry {
        char name[0x20];
        u32 unknown_20[0x20];
        u32 value;     // 0xa0
        i32 flag0 : 1; // 0xa4
        i32 flag1 : 2;
        i32 flag3 : 1;
    } scenes[0x20]; // 0x34

    BaseEditor *editors;     // 0x1534
    BaseEditor *last_editor; // 0x1538
    i32 editor_count;        // 0x153c
    void RegisterEditor(BaseEditor *editor);
    void Flush();
    i32 AddScene(char *name, u32 value, u32 flag, u32 extra);
    void ClearLevel(i32 index);
};

extern LevelEditor g_unk02a126a8;

static inline nugscn_s *Unk_007993a0_GetScene(i32 index) {
    if ((u32)index <= 31) {
        return (nugscn_s *)g_unk02a126a8.scenes[index].value;
    }
    return NULL;
}

void *EdClassInterface::GetNextObject(void *current, i32 (*filter)(void *)) {
    void *next = GetNextObject(current);
    while (next != NULL && filter(next) == 0) {
        next = GetNextObject(next);
    }
    return next;
}

// TCS layout, from saga-pc editor/edlevelall.h
class EdInputStream : public EdStream {
  public:
    EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary);

    virtual ~EdInputStream() {
    }

    virtual i32 SerialiseString(char *text, i32 count);
    virtual i32 SerialiseString(char **text);
    virtual i32 SerialiseString(char **text, i32 count);

    void Unk_00996370(i32, i32);
    i32 Unk_0079b130(i32, i32, i32);
};

// TCS layout, from saga-pc editor/edlevelall.h
class EditorSettings { // size 0xc
  public:
    EditorSettings();

    virtual ~EditorSettings() {
    }

    void AddMenuItems(struct eduimenu_s *menu);
    void Serialise(EdStream &stream);
    f32 cursor_radius; // 0x4
    i32 snap_terrain;  // 0x8
};

// saga: EdRef::GetAttributeData; EdRef.h has no declaration for it yet.
struct EdRefAttribute : EdRef {
    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
};

// saga: EdType_VuMtx
extern i32 g_unk02a12604;

i32 EdRefAttribute::GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size) {
    if (attributes & attribute) {
        if ((attribute & 8) && type_id == g_unk02a12604) {
            __declspec(align(16)) numtx_s matrix;
            GetMemberData(object, g_unk02a12604, &matrix, 0);
            NuMemCpy(data, &matrix.m30, 0x10);
            return 1;
        }
        GetMemberData(object, requested_type, data, data_size);
        return 1;
    }
    return 0;
}

// from lij1 gameapi/edtools/unk_0076b500.cpp
#include <xmmintrin.h>
struct MemoryBuffer;
struct VuVecLb1;

struct VuVecLb1 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVecLb1 DividedBy(f32 value) const;

    VuVecLb1 &operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    VuVecLb1 &operator/=(i32 scale);
    f32 Dot(const VuVecLb1 &other) const;
};

struct EdClassIfaceView {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void V15() = 0;
    virtual void V16() = 0;
    virtual void V17() = 0;
    virtual void V18() = 0;
    virtual void V19(i32 a) = 0;
    virtual void V20(i32 a) = 0;
    virtual void V25() = 0;
    virtual void V24() = 0;
    virtual void V21(MemoryBuffer *a, MemoryBuffer *b) = 0;
    virtual void V22(MemoryBuffer *a, MemoryBuffer *b) = 0;
    virtual void V23(MemoryBuffer *a, MemoryBuffer *b) = 0;
};

struct EdClassView {
    u8 pad00[0x4c];
    EdClassIfaceView *object_interface; // 0x4c
    u8 pad50[0x4];
};

extern EdClassView *g_unk00ed664c;
extern i32 g_unk00ed6674;

struct ClassEditorView {
    void FUN_009965a0(i32 level);
    void FUN_00996550(i32 level);
    void Unk76c140();
    void Unk76c180();
    void Unk76c1c0();
    void Unk76c200(MemoryBuffer *a, MemoryBuffer *b);
    void Unk76c250(MemoryBuffer *a, MemoryBuffer *b);
    void Unk76c2a0(MemoryBuffer *a, MemoryBuffer *b);
    void FUN_00996630();
    void FUN_009965f0();
};

// from saga-pc editor/edlevelall.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <new>
#include <stdio.h>
class EdObjectNotifier;
struct EdType;
typedef struct numtl_s NUMTL;
union variptr_u;
struct FRAME_PADTcs;
struct EdClassTcs;
struct nuvec_s;
struct numtx_sTcs;
struct eduiitem_s;
struct eduimenu_s;

typedef struct FRAME_PADTcs {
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
} FRAME_PADTcs;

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
    u8 pad1c[0x4];
    i32 height; // 0x20
    u8 pad24[0x14];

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

extern "C" f32 eduiGetAnalougePadValue(FRAME_PADTcs *pad);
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

typedef struct numtx_sTcs { // size 0x40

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
} NUMTXTcs;

struct nuhspecial_sTcs;
typedef struct nuhspecial_sTcs nuhspecial_sTcs;

struct nuhspecial_sTcs {
    u8 pad00[0x4];
    NUMTXTcs *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;
extern "C" MEMORYMANAGER theMemoryManager;
struct EdInputContext;
struct VuVecTcs;
struct VuMtx;
typedef struct VuVecTcs VuVecTcs;
static void VuVecSet(VuVecTcs *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVecTcs : NUVEC4 { // size 0x10

    VuVecTcs();

    VuVecTcs(f32 x, f32 y, f32 z, f32 w);

    VuVecTcs(const VuVecTcs *v);

    VuVecTcs(const NUVEC4 &v);

    VuVecTcs &SetPoint(const NUVEC &v);
    VuVecTcs &SetPoint(const NUVEC *v);
    VuVecTcs &Set(const VuVecTcs &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVecTcs &a, const VuVecTcs &b);
    f32 Dot(const VuVecTcs &other) const;
    void Transform(VuVecTcs *out, const struct numtx_sTcs *matrix) const;
    VuVecTcs &operator=(const VuVecTcs &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &operator[](i32 index);
    f32 operator[](i32 index) const;
    VuVecTcs DividedBy(f32 value) const;
    f32 DotPc(const VuVecTcs &other) const;
    VuVecTcs &operator*=(f32 scale);
    VuVecTcs &operator/=(f32 scale);
    VuVecTcs &operator+=(const VuVecTcs &other);
    VuVecTcs &operator-=(const VuVecTcs &other);
    VuVecTcs operator+(const VuVecTcs &other) const;
    VuVecTcs operator-(const VuVecTcs &other) const;
    VuVecTcs operator-() const;
    VuVecTcs operator*(f32 scale) const;
    VuVecTcs operator*(i32 scale) const;
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

inline memorymanager_s::memorymanager_s() : start_anchor(NULL), end_anchor(NULL), allocated_bytes(0), size(0) {
}

extern "C" void NuSpecialClear(nuhspecial_sTcs *special);
typedef void (*NuSpecialSetCollision_fn_994e10)(struct nuhspecial_s *, int);
void NuSpecialSetCollision(nuhspecial_s *sp, i32 on);
typedef void (*NuSpecialSetCollision_fn)(nuhspecial_sTcs *special, i32 enabled);
typedef void (*NuSpecialSetVisibility_fn_994e10)(nuhspecial_sTcs *, i32);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

static void VuVecSet(VuVecTcs *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVecTcs::VuVecTcs(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

typedef struct VuMtx VuMtx;

struct __declspec(align(16)) VuMtx { // size 0x40

    NUMTXTcs matrix; // 0x00
    VuMtx();

    NUMTXTcs *GetMtx();

    VuMtx(const NUMTXTcs *other);

    VuMtx(const NUMTXTcs &other);

    VuMtx &Set(const NUMTXTcs *other);
    VuMtx &operator=(const NUMTXTcs &other);
    void SetTranslation(const VuVecTcs &translation);

    VuVecTcs &GetRow(i32 row);

    VuVecTcs &operator[](i32 row);

    VuMtx operator*(const VuMtx &other) const;
    VuVecTcs GetColumn(i32 column) const;
    void SetScale(const VuVecTcs &scale);
};

inline VuVecTcs::VuVecTcs() {
}

inline void VuVecTcs::SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
    x = new_x;
    y = new_y;
    z = new_z;
    w = new_w;
}

struct eduiiattr_s;
struct EdMember;
class EdControl;
class EdRefTcs;
class SceneObject;
class PlaceableTcs;
class EdStreamTcs;
struct MemoryBufferTcs;
struct EdDefunctListEntry;
class SceneInstanceTcs;
class EdSubSystemTcs;

class EdClassInterfaceTcs { // size 0x8
  public:
    EdClassInterfaceTcs() : object_class(NULL) {
    }

    virtual ~EdClassInterfaceTcs() {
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

    virtual void UpdateLists(MemoryBufferTcs *, MemoryBufferTcs *) {
    }

    virtual void PreLoadInitialisation(MemoryBufferTcs *, MemoryBufferTcs *) {
    }

    virtual void PostLoadInitialisation(MemoryBufferTcs *, MemoryBufferTcs *) {
    }

    virtual void PreSaveInitialisation() {
    }

    virtual void PostSaveInitialisation() {
    }

    virtual void SerialiseObject(EdStreamTcs &, void *) {
    }

    virtual f32 DistanceToObject(VuVecTcs &start, VuVecTcs &end, void *object, EdRefTcs **reference);
    virtual f32 DistanceToObject(VuVecTcs &position, void *object, EdRefTcs **reference);

    virtual void AddMenuItems(struct eduimenu_s *) {
    }

    virtual void Import() {
    }

    EdClassTcs *object_class; // 0x4
};

template <class T> class CSListLinkTcs {
  public:
    /* Retail's standalone copies of this constructor (0x6c1260, 0x6c6400, ...)
     * test this against NULL before clearing the links. */
    CSListLinkTcs() {
        CSListLinkTcs *link = this;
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

static inline void NuMtxCopyElements(NUMTXTcs *destination, const NUMTXTcs *source);

static inline void NuMtxCopyElements(NUMTXTcs *destination, const NUMTXTcs *source) {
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

inline VuVecTcs::VuVecTcs(const VuVecTcs *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVecTcs::VuVecTcs(const NUVEC4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuVecTcs &VuVecTcs::Set(const VuVecTcs &v) {
    SetXYZW(v.x, v.y, v.z, v.w);
    return *this;
}

inline VuMtx::VuMtx() {
}

inline VuMtx &VuMtx::Set(const NUMTXTcs *other) {
    NuMtxCopyElements(&matrix, other);
    return *this;
}

inline VuMtx::VuMtx(const NUMTXTcs &other) : matrix(other) {
}

inline VuVecTcs operator*(f32 scale, const VuVecTcs &v) {
    VuVecTcs result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

struct EdStringTcs { // size 0x4
    char *data;      // 0x0

    EdStringTcs();

    void Set(const char *value);
    ~EdStringTcs();

    /* The pool size Set allocates: the length rounded up to 32. */
    i32 RoundedCapacity(i32 size) {
        return ((size - 1) / 32 + 1) * 32;
    }

    /* The text after the capacity byte. */
    char *GetText() const;
};

struct MemoryBufferTcs { // size 0x10

    MemoryBufferTcs() {
        position = NULL;
        end = NULL;
    }

    MemoryBufferTcs(VARIPTR *begin, VARIPTR *finish) {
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

template <class T> T *CreateObject(MemoryBufferTcs *buffer) {
    T *object = NULL;
    void *memory = buffer->Allocate(sizeof(T));
    if (memory != NULL) {
        object = new (memory) T();
    }
    return object;
}

inline EdStringTcs::EdStringTcs() : data(NULL) {
}

inline char *EdStringTcs::GetText() const {
    if (data != NULL) {
        return data + 1;
    }
    return NULL;
}

class EdStreamTcs { // size 0x20
  public:
    EdStreamTcs();

    EdStreamTcs(MemoryBufferTcs *buffer, MemoryBufferTcs *secondary);

    virtual ~EdStreamTcs() {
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

    EdStreamTcs(MemoryBufferTcs *buffer);

    i32 GetMode() {
        return mode;
    }

    i32 GetVersion() {
        return version;
    }

    i32 HasFlags(i32 mask);
    void SetMemoryBuffer(MemoryBufferTcs *buffer);

    i32 version;                       // 0x04
    i32 mode;                          // 0x08
    i32 swap_endianness;               // 0x0c
    i32 led_file;                      // 0x10
    MemoryBufferTcs *memory_buffer;    // 0x14
    MemoryBufferTcs *secondary_buffer; // 0x18
    i32 flags;                         // 0x1c
};

#define EDREF_SPECIAL_OBJECT_OBJECT 0x80000008
#define EDREF_SPECIAL_OBJECT_VISIBLE 0x80000009
#define EDREF_SPECIAL_OBJECT_COLLISION 0x8000000a

struct EdRefList : public CSList<EdRefTcs> {};

class EdRefTcs : public CSListLinkTcs<EdRefTcs> { // size 0x28
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void *operator new(size_t, void *memory) {
        return memory;
    }

    EdRefTcs(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *member_control, i32 group);

    EdRefTcs();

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
    void Serialise(EdStreamTcs &stream, i32 *class_mapping);
};

struct EdMember {
    // size 0x8
    void *object;
    EdRefTcs *reference; // 0x4
};

inline EdRefTcs::EdRefTcs() {
}

struct EdInputContext {
    u8 pad00[0x40];
    struct FRAME_PADTcs *pad; // 0x40
    EdInputContext();
    void Set(i32 input, f32 value, f32 repeat_delay);
    void Clear(i32 input);
    u8 pad44[0x21c];
};

struct EdClassTcs {                                                                // size 0x18
    char *name;                                                                    // 0x00
    i32 flags;                                                                     // 0x04
    EdRefList members;                                                             // 0x08
    EdClassInterfaceTcs *object_interface; /* "interface" is an objbase.h macro */ // 0x14

    i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
    i32 GetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size);
    i32 SerialiseObjectHeader(EdStreamTcs &stream, void *object);
    void CopyObject(void *destination, void *source);
    void AddType(EdRefTcs *member);
    EdRefTcs *FindTypeRef(char *member_name, i32 recursive);
    EdRefTcs *FindTypeRef(i32 attributes, i32 recursive);
    void *FindObject(char *object_name);
    i32 GetStreamClasses(EdStreamTcs &stream, i32 *stream_classes, i32 &count, i32 capacity);
    void Serialise(EdStreamTcs &stream, i32 *class_mapping);
    void SerialiseObject(EdStreamTcs &stream, void *object);
    void SerialiseObject(EdStreamTcs &stream, void *object, EdClassTcs *schema, struct EdRegistryTcs *registry);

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
    virtual void AddMenuItem(struct eduimenu_s *menu, EdRefTcs *reference, void *object);
    virtual void SetMenuItemAttr(i32 state, struct eduiitem_s *item, struct eduiiattr_s *normal, struct eduiiattr_s *highlighted);
    i32 SelectSubObject();
    static void cbSelected(struct eduimenu_s *menu, struct eduiitem_s *item, u32);
    struct eduiitem_s *item; // 0x4
    EdRefTcs *reference;     // 0x8
    void *object;            // 0xc

    /* Drags the row's value by the cursor and analogue pad. */
    template <class T> static void Drag(eduiitem_s *item) {
        edui_prop_s *property = reinterpret_cast<edui_prop_s *>(item);
        property->button_latched = 1;
        FRAME_PADTcs *pad = T::Input->pad;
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

struct EdDefunctList : public CSList<EdDefunctListEntry> { // size 0xc
    void ReviveAll(i32 flags);
};

struct EdDefunctListEntry : public CSListLinkTcs<EdDefunctListEntry> { // size 0x10
    EdDefunctListEntry();
    EdClassTcs *object_class; // 0x8
    void *object;             // 0xc
};

class PlaceableTcs { // size 0x18
  public:
    i16 scene_id;       // 0x04
    i16 led_file;       // 0x06
    i32 attributes;     // 0x08
    EdStringTcs name;   // 0x0c
    EdStringTcs params; // 0x10
    u32 reserved_14;    // 0x14

    static i16 CurrentLedFile;

    PlaceableTcs() : scene_id(0), led_file(CurrentLedFile), attributes(0), reserved_14(0) {
    }

    virtual ~PlaceableTcs() {
    }

    virtual PlaceableTcs *Clone(i32) const {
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

    virtual const struct VuVecTcs *GetInitialPosition() const;
    virtual void SetInitialPosition(const struct VuVecTcs *position);
    virtual const struct VuVecTcs *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const struct VuVecTcs *position);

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

class PlaceableInterface : public EdClassInterfaceTcs { // size 0xc
  public:
    PlaceableInterface() : scene_id(-1) {
    }

    i32 GetObjectTypeId() {
        return scene_id;
    }

    i32 OwnsObject(PlaceableTcs *object) {
        return scene_id == object->GetSceneId();
    }

    PlaceableTcs *Find(char *name);
    i32 Find(char *name, PlaceableTcs **objects, i32 capacity);
    i32 DebugOutputObjects();

    i32 scene_id; // 0x8
};

struct MemBufferAllocator {};

class EdSubSystemTcs : public MemBufferAllocator, public CSListLinkTcs<EdSubSystemTcs> { // size 0xc
  public:
    EdSubSystemTcs() {
    }

    virtual ~EdSubSystemTcs() {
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

class SpecialObjectTcs : public PlaceableTcs { // size 0x24
  public:
    SpecialObjectTcs();
    virtual const char *GetName() const;
    virtual f32 GetRadius() const;
    virtual const VuMtx *GetInitialTransform() const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual const VuMtx *GetCurrentTransform() const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual const VuVecTcs *GetInitialPosition() const;
    virtual void SetInitialPosition(const VuVecTcs *position);
    virtual const VuVecTcs *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const VuVecTcs *position);
    virtual void Render(const VuMtx *matrix) const;
    virtual nuhspecial_sTcs *GetNuHSpecial();
    virtual i32 Exists() const;
    virtual i32 GetNumMtls() const;
    virtual NUMTL *GetMtl(i32 index) const;
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);
    virtual i32 GetCollision() const;
    virtual void SetCollision(i32 enabled);

    /* The engine's special handle; its accessors take a non-const pointer. */
    mutable nuhspecial_sTcs special; // 0x18
};

class SceneObject : public SpecialObjectTcs { // size 0x2c
  public:
    static void *operator new(size_t, void *memory) {
        return memory;
    }

    static void operator delete(void *memory);
    SceneObject();
    virtual ~SceneObject();
    virtual PlaceableTcs *Clone(i32 attributes) const;

    i32 IsEditorOwned() {
        return editor_owned;
    }

    i32 editor_owned; // 0x24
    i32 hidden;       // 0x28
};

struct SceneInstanceList : public CSList<SceneInstanceTcs> {};

class SceneInstanceTcs : public SceneObject, public CSListLinkTcs<SceneInstanceTcs> { // size 0xd0
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory);
    SceneInstanceTcs();
    virtual const char *GetName() const;
    virtual void SetName(const char *value);
    virtual const VuMtx *GetInitialTransform() const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual const VuMtx *GetCurrentTransform() const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual const VuVecTcs *GetInitialPosition() const;
    virtual void SetInitialPosition(const VuVecTcs *position);
    virtual const VuVecTcs *GetCurrentPosition() const;
    virtual void SetCurrentPosition(const VuVecTcs *position);
    virtual void Render(const VuMtx *matrix) const;
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);

    VuMtx initial_transform; // 0x40
    VuMtx current_transform; // 0x80
    i32 visibility;          // 0xc0
};

class SceneObjectHelper : public PlaceableInterface, public EdSubSystemTcs { // size 0xb0
  public:
    SceneObjectHelper() : show_hidden_wire(1) {
    }

    virtual void ClearLevel(i32 level);
    virtual void Flush();
    virtual i32 GetNumObjects();
    virtual void *GetNextObject(void *object);
    virtual void *CreateObject(void *data, i32 guid, i32 flags);
    virtual void DestroyObject(void *object, i32 flags);
    virtual void UpdateLists(MemoryBufferTcs *first, MemoryBufferTcs *second);
    virtual void PreLoadInitialisation(MemoryBufferTcs *first, MemoryBufferTcs *second);
    virtual void PostLoadInitialisation(MemoryBufferTcs *, MemoryBufferTcs *);
    virtual void AddMenuItems(eduimenu_s *menu);
    virtual void SubRender();
    void SetSceneFilter(char *filter);
    void Initialise();
    using EdClassInterfaceTcs::GetNextObject;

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

struct EdRegistryTcs { // size 0x44
    EdRegistryTcs();

    struct NameMapping {
        char *source;
        char *destination;
    };

    i32 initialised;               // 0x00
    EdType *types;                 // 0x04
    EdClassTcs *classes;           // 0x08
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
    i32 RegisterType(char *name, i32 size, void (*serialise)(EdStreamTcs &, void *, i32));
    void RegisterBaseTypes();
#pragma push_macro("RegisterClass")
    EdClassTcs *RegisterClass(char *name, EdClassInterfaceTcs *object_interface, i32 flags);
#pragma pop_macro("RegisterClass")
    i32 AddMapping(char *source, char *destination);
    char *MapName(char *name);
    i32 GetTypeId(char *name);
    EdType *GetType(char *name);
    EdType *GetType(i32 index);
    i32 GetClassId(char *name);
    i32 GetClassId(EdClassTcs *object_class);
    EdClassTcs *GetClass(char *name);
    EdClassTcs *GetClass(i32 index);

    i32 GetClassCount();

    void ClassIFaceProcess(i32 class_id, void *object, EdInputContext &context);
    void ClassIFaceProcess(EdClassTcs *object_class, void *object, EdInputContext &context);
    void ClassIFaceRender(i32 class_id, void *object, i32 flags);
    void ClassIFaceRender(EdClassTcs *object_class, void *object, i32 flags);
    void AddObjectNotifier(EdObjectNotifier *notifier);
    void NotifyCreateObject(void *object, EdClassTcs *object_class, void *source, i32 index, i32 context, i32 flags);
    void NotifyDestroyObject(void *object, EdClassTcs *object_class, i32 index, i32 flags);
    void NotifyDefunctObject(void *object, EdClassTcs *object_class, i32 flags);
    void NotifyReviveObject(void *object, EdClassTcs *object_class, i32 flags);
    void *CreateObject(EdClassInterfaceTcs *object_interface, void *source, i32 index, i32 guid, i32 flags);
    void *CreateObject(EdClassInterfaceTcs *object_interface, void *source, i32 flags);
    void DestroyObject(EdClassInterfaceTcs *object_interface, void *object, i32 index, i32 flags);
    void DefunctObject(EdClassInterfaceTcs *object_interface, void *object, i32 index, i32 flags);
    void GetStreamClassMapping(EdStreamTcs &stream, i32 *mapping, i32 &count, i32 capacity);
    void Serialise(EdStreamTcs &stream);
    void SerialiseObjects(EdStreamTcs &stream, EdRegistryTcs *source_registry);
};

extern SceneObjectHelper theSceneObjectHelper;

class EdRefSpecialObject : public EdRefTcs {
  public:
    EdRefSpecialObject(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *member_control);

    virtual void GetMemberData(void *object, i32 requested_type, void *data, i32 data_size) const;
    virtual void SetMemberData(void *object, i32 requested_type, void *data, i32 data_size, i16 *) const;
};

inline EdDefunctListEntry::EdDefunctListEntry() {
}

inline SpecialObjectTcs::SpecialObjectTcs() {
    NuSpecialClear(&special);
}

inline EdRefSpecialObject::EdRefSpecialObject(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes,
                                              EdControl *member_control)
    : EdRefTcs(type_name, member_name, offset, member_size, member_attributes, member_control, 0) {
}

void EdRefSpecialObject::SetMemberData(void *object, i32 requested_type, void *data, i32, i16 *) const {
    SpecialObjectTcs *special_object = static_cast<SpecialObjectTcs *>(object);
    CheckType(requested_type);
    switch (member_offset) {
        case EDREF_SPECIAL_OBJECT_OBJECT:
            special_object->special = *static_cast<nuhspecial_sTcs *>(data);
            break;
        case EDREF_SPECIAL_OBJECT_VISIBLE:
            ((NuSpecialSetVisibility_fn_994e10)NuSpecialSetVisibility)(&special_object->special, *static_cast<i32 *>(data));
            break;
        case EDREF_SPECIAL_OBJECT_COLLISION:
            ((NuSpecialSetCollision_fn)((NuSpecialSetCollision_fn_994e10)NuSpecialSetCollision))(&special_object->special,
                                                                                                 *static_cast<i32 *>(data));
            break;
    }
}

inline SceneObject::SceneObject() {
    scene_id = (i16)theSceneObjectHelper.GetObjectTypeId();
    editor_owned = 0;
}

inline const char *SceneInstanceTcs::GetName() const {
    return name.GetText();
}

inline void SceneInstanceTcs::SetName(const char *value) {
    name.Set(value);
}

void ClassEditorView::FUN_009965a0(i32 level) {
    i32 i;
    for (i = 0; i < g_unk00ed6674; i++) {
        if (g_unk00ed664c[i].object_interface != NULL) {
            g_unk00ed664c[i].object_interface->V20(level);
        }
    }
}

void ClassEditorView::FUN_00996550(i32 level) {
    i32 i;
    for (i = 0; i < g_unk00ed6674; i++) {
        if (g_unk00ed664c[i].object_interface != NULL) {
            g_unk00ed664c[i].object_interface->V19(level);
        }
    }
}

void ClassEditorView::FUN_00996630() {
    i32 i;
    for (i = 0; i < g_unk00ed6674; i++) {
        EdClassView *c = &g_unk00ed664c[i];
        if (c->object_interface != NULL) {
            c->object_interface->V24();
        }
    }
}

void ClassEditorView::FUN_009965f0() {
    i32 i;
    for (i = 0; i < g_unk00ed6674; i++) {
        EdClassView *c = &g_unk00ed664c[i];
        if (c->object_interface != NULL) {
            c->object_interface->V25();
        }
    }
}

static inline VuVecLb1 operator+(const VuVecLb1 &a, const VuVecLb1 &b) {
    VuVecLb1 sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

static inline VuVecLb1 operator-(const VuVecLb1 &a, const VuVecLb1 &b) {
    VuVecLb1 difference;
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
    return difference;
}

static inline VuVecLb1 operator*(const VuVecLb1 &a, f32 scale) {
    VuVecLb1 product;
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
    return product;
}

// saga: EdRef::SetAttributeData
i32 EdRefAttribute::SetAttributeData(void *object, i32 attribute, i32 requested_type, void *data, i32 data_size) {
    if (attributes & attribute) {
        if ((attribute & 8) && type_id == g_unk02a12604) {
            __declspec(align(16)) numtx_s matrix;
            GetMemberData(object, g_unk02a12604, &matrix, 0);
            NuMemCpy(&matrix.m30, data, 0x0);
            SetMemberData(object, g_unk02a12604, &matrix, 0, 0);
            return 1;
        }
        SetMemberData(object, requested_type, data, data_size, 0);
        return 1;
    }
    return 0;
}

void EdRegistry::Initialise(VARIPTR &buffer, VARIPTR &, i32 table_1c_capacity, i32 table_18_capacity, i32 mapping_capacity,
                            i32 notifier_capacity, i32 table_14_capacity) {
    if (table_14_capacity < 1) {
        table_14_capacity = 1;
    }
    this->table_14_capacity = table_14_capacity;
    table_18_cap = table_18_capacity;
    table_1c_cap = table_1c_capacity;
    mapping_cap = mapping_capacity;
    notifier_cap = notifier_capacity;
    table_14_count = 1;
    table_18_count = 0;
    table_1c_count = 0;
    mapping_count = 0;
    notifier_count = 0;
    table_14 = (u8 *)((buffer.addr + 15) & ~15);
    buffer.addr = (buffer.addr + 15) & ~15;
    buffer.addr += this->table_14_capacity * 0x20;
    memset(table_14, 0, this->table_14_capacity * 0x20);
    table_18 = (u8 *)((buffer.addr + 15) & ~15);
    buffer.addr = (buffer.addr + 15) & ~15;
    buffer.addr += table_18_cap * 0x10;
    memset(table_18, 0, table_18_cap * 0x10);
    table_1c = (u8 *)((buffer.addr + 15) & ~15);
    buffer.addr = (buffer.addr + 15) & ~15;
    buffer.addr += table_1c_cap * 0x28;
    memset(table_1c, 0, table_1c_cap * 0x28);
    mappings = (EdRegistryNameMapping *)((buffer.addr + 15) & ~15);
    buffer.addr = (buffer.addr + 15) & ~15;
    buffer.addr += mapping_cap * 4;
    memset(mappings, 0, mapping_cap * 8);
    notifiers = (EdObjectNotifier **)((buffer.addr + 15) & ~15);
    buffer.addr = (buffer.addr + 15) & ~15;
    buffer.addr += notifier_cap * 8;
    memset(notifiers, 0, notifier_cap * 4);
    initialised = 1;
}

struct Unk_00799780_s {
    u8 unk_00[0x38];
    i32 unk_38; // 0x38
    i32 unk_3c; // 0x3c
    i32 unk_40; // 0x40
    i32 unk_44; // 0x44
    i32 unk_48; // 0x48
    void Unk_00799780();
};

void Unk_00799780_s::Unk_00799780() {
    unk_38 = 0;
    unk_40 = 0;
    unk_48 = 0;
}

// The class record as the stream filter below reads it.
struct EdStreamClassView {
    u32 unknown_00;
    i32 flags;      // 0x4
    i32 unknown_08; // 0x8
};

// The stream fields the same filter reads.
struct EdStreamIncludeView {
    u8 unknown_00[0x14];
    i32 unknown_14; // 0x14
    u8 unknown_18[8];
    i32 flags; // 0x20
};

i32 EdRegistry::AddTable14Name(char *name) {
    if (name == 0) {
        return 0;
    }
    i32 index = 1;
    while (index < table_14_count) {
        if (NuStrICmp((char *)(table_14 + index * 0x20), name) == 0) {
            return index;
        }
        index++;
    }
    index = table_14_count;
    table_14_count++;
    NuStrNCpy((char *)(table_14 + index * 0x20), name, 0x20);
    return index;
}

i32 EdRegistry::AddTable18Entry(u32 a, u32 b, u32 c, u32 d) {
    i32 index = table_18_count++;
    u32 *entry = (u32 *)(table_18 + index * 0x10);
    entry[0] = a;
    entry[1] = b;
    entry[2] = c;
    entry[3] = d;
    return index;
}

u32 *EdRegistry::AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name) {
    i32 slot = table_1c_count;
    table_1c_count = slot + 1;
    u32 *entry = (u32 *)(table_1c + slot * 0x28);
    entry[0] = a;
    entry[9] = (u32)prev;
    entry[1] = b;
    entry[2] = AddTable14Name(name);
    if (prev != 0) {
        prev[1] = (u32)entry;
    }
    return entry;
}

struct Unk_007998b0_Pair {
    u32 first;
    u32 second;
};

struct Unk_007998b0_s {
    u8 unk_00[0x28];
    Unk_007998b0_Pair *items; // 0x28
    u8 unk_2c[0x28];
    i32 count; // 0x48
    i32 Add(u32 first, u32 second);
};

i32 Unk_007998b0_s::Add(u32 first, u32 second) {
    Unk_007998b0_Pair *item = &items[count++];
    item->first = first;
    item->second = second;
    return 1;
}

char *EdRegistry::MapName(char *name) {
    for (i32 index = 0; index < mapping_count; index++) {
        if (NuStrICmp(mappings[index].source, name) == 0) {
            return mappings[index].destination;
        }
    }
    return name;
}

i32 EdRegistry::FindTable14Index(char *name) {
    for (i32 index = 0; index < table_14_count; index++) {
        if (NuStrICmp((char *)(table_14 + index * 0x20), name) == 0) {
            return index;
        }
    }
    return -1;
}

u8 *EdRegistry::FindTable14Entry(char *name) {
    for (i32 index = 0; index < table_14_count; index++) {
        if (NuStrICmp((char *)(table_14 + index * 0x20), name) == 0) {
            return table_14 + index * 0x20;
        }
    }
    return NULL;
}

u8 *EdRegistry::GetTable14Entry(i32 index) {
    if (index >= 0 && index < table_14_count) {
        return table_14 + index * 0x20;
    }
    return NULL;
}

i32 EdRegistry::FindTable18Index(char *name) {
    for (i32 index = 0; index < table_18_count; index++) {
        if (NuStrICmp(*(char **)(table_18 + index * 0x54), name) == 0) {
            return index;
        }
    }
    return -1;
}

u8 *EdRegistry::FindTable18Entry(char *name) {
    for (i32 index = 0; index < table_18_count; index++) {
        if (NuStrICmp(*(char **)(table_18 + index * 0x10), name) == 0) {
            return table_18 + index * 0x10;
        }
    }
    return NULL;
}

u8 *EdRegistry::GetTable18Entry(i32 index) {
    if (index >= 0 && index < table_18_count) {
        return table_18 + index * 0x10;
    }
    return NULL;
}

i32 EdRegistry::FindTable1cIndex(char *name) {
    for (i32 index = 0; index < table_1c_count; index++) {
        if (NuStrICmp(*(char **)(table_1c + index * 0x28), name) == 0) {
            return index;
        }
    }
    return -1;
}

i32 EdRegistry::GetClassIndex(EdClass *object_class) {
    return object_class - (EdClass *)table_1c;
}

u8 *EdRegistry::FindTable1cEntry(char *name) {
    for (i32 index = 0; index < table_18_count; index++) {
        if (NuStrICmp(*(char **)(table_18 + index * 0x14 + 4), name) == 0) {
            return table_18 + index * 0x14;
        }
    }
    return NULL;
}

EdClass *EdRegistry::Unk_00799b70(i32 id) {
    return GetClass(id);
}

// saga: EdRegistry::ClassIFaceRender
void EdRegistry::ClassIFaceRender(i32 class_id, void *object, i32 flags) {
    EdClass *object_class = GetClass(class_id);
    if (object_class != NULL && object_class->object_interface != NULL) {
        ((EdClassRenderSlots *)object_class->object_interface)->Render(object, flags);
    }
}

void EdRegistry::Unk_00799bd0(EdClass *object_class, void *object, i32 flags) {
    if (object_class != NULL && object_class->object_interface != NULL) {
        ((EdClassRenderSlots *)object_class->object_interface)->Render(object, flags);
    }
}

void EdRegistry::Unk_00799c00(i32 class_id, void *object, i32 flags) {
    EdClass *object_class = GetClass(class_id);
    if (object_class != NULL && object_class->object_interface != NULL) {
        ((EdClassRenderSlots *)object_class->object_interface)->Unk_Slot14(object, flags);
    }
}

void EdRegistry::Unk_00799c40(EdClass *object_class, void *object, i32 flags) {
    if (object_class != NULL && object_class->object_interface != NULL) {
        ((EdClassRenderSlots *)object_class->object_interface)->Unk_Slot14(object, flags);
    }
}

void EdRegistry::AddNotifier(EdObjectNotifier *notifier) {
    if (notifier_count < notifier_cap) {
        notifiers[notifier_count] = notifier;
        notifier_count++;
    }
}

void EdRegistry::NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags) {
    for (i32 i = 0; i < notifier_count; i++) {
        notifiers[i]->NotifyCreateObject(object, object_class, source, index, context, flags);
    }
}

void EdRegistry::NotifyDefunctObject(void *object, EdClass *object_class, i32 flags) {
    for (i32 i = 0; i < notifier_count; i++) {
        notifiers[i]->NotifyDefunctObject(object, object_class, flags);
    }
}

inline void EdRegistry::NotifyReviveObject(void *object, EdClass *object_class, i32 flags) {
    for (i32 i = 0; i < notifier_count; i++) {
        notifiers[i]->NotifyReviveObject(object, object_class, flags);
    }
}

// saga: EdStreamIncludesMember
static i32 EdStreamIncludesMember(EdStream &stream, EdRef *member, i32 *class_mapping) {
    i32 result = 1;
    if (stream.flags & 0x400000) {
        if (member->attributes & 0x400000) {
            result = 0;
        }
    } else {
        if (member->attributes & 0x10000000) {
            result = 0;
        }
        if ((member->attributes & 0x80000000) && class_mapping != NULL && class_mapping[member->type_id] == -1) {
            result = 0;
        }
    }
    return result;
}

// Keeps EdStreamIncludesMember alive and static until its caller is in this
// file.
i32 Unk_InlineUser_00799da0(EdStream &stream, EdRef *members, i32 *class_mapping) {
    i32 count = 0;
    for (EdRef *member = members; member != NULL; member = member->next) {
        if (EdStreamIncludesMember(stream, member, class_mapping)) {
            count++;
        }
    }
    for (EdRef *member = members; member != NULL; member = member->next) {
        if (EdStreamIncludesMember(stream, member, class_mapping)) {
            count--;
        }
    }
    return count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
inline EditorSettings::EditorSettings() {
    cursor_radius = 1.0f;
    snap_terrain = 1;
}

class SpecialObject : public Placeable { // size 0x24
  public:
    u8 pad18[0x24 - 0x18];
    nuhspecial_s special; // 0x24
    virtual const char *GetName() const;
    virtual f32 GetRadius() const;
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void SetInitialTransform(const struct VuMtx *matrix);
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void SetCurrentTransform(const struct VuMtx *matrix);
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual void GetCurrentPosition(struct VuVec *out) const;
    virtual void SetCurrentPosition(const struct VuVec *position);
    virtual void Render(const struct VuMtx *matrix) const;
    virtual nuhspecial_s *GetSpecial();
    virtual i32 Exists();
    virtual i32 GetNumMtls();
    virtual void *GetMtl(i32 index);
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);
    virtual i32 GetCollision() const;
    virtual void SetCollision(i32 enabled);
};

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, i32 index);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void NuSpecialSetMtx(nuhspecial_s *sp, numtx_s *matrix);
void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *matrix);
void NuSpecialSetDrawPos(nuhspecial_s *sp, nuvec_s *position);
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

i32 NuSpecialExistsFn(nuhspecial_s *sp);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 NuSpecialNumMtls(nuhspecial_s *special);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

i32 SpecialObject::Exists() {
    return NuSpecialExistsFn(&special);
}

const char *SpecialObject::GetName() const {
    return NuSpecialGetName((nuhspecial_s *)&special);
}

i32 SpecialObject::GetNumMtls() {
    return NuSpecialNumMtls(&special);
}

void *SpecialObject::GetMtl(i32 index) {
    return NuSpecialGetMtl(&special, index);
}

i32 SpecialObject::GetVisibility() const {
    return NuSpecialGetVisibilityFn(const_cast<nuhspecial_s *>(&special));
}

void SpecialObject::SetVisibility(i32 visible) {
    NuSpecialSetVisibility(&special, visible);
}

i32 NuSpecialExistsFn(nuhspecial_s *sp);
void NuSpecialGetRadius(nuhspecial_s *sp, NUVEC *centre, f32 *radius);
i32 NuSpecialGetCollision(nuhspecial_s *sp);
void NuSpecialSetCollision(nuhspecial_s *sp, i32 on);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *matrix);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

i32 SpecialObject::GetCollision() const {
    return NuSpecialGetCollision(const_cast<nuhspecial_s *>(&special)) != 0;
}

void SpecialObject::SetCollision(i32 enabled) {
    NuSpecialSetCollision(const_cast<nuhspecial_s *>(&special), enabled);
}

f32 SpecialObject::GetRadius() const {
    f32 radius = 1.0f;
    f32 centre[3];
    nuhspecial_s *sp = const_cast<nuhspecial_s *>(&special);
    if (NuSpecialExistsFn(sp)) {
        NuSpecialGetRadius(sp, (NUVEC *)centre, &radius);
    }
    return radius;
}

void SpecialObject::GetInitialTransform(VuMtx *out) const {
    *(numtx_s *)out = *NuSpecialGetMtx((nuhspecial_s *)&special);
}

void SpecialObject::SetInitialTransform(const VuMtx *matrix) {
    NuSpecialSetMtx(&special, (numtx_s *)matrix);
}

void SpecialObject::GetCurrentTransform(VuMtx *out) const {
    *(numtx_s *)out = *NuSpecialGetDrawMtx((nuhspecial_s *)&special);
}

void SpecialObject::SetCurrentTransform(const VuMtx *matrix) {
    NuSpecialSetDrawMtx(&special, (numtx_s *)matrix);
}

void SpecialObject::GetInitialPosition(VuVec *out) const {
    *(nuvec_s *)out = *NuSpecialGetPos((nuhspecial_s *)&special);
}

void SpecialObject::SetInitialPosition(const VuVec *) {
}

void SpecialObject::GetCurrentPosition(VuVec *out) const {
    *(nuvec_s *)out = *NuSpecialGetDrawPos((nuhspecial_s *)&special);
}

void SpecialObject::SetCurrentPosition(const VuVec *position) {
    NuSpecialSetDrawPos(&special, (nuvec_s *)position);
}

void SpecialObject::Render(const VuMtx *matrix) const {
    if (matrix != NULL) {
        NuSpecialDrawAt((nuhspecial_s *)&special, (numtx_s *)matrix);
    } else {
        NuSpecialDrawAt((nuhspecial_s *)&special, NuSpecialGetDrawMtx((nuhspecial_s *)&special));
    }
}

struct EdVec4 {
    f32 x, y, z, w;
};

static inline void EdCopyVec4(EdVec4 &dst, const EdVec4 &src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.w = src.w;
}

// TCS layout, from saga-pc editor/edlevelall.cpp; the vtable here shows LB1's
// GetInitialTransform/GetCurrentTransform copy into the caller's buffer
// instead of returning a pointer.
class SceneInstance : public SpecialObject { // size 0xd0
  public:
    u32 unknown_30[4];                               // 0x30
    __declspec(align(16)) f32 initial_transform[16]; // 0x40

    union {
        f32 m[16]; // 0x80

        struct {
            f32 pad[12];
            EdVec4 translation; // 0xb0: the translation row
        };
    } current_transform;

    i32 visibility; // 0xc0

    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void SetInitialTransform(const struct VuMtx *matrix);
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void SetCurrentTransform(const struct VuMtx *matrix);
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual void GetCurrentPosition(struct VuVec *out) const;
    virtual void SetCurrentPosition(const struct VuVec *position);
    virtual void Render(const struct VuMtx *matrix) const;
    void Unk_0079a210(i32, i32);
    void Unk_00994f90(i32, i32);
};

struct Unk0079a230View {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58(i32);
    void Unk_0079a230(i32);
};

i32 SceneInstance::GetVisibility() const {
    return visibility;
}

void SceneInstance::SetVisibility(i32 visible) {
    visibility = visible;
}

void SceneInstance::GetInitialTransform(VuMtx *out) const {
    NuMtxCopyInline((f32 *)out, const_cast<f32 *>(initial_transform));
}

void SceneInstance::SetInitialTransform(const VuMtx *matrix) {
    NuMtxCopyInline(initial_transform, (f32 *)matrix);
}

void SceneInstance::GetCurrentTransform(VuMtx *out) const {
    NuMtxCopyInline((f32 *)out, const_cast<f32 *>(current_transform.m));
}

void SceneInstance::SetCurrentTransform(const VuMtx *matrix) {
    NuMtxCopyInline(current_transform.m, (f32 *)matrix);
}

void SceneInstance::GetCurrentPosition(VuVec *out) const {
    __declspec(align(16)) EdVec4 position;
    EdCopyVec4(position, (*(EdVec4 *)&current_transform));
    EdCopyVec4(*(EdVec4 *)out, position);
}

void SceneInstance::SetCurrentPosition(const VuVec *position) {
    EdCopyVec4((*(EdVec4 *)&current_transform), *(const EdVec4 *)position);
    (*(EdVec4 *)&current_transform).w = 1.0f;
}

void SceneInstance::Render(const VuMtx *) const {
    NuSpecialDrawAt(const_cast<nuhspecial_s *>(&special), (numtx_s *)current_transform.m);
}

void SceneInstance::Unk_0079a210(i32, i32) {
}

void SceneInstance::Unk_00994f90(i32, i32) {
}

void Unk0079a230View::Unk_0079a230(i32 a) {
    v58(a);
}

struct Unk0079a240View {
    u8 unknown_00[0x10];
    char name[1]; // 0x10
    void Unk_00994ff0(const char *text);
};

void Unk0079a240View::Unk_00994ff0(const char *text) {
    if (text != NULL) {
        NuStrCpy(name, text);
    }
}

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct __declspec(align(16)) VuVec { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
#ifdef __cplusplus
    VuVec() {
    }

    VuVec &operator=(const VuVec &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;
    f32 Dot(const VuVec &other) const;
    VuVec operator+(const VuVec &other) const;
    VuVec operator-(const VuVec &other) const;
    VuVec operator*(f32 scale) const;
#endif
};

static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
}

static inline void VuVecAdd(VuVec &sum, const VuVec &a, const VuVec &b) {
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
}

static inline void VuVecScale(VuVec &product, const VuVec &a, f32 scale) {
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
}

static inline void VuVecSub(VuVec &difference, const VuVec &a, const VuVec &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

inline VuVec &VuVec::operator=(const VuVec &other) {
    VuVecCopy(*this, other);
    return *this;
}

inline VuVec VuVec::operator+(const VuVec &other) const {
    VuVec sum;
    VuVecAdd(sum, *this, other);
    return sum;
}

inline VuVec VuVec::operator-(const VuVec &other) const {
    VuVec difference;
    VuVecSub(difference, *this, other);
    return difference;
}

inline VuVec VuVec::operator*(f32 scale) const {
    VuVec product;
    VuVecScale(product, *this, scale);
    return product;
}

extern i32 bezierline_depth;

f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end, VuVec &second_control);

f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end, VuVec &second_control);

// from saga-pc editor/edlevelall.cpp
f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end, VuVec &second_control, f32 t) {
    __declspec(align(16)) VuVec points[6];
    VuVecCopy(points[0], first_control * t + second_control * (1.0f - t));
    VuVecCopy(points[1], start * t + first_control * (1.0f - t));
    VuVecCopy(points[2], second_control * t + end * (1.0f - t));
    VuVecCopy(points[3], points[1] * t + points[0] * (1.0f - t));
    VuVecCopy(points[4], points[0] * t + points[2] * (1.0f - t));
    VuVecCopy(points[5], points[3] * t + points[4] * (1.0f - t));
    return BezierLineLength(start, points[1], points[5], points[3]);
}

// from saga-pc editor/edlevelall.cpp
i32 BezierLinePos(VuVec &result, VuVec &start, VuVec &first_control, VuVec &end, VuVec &second_control, f32 distance) {
    f32 t = 0.5f;
    f32 step = 0.25f;
    VuVec points[6];
    for (i32 count = 0; count < 256; count++) {
        VuVecCopy(points[0], first_control * t + second_control * (1.0f - t));
        VuVecCopy(points[1], start * t + first_control * (1.0f - t));
        VuVecCopy(points[2], second_control * t + end * (1.0f - t));
        VuVecCopy(points[3], points[1] * t + points[0] * (1.0f - t));
        VuVecCopy(points[4], points[0] * t + points[2] * (1.0f - t));
        VuVecCopy(points[5], points[3] * t + points[4] * (1.0f - t));
        points[5].w = 1.0f;
        f32 length = BezierLineLength(start, points[1], points[5], points[3]);
        f32 difference = distance - length;
        if (difference < 0.0f) {
            difference = -difference;
        }
        if (!(difference > BezierLineTolerance)) {
            break;
        }
        if (distance < length) {
            t += step;
        } else {
            t -= step;
        }
        step *= 0.5;
    }
    result.x = points[5].x;
    result.y = points[5].y;
    result.z = points[5].z;
    result.w = points[5].w;
    return 1;
}

// from saga-pc editor/edlevelall.cpp
void BezierLineEval(VuVec &result, VuVec &start, VuVec &first_control, VuVec &end, VuVec &second_control, f32 along) {
    f32 squared = along * along;
    f32 complement = 1.0f - along;
    f32 complement_squared = complement * complement;
    f32 start_weight = complement_squared * complement;
    f32 first_weight = (along * 3.0) * complement_squared;
    f32 second_weight = (3.0 * squared) * complement;
    f32 end_weight = squared * along;
    __declspec(align(16)) VuVec point =
        start * start_weight + first_control * first_weight + second_control * second_weight + end * end_weight;
    result.x = point.x;
    result.y = point.y;
    result.z = point.z;
    result.w = point.w;
}

extern ChainOwnerB *g_unk02a125cc;

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
  public:
    virtual ~SplinePointBlock() {
        if (points != NULL) {
            g_unk02a125cc->Release(points, capacity << 4, 0);
        }
    }

    static void operator delete(void *memory) {
        ChainOwnerB *pool = g_unk02a125cc;
        pool->Unlink((char *)memory, 0x20);
        *(ChainNodeB **)memory = pool->bucket[0];
        pool->bucket[0] = (ChainNodeB *)memory;
        pool->count += 1;
        pool->bucket_count[0] += 1;
    }

    i32 capacity;       // 0x0c
    i32 point_count;    // 0x10
    ChainNodeB *points; // 0x14
};

// The class writes it inline; Unk_InlineUser_0079b0c0 keeps the out-of-line
// copy alive.
void Unk_InlineUser_0079b0c0(SplinePointBlock *block) {
    block->SplinePointBlock::~SplinePointBlock();
}

void EdInputStream::Unk_00996370(i32, i32) {
}

i32 EdInputStream::Unk_0079b130(i32, i32, i32) {
    return 0;
}

// from lij1 gameapi/edtools/unk_0076ee00.cpp
#include <stdio.h>
#include <stdlib.h>
struct nugscn_s;
struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_sLij1 {
    nugscn_s *scene;      // 0x0
    nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_sLij1 NUHSPECIALLij1;

class EdStreamLij1 { // size 0x20
  public:
    EdStreamLij1();

    EdStreamLij1(MemoryBuffer *buffer, MemoryBuffer *secondary) {
        memory_buffer = buffer;
        secondary_buffer = secondary;
        mode = 0;
        swap_endianness = 0;
        flags = 0;
    }

    virtual ~EdStreamLij1() {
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
    i32 SerialiseU8(u8 &value);
    i32 SerialiseI32(i32 &value);

    EdStreamLij1(MemoryBuffer *buffer);
    i32 GetMode();
    i32 HasFlags(i32 mask);
    void SetMemoryBuffer(MemoryBuffer *buffer);
    i32 SerialiseInt32(i32 &value);
    i32 SerialiseByte(u8 &value);

    i32 version;                    // 0x04
    i32 mode;                       // 0x08
    i32 swap_endianness;            // 0x0c
    i32 led_file;                   // 0x10
    MemoryBuffer *memory_buffer;    // 0x14
    MemoryBuffer *secondary_buffer; // 0x18
    i32 flags;                      // 0x1c
};

void SerialiseString(EdStreamLij1 &stream, void *data, i32 count);
int NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, int);
typedef i32 (*NuSpecialFind_fn)(nugscn_s *scene, nuhspecial_sLij1 *dest, char *name, i32 flags);
char *NuSpecialGetName(struct nuhspecial_s *);
typedef char *(*NuSpecialGetName_fn)(nuhspecial_sLij1 *sp);

struct Unk_0076ece0_SceneSlot {
    nugscn_s *scene;     // 0x0
    u8 unknown_04[0xa4]; // 0x4
    u8 pada8[0x3c];
};

extern i32 g_unk0109c33c;
extern Unk_0076ece0_SceneSlot g_unk0109c410[32];

static inline nugscn_s *Unk_0076ece0_GetScene(i32 index) {
    if ((u32)index <= 119) {
        return g_unk0109c410[index].scene;
    }
    return NULL;
}

void FUN_00996c80(EdStreamLij1 &stream, void *data, i32) {
    nuhspecial_sLij1 *special = static_cast<nuhspecial_sLij1 *>(data);
    if (stream.mode == 2) {
        char *name = ((NuSpecialGetName_fn)NuSpecialGetName)(special);
        stream.SerialiseString(name, 0);
    }
    if (stream.mode == 1) {
        char name[128];
        stream.SerialiseString(name, 128);
        ((NuSpecialFind_fn)NuSpecialFind)(NULL, special, name, 0);
        for (i32 index = 0; index < g_unk0109c33c; index++) {
            if (((NuSpecialFind_fn)NuSpecialFind)(Unk_0076ece0_GetScene(index), special, name, 0)) {
                break;
            }
        }
    }
}

EdStream::EdStream() {
    memory_buffer = NULL;
    secondary_buffer = NULL;
    version = 6;
    mode = 0;
    swap_endianness = 0;
    flags = 0;
}

EdStream::EdStream(MemoryBuffer *buffer) {
    memory_buffer = buffer;
    secondary_buffer = NULL;
    version = 6;
    mode = 0;
    swap_endianness = 0;
    flags = 0;
}

inline EdStream::EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
    memory_buffer = buffer;
    secondary_buffer = secondary;
    version = 6;
    mode = 0;
    swap_endianness = 0;
    flags = 0;
}

// from saga-pc editor/edlevelall.cpp
i32 EdInputStream::SerialiseString(char **text, i32 count) {
    if (*text != NULL) {
        return SerialiseString(*text, count);
    }
    return SerialiseString(text);
}

// TCS layout, from saga-pc editor/edlevelall.h
class EdOutputStream : public EdStream {
  public:
    EdOutputStream();

    virtual ~EdOutputStream() {
    }

    virtual i32 SerialiseString(char *text, i32 count);
    virtual i32 SerialiseString(char **text);
    virtual i32 SerialiseString(char **text, i32 count);
};

// from saga-pc editor/edlevelall.cpp
i32 EdOutputStream::SerialiseString(char **text) {
    return SerialiseString(*text, 0);
}

// from saga-pc editor/edlevelall.cpp; the two incoming arg slots are reused
// by the tail call, so this is 6 bytes longer than the one-arg override.
i32 EdOutputStream::SerialiseString(char **text, i32) {
    return SerialiseString(*text, 0);
}

i64 NuFileSeek(i32 file, i64 offset, i32 whence);
i32 NuFileRead(i32 file, void *buffer, i32 size);
i32 NuFileWrite(i32 file, void *data, i32 size);
extern "C" void EdFileSwapEndianess16(void *value);
extern "C" void EdFileSwapEndianess32(void *value);

struct EdFileBlockUnk { // size 0xc
    i32 position;
    i32 size;
    i32 name_offset;
};

struct EdFileBlockStackUnk {
    EdFileBlockUnk items[8]; // 0x0
    i32 count;               // 0x60
    EdFileBlockStackUnk();
};

struct Unk_0079bbc0_Stack {
    i32 items[8]; // 0x0
    i32 count;    // 0x20
    Unk_0079bbc0_Stack();
    void Push(i32 item);
    i32 Pop();
};

class EdFileInputStream : public EdInputStream {
  public:
    EdFileBlockStackUnk blocks;   // 0x24
    char block_names[0x100];      // 0x88
    i32 name_length;              // 0x188
    EdFileBlockUnk pending_block; // 0x18c
    i32 pending;                  // 0x198
    i32 file;                     // 0x19c
    EdFileInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary);
    virtual i32 Eat(i32 size, i32 count);
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
    virtual char const *BeginBlock(char const *name);
    virtual void EndBlock();
};

i32 EdFileInputStream::Eat(i32 size, i32 count) {
    // NOLINTNEXTLINE(bugprone-misplaced-widening-cast)
    return (i32)NuFileSeek(file, (i64)(size * count), 1);
}

class EdFileOutputStream : public EdOutputStream {
  public:
    Unk_0079bbc0_Stack block_positions; // 0x24
    i32 file;                           // 0x48
    EdFileOutputStream();

    virtual ~EdFileOutputStream() {
    }

    virtual i32 Eat(i32 size, i32 count);
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
    virtual char const *BeginBlock(char const *name);
    virtual void EndBlock();
};

// from saga-pc editor/edlevelall.cpp
i32 EdFileInputStream::SerialiseBuffer(void *data, i32 size, i32 count) {
    i32 result;
    u8 *cursor;
    i32 i;
    result = NuFileRead(file, data, size * count);
    if (swap_endianness && size > 1) {
        cursor = (u8 *)data;
        for (i = 0; i < count; i++) {
            switch (size) {
                case 2:
                    EdFileSwapEndianess16(cursor);
                    break;
                case 4:
                    EdFileSwapEndianess32(cursor);
                    break;
            }
            cursor += size;
        }
    }
    return result;
}

// from saga-pc editor/edlevelall.cpp
i32 EdFileOutputStream::Eat(i32, i32) {
    return 0;
}

i32 EdFileOutputStream::SerialiseBuffer(void *data, i32 size, i32 count) {
    i32 result;
    u8 *cursor;
    i32 i;
    if (swap_endianness && size > 1) {
        cursor = (u8 *)data;
        for (i = 0; i < count; i++) {
            switch (size) {
                case 2:
                    EdFileSwapEndianess16(cursor);
                    break;
                case 4:
                    EdFileSwapEndianess32(cursor);
                    break;
            }
            cursor += size;
        }
    }
    result = NuFileWrite(file, data, size * count);
    if (swap_endianness && size > 1) {
        cursor = (u8 *)data;
        for (i = 0; i < count; i++) {
            switch (size) {
                case 2:
                    EdFileSwapEndianess16(cursor);
                    break;
                case 4:
                    EdFileSwapEndianess32(cursor);
                    break;
            }
            cursor += size;
        }
    }
    return result;
}

extern "C" f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);
extern i32 g_unk02a12610;

// from saga-pc editor/edlevelall.cpp
f32 LineToPointDistance(VuVec &origin, VuVec &direction, VuVec &point, VuVec *closest) {
    f32 length = NuFsqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    f32 inverse_length = 1.0f / length;
    VuVec normal;
    __declspec(align(16)) VuVec offset;
    f32 projection;
    f32 distance;
    normal.x = direction.x * inverse_length;
    normal.y = direction.y * inverse_length;
    normal.z = direction.z * inverse_length;
    offset.x = point.x - origin.x;
    offset.y = point.y - origin.y;
    offset.z = point.z - origin.z;
    projection = offset.x * normal.x + offset.y * normal.y + offset.z * normal.z;
    if (projection <= 0.0f) {
        normal.x = origin.x;
        normal.y = origin.y;
        normal.z = origin.z;
        normal.w = origin.w;
    } else {
        if (projection >= length) {
            offset.x = origin.x + direction.x;
            offset.y = origin.y + direction.y;
            offset.z = origin.z + direction.z;
        } else {
            normal.x *= projection;
            normal.y *= projection;
            normal.z *= projection;
            offset.x = origin.x + normal.x;
            offset.y = origin.y + normal.y;
            offset.z = origin.z + normal.z;
        }
        normal.x = offset.x;
        normal.y = offset.y;
        normal.z = offset.z;
        normal.w = offset.w;
    }
    offset.x = normal.x - point.x;
    offset.y = normal.y - point.y;
    offset.z = normal.z - point.z;
    distance = NuFsqrt(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    if (closest != NULL) {
        closest->x = normal.x;
        closest->y = normal.y;
        closest->z = normal.z;
        closest->w = normal.w;
    }
    return distance;
}

// from saga-pc editor/edlevelall.cpp
f32 LineToPlaneDistance(VuVec &origin, VuVec &direction, VuVec &plane) {
    __declspec(align(16)) VuVec end;
    f32 dot;
    f32 start_distance;
    f32 end_distance;
    end.x = origin.x + direction.x;
    end.y = direction.y + origin.y;
    end.z = direction.z + origin.z;
    dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
    start_distance = dot + plane.w;
    dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
    end_distance = dot + plane.w;
    if (start_distance < 0.0f && end_distance < 0.0f) {
        return start_distance > end_distance ? start_distance : end_distance;
    }
    if (start_distance > 0.0f && end_distance > 0.0f) {
        return start_distance < end_distance ? start_distance : end_distance;
    }
    return 0.0f;
}

// from saga-pc editor/edlevelall.cpp
i32 LineToPlaneIntersecion(VuVec &origin, VuVec &direction, VuVec &plane, VuVec *intersection) {
    __declspec(align(16)) VuVec end;
    f32 dot;
    f32 start_distance;
    f32 end_distance;
    end.x = origin.x + direction.x;
    end.y = origin.y + direction.y;
    end.z = origin.z + direction.z;
    dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
    start_distance = dot + plane.w;
    dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
    end_distance = dot + plane.w;
    if (start_distance * end_distance < 0.0) {
        if (intersection != NULL) {
            f32 t = -start_distance / (end_distance - start_distance);
            end.x = direction.x * t;
            end.y = direction.y * t;
            end.z = direction.z * t;
            intersection->x = end.x;
            intersection->y = end.y;
            intersection->z = end.z;
            intersection->w = end.w;
            intersection->x += origin.x;
            intersection->y += origin.y;
            intersection->z += origin.z;
        }
        return 1;
    }
    return 0;
}

// TCS layout, from saga-pc editor/edlevelall.h

static inline f32 VuFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

static inline f32 VuVecDot(const VuVec &a, const VuVec &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline f32 VuVecLengthSq(const VuVec &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

EdFileBlockStackUnk::EdFileBlockStackUnk() {
    EdFileBlockStackUnk *stack = this;
    if (stack != NULL) {
        stack->count = 0;
    }
}

struct Unk_0079bb10_s {
    u8 unk_00[0x60];
    i32 value; // 0x60
    i32 Get();
};

i32 Unk_0079bb10_s::Get() {
    return value;
}

struct Unk_0079bb20_Block { // size 0xc
    i32 position;
    i32 size;
    i32 name_offset;
};

struct Unk_0079bb20_s {
    Unk_0079bb20_Block items[8]; // 0x0
    i32 count;                   // 0x60
    void Push(Unk_0079bb20_Block item);
    Unk_0079bb20_Block Pop();
    Unk_0079bb20_Block *Top();
};

void Unk_0079bb20_s::Push(Unk_0079bb20_Block item) {
    if (count < 8) {
        items[count++] = item;
    }
}

Unk_0079bb20_Block Unk_0079bb20_s::Pop() {
    return items[--count];
}

Unk_0079bb20_Block *Unk_0079bb20_s::Top() {
    return &items[count - 1];
}

Unk_0079bbc0_Stack::Unk_0079bbc0_Stack() {
    Unk_0079bbc0_Stack *stack = this;
    if (stack != NULL) {
        stack->count = 0;
    }
}

void Unk_0079bbc0_Stack::Push(i32 item) {
    if (count < 8) {
        items[count++] = item;
    }
}

i32 Unk_0079bbc0_Stack::Pop() {
    return items[--count];
}

struct Unk_0079bbd0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bbd0_s::Get() {
    return value;
}

struct Unk_0079bbe0_Link {
    i32 unk_00;                  // 0x0
    Unk_0079bbe0_Link *next;     // 0x4
    Unk_0079bbe0_Link *previous; // 0x8
};

struct Unk_0079bbe0_List {
    Unk_0079bbe0_Link *first; // 0x0
    Unk_0079bbe0_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079bbe0_Link *entry, Unk_0079bbe0_Link *position);
};

// saga: CSList<T>::InsertAfter
void Unk_0079bbe0_List::InsertAfter(Unk_0079bbe0_Link *entry, Unk_0079bbe0_Link *position) {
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

// Clears a list link's pointers; the original keeps a null check on `this`.
struct Unk_0079bc50_Link {
    Unk_0079bc50_Link *next;     // 0x0
    Unk_0079bc50_Link *previous; // 0x4
    Unk_0079bc50_Link *Construct();
};

Unk_0079bc50_Link *Unk_0079bc50_Link::Construct() {
    Unk_0079bc50_Link *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
    return link;
}

struct Unk_0079bc70_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bc70_s::Get() {
    return value;
}

struct Unk_0079bc80_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bc80_s::Get() {
    return value;
}

struct Unk_0079bc90_Link {
    Unk_0079bc90_Link *next;     // 0x0
    Unk_0079bc90_Link *previous; // 0x4
};

struct Unk_0079bc90_List {
    Unk_0079bc90_Link *first; // 0x0
    Unk_0079bc90_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079bc90_Link *entry, Unk_0079bc90_Link *position);
};

struct Unk_0079bcf0_Link {
    Unk_0079bcf0_Link *next;     // 0x0
    Unk_0079bcf0_Link *previous; // 0x4
    Unk_0079bcf0_Link *Construct();
};

Unk_0079bcf0_Link *Unk_0079bcf0_Link::Construct() {
    Unk_0079bcf0_Link *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
    return link;
}

struct Unk_0079bd10_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079bd10_s();
};

Unk_0079bd10_s::Unk_0079bd10_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079bd20_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bd20_s::Get() {
    return value;
}

struct Unk_0079bd90_Link {
    Unk_0079bd90_Link *next;     // 0x0
    Unk_0079bd90_Link *previous; // 0x4
};

struct Unk_0079bd90_List {
    Unk_0079bd90_Link *first; // 0x0
    Unk_0079bd90_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079bd90_Link *entry, Unk_0079bd90_Link *position);
    void Remove(Unk_0079bd90_Link *entry);
};

// saga: CSList<T>::InsertAfter
void Unk_0079bd90_List::InsertAfter(Unk_0079bd90_Link *entry, Unk_0079bd90_Link *position) {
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

// saga: CSList<T>::Remove
void Unk_0079bd90_List::Remove(Unk_0079bd90_Link *entry) {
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

struct Unk_0079bdd0_Link {
    Unk_0079bdd0_Link *next;     // 0x0
    Unk_0079bdd0_Link *previous; // 0x4
    Unk_0079bdd0_Link *Construct();
};

Unk_0079bdd0_Link *Unk_0079bdd0_Link::Construct() {
    Unk_0079bdd0_Link *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
    return link;
}

struct Unk_0079bdf0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079bdf0_s();
};

Unk_0079bdf0_s::Unk_0079bdf0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079be00_Link {
    Unk_0079be00_Link *next;     // 0x0
    Unk_0079be00_Link *previous; // 0x4
};

struct Unk_0079be00_List {
    Unk_0079be00_Link *first; // 0x0
    Unk_0079be00_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079be00_Link *entry, Unk_0079be00_Link *position);
};

// saga: CSList<T>::InsertAfter
void Unk_0079be00_List::InsertAfter(Unk_0079be00_Link *entry, Unk_0079be00_Link *position) {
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

struct Unk_0079be60_Link {
    Unk_0079be60_Link *next;     // 0x0
    Unk_0079be60_Link *previous; // 0x4
    Unk_0079be60_Link *Construct();
};

Unk_0079be60_Link *Unk_0079be60_Link::Construct() {
    Unk_0079be60_Link *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
    return link;
}

struct Unk_0079be80_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079be80_s::Get() {
    return value;
}

struct Unk_0079bec0_Stack {
    i32 items[16]; // 0x0
    i32 count;     // 0x40
    Unk_0079bec0_Stack();
    void Push(i32 value);
    i32 Pop();
    i32 *Top();
};

Unk_0079bec0_Stack::Unk_0079bec0_Stack() {
    Unk_0079bec0_Stack *stack = this;
    if (stack != NULL) {
        stack->count = 0;
    }
}

void Unk_0079bec0_Stack::Push(i32 value) {
    if (count < 16) {
        items[count] = value;
        count++;
    }
}

i32 Unk_0079bec0_Stack::Pop() {
    return items[--count];
}

i32 *Unk_0079bec0_Stack::Top() {
    return &items[count - 1];
}

struct Unk_0079bee0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bee0_s::Get() {
    return value;
}

struct Unk_0079bef0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bef0_s::Get() {
    return value;
}

struct Unk_0079bf00_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079bf00_s();
};

Unk_0079bf00_s::Unk_0079bf00_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079bf10_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bf10_s::Get() {
    return value;
}

struct Unk_0079bf20_Link {
    i32 unk_00;                  // 0x0
    Unk_0079bf20_Link *next;     // 0x4
    Unk_0079bf20_Link *previous; // 0x8
};

struct Unk_0079bf20_List {
    Unk_0079bf20_Link *first; // 0x0
    Unk_0079bf20_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079bf20_Link *entry, Unk_0079bf20_Link *position);
};

// saga: CSList<T>::InsertAfter
void Unk_0079bf20_List::InsertAfter(Unk_0079bf20_Link *entry, Unk_0079bf20_Link *position) {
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

struct Unk_0079bf90_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

i32 Unk_0079bf90_s::Get() {
    return value;
}

struct Unk_0079bfa0_s {
    Unk_0079bfa0_s *next;     // 0x0
    Unk_0079bfa0_s *previous; // 0x4
    Unk_0079bfa0_s();
};

// saga: CSListLink<T>::CSListLink
Unk_0079bfa0_s::Unk_0079bfa0_s() {
    Unk_0079bfa0_s *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
}

struct Unk_0079bfc0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bfc0_s::Get() {
    return value;
}

struct Unk_0079bfd0_s {
    Unk_0079bfd0_s *next;     // 0x0
    Unk_0079bfd0_s *previous; // 0x4
    Unk_0079bfd0_s();
};

// saga: CSListLink<T>::CSListLink
Unk_0079bfd0_s::Unk_0079bfd0_s() {
    Unk_0079bfd0_s *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
}

struct Unk_0079bff0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079bff0_s::Get() {
    return value;
}

struct Unk_0079c000_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079c000_s();
};

Unk_0079c000_s::Unk_0079c000_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079c010_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079c010_s::Get() {
    return value;
}

struct Unk_0079c0e0_s {
    Unk_0079c0e0_s *next;     // 0x0
    Unk_0079c0e0_s *previous; // 0x4
    Unk_0079c0e0_s();
};

struct Unk_0079c100_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_0079c090_Link {
    void *unknown_00;            // 0x0
    Unk_0079c090_Link *next;     // 0x4
    Unk_0079c090_Link *previous; // 0x8
};

struct Unk_0079c090_List {
    Unk_0079c090_Link *first; // 0x0
    Unk_0079c090_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079c090_Link *entry, Unk_0079c090_Link *position);
    void Remove(Unk_0079c090_Link *entry);
};

// saga: CSList<T>::InsertAfter
void Unk_0079c090_List::InsertAfter(Unk_0079c090_Link *entry, Unk_0079c090_Link *position) {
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

// saga: CSList<T>::Remove
void Unk_0079c090_List::Remove(Unk_0079c090_Link *entry) {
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

// saga: CSListLink<T>::CSListLink
Unk_0079c0e0_s::Unk_0079c0e0_s() {
    Unk_0079c0e0_s *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
}

i32 Unk_0079c100_s::Get() {
    return value;
}

struct Unk_0079c110_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

i32 Unk_0079c110_s::Get() {
    return value;
}

struct Unk_0079c120_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079c120_s();
};

Unk_0079c120_s::Unk_0079c120_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079c130_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079c130_s::Get() {
    return value;
}

struct Unk_0079c140_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

i32 Unk_0079c140_s::Get() {
    return value;
}

struct Unk_0079c200_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

struct Unk_0079c1c0_Link {
    Unk_0079c1c0_Link *next;     // 0x0
    Unk_0079c1c0_Link *previous; // 0x4
};

struct Unk_0079c1c0_List {
    Unk_0079c1c0_Link *first; // 0x0
    Unk_0079c1c0_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079c1c0_Link *entry, Unk_0079c1c0_Link *position);
    void Remove(Unk_0079c1c0_Link *entry);
    void Clear();
};

void Unk_0079c1c0_List::Clear() {
    last = NULL;
    first = NULL;
    count = 0;
}

// saga: CSList<T>::InsertAfter
void Unk_0079c1c0_List::InsertAfter(Unk_0079c1c0_Link *entry, Unk_0079c1c0_Link *position) {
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

// saga: CSList<T>::Remove
void Unk_0079c1c0_List::Remove(Unk_0079c1c0_Link *entry) {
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

i32 Unk_0079c200_s::Get() {
    return value;
}

struct Unk_0079c210_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079c210_s();
};

Unk_0079c210_s::Unk_0079c210_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079c220_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079c220_s::Get() {
    return value;
}

struct Unk_0079c300_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

struct Unk_0079c2b0_Link {
    u8 unknown_00[0x18];
    Unk_0079c2b0_Link *next;     // 0x18
    Unk_0079c2b0_Link *previous; // 0x1c
};

struct Unk_0079c2b0_List {
    Unk_0079c2b0_Link *first; // 0x0
    Unk_0079c2b0_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079c2b0_Link *entry, Unk_0079c2b0_Link *position);
    void Remove(Unk_0079c2b0_Link *entry);
    void Clear();
};

void Unk_0079c2b0_List::Clear() {
    last = NULL;
    first = NULL;
    count = 0;
}

// saga: CSList<T>::InsertAfter
void Unk_0079c2b0_List::InsertAfter(Unk_0079c2b0_Link *entry, Unk_0079c2b0_Link *position) {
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

// saga: CSList<T>::Remove
void Unk_0079c2b0_List::Remove(Unk_0079c2b0_Link *entry) {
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

i32 Unk_0079c300_s::Get() {
    return value;
}

struct Unk_0079c310_s {
    Unk_0079c310_s *next;     // 0x0
    Unk_0079c310_s *previous; // 0x4
    Unk_0079c310_s();
};

// saga: CSListLink<T>::CSListLink
Unk_0079c310_s::Unk_0079c310_s() {
    Unk_0079c310_s *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
}

struct Unk_0079c330_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079c330_s::Get() {
    return value;
}

struct Unk_0079c340_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079c340_s();
};

Unk_0079c340_s::Unk_0079c340_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079c350_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079c350_s::Get() {
    return value;
}

struct Unk_0079c360_Link {
    i32 unk_00;                  // 0x0
    Unk_0079c360_Link *next;     // 0x4
    Unk_0079c360_Link *previous; // 0x8
};

struct Unk_0079c360_List {
    Unk_0079c360_Link *first; // 0x0
    Unk_0079c360_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079c360_Link *entry, Unk_0079c360_Link *position);
};

// saga: CSList<T>::InsertAfter
void Unk_0079c360_List::InsertAfter(Unk_0079c360_Link *entry, Unk_0079c360_Link *position) {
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

struct Unk_0079c3f0_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_0079c3d0_s {
    Unk_0079c3d0_s *next;     // 0x0
    Unk_0079c3d0_s *previous; // 0x4
    Unk_0079c3d0_s();
};

// saga: CSListLink<T>::CSListLink
Unk_0079c3d0_s::Unk_0079c3d0_s() {
    Unk_0079c3d0_s *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
}

i32 Unk_0079c3f0_s::Get() {
    return value;
}

struct Unk_0079c400_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079c400_s();
};

Unk_0079c400_s::Unk_0079c400_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_0079c410_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079c410_s::Get() {
    return value;
}

struct Unk_0079c4a0_Link {
    u8 unknown_00[0x2c];
    Unk_0079c4a0_Link *next;     // 0x2c
    Unk_0079c4a0_Link *previous; // 0x30
};

struct Unk_0079c4a0_List {
    Unk_0079c4a0_Link *first; // 0x0
    Unk_0079c4a0_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079c4a0_Link *entry, Unk_0079c4a0_Link *position);
    void Remove(Unk_0079c4a0_Link *entry);
    void Clear();
};

void Unk_0079c4a0_List::Clear() {
    last = NULL;
    first = NULL;
    count = 0;
}

// saga: CSList<T>::InsertAfter
void Unk_0079c4a0_List::InsertAfter(Unk_0079c4a0_Link *entry, Unk_0079c4a0_Link *position) {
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

// saga: CSList<T>::Remove
void Unk_0079c4a0_List::Remove(Unk_0079c4a0_Link *entry) {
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

struct Unk_0079c4f0_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

i32 Unk_0079c4f0_s::Get() {
    return value;
}

struct Unk_0079c500_s {
    Unk_0079c500_s *next;     // 0x0
    Unk_0079c500_s *previous; // 0x4
    Unk_0079c500_s();
};

// saga: CSListLink<T>::CSListLink
Unk_0079c500_s::Unk_0079c500_s() {
    Unk_0079c500_s *link = this;
    if (link != NULL) {
        link->next = NULL;
        link->previous = NULL;
    }
}

struct Unk_0079c520_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0079c520_s::Get() {
    return value;
}

// Fixed-size serialisers: each passes one value's size to SerialiseBuffer.
class EdStreamValueView : public EdStream {
  public:
    void Unk_0079c530(void *value);
    void Unk_0079c550(void *value);
    void Unk_0079c570(void *value);
    void Unk_0079c590(void *value);
    void Unk_0079c5b0(void *value);
    void Unk_0079c5d0(void *value);
};

void EdStreamValueView::Unk_0079c530(void *value) {
    SerialiseBuffer(value, 4, 1);
}

void EdStreamValueView::Unk_0079c550(void *value) {
    SerialiseBuffer(value, 1, 1);
}

void EdStreamValueView::Unk_0079c570(void *value) {
    SerialiseBuffer(value, 2, 1);
}

void EdStreamValueView::Unk_0079c590(void *value) {
    SerialiseBuffer(value, 8, 1);
}

void EdStreamValueView::Unk_0079c5b0(void *value) {
    SerialiseBuffer(value, 4, 1);
}

void EdStreamValueView::Unk_0079c5d0(void *value) {
    SerialiseBuffer(value, 1, 1);
}

struct Unk_0079c5f0_Mtx {
    f32 m[16]; // 0x0
    void SetIdentity();
};

void Unk_0079c5f0_Mtx::SetIdentity() {
    NuMtxCopyInline(m, ((f32 *)&vumtx_identity));
}

inline EdInputStream::EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary) : EdStream(buffer, secondary) {
    mode = 1;
}

inline EdOutputStream::EdOutputStream() {
    mode = 2;
}

inline EdFileInputStream::EdFileInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary) : EdInputStream(buffer, secondary) {
    file = 0;
    name_length = 0;
    pending = 0;
}

inline EdFileOutputStream::EdFileOutputStream() {
    file = 0;
}

// Keep the out-of-line copies of the inline stream constructors above.
struct __declspec(novtable) Unk_InlineUser_0079b1a0 : EdStream {
    Unk_InlineUser_0079b1a0(MemoryBuffer *buffer);
};

struct __declspec(novtable) Unk_InlineUser_0079c600 : EdInputStream {
    Unk_InlineUser_0079c600(MemoryBuffer *buffer);
};

struct __declspec(novtable) Unk_InlineUser_0079c650 : EdOutputStream {
    Unk_InlineUser_0079c650();
};

void Unk_InlineUser_0079c6a0(MemoryBuffer *buffer) {
    new EdFileInputStream(buffer, buffer);
    new EdFileOutputStream;
}

struct EdPlaceableLink {
    EdPlaceableLink *next;
    EdPlaceableLink *previous;

    EdPlaceableLink() {
        EdPlaceableLink *link = this;
        if (link != NULL) {
            link->next = NULL;
            link->previous = NULL;
        }
    }
};

// The compiler writes this one; the array in Unk_InlineUser_0079c770 needs its
// out-of-line copy.

struct Unk_0079c790_s {
    void *object;                  // 0x0
    EdRefAttribute *attribute_ref; // 0x4
    i32 GetAttributeData(i32 attribute, i32 requested_type, void *data, i32 data_size);
};

i32 Unk_0079c790_s::GetAttributeData(i32 attribute, i32 requested_type, void *data, i32 data_size) {
    return attribute_ref->GetAttributeData(object, attribute, requested_type, data, data_size);
}

struct Unk_0079c7c0_s {
    u32 unknown_00[2];
    EdString name; // 0x8
    void SetName(const char *value);
};

void Unk_0079c7c0_s::SetName(const char *value) {
    name.Set(value);
}

BaseEditor::BaseEditor() throw() {
}

// Header inline (edtools_types.h); Unk_InlineUser_0079c7f0 keeps the
// out-of-line copy alive.

Placeable *Placeable::Clone(i32) const {
    return NULL;
}

// out-of-line copy of the virtual (saga-pc edlevelall.cpp: Placeable::GetName)
const char *Placeable::GetName() const {
    const char *value = name.data ? name.data + 1 : NULL;
    return value ? value : "No Name";
}

f32 Placeable::GetRadius() const {
    return 1.0f;
}

void Placeable::SetInitialTransform(const VuMtx *) {
}

void Placeable::SetCurrentTransform(const VuMtx *) {
}

void Placeable::Render(const VuMtx *) const {
}

// The out-of-line copy is at 0x798d40.
inline EdString::~EdString() {
    if (data != NULL) {
        g_unk02a125cc->Release((ChainNodeB *)data, *(u8 *)data, 0);
    }
}

Placeable::~Placeable() {
}

// from saga-pc editor/edlevelall.cpp
struct SplinePointList {
    SplinePointBlock *first; // 0x0
    SplinePointBlock *last;  // 0x4
    i32 count;               // 0x8
    ~SplinePointList();
};

void Placeable::SetName(const char *value) {
    name.Set(value);
}

void Placeable::GetInitialTransform(VuMtx *out) const {
    NuMtxCopyInline((f32 *)out, ((f32 *)&vumtx_identity));
}

void Placeable::GetCurrentTransform(VuMtx *out) const {
    NuMtxCopyInline((f32 *)out, ((f32 *)&vumtx_identity));
}

struct Unk_0079c9d0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079c9d0_s();
};

Unk_0079c9d0_s::Unk_0079c9d0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

SplinePointList::~SplinePointList() {
    SplinePointBlock *block;
    while ((block = first) != NULL) {
        if (block->next != NULL) {
            block->next->previous = block->previous;
        } else {
            last = block->previous;
        }
        if (block->previous != NULL) {
            block->previous->next = block->next;
        } else {
            first = block->next;
        }
        block->next = NULL;
        block->previous = NULL;
        count--;
        delete block;
    }
}

struct ChainNodeB {
    ChainNodeB *next;
};

static inline void EdPoolPush(ChainNodeB **head, ChainNodeB *node) {
    node->next = *head;
    *head = node;
}

// ChainOwnerB::Release with the 0x60-byte bucket (index 2) of SplineKnot and
// SplineObject folded in.
static inline void EdPoolDelete(ChainOwnerB *pool, void *memory) {
    if (memory == NULL) {
        return;
    }
    pool->Unlink((char *)memory, 0x60);
    EdPoolPush(&pool->bucket[2], (ChainNodeB *)memory);
    pool->count++;
    pool->bucket_count[2]++;
}

struct SplineKnot {
    SplineKnot *next;     // 0x0
    SplineKnot *previous; // 0x4

    static void operator delete(void *memory) {
        EdPoolDelete(g_unk02a125cc, memory);
    }
};

// saga: CSList<SplineKnot>
struct SplineKnotList {
    SplineKnot *first; // 0x0
    SplineKnot *last;  // 0x4
    i32 count;         // 0x8

    void Remove(SplineKnot *entry) {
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

    ~SplineKnotList();
};

struct Unk_0079ca40_s {
    EdPlaceableLink link; // 0x0
    u32 unk_08[15];
    i16 led_file; // 0x44
    Unk_0079ca40_s();
};

Unk_0079ca40_s::Unk_0079ca40_s() {
    led_file = (i8)Placeable_CurrentLedFile;
}

struct Unk_0079ca60_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079ca60_s();
};

Unk_0079ca60_s::Unk_0079ca60_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

// RTTI .?AVSplineObject@@, vtable 0x90af8c.
class SplineObject : public Placeable, public EdPlaceableLink { // size 0x60
  public:
    SplineObject();
    virtual ~SplineObject();
    virtual Placeable *Clone(i32) const;
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void GetCurrentPosition(struct VuVec *out) const;

    static void operator delete(void *memory) {
        EdPoolDelete(g_unk02a125cc, memory);
    }

    SplineKnotList knots;   // 0x20
    SplinePointList points; // 0x2c
    u32 unknown_38[2];      // 0x38
    f32 centre[4];          // 0x40
    u32 unknown_50[4];      // 0x50
};

SplineObject::SplineObject() {
    knots.first = NULL;
    knots.last = NULL;
    knots.count = 0;
    points.first = NULL;
    points.last = NULL;
    points.count = 0;
}

static inline void EdRow(f32 *r, f32 a, f32 b, f32 c, f32 d) {
    r[0] = a;
    r[1] = b;
    r[2] = c;
    r[3] = d;
}

// Translation matrix: identity with the position in the last row (matrix in
// eax, position in ecx).
static void EdTranslationMatrix(f32 *m, nuvec_s *position) {
    EdRow(m, 1.0f, 0.0f, 0.0f, 0.0f);
    EdRow(m + 4, 0.0f, 1.0f, 0.0f, 0.0f);
    EdRow(m + 8, 0.0f, 0.0f, 1.0f, 0.0f);
    f32 y = position->y;
    f32 z = position->z;
    m[12] = position->x;
    m[13] = y;
    m[14] = z;
    m[15] = 1.0f;
}

void EdTranslationMatrixUse(f32 *m, nuvec_s *position) {
    EdTranslationMatrix(m, position);
}

struct Unk_0079cba0_Mtx {
    f32 m[16]; // 0x0
    void SetTranslation(nuvec_s *position);
};

void SplineObject::GetCurrentTransform(VuMtx *out) const {
    __declspec(align(16)) f32 m[16];
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = centre[0];
    m[13] = centre[1];
    m[14] = centre[2];
    m[15] = 1.0f;
    NuMtxCopyInline((f32 *)out, m);
}

void SplineObject::GetInitialPosition(VuVec *out) const {
    EdCopyVec4(*(EdVec4 *)out, *(const EdVec4 *)centre);
}

void SplineObject::GetCurrentPosition(VuVec *out) const {
    EdCopyVec4(*(EdVec4 *)out, *(const EdVec4 *)centre);
}

SplineObject::~SplineObject() {
}

struct Unk_0079cdd0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079cdd0_s();
};

Unk_0079cdd0_s::Unk_0079cdd0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

EdSubSystem *Unk_InlineUser_0079ce00() {
    return new EdSubSystem;
}

struct Unk_0079ce20_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079ce20_s();
};

Unk_0079ce20_s::Unk_0079ce20_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

ClassEditor::ClassEditor() throw() {
}

// Below the constructor so that it is inlined into the dynamic initialiser.
ClassEditor theClassEditor;

const char *ClassEditor::GetName() {
    return "Class Editor";
}

struct ClassObjectUnk { // size 0xc
    EdClass *editor_class;
    void *object;
    EdRef *reference;
};

struct ClassObjectListEntryUnk {
    ClassObjectListEntryUnk *next;     // 0x0
    ClassObjectListEntryUnk *previous; // 0x4
    ClassObjectUnk item;               // 0x8
};

struct ClassObjectList {
    ClassObjectListEntryUnk *first; // 0x0
    i32 IsInList(ClassObjectUnk object);
    i32 IsInList(void *object, EdRef *reference);
    i32 IsInList(EdClass *editor_class);
};

// View-list item (size 0x20) and view (stack of items at 0x10, count 0x50).
struct ViewLink {
    ViewLink *next;     // 0x0
    ViewLink *previous; // 0x4

    ViewLink() {
        ViewLink *link = this;
        if (link != NULL) {
            link->next = NULL;
            link->previous = NULL;
        }
    }
};

struct ViewItemList {
    struct ViewListItem *first;
    struct ViewListItem *last;
    i32 count;

    ViewItemList() : first(NULL), last(NULL), count(0) {
    }
};

struct ViewListItem : ViewLink {
    EdString name; // 0x8
    u32 unknown_0c;
    u32 unknown_10;
    ViewItemList list; // 0x14
    ViewListItem();

    static void *operator new(size_t size) {
        return g_unk02a125cc->Alloc(size, 1, (i32) "EdViewItem", 0);
    }
};

struct ViewStackOwner {
    u32 unknown_00[2];
    EdString name;           // 0x8
    ViewListItem *current;   // 0xc
    ViewListItem *items[16]; // 0x10: items[count - 1] is the current item
    i32 count;               // 0x50
    void AddItem(char *text);
    void PopItem();
    void Unk_0079cfe0(u32 a, u32 b);
};

ViewListItem::ViewListItem() {
}

void ViewStackOwner::AddItem(char *text) {
    ViewListItem *item = new ViewListItem;
    item->name.Set(text);
    ViewItemList *list = &items[count - 1]->list;
    item->next = NULL;
    item->previous = (ViewLink *)list->last;
    if (list->last != NULL) {
        list->last->next = item;
    }
    list->last = item;
    if (list->first == NULL) {
        list->first = item;
    }
    list->count++;
    if (count < 16) {
        items[count++] = item;
    }
}

void ViewStackOwner::PopItem() {
    count--;
}

void ViewStackOwner::Unk_0079cfe0(u32 a, u32 b) {
    ViewListItem *item = new ViewListItem;
    item->unknown_0c = a;
    item->unknown_10 = b;
    ViewItemList *list = &items[count - 1]->list;
    item->next = NULL;
    item->previous = (ViewLink *)list->last;
    if (list->last != NULL) {
        list->last->next = item;
    }
    list->last = item;
    if (list->first == NULL) {
        list->first = item;
    }
    list->count++;
}

struct Unk_0079d060_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_0079d060_s();
};

Unk_0079d060_s::Unk_0079d060_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

// saga: EdSystem::RegisterSubSystem
void LevelEditor::RegisterEditor(BaseEditor *editor) {
    editor->next = NULL;
    editor->previous = last_editor;
    if (last_editor != NULL) {
        last_editor->next = editor;
    }
    editor_count++;
    last_editor = editor;
    if (editors == NULL) {
        editors = editor;
    }
}

i32 LevelEditor::AddScene(char *name, u32 value, u32 flag, u32 extra) {
    i32 found = -1;
    for (i32 i = 0; i < reset_pending; i++) {
        if (NuStrICmp(scenes[i].name, name) == 0) {
            scenes[i].value = value;
            scenes[i].flag0 = flag;
            scenes[i].flag3 = flag;
            found = i;
        }
    }
    if (found == -1 && reset_pending < 0x20) {
        found = reset_pending++;
        NuStrNCpy(scenes[found].name, name, 0x20);
        scenes[found].value = value;
        scenes[found].flag0 = flag;
        scenes[found].flag3 = flag;
    }
    for (BaseEditor *editor = editors; editor != NULL; editor = editor->next) {
        editor->V6(found);
    }
    return found;
}

void LevelEditor::ClearLevel(i32 index) {
    scenes[index].flag0 = 0;
    scenes[index].value = 0;
    for (BaseEditor *editor = editors; editor != NULL; editor = editor->next) {
        editor->ClearLevel(index);
    }
}

void LevelEditor::Flush() {
    for (BaseEditor *editor = editors; editor != NULL; editor = editor->next) {
        editor->Flush();
    }
    reset_pending = 0;
    memset(scenes, 0, sizeof(scenes));
}

extern i32 g_unk02a125e0;
void Unk007992a0(i32 type, void *dst, i32 unused, void *src, i32 size);

// theRegistry
EdRegistry theRegistry = {0, {16, 16, 16, 0}};
void Unk_007958e0(void); // empty in the release build

struct EdRefConstruct : EdRef {
    EdRefConstruct(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *control, i32 group);
};

EdRefConstruct::EdRefConstruct(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes,
                               EdControl *member_control, i32 group) {
    char direct_type[32];
    i32 length;
    attributes = 0;
    length = NuStrLen(type_name);
    if (length > 0 && type_name[length - 1] == '*') {
        NuStrCpy(direct_type, type_name);
        attributes |= 0x40000000;
        direct_type[length - 1] = '\0';
        type_name = direct_type;
    }
    type_id = theRegistry.FindTable18Index(theRegistry.MapName(type_name));
    if (type_id >= 0) {
        u8 *type = type_id < theRegistry.table_18_count ? theRegistry.table_18 + type_id * 0x10 : NULL;
        if (*(i32 *)(type + 4) < 0 && member_size <= 0) {
            ((void (*)(char *, ...))Unk_007958e0)(*(char **)type);
        }
    } else {
        type_id = theRegistry.FindTable1cIndex(type_name);
        attributes |= 0x80000000;
    }
    name = member_name;
    member_offset = offset;
    size = member_size;
    attributes |= member_attributes;
    control = member_control;
    replication_group = group;
}

// saga: EdRef::Serialise; edref_unk.h has no declaration for it yet.
struct EdRefSerialise : EdRef {
    void Serialise(EdStream &stream, i32 *class_mapping);
};

// Keeps the header-inline copies above alive until their real callers are
// matched.
void Unk_InlineUser_00799d60(EdRegistry *r, EdClass *c, MemoryBuffer *b) {
    r->NotifyReviveObject(c, c, 0);
    new EditorSettings;
    new EdFileInputStream(b, b);
}
