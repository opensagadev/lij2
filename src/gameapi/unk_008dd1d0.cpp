// from lij1 gameapi/gamemessages_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
extern "C" i32 NuStrLen(const char *str);

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

struct nuvec_s;

static f32 FUN_008dd070(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

typedef struct nuhspecial_s NUHSPECIAL;

struct nuspecial_s {
    u8 pad00[0x48];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
    char *text;               // 0x0
    nuvec_s *position;        // 0x4
    nuvec_s *target_position; // 0x8
    f32 scale;                // 0xc
    f32 target_scale;         // 0x10
    u8 red;                   // 0x14
    u8 green;                 // 0x15
    u8 blue;                  // 0x16
    u8 alpha;                 // 0x17
    u32 flags;                // 0x18
    f32 duration;             // 0x1c
    f32 delay;                // 0x20
    u8 pad24[0x2];
    i16 icon;                           // 0x26
    nuhspecial_s *special;              // 0x28
    u32 score;                          // 0x2c
    f32 c4;                             // 0x30
    f32 c8;                             // 0x34
    void (*delay_fn)(GAMEMESSAGE_s *);  // 0x38
    void (*tick_fn)(GAMEMESSAGE_s *);   // 0x3c
    void (*update_fn)(GAMEMESSAGE_s *); // 0x40
    void *draw_fn;                      // 0x44
    void (*end_fn)(GAMEMESSAGE_s *);    // 0x48
    i8 player;                          // 0x4c
    u8 allow_temp;                      // 0x4d
    u8 b4e;                             // 0x4e
    u8 b4f;                             // 0x4f
} ADDGAMEMSG;

extern struct AimMessageIndy g_unk00ecf930;

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG *message);

struct AGMSpecial {
    u8 pad00[0x4];
    void *special; // 0x4
    u8 pad08[0x4];
};

typedef struct AGMSlot {
    char *text;                             // 0x0
    char text_buffer[0x78];                 // 0x4
    nuvec_s position_a;                     // 0x7c
    nuvec_s target_position;                // 0x88
    nuvec_s position;                       // 0x94
    nuvec_s start_position;                 // 0xa0
    f32 scale_initial;                      // 0xac
    f32 target_scale;                       // 0xb0
    f32 scale_start;                        // 0xb4
    f32 scale_current;                      // 0xb8
    f32 elapsed;                            // 0xbc
    f32 duration;                           // 0xc0
    f32 c4;                                 // 0xc4
    f32 c8;                                 // 0xc8
    f32 scale_multiplier;                   // 0xcc
    f32 f_d0;                               // 0xd0
    f32 parameter_d4;                       // 0xd4
    u32 flags;                              // 0xd8
    u32 score;                              // 0xdc
    u16 e0, e2, e4;                         // 0xe0
    u16 icon;                               // 0xe6
    AGMSpecial special;                     // 0xe8
    u8 red, green, blue, alpha, f8, pad_f9; // 0xf4
    u16 pfa;                                // 0xfa
    u8 padfc[0xc];
    u8 active, has_start, expired, pff, b100, player_index, b102, b103; // 0x108
    u32 w104, w108, w10c, w110;                                         // 0x110
    void (*end_fn)(void *);                                             // 0x120
    u8 pad124[0x18];
} AGMSlot;

