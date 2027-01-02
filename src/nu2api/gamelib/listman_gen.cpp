// from lb1 nu2api/gamelib/listman_gen.cpp
#include "../numath/nuinline_unk.h"
#include "listman.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// nu2api/gamelib/listman_gen.cpp: __FILE__ anchor at 0x0067dd00 (NuLstCreate).

// List node header is 16 bytes; user data follows it.
struct nulst_s;

struct nulst_s {
    nulstnode_s *free;      // 0x0
    nulstnode_s *free_tail; // 0x4
    nulstnode_s *head;      // 0x8
    nulstnode_s *tail;      // 0xc
    u16 element_count;      // 0x10
    u16 element_size;       // 0x12
    u16 element_size_total; // 0x14
    i16 used_count;         // 0x16
    int safe_thread;        // 0x18
    unsigned char pad1c[4];
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *p, const char *file, int line);

extern int nu_current_thread_id;

// from lij1 nu2api/nu3d/unk_0066d090.cpp
struct Obj0066bc60;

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

struct Obj0066bc60;
void FUN_0066bc60(Obj0066bc60 *o) throw();

struct NuShaderObject {
    i32 state;
    i32 refs;
    u32 key;
    u8 padc[0x5bc - 0xc];
    NuShaderObject();
    ~NuShaderObject();

    void AddRef() {
        refs++;
    }

    void ShaderUnInit() {
        FUN_0066bc60((Obj0066bc60 *)this);
    }

    i32 GetMarker();
    u32 *GetKeyAddress();
};

static i32 NuShaderObjectBaseGetMarker(const NuShaderObject *shader) {
    return shader->state;
}

static u32 *NuShaderObjectBaseGetKeyAddress(NuShaderObject *shader) {
    return &shader->key;
}

static i32 PCShaderObjectGetMarkerHLSLPc(const NuShaderObject *shader) {
    return NuShaderObjectBaseGetMarker(shader);
}

static u32 *PCShaderObjectGetKeyAddressHLSLPc(NuShaderObject *shader) {
    return NuShaderObjectBaseGetKeyAddress(shader);
}

static i32 NuShaderObjectGetMarker(const NuShaderObject *shader) {
    return PCShaderObjectGetMarkerHLSLPc(shader);
}

static u32 *NuShaderObjectGetKeyAddress(NuShaderObject *shader) {
    return PCShaderObjectGetKeyAddressHLSLPc(shader);
}

inline i32 NuShaderObject::GetMarker() {
    return NuShaderObjectGetMarker(this);
}

inline u32 *NuShaderObject::GetKeyAddress() {
    return NuShaderObjectGetKeyAddress(this);
}

inline void *operator new(size_t size, VirtualStackAllocator &a, i32 = 0) throw() {
    return a.Alloc(size);
}

struct Unklb1x00692f20Mgr {
    u8 pad00[0x4];
    NuShaderObject slots[1000]; // 0x4
    int cur;                    // 0x166664
    Obj0066bc60 *Alloc(int *out_index);
};

inline Obj0066bc60 *Unklb1x00692f20Mgr::Alloc(int *out_index) {
    i32 i;
    for (i = cur + 1; i < 1000; ++i) {
        if (slots[i].refs <= 0) {
            cur = i;
            slots[i].ShaderUnInit();
            *out_index = i;
            return (Obj0066bc60 *)&slots[i];
        }
    }
    for (i = 0; i < cur; ++i) {
        if (slots[i].refs <= 0) {
            cur = i;
            slots[i].ShaderUnInit();
            *out_index = i;
            return (Obj0066bc60 *)&slots[i];
        }
    }
    return 0;
}

extern f32 g_unk00cfa2e0;
extern f64 g_unk00cfa2e8;

static inline f32 ClampF32(f32 x) {
    return x < 0.0f ? 0.0f : (x > g_unk00cfa2e8 ? g_unk00cfa2e0 : x);
}

// from lij1 nu2api/nu3d/nuanim_gen.cpp
#include <xmmintrin.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
#include <stdio.h>
#include <string.h>
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

