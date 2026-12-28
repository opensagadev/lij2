// from lb1 gameapi/charconfig_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nufile.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
#include <stdlib.h>
i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

int NuAToI(const char *s);

#undef CCL

// parser arrives in esi (static custom convention)
static i32 ParseStreakCol(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "red") == 0) {
            return 0;
        }
        if (NuStrICmp(parser->word_buf, "green") == 0) {
            return 1;
        }
        if (NuStrICmp(parser->word_buf, "blue") == 0) {
            return 2;
        }
        if (NuStrICmp(parser->word_buf, "purple") == 0) {
            return 3;
        }
        if (NuStrICmp(parser->word_buf, "orange") == 0) {
            return 4;
        }
    }
    return -1;
}

static void CC_set_joint(NUFPAR *parser, i8 *joint) {
    if (NuFParGetWord(parser) != 0) {
        i32 value = NuAToI(parser->word_buf);
        if (value >= 0) {
            *joint = (i8)value;
        }
    }
}

#undef CCDATA