extern GAMEMESSAGE_s GameMsgs[];
extern i32 GameMessageIndex;
struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *message_) {
    ADDGAMEMSG *message = (ADDGAMEMSG *)message_;
    AGMSlot *slot;
    AGMSlot fallback;
    i32 temporary = 0;
    f32 best = 1000000.0f;
    f32 value;
    i32 index = GameMessageIndex;
    i32 slot_index = -1;
    i32 count;
    i32 text_index;
    i32 length;
    for (count = 0; count < 128; ++count) {
        slot = &((AGMSlot *)GameMsgs)[index];
        if (slot->active == 0) {
            GameMessageIndex = index;
            goto found;
        }
        if (!(slot->flags & 0x1000)) {
            if (slot->expired != 0) {
                value = 1.0f;
            } else {
                value = NuFdiv(slot->elapsed, slot->duration);
            }
            if (slot_index == -1 || value > best) {
                best = value;
                slot_index = index;
            }
        }
        ++index;
        if (index == 128) {
            index = 0;
        }
    }
    if (slot_index == -1 && message->allow_temp != 0) {
        slot = &fallback;
        memset(slot, 0, sizeof(AGMSlot));
        temporary = 1;
    } else {
        if (slot_index != -1) {
            GameMessageIndex = slot_index;
        }
        slot = &((AGMSlot *)GameMsgs)[GameMessageIndex];
    }
found:
    if (slot->active != 0 && slot->score > 0 && (slot->player_index == 0 || slot->player_index == 1) && slot->end_fn != NULL) {
        slot->end_fn(slot);
    }
    slot->text = NULL;
    text_index = 0;
    if (message->special != NULL) {
        if (!NuSpecialExistsFn(message->special)) {
            return (struct AimMessageLiveIndy *)(NULL);
        }
    } else if (message->text != NULL) {
        length = NuStrLen(message->text);
        if (message->flags & 0x2000) {
            if (length < 1) {
                return (struct AimMessageLiveIndy *)(NULL);
            }
            slot->text = message->text;
        } else {
            for (; text_index < 0x77 && text_index < length; ++text_index) {
                slot->text_buffer[text_index] = message->text[text_index];
            }
            if (text_index == 0) {
                return (struct AimMessageLiveIndy *)(NULL);
            }
        }
    } else {
        return (struct AimMessageLiveIndy *)(NULL);
    }
    slot->text_buffer[text_index] = 0;
    slot->parameter_d4 = 0.0f;
    slot->position = *message->position;
    slot->position_a = slot->position;
    slot->scale_initial = slot->scale_start = message->scale;
    slot->elapsed = 0.0f;
    if (message->flags & 0x80) {
        slot->duration = 0.0f;
    } else {
        slot->duration = message->duration;
    }
    slot->red = message->red;
    slot->green = message->green;
    slot->blue = message->blue;
    slot->alpha = slot->f8 = message->alpha;
    slot->flags = message->flags;
    if (message->target_position != NULL) {
        slot->target_position = *message->target_position;
    } else {
        slot->target_position = *message->position;
    }
    slot->target_scale = message->target_scale;
    if (slot->flags & 1) {
        slot->has_start = 0;
    } else {
        slot->scale_current = slot->scale_start;
        slot->start_position = slot->position;
        slot->has_start = 1;
        slot->pff = 0;
    }
    slot->expired = 0;
    slot->active = 1;
    slot->b100 = message->b4f;
    slot->icon = message->icon;
    if (message->special != NULL) {
        slot->special = *(AGMSpecial *)message->special;
    } else {
        memset(&slot->special, 0, sizeof(slot->special));
    }
    slot->player_index = message->player;
    slot->score = message->score;
    slot->c4 = message->c4;
    slot->c8 = message->c8;
    slot->e0 = 0;
    slot->e2 = 0;
    slot->e4 = 0;
    slot->pfa = 0;
    slot->w104 = (u32)message->delay_fn;
    slot->w108 = (u32)message->tick_fn;
    slot->w10c = (u32)message->update_fn;
    slot->end_fn = (void (*)(void *))message->end_fn;
    slot->w110 = (u32)message->draw_fn;
    slot->b103 = message->allow_temp;
    slot->b102 = message->b4e;
    slot->f_d0 = message->delay;
    slot->scale_multiplier = 1.0f;
    if (temporary) {
        if (slot->end_fn != NULL) {
            slot->end_fn(slot);
        }
        return (struct AimMessageLiveIndy *)(NULL);
    }
    return (struct AimMessageLiveIndy *)((GAMEMESSAGE_s *)slot);
}

void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                     unsigned char green, unsigned char blue, u32 flags, float duration) {
    ADDGAMEMSG message = (*(ADDGAMEMSG *)&g_unk00ecf930);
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
    return ((FUN_008dd1d0_fn)FUN_008dd1d0)(&message);
}

