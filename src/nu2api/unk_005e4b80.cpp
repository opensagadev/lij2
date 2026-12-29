// from lij1 nu2api/nuportal_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <xmmintrin.h>

struct Unk006f1b10Node {
    u8 pad00[0x1f4];
    Unk006f1b10Node *next; // 0x1f4
    u8 pad1f8[0x8];
    f32 value; // 0x200
};

Unk006f1b10Node *FUN_005e4b80(Unk006f1b10Node *node, i32 index, i32 *at_end) {
    i32 end = 1;
    if (node != NULL) {
        end = 0;
        for (i32 i = 0; i < index; i++) {
            if (node->next == NULL) {
                end = 1;
                break;
            }
            node = node->next;
        }
    }
    if (at_end != NULL) {
        *at_end = end;
    }
    return node;
}

i32 FUN_005e4bd0(Unk006f1b10Node *node) {
    if (node == NULL) {
        return 0;
    }
    i32 count = 1;
    for (node = node->next; node != NULL; node = node->next) {
        count++;
    }
    return count;
}

i32 FUN_005e4c00(Unk006f1b10Node *node, i32 index, f32 value) {
    while (node != NULL) {
        if (--index == 0) {
            node->value = value;
            return 1;
        }
        node = node->next;
    }
    return 0;
}
