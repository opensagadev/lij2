// from lb1 gameapi/playeritems_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct WORLDINFO_s;
struct GameObject_s;
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

char *FUN_00926a20(variptr_u *buf, variptr_u *buf_end, i32 count) {
    if (buf == 0 || buf_end == 0 || count == 0) {
        return 0;
    }
    char *p = (char *)GameBufferAlloc(buf, buf_end, 8);
    if (p != 0) {
        void *a = GameBufferAlloc(buf, buf_end, count * 4);
        *(void **)p = a;
        if (a != 0) {
            p[4] = (char)count;
            return p;
        }
    }
    return 0;
}

struct GameObject_s;
