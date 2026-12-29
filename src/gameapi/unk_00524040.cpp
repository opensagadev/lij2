// from lij1 legogame/hub_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
extern "C" f32 STATSPOSY;
float NuFmod(float a, float b);

static f32 FUN_00523400(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

struct GameObject_s {
    u8 pad00[0x1fc];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad200[0x1448];
};

i32 Arcade_BothPlayersActive(void);
i32 GetMenuID();
extern i32 bonusmodearcade;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

extern "C" char **TTab;
extern i32 g_unk00f0cb7c;
struct GameObject_s;
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeTitleSize;
extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
extern GameObject_s *Player[8];
extern u8 HubMissionActive0;
extern u8 HubMissionActive1;
extern char **HubArcadeLevels[];
extern i32 HubArcadeScore[2];
void *FUN_0089d270(i32 *out, char ***tbl);
extern i16 lij1_var_009c519c;
extern i16 lij1_var_009c51a8;
extern i16 *lij1_var_00ad1d54;
extern f32 g_unk010585ac;
void FUN_008ec5a0(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);

void HubDrawArcadeStats(f32 alpha) {
    const i32 menu = GetMenuID();
    const f64 alpha_scaled = alpha * 128.0;
    SmartTextEx(TTab[lij1_var_009c519c], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, (i32)alpha_scaled);
    i32 first;
    i32 second;
    if (menu == -1) {
        first = Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0;
        second = Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0;
    } else {
        first = HubMissionActive0;
        second = HubMissionActive1;
    }
    FUN_008ec5a0(STATSPOSY, first, second, alpha, HubArcadeScore);
    i32 text;
    if (GetMenuID() == 0x18) {
        if (bonusmodearcade == 0 || g_unk00f0cb7c != 4) {
            return;
        }
        i32 unavailable;
        if (FUN_0089d270(&unavailable, HubArcadeLevels) != NULL || unavailable != 1) {
            return;
        }
        text = lij1_var_009c51a8;
    } else {
        if (menu != -1 || Arcade_BothPlayersActive() != 0) {
            return;
        }
        if (lij1_var_00ad1d54 == NULL) {
            return;
        }
        text = *lij1_var_00ad1d54;
    }
    if (text == -1) {
        return;
    }
    const f64 pulse = (f64)FUN_00523400((u16)(i32)((f64)(NuFmod(g_unk010585ac, .5f) * 2.0f) * 65536.0)) * .25 + .75;
    SmartTextEx(TTab[text], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize, 0, 255, 0, 0, 1.7f,
                1, NULL, 0, (i32)(pulse * alpha_scaled));
}
