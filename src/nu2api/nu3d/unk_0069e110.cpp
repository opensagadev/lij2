// from lb1 nu2api/nu3d/unk_0069e110.cpp

#include "../../gameapi/emptystring_unk.h"
#include "../numath/nuinline_unk.h"
#include "shader_alloc_unk.h"
#include <string>
#include <vector>
struct ShaderParserInclude;
template bool std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Inside(const char *);

template <class T> void SafeDeleteArray(T *&p) {
    if (p != 0) {
        delete[] p;
        p = 0;
    }
}

template void SafeDeleteArray<char const>(char const *&);

template ShaderParserInclude **std::_Allocate<ShaderParserInclude *>(unsigned int, ShaderParserInclude **);

template char *std::_Allocate<char>(unsigned int, char *);

template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<char *, char *>(char *&, char *&);

// The char_traits<char> copy and move wrappers are byte-identical in pairs:
// each pair is instantiated under both overloads of _Traits_helper.
template char *std::_Traits_helper::copy_s<std::char_traits<char>>(char *, size_t, const char *, size_t);

template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<ShaderParserInclude **, ShaderParserInclude **>(ShaderParserInclude **&,
                                                                                                     ShaderParserInclude **&);

template ShaderParserInclude **stdext::unchecked_copy<ShaderParserInclude **, ShaderParserInclude **>(ShaderParserInclude **,
                                                                                                      ShaderParserInclude **,
                                                                                                      ShaderParserInclude **);

template char *std::_Traits_helper::move_s<std::char_traits<char>>(char *, size_t, const char *, size_t);

template void std::_Fill<ShaderParserInclude **, ShaderParserInclude *>(ShaderParserInclude **, ShaderParserInclude **,
                                                                        ShaderParserInclude *const &);

template std::_Undefined_move_tag std::_Move_cat<ShaderParserInclude **>(ShaderParserInclude **const &);

template ShaderParserInclude **stdext::_Unchecked_move_backward<ShaderParserInclude **, ShaderParserInclude **>(ShaderParserInclude **,
                                                                                                                ShaderParserInclude **,
                                                                                                                ShaderParserInclude **);

template void std::_Fill_n<ShaderParserInclude **, unsigned int, ShaderParserInclude *>(ShaderParserInclude **, unsigned int,
                                                                                        ShaderParserInclude *const &,
                                                                                        std::_Range_checked_iterator_tag);

template ShaderParserInclude **
stdext::_Unchecked_uninitialized_move<ShaderParserInclude **, ShaderParserInclude **, std::allocator<ShaderParserInclude *>>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **, std::allocator<ShaderParserInclude *> &);

void operator delete(void *p) throw();

template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Eos(size_type);

template std::_Vector_const_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::_Vector_const_iterator(
    ShaderParserInclude **, const std::_Container_base *);

struct ShaderParseNode {
    u32 w0, w1, w2, w3, w4;
};

struct ShaderParserNode {
    int pad0;
    ShaderParserNode *next;
};

struct VirtualStackAllocator;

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
    void AddCmdNode(int a, int b, const char *text);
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

struct ShaderParsePool {
    char pad0[4];
    u32 cur;
};

struct ShaderParseStack {
    char pad0[0x114];
    ShaderParseNode *first;
    u32 *link;
    ShaderParsePool *pool;
    char pad1[0x134 - 0x120];
    ShaderParseNode *stack[1];
    char pad2[0x2c4 - 0x138];
    i32 depth;
    ShaderParseNode *stack2[1];
    char pad3[0x458 - 0x2cc];
    i32 depth2;
    void PushNode(u32 arg);
    void PushNode2(u32 arg);
};

// The element types of these further std::vector instantiations are unknown.
struct Unk_0069e640Elem;

template Unk_0069e640Elem **
stdext::_Unchecked_move_backward<Unk_0069e640Elem **, Unk_0069e640Elem **>(Unk_0069e640Elem **, Unk_0069e640Elem **, Unk_0069e640Elem **);

template void std::_Fill_n<Unk_0069e640Elem **, unsigned int, Unk_0069e640Elem *>(Unk_0069e640Elem **, unsigned int,
                                                                                  Unk_0069e640Elem *const &,
                                                                                  std::random_access_iterator_tag,
                                                                                  std::_Range_checked_iterator_tag);

