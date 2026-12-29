// from lij1 gameapi/gamestatus_lsw_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
struct VUFNT;
struct VUFNT;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

void NuMtxSetIdentity(numtx_s *m);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

static f32 FUN_008f0370(i32 angle) {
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

typedef struct FRAME_PAD {
    u8 pad00[0xa4];
} FRAME_PAD;

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;
void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);
extern "C" numtx_s *NuCameraGetMtx(void);

void NuQFntSet(struct vufnt_s *);
typedef void (*NuQFntSet_fn)(VUFNT *font);

void NuQFntSetMtx(struct vufnt_s *, struct numtx_s *);
typedef void (*NuQFntSetMtx_fn)(VUFNT *font, struct numtx_s *mtx);

void NuQFntPushPrintMode(u32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntPopPrintMode(void);

void NuQFntSetColour(struct vufnt_s *, unsigned int);
typedef void (*NuQFntSetColour_fn)(VUFNT *font, u32 colour);

void NuQFntSetScale(struct vufnt_s *, float, float);
typedef void (*NuQFntSetScale_fn)(VUFNT *font, f32 x_scale, f32 y_scale);

float NuQFntHeight(struct vufnt_s *);
typedef f32 (*NuQFntHeight_fn)(VUFNT *font);

f32 NuQFntPrintLenW(VUFNT *font, u16 *text);
extern "C" void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntPrintW(struct vufnt_s *, unsigned short *);
typedef void (*NuQFntPrintW_fn)(VUFNT *font, u16 *text);

void Text3DStringEncode(char *, unsigned short *);
typedef void (*Text3DStringEncode_fn)(void *text, u16 *out);

extern struct vufnt_s *QFont3DZ;
extern "C" char *Game_OptionsSave;

void FUN_008f08f0(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale, u32 colour, f32 animation, f32 animation_duration) {
    char text[16];
    u16 encoded[64];
    NUMTX matrix;
    NUVEC origin = {0.0f, 0.0f, 800.0f};
    NUVEC position = {(f32)((f64)x * 400.0), (f32)((f64)y * 250.0), 0.0f};
    f32 height;
    f32 full_width;
    NuQFntSetJustifiedTolerances(1.2f, 1.2f);
    NuMtxSetIdentity(&matrix);
    NuMtxSetRotationX(&matrix, 0);
    NuMtxRotateY(&matrix, 0);
    NuMtxRotateZ(&matrix, angle);
    NuMtxTranslate(&matrix, &origin);
    NuMtxTranslate(&matrix, &position);
    NuMtxMul(&matrix, &matrix, NuCameraGetMtx());
    ((NuQFntSet_fn)NuQFntSet)((*(VUFNT **)&QFont3DZ));
    ((NuQFntSetMtx_fn)NuQFntSetMtx)((*(VUFNT **)&QFont3DZ), &matrix);
    NuQFntPushPrintMode(4);
    NuQFntSetCoordinateSystem(4);
    ((NuQFntSetColour_fn)NuQFntSetColour)((*(VUFNT **)&QFont3DZ), colour);
    ((NuQFntSetScale_fn)NuQFntSetScale)((*(VUFNT **)&QFont3DZ), scale, scale);
    sprintf(text, "%i/%i", current, total);
    ((Text3DStringEncode_fn)Text3DStringEncode)(text, encoded);
    full_width = NuQFntPrintLenW((*(VUFNT **)&QFont3DZ), encoded);
    height = ((NuQFntHeight_fn)NuQFntHeight)((*(VUFNT **)&QFont3DZ));
    NuQFntMove((*(VUFNT **)&QFont3DZ), (f32)(-full_width * 0.5), (f32)(-height * 0.5), 0.0f);
    if (animation > 0.0f) {
        f64 blend = 1.0 - ((f64)FUN_008f0370(0x4000 - (i32)((animation / animation_duration) * -32768.0)) + 1.0) * 0.5;
        f64 wave = 1.0 - blend;
        f64 half_wave = wave * 0.5;
        f32 large_scale = (f32)(((f64)scale + 0.5) - half_wave);
        f32 small_scale = (f32)(((f64)scale - 0.5) + half_wave);
        f64 half_full_width;
        f64 current_center;
        sprintf(text, "/%i", total);
        ((Text3DStringEncode_fn)Text3DStringEncode)(text, encoded);
        half_full_width = full_width * 0.5;
        f32 suffix_x = (f32)((full_width - NuQFntPrintLenW((*(VUFNT **)&QFont3DZ), encoded)) - half_full_width);
        NuQFntMove((*(VUFNT **)&QFont3DZ), suffix_x, (f32)(-((NuQFntHeight_fn)NuQFntHeight)((*(VUFNT **)&QFont3DZ)) * 0.5), 0.0f);
        ((NuQFntPrintW_fn)NuQFntPrintW)((*(VUFNT **)&QFont3DZ), encoded);
        sprintf(text, "%i", current);
        ((Text3DStringEncode_fn)Text3DStringEncode)(text, encoded);
        f32 current_width = NuQFntPrintLenW((*(VUFNT **)&QFont3DZ), encoded);
        ((NuQFntSetScale_fn)NuQFntSetScale)((*(VUFNT **)&QFont3DZ), large_scale, large_scale);
        current_center = (f64)current_width * 0.5 - half_full_width;
        full_width = (f32)(current_center - NuQFntPrintLenW((*(VUFNT **)&QFont3DZ), encoded) * 0.5);
        NuQFntMove((*(VUFNT **)&QFont3DZ), full_width, (f32)(-((NuQFntHeight_fn)NuQFntHeight)((*(VUFNT **)&QFont3DZ)) * 0.5), 0.0f);
        ((NuQFntPrintW_fn)NuQFntPrintW)((*(VUFNT **)&QFont3DZ), encoded);
        ((NuQFntSetScale_fn)NuQFntSetScale)((*(VUFNT **)&QFont3DZ), small_scale, small_scale);
        full_width = (f32)(current_center - NuQFntPrintLenW((*(VUFNT **)&QFont3DZ), encoded) * 0.5);
        NuQFntMove((*(VUFNT **)&QFont3DZ), full_width, (f32)(-((NuQFntHeight_fn)NuQFntHeight)((*(VUFNT **)&QFont3DZ)) * 0.5), 0.0f);
        ((NuQFntPrintW_fn)NuQFntPrintW)((*(VUFNT **)&QFont3DZ), encoded);
    } else {
        ((Text3DStringEncode_fn)Text3DStringEncode)(text, encoded);
        ((NuQFntPrintW_fn)NuQFntPrintW)((*(VUFNT **)&QFont3DZ), encoded);
    }
    NuQFntPopPrintMode();
    NuQFntSetCoordinateSystem(3);
}

struct RumbleSlot621300 {
    f32 f0; // 0x0
    f32 f1; // 0x4
    f32 f2; // 0x8
    f32 f3; // 0xc
    u8 b;   // 0x10
    u8 pad11[0x3];
};

extern RumbleSlot621300 g_unk01060d90[];
extern u8 lij1_var_00ad24a4[];
struct RUMBLE_PACKET_RESOURCE;

typedef struct RUMBLE_PACKET_RESOURCE {
    u8 pad00[0x14];
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    // size 0x60
    struct FRAME_PAD *bound_pad;
    u8 pad04[0x56];

    union { // size 0x2
        u16 runtime_flags;

        struct {               // size 0x2
            u16 allocated : 1; // 0x5a:0 (GamePad_Allocate)
            u16 : 2;           // 0x5a:1
            u16 waggle : 1;    // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 12;          // 0x5a:4
        };
    }; // 0x5a

    u8 pad5c[0x4];
};

extern "C" GAMEPAD_s GamePadStorage[64];
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);

void NuPadSetMotors(int *);
typedef void (*NuPadSetMotors_fn)(void *pad, i32 a, i32 b);

void Unk_UpdateAllRumble() {
    RumbleSlot621300 *packet = g_unk01060d90;
    i32 player;
    for (player = 0; player < 2; ++player, ++packet) {
        i32 motor1;
        UpdateRumble((RUMBLE_PACKET_RESOURCE *)packet);
        if (Game_OptionsSave[player] != 0 && lij1_var_00ad24a4[player] != 0) {
            if (packet->f1 > 0.0f) {
                motor1 = (i32)((packet->f0 * packet->f1) * 255.0f / packet->f2);
            } else {
                motor1 = 0;
            }
            ((NuPadSetMotors_fn)NuPadSetMotors)(GamePadStorage[player].bound_pad, packet->f3 > 0.0f || packet->b > 0, motor1);
        } else {
            ((NuPadSetMotors_fn)NuPadSetMotors)(GamePadStorage[player].bound_pad, 0, 0);
        }
    }
}
