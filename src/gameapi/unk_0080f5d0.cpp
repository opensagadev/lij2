// from lij1 legogame/unk_005f1e30.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
extern "C" f32 NuFsqrt(f32 f);
struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_c[0x4];
} NUVEC;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern i32 g_unk00ec8050;

typedef struct LEVELDATA_s {
    u8 pad00[0x150];
} LEVELDATA;

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);
extern "C" u8 *Door_FindByIndex(WORLDINFO_s *world, i32 a, i32 b, nuvec_s *pos);

void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level, f32 radius, f32 *distance) {
    nuvec_s position;
    if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
        u8 *door = Door_FindByIndex(world, -1, *(i16 *)((u8 *)level + 0xa8), &position);
        if (door != NULL) {
            f32 distance_squared = NuVecDistSqr(&position, (nuvec_s *)(door + 0x3c), NULL);
            if (distance_squared < radius * radius) {
                g_unk00ec8050 = *(i16 *)((u8 *)level + 0xa8);
                if (distance != NULL) {
                    *distance = NuFsqrt(distance_squared);
                }
            }
        }
    }
}
