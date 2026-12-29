// from lij1 gameapi/minikits_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    char *text;        // 0x0
    nuvec_s *position; // 0x4
    u8 pad08[0x4];
    f32 scale; // 0xc
    u8 pad10[0x8];
    u32 flags; // 0x18
    u8 pad1c[0x28];
    void *draw_fn; // 0x44
    u8 pad48[0x7];
    u8 b4f; // 0x4f
    u8 pad50[0x10];
} ADDGAMEMSG;

struct GAMEMESSAGE_s {
    char *text; // 0x0
    u8 pad04[0x90];
    NUVEC position; // 0x94
    u8 pada0[0x38];
    u32 flags; // 0xd8
    u8 paddc[0x38];
};

extern struct AimMessageIndy g_unk00ecf930;
extern char *LEGOASCII_BIGARROW;
extern char *txt_UNKNOWN;
void GameMsg_Draw_MiniKitDetector(struct MiniKitMsg *message, struct nuvec_s *position, f32 scale);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG_s *message);

void MiniKitDetector(nuvec_s *position) {
    ADDGAMEMSG message = (*(ADDGAMEMSG *)&g_unk00ecf930);
    message.text = LEGOASCII_BIGARROW != NULL ? LEGOASCII_BIGARROW : txt_UNKNOWN;
    message.position = position;
    message.flags = 0x440083;
    message.scale = 0.6f;
    message.b4f = 4;
    message.draw_fn = reinterpret_cast<void *>(GameMsg_Draw_MiniKitDetector);
    ((FUN_008dd1d0_fn)FUN_008dd1d0)(&message);
}
