// from lij1 nu2api/nucore/nulist_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>
#include <stddef.h>

typedef struct nulistlnk_s {
    struct nulistlnk_s *next; // 0x0
    struct nulistlnk_s *prev; // 0x4
} NULISTLNK;

typedef struct nulisthdr_s {
    NULISTLNK *head; // 0x0
    NULISTLNK *tail; // 0x4
} NULISTHDR;

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node) {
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
}
