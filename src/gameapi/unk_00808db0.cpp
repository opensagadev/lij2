// from saga-pc legogame/torpedo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <string.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct TORPEDOPACKET {
    u8 pad00;
    u8 flags; // 0x1
    u8 pad02[0x86];
} TORPEDOPACKET;

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
void FreeTorpedoPacket(TORPEDOPACKET **);
extern TORPEDOPACKET TorpedoPackets[16];

void FreeTorpedoPacket(TORPEDOPACKET **packet) {
    i32 index;
    if (packet == NULL || *packet == NULL) {
        return;
    }
    for (index = 0; index < 16; ++index) {
        if (*packet == &TorpedoPackets[index] && (TorpedoPackets[index].flags & 1) != 0) {
            memset(&TorpedoPackets[index], 0, sizeof(TorpedoPackets[index]));
            *packet = NULL;
            return;
        }
    }
}
