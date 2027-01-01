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

i32 ShaderConditionPrecedence(const char *token);

// from saga-pc nu2api/shader_lexical.cpp
extern "C" bool ShaderConditionHigherPrecedence(const char *left, const char *right) {
    return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}

void operator delete(void *p) throw();

template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Eos(size_type);

template std::_Vector_const_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::_Vector_const_iterator(
    ShaderParserInclude **, const std::_Container_base *);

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

struct VirtualStackAllocator;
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

template void std::_Fill_n<Unk_0069f260Elem **, unsigned int, Unk_0069f260Elem *>(Unk_0069f260Elem **, unsigned int,
                                                                                  Unk_0069f260Elem *const &,
                                                                                  std::random_access_iterator_tag,
                                                                                  std::_Range_checked_iterator_tag);

template Unk_0069f260Elem **std::_Uninitialized_move<Unk_0069f260Elem **, Unk_0069f260Elem **, std::allocator<Unk_0069f260Elem *>>(
    Unk_0069f260Elem **, Unk_0069f260Elem **, Unk_0069f260Elem **, std::allocator<Unk_0069f260Elem *> &);

struct ShaderParserBlobNode {
    int type;
    ShaderParserNode *next;
    char *data;
    int size;
};

void ShaderCompilerParser::FlushText() {
    int n = *(int *)((char *)this + 0x128);
    if (n > 0) {
        VirtualStackAllocator *v = arena;
        char *data = (char *)v->cursor;
        v->cursor += n;
        memcpy(data, *(void **)((char *)this + 0x124), n);
        v = arena;
        int p = ((int)v->cursor + 3) & ~3;
        v->cursor = (u8 *)(p + 0x10);
        ShaderParserBlobNode *node;
        if (p != 0) {
            node = (ShaderParserBlobNode *)p;
            node->type = 7;
            node->next = NULL;
            node->data = data;
            node->size = n;
        } else {
            node = NULL;
        }
        if (tail == NULL) {
            head = (ShaderParserNode *)node;
        } else {
            *tail = (ShaderParserNode *)node;
        }
        tail = &((ShaderParserNode *)node)->next;
        *(int *)((char *)this + 0x128) = 0;
    }
}

template unsigned int std::vector<ShaderParserInclude *>::capacity() const;

template unsigned int std::vector<ShaderParserInclude *>::size() const;

template bool std::vector<ShaderParserInclude *>::_Buy(unsigned int);
