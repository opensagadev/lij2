// from lb1 batman/unk_0048a7c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct GameObject_s;

void Move_BEAST(GameObject_s *go);

i32 FUN_004f9720(char *obstacle, char *object) {
    i32 flags = *(i32 *)(obstacle + 0x11c);
    if ((flags & 1) && *(u8 *)(*(char **)(*(char **)(object + 0x1fd0) + 0x2c) + 0x332) != 5) {
        return 1;
    }
    if ((flags & 2) && *(void (**)(void *))(*(char **)(object + 0x1fd0) + 0x20) != ((void (*)(void *))Move_BEAST)) {
        return 1;
    }
    return 0;
}
