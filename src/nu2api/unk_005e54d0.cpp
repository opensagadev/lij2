// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>

typedef struct nusortpri_s {
    u8 pad00[0x8];
    struct nusortpri_s *sys_next; // 0x8
    u8 pad0c[0x18];
} NUSORTPRI;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct nudisplaylistmanager_s {
    u8 pad00[0x510];
    i32 sort_count;       // 0x510
    NUSORTPRI *sort_list; // 0x514
    u8 pad518[0xdc];
} NUDISPLAYLISTMANAGER;

extern int volatile g_unk029f4004;
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void DisplayRemoveSortPC(NUSORTPRI *sort) {
    NUSORTPRI *previous = NULL;
    NUDISPLAYLISTMANAGER *manager = &(*(NUDISPLAYLISTMANAGER *)&g_unk029f4004);
    NUSORTPRI *current = manager->sort_list;
    while (current != sort) {
        previous = current;
        current = current->sys_next;
    }
    if (previous == NULL) {
        manager->sort_list = current->sys_next;
    } else {
        previous->sys_next = current->sys_next;
    }
    --manager->sort_count;
}
