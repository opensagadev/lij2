// from lij1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
struct UnkGraphicsRenderTexture;
struct UnkGraphicsRenderTexture;
struct Unk006d5db0Shaders;
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage);

struct Unk006d5db0Shaders {
    void *vertex; // 0x0
    void *pixel;  // 0x4
};

extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern void *lij1_var_029ddcc8;
extern void *lij1_var_029ddccc;

static void Nu3dSetShaders(Unk006d5db0Shaders *shaders) {
    if (shaders != 0) {
        if (lij1_var_029ddcc8 != shaders->vertex) {
            PCDeviceSetVertexShader(shaders->vertex);
            lij1_var_029ddcc8 = shaders->vertex;
        }
        if (lij1_var_029ddccc != shaders->pixel) {
            PCDeviceSetPixelShader(shaders->pixel);
            lij1_var_029ddccc = shaders->pixel;
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        lij1_var_029ddcc8 = 0;
        lij1_var_029ddccc = 0;
    }
}

void FUN_006aa300();
void lij1_fn_006bcb00(void *p);
extern int (*PCDeviceSamplerInvalidation)[2];
extern u32 g_unk00f23908[2];
extern Unk006d5db0Shaders *g_unk00fd63d0;

void FUN_006b3850(UnkGraphicsRenderTexture *tex0, UnkGraphicsRenderTexture *tex1, void *framebuffer) {
    lij1_fn_006bcb00(framebuffer);
    Nu3dSetShaders(g_unk00fd63d0);
    if (tex0 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex0);
        if (((u32 *)&PCDeviceSamplerInvalidation)[0] != t[0] || ((u32 *)&PCDeviceSamplerInvalidation)[1] != t[1]) {
            PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
        }
    }
    PCGraphicsBindEffectTexture(tex0, 0);
    if (tex1 != 0) {
        u32 *t = PCGraphicsEffectTextureSampler(tex1);
        if (g_unk00f23908[0] != t[0] || g_unk00f23908[1] != t[1]) {
            PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
        }
    }
    PCGraphicsBindEffectTexture(tex1, 1);
    FUN_006aa300();
    PCGraphicsBindEffectTexture(0, 0);
    PCGraphicsBindEffectTexture(0, 1);
}
