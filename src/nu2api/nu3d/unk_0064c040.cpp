// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

struct Unk006ca390Tex {
    u8 pad00[0xa4];
    void *f80; // 0xa4
};

extern Unk006ca390Tex g_unk00fd8780[16];
Unk006ca390Tex *NuTextureGetDimensions(i32 tex_id);

static inline i32 Contains006ca390(Unk006ca390Tex *record) {
    i32 index = record - g_unk00fd8780;
    return index >= 0 && index < 16;
}

void *FUN_006f3890(i32 tex_id) {
    Unk006ca390Tex *texture = NuTextureGetDimensions(tex_id);
    if (!Contains006ca390(texture)) {
        return NULL;
    }
    return texture->f80;
}
