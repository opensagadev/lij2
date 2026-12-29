// from lij1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <float.h>
struct CutLocAnim;
struct CutLocAnim;

struct CutLocEntry {
    u8 pad00[0x50];
    CutLocAnim *animation; // 0x50
    u8 pad54[0x10];
};

struct CutLocType {
    char *name; // 0x0
    u8 pad04[0x8];
};

struct CutLocSys {
    CutLocEntry *locators; // 0x0
    CutLocType *types;     // 0x4
    u8 count;              // 0x8
    u8 type_count;         // 0x9
    u8 pad0a[0x2];
};

struct CutLocScene {
    u8 pad00[0xc];
    char *strings; // 0xc
    u8 pad10[0xc];
    CutLocSys *locator_system; // 0x1c
};

struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *, unsigned int, int, unsigned int);
typedef CutLocAnim *(*FUN_0072c390_fn)(CutLocAnim *h, u32 base, i32 mode, u32 extra);

void CutLocatorFixPtrs(CutLocScene *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CutLocSys *system;
    i32 i;
    u32 old = (u32)scene->locator_system;
    if (old != 0) {
        system = (CutLocSys *)(old + string_delta);
        scene->locator_system = system;
        system->locators = system->locators ? (CutLocEntry *)((u32)system->locators + string_delta) : 0;
        if (system->locators != 0 && relocation_delta != 0) {
            for (i = 0; i < system->count; ++i) {
                CutLocEntry *locator = &system->locators[i];
                if (locator->animation != 0) {
                    locator->animation = ((FUN_0072c390_fn)FUN_0072c390)(locator->animation, relocation_delta, mode, 0);
                }
            }
        }
        system->types = system->types ? (CutLocType *)((u32)system->types + string_delta) : 0;
        if (system->types != 0) {
            for (i = 0; i < system->type_count; ++i) {
                CutLocType *type = &system->types[i];
                if (type->name != 0) {
                    if (mode == 0) {
                        type->name = scene->strings + (u32)type->name - 1;
                    } else {
                        type->name = (char *)((u32)type->name + string_delta);
                    }
                }
            }
        }
    }
}
