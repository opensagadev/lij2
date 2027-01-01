// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"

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

struct Unk00689850Grid : AIBugPitGridBase {
    void CellAt(f32 x, f32 z, int *ix, int *iz);
};

void Unk00689850Grid::CellAt(f32 x, f32 z, int *ix, int *iz) {
    *ix = (int)((x - originX) * invCellSize);
    *iz = (int)((z - originZ) * invCellSize);
}
