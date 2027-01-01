// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>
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

struct ShaderParserInclude;

void FUN_006b1a20(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}

struct VirtualStackAllocator;

void FUN_006b19f0(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}

struct ShaderParserInclude {
    char *name;                         // 0x0
    ShaderCompilerBufferAllocator text; // 0x4

    ShaderParserInclude(char *owned_name, i32 size) : name(owned_name), text(size, true) {
    }

    ~ShaderParserInclude();
    ShaderParserInclude *Destroy(u32 flags);
};

struct ShaderLexicalSlice {
    const char *begin; // 0x0
    i32 length;        // 0x4

    ShaderLexicalSlice(const char *b, i32 n) : begin(b), length(n) {
    }

    bool Equals(const char *text);
    bool StartsWith(const char *text);
    i32 AsInteger(i32 skipped_prefix);
    char *HeapCopy();
    char *ArenaCopy(VirtualStackAllocator *arena);
};

struct ShaderParserIncludeVector {
    ShaderParserInclude **Ufill(ShaderParserInclude **first, u32 count, ShaderParserInclude *const *value);
    ShaderParserInclude **Ucopy(ShaderParserInclude *const *first, ShaderParserInclude *const *last, ShaderParserInclude **dest);
};

ShaderParserInclude **ShaderParserIncludeVector::Ucopy(ShaderParserInclude *const *first, ShaderParserInclude *const *last,
                                                       ShaderParserInclude **dest) {
    i32 count = last - first;
    ShaderParserInclude **end = dest + count;
    if (count != 0) {
        memmove_s(dest, count * sizeof(*first), first, count * sizeof(*first));
    }
    return end;
}

template unsigned int std::vector<ShaderParserInclude *>::capacity() const;
template unsigned int std::vector<ShaderParserInclude *>::size() const;
