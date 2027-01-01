// from lij1 gameapi/unk_0060d480.cpp

#include "../nu2api/nucore/common.h"
struct nupad_s;
struct nupad_s;

struct TagObj {
    u8 pad00[0x58];
};

extern i32 lij1_var_00933cac;
extern i16 lij1_var_00934ad8;

bool FUN_007ad700(struct CHARACTERMODEL_s *, int);
typedef i32 (*FUN_007ad700_fn)(TagObj *obj);

void FUN_007afbd0(void *, int);
typedef void (*FUN_007afbd0_fn)(nupad_s *pad, f32 strength, i32 frames);

f32 FUN_007aef20(i32 a, i32 b, f32 c, f32 d, i32 e);
extern void (*g_unk01056e88)(char *);

i32 FUN_00793690(char *obj, char *player) {
    if (!((FUN_007ad700_fn)FUN_007ad700)((TagObj *)obj)) {
        return 0;
    }
    if (player != 0) {
        ((FUN_007afbd0_fn)FUN_007afbd0)(**(nupad_s ***)(player + 0x1114), 0.6f, 0);
    }
    *(u8 *)(obj + 0x9c5) = (u8)lij1_var_00933cac;
    *(i16 *)(obj + 0x9ba) = lij1_var_00934ad8;
    *(f32 *)(obj + 0x810) = FUN_007aef20(*(i16 *)(obj + 0x150c), *(i16 *)(obj + 0x9ba), 0.0f, 0.0f, 1);
    *(u32 *)(obj + 0x85c) &= 0xffffffbf;
    *(f32 *)(obj + 0x804) = 0.0f;
    if (g_unk01056e88 != 0) {
        g_unk01056e88(obj);
    }
    return 1;
}

i32 FUN_00793690(char *obj, char *player);
