// from lsw2 legogame/move.cpp

#include "../nu2api/nucore/common.h"
typedef struct characterdata_s CHARACTERDATA;

typedef struct nuvec_s {
    float x;
    float y;
    float z;
} NUVEC;

typedef void GLOBALCHARACTERRENDER(NUVEC *position, i16 angle, int character, int unused, struct EDCREATURE_s *creature);
struct GameObject_s;

typedef struct ANIMPACKET {
    u8 pad00[0x54];
} ANIMPACKET;

int CurrentAnim(struct ANIMPACKET_s *);
typedef int (*CurrentAnim_fn)(ANIMPACKET *packet);

typedef struct PLAYERPACKET {
    u8 pad00[0x570];
    float context_timer; /* 0x570 */ // 0x570
    u8 pad574[0x4];
    float context_duration; /* 0x578 */ // 0x578
    u8 pad57c[0xea];
    i16 context_animation; /* 0x666 */ // 0x666
    u8 pad668[0x39];
    signed char character_context; /* 0x6a1 */ // 0x6a1
    u8 pad6a2[0xa];
} PLAYERPACKET;

typedef struct GameObject_s {
    u8 pad00[0x4];
    NUVEC position; /* 0x06c */ // 0x4
    u8 pad10[0x7b4];
    ANIMPACKET anim_packet; /* 0x008 */ // 0x7c4
    u8 pad818[0x8];
    CHARACTERDATA *character_data; /* 0x064 */ // 0x820
    u8 pad824[0x10];
    NUVEC velocity; /* 0x078 */ // 0x834
    u8 pad840[0x20d];
    unsigned char ground_flags; /* 0x291 */ // 0xa4d
    u8 pada4e[0x44a];
    PLAYERPACKET player; /* 0x6dc */ // 0xe98
    u8 pad1544[0x1e0];
} GAMEOBJECT;

struct PLAYERPACKET;
extern "C" void StartDropOut(GAMEOBJECT *object);
extern "C" GAMEOBJECT *player;
#define CONTEXT_DROP_OUT 37

extern "C" void StartDropOut(GAMEOBJECT *object) {
    object->player.character_context = CONTEXT_DROP_OUT;
    object->player.context_animation = ((CurrentAnim_fn)CurrentAnim)(&object->anim_packet);
    object->player.context_timer = 0.0f;
    object->player.context_duration = 0.5f;
}
