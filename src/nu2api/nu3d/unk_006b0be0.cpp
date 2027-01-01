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

// MSVC8 std::string layout (SSO buffer of 16).
struct StdString {
    u32 proxy;

    union {
        char buf[16];
        char *ptr;
    } u;

    u32 size;
    u32 cap;

    ~StdString();
    StdString(const char *s);
    StdString(const StdString &s);

    // The inlined (pointer, length) constructor of ThrowVectorTooLong.
    StdString(const char *s, u32 n) {
        cap = 15;
        size = 0;
        u.buf[0] = 0;
        assign(s, n);
    }

    const void *self() const {
        return this;
    }

    __declspec(noinline) StdString &assign(const char *s, u32 n);
    StdString &FUN_006b0c20(const StdString &s, u32 off, u32 n);
    void FUN_0069f110(u32 n, u32 keep);

    // Inlined xstring helpers of FUN_0069f110.
    char *Myptr() {
        return cap >= 16 ? u.ptr : u.buf;
    }

    static void Assign(char &left, const char &right) {
        left = right;
    }

    void Eos(u32 n) {
        Assign(Myptr()[size = n], char());
    }

    StdString &assign(const char *s);
    char *FUN_0069dbf0();

    void Tidy(bool built, u32 newsize = 0) {
        if (built && cap >= 16) {
            operator delete(u.ptr);
        }
        cap = 15;
        Eos(newsize);
    }
};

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

struct Unk0069f030String {
    char pad0[4];

    union {
        char buf[16];
        char *ptr;
    } u;

    u32 size;
    u32 res;

    char *Myptr() {
        return res >= 16 ? u.ptr : u.buf;
    }

    Unk0069f030String &erase(u32 pos, u32 n);
};

typedef std::vector<ShaderParserInclude *>::iterator ShaderIncludeIt;

template ShaderIncludeIt std::_Vector_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::operator+(int) const;

struct Unk_0069f260Elem;
template Unk_0069f260Elem **stdext::unchecked_copy<Unk_0069f260Elem **, Unk_0069f260Elem **>(Unk_0069f260Elem **, Unk_0069f260Elem **,
                                                                                             Unk_0069f260Elem **);

struct ShaderVecIter {
    void *container;
    void *ptr;
};

struct ShaderVecErase {
    char pad0[8];
    int *end;
    ShaderVecIter erase(ShaderVecIter first, ShaderVecIter last);
};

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

struct ShaderVecClear : ShaderVecErase {
    void clear();
};

void ShaderVecClear::clear() {
    int *b = (int *)*(void **)((char *)this + 8);
    if (*(void **)((char *)this + 4) > (void *)b) {
        _invalid_parameter_noinfo();
    }
    int *f = *(int **)((char *)this + 4);
    if ((void *)f > *(void **)((char *)this + 8)) {
        _invalid_parameter_noinfo();
    }
    ShaderVecIter a;
    ShaderVecIter z;
    a.container = this;
    a.ptr = f;
    z.container = this;
    z.ptr = b;
    erase(a, z);
}

extern "C" int memcpy_s(void *, u32, const void *, u32);

StdString &StdString::FUN_006b0c20(const StdString &s, u32 off, u32 n) {
    if (s.size < off) {
        std::_String_base::_Xran();
    }
    u32 cnt = s.size - off;
    if (n < cnt) {
        cnt = n;
    }
    if (this == &s) {
        ((Unk0069f030String *)this)->erase(cnt + off, (u32)-1);
        ((Unk0069f030String *)this)->erase(0, off);
        return *this;
    }
    if (cnt > 0xfffffffe) {
        std::_String_base::_Xlen();
    }
    if (cap < cnt) {
        FUN_0069f110(cnt, size);
    } else if (cnt == 0) {
        size = cnt;
        (cap >= 16 ? u.ptr : u.buf)[0] = 0;
        return *this;
    }
    if (cnt > 0) {
        memcpy_s(cap >= 16 ? u.ptr : u.buf, cap, (s.cap >= 16 ? s.u.ptr : s.u.buf) + off, cnt);
        size = cnt;
        (cap >= 16 ? u.ptr : u.buf)[cnt] = 0;
    }
    return *this;
}

StdString &StdString::assign(const char *s) {
    return assign(s, strlen(s));
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);
template unsigned int std::vector<ShaderParserInclude *>::capacity() const;

template unsigned int std::vector<ShaderParserInclude *>::size() const;

template bool std::vector<ShaderParserInclude *>::_Buy(unsigned int);

// from lij1 nu2api/nu3d/unk_006d2240.cpp
#include <stdexcept>
#include <xutility>
#include <stdarg.h>

struct Unk006fbCat {};

static inline Unk006fbCat Unk006fbPtrCat() {
    Unk006fbCat cat;
    return cat;
}

struct Unk006d2f90Tag {
    char c;
};

void FillPairs2(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat, Unk006d2f90Tag t);

struct Unk006d2fd0Obj {
    u32 *Run(u32 *a, u32 b, u32 *c);
};

u32 *Unk006d2fd0Obj::Run(u32 *a, u32 b, u32 *c) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs2(a, b, c, this, Unk006fbPtrCat(), t);
    return a + b * 2;
}

// from lij1 nu2api/nu3d/unk_006d2240.cpp
void FillPairs(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat, Unk006d2f90Tag t);

struct Unk006d2f90Obj {
    u32 *Run(u32 *a, u32 b, u32 *c);
};

u32 *Unk006d2f90Obj::Run(u32 *a, u32 b, u32 *c) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs(a, b, c, this, Unk006fbPtrCat(), t);
    return a + b * 2;
}
