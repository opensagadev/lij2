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
struct EdClass;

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

void SerialiseString(EdStream &stream, void *data, i32 count);

inline EdStream::EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
    memory_buffer = buffer;
    secondary_buffer = secondary;
    version = 6;
    mode = 0;
    swap_endianness = 0;
    flags = 0;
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

i32 ClassObjectList::IsInList(void *object, EdRef *reference) {
    for (ClassObjectListEntryUnk *entry = first; entry != NULL; entry = entry->next) {
        if (entry->item.object == object && (reference == NULL || entry->item.reference == reference)) {
            return 1;
        }
    }
    return 0;
}

i32 ClassObjectList::IsInList(EdClass *editor_class) {
    for (ClassObjectListEntryUnk *entry = first; entry != NULL; entry = entry->next) {
        if (entry->item.editor_class == editor_class) {
            return 1;
        }
    }
    return 0;
}

// saga: SerialiseShort
void SerialiseShort(EdStream &stream, void *data, i32 size) {
    if (stream.version < 5) {
        stream.SerialiseBuffer(data, 4, 1);
    } else {
        stream.SerialiseBuffer(data, size, 1);
    }
}

// saga: EdRef::Serialise; edref_unk.h has no declaration for it yet.
struct EdRefSerialise : EdRef {
    void Serialise(EdStream &stream, i32 *class_mapping);
};

// from saga-pc editor/edlevelall.cpp
void EdRefSerialise::Serialise(EdStream &stream, i32 *class_mapping) {
    if (stream.version == 0) {
        stream.SerialiseBuffer(&type_id, 4, 1);
        stream.SerialiseString(&name);
        stream.SerialiseBuffer(&member_offset, 4, 1);
        stream.SerialiseBuffer(&attributes, 4, 1);
        return;
    }
    if ((attributes & 0x80000000) && class_mapping != NULL) {
        stream.SerialiseBuffer(&class_mapping[type_id], 4, 1);
    } else {
        stream.SerialiseBuffer(&type_id, 4, 1);
    }
    stream.SerialiseString(&name);
    stream.SerialiseBuffer(&member_offset, 4, 1);
    stream.SerialiseBuffer(&size, 4, 1);
    stream.SerialiseBuffer(&attributes, 4, 1);
}
