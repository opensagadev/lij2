// from lij1 nu2api/nu3d/unk_00675630.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <memory>
#include <string>
#include <vector>
#include <xmemory>
#include <string.h>
#include <stdlib.h>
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
struct VirtualStackAllocator;

struct ShaderParseBigOwner {
    void FlushText();
    void PushBig(u32 a1, u32 a2, u32 a3, const char *s1, u32 a5, const char *s2, u32 a7, u32 a8);
    u8 pad00[0x120];
};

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

struct ShaderLexicalReader {
    bool Next(ShaderCompilerBufferAllocator *input, i32 *cursor, ShaderLexicalSlice *slice);
    i32 IsSpecialToken(const char *token);
};

struct ShaderParserNode {
    u8 pad00[0x8];
};

class ShaderCompilerParser { // size 0x45c
  public:
    char include_directories[0x100];             // 0x000
    std::vector<ShaderParserInclude *> includes; // 0x100
    u8 lexical_state[0x114 - 0x110];             // 0x110
    ShaderParserNode *head;                      // 0x114
    ShaderParserNode **tail;                     // 0x118
    VirtualStackAllocator *arena;                // 0x11c
    u8 emit_text;                                // 0x120
    u8 pad121[3];
    ShaderCompilerBufferAllocator alloc124;          // 0x124
    ShaderParserNode *branches[(0x2c4 - 0x134) / 4]; // 0x134
    i32 branch_count;
    ShaderParserNode *scopes[(0x458 - 0x2c8) / 4]; // 0x2c8
    i32 scope_count;

    ShaderCompilerParser();
    ~ShaderCompilerParser();
    void ClearIncludes();
    void FlushText();
    void BeginElse();
    void AddFlagNode(u8 flag);
    void AddValueNode(int value);
    void AddTextNode(const char *text);
    void AddFlagNode(int a, int b, const char *text);
    void EndIf();
    bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
    ShaderCompilerBufferAllocator *LoadInclude(const char *name);
    void ProcessDirective(ShaderCompilerBufferAllocator *input, i32 *cursor);
    void ParseDeclaration(ShaderCompilerBufferAllocator *input, i32 *cursor);
    u32 ParseExpression(ShaderCompilerBufferAllocator *input, i32 *cursor);
    bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position, ShaderCompilerBufferAllocator *line);

    void AppendTextLine(const ShaderCompilerBufferAllocator &line) {
        alloc124.AppendBytes(line.data, line.length);
    }

    void LoadSourceLines(ShaderCompilerBufferAllocator *input, i32 offset);
    ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset, u8 emit, VirtualStackAllocator *memory);
};

namespace Tokenizer {
    struct Token;
}

struct GraphBuilder {
    static i32 convertToSemantic(Tokenizer::Token const &token);
};

extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel);

static inline bool ShaderFlagsUniform(u32 flags) {
    return (flags & 0x20) != 0;
}

