// from lij1 nu2api/nu3d/unk_00702760.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
struct nuinstance_s;
struct nuhspecial_s;
struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
    nugscn_s *scene;                   // 0x0
    nuspecial_s *special;              // 0x4
    NUDISPLAYSPECIAL *display_special; // 0x8
};

typedef struct nuhspecial_s NUHSPECIAL;

struct nuspecial_s {
    u8 pad00[0x40];
    nuinstance_s *instance; // 0x40
    u8 pad44[0x4];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct NUDISPLAYSPECIAL {
    u8 pad00[0xb8];
    unsigned int flags; // 0xb8
    u8 padbc[0x14];
};

struct nugscn_s {
    u8 pad00[0x118];
    struct nudisplaylist_s *display_list; // 0x118
};

struct nudisplaylist_s {
    u8 pad00[0x76];
    unsigned char instance_visibility_enabled; // 0x76
};

void NuDisplayListUpdateSpecial(struct nuhspecial_s *special);

void NuSpecialUpdate(nuhspecial_s *special) {
    if (special == NULL || special->display_special == NULL || special->scene == NULL) {
        return;
    }
    if (special->scene->display_list == NULL || (special->scene->display_list->instance_visibility_enabled & 1) == 0) {
        return;
    }
    special->display_special->flags |= 0x400;
    NuDisplayListUpdateSpecial(special);
}

#pragma pack(push, 2)
#pragma pack(pop)
