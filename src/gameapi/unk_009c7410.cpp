// from lij1 gameapi/unk_00581890.cpp

#include "../nu2api/nucore/common.h"

struct Unklb1x005890d0 {
    char *Get(i32 index);
    i32 FUN_009c7410(i32 count);
    i32 Unk_0057f2c0(i32 count);
};

i32 Unklb1x005890d0::FUN_009c7410(i32 count) {
    return (count - 1 > 0 ? count - 1 : 0) / 32;
}
