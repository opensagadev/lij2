// from lb1 nu2api/nu3d/unk_0069e110.cpp

#include "../../gameapi/emptystring_unk.h"
#include "../numath/nuinline_unk.h"
#include "shader_alloc_unk.h"
#include <string>
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo(void);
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

extern "C" void __cdecl _invalid_parameter_noinfo(void);
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Eos(size_type);

template std::_Vector_const_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::_Vector_const_iterator(
    ShaderParserInclude **, const std::_Container_base *);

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

template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Tidy(bool, unsigned int);

template std::_Vector_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::_Vector_iterator(
    ShaderParserInclude **, const std::_Container_base *);

template char *std::_Traits_helper::copy_s<std::char_traits<char>>(char *, size_t, const char *, size_t, std::_Secure_char_traits_tag);

template char *std::_Traits_helper::move_s<std::char_traits<char>>(char *, size_t, const char *, size_t, std::_Secure_char_traits_tag);

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *, unsigned int);

typedef std::vector<ShaderParserInclude *>::iterator ShaderIncludeIt;

template ShaderIncludeIt std::_Vector_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::operator+(int) const;

struct Unk_0069f260Elem;
template Unk_0069f260Elem **stdext::unchecked_copy<Unk_0069f260Elem **, Unk_0069f260Elem **>(Unk_0069f260Elem **, Unk_0069f260Elem **,
                                                                                             Unk_0069f260Elem **);

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *, unsigned int);

struct ShaderVecIter {
    void *container;
    void *ptr;
};

struct ShaderVecErase {
    char pad0[8];
    int *end;
    ShaderVecIter erase(ShaderVecIter first, ShaderVecIter last);
};

ShaderVecIter ShaderVecErase::erase(ShaderVecIter first, ShaderVecIter last) {
    if (first.container == 0 || first.container != last.container) {
        _invalid_parameter_noinfo();
    }
    int *f = (int *)first.ptr;
    int *l = (int *)last.ptr;
    if (f != l) {
        int count = end - l;
        int *e = f + count;
        if (count > 0) {
            memmove_s(f, count * 4, l, count * 4);
        }
        end = e;
    }
    ShaderVecIter it;
    it.container = first.container;
    it.ptr = f;
    return it;
}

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

extern "C" void __cdecl _invalid_parameter_noinfo(void);
template unsigned int std::vector<ShaderParserInclude *>::capacity() const;

template unsigned int std::vector<ShaderParserInclude *>::size() const;

template bool std::vector<ShaderParserInclude *>::_Buy(unsigned int);
