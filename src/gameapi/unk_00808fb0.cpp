// from lij1 legogame/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct nuspecial_s {
    u8 pad00[0x50];
};

typedef struct numtx_s NUMTX;
struct nuvec_s;

struct PART_s {
    u8 pad00[0x150];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xf4];
};

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x0
    u8 pad0c[0x2];
    u8 active; // 0xe
    u8 pad0f;
};

struct WORLDINFO_s {
    u8 pad00[0x2ad0];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2ad0
    u8 pad2ad4[0x285c];
};

extern "C" WORLDINFO_s *g_unk00ec82f4;
struct PART_s;
i32 PartDraw_Flickerer(PART_s *part);

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *sp, numtx_s *mtx);

int FUN_00808fb0(numtx_s *mtx) {
    int r = PartDraw_Flickerer((PART_s *)mtx);
    if (r != 0) {
        if (g_unk00ec82f4->lev_objs[0xfe].active != 0) {
            numtx_s tmp = *mtx;
            ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&g_unk00ec82f4->lev_objs[0xfe].special, &tmp);
        }
    }
    return r;
}
