// from lb1 batman/unk_00481b80.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>

i32 NuStrICmp(const char *a, const char *b);
char *NuStrIStr(char *str, char *sub);
i32 NuStrLen(const char *str);

struct FlowBox00482300 {
    u8 pad00[0x8];
    u8 state; // 0x8
    u8 pad09[0x13];
    char *name; // 0x1c
};

struct Flow00482300 {
    int a;                  // 0x0
    int count;              // 0x4
    FlowBox00482300 *boxes; // 0x8
};

void GizAction_ForceBoxReProcess(Flow00482300 *flow, void *box, char **params, i32 count) {
    char *name = NULL;
    for (i32 i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            name = value + NuStrLen("name") + 1;
        }
    }
    if (flow != NULL && name != NULL) {
        for (i32 j = 0; j < flow->count; ++j) {
            if (flow->boxes[j].name != NULL && NuStrICmp(flow->boxes[j].name, name) == 0) {
                flow->boxes[j].state -= 10;
            }
        }
    }
}
