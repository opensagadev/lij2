// from lij1 gameapi/edtools/unk_00773c10.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stddef.h>
#include <string.h>
struct EdControl;
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);
int NuStrNCpy(char *dst, const char *src, int n);
struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct numtx_s NUMTX;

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

struct EdRefConstruct : EdRef {
    EdRefConstruct(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *member_control,
                   i32 group) throw();
    static void *operator new(size_t size);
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

struct VuMtx {
    NUMTX matrix;
};

extern char Placeable_CurrentLedFile;

struct EdString { // size 0x4
    char *data;   // 0x0

    EdString() : data(NULL) {
    }

    void Assign(char const *text); // 0x798d60
};

class Placeable { // size 0x18
  public:
    i16 scene_id;    // 0x04
    u8 led_file;     // 0x06
    i32 attributes;  // 0x08
    EdString name;   // 0x0c
    EdString params; // 0x10
    u32 reserved_14; // 0x14

    Placeable() : scene_id(0), led_file(Placeable_CurrentLedFile), attributes(0), reserved_14(0) {
    }

    virtual ~Placeable();
    virtual Placeable *Clone(i32) const;
    virtual void Reset();
    virtual const char *GetName() const;
    virtual void SetName(const char *value);
    virtual f32 GetRadius() const;
    virtual void GetInitialTransform(VuMtx *out) const;
    virtual void SetInitialTransform(const VuMtx *matrix);
    virtual void GetCurrentTransform(VuMtx *out) const;
    virtual void SetCurrentTransform(const VuMtx *matrix);
    virtual void GetInitialPosition(VuVec *out) const;
    virtual void SetInitialPosition(const VuVec *position);
    virtual void GetCurrentPosition(VuVec *out) const;
    virtual void SetCurrentPosition(const VuVec *position);
    virtual void Render(const VuMtx *matrix) const;
};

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

struct EdRefPlaceable : EdRefConstruct {
    EdRefPlaceable(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes,
                   EdControl *member_control) throw();
    void GetMemberData(void *object, i32 type, void *data, i32 size);
    void SetMemberData(void *object, i32 type, void *data, i32 size, i16 *changed);
};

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

void EdRefPlaceable::GetMemberData(void *object, i32 requested_type, void *data, i32 data_size) {
    Placeable *placeable = (Placeable *)object;
    CheckType(requested_type);
    switch (member_offset) {
        case (i32)0x80000004: {
            const char *object_name = placeable->GetName();
            if (object_name != NULL) {
                NuStrNCpy((char *)data, object_name, data_size);
            } else {
                NuStrNCpy((char *)data, "", data_size);
            }
            break;
        }
        case (i32)0x80000006: {
            const char *params = placeable->params.data ? placeable->params.data + 1 : NULL;
            if (name != NULL) {
                NuStrNCpy((char *)data, params, data_size);
            } else {
                NuStrNCpy((char *)data, "", data_size);
            }
            break;
        }
        case (i32)0x80000007:
            placeable->GetCurrentTransform((VuMtx *)data);
            break;
        case (i32)0x80000008:
            *(f32 *)data = placeable->GetRadius();
            break;
    }
}
