// from lij1 gameapi/edtools/unk_0076ee00.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>

struct Unk_00771520_Link {
    u8 pad00[0x4];
    Unk_00771520_Link *next;     // 0x4
    Unk_00771520_Link *previous; // 0x8
};

struct Unk_00771520_List {
    Unk_00771520_Link *first; // 0x0
    Unk_00771520_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_00771520_Link *entry, Unk_00771520_Link *position);
};

void Unk_00771520_List::InsertAfter(Unk_00771520_Link *entry, Unk_00771520_Link *position) {
    if (position != NULL) {
        entry->previous = position;
        entry->next = position->next;
        if (position->next != NULL) {
            position->next->previous = entry;
        } else {
            last = entry;
        }
        position->next = entry;
        count++;
    } else {
        entry->next = NULL;
        entry->previous = last;
        if (last != NULL) {
            last->next = entry;
        }
        last = entry;
        if (first == NULL) {
            first = entry;
        }
        count++;
    }
}
