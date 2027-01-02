#pragma once
// A file whose original saw <xmmintrin.h> includes it itself: one of its inlines has an aligned local, which keeps
// ebx out of the register arguments of every static function in the file. In lb1 every file has it, here some don't
// (unk_008a00e0.cpp, unk_004b69c0.cpp, gizflock_unk.cpp).
// Basic typedefs after ref/saga/src/nu2api/nucore/common.h (VC8 has no
// stdint.h).

// Where the original's source lay when it was compiled. Its __FILE__ strings,
// written out in src/, start with it.
#define SOURCE_DIR "c:\\projects\\repo\\trunk_cleaner"

typedef unsigned char u8;
typedef unsigned short u16; // NOLINT(google-runtime-int)
typedef unsigned int u32;
typedef unsigned __int64 u64; // NOLINT(google-runtime-int)
typedef signed char i8;
typedef short i16; // NOLINT(google-runtime-int)
typedef int i32;
typedef __int64 i64; // NOLINT(google-runtime-int)
typedef float f32;
typedef double f64;

typedef union variptr_u {
    void *void_ptr;
    char *char_ptr;
    i16 *i16_ptr;
    u8 *u8_ptr;
    i32 *i32_ptr;
    u32 *u32_ptr;
    f32 *f32_ptr;
    struct numtx_s *mtx_ptr;
    struct nulgtvertex_s *vertex_ptr;      // NuPrim stream vertices
    struct nudisplaylistitem_s *dlist_ptr; // display list stream items
    unsigned int addr;
    i32 int_addr;
} VARIPTR;
