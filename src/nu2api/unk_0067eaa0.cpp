// from saga-pc nu2api/nucore_includes.c

#include "../nu2api/nucore/common.h"
#include <stdarg.h>
#pragma pack(push, 4)
#pragma pack(pop)
u32 ImplodeDecodeC(void);
u32 ImplodeDecodeOffset(void);
extern "C" void decode(u32 size, unsigned char *buf);
extern "C" i32 ImplodePendingCopy;

extern "C" void decode(u32 size, unsigned char *buf) {
    static u32 ImplodeRingCursor = 0;

    u32 c;
    u32 n;

    n = 0;

    while (--ImplodePendingCopy >= 0) {
        buf[n] = buf[ImplodeRingCursor];
        ImplodeRingCursor = (ImplodeRingCursor + 1) & 0x1fff;

        if (++n == size) {
            return;
        }
    }

    while (1) {
        c = ImplodeDecodeC();

        if (c <= 255) {
            buf[n] = c;

            if (++n == size) {
                return;
            }
        } else {
            ImplodePendingCopy = c - 0xfd;
            ImplodeRingCursor = (n - ImplodeDecodeOffset() - 1) & 0x1fff;

            while (--ImplodePendingCopy >= 0) {
                buf[n] = buf[ImplodeRingCursor];
                ImplodeRingCursor = (ImplodeRingCursor + 1) & 0x1fff;

                if (++n == size) {
                    return;
                }
            }
        }
    }
}

u32 ImplodeDecodeOffset();
u32 ImplodeDecodeC();
