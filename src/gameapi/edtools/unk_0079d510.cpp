// from lb1 gameapi/edtools/unk_0079d510.cpp

#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "edref_unk.h"
#include "edtools_types.h"
#include <stddef.h>
#include <string.h>

// saga: EdType (0x10 bytes here).
struct EdType {
    i32 unk0;
    char *name;          // 0x4
    i32 size;            // 0x8
    void (*serialise)(); // 0x8
    void (*extra)();     // 0xc

    void Serialise(EdStream &stream);
};

typedef void (*EdTypeSerialiseFn)(EdStream &stream, void *data, i32 size, i32 count);

struct EdTypeAlias {
    char *name;
    char *type_name;
};

struct EdClass;
struct EdClassInterface;

struct EdObjectNotifier {
    virtual void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags) = 0;
    virtual void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags) = 0;
    virtual void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags) = 0;
    virtual void NotifyReviveObject(void *object, EdClass *object_class, i32 flags) = 0;
};

// theRegistry (0x009a92f0), only the fields this file touches.
struct EdRegistry {
    u8 pad0[0x18];
    EdType *types;                        // 0x18
    EdClass *classes;                     // 0x1c
    EdTypeAlias *aliases;                 // 0x20
    EdObjectNotifier **notifiers;         // 0x24
    i32 (*create_object_guid)(i32 flags); // 0x28
    u8 pad2c[0x38 - 0x2c];
    i32 type_count; // 0x38
    u8 pad3c[0x40 - 0x3c];
    i32 class_count; // 0x40
    u8 pad44[4];
    i32 alias_count; // 0x48
    i32 notifier_cap;
    i32 notifier_count; // 0x50

    void RegisterBaseTypes();
    void *CreateObject(EdClassInterface *object_interface, void *source, i32 index, i32 guid, i32 flags);
    void DestroyObject(EdClassInterface *object_interface, void *object, i32 index, i32 flags);
    void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags);
    void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags);

    void NotifyReviveObject(void *object, EdClass *object_class, i32 flags) {
        for (i32 i = 0; i < notifier_count; i++) {
            notifiers[i]->NotifyReviveObject(object, object_class, flags);
        }
    }

    i32 RegisterType(char *name, i32 size, void (*serialise)(), void (*extra)()) {
        i32 index = type_count++;
        EdType *type = &types[index];
        type->name = name;
        type->size = size;
        type->serialise = serialise;
        type->extra = extra;
        return index;
    }

    void RegisterAlias(char *name, char *type_name) {
        EdTypeAlias *alias = &aliases[alias_count++];
        alias->name = name;
        alias->type_name = type_name;
    }
};

extern EdRegistry theRegistry;
typedef void (*EdTypeConvertFn)(i32 type, void *data, i32 size, void *source, i32 source_size);

void SerialiseString(EdStream &stream, void *data, i32 count);

// LB1 view of the editor object-class interface (saga EdClassInterface).
struct EdClassInterface {
    virtual ~EdClassInterface();
    virtual void ClearLevel(i32);
    virtual void Flush();
    virtual i32 GetNumObjects();
    virtual void *GetNextObject(void *object);
    virtual void *CreateObject(void *data, i32 index, i32 flags);
    virtual void DestroyObject(void *object, i32 flags);
    virtual void DefunctObject(void *object);
    virtual void ReviveObject(void *object);
    virtual void SetObjectGuid(void *object, i32 guid);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void SerialiseObject(EdStream &stream, void *object);

    EdClass *object_class; // 0x4
};

struct EdMember {
    void *object;     // 0x0
    EdRef *reference; // 0x4
};

#define EDREF_ATTR_CLASS 0x80000000

struct EdRefList {
    void *vtable; // 0x0
    EdRef *first; // 0x4
    EdRef *last;  // 0x8
    i32 count;    // 0xc

    void Append(EdRef *item) {
        item->next = NULL;
        item->previous = last;
        if (last != NULL) {
            last->next = item;
        }
        last = item;
        if (first == NULL) {
            first = item;
        }
        count++;
    }
};

struct EdClass {       // size 0x28
    char *name;        // 0x0
    i32 flags;         // 0x4
    EdRefList members; // 0x8
    u8 pad18[0x24 - 0x18];
    EdClassInterface *object_interface; // 0x24

    void SerialiseObject(EdStream &stream, void *object);
    void CopyObject(void *destination, void *source);
    void AddType(EdRef *member);
    i32 GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count, i32 capacity);
    EdRef *FindTypeRef(char *member_name, i32 recursive);
    EdRef *FindTypeRef(i32 attributes, i32 recursive);
    i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
    i32 SerialiseObjectHeader(EdStream &stream, void *object);
};

static inline EdClass *GetClass(i32 id) {
    if (id >= 0 && id < theRegistry.class_count) {
        return &theRegistry.classes[id];
    }
    return 0;
}

// from saga-pc editor/edlevelall.cpp
void EdType::Serialise(EdStream &stream) {
    if (stream.BeginBlock("Type")) {
        stream.SerialiseString(&name);
        stream.SerialiseBuffer(&size, sizeof(size), 1);
        stream.EndBlock();
    }
}

// from saga-pc editor/edlevelall.cpp
i32 EdClass::SerialiseObjectHeader(EdStream &stream, void *object) {
    u8 present = 0;
    if (stream.mode == 2 && object != NULL) {
        present = 1;
    }
    stream.SerialiseBuffer(&present, 1, 1);
    return present;
}

struct Unk_0079e130_Entry {
    Unk_0079e130_Entry *next; // 0x0
    i32 unk4;
    i32 unk8;
    EdString name; // 0xc

    char *Name() {
        return name.data != NULL ? name.data + 1 : NULL;
    }
};

struct Unk_0079e130_s {
    u8 pad0[0x40];
    Unk_0079e130_Entry *first; // 0x40

    Unk_0079e130_Entry *Unk_009e0ba0(const char *name);
};

Unk_0079e130_Entry *Unk_0079e130_s::Unk_009e0ba0(const char *name) {
    Unk_0079e130_Entry *entry;
    for (entry = first; entry != NULL; entry = entry->next) {
        if (NuStrICmp(entry->Name(), name) == 0) {
            break;
        }
    }
    return entry;
}

i32 EdClass::FindMember(EdMember *result, void *object, i32 attributes, i32 recursive) {
    for (EdRef *member = members.first; member != NULL; member = member->next) {
        if (member->attributes & EDREF_ATTR_CLASS) {
            if (recursive) {
                EdClass *member_class = GetClass(member->type_id);
                void *member_object = member->GetMemberObject(object);
                if (member_class->FindMember(result, member_object, attributes, 1)) {
                    return 1;
                }
            }
        } else if (member->attributes & attributes) {
            result->object = object;
            result->reference = member;
            return 1;
        }
    }
    return 0;
}
