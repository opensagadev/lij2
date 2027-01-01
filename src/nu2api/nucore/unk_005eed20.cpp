// from lb1 nu2api/nucore/nupad_gen.cpp

#include "../nu3d/shader_alloc_unk.h"
#include "../nufile/nufpar.h"
#include "../nufile/nupsfile.h"
#include "../numath/nufloat.h"
#include "nuapi_unk.h"
#include "nufile.h"
#include "numem.h"
#include "nupad.h"
#include "nustring.h"
#include "nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
    float x;
    float y;
};

extern NuPadCurvePoint g_nuPadCurve[1];
extern NUAPI nuapi;

// from lij1 nu2api/nucore/nutime_unk.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>

void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

float NuPadApplyCurve(float x) {
    if (!(x < 1.0f)) {
        x = 1.0f;
    }
    int i = 0;
    while (g_nuPadCurve[i].x < x) {
        i++;
    }
    return g_nuPadCurve[i].y;
}

// from lij1 legoapi/characters.cpp

static i32 IdInList(i32 id, i16 *list, i32 count) {
    for (i32 i = 0; i < count; i++) {
        if (list[i] == id) {
            return 1;
        }
    }
    return 0;
}

i32 FUN_005efb70(i32 id, i16 *list, i32 count) {
    return IdInList(id, list, count);
}

int NuLanguageGet(void) {
    return nuapi.language;
}

void NuVideoSetResolution(int width, int height) {
    nuapi.screen_width = width;
    nuapi.screen_height = height;
}

// Multi-character token list (double-NUL terminated), set by
// NuRDPSetMultiCharTokens.
extern char *rdp_multichar_tokens;

// Default list (0x00b038c8) of the multi-character tokens.
extern char rdp_default_multichar_tokens[1];

void NuRDPSetMultiCharTokens(char *tokens) {
    rdp_multichar_tokens = rdp_default_multichar_tokens;
    if (tokens != NULL) {
        rdp_multichar_tokens = tokens;
    }
}

static int ishexnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return 1;
        default:
            return 0;
    }
}

static int hexcodetoint(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return c - 0x30;
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return c - 0x57;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return c - 0x37;
        default:
            return 0;
    }
}

extern char *rdp_multichar_tokens;
extern char *rdp_multichar_tokens;
extern NuPadCurvePoint g_nuPadCurve[1];
extern char rdp_default_multichar_tokens[1];
extern char *rdp_multichar_tokens;
extern NuPadCurvePoint g_nuPadCurve[1];
extern char rdp_default_multichar_tokens[1];

// 16 pads, 0x84 bytes each (memset(g_nuPads, 0, 0x840) at 0x006d5e60).
struct NuPad {
    unsigned char connected;
    unsigned char pad0[3];
    int i4;
    unsigned char pad1[0x10 - 8];
    int i10;
    int i14;
    unsigned char pad2[0x1c - 0x18];
    int i1c;
    unsigned char pad3[0x84 - 0x20];
};

extern NuPad g_nuPads[16];

// Player -> pad mapping (saga g_nupadMapping): 3 entries of 12 bytes.
struct NuPadUnk0aecb64 {
    int pad;
    int value; // port
    int valid; // is_active
};

extern NuPadUnk0aecb64 g_nuPadUnk0aecb64[4];

extern int g_nuPadUnk0b038f4;

void NuPadRecordEndFrame(void) {
    if (nuapi.pad_record.is_recording) {
        nuapi.pad_record.is_recording = 0;
    }
    switch (nuapi.pad_record.mode) {
        case 1:
            *nuapi.pad_record.record.f32_ptr = nuapi.frametime;
            nuapi.pad_record.record.f32_ptr++;
            if (nuapi.pad_record.record.f32_ptr > ((f32 *)nuapi.pad_record.buf_end) - 0x640) {
                nuapi.pad_record.mode = 0;
            }
            break;
        case 2:
            if (nuapi.pad_record.record.f32_ptr == ((f32 *)nuapi.pad_record.buf_end)) {
                nuapi.pad_record.mode = 0;
            } else {
                nuapi.frametime = *nuapi.pad_record.record.f32_ptr;
                nuapi.pad_record.record.f32_ptr++;
            }
            break;
    }
}

