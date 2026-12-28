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
