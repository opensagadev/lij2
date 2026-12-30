// from lb1 gameapi/screen_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct numtx_s;
typedef struct numtx_s NUMTX;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct numtx_s NUMTX;

struct GameFog_unk {
    u8 pad00[0x18];
    f32 density; // 0x18
    u8 pad1c[0x24];
};

extern GameFog_unk GameFog;
struct nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0xc];
};

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void FUN_005e6400(void);

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *sp, numtx_s *mtx);

void FUN_0083a6e0(char *obj) {
    if (*(char **)(obj + 0x3eb8) != 0) {
        f32 saved = GameFog.density;
        GameFog.density = 0.0f;
        FUN_005e6400();
        i32 i = 0;
        if (*(i32 *)(obj + 0x3eb8) > 0) {
            i32 off = 0;
            do {
                void *m = NuSpecialGetDrawMtx((nuhspecial_s *)(*(char **)(obj + 0x3ebc) + off));
                ((NuSpecialDrawAt_fn)NuSpecialDrawAt)((nuhspecial_s *)(*(char **)(obj + 0x3ebc) + off), (numtx_s *)m);
                i++;
                off += 12;
            } while (i < *(i32 *)(obj + 0x3eb8));
        }
        GameFog.density = saved;
        FUN_005e6400();
    }
}
