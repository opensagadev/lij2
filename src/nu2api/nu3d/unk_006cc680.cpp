// from lij1 nu2api/nu3d/unk_005893e0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
struct FmvSlot18;
class NuFmvStreamPCBink;

struct Unk5934Mtl {
    u8 pad00[0x74];
};

struct Unk5936Slot {
    virtual bool Init(void *start, i32 size, i32 flag);
    virtual void Close();
    virtual void *Alloc(i32 size, i32 align);
    virtual void Free(void *p);
    u8 used;
};

struct Unk5936Stream {
    virtual bool Open(const char *name, i32 language, Unk5936Slot *buf, void *mtl, i32 flags);
    virtual bool ReOpen(const char *name);
    virtual void Close();
    virtual void Start();
    virtual void Stop();
    virtual void SetVolume(f32 volume);
    virtual i32 GetState();
    virtual i32 Update(void *mtl, f32 sx, f32 sy, f32 alpha);
    u8 open;
};

struct Unk589f10 {
    Unk5934Mtl *mtl; // 0x0
    u8 open;         // 0x4
    u8 pad05[0x3];
    Unk5936Slot *buf;      // 0x8
    Unk5936Stream *stream; // 0xc
};

extern Unk589f10 g_unk00fc8ee8[2];
extern "C" i32 FUN_006bc160(char *name);
class NuFmvStreamPCBink;
struct FmvSlot18;
bool NuFmvAllocSlots(i32 unused, NuFmvStreamPCBink **stream, FmvSlot18 **slot);
char *NuStrIStr(char *text, char *substring);
i32 NuStrCpy(char *dst, const char *src);
extern "C" i32 NuFileExtConvert(char *dest, char *path, i32 size);
i32 NuLanguageGet(void);

Unk589f10 *FUN_006cc680(char *name, void *start, i32 end) {
    char path[0x200];
    if (name == 0) {
        return 0;
    }
    if (NuStrIStr(name, ".bik") != 0 && FUN_006bc160(name)) {
        NuStrCpy(path, name);
    } else {
        NuFileExtConvert(path, name, 0x200);
    }
    if (!FUN_006bc160(path)) {
        return 0;
    }
    Unk589f10 *movie = g_unk00fc8ee8[0].open ? &g_unk00fc8ee8[1] : &g_unk00fc8ee8[0];
    movie->open = 1;
    if (!NuFmvAllocSlots((i32)path, (NuFmvStreamPCBink **)&movie->stream, (FmvSlot18 **)&movie->buf)) {
        movie->open = 0;
        return 0;
    }
    movie->buf->Init(start, end, 0);
    i32 lang = NuLanguageGet();
    if (lang == 3) {
        lang = 2;
    }
    if (!movie->stream->Open(path, lang, movie->buf, movie->mtl, 9)) {
        movie->stream->open = 0;
        movie->buf->Close();
        movie->buf->used = 0;
        movie->open = 0;
        return 0;
    }
    movie->stream->Start();
    return movie;
}
