// from lij1 nu2api/nu3d/nuspecial_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>
struct nugscn_s;

struct nugscn_s {
    u8 pad00[0xa0];
    int numspecial; // 0xa0
    u8 pada4[0x70];
    struct nudisplaylist_s *display_list; // 0x114
};

struct nudisplaylist_s {
    u8 pad00[0x4];
    int nspecials; // 0x4
    u8 pad08[0x70];
};

int FUN_007d57b0(nugscn_s *scene) {
    if (scene->numspecial != 0) {
        return scene->numspecial;
    }
    if (scene->display_list != 0 && scene->display_list->nspecials != 0) {
        return scene->display_list->nspecials;
    }
    return 0;
}
