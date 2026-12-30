// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>

typedef struct nuvec4_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} NUVEC4;

struct NuShaderManager {
    void NuShaderManagerSetElementfv(i32 semantic, i32 element, const f32 *values);
};

extern NuShaderManager *g_unk00fd7c58;
#define SHADER_UNIFORM_VERTEX_GROUP_STATES 78

typedef struct PC_DL_VERTEX_GROUPS_PACKET {
    // size 0x18
    i32 count;
    u8 pad04[0x4];
    NUVEC4 values[1]; // 0x8
} PC_DL_VERTEX_GROUPS_PACKET;

void NuDisplayListVertexGroups(void *arg) {
    PC_DL_VERTEX_GROUPS_PACKET *packet = (PC_DL_VERTEX_GROUPS_PACKET *)arg;
    NUVEC4 *values = packet->values;
    i32 groups = (i32)((u32)packet->count + 3u) / 4;
    i32 i;
    for (i = 0; i < groups && i < 32; ++i, ++values) {
        g_unk00fd7c58->NuShaderManagerSetElementfv(SHADER_UNIFORM_VERTEX_GROUP_STATES, i, &values->x);
    }
}

#define SHADER_UNIFORM_OFFSET_TABLE 77

typedef struct PC_DL_VERTEX_OFFSETS_PACKET {
    // size 0x14
    i32 count;
    NUVEC4 values[1]; // 0x4
} PC_DL_VERTEX_OFFSETS_PACKET;

void NuDisplayListVertexOffsets(void *arg) {
    PC_DL_VERTEX_OFFSETS_PACKET *packet = (PC_DL_VERTEX_OFFSETS_PACKET *)arg;
    i32 count = packet->count;
    i32 i;
    NUVEC4 *values = packet->values;
    for (i = 0; i < count && i < 8; ++i, ++values) {
        g_unk00fd7c58->NuShaderManagerSetElementfv(SHADER_UNIFORM_OFFSET_TABLE, i, &values->x);
    }
}
