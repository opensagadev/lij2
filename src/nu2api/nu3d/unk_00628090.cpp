// from lb1 nu2api/nu3d/unk_00699f00.cpp

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "shader_builder_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

char *ShaderCompilerBufferAllocator::CopyTerminated() {
    char *copy = (char *)::operator new(length + 1);
    memcpy(copy, data, length);
    copy[length] = 0;
    return copy;
}

// from lij1 nu2api/nu3d/unk_0066fa90.cpp
#include <xmmintrin.h>
#include <stdlib.h>
#include <new>
struct VirtualStackAllocatorLij1;

struct ShaderLexicalSliceLij1 { // size 0x8
    const char *begin;          // 0x0
    i32 length;                 // 0x4

    ShaderLexicalSliceLij1(const char *text, i32 size) : begin(text), length(size) {
    }

    bool Equals(const char *text);
    bool StartsWith(const char *text);
    char *HeapCopy();
    char *ArenaCopy(VirtualStackAllocatorLij1 *arena);
    i32 AsInteger(i32 skipped_prefix);
    const char *GetBegin();
    const char *At(i32 offset);
    bool NotEquals(const char *text);
};

struct ShaderLexicalSliceLij1;

struct VirtualStackAllocatorLij1 { // size 0x10
    u8 owns_memory;                // 0x0
    u8 *cursor;                    // 0x4
    u8 *end;                       // 0x8
    u8 *base;                      // 0xc
    VirtualStackAllocatorLij1();
    VirtualStackAllocatorLij1(i32);
    VirtualStackAllocatorLij1(void *, u32);
    VirtualStackAllocatorLij1(VirtualStackAllocatorLij1 &, u32);
    ~VirtualStackAllocatorLij1();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocatorLij1 &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(i32 size) {
        u8 *memory = (u8 *)((u32)(cursor + 0xf) & 0xfffffff0);
        cursor = memory + size;
        return memory;
    }
};

void ShaderCompilerBufferAllocator::Resize(i32 size) {
    char *memory = (char *)::operator new(size);
    i32 copied = length < size ? length : size;
    memcpy(memory, data, copied);
    ::operator delete(data);
    data = memory;
    capacity = size;
    if (length > size) {
        length = size;
    }
}

void ShaderCompilerBufferAllocator::AppendBytes(const char *source, i32 count) {
    if (length + count > capacity) {
        Resize((3 * (length + count)) / 2);
    }
    strncpy(data + length, source, count);
    length += count;
}

i32 ShaderCompilerBufferAllocator::Find(const char *text, i32 start) {
    const char *match = text;
    char *cursor = data + start;
    for (; start < length; ++start, ++cursor) {
        if (*match == 0) {
            return start - (match - text);
        }
        if (*cursor != *match) {
            if (match != text) {
                match = text;
            }
        } else {
            ++match;
        }
    }
    return -1;
}

void ShaderCompilerBufferAllocator::WriteBytes(i32 offset, const void *source, i32 count) {
    memcpy(data + offset, source, count);
}

bool ShaderCompilerBufferAllocator::MatchesAt(i32 start, const char *text) {
    char *cursor = data + start;
    for (; start < length && *text != 0; ++start, ++cursor, ++text) {
        if (*cursor != *text) {
            return false;
        }
    }
    return true;
}

void ShaderCompilerBufferAllocator::OverwriteText(i32 start, const char *text) {
    char *cursor = data + start;
    for (; start < length && *text != 0; ++start, ++cursor, ++text) {
        *cursor = *text;
    }
}
