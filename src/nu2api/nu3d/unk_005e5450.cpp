// from lb1 nu2api/nu3d/nu3dall_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include <stdarg.h>
#include <float.h>

struct UnkAnimSceneList {
    u8 pad00[0x510];
    i32 sort_count;                      // 0x510
    struct NUDISPLAYSORTNODE *sort_list; // 0x514
};

extern int volatile g_unk029f4004;
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct NUDISPLAYSORTNODE {
    u8 pad00[0xc];
} NUDISPLAYSORTNODE;

typedef struct nusortpri_s {
    i32 sort_pri; // 0x0
    u8 pad04[0x4];
    struct nusortpri_s *sys_next; // 0x8
    u8 pad0c[0x18];
} NUSORTPRI;

struct UnkAnimSceneList;

struct DisplayListManagerView {
    u8 pad00[0x510];
    i32 sort_count;       // 0x510
    NUSORTPRI *sort_list; // 0x514
};

void __fastcall DisplayInsertSortPC(NUSORTPRI *sort) {
    NUSORTPRI *previous = NULL;
    DisplayListManagerView *manager = (DisplayListManagerView *)(i32 *)&(*(UnkAnimSceneList *)&g_unk029f4004);
    NUSORTPRI *current = manager->sort_list;
    if (manager->sort_list == NULL) {
        manager->sort_list = sort;
        sort->sys_next = NULL;
    } else {
        while (current != NULL && current->sort_pri < sort->sort_pri) {
            previous = current;
            current = current->sys_next;
        }
        if (previous == NULL) {
            sort->sys_next = manager->sort_list;
            manager->sort_list = sort;
        } else {
            sort->sys_next = current;
            previous->sys_next = sort;
        }
    }
    ++manager->sort_count;
}
