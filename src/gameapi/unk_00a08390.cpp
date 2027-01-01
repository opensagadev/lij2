// from lij1 gameapi/unk_00581890.cpp

#include "../nu2api/nucore/common.h"
struct EdControl;
struct EdControl;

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

struct ChainNodeB;

struct ChainOwnerB {
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
    void Release(ChainNodeB *node, i32 size, char keep);
    u8 pad00[0x484];
};

extern ChainOwnerB *g_unk02a1220c;

struct EdRefConstruct : EdRef {
    EdRefConstruct(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *control, i32 group);

    static void *operator new(size_t) {
        return g_unk02a1220c->Alloc(0x28, 1, (i32) "EdRef", 0);
    }

    static void operator delete(void *p) {
        g_unk02a1220c->Release((ChainNodeB *)p, 0x28, 0);
    }
};

struct EdRefRTL : EdRefConstruct {
    EdRefRTL(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *control);
    virtual void *GetMemberObject(void *object);
    virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
    virtual void SetMemberData(void *object, i32 type, void *data, i32 size, i16 *changed);
};

struct ChainNodeB {
    ChainNodeB *next;
};

EdRefRTL::EdRefRTL(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *control)
    : EdRefConstruct(type_name, member_name, offset, member_size, member_attributes, control, 0) {
}
