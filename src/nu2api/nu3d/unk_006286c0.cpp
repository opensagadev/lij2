// from lij1 nu2api/nu3d/unk_00673dd0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>

typedef struct shader_uniform_record_s { // size 0x5c
    const char *vertex_name;             // 0x00
    const char *fragment_name;           // 0x04
    i32 value_count;                     // 0x08
    i32 register_count;                  // 0x0c
    i32 stage_mask;                      // 0x10
    i32 register_index;                  // 0x14
    i32 binding_scope;                   // 0x18
    f32 values[16];
    u8 pad_5c[0x30c]; // 0x1c

    bool HasRegister() const {
        return register_index >= 0;
    }
} ShaderUniformRecord;

extern ShaderUniformRecord ShaderUniformRecords[119];

ShaderUniformRecord *NuShaderUniformGetByString(const char *name) {
    i32 i;
    for (i = 0; i < 119; ++i) {
        if ((ShaderUniformRecords[i].fragment_name != NULL && strcmp(ShaderUniformRecords[i].fragment_name, name) == 0) ||
            (ShaderUniformRecords[i].vertex_name != NULL && strcmp(ShaderUniformRecords[i].vertex_name, name) == 0)) {
            return &ShaderUniformRecords[i];
        }
    }
    return NULL;
}
