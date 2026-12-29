// from lij1 nu2api/nu3d/unk_00701d50.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <float.h>
void buildBitCountTable(void);
extern i32 NuAnimDataBitCountInitialized;
void FUN_005decb0(void *a, u32 base, u32 extra);

struct AnimFixHdr007023a0 {
    u32 magic;       // 0x0
    i16 curve_count; // 0x4
    i16 node_count;  // 0x6
    u8 pad08[0x4];
    u32 curves;      // 0xc
    u32 curve_types; // 0x10
    u32 node_flags;  // 0x14
};

struct AnimFixKeys007023a0 {
    u32 key_mask;    // 0x0
    u32 key_offsets; // 0x4
    u32 key_data;    // 0x8
};

static inline void AnimFixReloc0072c390(u32 &value, u32 delta) {
    value = value != 0 ? value + delta : 0;
}

struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *data_, unsigned int delta_, i32 external_delta, unsigned int flags_) {
    AnimFixHdr007023a0 *data = (AnimFixHdr007023a0 *)data_;
    u32 delta = (u32)delta_;
    u32 flags = (u32)flags_;
    AnimFixHdr007023a0 *anim;
    AnimFixKeys007023a0 **slot;
    i32 curve_count;
    i32 curve_index;

    if (NuAnimDataBitCountInitialized == 0) {
        buildBitCountTable();
    }
    data = data != NULL ? (AnimFixHdr007023a0 *)((u32)data + delta) : NULL;
    anim = data;
    if (anim != NULL) {
        if ((anim->magic & 0xffffff00) == 0x414e4900) {
            if (external_delta != 0) {
                FUN_005decb0(anim, delta, flags);
            } else {
                FUN_005decb0(anim, (u32)anim, flags);
            }
            return (struct AnimFixHdr0072c390 *)(anim);
        }
        anim->curves = anim->curves != 0 ? anim->curves + delta : 0;
        anim->curve_types = anim->curve_types != 0 ? anim->curve_types + delta : 0;
        anim->node_flags = anim->node_flags != 0 ? anim->node_flags + delta : 0;
        curve_count = anim->node_count * anim->curve_count;
        for (curve_index = 0; curve_index < curve_count; ++curve_index) {
            if (*((u8 *)(anim->curve_types + (u32)curve_index)) != 0) {
                slot = &((AnimFixKeys007023a0 **)anim->curves)[curve_index];
                AnimFixReloc0072c390(*(u32 *)slot, delta);
                AnimFixKeys007023a0 *keys = *slot;
                keys->key_mask = (*slot)->key_mask ? keys->key_mask + delta : 0;
                keys = *slot;
                keys->key_offsets = keys->key_offsets != 0 ? keys->key_offsets + delta : 0;
                keys = *slot;
                keys->key_data = keys->key_data != 0 ? keys->key_data + delta : 0;
            }
        }
    }
    return (struct AnimFixHdr0072c390 *)(anim);
}
