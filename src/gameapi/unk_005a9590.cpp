// from lb1 batman/aiactions_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct GRAPPLE_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GameObject_s {
    u8 pad00[0x24c];
    char b24c; // 0x24c
    u8 pad24d[0x76f];

    union {
        void *context_object;          // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;   // 0x9bc
        struct GIZPANEL_s *gizpanel;   // 0x9bc
        struct GRAPPLE_s *grapple;     // 0x9bc
        struct LEDGE_s *ledge;         // 0x9bc
        struct LEVER_s *lever;         // 0x9bc
        struct SIGNAL_s *signal;       // 0x9bc
        struct TECHNO_s *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope; // 0x9bc
        struct TUBE_s *tube;           // 0x9bc
        struct ZIPUP_s *zipup;         // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad9c0[0x1b];
    char character_context; // 0x9db
    u8 pad9dc[0xc6c];
};

struct AISYS_s;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AISCRIPTPROCESS_s;
struct AIPACKET_s;

struct Unk_AIPacketObj {
    u8 pad00[0x270];
};

struct AISYS_s {
    u8 pad00[0x16a4];
};

typedef struct AISCRIPTPROCESS_s {
    u8 pad00[0xcc];
} AISCRIPTPROCESS;

struct AIPACKET_s {
    // size 0x29c
    AISCRIPTPROCESS_s process;
    u8 padcc[0x4];
    APIOBJECT_s *owner; // 0xd0
    u8 padd4[0x1c8];
};

typedef APIOBJECT_s *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);
struct nuvec_s;
typedef struct nuvec_s NUVEC;

struct GameObject_s;

typedef struct TECHNO_s {
    u8 pad00[0x40];
    char name[0x10]; // 0x40
    u8 pad50[0x7c];
} TECHNO;

#define OWNER(packet) ((GameObject_s *)(packet)->owner)

f32 FUN_005a9590(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet != NULL && packet->owner != NULL && ((u8 *)OWNER(packet))[0x1eee] != 0) {
        return 1.0f;
    }
    return 0.0f;
}

struct GFPPacket {
    u8 pad00[0xd0];
    u8 *owner; // 0xd0
    u8 padd4[0xb4];
};

#define packet ((GFPPacket *)packet_)
