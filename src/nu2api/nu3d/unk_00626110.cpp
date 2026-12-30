// from lij1 nu2api/nu3d/unk_005893e0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>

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
    u8 pad00[0x4];
    u8 open; // 0x4
    u8 pad05[0x3];
    Unk5936Slot *buf;      // 0x8
    Unk5936Stream *stream; // 0xc
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

void FUN_00626110(Unk589f10 *movie) {
    movie->stream->Stop();
    while (movie->stream->GetState() != 4) {
        Sleep(1);
    }
    movie->stream->Close();
    movie->stream->open = 0;
    movie->buf->Close();
    movie->buf->used = 0;
    movie->open = 0;
}
