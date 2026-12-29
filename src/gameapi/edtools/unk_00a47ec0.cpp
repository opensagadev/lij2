// from lij1 gameapi/edtools/unk_00772e50.cpp

#include "../../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>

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

    void Set(VARIPTR *begin, VARIPTR *finish) {
        position = begin;
        end = finish;
        used = 0;
        remaining = end->addr - position->addr;
    }

    VARIPTR *position; // 0x0
    VARIPTR *end;      // 0x4
    u32 used;          // 0x8
    u32 remaining;     // 0xc

    VARIPTR *GetPosition();
    VARIPTR *GetEnd();
    u32 GetRemaining();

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

    void *Allocate(u32 size, u32 alignment, i32 clear) {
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

class EdStream { // size 0x20
  public:
    EdStream();

    EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
        memory_buffer = buffer;
        secondary_buffer = secondary;
        mode = 0;
        swap_endianness = 0;
        flags = 0;
    }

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
    i32 SerialiseU8(u8 &value);
    i32 SerialiseI32(i32 &value);

    EdStream(MemoryBuffer *buffer);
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

struct EdType {
    char *name;          // 0x0
    i32 size;            // 0x4
    void (*serialise)(); // 0x8
    void (*extra)();     // 0xc
};

typedef void (*EdTypeSerialiseFn)(EdStream &stream, void *data, i32 size, i32 count);
typedef void (*EdTypeConvertFn)(i32 type, void *data, i32 size, void *source, i32 source_size);

struct EdTypeAlias {
    char *name;      // 0x0
    char *type_name; // 0x4
};

struct EdClass;
struct EdClassInterface;

struct EdObjectNotifier {
    virtual void NotifyCreateObject(void *object, EdClass *object_class, void *source, i32 index, i32 context, i32 flags) = 0;
    virtual void NotifyDestroyObject(void *object, EdClass *object_class, i32 index, i32 flags) = 0;
    virtual void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags) = 0;
    virtual void NotifyReviveObject(void *object, EdClass *object_class, i32 flags) = 0;
};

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

void SerialiseString();
extern u8 lij1_var_02a1230d;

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

struct EdClass {
    // size 0x28
    char *name;
    i32 flags; // 0x4
    u8 pad08[0x1c];
    EdClassInterface *object_interface; // 0x24
};

void EdRegistry::DestroyObject(EdClassInterface *object_interface, void *object, i32 index, i32 flags) {
    lij1_var_02a1230d = 1;
    if (object != NULL) {
        if (!(flags & 2)) {
            NotifyDestroyObject(object, object_interface->object_class, index, flags);
        }
        object_interface->DestroyObject(object, flags);
    }
    lij1_var_02a1230d = 0;
}
