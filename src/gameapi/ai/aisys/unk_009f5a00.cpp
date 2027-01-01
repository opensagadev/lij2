// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
struct AIBugPitCell48;

struct __declspec(align(16)) AIVec {
    float x;
    float y;
    float z;
    float w;

    AIVec() {
    }

    AIVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {
    }
};

struct AIBugPitGridBase {
    float originX; // 0x0
    u8 pad04[0x4];
    float originZ; // 0x8
    u8 pad0c[0x18];
    float invCellSize; // 0x24
    int cellCount;     // 0x28
    int width;         // 0x2c
    int height;        // 0x30
};

struct AIBugPitGrid48 : AIBugPitGridBase {
    AIBugPitCell48 *cells;
    unsigned char clamp;

    void WorldToCell(const AIVec *pos, int *ix, int *iz);
    int IndexOf(int ix, int iz);
    AIVec CellCenter(int ix, int iz);
    AIVec CellCenterOf(const AIBugPitCell48 *cell);
};

struct __declspec(align(16)) BugPitFrP {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrP &operator=(const BugPitFrP &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrP operator*(const BugPitFrP &a, f32 s) {
    BugPitFrP r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

inline int AIBugPitGrid48::IndexOf(int ix, int iz) {
    if (clamp) {
        int cx;
        int cz;
        if (ix < 0) {
            cx = 0;
        } else if (ix > width - 1) {
            cx = width - 1;
        } else {
            cx = ix;
        }
        if (iz < 0) {
            cz = 0;
        } else if (iz > height - 1) {
            cz = height - 1;
        } else {
            cz = iz;
        }
        return width * cz + cx;
    }
    if (ix >= 0 && ix < width && iz >= 0 && iz < height) {
        return width * iz + ix;
    }
    return cellCount - 1;
}

struct Unk00690720Grid : AIBugPitGrid48 {
    int IndexAt(f32 x, f32 z);
};

int Unk00690720Grid::IndexAt(f32 x, f32 z) {
    return IndexOf((int)((x - originX) * invCellSize), (int)((z - originZ) * invCellSize));
}
