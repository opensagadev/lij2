// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

struct StageTexView {
    u8 pad00[0x74];
    void *resource; // 0x74
    u8 pad78[0x1c];
    u32 flags; // 0x94
};

extern i32 PCDeviceSamplerInvalidation[16][2];

void PCGraphicsBindEffectTexture(struct UnkGraphicsRenderTexture *, unsigned int);
typedef void (*PCGraphicsBindEffectTexture_fn)(u32 stage, void *texture);

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

void BindStage6f7080(u32 stage, StageTexView *texture) {
    const u32 *tuple = &texture->flags;
    if ((u32)PCDeviceSamplerInvalidation[stage][0] != tuple[0] || (u32)PCDeviceSamplerInvalidation[stage][1] != tuple[1]) {
        PCGraphicsSetSamplerTuple(stage, tuple);
    }
    ((PCGraphicsBindEffectTexture_fn)PCGraphicsBindEffectTexture)(stage, texture->resource);
}
