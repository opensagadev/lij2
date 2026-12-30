// from lij1 nu2api/nu3d/unk_0066b210.cpp

#include "../../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <string.h>

class PC_SHADER_MATERIAL_FILTER {
  public:
    struct Desc {
        u8 pad00[0x38 - 0x0];
        i32 lightmap_tid0;
        // 0x034
        i32 lightmap_tid1;
        u8 pad40[0x44 - 0x40];
        u8 blend_ops[3];
        u8 pad47[0x48 - 0x47];
        i32 specular_tid;
        u8 pad4c[0xa9 - 0x4c];
        u8 samplers[6];
        u8 padaf[0x13c - 0xaf];
        u32 flags13c;
        u8 pad140[0x1b4 - 0x140];
        u8 flags1b4;
        u8 pad1b5[0x1b8 - 0x1b5];
        u32 flags1b8;
        // 0x1b8
        u32 flags1bc;
        u8 pad1c0[0x1e4 - 0x1c0];
        i32 extra_texture;
        // 0x1e4
        i32 environment_texture; // 0x1e8
    };

    Desc *desc; // 0x00
    u32 pad4;
    i32 count; // 0x08
    u32 padc;
    u8 filtered; // 0x10
    u8 pad11;
    u8 first_path;    // 0x12
    u8 deferred_path; // 0x13
    u8 second_path;   // 0x14
    u8 pad15;
    u8 flag16; // 0x16
    u8 flag17; // 0x17
    u8 pad18[4];
    i32 parameter; // 0x1c

    __forceinline u8 LayerByteBit(i32 bit) const {
        return (u8)(filtered == 0 ? (((const u8 *)desc)[0x1b7] >> bit) & 1 : 0);
    }

    __forceinline u8 LayerBit(i32 bit) const {
        return (u8)(filtered == 0 ? (desc->flags1b8 >> bit) & 1 : 0);
    }

    __forceinline u64 LayerFlags() const {
        u64 flags;
        if (filtered) {
            memset(&flags, 0, sizeof(flags));
            ((u32 *)&flags)[0] |= 0x1000;
        } else {
            memcpy(&flags, &desc->flags1b8, sizeof(flags));
            ((u32 *)&flags)[1] &= 0xffbfffff;
            ((u32 *)&flags)[0] &= 0xfffffe3f;
        }
        return flags;
    }

    __forceinline u8 Flag14() const {
        return (u8)(!filtered && !flag16 ? (desc->flags1b8 >> 14) & 1 : 0);
    }

    __forceinline bool NormalLayer1() const {
        return LayerBit(1) && desc->lightmap_tid1 > parameter;
    }

    __forceinline bool LightLayer() const {
        return LayerBit(20) && desc->lightmap_tid0 <= parameter;
    }

    u32 GetVertexFlags();
    bool HasLayer(i32 layer);
};

struct Unk0066b210View : PC_SHADER_MATERIAL_FILTER {
    i32 FUN_00638bd0();
    i32 FUN_00638c00();
};

i32 Unk0066b210View::FUN_00638bd0() {
    return LayerByteBit(4) && desc->lightmap_tid0 > parameter;
}

i32 Unk0066b210View::FUN_00638c00() {
    return LayerByteBit(4) && desc->lightmap_tid0 <= parameter;
}