// The four _Umove bodies are byte-identical; each is instantiated under another
// of the STL's names for it so that match.py can tell the symbols apart.
template Unk_0069e640Elem **std::_Uninitialized_copy<Unk_0069e640Elem **, Unk_0069e640Elem **, std::allocator<Unk_0069e640Elem *>>(
    Unk_0069e640Elem **, Unk_0069e640Elem **, Unk_0069e640Elem **, std::allocator<Unk_0069e640Elem *> &);

void ShaderParseStack::PushNode(u32 arg) {
    ((ShaderCompilerParser *)this)->FlushText();
    link = (u32 *)((char *)stack[depth - 1] + 0xc);
    ShaderParsePool *p = pool;
    u32 a = (p->cur + 3) & ~3u;
    p->cur = a + 0x14;
    ShaderParseNode *n;
    if (a) {
        n = (ShaderParseNode *)a;
        n->w0 = 0;
        n->w1 = 0;
        n->w2 = 0;
        n->w3 = 0;
        n->w4 = arg;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
    stack[depth] = n;
    depth += 1;
    link = (u32 *)((char *)n + 8);
}

void ShaderParseStack::PushNode2(u32 arg) {
    ((ShaderCompilerParser *)this)->FlushText();
    ShaderParsePool *p = pool;
    u32 a = (p->cur + 3) & ~3u;
    p->cur = a + 0x14;
    ShaderParseNode *n;
    if (a) {
        n = (ShaderParseNode *)a;
        n->w0 = 0;
        n->w1 = 0;
        n->w2 = 0;
        n->w3 = 0;
        n->w4 = arg;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
    stack[depth] = n;
    depth += 1;
    stack2[depth2] = n;
    depth2 += 1;
    link = (u32 *)((char *)n + 8);
}

struct VirtualStackAllocator;
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

struct ShaderParseStr {
    u32 w0, w1;
    char *a;
    char *b;
};

struct ShaderParseStrOwner {
    char pad0[0x114];
    ShaderParseStr *first;
    u32 *link;
    ShaderParsePool *pool;
    void PushStr(const char *s1, const char *s2);
};

void ShaderParseStrOwner::PushStr(const char *s1, const char *s2) {
    ((ShaderCompilerParser *)this)->FlushText();
    char *a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
    char *b;
    if (s2) {
        b = ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool);
    } else {
        b = 0;
    }
    ShaderParsePool *p = pool;
    u32 x = (p->cur + 3) & ~3u;
    p->cur = x + 0x10;
    ShaderParseStr *n;
    if (x) {
        n = (ShaderParseStr *)x;
        n->w0 = 1;
        n->w1 = 0;
        n->a = a;
        n->b = b;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
}

struct ShaderParseBig {
    u32 w0, w1, w2, w3, w4;
    char *s1;
    u32 w6;
    char *s2;
    u32 w8, w9;
};

struct ShaderParseBigOwner {
    char pad0[0x114];
    ShaderParseBig *first;
    u32 *link;
    ShaderParsePool *pool;
    void PushBig(u32 a1, u32 a2, u32 a3, const char *s1, u32 a5, const char *s2, u32 a7, u32 a8);
};

void ShaderParseBigOwner::PushBig(u32 a1, u32 a2, u32 a3, const char *s1, u32 a5, const char *s2, u32 a7, u32 a8) {
    ((ShaderCompilerParser *)this)->FlushText();
    char *a;
    a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
    char *b;
    if (s2) {
        b = ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool);
    } else {
        b = 0;
    }
    ShaderParsePool *p = pool;
    u32 x = (p->cur + 3) & ~3u;
    p->cur = x + 0x28;
    ShaderParseBig *n;
    if (x) {
        n = (ShaderParseBig *)x;
        n->w2 = a1;
        n->w3 = a2;
        n->w4 = a3;
        n->w6 = a5;
        n->s2 = b;
        n->w0 = 3;
        n->w1 = 0;
        n->s1 = a;
        n->w8 = a7;
        n->w9 = a8;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
}

template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Tidy(bool, unsigned int);

template std::_Vector_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::_Vector_iterator(
    ShaderParserInclude **, const std::_Container_base *);

template char *std::_Traits_helper::copy_s<std::char_traits<char>>(char *, size_t, const char *, size_t, std::_Secure_char_traits_tag);

template char *std::_Traits_helper::move_s<std::char_traits<char>>(char *, size_t, const char *, size_t, std::_Secure_char_traits_tag);

typedef std::vector<ShaderParserInclude *>::iterator ShaderIncludeIt;

template ShaderIncludeIt std::_Vector_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::operator+(int) const;

struct Unk_0069f260Elem;
template Unk_0069f260Elem **stdext::unchecked_copy<Unk_0069f260Elem **, Unk_0069f260Elem **>(Unk_0069f260Elem **, Unk_0069f260Elem **,
                                                                                             Unk_0069f260Elem **);

template bool std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Grow(unsigned int, bool);

template ShaderParserInclude **
stdext::checked_uninitialized_copy<ShaderParserInclude **, ShaderParserInclude **, std::allocator<ShaderParserInclude *>>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **, std::allocator<ShaderParserInclude *> &);

struct ShaderParserInclude {
    char *name;                         // 0x0
    ShaderCompilerBufferAllocator text; // 0x4

    ShaderParserInclude(char *owned_name, i32 size) : name(owned_name), text(size, true) {
    }

    ~ShaderParserInclude();
    ShaderParserInclude *Destroy(u32 flags);
};

void ShaderCompilerParser::BeginElse() {
    FlushText();
    *(char **)((char *)this + 0x118) = ((char **)((char *)this + 0x130))[*(i32 *)((char *)this + 0x2c4)] + 0xc;
}

void ShaderCompilerParser::EndIf() {
    FlushText();
    while (branches[branch_count - 1] != scopes[scope_count - 1]) {
        --branch_count;
    }
    --branch_count;
    tail = &branches[branch_count]->next;
    --scope_count;
}

struct ShaderParserTextNode {
    int type;
    ShaderParserNode *next;
    u8 flag;
};

void ShaderCompilerParser::AddFlagNode(u8 flag) {
    FlushText();
    VirtualStackAllocator *a = arena;
    int p = ((int)a->cursor + 3) & ~3;
    a->cursor = (u8 *)(p + 0xc);
    ShaderParserTextNode *n;
    if (p != 0) {
        n = (ShaderParserTextNode *)p;
        n->type = 5;
        n->next = NULL;
        n->flag = flag;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserValueNode {
    int type;
    ShaderParserNode *next;
    int value;
};

void ShaderCompilerParser::AddValueNode(int value) {
    FlushText();
    VirtualStackAllocator *a = arena;
    int p = ((int)a->cursor + 3) & ~3;
    a->cursor = (u8 *)(p + 0xc);
    ShaderParserValueNode *n;
    if (p != 0) {
        n = (ShaderParserValueNode *)p;
        n->type = 6;
        n->next = NULL;
        n->value = value;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

struct ShaderParserStrNode {
    int type;
    ShaderParserNode *next;
    char *text;
};

void ShaderCompilerParser::AddTextNode(const char *text) {
    FlushText();
    char *s = ShaderCloneArenaString(text, arena);
    VirtualStackAllocator *a = arena;
    int p = ((int)a->cursor + 3) & ~3;
    a->cursor = (u8 *)(p + 0xc);
    ShaderParserStrNode *n;
    if (p != 0) {
        n = (ShaderParserStrNode *)p;
        n->type = 2;
        n->next = NULL;
        n->text = s;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserCmdNode {
    int type;
    ShaderParserNode *next;
    int a;
    int b;
    char *text;
};

void ShaderCompilerParser::AddCmdNode(int a, int b, const char *text) {
    FlushText();
    char *s = ShaderCloneArenaString(text, arena);
    VirtualStackAllocator *v = arena;
    int p = ((int)v->cursor + 3) & ~3;
    v->cursor = (u8 *)(p + 0x14);
    ShaderParserCmdNode *n;
    if (p != 0) {
        n = (ShaderParserCmdNode *)p;
        n->type = 4;
        n->next = NULL;
        n->a = a;
        n->b = b;
        n->text = s;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

template void std::_Fill_n<Unk_0069f260Elem **, unsigned int, Unk_0069f260Elem *>(Unk_0069f260Elem **, unsigned int,
                                                                                  Unk_0069f260Elem *const &,
                                                                                  std::random_access_iterator_tag,
                                                                                  std::_Range_checked_iterator_tag);

template Unk_0069f260Elem **std::_Uninitialized_move<Unk_0069f260Elem **, Unk_0069f260Elem **, std::allocator<Unk_0069f260Elem *>>(
    Unk_0069f260Elem **, Unk_0069f260Elem **, Unk_0069f260Elem **, std::allocator<Unk_0069f260Elem *> &);

template unsigned int std::vector<ShaderParserInclude *>::capacity() const;

template unsigned int std::vector<ShaderParserInclude *>::size() const;

template bool std::vector<ShaderParserInclude *>::_Buy(unsigned int);