typedef struct _nugenericpad_s {
    unsigned char is_valid;
    int mapped_to_pad;
    unsigned char analog_left_x;
    unsigned char analog_left_y;
    unsigned char analog_right_x;
    unsigned char analog_right_y;
    unsigned char analog_l1;
    unsigned char analog_l2;
    unsigned char analog_r1;
    unsigned char analog_r2;
    unsigned int digital_buttons;
    unsigned int digital_buttons_pressed;
    unsigned int digital_buttons_released;
    unsigned int digital_buttons_prev;
    int analog_button_flags;
    int digital_left_x;
    int digital_left_y;
    int digital_right_x;
    int digital_right_y;
    int deadzone;
    float left_x_normal;
    float left_y_normal;
    float left_x_unknown;
    float left_y_unknown;
    float left_x_unknown2;
    float left_y_unknown2;
    float right_x_unknown2;
    float right_y_unknown2;
    float right_x_normal;
    float right_y_normal;
    float right_x_unknown;
    float right_y_unknown;
    float left_up_ramp;
    float left_down_ramp;
    float left_left_ramp;
    float left_right_ramp;
    unsigned char analog_left_pad_left;
    unsigned char analog_left_pad_right;
    unsigned char analog_left_pad_up;
    unsigned char analog_left_pad_down;
    unsigned char unknown_7c;
    unsigned char unknown_7d;
    unsigned char unknown_7e;
    unsigned char unknown_7f;
    unsigned char unknown_80;
    unsigned char unknown_81;
    unsigned char unknown_82;
    unsigned char unknown_83;
} NUGENERICPAD;

#define ANALOG_CENTER 0x80

extern char UseCorrectDeadZoning;

static void DeadZoneValueXYProper(int *x_value, int *y_value, int deadzone) {
    int inverse;
    int cur_value;

    inverse = ANALOG_CENTER - deadzone;

    cur_value = *x_value;
    if (cur_value >= deadzone) {
        cur_value++;
        *x_value = ((cur_value - deadzone) * 0x7f) / inverse;
    } else if (cur_value < -deadzone) {
        *x_value = ((cur_value + deadzone) * 0x7f) / inverse;
    } else {
        *x_value = 0;
    }

    cur_value = *y_value;
    if (cur_value >= deadzone) {
        cur_value++;
        *y_value = ((cur_value - deadzone) * 0x7f) / inverse;
    } else if (cur_value < -deadzone) {
        *y_value = ((cur_value + deadzone) * 0x7f) / inverse;
    } else {
        *y_value = 0;
    }
}

static void DeadZoneValueXY(int *x_value, int *y_value, int deadzone) {
    float x_normal;
    float y_normal;
    float deadzone_normal;
    float magnitude;

    if (UseCorrectDeadZoning) {
        DeadZoneValueXYProper(x_value, y_value, deadzone);
        return;
    }

    x_normal = *x_value / 127.0f;
    y_normal = *y_value / 127.0f;
    deadzone_normal = deadzone / 127.0f;

    if (x_normal > 1.0f) {
        x_normal = 1.0f;
    }
    if (x_normal < -1.0f) {
        x_normal = -1.0f;
    }
    if (y_normal > 1.0f) {
        y_normal = 1.0f;
    }
    if (y_normal < -1.0f) {
        y_normal = -1.0f;
    }

    magnitude = NuFsqrt(x_normal * x_normal + y_normal * y_normal);

    if (magnitude < deadzone_normal) {
        *x_value = 0;
        *y_value = 0;
    }
}

int NuPadRead(NUPAD *pad) {
    int port;

    if (g_nuPadUnk0aecb64[pad->port].value != -1 || (g_nuPadUnk0b038f4 && ((NUGENERICPAD *)g_nuPads)[pad->port].is_valid)) {
        if (g_nuPadUnk0b038f4 != 0) {
            port = pad->port;
        } else {
            port = g_nuPadUnk0aecb64[pad->port].value;
        }

        pad->analog_left_x = ((NUGENERICPAD *)g_nuPads)[port].analog_left_x;
        pad->analog_left_y = ((NUGENERICPAD *)g_nuPads)[port].analog_left_y;
        pad->analog_right_x = ((NUGENERICPAD *)g_nuPads)[port].analog_right_x;
        pad->analog_right_y = ((NUGENERICPAD *)g_nuPads)[port].analog_right_y;
        pad->analog_l1 = ((NUGENERICPAD *)g_nuPads)[port].analog_l1;
        pad->analog_l2 = ((NUGENERICPAD *)g_nuPads)[port].analog_l2;
        pad->analog_r1 = ((NUGENERICPAD *)g_nuPads)[port].analog_r1;
        pad->analog_r2 = ((NUGENERICPAD *)g_nuPads)[port].analog_r2;
        pad->digital_buttons = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons;
        pad->digital_buttons_pressed = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_pressed;
        pad->digital_buttons_released = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_released;
        pad->digital_buttons_prev = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_prev;
        pad->has_analog_buttons = ((NUGENERICPAD *)g_nuPads)[port].analog_button_flags;
        pad->deadzone = ((NUGENERICPAD *)g_nuPads)[port].deadzone;
        pad->digital_left_x = ((NUGENERICPAD *)g_nuPads)[port].digital_left_x;
        pad->digital_left_y = ((NUGENERICPAD *)g_nuPads)[port].digital_left_y;
        pad->digital_right_x = ((NUGENERICPAD *)g_nuPads)[port].digital_right_x;
        pad->digital_right_y = ((NUGENERICPAD *)g_nuPads)[port].digital_right_y;
        pad->left_x_normal = ((NUGENERICPAD *)g_nuPads)[port].left_x_normal;
        pad->left_y_normal = ((NUGENERICPAD *)g_nuPads)[port].left_y_normal;
        pad->left_x_unknown = ((NUGENERICPAD *)g_nuPads)[port].left_x_unknown;
        pad->left_y_unknown = ((NUGENERICPAD *)g_nuPads)[port].left_y_unknown;
        pad->left_x_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].left_x_unknown2;
        pad->left_y_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].left_y_unknown2;
        pad->right_x_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].right_x_unknown2;
        pad->right_y_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].right_y_unknown2;
        pad->right_x_normal = ((NUGENERICPAD *)g_nuPads)[port].right_x_normal;
        pad->right_y_normal = ((NUGENERICPAD *)g_nuPads)[port].right_y_normal;
        pad->right_x_unknown = ((NUGENERICPAD *)g_nuPads)[port].right_x_unknown;
        pad->right_y_unknown = ((NUGENERICPAD *)g_nuPads)[port].right_y_unknown;
        pad->analog_left_pad_left = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_left;
        pad->analog_left_pad_right = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_right;
        pad->analog_left_pad_up = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_up;
        pad->analog_left_pad_down = ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_down;
        pad->unknown_b0 = ((NUGENERICPAD *)g_nuPads)[port].unknown_82;
        pad->unknown_b1 = ((NUGENERICPAD *)g_nuPads)[port].unknown_83;
        pad->is_valid = ((NUGENERICPAD *)g_nuPads)[port].is_valid;
        return pad->is_valid;
    }

    pad->is_valid = 0;
    pad->digital_buttons = 0;
    pad->digital_buttons_pressed = 0;
    pad->digital_buttons_released = 0;
    pad->digital_buttons_prev = 0;
    return 0;
}

