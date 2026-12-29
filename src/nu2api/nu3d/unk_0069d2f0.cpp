// from lb1 nu2api/nu3d/unk_0069d2f0.cpp

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "shader_alloc_unk.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <string>

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
i32 ShaderConditionPrecedence(const char *token) {
    if (strcmp(token, "&&") == 0) {
        return 1;
    }
    if (strcmp(token, "||") == 0) {
        return 1;
    }
    if (strcmp(token, "==") == 0) {
        return 2;
    }
    if (strcmp(token, "<=") == 0) {
        return 2;
    }
    if (strcmp(token, ">=") == 0) {
        return 2;
    }
    if (strcmp(token, "<") == 0) {
        return 2;
    }
    if (strcmp(token, ">") == 0) {
        return 2;
    }
    if (strcmp(token, "!=") == 0) {
        return 2;
    }
    if (strcmp(token, "!") == 0) {
        return 3;
    }
    if (strcmp(token, "defined") == 0) {
        return 4;
    }
    if (strcmp(token, "\x80") == 0) {
        return 10;
    }
    return 1000;
}

// TCS layout, from saga-pc nu2api/shader_parser.cpp
struct ShaderParserNode {   // size 0x8
    i32 kind;               // 0x0
    ShaderParserNode *next; // 0x4

    ShaderParserNode(i32 node_kind);
};

class ShaderCompilerParser {
  public:
    char dirs[0x114];
    ShaderParserNode *head;  // 0x114
    ShaderParserNode **tail; // 0x118
    char pad_11c[0x124 - 0x11c];
    ShaderCompilerBufferAllocator text; // 0x124

    void SetIncludeDirectories(const char *src);
    bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
    bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position, ShaderCompilerBufferAllocator *line);
    void AppendNodeHook(ShaderParserNode *node);
    void AppendTextLine(const ShaderCompilerBufferAllocator &line);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_parser.cpp
extern "C" bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line, i32 *position) {
    for (i32 i = 0; i < line->length; ++i) {
        u8 c = line->data[i];
        if (c != ' ' && c != '\t') {
            if (c == '#') {
                *position = i;
                return true;
            }
            break;
        }
    }
    return false;
}

// from saga-pc nu2api/shader_parser.cpp
void ShaderCompilerParser::AppendNodeHook(ShaderParserNode *node) {
    if (tail == NULL) {
        head = node;
        tail = &node->next;
    } else {
        *tail = node;
        tail = &node->next;
    }
}
