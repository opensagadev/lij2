// from lsw2 legoapi/obstacles.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct GIZSPINNER_s;
struct WORLDINFO_s;

typedef struct WORLDINFO_s {
    u8 pad00[0x880];
    struct GIZSPINNER_s *spinners; /* 0x0880 */ // 0x880
    int spinner_count; /* 0x0884 */             // 0x884
    u8 pad888[0x1230];
} WORLDINFO;

typedef struct obstacle_s {
    u8 pad00[0x98];
} OBSTACLE;

struct obstacle_s;

typedef struct GIZSPINNER_s {
    u8 pad00[0x48];
    struct obstacle_s *obstacle; /* 0x48, what it opens */ // 0x48
    u8 pad4c[0x4c4];
} GIZSPINNER;

GIZSPINNER *Spinner_FindFromObstacle(WORLDINFO *world, OBSTACLE *obstacle) {
    int i;

    for (i = 0; i < world->spinner_count; i++) {
        if (world->spinners[i].obstacle == obstacle) {
            return &world->spinners[i];
        }
    }
    return NULL;
}
