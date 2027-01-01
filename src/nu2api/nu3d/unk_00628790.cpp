// from lij1 nu2api/nu3d/unk_0066abe0.cpp

#include "../../nu2api/nucore/common.h"

struct PC_SHADER_KEY_VERTEX {
    u8 bytes[4]; // 0x0
    PC_SHADER_KEY_VERTEX(i32 vertex_flags);
};

PC_SHADER_KEY_VERTEX::PC_SHADER_KEY_VERTEX(i32 vertex_flags) {
    bytes[0] = vertex_flags;
    bytes[1] = vertex_flags >> 8;
    bytes[2] = vertex_flags >> 16;
    bytes[3] = vertex_flags >> 24;
}
