// from lsw2 legogame/levels.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

typedef struct AIMESSAGE_s {
    u8 pad00[0x28];
    float val; // 0x28
} AIMESSAGE;

struct WORLDINFO_s;

typedef struct WORLDINFO_s {
    u8 pad00[0x11c];
    int level_idx; /* 0x011c */ // 0x11c
    u8 pad120[0x1998];
} WORLDINFO;

extern WORLDINFO *WORLD;
extern "C" int SarlaccPitDiscoActive(void);

typedef struct SARLACC_DISCO {
    u8 pad00[0x3f4];
    AIMESSAGE *complete_message; // 0x3f4
    u8 pad3f8[0x8];
} SARLACC_DISCO;

extern SARLACC_DISCO sarlaccdisco;

int SarlaccPitDiscoActive(void) {
    if (WORLD->level_idx == 0x87 && sarlaccdisco.complete_message != NULL && sarlaccdisco.complete_message->val == 1.0f) {
        return 1;
    }
    return 0;
}
