// from saga-pc gameapi/edtoolsall.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" char *edui_textrow_default[4];
extern "C" char *edui_textrow_lower[4];
extern "C" char *textrow[4];

extern "C" void EduiTextPickToggleCase(void) {
    if (textrow[1] == edui_textrow_default[1]) {
        memcpy(textrow, edui_textrow_lower, sizeof(textrow));
    } else {
        memcpy(textrow, edui_textrow_default, sizeof(textrow));
    }
}
