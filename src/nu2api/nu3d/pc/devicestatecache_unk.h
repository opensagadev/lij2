// The last states sent to the device, so that a repeat can be skipped.

#pragma once

#include "../../nucore/common.h"

struct PC_DEVICE_STATE_CACHE {
    void *vertex_declaration;
    void *index_buffer;
    void *vertex_buffer;
    u32 stream_stride;
    u32 stream_number;
    u32 stream_offset;
    u8 pad18[0x38 - 0x18];
    void *textures[5];
    i32 sampler_states[8][14];
    i32 state_key;
    i32 render_states[12];
    PC_DEVICE_STATE_CACHE();
    // noinline: the start-up stub jumps to 0x52fdc0.
    __declspec(noinline) void Invalidate();
};

extern PC_DEVICE_STATE_CACHE g_unk00fda2d0;

extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
