// from lij1 gameapi/edtools/unk_0076b500.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct VuVec;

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
};

i32 NuStrICmp(const char *a, const char *b);

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
    VuVec sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
    VuVec difference;
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
    return difference;
}

static inline VuVec operator*(const VuVec &a, f32 scale) {
    VuVec product;
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
    return product;
}

struct LevelEditor {
    u8 pad00[0xcc];
    i32 reset_pending; // 0xcc
    u8 padd0[0x4];

    struct Scene {
        char name[0xcc];
        void *scene;    // 0xa0
        i32 active : 1; // 0xa4
        i32 editable : 1;
        i32 flag2 : 1;
        i32 flag3 : 1;
        u8 pad_a8[0x10];
    } scenes[32]; // 0x34, stride 0xa8

    void *FindScene(char *name);
    i32 GetSceneFlag3(i32 index);
    u8 pad15d4[0x8c];
};

void *LevelEditor::FindScene(char *name) {
    for (i32 i = 0; i < reset_pending; i++) {
        if (NuStrICmp(name, scenes[i].name) == 0) {
            return scenes[i].scene;
        }
    }
    return NULL;
}

i32 LevelEditor::GetSceneFlag3(i32 index) {
    if (index < 0) {
        return 1;
    }
    if (index < 120) {
        return scenes[index].flag3;
    }
    return 0;
}
