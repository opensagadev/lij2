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
    short idx;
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
static Unk5d7ee0Node *StreakHeaderAlloc(void) {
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
static void StreakBezierPointPrivate(NUVEC *result, NUVEC *start, NUVEC *end, NUVEC *start_tangent, NUVEC *end_tangent, i32 negate_start,
                                     i32 negate_end, f32 amount) {
    NUVEC negative_start;
    NUVEC negative_end;
    NUVEC control_a;
    NUVEC control_b;
    if (negate_start != 0) {
        NuVecScale(&negative_start, start_tangent, -1.0f);
        start_tangent = &negative_start;
    }
    if (negate_end != 0) {
        NuVecScale(&negative_end, end_tangent, -1.0f);
        end_tangent = &negative_end;
    }
    NuVecAdd(&control_a, start, start_tangent);
    NuVecAdd(&control_b, end, end_tangent);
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
