// from lb1 nu2api/nu3d/nuscratch_android_unk.cpp

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"
#include "nu3d_types.h"
#include <stddef.h>

struct BGPROC_HANDLER {
    BGPROC_HANDLER *next;  // 0x0
    u32 unk4;              // 0x4
    void (*handler)(void); // 0x8
};

// One half of a 16-byte PS2 DMA tag: the transfer words, then the two VIF
// codes.
struct DmaTagHalfPc {
    u32 word0;
    u32 word1;
};

struct DmaTagPc {
    DmaTagHalfPc transfer;
    DmaTagHalfPc vif_codes;
};

extern u8 PS2_SCRATCH_BASE[0x4000];

static u8 *ps2_scratch_free = PS2_SCRATCH_BASE;
DmaTagPc g_dmaTag0094d5a0 = {{0x60000000}};
i32 g_unk009d1798 = 0;
u8 PS2_SCRATCH_BASE[0x4000] = {0};
u32 *g_dmaPacket009d57b0 = 0;
NUMTX g_unk00fc8480 = {0};
i32 PcHandlersRunning = 0;
BGPROC_HANDLER *PcFrameHandlers = 0;
i32 g_unk009d580c = 0;
i32 PcVBlankHandlersEnabled = 0;
BGPROC_HANDLER *PcVBlankHandlers = 0;
int nu_current_thread_id = 0;
i32 g_unk009d5834 = 0;
volatile i32 nuapi_forced_frame_time = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 BgProcRunHandlers(void) {
    BGPROC_HANDLER *handler;

    PcHandlersRunning = 1;
    for (handler = PcFrameHandlers; handler != NULL; handler = handler->next) {
        handler->handler();
    }
    PcHandlersRunning = 0;
    return 1;
}

void Unk_00631bb0(void) {
}

void Unk_00631bc0(void) {
}

void Unk_00631bd0(void) {
}

void Unk_00631be0(void) {
}

i32 PcRunVBlankHandlers(void) {
    BGPROC_HANDLER *handler;

    PcHandlersRunning = 1;
    ++nuapi_forced_frame_time;
    if (PcVBlankHandlersEnabled) {
        for (handler = PcVBlankHandlers; handler != NULL; handler = handler->next) {
            handler->handler();
        }
    }
    PcHandlersRunning = 0;
    return 1;
}

void Unk_00631c50(void) {
}

void Unk_00631c60(void) {
}

void Unk_00631c70(void) {
    if (PcVBlankHandlersEnabled) {
        PcRunVBlankHandlers();
    }
}

void Unk_00631c80(void) {
    if (g_unk009d580c) {
        BgProcRunHandlers();
    }
}

void Unk_00631c90(void) {
}

void Unk_00631ca0(void) {
}

void NuScratchReset(void) {
    ps2_scratch_free = PS2_SCRATCH_BASE;
}

extern "C" void *NuScratchAlloc32(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 3) & ~3);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

void *NuScratchAlloc64(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 7) & ~7);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

void *NuScratchAlloc128(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 15) & ~15);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

extern "C" void NuScratchRelease(void) {
    ps2_scratch_free = *(u8 **)((u32)ps2_scratch_free - sizeof(ps2_scratch_free));
}

// TCS layout, from saga-pc gameapi/edtools/edui.h

i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);

void Unk_00631d60(void) {
}

void Unk_00631d70(void) {
}

void Unk_00631d80(void) {
}

void Unk_00631d90(void) {
}

i32 Unk_00631da0(void) {
    return -1;
}

i32 Unk_00631db0(void) {
    return 1;
}

void Unk_00631dd0(void) {
}

void Unk_00631de0(void) {
}

void Unk_00631df0(void) {
}

void Unk_00631e00(void) {
}

i32 Unk_00631e10(void) {
    return 0;
}

void Unk_00631e20(void) {
}

void Unk_00631e30(void) {
}

void Unk_00631e40(void) {
}

// name is a pairing hint (saga-pc-guess): verify
u32 *FUN_00631e50(u32 *end) {
    *(u16 *)g_dmaPacket009d57b0 = (u16)((u32)((u8 *)end - (u8 *)g_dmaPacket009d57b0) / 16 - 1);
    g_dmaPacket009d57b0 = 0;
    return end;
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
u32 *FUN_00631e80(u32 *packet, u32 vif_code0, u32 vif_code1) {
    DmaTagPc *tag = (DmaTagPc *)packet;
    DmaTagHalfPc vif_codes = {vif_code0, vif_code1};
    g_dmaPacket009d57b0 = packet;
    tag->transfer = g_dmaTag0094d5a0.transfer;
    tag->vif_codes = vif_codes;
    g_dmaTag0094d5a0.vif_codes = vif_codes;
    return packet + 4;
}

void Unk_00631ec0(void) {
}

i32 Unk_00631ed0(void) {
    return g_unk009d1798;
}

i32 g_unk00f2c344 = 0;

extern "C" i32 PcInput_GetValue_00631ed0() {
    return g_unk00f2c344;
}

void Unk_00631ee0(void) {
}

void Unk_00631f00(void) {
    g_unk009d5834 = 1;
}

void Unk_00631f10(NUVEC *out, NUVEC *in) {
    out->x = in->z * g_unk00fc8480.m20 + (in->x * g_unk00fc8480.m00 + in->y * g_unk00fc8480.m10) + g_unk00fc8480.m30;
    out->y = in->z * g_unk00fc8480.m21 + (in->x * g_unk00fc8480.m01 + in->y * g_unk00fc8480.m11) + g_unk00fc8480.m31;
    out->z = in->z * g_unk00fc8480.m22 + (in->x * g_unk00fc8480.m02 + in->y * g_unk00fc8480.m12) + g_unk00fc8480.m32;
}

i32 Unk_00631f90(void) {
    return 0;
}

void Unk_00631fa0(void) {
}

void Unk_00631fb0(void) {
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
i32 NuPs2ApplyDeadZone(i32 v, i32 deadrng) {
    i32 dx;

    v -= 128;
    if (v > deadrng) {
        dx = (v - deadrng) * 127 / (127 - deadrng);
    } else if (v < -deadrng) {
        dx = (v + deadrng) * 127 / (127 - deadrng);
    } else {
        dx = 0;
    }
    return dx;
}
