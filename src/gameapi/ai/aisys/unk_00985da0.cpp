// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"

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

struct AIBugPitCell32 {
    u8 pad00[0xa0];
    int cur;  // 0xa0
    int next; // 0xa4
    u8 pada8[0x8];
};

struct AIBugPitGridBase {
    u8 pad00[0x2c];
    int width;  // 0x2c
    int height; // 0x30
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

void AIBugPitGrid32::AdvanceCells() {
    AIBugPitCell32 *cell = cells;
    for (int iz = 0; iz < height; iz++) {
        for (int ix = 0; ix < width; ix++) {
            cell->cur = cell->next;
            cell->next = 0;
            cell++;
        }
    }
}
