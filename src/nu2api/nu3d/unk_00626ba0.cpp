// from lij1 nu2api/nu3d/unk_0058a100.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <string.h>
struct NuFmvBuffer;
struct numtl_s;
struct FMVBINK_s;

struct FMVBINK_s {
    u32 width;  // 0x0
    u32 height; // 0x4
    u8 pad08[0x24c];
};

typedef struct numtl_s {
    u8 pad00[0x2c4];
} NUMTL;

extern "C" i32 PCDeviceHardwareVertexProcessingPC;

struct BINKTEXTURESET_s {
    u8 pad00[0x44];
    u32 ya_width;    // 0x44
    u32 ya_height;   // 0x48
    u32 crcb_width;  // 0x4c
    u32 crcb_height; // 0x50
    u8 pad54[0x64];
    IDirect3DTexture9 *tex[8]; // 0xb8
};

struct NuTex {
    i32 width;  // 0x0
    i32 height; // 0x4
    u8 pad08[0x10];
    u32 u18;           // 0x18
    u32 u1c;           // 0x1c
    u32 u20;           // 0x20
    u32 u24;           // 0x24
    u32 u28;           // 0x28
    u32 b2c : 5;       // 0x2c
    u32 b2c_rest : 27; // 0x2c
    u32 u30;           // 0x30
    u32 u34;           // 0x34
    u32 u38;           // 0x38
    u32 u3c;           // 0x3c
    u32 u40;           // 0x40
    u32 u44;           // 0x44
    u32 u48;           // 0x48
    u32 u4c;           // 0x4c
    u32 u50;           // 0x50
    u32 u54;           // 0x54
    u8 pad58[0x1c];
    u32 u74;                   // 0x74
    u32 u78;                   // 0x78
    IDirect3DTexture9 *d3dtex; // 0x7c
    u8 pad80[0x24];
};

struct NuFmvRefCountedObject {
    NuFmvRefCountedObject() {
        open = 0;
    }

    u8 open; // 0x04
};

class NuFmvStream : public NuFmvRefCountedObject {
  public:
    NuFmvStream();
    virtual bool Open(char const *name, i32 language, NuFmvBuffer *buffer, numtl_s *mtl, u32 flags) = 0;
    virtual bool ReOpen(char const *name);
    virtual void Close() = 0;
};

class NuFmvStreamPCBink : public NuFmvStream {
  public:
    NuFmvStreamPCBink();
    virtual bool Open(char const *name, i32 language, NuFmvBuffer *buffer, numtl_s *mtl, u32 flags);
    static i32 ms_OpenCriticalSection;
    virtual void Close();
    virtual void Start();
    virtual void Stop();
    virtual void SetVolume(f32 volume);

    void ReleaseTextures(bool all);
    bool TrackExists(u32 track);
    void ReleaseVideoResources();
    i32 GetNextFrame();
    void BlitSM1Texture();
    bool CreateTextures(bool all);
    void MapBinkTexturesToTIDs();
    void RestoreVideoResources();

    FMVBINK_s *bink;      // 0x08
    char const *filename; // 0x0c
    u32 first_track;      // 0x10
    u32 tracks[5];        // 0x14
    u32 track_count;      // 0x28
    numtl_s *mtl;         // 0x2c
    u8 b30;               // 0x30
    u8 b31;               // 0x31
    u8 b32;               // 0x32
    u8 pad33;
    BINKTEXTURESET_s textures; // 0x34
    u32 u10c;                  // 0x10c
    u32 u110;                  // 0x110
    u32 u114;                  // 0x114
    NuTex tex[3];              // 0x118, Y/cR/cB planes
    u32 u298;                  // 0x298
    NuTex sm1;                 // 0x29c, shader model 1 path
    u8 b31c;                   // 0x31c
    u8 pad31d[0x320 - 0x31d];
};

void NuFmvStreamPCBink::MapBinkTexturesToTIDs() {
    tex[0].b2c = 0;
    tex[0].u18 = 0;
    tex[0].u1c = 0;
    tex[0].u20 = u10c;
    tex[0].u24 = 0;
    tex[0].u28 = 0;
    tex[0].u30 = 0;
    tex[0].u34 = 0;
    tex[0].u38 = 0;
    tex[0].u3c = 0;
    tex[0].u40 = 1;
    tex[0].u44 = 0;
    tex[0].u48 = 0;
    tex[0].u4c = 0;
    tex[0].u50 = 0;
    tex[0].u54 = 0;
    tex[0].u74 = 0;
    tex[0].u78 = 0;
    tex[1] = tex[0];
    tex[2] = tex[0];
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        tex[0].width = textures.ya_width;
        tex[0].height = textures.ya_height;
        tex[0].d3dtex = textures.tex[4];
        tex[1].width = textures.crcb_width;
        tex[1].height = textures.crcb_height;
        tex[1].d3dtex = textures.tex[5];
        tex[2].width = textures.crcb_width;
        tex[2].height = textures.crcb_height;
        tex[2].d3dtex = textures.tex[6];
    } else {
        sm1.width = bink->width;
        sm1.height = bink->height;
        IDirect3DTexture9 *d3dtex = sm1.d3dtex;
        sm1 = tex[0];
        sm1.d3dtex = d3dtex;
    }
}

NuFmvStreamPCBink::NuFmvStreamPCBink() {
    bink = 0;
    b30 = 0;
    b32 = 1;
    u10c = 0;
    u110 = 0;
    u114 = 0;
    u298 = 0;
    b31c = 0;
    memset(&tex[0], 0, sizeof(NuTex));
    memset(&tex[1], 0, sizeof(NuTex));
    memset(&tex[2], 0, sizeof(NuTex));
    memset(&sm1, 0, sizeof(NuTex));
}
