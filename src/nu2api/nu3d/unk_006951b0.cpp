// from lb1 nu2api/nu3d/unk_006951b0.cpp

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx_api.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4_state.h"
#include "pc/pc_types.h"
#include "shader_builder_unk.h"
#include <stddef.h>

// TCS layout, from saga-pc gamelib/util/CRC16.h
class CRC16 {
  public:
    CRC16();
    static u32 hash(const unsigned char *, i32);
    static u32 hashInverse(const unsigned char *, i32);
};

u32 CRC16TablePC[256] = {0};

// from saga-pc nu2api/CRC16.cpp
u32 CRC16::hash(const unsigned char *data, i32 length) {
    i32 crc = 0xffff;
    for (i32 i = 0; i < length; ++i) {
        crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *data++) & 0xff]) & 0xffff;
    }
    return crc;
}

// from saga-pc nu2api/CRC16.cpp
u32 CRC16::hashInverse(const unsigned char *data, i32 length) {
    data += length;
    i32 crc = 0xffff;
    for (i32 i = 0; i < length; ++i) {
        crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *--data) & 0xff]) & 0xffff;
    }
    return crc;
}

static f32 *NuColourUnpackToFloats4(u32 colour, f32 *out) {
    out[0] = (f32)(colour & 0xff) / 255.0;
    out[1] = (f32)((colour >> 8) & 0xff) / 255.0;
    out[2] = (f32)((colour >> 16) & 0xff) / 255.0;
    out[3] = (f32)(colour >> 24) / 255.0;
    return out;
}

static f32 *NuColourUnpackToFloats(u32 colour, f32 *out, f32 alpha) {
    out[0] = (f32)(colour & 0xff) / 255.0;
    out[1] = (f32)((colour >> 8) & 0xff) / 255.0;
    out[2] = (f32)((colour >> 16) & 0xff) / 255.0;
    out[3] = alpha;
    return out;
}
