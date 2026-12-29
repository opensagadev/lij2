// from lb1 gameapi/edtools/unk_00795900.cpp

#include "../../nu2api/nu3d/nucamera.h"
#include "../../nu2api/nu3d/numtl.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numath/nuvec4.h"
#include "../basething_unk.h"
#include "../emptystring_unk.h"
#include "baseeditor_unk.h"
#include "edclass_unk.h"
#include "edtools_types.h"
#include "knothelper_unk.h"
#include <stddef.h>
#include <string.h>
i32 NuFileWriteInt(i32 file, i32 value);

__int64 NuFilePos(i32 file);

extern i32 g_unk010937a8[8]; // saga BaseEditor::blockStart
extern i32 g_unk01094018;    // saga BaseEditor::blockDepth

// from saga-pc editor/edlevelall.cpp
void BaseEditor::WriteBeginBlock(i32 file, i32 type) {
    g_unk010937a8[g_unk01094018++] = (i32)NuFilePos(file);
    NuFileWriteInt(file, type);
    NuFileWriteInt(file, 0);
    NuFileWriteInt(file, 0);
    NuFileWriteInt(file, 0);
}

int NuFileAlign(int file, int mask);

__int64 NuFileSeek(int file, __int64 offset, int whence);

// from saga-pc editor/edlevelall.cpp
void BaseEditor::WriteEndBlock(i32 file) {
    g_unk01094018--;
    NuFileAlign(file, 15);
    i32 end = (i32)NuFilePos(file);
    NuFileSeek(file, g_unk010937a8[g_unk01094018] + 4, 0);
    NuFileWriteInt(file, end - g_unk010937a8[g_unk01094018]);
    NuFileSeek(file, end, 0);
}

// from saga-pc editor/edlevelall.cpp
void BaseEditor::ReadBuffer(void **destination, void *source, i32 size) {
    if (id != 0) {
        memcpy(*destination, source, size);
    } else {
        *destination = source;
    }
}

void (MemoryBuffer::*Unk_SetUser())(VARIPTR *, VARIPTR *);

extern i32 g_unk010937a8[8];
extern i32 g_unk01094018;
i32 g_unk010937a8[8] = {0}; // saga BaseEditor::blockStart

i32 g_unk01094018 = 0; // saga BaseEditor::blockDepth

static __declspec(noinline) f32 *NuMtxGetTransInline(f32 *m) {
    return m + 12;
}

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct VuVec { // size 0x10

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
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;

    VuVec &operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    VuVec &operator/=(i32 scale);
    f32 Dot(const VuVec &other) const;
#endif
};

struct ClassObject {
    void *ed_class; // 0x00
    void *object;   // 0x04
    void ClearObject();
};

// from saga-pc editor/edlevelall.cpp. Vtable 0x90acec, the one
// SceneObjectInterface (unk_0079e2d0.cpp) has.
struct PlaceableInterface : EdClassInterface {
    i32 scene_id; // 0x08

    PlaceableInterface();
    Placeable *Find(char *name);
    i32 Find(char *name, Placeable **objects, i32 capacity);
    i32 DebugOutputObjects();
};

void BaseEditor::WriteMetaData(i32 file, i32 type, i32 version, i32 count) {
    NuFileWriteInt(file, 1);
    NuFileWriteInt(file, type);
    NuFileWriteInt(file, version);
    NuFileWriteInt(file, count);
}

static inline void VuVecCopy(VuVec &destination, const VuVec &source);

// saga-pc editor/edlevelall.cpp VuVec helpers
static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
}

void Placeable::GetInitialPosition(VuVec *out) const {
    __declspec(align(16)) NUMTX m;
    GetInitialTransform((VuMtx *)&m);
    VuVecCopy(*out, *(VuVec *)&m.m30);
}

Placeable *PlaceableInterface::Find(char *name) {
    for (Placeable *object = static_cast<Placeable *>(GetNextObject(NULL, NULL)); object != NULL;
         object = static_cast<Placeable *>(GetNextObject(object, NULL))) {
        if (NuStrICmp(name, (char *)object->GetName()) == 0) {
            return object;
        }
    }
    return NULL;
}

i32 PlaceableInterface::Find(char *name, Placeable **objects, i32 capacity) {
    Placeable *object = static_cast<Placeable *>(GetNextObject(NULL, NULL));
    i32 count = 0;
    while (object != NULL && count < capacity) {
        if (NuStrIStr((char *)object->GetName(), name) != NULL) {
            objects[count++] = object;
        }
        object = static_cast<Placeable *>(GetNextObject(object, NULL));
    }
    return count;
}

i32 PlaceableInterface::DebugOutputObjects() {
    void *object = GetNextObject(NULL, NULL);
    i32 count = 0;
    while (object != NULL) {
        count++;
        object = GetNextObject(object, NULL);
    }
    return count;
}

struct PlaceableHelper {
    struct ObjectType {
        PlaceableInterface *object_interface;
    };

    i32 object_type_count;       // 0x00
    i32 iteration_object_type;   // 0x04
    ObjectType object_types[16]; // 0x08

    void *GetNextObject(void *object);
    void *GetNextObject(void *object, i32 (*filter)(void *));
    Placeable *FindObject(char *name);
    Placeable *Find(char *name);
    i32 Find(char *name, Placeable **objects, i32 capacity);
    i32 IsEditorObject(ClassObject &object);
    void RegisterObjectType(char *name, PlaceableInterface *object_interface);
};

// from saga-pc editor/edlevelall.cpp
Placeable *PlaceableHelper::FindObject(char *name) {
    for (i32 index = 0; index < object_type_count; index++) {
        PlaceableInterface *object_interface = object_types[index].object_interface;
        for (Placeable *object = static_cast<Placeable *>(object_interface->GetNextObject(NULL, NULL)); object != NULL;
             object = static_cast<Placeable *>(object_interface->GetNextObject(object, NULL))) {
            if (NuStrICmp((char *)object->GetName(), name) == 0) {
                return object;
            }
        }
    }
    return NULL;
}

void *PlaceableHelper::GetNextObject(void *object) {
    void *next = NULL;
    if (object == NULL) {
        iteration_object_type = 0;
    }
    if (iteration_object_type < object_type_count) {
        while (next == NULL && iteration_object_type < object_type_count) {
            next = object_types[iteration_object_type].object_interface->GetNextObject(object, NULL);
            if (next == NULL) {
                iteration_object_type++;
                object = NULL;
            }
        }
    }
    return next;
}

Placeable *PlaceableHelper::Find(char *name) {
    for (i32 index = 0; index < object_type_count; index++) {
        Placeable *object = object_types[index].object_interface->Find(name);
        if (object != NULL) {
            return object;
        }
    }
    return NULL;
}

// from saga-pc editor/edlevelall.cpp
i32 PlaceableHelper::Find(char *name, Placeable **objects, i32 capacity) {
    i32 count = 0;
    for (i32 index = 0; index < object_type_count; index++) {
        PlaceableInterface *object_interface = object_types[index].object_interface;
        count += object_interface->Find(name, objects + count, capacity - count);
    }
    return count;
}

// from saga-pc editor/edlevelall.cpp
i32 PlaceableHelper::IsEditorObject(ClassObject &object) {
    if (object.object != NULL) {
        for (i32 index = 0; index < object_type_count; index++) {
            if (object_types[index].object_interface->object_class == object.ed_class) {
                return 1;
            }
        }
    }
    return 0;
}