extern f32 FRAMETIME;

void UpdateGameMessages(void) {
    AGMSlot *message = (AGMSlot *)GameMsgs;
    void (*callback)(void *);
    f32 progress;
    u32 flags;
    i32 index;
    for (index = 0; index < 128; ++index, ++message) {
        if (message->active == 0) {
            continue;
        }
        if (message->expired != 0) {
            callback = message->end_fn;
            message->active = 0;
            if (callback != NULL && message->b103 == 0) {
                callback(message);
            }
            continue;
        }
        if ((message->flags & 0x80) != 0) {
            message->expired = 1;
            message->elapsed = message->duration = 1.0f;
        }
        if (message->f_d0 > 0.0f) {
            message->f_d0 -= FRAMETIME;
            if (message->f_d0 <= 0.0f) {
                callback = (void (*)(void *))message->w104;
                if (callback != NULL) {
                    callback(message);
                }
            }
            continue;
        }
        if (!(message->elapsed < message->duration)) {
            continue;
        }
        message->elapsed = message->elapsed + FRAMETIME;
        if (message->elapsed >= message->duration) {
            callback = message->end_fn;
            message->elapsed = message->duration;
            message->expired = 1;
            if (callback != NULL && message->b103 != 0) {
                callback(message);
            }
        }
        flags = message->flags;
        if ((flags & 0x50) != 0) {
            f32 ratio = message->elapsed / message->duration;
            if ((flags & 0x100) != 0) {
                progress = 1.0f - FUN_008dd070(0x4000 - (i32)(ratio * -16384.0));
            } else if ((flags & 0x200) != 0) {
                progress = FUN_008dd070((i32)(ratio * 16384.0));
            } else if ((flags & 0x400) != 0) {
                progress = FUN_008dd070((i32)(ratio * 32768.0));
            } else if ((flags & 0x800) != 0) {
                progress = 1.0f - FUN_008dd070((i32)(ratio * 32768.0));
            } else {
                progress = ratio;
            }
            if ((flags & 0x10) != 0) {
                message->position.x = (message->target_position.x - message->position_a.x) * progress + message->position_a.x;
                message->position.y = (message->target_position.y - message->position_a.y) * progress + message->position_a.y;
                message->position.z = (message->target_position.z - message->position_a.z) * progress + message->position_a.z;
            }
            if ((flags & 0x40) != 0) {
                message->scale_start = (message->target_scale - message->scale_initial) * progress + message->scale_initial;
            }
        }
        if ((flags & 0x8000) != 0) {
            message->alpha = (u8)(FUN_008dd070(0x4000 - (i32)(message->elapsed / message->duration * -16384.0)) * message->f8);
        } else if ((flags & 0x4000) != 0) {
            message->alpha = (u8)((1.0f - message->elapsed / message->duration) * message->f8);
        }
        callback = (void (*)(void *))message->w108;
        if (callback != NULL) {
            callback(message);
        }
    }
}

extern nuvec_s v001;

typedef struct GAMEMESSAGE_s {
    u8 pad00[0xfc];
    u8 active; // 0xfc
    u8 padfd[0x4];
    i8 player; // 0x101
    u8 pad102[0x16];
} GAMEMESSAGE_s;

extern GAMEMESSAGE_s GameMsgs[128];

void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red, unsigned char green, unsigned char blue,
                     float field_0xd4) {
    char text[32];
    sprintf(text, "%i/%i", count, total);

    void *message = position != 0 ? AddGameMessage(text, position, 0.6f, 0, 0.8f, red, green, blue, 0x4023, 1.0f)
                                  : AddGameMessage(text, &v001, 0.6f, 0, 0.8f, red, green, blue, 0x4020, 1.0f);
    if (message != 0) {
        *(float *)((char *)message + 0xd4) = field_0xd4;
        *(float *)((char *)message + 0xd0) = 0.1f;
    }
}