void ShaderCompilerParser::ParseDeclaration(ShaderCompilerBufferAllocator *input, i32 *cursor) {
    char temporary[200];
    VirtualStackAllocator memory(temporary, sizeof(temporary));
    i32 count = -1;
    i32 vertex = -1;
    i32 depth = 0;
    char *name = NULL;
    char *custom = NULL;
    i32 pixel = -1;
    i32 semantic = 1;
    u32 flags = 1;
    i32 state = 0;
    i32 type = 0;
    u8 shared = 0;
    ShaderLexicalSlice token(NULL, 0);
    while (state != 26 && ((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &token)) {
        switch (state) {
            case 0:
                if (token.Equals("nu2_use")) {
                    state = 2;
                } else if (token.Equals("nu2_declare")) {
                    state = 7;
                } else if (token.Equals("nu2_anchorPoint")) {
                    state = 22;
                } else if (token.Equals("nu2_showDefine")) {
                    state = 1;
                } else {
                    token.Equals("nu2_debug");
                    state = 26;
                }
                break;
            case 1: {
                u8 show;
                if (token.Equals("true")) {
                    show = 1;
                } else if (token.Equals("false")) {
                    show = 0;
                }
                AddFlagNode(show);
                state = 26;
                break;
            }
            case 2:
                if (token.Equals("(")) {
                    state = 3;
                } else {
                    state = 26;
                }
                break;
            case 3:
                if (token.Equals("vs_local")) {
                    flags = 0x2002;
                } else if (token.Equals("fs_local")) {
                    flags = 0x1004;
                } else if (token.Equals("varying")) {
                    flags = 0x3008;
                } else if (token.Equals("attribute")) {
                    flags = 0x2010;
                } else if (token.Equals("uniform")) {
                    flags = 0x3020;
                } else {
                    state = 26;
                    break;
                }
                state = 4;
                break;
            case 4:
                token.Equals(",");
                state = 5;
                break;
            case 5:
                if (token.Equals("*")) {
                    ++depth;
                } else {
                    name = token.ArenaCopy(&memory);
                    state = 6;
                }
                break;
            case 6:
                if (token.Equals(")")) {
                    AddFlagNode(flags, depth, name);
                }
                state = 26;
                break;
            case 7:
                token.Equals("(");
                state = 8;
                break;
            case 8:
                if (token.Equals("vs_local")) {
                    flags = 0x2002;
                    state = 12;
                } else if (token.Equals("fs_local")) {
                    flags = 0x1004;
                    state = 12;
                } else if (token.Equals("varying")) {
                    flags = 0x3008;
                    state = 12;
                } else if (token.Equals("attribute")) {
                    flags = 0x2010;
                    state = 12;
                } else if (token.Equals("uniform")) {
                    flags = 0x3020;
                    state = 10;
                } else if (token.Equals("shared")) {
                    state = 9;
                    shared = 1;
                } else {
                    state = 26;
                }
                break;
            case 9:
                if (token.Equals("uniform")) {
                    flags = 0x3020;
                    state = 10;
                } else {
                    state = 26;
                }
                break;
            case 10:
                if (token.Equals(",")) {
                    flags = 0x3020 | (shared ? 0x4000 : 0);
                    state = 13;
                } else {
                    if (token.StartsWith("vreg")) {
                        vertex = token.AsInteger(4);
                    } else if (token.StartsWith("freg")) {
                        pixel = token.AsInteger(4);
                    }
                    state = 11;
                }
                break;
            case 11:
                if (token.Equals(",")) {
                    state = 13;
                    flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
                } else {
                    if (token.StartsWith("vreg")) {
                        vertex = token.AsInteger(4);
                    } else if (token.StartsWith("freg")) {
                        pixel = token.AsInteger(4);
                    }
                    state = 12;
                }
                break;
            case 12: {
                token.Equals(",");
                if (ShaderFlagsUniform(flags)) {
                    flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
                }
                state = 13;
                break;
            }
            case 13:
                if (token.Equals("1")) {
                    type = 1;
                } else if (token.Equals("2")) {
                    type = 3;
                } else if (token.Equals("3")) {
                    type = 4;
                } else if (token.Equals("4")) {
                    type = 5;
                } else if (token.Equals("float")) {
                    type = 1;
                } else if (token.Equals("float1")) {
                    type = 2;
                } else if (token.Equals("float2")) {
                    type = 3;
                } else if (token.Equals("float3")) {
                    type = 4;
                } else if (token.Equals("float4")) {
                    type = 5;
                } else if (token.Equals("float3x3")) {
                    type = 6;
                } else if (token.Equals("float4x4")) {
                    type = 7;
                } else if (token.Equals("half")) {
                    type = 8;
                } else if (token.Equals("half1")) {
                    type = 9;
                } else if (token.Equals("half2")) {
                    type = 10;
                } else if (token.Equals("half3")) {
                    type = 11;
                } else if (token.Equals("half4")) {
                    type = 12;
                } else if (token.Equals("half3x3")) {
                    type = 13;
                } else if (token.Equals("half4x4")) {
                    type = 14;
                } else if (token.Equals("bool")) {
                    type = 15;
                } else if (token.Equals("hook")) {
                    type = 21;
                } else if (token.Equals("int")) {
                    type = 16;
                } else if (token.Equals("sampler")) {
                    type = 18;
                } else if (token.Equals("sampler1D")) {
                    type = 17;
                } else if (token.Equals("sampler2D")) {
                    type = 18;
                } else if (token.Equals("sampler3D")) {
                    type = 19;
                } else if (token.Equals("samplerCUBE")) {
                    type = 20;
                }
                state = type != 0 ? 14 : 26;
                break;
            case 14:
                if (token.Equals("[")) {
                    state = 15;
                } else if (token.Equals(",")) {
                    state = 18;
                } else {
                    state = 26;
                }
                break;
            case 15:
                if (token.Equals("]")) {
                    count = -2;
                    state = 17;
                } else {
                    count = token.AsInteger(0);
                    state = 16;
                }
                break;
            case 16:
                if (token.Equals("]")) {
                    state = 17;
                } else {
                    state = 26;
                }
                break;
            case 17:
                if (token.Equals(",")) {
                    state = 18;
                } else {
                    state = 26;
                }
                break;
            case 18:
                name = token.ArenaCopy(&memory);
                state = 19;
                break;
            case 19:
                token.Equals(",");
                state = 20;
                break;
            case 20:
                semantic = GraphBuilder::convertToSemantic(*(Tokenizer::Token const *)&token);
                if (semantic == 0) {
                    custom = token.ArenaCopy(&memory);
                }
                state = 21;
                break;
            case 21:
                if (token.Equals(")")) {
                    ((ShaderParseBigOwner *)this)->PushBig(flags, type, count, name, semantic, custom, vertex, pixel);
                }
                state = 26;
                break;
            case 22:
                token.Equals("(");
                state = 23;
                break;
            case 23:
                if (token.Equals("uniform")) {
                    flags = 0x3020;
                } else if (token.Equals("attribute")) {
                    flags = 0x2010;
                } else if (token.Equals("varying")) {
                    flags = 0x3008;
                } else if (token.Equals("vs_local")) {
                    flags = 0x2002;
                } else if (token.Equals("fs_local")) {
                    flags = 0x1004;
                } else {
                    state = 26;
                    break;
                }
                state = 24;
                break;
            case 24:
                if (token.Equals(")")) {
                    AddValueNode(flags);
                }
                state = 26;
                break;
            default:
                break;
        }
    }
}

inline bool ShaderCompilerParser::ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position, ShaderCompilerBufferAllocator *line) {
    if (*position >= text->length) {
        return false;
    }
    const char *c = text->data + *position;
    const char *end = text->data + text->length;
    i32 count = 0;
    while (c < end) {
        ++count;
        if (*c == '\n') {
            break;
        }
        ++c;
    }
    const char *source = text->data;
    line->AppendBytes(source + *position, count);
    *position += count;
    return true;
}

template unsigned int std::vector<ShaderParserInclude *>::capacity() const;
template unsigned int std::vector<ShaderParserInclude *>::size() const;

inline bool ShaderCompilerParser::NextIncludeDirectory(const char *paths, i32 *cursor, char *directory) {
    if (*cursor >= (i32)strlen(paths)) {
        return false;
    }
    paths += *cursor;
    while (*paths != 0 && *paths != ';') {
        *directory++ = *paths++;
        ++*cursor;
    }
    *directory = 0;
    if (*paths == ';') {
        ++*cursor;
    }
    return true;
}
