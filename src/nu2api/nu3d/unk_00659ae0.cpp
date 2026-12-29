// from lij1 nu2api/nu3d/unk_0066abe0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

class PC_SHADER_MATERIAL_FILTER {
  public:
    struct VertexBits {
        u32 unk0 : 8;
        u32 has_diffuse : 1;
        u32 tex_coord_sets : 2;
        u32 unk11 : 5;
        u32 skin_a : 1;
        u32 skin_b : 1;
        u32 raw : 1;
        u32 group : 1;
        u32 unk20 : 2;
        u32 skin_alt : 1;
        u32 unk23 : 1;
        u32 water : 1;
        u32 plant : 1;
        u32 unk26 : 6;
    };

    struct Desc {
        u8 pad0[0x38];
        i32 unk38;
        u8 pad3c[0xc];
        i32 unk48;
        u8 pad4c[0xf0];

        union {
            u32 flags13c;
            VertexBits vertex;
        };

        u8 pad140[0x74];
        u8 flags1b4;
        u8 pad1b5[3];
        u32 flags1b8;
        u32 flags1bc;
        u8 pad1c0[0x24];
        i32 extra_texture;
        i32 environment_texture;
    };

    Desc *desc;
    u32 pad4;
    i32 count;
    u32 padc;
    u8 filtered;
    u8 flag11;
    u8 flag12;
    u8 flag13;
    u8 flag14;
    u8 flag15;
    u8 flag16;
    u8 flag17;
    u32 pad18;
    i32 unk1c;

    // Force-inlined copies of the layer tests GetVertexFlags expands.
    __forceinline bool LayerPresent(i32 layer) {
        switch (layer) {
            case 0:
                return true;
            case 1:
                return (desc->flags1b8 & 0x40) && ((u8 *)desc)[0x44] != 0xff;
            case 2:
                return (desc->flags1b8 & 0x80) && ((u8 *)desc)[0x45] != 0xff;
            case 3:
                return (desc->flags1b8 & 0x100) && ((u8 *)desc)[0x46] != 0xff;
            default:
                return false;
        }
    }

    __forceinline bool LayerUsed(i32 layer) {
        if (layer != 0 && count <= 1) {
            return false;
        }
        if (filtered) {
            return LayerPresent(layer) && layer == 0 && (desc->flags1b4 & 1);
        }
        return LayerPresent(layer);
    }

    __forceinline bool EnoughLayers(i32 layer) {
        if (filtered && (desc->flags1b4 & 0xf) == 0) {
            return false;
        }
        return LayerUsed(layer) && (i32)((desc->flags13c >> 9) & 3) >= layer;
    }

    __forceinline bool LayerVertexFlag8(i32 layer) {
        if ((filtered && (desc->flags1b4 & 0xf) == 0) || layer != 0) {
            return false;
        }
        return (desc->flags13c >> 8) & 1 ? true : false;
    }

    bool HasVertexRaw() {
        return desc->vertex.raw;
    }

    bool HasVertexSkin() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && !desc->vertex.skin_alt;
    }

    bool HasVertexSkinAlt() {
        return (desc->vertex.skin_a || desc->vertex.skin_b) && desc->vertex.skin_alt;
    }

    bool HasVertexGroup() {
        return desc->vertex.group;
    }

    bool HasWaterCoefAmplitude() {
        return desc->vertex.water;
    }

    bool HasVertexPlant() {
        return desc->vertex.plant;
    }

    u8 HasPrelightFx() {
        return filtered || flag16 ? 0 : (u8)(desc->flags1b8 >> 31);
    }

    u32 GetVertexFlags();
    bool HasLayerVertexFlag8(i32 layer);

    struct LayerWord {
        u32 flags;
        u32 flags4;
    };

    LayerWord GetLayerWord();

    bool UnfilteredHasLayer(i32 layer);
    __declspec(noinline) bool HasLayer(i32 layer);
    i32 HasEnoughLayers(i32 layer);
    i32 Unk_0066ae40();
    i32 Unk_0066ae90();
    i32 Unk_0066aea0();
    i32 Unk_0066aeb0();
    i32 Unk_0066aec0();
    i32 Unk_0066b050();
    i32 Unk_0066ae60();
    i32 Unk_0066aed0();
    i32 Unk_0066aef0();
    i32 Unk_0066af10();
    i32 Unk_0066af30();
    i32 Unk_0066af50();
    i32 Unk_0066af80();
    i32 Unk_0066afa0();
    i32 Unk_0066afd0();
    i32 Unk_0066aff0();
    i32 Unk_0066b010();
    bool HasExtraTexture();
    bool HasEnvironmentTexture();
};

bool PC_SHADER_MATERIAL_FILTER::HasLayer(i32 layer) {
    if (layer != 0 && count <= 1) {
        return false;
    }
    bool r = UnfilteredHasLayer(layer);
    if (filtered) {
        return r && (layer == 0 ? desc->flags1b4 & 1 : 0);
    }
    return r;
}
