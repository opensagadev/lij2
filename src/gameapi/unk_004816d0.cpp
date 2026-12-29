// from lij1 legogame/unk_00434a90.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
extern i32 EPISODECOUNT;

struct EPISODESAVE_s {
    // size 0xc
    f32 superstory_time_limit;
    i32 superstory_score_target; // 0x4
    u8 pad08[0x8];

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u8 superstory_complete; // 0x8
            u8 reserved_0x9[3];     // 0x9
        };
    }; // 0x8

    u8 pad14[0x4];
};

extern "C" void ReCalculateCompletionPoints(void);
extern struct EPISODESAVE_s *EpisodeSave;

void Episodes_CompleteAllSuperStories(void) {
    i32 i;

    if (EpisodeSave != NULL) {
        for (i = 0; i < EPISODECOUNT; i++) {
            EpisodeSave[i].superstory_complete = 1;
            if (EpisodeSave[i].superstory_score_target == 0) {
                EpisodeSave[i].superstory_score_target = 1234560;
            }
            if (EpisodeSave[i].superstory_time_limit <= 0.0f) {
                EpisodeSave[i].superstory_time_limit = 3598.76f;
            }
        }
        ReCalculateCompletionPoints();
    }
}
