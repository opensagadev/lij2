// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
struct AIBugPitCell32;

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
    u8 pad00[0x8];
    float originZ; // 0x8
    u8 pad0c[0x4];
    float originX; // 0x10
    u8 pad14[0xc];
    float cellSize;    // 0x20
    float invCellSize; // 0x24
    int cellCount;     // 0x28
    int width;         // 0x2c
    int height;        // 0x30
    void CellOf(int index, int *ix, int *iz);
};

struct AIBugPitGrid32 : AIBugPitGridBase {
    AIBugPitCell32 *cells;
    unsigned char clamp;

    void WorldToCell(const AIVec *pos, int *ix, int *iz);
    int IndexOf(int ix, int iz);
    AIVec CellCenter(int ix, int iz);
    AIVec CellCenterOf(const AIBugPitCell32 *cell);
    void AdvanceCells();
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

void AIBugPitGrid32::WorldToCell(const AIVec *pos, int *ix, int *iz) {
    AIVec d;
    d.x = pos->x - originX;
    d.z = pos->z - originZ;
    float s = invCellSize;
    d.x *= s;
    d.z *= s;
    *ix = (int)d.x;
    *iz = (int)d.z;
}
