// from lij1 legogame/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
struct GAMEMESSAGE_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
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
    u8 pad00[0x4];
    nuvec_s *position; // 0x4
    u8 pad08[0x4];
    f32 scale;        // 0xc
    f32 target_scale; // 0x10
    u8 pad14[0x4];
    u32 flags;    // 0x18
    f32 duration; // 0x1c
    u8 pad20[0x8];
    nuhspecial_s *special; // 0x28
    u8 pad2c[0x24];
} ADDGAMEMSG;

void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(char *name, nuvec_s *pos);

void lij1_fn_GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct nuvec_s;
extern "C" f32 STATSPOSY;

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x0
    u8 pad0c[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x2ad0];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2ad0
    u8 pad2ad4[0x285c];
};

extern "C" WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
void FUN_00870ac0(char *world, nuvec_s *pos);
extern "C" ADDGAMEMSG AddGameMsg_Default;
extern "C" f32 lij1_var_00943814, STATSPOSY;
f32 FUN_00870fe0(i32 index);
extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *m);

void Pup_UpdatePowerUp(char *world, char *pickup) {
    FUN_00870ac0(world, (nuvec_s *)(pickup + 8));
    ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)("Grv_GuardWeaponLp", (nuvec_s *)(pickup + 8));
}

void FUN_00871240(void *message) {
    *(u16 *)((char *)message + 0xea) = (u16)(i32)(*(u16 *)((char *)message + 0xea) + 16384.0 * FRAMETIME);
    if (*(i8 *)((char *)message + 0x10d) == 0 || *(i8 *)((char *)message + 0x10d) == 1) {
        *(f32 *)((char *)message + 0x8c) = FUN_00870fe0(*(i8 *)((char *)message + 0x10d)) + STATSPOSY;
    }
}

static void FUN_lb1x0048b910(i32 flag) {
    nuvec_s v;
    ADDGAMEMSG msg;
    v.x = flag ? lij1_var_00943814 : -lij1_var_00943814;
    v.y = FUN_00870fe0(flag) + STATSPOSY;
    WORLDINFO_s *w = WORLD;
    msg = AddGameMsg_Default;
    v.z = 1.0f;
    *(i16 *)((char *)&msg + 0x26) = 0x23;
    msg.special = &w->lev_objs[0x23].special;
    msg.scale = 0.6f;
    msg.target_scale = 0.0f;
    msg.duration = 0.3f;
    msg.position = &v;
    msg.flags = 0x20;
    AddGameMsg(&msg);
}

int FindGameMsgs(int, int, int, int, struct GAMEMESSAGE_s *, struct GAMEMESSAGE_s **, int);
typedef int (*FindGameMsgs_fn)(int type, int unused, int clear, int player, struct GAMEMESSAGE_s *exclude, struct GAMEMESSAGE_s **out);

void FUN_008712c0(void *message) {
    lij1_fn_GameAudio_PlaySfx(0x3b, 0, 0, 0);
    if (((FindGameMsgs_fn)FindGameMsgs)(7, 0, 0, *(i8 *)((char *)message + 0x10d), (GAMEMESSAGE_s *)message, 0)) {
        FUN_lb1x0048b910(*(i8 *)((char *)message + 0x10d));
    }
}
