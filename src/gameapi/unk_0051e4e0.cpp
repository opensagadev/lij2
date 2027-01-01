// from lij1 legogame/gameaiscript_0044d770.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct nuhspecial_s;
typedef struct AISCRIPTPROCESS AISCRIPTPROCESS;

struct AISCRIPTPROCESS {
    u8 pad00[0xc8];
};

struct AIPACKET;
struct AISYS;
struct gizmosys_s;
struct AISCRIPTPROCESS;
typedef struct AISYS AISYS;

struct AISYS {
    u8 pad00[0x16a4];
};

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef struct AIPACKET AIPACKET;

struct AIPACKET {
    u8 pad00[0x214];
};

#pragma pack(push, 1)
#pragma pack(pop)
struct WORLDINFO_s;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_s {
    // size 0x5330
    char name[0x80];
    u8 pad80[0x2b8];
    struct gizmosys_s *gizmo_sys; // 0x338
    u8 pad33c[0x2854];
} WORLDINFO;

extern WORLDINFO *WORLD;

typedef struct gizmosys_s {
    u8 pad00[0xc];
} GIZMOSYS;

struct CUTINFO_s *CutScene_Find(struct cutsys_s *, char *);
typedef i32 (*CutScene_Find_fn)(void *, void *);

extern "C" f32 FUN_0051e4e0(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (argument != NULL) {
        return (f32)((CutScene_Find_fn)CutScene_Find)(WORLD->gizmo_sys, argument);
    }
    return 0.0f;
}
