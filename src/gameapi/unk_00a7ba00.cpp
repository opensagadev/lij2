// from lij1 gameapi/unk_0057a8f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct PART_s;
typedef void (*PART_MOVE)(PART_s *part, f32 elapsed);
typedef void (*PART_KILL)(PART_s *part, i32 mode);

struct PART_s {
    u8 pad00[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0xe0];
    u32 flags10c; // 0x11c
    u8 pad120[0x3c];
    u32 flags148; // 0x15c
    u8 pad160[0x94];
    void *debris_key;       // 0x1f4
    i32 *lighting_template; // 0x1f8
    u8 pad1fc[0x14];
    i32 kill_effect; // 0x210
    u8 pad214[0xc];
    f32 kill_effect_scale; // 0x220
    u8 pad224[0x18];
    void (*kill_callback)(struct PART_s *part, i32 reason); // 0x23c
    u8 pad240[0x40];
};

void AddFiniteShotDebrisEffect2(int *, int, struct nuvec_s *, struct nuvec_s *, struct nuvec_s *, int);
typedef void (*AddFiniteShotDebrisEffect2_fn)(i32 *key, i32 effect, NUVEC *position, NUVEC *orientation, NUVEC *momentum, i32 count,
                                              f32 scale);

void DebFreeInstantly(i32 *key);
extern "C" void rtlDynamicFree(i32 handle);
extern PART_s *Part;
extern i32 MAXPARTS;

void KillPart(PART_s *part, i32 reason) {
    if ((part->flags148 & 1) == 0) {
        return;
    }
    part->flags148 &= ~1;
    if ((part->flags10c & 0x20000) != 0 && part->debris_key != NULL) {
        DebFreeInstantly((i32 *)part->debris_key);
    }
    if (part->lighting_template != NULL) {
        rtlDynamicFree(*part->lighting_template);
        *part->lighting_template = -1;
    }
    if (part->kill_callback != NULL) {
        part->kill_callback(part, reason);
    }
    if (reason != 6 && part->kill_effect != -1) {
        i32 key = -1;
        ((AddFiniteShotDebrisEffect2_fn)AddFiniteShotDebrisEffect2)(&key, part->kill_effect, &part->pos, 0, 0, 1, part->kill_effect_scale);
    }
}

void KillAllParts(void) {
    PART_s *part = Part;
    if (part != NULL) {
        for (i32 i = 0; i < MAXPARTS; i++, part++) {
            if ((part->flags148 & 1) != 0) {
                KillPart(part, 0);
            }
        }
    }
}
