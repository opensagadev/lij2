// from lb1 batman/players_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

struct GameObject_s {
    u8 pad00[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x194];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x1ce];
    u8 b3ce; // 0x3ce
    u8 pad3cf[0x1279];
};

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    u8 pad40[0x94];
    GameObject_s *owner; // 0xd4
    u8 padd8[0x6a];
    i16 type; // 0x142
    u8 pad144[0x10c];
};

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct APIDEBRISSYS_s {
    u8 pad00[0xc];
};

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad00[0x138];
    struct APIDEBRISSYS_s *debris_sys; // 0x138
    u8 pad13c[0x528c];
};

extern WORLDINFO_s *WORLD;
extern GAMECAMERA_s *GameCam;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0x118];
} GAMECAMERA;

struct GameObject_s;
struct APIDEBRISSYS_s;

void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

struct PART_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);

void *FUN_008eb670(char *);
typedef i32 (*FUN_008eb670_fn)(APIDEBRISSYS_s *page, char *name);

i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
void GameCam_Judder(GAMECAMERA_s *cam, f32 amount, i32 a, nuvec_s *pos);
void FUN_0078ed80(f32 a, f32 b, i32 c, i32 d);

void CreatureCrate_Stop(PART_s *part) {
    GameObject_s *obj = part->owner;
    if (obj) {
        i16 debris = ((FUN_008eb670_fn)FUN_008eb670)(WORLD->debris_sys, "CRATE_POP");
        if (debris != -1) {
            ((FUN_008eb690_fn)FUN_008eb690)(WORLD->debris_sys, debris, &part->position);
        }
        i32 type = PARTLookupType("CRATE_PART");
        if (type != -1) {
            AddFiniteShotPART(type, &part->position, 1);
        }
        obj->flags1fc |= 0x1000;
        obj->b3ce = 2;
        GameAudio_PlaySfx(0x8b, &part->position, 0, 0);
        GameCam_Judder(GameCam, 0.1f, 0, 0);
        FUN_0078ed80(0.0f, 0.0f, 2, 0);
    }
}

void CreatureCrate_Stop(PART_s *part);
