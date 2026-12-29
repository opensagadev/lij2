// from lij1 nu2api/nu3d/unk_0066d7f0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct VirtualStackAllocator;

struct ShaderLexicalSlice { // size 0x8
    const char *begin;      // 0x0
    i32 length;             // 0x4

    ShaderLexicalSlice(const char *text, i32 size) : begin(text), length(size) {
    }

    bool Equals(const char *text);
    bool StartsWith(const char *text);
    char *HeapCopy();
    char *ArenaCopy(VirtualStackAllocator *arena);
    i32 AsInteger(i32 skipped_prefix);
    const char *GetBegin();
    const char *At(i32 offset);
    bool NotEquals(const char *text);
};

struct ShaderLexicalSlice;

struct VirtualStackAllocator { // size 0x10
    u8 owns_memory;            // 0x0
    u8 *cursor;                // 0x4
    u8 *end;                   // 0x8
    u8 *base;                  // 0xc
    VirtualStackAllocator();
    VirtualStackAllocator(i32);
    VirtualStackAllocator(void *, u32);
    VirtualStackAllocator(VirtualStackAllocator &, u32);
    ~VirtualStackAllocator();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocator &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(i32 size) {
        u8 *memory = (u8 *)((u32)(cursor + 0xf) & 0xfffffff0);
        cursor = memory + size;
        return memory;
    }
};

struct ShaderCompilerBufferAllocator { // size 0x10
    char *data;                        // 0x0
    i32 length;                        // 0x4
    i32 capacity;                      // 0x8
    u8 owns_memory;                    // 0xc
    ShaderCompilerBufferAllocator(i32 size, bool owns);
    ShaderCompilerBufferAllocator(VirtualStackAllocator &memory, i32 size);
    ~ShaderCompilerBufferAllocator();
    char *CopyTerminated();
    void Resize(i32 size);
    void AppendBytes(const char *source, i32 count);
    i32 Find(const char *text, i32 start);
    bool MatchesAt(i32 start, const char *text);
    void OverwriteText(i32 start, const char *text);
    void WriteBytes(i32 offset, const void *source, i32 count);
    void AppendText(const char *);
    void Append(const char *str);
    ShaderCompilerBufferAllocator &AppendStr(const char *str);
    ShaderCompilerBufferAllocator &operator<<(const char *);
    ShaderCompilerBufferAllocator &operator<<(i32);
    void AppendInt(i32);
    void AppendSlice(const ShaderLexicalSlice &slice);
    ShaderCompilerBufferAllocator &operator<<(const ShaderLexicalSlice &slice);
    void AppendChar(char value);
    char *TerminatedText();
    void SetLength(i32 new_length);

    i32 GetLength() {
        return length;
    }

    char *GetData() {
        return data;
    }

    void Clear() {
        length = 0;
    }
};

struct NuPadUnk006ae2e0 {
    char pad[0x10];
    ~NuPadUnk006ae2e0();
};

struct ShaderCompilerOwner_97e40 {
    char pad0[0xa34];
    NuPadUnk006ae2e0 a34;
    NuPadUnk006ae2e0 a44;
    char pada54[0xa7c - 0xa54];
    ShaderCompilerBufferAllocator a7c;
    ~ShaderCompilerOwner_97e40();
};

ShaderCompilerOwner_97e40::~ShaderCompilerOwner_97e40() {
}
