// from lb1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp

#include "../../numath/numtx.h"

struct MovieGrabChunk {
    i32 f0;
    i32 f4;
    i32 f8;
    i32 fc;
};

// The worker thread count, handles and work chunks are one object: writes to
// the chunks reload the count.
struct MovieGrabThreads {
    i32 count;
    i32 handles[4];
    MovieGrabChunk chunks[4];
};

extern MovieGrabThreads g_movieGrabThreads;
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *fn)(void *));

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
    NUVEC position;                 // 0x0
    f32 w;                          // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
struct PC_GEOMETRY_INPUT {         // size 0x70
    PC_GEOMETRY_CORNER corners[4]; // 0x00
    NUVEC basis_weights;           // 0x40
    u32 pad4c;
    f32 output_w[4];     // 0x50
    i32 skin_indices[3]; // 0x60
    u8 skin_weights[4];  // 0x6c
};

struct PC_GEOMETRY_GROUP { // size 0xc
    u32 element_count;     // 0x0
    u32 first_element;     // 0x4
    u32 transform_index;   // 0x8
};

struct PC_DYNAMIC_GEOMETRY {
    u32 pad0[2];
    u32 matrix_count; // 0x08
    u32 padc[2];
    NUMTX *matrices; // 0x14
};

struct Unk006e9c90Arg {
    char pad0[8];
    i32 f8;
    PC_GEOMETRY_INPUT *elements; // 0x0c
    PC_GEOMETRY_GROUP *groups;   // 0x10
};

extern PC_DYNAMIC_GEOMETRY *g_unk00fb44a4;
extern Unk006e9c90Arg *g_unk00fb44a8;
extern i32 g_unk00fb44ac;
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *)(void *));

i32 __stdcall FUN_006e9550(void *arg);

u8 FUN_0064e0e0(i32 a, Unk006e9c90Arg *b, i32 *c) {
    g_unk00fb44a4 = (PC_DYNAMIC_GEOMETRY *)a;
    g_unk00fb44a8 = b;
    g_unk00fb44ac = *c;
    ((void (*)(i32, i32, i32, i32(__stdcall *)(void *)))NuMovieGrabRunThreads)(0, b->f8, 0x64, FUN_006e9550);
    for (i32 i = 0; i < g_movieGrabThreads.count; i++) {
        if (g_movieGrabThreads.chunks[i].fc > 0) {
            *c += g_movieGrabThreads.chunks[i].fc;
        }
    }
    return 1;
}
