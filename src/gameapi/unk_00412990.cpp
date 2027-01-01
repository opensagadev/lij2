// from lij1 gameapi/techno_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

typedef struct GRAPPLE_s {
    u8 pad00[0x1e];
    u16 active : 1;     // 0x1e
    u16 visible : 1;    // 0x1e
    u16 disabled : 1;   // 0x1e
    u16 reversed : 1;   // 0x1e
    u16 b4 : 1;         // 0x1e
    u16 no_special : 1; // 0x1e
    u16 b6 : 2;         // 0x1e
    u16 b8 : 8;         // 0x1e
    u8 pad20[0x34];
    void *attached_object; // 0x54
    u8 pad58[0x144];
} GRAPPLE;

extern GRAPPLE DynamicGrapple[4];

GRAPPLE *DynamicGrapple_Detach(void *object) {
    for (i32 i = 0; i < 4; i++) {
        if (DynamicGrapple[i].attached_object == object) {
            DynamicGrapple[i].visible = 0;
            DynamicGrapple[i].attached_object = NULL;
            return &DynamicGrapple[i];
        }
    }
    return NULL;
}
