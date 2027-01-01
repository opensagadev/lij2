// from lij1 nu2api/nu3d/unk_00702760.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>
struct vufnt_s;
typedef struct vufnt_s VUFNT;
typedef struct vufnt_s VUFNT;

struct QFntDestroyView {
    u8 pad00[0x6];
    u8 flags; // 0x6
    u8 pad07[0x39];
    char *material; // 0x40
};

extern "C" void FUN_006726f0(void *material);
void NuTexDestroy(int);

void NuQFntDestroy(VUFNT *fontp) {
    QFntDestroyView *font = (QFntDestroyView *)fontp;
    if (font != NULL) {
        i32 texture_id = *(i16 *)(font->material + 0x74);
        FUN_006726f0(font->material);
        if ((font->flags & 1) == 0) {
            NuTexDestroy(texture_id);
        }
    }
}

struct QfMtl {
    u8 pad00[0x74];
    i16 texture_id; // 0x74
    u8 pad76[0x24e];
};

struct QfVufnt {
    u8 pad00[0x6];
    u16 flags; // 0x6
    u8 pad08[0x38];
    QfMtl *material; // 0x40
    u8 pad44[0x8];
};

struct vufnt_s : QfVufnt {};

#pragma pack(push, 2)
#pragma pack(pop)
