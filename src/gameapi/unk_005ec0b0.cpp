// from lij1 legogame/unk_00530950.cpp

#include "../nu2api/nucore/common.h"
#include <windows.h>
struct nudathdr_s;

struct WRFORMAT_s {
    u8 pad00[0x14];
};

#pragma pack(push, 4)

class WavReader {
  public:
    WavReader();
    virtual ~WavReader();
    virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
    virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
    virtual HRESULT Close();
    virtual WRFORMAT_s *GetFormat();
    virtual u32 GetSize();
    virtual HRESULT ResetFile();
    virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
    virtual i32 SetOffset(f32 offset);

    struct CHUNKINFO {
        u32 id;     // 0x00
        u32 size;   // 0x04
        u32 offset; // 0x08, data start relative to base
    };

    u32 MakeFourCC(char *s);
    BOOL FindChunk(HANDLE file, char *id, CHUNKINFO *ck);
    BOOL LeaveChunk(HANDLE file, CHUNKINFO *ck);
    BOOL SetFilePointer64(HANDLE file, LONGLONG distance, LONGLONG *new_pos, DWORD method);

    u32 u04;     // 0x04
    HANDLE file; // 0x08
    u8 pad0c[0x10 - 0xc];
    LARGE_INTEGER base; // 0x10, start of the wave data in the file
    WRFORMAT_s format;  // 0x18
    i32 data_start;     // 0x2c
    i32 data_end;       // 0x30
    i32 position;       // 0x34
    i32 data_offset;    // 0x38
    u32 data_size;      // 0x3c
};

#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

u32 WavReader::MakeFourCC(char *s) {
    return ((((s[3] << 8) | s[2]) << 8 | s[1]) << 8) | s[0];
}
