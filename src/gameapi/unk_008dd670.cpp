// from lb1 gameapi/gamemessages_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>

// 0x118 bytes per message; only the fields FindGameMsgs reads are declared.
typedef struct GAMEMESSAGE_s {
    u8 pad000[0x94];
    u8 f94;
    u8 pad95[0xfc - 0x95];
    u8 active; // 0xfc
    u8 padfd[0x101 - 0xfd];
    i8 player; // 0x101
    i8 type;   // 0x102
    u8 pad103[0x118 - 0x103];
} GAMEMESSAGE_s;

extern ADDGAMEMSG AddGameMsg_Default;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);
struct GAMEMESSAGE_s;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                     unsigned char green, unsigned char blue, u32 flags, float duration) {
    ADDGAMEMSG message = AddGameMsg_Default;
    message.text = text;
    message.position = position;
    message.target_position = target_position;
    message.scale = scale;
    message.target_scale = target_scale;
    message.red = red;
    message.green = green;
    message.blue = blue;
    message.flags = flags;
    message.duration = duration;
    return AddGameMsg(&message);
}

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, i32 arg5, u8 arg6, u8 arg7, u8 arg8);

void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration, i32 message_id, u8 red, u8 green, u8 blue);

// from saga-pc legoapi/gamemessages.cpp
void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type) {
    u8 red;
    u8 green;
    u8 blue;
    red = 0xff;
    if (colour_type != 0) {
        blue = 0xff;
        green = 0xff;
    } else {
        green = 0xbf;
        blue = 0;
    }
    AddFancyMessageRGB(text, x, y, scale, duration, message_id, red, green, blue);
}

struct nuvec_s;
