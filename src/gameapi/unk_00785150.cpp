// gameapi/, file unknown: sound effects of the game by number.

#include "itemobj_unk.h"

struct SfxTableIndy {
    u8 pad00[8];
    i16 ids[0x11d]; // 0x08
};

struct SoundSysIndy {
    u8 pad000[0x914];
    void *player; // 0x914
};

struct SfxPlayerIndy {
    void FUN_00a5c5c0(i32 id, nuvec_s *position, void *unk, f32 volume, f32 pitch, i32 unk2, i32 flags);
};

extern SfxTableIndy *g_unk00ec5980;
extern u8 *g_unk0109b524;
extern u8 g_unk010a3984[];

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume) {
    if ((u32)sfx <= 0x11c) {
        ((SfxPlayerIndy *)((SoundSysIndy *)g_unk0109b524)->player)
            ->FUN_00a5c5c0(g_unk00ec5980->ids[sfx], position, g_unk010a3984, 1.0f, 1.0f, -1, flags);
    }
}
