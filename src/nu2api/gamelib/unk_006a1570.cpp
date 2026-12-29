// from lij1 nu2api/gamelib/listman_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct nulst_s;

struct nulstnode_s {
    nulst_s *owner;    // 0x0
    nulstnode_s *next; // 0x4
    u8 pad08[0x4];
    unsigned short id; // 0xc
    u8 pad0e[0x2];
};

#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\gamelib\\listman_gen.cpp"

struct nulst_s {
    nulstnode_s *free;                 // 0x0
    nulstnode_s *free_tail;            // 0x4
    nulstnode_s *head;                 // 0x8
    nulstnode_s *tail;                 // 0xc
    unsigned short element_count;      // 0x10
    unsigned short element_size;       // 0x12
    unsigned short element_size_total; // 0x14
    short used_count;                  // 0x16
    int safe_thread;                   // 0x18
    u8 pad1c[0x4];
};

extern "C" void *NuAllocUntracked(int size, const char *file, int line);
extern int nu_current_thread_id;

nulst_s *NuLstCreate(int element_count, int element_size) {
    nulst_s *list;
    int element_size_total;
    int i;
    char *next;
    nulstnode_s *curr;

    element_size_total = element_size + sizeof(nulstnode_s);
    list = (nulst_s *)NuAllocUntracked(element_count * element_size_total + sizeof(nulst_s), ORIGINAL_FILE, 0x74);

    if (list != 0) {
        list->free = (nulstnode_s *)(list + 1);
        list->head = 0;
        list->tail = 0;

        list->element_count = element_count;
        list->element_size = element_size;
        list->element_size_total = element_size_total;
        list->used_count = 0;

        curr = list->free;
        next = (char *)curr + element_size_total;
        for (i = 1; i < element_count; i++) {
            curr->next = (nulstnode_s *)next;
            curr->id = i - 1;
            curr->owner = list;
            curr = (nulstnode_s *)next;
            next = next + element_size_total;
        }

        curr->next = 0;
        list->free_tail = curr;
        curr->id = i - 1;
        curr->owner = list;
        list->safe_thread = nu_current_thread_id;
    }

    return list;
}
