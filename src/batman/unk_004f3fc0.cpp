// from lb1 batman/unk_004782f0.cpp

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../gameapi/statuspacket_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <string.h>

struct Unk478810Obj {
    u8 pad0[0x84];
    u8 b84;
};

struct Unk4785a0Special {
    i32 a;
    i32 b;
    i32 c;
};

struct Unk4785a0Ent {
    void *draw;                // 0x00
    void *update;              // 0x04
    void *reset;               // 0x08
    i32 id;                    // 0x0c
    i32 f10;                   // 0x10
    char *name;                // 0x14
    Unk4785a0Special *special; // 0x18
    u8 pad1c[0x2c - 0x1c];
};

extern Unk4785a0Ent g_unk00e04998[23];
void FUN_004787a0(i32 **obj);

i32 FUN_004787b0(void);

i32 Unk_00478800(void);

void FUN_00478810(Unk478810Obj *obj);

struct Unk478900Sel {
    i32 pad0[3];
    i32 id; // 0xc
    i16 s10;
    char pad12[0x20 - 0x12];
    i32 i20;
    f32 f24;
};

struct Unk478900Obj {
    char pad0[0xbc];
    u8 flagsbc;
    char padbd[0x130 - 0xbd];
    Unk478900Sel *p130;
    Unk478900Sel *p134;
    Unk478900Sel *p138;
};

void FUN_00478900(Unk478900Obj *obj);

#include "../nu2api/nu3d/nuhspecial.h"
#include "../gameapi/gamepads_unk.h"
struct Unk0064cdd0Entry;
void FUN_008f02d0(Unk0064cdd0Entry *entry, u32 *src);

extern char dat_00f098a8[16];
#include "../gameapi/fadesys_unk.h"
i32 FUN_004787b0(void);

void FUN_004787a0(i32 **obj);

i32 Unk_00478800(void);

struct Unk478810Obj;
void FUN_00478810(Unk478810Obj *obj);

struct Unk478900Obj;
void FUN_00478900(Unk478900Obj *obj);

int FUN_008ef820(u8 *p);

struct Unk0064f480Obj;
i32 FUN_0064f480(Unk0064f480Obj *o);

void FUN_004f3fc0(void) {
    u32 buf[12];
    memset(buf, 0, sizeof(buf));
    *(f32 *)&buf[8] = 2.0f;
    buf[0] = (u32)dat_00f098a8;
    buf[1] = (u32)FUN_004787b0;
    buf[3] = (u32)FUN_004787a0;
    buf[2] = (u32)Unk_00478800;
    buf[5] = (u32)FUN_00478810;
    buf[6] = (u32)FUN_008ef820;
    buf[7] = (u32)FUN_0064f480;
    buf[4] = (u32)FUN_00478900;
    FUN_008f02d0((Unk0064cdd0Entry *)g_unk00e04998, buf);
}

extern Unk4785a0Ent g_unk00e04998[23];
extern char dat_00f098a8[16];
extern Unk4785a0Ent g_unk00e04998[23];
extern char dat_00f098a8[16];
