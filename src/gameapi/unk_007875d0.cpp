// from lb1 batman/unk_0041d1c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct AICREATURE_s;
struct AISYS_s;

struct Unk0042World {
    u8 pad00[0x2bfc];
};

struct AISCRIPT_s;
struct AISCRIPTPROCESS_s;
struct AIPACKET_s;

struct AISYS_s {
    u8 pad00[0x16a4];
};

typedef struct AISTATE_s {
    u8 pad00[0x24];
} AISTATE;

typedef struct AISCRIPT_s {
    u8 pad00[0x5c];
} AISCRIPT;

typedef struct AISCRIPTPROCESS_s {
    u8 pad00[0xcc];
} AISCRIPTPROCESS;

struct AIPACKET_s {
    u8 pad00[0x29c];
};

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern WORLDINFO_s *WORLD;

struct World0041e4f0 {
    u8 pad00[0x440];
    void *ai; // 0x440
    u8 pad444[0x27b8];
};

struct WORLDINFO_s;

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);

void FUN_007875d0(char *obj) {
    void **slot = (void **)(obj + 0xb0);
    void *p = *slot;
    if (p != 0) {
        if (*(unsigned *)(obj + 0x4c) & 0x2000) {
            AIScriptProcessorInit((AISYS_s *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET_s *)slot, (AISCRIPTPROCESS_s *)slot, 0, 0, 0, 0,
                                  (AISCRIPT_s *)p, (AISTATE_s *)(*(int *)((char *)p + 0x3c)));
        } else {
            AIScriptProcessorInit((AISYS_s *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET_s *)slot, (AISCRIPTPROCESS_s *)slot, 0, 0,
                                  "InActive", 0, (AISCRIPT_s *)p, 0);
        }
        *(int *)(obj + 0x114) = 0;
    }
}

#define WORLD ((Unk0042World *)WORLD)
