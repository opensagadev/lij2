// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
extern i32 edpp_instances_used;

typedef struct edpp_particle_s {
    u8 pad00[0x10];
    i32 instance_id; // 0x10
    u8 pad14[0x48];
} EDPP_PARTICLE;

extern EDPP_PARTICLE edpp_ptls[512];
void DebFreeInstantly(i32 *handle);
#define EDPP_SHELVED 99999

void edppPtlShelve(i32 index) {
    if (edpp_ptls[index].instance_id != -1 && edpp_ptls[index].instance_id != EDPP_SHELVED) {
        DebFreeInstantly(&edpp_ptls[index].instance_id);
        edpp_ptls[index].instance_id = EDPP_SHELVED;
    }
}

void edppPtlDestroy(i32 index) {
    if (edpp_ptls[index].instance_id != -1) {
        if (edpp_ptls[index].instance_id != EDPP_SHELVED) {
            DebFreeInstantly(&edpp_ptls[index].instance_id);
        }
        --edpp_instances_used;
        edpp_ptls[index].instance_id = -1;
    }
}
