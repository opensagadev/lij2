// from lij1 legogame/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct GAMEMESSAGE_s;

typedef struct nuvec_s {
    f32 x;
    u8 pad_y[0x8];
    f32 y;
    f32 z;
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

typedef struct ADDGAMEMSG_s {
    u8 pad00[0x4];
    nuvec_s *position; // 0x4
    u8 pad08[0x4];
    f32 scale; // 0xc
    u8 pad10[0x8];
    f32 target_scale; // 0x18
    u8 pad1c[0x4];
    u32 flags;    // 0x20
    f32 duration; // 0x24
    u8 pad28[0x8];
    nuhspecial_s *special; // 0x30
    u8 pad34[0x24];
} ADDGAMEMSG;

struct nuvec_s;
extern "C" f32 STATSPOSY;

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x0
    u8 pad0c[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x34c];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x28c0];
};

extern WORLDINFO_s *WORLD;
extern struct AimMessageIndy g_unk00ecf930;
extern "C" f32 g_unk00c85b8c, STATSPOSY;
f32 FUN_00870fe0(i32 index);

struct AimMessageLiveIndy *FUN_008dd1d0(struct AimMessageIndy *);
typedef struct GAMEMESSAGE_s *(*FUN_008dd1d0_fn)(ADDGAMEMSG_s *m);

void FUN_00871170(i32 flag) {
    nuvec_s v;
    ADDGAMEMSG msg;
    v.x = flag ? g_unk00c85b8c : -g_unk00c85b8c;
    v.y = FUN_00870fe0(flag) + STATSPOSY;
    WORLDINFO_s *w = WORLD;
    msg = (*(ADDGAMEMSG *)&g_unk00ecf930);
    v.z = 1.0f;
    *(i16 *)((char *)&msg + 0x26) = 0x23;
    msg.special = &w->lev_objs[0x23].special;
    msg.scale = 0.6f;
    msg.target_scale = 0.0f;
    msg.duration = 0.3f;
    msg.position = &v;
    msg.flags = 0x20;
    ((FUN_008dd1d0_fn)FUN_008dd1d0)(&msg);
}
