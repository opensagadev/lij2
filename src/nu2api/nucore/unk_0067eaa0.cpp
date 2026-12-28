// from lb1 nu2api/nucore/implode_unk.cpp

#include "common.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int bytes_to_copy;
extern int n;
unsigned int ImplodeDecodeOffset(void);

unsigned int ImplodeDecodeC(void);

static void decode(unsigned int size, unsigned char *buf) {
    static unsigned int i;
    unsigned int n;
    unsigned int c;

    n = 0;
    while (--bytes_to_copy >= 0) {
        buf[n] = buf[i];
        i = (i + 1) & 0x1fff;
        if (++n == size) {
            return;
        }
    }
    for (;;) {
        c = ImplodeDecodeC();
        if (c <= 0xff) {
            buf[n] = c;
            if (++n == size) {
                return;
            }
        } else {
            bytes_to_copy = c - 0xfd;
            i = (n - ImplodeDecodeOffset() - 1) & 0x1fff;
            while (--bytes_to_copy >= 0) {
                buf[n] = buf[i];
                i = (i + 1) & 0x1fff;
                if (++n == size) {
                    return;
                }
            }
        }
    }
}
