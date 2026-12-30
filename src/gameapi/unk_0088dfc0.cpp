// from lb1 batman/unk_00608b00.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

int qrand(void);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
typedef struct nuvec_s NUVEC;

struct nuhspecial_s {
    u8 pad00[0xc];
};

struct PushBlockDirView {
    u8 pad00[0xe8];
};

extern "C" void KnockPushBlock(PushBlockDirView *block, nuvec_s *v);
extern "C" i32 FindPlatInst(i32 instance);
i32 lb1_fn_NuSpecialGetInstanceix(nuhspecial_s *handle);

static __inline f32 PushblocksFabs(f32 value) {
    f32 result;
    *(i32 *)&result = *(i32 *)&value & 0x7fffffff;
    return result;
}

struct PushBlockPickView {
    u8 pad00[0x4];
    char *p4; // 0x4
    u8 pad08[0xf8];
    i16 platinst; // 0x100
    u8 pad102[0x2];
};

i32 PushBlock_BoltHitPlat(void *world_ptr, void *blocks_ptr, PushBlockPickView *ctx) {
    char *world = (char *)world_ptr;
    char *blk = (char *)blocks_ptr;
    if (blk != NULL) {
        for (i32 i = 0; i < *(i32 *)(world + 0x40); i++, blk += 0x1d8) {
            u32 fl = *(u32 *)(blk + 0xe4);
            if ((fl & 0x40000) && (fl & 0x1000000) && !(fl & 0x2000000)) {
                i32 pi = FindPlatInst(lb1_fn_NuSpecialGetInstanceix((nuhspecial_s *)(blk + 0x24)));
                if (pi != -1 && pi == ctx->platinst) {
                    if (ctx->p4 != NULL) {
                        nuvec_s v;
                        NuVecSub(&v, (nuvec_s *)(ctx->p4 + 0x1ff0), *(nuvec_s **)(blk + 0x58));
                        if (v.x == v.z) {
                            if (v.x < 0.0f) {
                                v.x = -(qrand() * (f64)1.52590219e-05f);
                                v.z = -(qrand() * (f64)1.52590219e-05f);
                            } else {
                                v.x = qrand() * (f64)1.52590219e-05f;
                                v.z = qrand() * (f64)1.52590219e-05f;
                            }
                        }
                        if (PushblocksFabs(v.x) > PushblocksFabs(v.z)) {
                            v.z = 0.0f;
                        } else {
                            v.x = 0.0f;
                        }
                        NuVecNorm(&v, &v);
                        KnockPushBlock((PushBlockDirView *)blk, &v);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