typedef struct numtx_s NUMTX;

void FUN_005d50c0(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

#pragma pack(push, 2)
#pragma pack(pop)

// from lij1 legogame/unk_00530950.cpp
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

// from saga-pc nu2api/PCInput.cpp
#include <WbemIdl.h>
#include <wchar.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
i32 NuPadGetPort(i32 player);
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 PcInputPlayerOnKeyboardMouse(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

i32 FUN_005d5dd0(void *f, __int64 offset, i32 whence) {
    if (f == 0) {
        return -1;
    }
    return fseek((FILE *)f, (LONG)offset, whence);
}

i32 ClampPositiveF32(f32 x) {
    f32 r = ClampF32(x);
    return *(i32 *)&r;
}

nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer, VARIPTR end, int alignment) {
    nulst_s *list = NULL;
    int i;
    unsigned int stride;
    unsigned int bytes;
    nulstnode_s *first_free;
    VARIPTR next;
    VARIPTR node;

    buffer->addr = (buffer->addr + alignment - 1) & ~(alignment - 1);
    stride = (size + sizeof(nulstnode_s) + alignment - 1) & -alignment;
    bytes = count * stride + sizeof(nulst_s);
    if (bytes < end.addr - buffer->addr) {
        list = (nulst_s *)buffer->void_ptr;
        buffer->addr += bytes;
        list->free = (nulstnode_s *)(list + 1);
        list->head = NULL;
        list->tail = NULL;
        list->element_count = count;
        list->element_size = size;
        list->element_size_total = stride;
        list->used_count = 0;
        first_free = list->free;
        node.void_ptr = first_free;
        next.char_ptr = node.char_ptr + stride;
        for (i = 1; i < count; ++i) {
            ((nulstnode_s *)node.void_ptr)->next = (nulstnode_s *)next.void_ptr;
            ((nulstnode_s *)node.void_ptr)->id = i - 1;
            ((nulstnode_s *)node.void_ptr)->owner = list;
            node.void_ptr = next.void_ptr;
            next.char_ptr = next.char_ptr + stride;
        }
        ((nulstnode_s *)node.void_ptr)->next = NULL;
        list->free_tail = (nulstnode_s *)node.void_ptr;
        ((nulstnode_s *)node.void_ptr)->id = i - 1;
        ((nulstnode_s *)node.void_ptr)->owner = list;
        list->safe_thread = nu_current_thread_id;
    }
    return list;
}

nulstnode_s *NuLstAllocHead(nulst_s *list) {
    nulstnode_s *node;

    if (list->free != NULL) {
        node = list->free;
        list->free = list->free->next;
        if (list->free == NULL) {
            list->free_tail = NULL;
        } else {
            list->free->prev = NULL;
        }
        node->next = list->head;
        if (list->head != NULL) {
            list->head->prev = node;
        } else {
            list->tail = node;
        }
        node->prev = NULL;
        list->used_count++;
        list->head = node;
        node->used = 1;
        return node + 1;
    }
    return NULL;
}

nulstnode_s *NuLstAllocTail(nulst_s *list) {
    nulstnode_s *node;

    if (list->free != NULL) {
        node = list->free;
        list->free = list->free->next;
        if (list->free == NULL) {
            list->free_tail = NULL;
        } else {
            list->free->prev = NULL;
        }
        node->prev = list->tail;
        if (list->tail != NULL) {
            list->tail->next = node;
        } else {
            list->head = node;
        }
        node->next = NULL;
        list->tail = node;
        node->used = 1;
        list->used_count++;
        return node + 1;
    }
    return NULL;
}

nulstnode_s *NuLstAllocFree(nulst_s *list) {
    nulstnode_s *node;

    if (list->free != NULL) {
        node = list->free;
        list->free = list->free->next;
        if (list->free == NULL) {
            list->free_tail = NULL;
        } else {
            list->free->prev = NULL;
        }
        node->used = 1;
        node->prev = NULL;
        list->used_count++;
        return node + 1;
    }
    return NULL;
}

void NuLstAtachHead(nulst_s *list, nulstnode_s *node) {
    node->next = list->head;
    node->prev = NULL;
    if (list->head != NULL) {
        list->head->prev = node;
    } else {
        list->tail = node;
    }
    list->head = node;
}

void NuLstAttachTail(nulst_s *list, nulstnode_s *node) {
    node->prev = list->tail;
    node->next = NULL;
    if (list->tail != NULL) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
}

nulstnode_s *NuLstAllocBefore(nulstnode_s *anchor) {
    nulst_s *list;
    nulstnode_s *node;

    --anchor;
    list = anchor->owner;
    if (list->free != NULL) {
        node = list->free;
        list->free = list->free->next;
        if (list->free == NULL) {
            list->free_tail = NULL;
        } else {
            list->free->prev = NULL;
        }
        node->next = anchor;
        node->prev = anchor->prev;
        anchor->prev = node;
        if (node->prev != NULL) {
            node->prev->next = node;
        } else {
            list->head = node;
        }
        node->used = 1;
        list->used_count++;
        return node + 1;
    }
    return NULL;
}

nulstnode_s *NuLstAllocAfter(nulstnode_s *anchor) {
    nulst_s *list;
    nulstnode_s *node;

    --anchor;
    list = anchor->owner;
    if (list->free != NULL) {
        node = list->free;
        list->free = list->free->next;
        if (list->free == NULL) {
            list->free_tail = NULL;
        } else {
            list->free->prev = NULL;
        }
        node->prev = anchor;
        node->next = anchor->next;
        if (node->next != NULL) {
            node->next->prev = node;
        } else {
            list->tail = node;
        }
        node->used = 1;
        list->used_count++;
        return node + 1;
    }
    return NULL;
}

void NuLstFree(nulstnode_s *node) {
    nulst_s *list;

    --node;
    list = node->owner;
    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        list->tail = node->prev;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        list->head = node->next;
    }
    node->prev = list->free_tail;
    node->next = NULL;
    if (list->free_tail != NULL) {
        list->free_tail->next = node;
    } else {
        list->free = list->free_tail = node;
    }
    list->free_tail = node;
    list->used_count--;
    node->used = 0;
}

