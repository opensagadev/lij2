// from lij1 nu2api/nu3d/unk_0058a100.cpp

#include "../../nu2api/nucore/common.h"
#include <d3d9.h>
struct NuFmvBuffer;
struct numtl_s;
struct FMVBINK_s;

struct FMVBINK_s {
    u8 pad00[0xd0];
    u32 num_tracks; // 0xd0
    u8 padd4[0x17c];
    u32 *track_ids; // 0x250
};

typedef struct numtl_s {
    u8 pad00[0x2c4];
} NUMTL;

struct BINKTEXTURESET_s {
    u8 pad00[0xd8];
};

struct NuTex {
    u8 pad00[0x80];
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

bool NuFmvStreamPCBink::TrackExists(u32 track) {
    FMVBINK_s *b = bink;
    u32 n = b->num_tracks;
    for (u32 i = 0; i != n; i++) {
        if (b->track_ids[i] == track) {
            return true;
        }
    }
    return false;
}
