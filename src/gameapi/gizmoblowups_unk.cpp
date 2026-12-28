// from lb1 gameapi/gizmoblowups_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "addpart_unk.h"
#include "emptystring_unk.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gizmo_unk.h"
#include "gizmoblowup_unk.h"
#include "timer_unk.h"
#include <string.h>
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct nuvec_s;
extern f32 FRAMETIME;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

struct Obj0084e960 {
    u8 pad00[0x1e38 - 0x0];
    f32 f1534;
    u8 pad1e3c[0x1e58 - 0x1e3c];
    f32 f154c;
    u8 pad1e5c[0x1ee6 - 0x1e5c];
    u8 b15c6;
    signed char b15c7;
    u8 pad1ee8[0x1ff0 - 0x1ee8];
    nuvec_s v80;
};

void RegenerateHearts(Obj0084e960 *obj) {
    if (obj->b15c7 > 0 && obj->b15c7 < obj->b15c6 && obj->f154c <= 0.0f && obj->f1534 <= 0.0f) {
        if (ParticlesPerSecond(1.0f, FRAMETIME) > 0) {
            obj->b15c7++;
            GameAudio_PlaySfx(0x3c, &obj->v80, 0, 0);
        }
    }
}

struct GameObject_s;
GameObject_s *FindGameObject(i32 character_id, u32 required_flags, i32 a, i32 b, i32 c);

struct Unk5dfbd0 {
    char pad0[0x257];
    char c257;
    char pad1[0x140c - 0x258];
    u32 f140c;
    char pad2[0x15c7 - 0x1410];
    char c15c7;
};

Unk5dfbd0 *FUN_0084ea70(i32 id) {
    Unk5dfbd0 *obj = (Unk5dfbd0 *)FindGameObject(id, 1, 1, 1, 0);
    if (obj != 0 && (obj->f140c & 0x80000000) != 0 && (obj->c257 != 0 || obj->c15c7 == 0)) {
        return obj;
    }
    return 0;
}
