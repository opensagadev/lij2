// from lij1 nu2api/nu3d/nuspecial_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
char *NuStrIStr(char *str, char *sub);
struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
    nugscn_s *scene;                   // 0x0
    nuspecial_s *special;              // 0x4
    NUDISPLAYSPECIAL *display_special; // 0x8
};

typedef struct nuhspecial_s NUHSPECIAL;

struct nuspecial_s {
    u8 pad00[0x44];
    char *name;         // 0x44
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct NUDISPLAYSPECIAL {
    u8 pad00[0xb4];
    char *name;         // 0xb4
    unsigned int flags; // 0xb8
    u8 padbc[0x14];
};

struct nugscn_s {
    u8 pad00[0x24];
    int numspecial; // 0x24
    u8 pad28[0x4];
    nuspecial_s *specials; // 0x2c
    u8 pad30[0xe8];
    struct nudisplaylist_s *display_list; // 0x118
};

struct nudisplaylist_s {
    u8 pad00[0x6c];
    int nspecials;              // 0x6c
    NUDISPLAYSPECIAL *specials; // 0x70
    u8 pad74[0x4];
};

extern int special_debug;

static void FUN_006d46e0(...) {
}

void FUN_006d46e0(...);
extern i32 NuStrICmpWC(char *pattern, char *name, char *wildcards);

static int NuSpecialFindMultiWC(nuhspecial_s *dest, nugscn_s *scene, char (*wildcards)[20], char *pattern, int capacity, int flags) {
    int count = 0;
    int index = 0;
    NUDISPLAYSPECIAL *special = scene->display_list->specials;
    for (; index < scene->display_list->nspecials; index++, special++) {
        int result;
        if (wildcards != NULL) {
            result = NuStrICmpWC(pattern, special->name, *wildcards);
        } else {
            result = NuStrICmpWC(pattern, special->name, NULL);
        }
        if (result == 0) {
            if (dest != NULL) {
                dest->scene = scene;
                dest->display_special = special;
                dest->special = NULL;
                dest++;
            }
            if (wildcards != NULL) {
                wildcards++;
            }
            if (++count >= capacity) {
                return count;
            }
        }
    }
    if (flags != 0 && special_debug != 0) {
        FUN_006d46e0(pattern);
    }
    return count;
}

int NuSpecialFindWildcards(nugscn_s *scene, nuhspecial_s *dest, char (*wildcards)[20], char *pattern, int capacity, int flags) {
    int count;
    NUDISPLAYSPECIAL *display_special = NULL;
    if (scene != NULL) {
        nuspecial_s *special;
        int index;
        if (scene->display_list != NULL) {
            return NuSpecialFindMultiWC(dest, scene, wildcards, pattern, capacity, flags);
        }
        special = scene->specials;
        count = 0;
        for (index = 0; index < scene->numspecial; ++index, ++special, ++display_special) {
            int result;
            if (wildcards != NULL) {
                result = NuStrICmpWC(pattern, special->name, *wildcards);
            } else {
                result = NuStrICmpWC(pattern, special->name, NULL);
            }
            if (result == 0) {
                if (dest != NULL) {
                    dest->scene = scene;
                    dest->special = special;
                    dest->display_special = scene->display_list != NULL ? display_special : NULL;
                    ++dest;
                }
                if (wildcards != NULL) {
                    ++wildcards;
                }
                if (++count >= capacity) {
                    return count;
                }
            }
        }
        if (flags != 0 && special_debug != 0) {
            FUN_006d46e0(pattern);
        }
        return count;
    }
    FUN_006d46e0();
    return 0;
}

static int NuSpecialFindMulti(nuhspecial_s *dest, nugscn_s *scene, char *pattern, int capacity, int flags) {
    int count = 0;
    int index = 0;
    NUDISPLAYSPECIAL *special = scene->display_list->specials;
    for (; index < scene->display_list->nspecials; index++, special++) {
        if (NuStrIStr(special->name, pattern) != NULL) {
            dest->scene = scene;
            dest->display_special = special;
            dest->special = NULL;
            count++;
            dest++;
            if (count >= capacity) {
                return count;
            }
        }
    }
    if (flags != 0 && special_debug != 0) {
        FUN_006d46e0(pattern);
    }
    return count;
}

int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern, int capacity, int flags) {
    int count;
    NUDISPLAYSPECIAL *display_special = NULL;
    if (scene != NULL) {
        nuspecial_s *special;
        int index;
        if (scene->display_list != NULL) {
            return NuSpecialFindMulti(dest, scene, pattern, capacity, flags);
        }
        special = scene->specials;
        count = 0;
        for (index = 0; index < scene->numspecial; ++index, ++special, ++display_special) {
            if (NuStrIStr(special->name, pattern) != NULL) {
                dest->scene = scene;
                dest->special = special;
                dest->display_special = scene->display_list != NULL ? display_special : NULL;
                ++dest;
                if (++count >= capacity) {
                    return count;
                }
            }
        }
        if (flags != 0 && special_debug != 0) {
            FUN_006d46e0(pattern);
        }
        return count;
    }
    FUN_006d46e0();
    return 0;
}
