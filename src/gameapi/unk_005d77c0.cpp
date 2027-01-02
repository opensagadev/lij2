// from lb1 gameapi/unk_005d77c0.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"

struct Unk5d83f0A {
    Unk5d83f0A *next;
    Unk5d83f0A *prev;
    char pad8[4];
    i16 idx;
    char padE[6];
    int f14;
    char pad18[8];
};

struct Unk5d83f0B {
    Unk5d83f0B *next;
    Unk5d83f0B *prev;
    char pad8[0xe0];
};

struct Unk5d7ee0Child {
    Unk5d7ee0Child *next;
    Unk5d7ee0Child *prev;
    NUVEC position;
    NUVEC previous_position;
    NUVEC start_tangent;
    NUVEC end_tangent;
    NUVEC positions[7];
    NUVEC tangents[7];
    i32 segment_count;
    f32 time;
};

struct Unk5d7ee0Node {
    Unk5d7ee0Node *next;
    Unk5d7ee0Node *prev;
    Unk5d7ee0Child *child;
    char padC[2];
    u8 flags;
    int f10;
    Unk5d7ee0Node **f14;
    u32 colour;
    void *owner;
};

static Unk5d83f0B *g_unk01061980 = 0;

static int g_unk01061974 = 0;

static Unk5d83f0B *g_unk01061978 = 0;

Unk5d83f0A *g_unk01061970 = 0;

static Unk5d7ee0Node *g_unk0106196c = 0;

Unk5d83f0A *g_unk0106197c = 0;

struct Unk5d7ee0Node;

