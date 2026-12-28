// from lb1 batman/unk_0059d680.cpp

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include <stddef.h>

typedef struct LANGUAGEDATA_s {
    i32 language;
    char *name;
} LANGUAGEDATA;

char *txtpath_ENGLISH = "english";

char *txtpath_eb74 = "french";

char *txtpath_eb78 = "german";

char *txtpath_eb7c = "italian";

char *txtpath_eb80 = "spanish";

char *txtpath_eb84 = "danish";

char *txtpath_eb88 = "japanese";

i32 Text_Language = 2;

extern LANGUAGEDATA *Text_LanguageList;
i32 LANGUAGECOUNT = 6;

// from saga legoapi/menus/core/text.cpp
void Text_InitLanguageList(LANGUAGEDATA *language_list) {
    if (language_list != NULL) {
        Text_LanguageList = language_list;
    }

    LANGUAGECOUNT = 0;
    while (Text_LanguageList[LANGUAGECOUNT].language != -1) {
        ++LANGUAGECOUNT;
    }
}

extern void (*Text_GameSetLanguageFn)(i32 language);
i32 NuLanguageGet(void);

// Batman's form: the language comes from NuLanguageGet.
void Text_SetLanguage(i32 language, i32 unused) {
    Text_Language = NuLanguageGet();
    if (Text_GameSetLanguageFn != NULL) {
        Text_GameSetLanguageFn(Text_Language);
    }
}

// saga legoapi/menus/core/text.cpp; case order from the jump targets
char *Text_GetLanguagePath(i32 language) {
    switch (language) {
        case 5:
            return txtpath_eb74;
        case 4:
            return txtpath_eb78;
        case 7:
            return txtpath_eb7c;
        case 6:
            return txtpath_eb80;
        case 10:
            return txtpath_eb84;
        case 0:
            return txtpath_eb88;
        default:
            return txtpath_ENGLISH;
    }
}
