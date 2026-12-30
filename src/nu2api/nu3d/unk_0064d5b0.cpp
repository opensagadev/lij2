// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>
#include <xmemory>
#include <float.h>
#include <stdarg.h>
#pragma pack(push, 1)
#pragma pack(pop)

i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *fn)(void *));

struct Unk006e94b0Arg {
    u8 pad00[0x10];
};

struct Unk006f3fe0Out;
extern int g_unk00fd64e0;

struct Unk006e92e0Geom {
    u8 pad00[0x14];
};

extern Unk006e92e0Geom *g_unk00fb4494;
extern void *g_unk00fb4498;
extern void *g_unk00fb449c;

struct Unk006f3fe0Vec {
    u8 pad00[0x10];
};

struct Unk006f3fe0Out {
    Unk006f3fe0Vec rows[4];
};

extern i32 g_unk00fb44a0;
i32 __stdcall FUN_0064c600(void *a);

struct Unk006f4920Arg {
    u8 pad00[0x4];
    i32 count;  // 0x4
    u32 count2; // 0x8
};

extern i32 g_unk00fd64dc;

struct Unk006f4920Job {
    i32 a; // 0x0
    i32 b; // 0x4
    u32 c; // 0x8
    i32 d; // 0xc
};

i32 __stdcall FUN_0064d180(struct Unk006e94b0Arg *a);
i32 __stdcall FUN_0064d410(struct Unk006e94b0Arg *a);

bool FUN_0064d5b0(Unk006f4920Arg *arg, void *b, void *c, bool d) {
    if (arg->count > g_unk00fd64dc || (*(Unk006f3fe0Out **)&g_unk00fd64e0) == 0) {
        return false;
    }
    (*(void **)&g_unk00fb4494) = arg;
    g_unk00fb4498 = b;
    g_unk00fb449c = c;
    g_unk00fb44a0 = d;
    ((void (*)(i32, i32, i32, i32(__stdcall *)(void *)))NuMovieGrabRunThreads)(0, arg->count, 200, FUN_0064c600);
    if (d) {
        Unk006f4920Job j;
        j.a = 0;
        j.b = 0;
        j.c = arg->count2;
        j.d = -1;
        FUN_0064d180((struct Unk006e94b0Arg *)&j);
        j.a = 0;
        j.b = 0;
        j.c = arg->count;
        j.d = -1;
        FUN_0064d410((struct Unk006e94b0Arg *)&j);
    }
    return true;
}

i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *)(void *));

struct Unk006e92e0Geom;
