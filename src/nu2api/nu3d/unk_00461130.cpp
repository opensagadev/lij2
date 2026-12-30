// from lb1 nu2api/nu3d/unk_00696180.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

struct ShaderSourceNode {
    // size 0x24
    u32 flags;
    i32 type;                    // 0x4
    i32 array_count;             // 0x8
    const char *name;            // 0xc
    i32 semantic;                // 0x10
    const char *custom_semantic; // 0x14
    i32 vertex_register;         // 0x18
    i32 pixel_register;          // 0x1c
    i32 expansion_state;         // 0x20
    ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32);
};

ShaderSourceNode::ShaderSourceNode(u32 input_flags, i32 input_type, i32 input_array_count, const char *input_name, i32 input_semantic,
                                   const char *input_custom_semantic, i32 input_vertex_register, i32 input_pixel_register) {
    flags = input_flags;
    type = input_type;
    array_count = input_array_count;
    name = input_name;
    semantic = input_semantic;
    custom_semantic = input_custom_semantic;
    vertex_register = input_vertex_register;
    pixel_register = input_pixel_register;
    expansion_state = 0;
}
