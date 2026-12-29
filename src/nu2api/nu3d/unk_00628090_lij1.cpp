// from lij1 nu2api/nu3d/unk_0066fa90.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <new>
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

__declspec(noinline) ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(VirtualStackAllocator &memory, i32 size) {
    i32 s = size;
    i32 align = (s < 0x10) ? s : 0x10;
    u32 p = ((u32)memory.cursor + align - 1) & ~(align - 1);
    memory.cursor = (u8 *)(p + s);
    data = (char *)p;
    capacity = s;
    length = 0;
    owns_memory = 0;
}

ShaderCompilerBufferAllocator::~ShaderCompilerBufferAllocator() {
    if (data != NULL && owns_memory) {
        ::operator delete(data);
        data = NULL;
    }
}

ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(i32 size, bool owns) {
    data = (char *)::operator new(size);
    capacity = size;
    owns_memory = owns;
    length = 0;
}
