// from lij1 legogame/unk_00434a90.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct AISYS_s;
struct Unk_AIPacketObj;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuvec_s;

typedef struct partdebrissys_s {
    u8 pad00[0xc];
} PARTDEBRISSYS;

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct AREADATA_s *area; // 0x130
    u8 pad134[0x51fc];
};

extern WORLDINFO_s *WORLD;
typedef Unk_AIPacketObj *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);

typedef struct AREADATA_s {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x2c];
} AREADATA;

extern "C" void FUN_0047d3d0(void);

struct AreaView004324a0 {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
};

struct WorldView004324a0 {
    u8 pad00[0x134];
    AreaView004324a0 *area; // 0x134
    u8 pad138[0x8];
    PARTDEBRISSYS *part_debris_sys; // 0x140
};

struct HubSpecialView;
extern HubSpecialView *g_unk00f0eed0[12];
void lij1_fn_AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration, i32 message_id, u8 red, u8 green, u8 blue);
extern char **TTab;
extern i16 lij1_var_009c5998;

void AddFancyMessageRGB(char *, float, float, float, float, int, unsigned char, unsigned char, unsigned char);
typedef void (*AddFancyMessageRGB_fn)();

void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position);

struct BuildItView004324a0 {
    u8 pad00[0x34];
    NUVEC position; // 0x34
};

extern u8 lij1_var_009ad3c8;

void FUN_00481780(void *buildit) {
    if (((WorldView004324a0 *)WORLD)->area != NULL && (((WorldView004324a0 *)WORLD)->area->flags & 0x40) != 0 &&
        buildit == g_unk00f0eed0[0] && (lij1_var_009ad3c8 & 0x80) == 0) {
        lij1_fn_AddFancyMessageRGB(TTab[lij1_var_009c5998], 0.0f, 0.0f, 0.6f, 1.25f, 1, 255, 0, 0);
        ((AddFancyMessageRGB_fn)AddFancyMessageRGB)();
        FUN_0047d3d0();
        AddPartDebris(((WorldView004324a0 *)WORLD)->part_debris_sys, 0xf, &((BuildItView004324a0 *)g_unk00f0eed0[0])->position);
    }
}
