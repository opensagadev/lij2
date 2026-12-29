// from lb1 gameapi/edtools/unk_007994c0.cpp

#include "baseeditor_unk.h"

struct Unk_0079bc90_Link {
    Unk_0079bc90_Link *next;     // 0x0
    Unk_0079bc90_Link *previous; // 0x4
};

struct Unk_0079bc90_List {
    Unk_0079bc90_Link *first; // 0x0
    Unk_0079bc90_Link *last;  // 0x4
    i32 count;                // 0x8
    void InsertAfter(Unk_0079bc90_Link *entry, Unk_0079bc90_Link *position);
};

// saga: CSList<T>::InsertAfter
void Unk_0079bc90_List::InsertAfter(Unk_0079bc90_Link *entry, Unk_0079bc90_Link *position) {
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