void NuPadRecordPlay(NUGENERICPAD *pad) {
    VARIPTR *record_ptr;

    if (pad->is_valid && nuapi.pad_record.mode == 2 && (pad->digital_buttons & nuapi.pad_record.end_play_buttons) != 0) {
        nuapi.pad_record.mode = 0;
    }

    if (pad->is_valid && nuapi.pad_record.mode == 1 && (pad->digital_buttons & nuapi.pad_record.end_record_buttons) != 0) {
        nuapi.pad_record.should_end = 1;
    }

    record_ptr = (VARIPTR *)&nuapi.pad_record.record.f32_ptr;

    switch (nuapi.pad_record.mode) {
        case 1:
            *record_ptr->u32_ptr++ = pad->is_valid;
            if (pad->is_valid) {
                *record_ptr->u8_ptr++ = pad->analog_left_x;
                *record_ptr->u8_ptr++ = pad->analog_left_y;
                *record_ptr->u8_ptr++ = pad->analog_right_x;
                *record_ptr->u8_ptr++ = pad->analog_right_y;
                *record_ptr->u8_ptr++ = pad->analog_l1;
                *record_ptr->u8_ptr++ = pad->analog_l2;
                *record_ptr->u8_ptr++ = pad->analog_r1;
                *record_ptr->u8_ptr++ = pad->analog_r2;
                *record_ptr->u32_ptr++ = pad->digital_buttons;
            }
            break;
        case 2:
            pad->is_valid = *record_ptr->u32_ptr++;
            if (pad->is_valid) {
                pad->analog_left_x = *record_ptr->u8_ptr++;
                pad->analog_left_y = *record_ptr->u8_ptr++;
                pad->analog_right_x = *record_ptr->u8_ptr++;
                pad->analog_right_y = *record_ptr->u8_ptr++;
                pad->analog_l1 = *record_ptr->u8_ptr++;
                pad->analog_l2 = *record_ptr->u8_ptr++;
                pad->analog_r1 = *record_ptr->u8_ptr++;
                pad->analog_r2 = *record_ptr->u8_ptr++;
                pad->digital_buttons = *record_ptr->u32_ptr++;
            }
            break;
        default:
            break;
    }
}

void NuPtrBlockRelocate(void *block, unsigned int base) {
    unsigned int buf;
    unsigned int ptr;
    int count;
    int i;

    buf = *(unsigned int *)block + (unsigned int)block;
    count = *(int *)buf;
    buf += 4;

    for (i = 0; i < count; i++) {
        ptr = *(unsigned int *)buf + buf;
        if (ptr != 0 && *(unsigned int *)ptr != 0) {
            *(unsigned int *)ptr = *(unsigned int *)ptr + base;
        }
        buf += 4;
    }
}

extern NuPad g_nuPads[16];

extern char UseCorrectDeadZoning;

extern int g_nuPadUnk0b038f4;

extern NuPad g_nuPads[16];

extern char UseCorrectDeadZoning;

extern int g_nuPadUnk0b038f4;

int NuPadPortUsedByPlayer(int port) {
    int i;
    for (i = 0; i < 4; i++) {
        if (g_nuPadUnk0aecb64[i].valid && g_nuPadUnk0aecb64[i].value == port) {
            return 1;
        }
    }
    return 0;
}
