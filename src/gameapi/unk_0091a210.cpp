// from lij1 legoapi/streaks.cpp

#include "../nu2api/nucore/common.h"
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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct STREAK_NODE {
    // size 0xe8
    struct STREAK_NODE *next;
    struct STREAK_NODE *prev; // 0x4
    u8 pad08[0xe0];
} STREAK_NODE;

typedef struct STREAK_HEADER {
    // size 0x20
    struct STREAK_HEADER *next;
    struct STREAK_HEADER *prev; // 0x4
    STREAK_NODE *nodes;         // 0x8
    u8 pad0c[0x14];
} STREAK_HEADER;

extern "C" STREAK_NODE *g_unk01061978;
extern struct Unk5d83f0A *g_unk01061970;
extern "C" STREAK_HEADER *g_unk0106196c;

void StreakHeaderFree(STREAK_HEADER *header) {
    if (header->prev != NULL) {
        header->prev->next = header->next;
    } else {
        g_unk0106196c = header->next;
    }
    if (header->next != NULL) {
        header->next->prev = header->prev;
    }
    header->next = (*(STREAK_HEADER **)&g_unk01061970);
    (*(STREAK_HEADER **)&g_unk01061970) = header;
}

STREAK_NODE *StreakNodeAlloc(STREAK_HEADER *header) {
    STREAK_NODE *node = g_unk01061978;
    if (node != NULL) {
        STREAK_NODE *first;
        g_unk01061978 = node->next;
        first = header->nodes;
        node->next = first;
        if (first != NULL) {
            first->prev = node;
        }
        node->prev = NULL;
        header->nodes = node;
    }
    return node;
}

void StreakNodeFree(STREAK_NODE *node, STREAK_HEADER *header) {
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        header->nodes = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    node->next = g_unk01061978;
    g_unk01061978 = node;
}
