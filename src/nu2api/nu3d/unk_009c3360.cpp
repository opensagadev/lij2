// from lij1 nu2api/nu3d/unk_0066d7f0.cpp

#include "../../nu2api/nucore/common.h"

unsigned int FUN_006af1a0(char const *);
typedef void (*FUN_006af1a0_fn)(void *destination, const void *source, u32 count);

extern "C" i32 FUN_009be310(const char *str);

struct ShaderRegisterBlock {
    char name[0x10]; // 0x0
    u8 pad10[0x1c];
    i32 register_count; // 0x2c
    ShaderRegisterBlock();
    void SetRegisterBlock(const char *block_name, i32 count);
};

void ShaderRegisterBlock::SetRegisterBlock(const char *block_name, i32 count) {
    ((FUN_006af1a0_fn)FUN_006af1a0)(name, block_name, FUN_009be310(block_name) + 1);
    register_count = count;
}
