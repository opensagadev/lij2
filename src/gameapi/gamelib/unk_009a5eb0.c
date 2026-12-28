// from lb1 gameapi/gamelib/terrain.c

#include "../../nu2api/nu3d/nucamera.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/nuinline_fn_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
extern i32 g_unk_00ed44d8;
extern i32 edpp_page_used[8];
extern struct nugscn_s *EdppPageScenes[8];

i32 edppGetNewPage(void *arg) {
    i32 i;
    i32 page = -1;
    for (i = 2; i < 8; i++) {
        if (edpp_page_used[i] == 0) {
            page = i;
            break;
        }
    }
    if (page != -1) {
        edpp_page_used[page] = 1;
        EdppPageScenes[page] = arg;
        g_unk_00ed44d8 = page;
    }
    return page;
}

#undef IS_SNAN

#undef IS_SNAN
