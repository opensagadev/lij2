// from saga-pc legoapi/cutscenes.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AISYS;
struct nuhspecial_s;
struct WORLDINFO_s;
struct cutinfo_s;
struct level_progress_s;
typedef struct cutsys_s CUTSYS;

typedef struct cutinfo_s {
    u8 pad00[0x190];
} CUTINFO;

struct cutsys_s {
    // size 0xc
    CUTINFO **records;
    i32 count; // 0x4
    u8 pad08[0x4];
};

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct cutsys_s;

typedef struct WORLDINFO_s {
    u8 pad00[0x1c];
    struct level_progress_s *level_progress; // 0x1c
    u8 pad20[0x297c];
    struct cutsys_s *cutscene_sys; // 0x299c
    u8 pad29a0[0x26f8];
} WORLDINFO;

extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void);
extern "C" i32 CutScene_HasPlayed(struct cutinfo_s *cutscene);

typedef struct level_progress_s {
    u8 pad00[0x2820];
    u32 progress_state; // 0x2820
    u8 pad2824[0x604];
} LEVEL_PROGRESS;

extern "C" i32 CutScene_HasPlayed(CUTINFO *cutscene) {
    CUTSYS *system = WorldInfo_CurrentlyActive()->cutscene_sys;
    i32 found;
    i32 index;
    if (system != NULL && cutscene != NULL) {
        found = -1;
        for (index = 0; index < system->count; ++index) {
            if (system->records[index] == cutscene) {
                found = index;
            }
        }
        if (found != -1) {
            return (WorldInfo_CurrentlyActive()->level_progress->progress_state & (1 << found)) != 0;
        }
    }
    return 0;
}