// from saga-pc legoapi/streaks.cpp StreakNodeFree
static void StreakNodeFree(Unk5d7ee0Child *node, Unk5d7ee0Node *header) {
    if (node->prev != 0) {
        node->prev->next = node->next;
    } else {
        header->child = node->next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    node->next = (Unk5d7ee0Child *)g_unk01061978;
    g_unk01061978 = (Unk5d83f0B *)node;
}

// from saga-pc legoapi/streaks.cpp StreakNodeAlloc
static Unk5d7ee0Child *StreakNodeAlloc(Unk5d7ee0Node *header) {
    Unk5d7ee0Child *node = (Unk5d7ee0Child *)g_unk01061978;
    if (node != 0) {
        Unk5d7ee0Child *first;
        g_unk01061978 = (Unk5d83f0B *)node->next;
        first = header->child;
        node->next = first;
        if (first != 0) {
            first->prev = node;
        }
        node->prev = 0;
        header->child = node;
    }
    return node;
}

// from saga-pc legoapi/streaks.cpp StreakHeaderFree
static void StreakHeaderFree(Unk5d7ee0Node *header) {
    if (header->prev != 0) {
        header->prev->next = header->next;
    } else {
        g_unk0106196c = header->next;
    }
    if (header->next != 0) {
        header->next->prev = header->prev;
    }
    header->next = (Unk5d7ee0Node *)g_unk01061970;
    g_unk01061970 = (Unk5d83f0A *)header;
}

// from saga-pc legoapi/streaks.cpp StreakHeaderAlloc
Unk5d7ee0Node *StreakHeaderAlloc(void) {
    Unk5d7ee0Node *header = (Unk5d7ee0Node *)g_unk01061970;
    if (header != 0) {
        g_unk01061970 = (Unk5d83f0A *)header->next;
        Unk5d7ee0Node *used = g_unk0106196c;
        header->next = used;
        if (used != 0) {
            used->prev = header;
        }
        header->prev = 0;
        g_unk0106196c = header;
        header->child = 0;
    }
    if (header->f14 != 0) {
        *header->f14 = 0;
        header->f14 = 0;
    }
    return header;
}

// from saga-pc legoapi/streaks.cpp
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
typedef void (*NuVecAdd_fn_91a300)(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);
typedef void (*NuVecScale_fn_91a300)(NUVEC *dst, NUVEC *src, f32 scale);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void StreakBezierPointPrivate(NUVEC *result, NUVEC *start, NUVEC *end, NUVEC *start_tangent, NUVEC *end_tangent,
                                         i32 negate_start, i32 negate_end, f32 amount) {
    NUVEC negative_start;
    NUVEC negative_end;
    NUVEC control_a;
    NUVEC control_b;
    if (negate_start != 0) {
        ((NuVecScale_fn_91a300)NuVecScale)(&negative_start, start_tangent, -1.0f);
        start_tangent = &negative_start;
    }
    if (negate_end != 0) {
        ((NuVecScale_fn_91a300)NuVecScale)(&negative_end, end_tangent, -1.0f);
        end_tangent = &negative_end;
    }
    ((NuVecAdd_fn)((NuVecAdd_fn_91a300)NuVecAdd))(&control_a, start, start_tangent);
    ((NuVecAdd_fn)((NuVecAdd_fn_91a300)NuVecAdd))(&control_b, end, end_tangent);
    f32 inverse = 1.0f - amount;
    f32 start_weight = inverse * inverse * inverse;
    f32 end_weight = amount * amount * amount;
    f64 three_amount = static_cast<f64>(amount) * 3.0;
    f32 control_a_weight = static_cast<f32>(inverse * three_amount * inverse);
    f32 control_b_weight = static_cast<f32>(amount * three_amount * inverse);
    result->x = start->x * start_weight + control_a.x * control_a_weight + control_b.x * control_b_weight + end->x * end_weight;
    result->y = start->y * start_weight + control_a.y * control_a_weight + control_b.y * control_b_weight + end->y * end_weight;
    result->z = start->z * start_weight + control_a.z * control_a_weight + control_b.z * control_b_weight + end->z * end_weight;
}

void FUN_0091a910(f32 dt) {
    if (dt != 0.0f) {
        Unk5d7ee0Node *n = g_unk0106196c;
        if (n != 0) {
            Unk5d7ee0Node *free_list = (Unk5d7ee0Node *)g_unk01061970;
            do {
                Unk5d7ee0Node *next = n->next;
                if (n->f10 == 0) {
                    Unk5d7ee0Node **p = n->f14;
                    if (p != 0 && *p == n) {
                        *p = 0;
                        n->f14 = 0;
                    }
                }
                Unk5d7ee0Child *c = n->child;
                n->f10 = 0;
                while (c != 0) {
                    f32 t = c->time - dt;
                    c->time = t;
                    if (t <= 0.0f && c->next == 0) {
                        if (c->prev != 0) {
                            c->prev->next = c->next;
                        } else {
                            n->child = c->next;
                        }
                        if (c->next != 0) {
                            c->next->prev = c->prev;
                        }
                        c->next = (Unk5d7ee0Child *)g_unk01061978;
                        g_unk01061978 = (Unk5d83f0B *)c;
                        break;
                    }
                    c = c->next;
                }
                if (n->child == 0) {
                    if (n->prev != 0) {
                        n->prev->next = n->next;
                    } else {
                        g_unk0106196c = n->next;
                    }
                    if (n->next != 0) {
                        n->next->prev = n->prev;
                    }
                    Unk5d7ee0Node **p = n->f14;
                    n->next = free_list;
                    free_list = n;
                    if (p != 0) {
                        *p = 0;
                        n->f14 = 0;
                    }
                }
                n = next;
            } while (n != 0);
            g_unk01061970 = (Unk5d83f0A *)free_list;
        }
    }
}

// from lij1 legoapi/streaks.cpp
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
typedef struct gameobject_s GAMEOBJECT;
#define MAX(a, b) ((a) > (b) ? (a) : (b))
struct numtx_s;

typedef struct numtx_s {
    u8 pad00[0x40];
} NUMTX;

struct numtl_s;

typedef struct numtl_s {
    // size 0x2c4

    union { // size 0x2
        u16 flags;

        struct {                // size 0x2
            i16 in_use : 1;     // 0x000:0 pool slot taken
            i16 flag_02 : 1;    // 0x000:1
            i16 flag_04 : 1;    // 0x000:2
            i16 flag_08 : 1;    // 0x000:3
            i16 sort_layer : 8; // 0x000:4 major display sort key
        };
    }; // 0x000

    u8 pad02[0x2e];
    struct numtl_s *next; // 0x30
    u8 pad34[0x290];
} NUMTL;

typedef struct STREAK_NODE {
    // size 0xe8
    struct STREAK_NODE *next;
    struct STREAK_NODE *prev; // 0x4
    NUVEC position;           // 0x8
    NUVEC previous_position;  // 0x14
    NUVEC start_tangent;      // 0x20
    NUVEC end_tangent;        // 0x2c
    NUVEC positions[7];       // 0x38
    NUVEC tangents[7];        // 0x8c
    i32 segment_count;        // 0xe0
    f32 remaining_time;       // 0xe4
} STREAK_NODE;

typedef struct STREAK_HEADER {
    // size 0x20
    struct STREAK_HEADER *next;
    struct STREAK_HEADER *prev; // 0x4
    STREAK_NODE *nodes;         // 0x8
    u16 index;                  // 0xc
    u8 flags;                   // 0xe
    u8 pad0f;
    i32 has_new_node;  // 0x10
    void **owner_slot; // 0x14
    u32 colour;        // 0x18
    GAMEOBJECT *owner; // 0x1c
} STREAK_HEADER;

extern "C" NUMTL *streakmtl;
extern "C" NUMTL *streakmtl_ref;
extern "C" void DrawStreaks(void);

typedef struct nurnd_vertex3d_s {
    // size 0x24
    NUVEC position;
    u8 pad0c[0xc];
    u32 colour; // 0x18
    u8 pad1c[0x8];
    f32 u; // 0x24
    f32 v; // 0x28
} NURND_VERTEX3D;

int NuRndrTriStrip3dClip(void *, int, void *, void *);
typedef i32 (*NuRndrTriStrip3dClip_fn)(NURND_VERTEX3D *, i32, struct numtx_s *, struct numtl_s *);
extern STREAK_HEADER *streakhdrs_used;
extern "C" f32 StreakAlphaScale;
extern "C" f32 StreakAlphaScale;

extern "C" void DrawStreaks(void) {
    NURND_VERTEX3D vertices[256];
    for (STREAK_HEADER *header = streakhdrs_used; header != NULL; header = header->next) {
        i32 vertex_count = 0;
        u32 colour;
        for (STREAK_NODE *node = header->nodes; node != NULL; node = node->next) {
            colour = header->colour;
            ((u8 *)&colour)[3] = (u8)(((f64)(i32)(colour >> 24) * MAX(0.0f, node->remaining_time) * StreakAlphaScale) > 255.0
                                          ? 255.0
                                          : ((f64)(i32)(colour >> 24) * MAX(0.0f, node->remaining_time) * StreakAlphaScale));
            vertices[vertex_count].position = node->position;
            vertices[vertex_count].u = 0.01f;
            vertices[vertex_count].colour = colour;
            vertices[vertex_count + 1].position = node->previous_position;
            vertices[vertex_count + 1].u = 0.99f;
            vertices[vertex_count + 1].colour = colour;
            vertex_count += 2;
            if (node->next != NULL) {
                for (i32 index = 1; index < node->next->segment_count; ++index) {
                    colour = header->colour;
                    ((u8 *)&colour)[3] = (u8)(((f64)(i32)(colour >> 24) * MAX(0.0f, node->remaining_time) * StreakAlphaScale) > 255.0
                                                  ? 255.0
                                                  : ((f64)(i32)(colour >> 24) * MAX(0.0f, node->remaining_time) * StreakAlphaScale));
                    vertices[vertex_count].position = node->next->positions[index - 1];
                    vertices[vertex_count].u = 0.01f;
                    vertices[vertex_count].colour = colour;
                    ++vertex_count;
                    colour = header->colour;
                    ((u8 *)&colour)[3] = (u8)(((f64)(i32)(colour >> 24) * MAX(0.0f, node->remaining_time) * StreakAlphaScale) > 255.0
                                                  ? 255.0
                                                  : ((f64)(i32)(colour >> 24) * MAX(0.0f, node->remaining_time) * StreakAlphaScale));
                    vertices[vertex_count].position = node->next->tangents[index - 1];
                    vertices[vertex_count].u = 1.01f;
                    vertices[vertex_count].colour = colour;
                    ++vertex_count;
                }
            }
        }
        for (i32 index = 0; index < vertex_count; index += 2) {
            f32 v = (f32)((f64)index / (f32)vertex_count * (f64)0.99f);
            vertices[index].v = v;
            vertices[index + 1].v = v;
        }
        ((NuRndrTriStrip3dClip_fn)NuRndrTriStrip3dClip)(vertices, vertex_count, NULL, header->flags != 0 ? streakmtl_ref : streakmtl);
    }
}

void FUN_0091ae70(void) {
    Unk5d83f0B *b;
    Unk5d83f0A *a = g_unk0106197c;
    int i;
    for (i = 0; i < 32; i++) {
        a[i].next = &a[i + 1];
        a[i].idx = i;
        a[i].f14 = 0;
        a[i].prev = &a[i - 1];
    }
    a[i - 1].next = 0;
    a->prev = 0;
    g_unk01061970 = a;
    b = g_unk01061980;
    g_unk0106196c = 0;
    for (i = 0; i < 128; i++) {
        b[i].next = &b[i + 1];
        b[i].prev = &b[i - 1];
    }
    b[i - 1].next = 0;
    b->prev = 0;
    g_unk01061974 = 0;
    g_unk01061978 = b;
}

// from saga-pc legoapi/streaks.cpp
