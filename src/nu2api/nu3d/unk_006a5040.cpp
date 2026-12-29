// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
struct NUHGOBJ_EVAL;
struct NUHGOBJ_EVAL;
typedef struct nuvec_s NUVEC;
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

typedef struct NUHGOBJ_JOINT_OVERRIDE {
    u8 pad00[0x31];
    u8 flags; // 0x31
    u8 pad32[0x2];
} NUHGOBJ_JOINT_OVERRIDE;

typedef struct numtx_s NUMTX;
extern void lij1_fn_006d46c0(void);

struct Unk00704980Obj {
    u8 pad00[0x16c];
};

struct Unk0072ee60Anim {
    u8 pad00[0x4];
    u16 count; // 0x4
    u8 pad06[0xd];
    u8 flag; // 0x13
};

void FUN_006917d0(Unk00704980Obj *obj, Unk0072ee60Anim *a1, f32 t1, Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5, void *a6,
                  void *a7, void *a8);

struct Unk00707960List {
    u8 pad00[0x4];
    i32 count; // 0x4
    u8 pad08[0x4];
};

int FUN_00646e80(Unk00707960List *list, int tid);
void FUN_00694aa0(Unk00707960List *list);

struct Unk00707a60Sub {
    u8 pad00[0x8];
    int f4, f8, fc, f10; // 0x8
    u8 pad18[0x20];
    int f34, f38; // 0x38
    u8 pad40[0xc];
    int f48, f4c, f50, f54, f58, f5c; // 0x4c
    u8 pad64[0x134];
    int f198; // 0x198
    u8 pad19c[0x48];
    int f1e4, f1e8; // 0x1e4
};

struct Unk00707a60Item {
    u8 pad00[0x27c];
    Unk00707a60Sub sub; // 0x27c
};

void FUN_006a54e0(Unk00707960List *list) {
    for (int i = 0; i < *(int *)((char *)list + 0x14); i++) {
        Unk00707a60Sub *s = &(*(Unk00707a60Item ***)((char *)list + 0xc))[i]->sub;
        s->f48 = FUN_00646e80(list, s->f48);
        s->f34 = FUN_00646e80(list, s->f34);
        s->f4c = FUN_00646e80(list, s->f4c);
        s->f38 = FUN_00646e80(list, s->f38);
        s->f50 = FUN_00646e80(list, s->f50);
        s->f198 = FUN_00646e80(list, s->f198);
        s->f54 = FUN_00646e80(list, s->f54);
        s->f4 = FUN_00646e80(list, s->f4);
        s->f8 = FUN_00646e80(list, s->f8);
        s->fc = FUN_00646e80(list, s->fc);
        s->f10 = FUN_00646e80(list, s->f10);
        s->f58 = FUN_00646e80(list, s->f58);
        s->f5c = FUN_00646e80(list, s->f5c);
        s->f1e4 = FUN_00646e80(list, s->f1e4);
        s->f1e8 = FUN_00646e80(list, s->f1e8);
    }
    FUN_00694aa0(list);
}

typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *, f32);

typedef struct ANI3_HEADER {
    u8 pad00[0x3c];
} ANI3_HEADER;

void NuHGobjEvalAnim2Root(struct Unk00704b60Obj *, struct Unk0072eb50Anim *, float, int, struct NUHGOBJ_JOINT_OVERRIDE *, struct numtx_s *,
                          void(__cdecl *)(struct numtx_s *, void *, struct nuvec_s *, void *, struct nuvec_s *, float), void *);
typedef void (*NuHGobjEvalAnim2Root_fn)(NUHGOBJ_EVAL *, ANI3_HEADER *, f32, i32, NUHGOBJ_JOINT_OVERRIDE *, struct numtx_s *,
                                        ANI3_ROOT_CALLBACK, void *);

void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices) {
    ((NuHGobjEvalAnim2Root_fn)NuHGobjEvalAnim2Root)(object, animation, time, override_count, overrides, matrices, NULL, NULL);
}

void FUN_006a5070(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h, i32 i) {
    if ((*b & 0xffffff00) == 0x414e4900) {
        FUN_006917d0((Unk00704980Obj *)a, (Unk0072ee60Anim *)b, c, (Unk0072ee60Anim *)d, e, f, (void *)g, (void *)h, (void *)i, 0, 0);
        return;
    }
    lij1_fn_006d46c0();
}
