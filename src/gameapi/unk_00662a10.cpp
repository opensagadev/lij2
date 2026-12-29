// from lb1 gameapi/unk_00662a10.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "gameanim_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZSPECIALPROGRESS_s {
    u32 active[8];   // 0x00
    u32 reversed[8]; // 0x20
} GIZSPECIALPROGRESS;

void GizSpecial_ClearProgress(void *world, void *progress_ptr) {
    GIZSPECIALPROGRESS *progress = (GIZSPECIALPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->reversed, 0, sizeof(progress->reversed));
    }
}

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void *GizSpecial_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZSPECIALPROGRESS));
}
