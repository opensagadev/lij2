// from lij1 legogame/unk_00415d00.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct Unk00416600Player {
    u8 pad00[0x1ff0];
    nuvec_s pos; // 0x1ff0
};

extern struct GameObject_s *player;
extern void *g_unk00df99c4;
extern nuvec_s g_unk00df99c8;
extern i32 g_unk00df99e8;
struct nuvec_s;

void ViewCamSetActive(void *cam, i32 flag) {
    if ((*(Unk00416600Player **)&player) == 0) {
        return;
    }
    g_unk00df99c4 = cam;
    if (cam != 0) {
        g_unk00df99e8 = flag;
        g_unk00df99c8 = (*(Unk00416600Player **)&player)->pos;
    } else {
        g_unk00df99e8 = 0;
    }
}
