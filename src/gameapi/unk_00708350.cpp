// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"

int NuHGobjRndrMtxDwa(struct NUHGOBJ_EVAL *, struct numtx_s *, int, i16 *, struct numtx_s *, struct DWA_WEIGHT_BLOCK **, int, int, int);
typedef void *(*NuHGobjRndrMtxDwa_fn)(i32 level_num, void *buf, void *buf_end, i32 options, char *path, void *gscn, i32 scene_id,
                                      u32 max_group_indices, u32 max_groups, u32 max_platforms);

void *terraininit(i32 level_num, void *buffer, void *buffer_end, i32 options, char *path, void *scene, i32 group) {
    return ((NuHGobjRndrMtxDwa_fn)NuHGobjRndrMtxDwa)(level_num, buffer, buffer_end, options, path, scene, group, 0x0, 0x0, 0x0);
}
