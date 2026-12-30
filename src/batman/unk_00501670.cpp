// batman/, file unknown: the menu in front of the game. Its functions, from 0x501670, are not
// written yet; this is the list they read.

#include "../nu2api/nucore/common.h"

// A story in the menu: its titles, its crate, and the two characters that stand there.
struct StoryTitles {
    char *title;
    char *title_outro;
    char *crate;
    char *crate_wobble;
    char *characters[2];
};

StoryTitles g_unk00e05638[8] = {
    {"Titles_1", "Titles_1_Outro", "RaidersCrate", "RaidersCrate_Wobble", {"IndianaJones_TITLES", "Chuck_TITLES"}},
    {"Titles_2", "Titles_2_Outro", "TempleCrate", "TempleCrate_Wobble", {"IndianaJones_TITLES", "Willie_Singer_TITLES"}},
    {"Titles_3", "Titles_3_Outro", "CrusadeCrate", "CrusadeCrate_Wobble", {"IndianaJones_TITLES", "Salah_Fez_TITLES"}},
    {"Titles_4", "Titles_4_Outro", "Skull1Crate", "Skull1Crate_Wobble", {"IndianaJones_CS_TITLES", "Mac_TITLES"}},
    {"Titles_5", "Titles_5_Outro", "Skull2Crate", "Skull2Crate_Wobble", {"IndianaJones_CS_TITLES", "Mutt_TITLES"}},
    {"Titles_6", "Titles_6_Outro", "Skull3Crate", "Skull3Crate_Wobble", {"IndianaJones_CS_TITLES", "Marion_CS_TITLES"}},
    {"Titles_7", "Titles_7_Outro", "BonusCrate", "BonusCrate_Wobble", {"CemeteryWarrior_TITLES", "Spalko_TITLES"}},
    {"Titles_8", "Titles_8_Outro", "MyCreationsCrate", "MyCreationsCrate_Wobble", {"Lego_Builder_TITLES", "Alien_TITLES"}},
};
