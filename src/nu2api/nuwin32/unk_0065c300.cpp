// from lij1 nu2api/nuwin32/d3dCalls_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <d3d9.h>
extern "C" i32 PCDeviceLastResult;

struct Unk_Vt2 {
    u8 pad00[0x2c];
    i32(__stdcall *fn)(void *, i32, i32, i32, i32); // 0x2c
};

struct Unk_VtObj2 {
    struct Unk_Vt2 *vt;
};

void FUN_0065c330(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
}

void FUN_0065c300(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
}