nulstnode_s *NuLstGetByIdx(nulst_s *list, int index) {
    nulstnode_s *node = (nulstnode_s *)((unsigned char *)(list + 1) + (i16)list->element_size_total * index);
    return node->used ? node + 1 : NULL;
}

// Body from ref/saga/src/nu2api/nucore/nulst.cpp (NuLstGetNext).
nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node) {
    if (node) {
        node--;
        if (node->next) {
            return node->next + 1;
        }
    } else if (list->head) {
        return list->head + 1;
    }
    return 0;
}

nulstnode_s *NuLstGetPrev(nulst_s *list, nulstnode_s *node) {
    if (node) {
        node--;
        if (node->prev) {
            return node->prev + 1;
        }
    } else if (list->tail) {
        return list->tail + 1;
    }
    return 0;
}

int NuLstMoveNext(nulst_s *list, nulstnode_s *node) {
    nulstnode_s *next;

    --node;
    if (node->next != NULL) {
        if (node->prev != NULL) {
            node->prev->next = node->next;
        } else {
            list->head = node->next;
        }
        node->next->prev = node->prev;
        if (node->next->next != NULL) {
            node->next->next->prev = node;
        } else {
            list->tail = node;
        }
        node->prev = node->next;
        next = node->next;
        node->next = node->next->next;
        next->next = node;
        return 1;
    }
    return 0;
}

int NuLstMovePrev(nulst_s *list, nulstnode_s *node) {
    nulstnode_s *prev;

    --node;
    if (node->prev != NULL) {
        if (node->next != NULL) {
            node->next->prev = node->prev;
        } else {
            list->tail = node->prev;
        }
        node->prev->next = node->next;
        if (node->prev->prev != NULL) {
            node->prev->prev->next = node;
        } else {
            list->head = node;
        }
        prev = node->prev;
        node->prev = node->prev->prev;
        node->next = prev;
        prev->prev = node;
        return 1;
    }
    return 0;
}
