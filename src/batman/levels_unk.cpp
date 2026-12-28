// from lb1 batman/levels_unk.cpp

struct AIPATH_s;
#include "../gameapi/anim_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/menuinfo_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
struct nuvec_s;
extern f32 FRAMETIME;
extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
// The original pushes a sixth argument (0xff) that the definition never reads.
typedef void (*Unk00449a10Fn)(AISYS_s *, nuvec_s *, void *, nuvec_s *, AIPATH_s *, i32);

extern f32 FRAMETIME;
typedef void (*LEVELFIXUPFN)(void);

typedef struct LEVELOBJECT {
    u8 kind;
    u8 pad_01;
    u16 reflection;
    char *name;
} LEVELOBJECT;

extern i32 LEVELOBJECTCOUNT;
static i32 LEVELOBJECTMAX;

extern char *ExtraLevelObject_NameTable;
extern i32 ExtraLevelObject_NameTableIndex;
extern i32 ExtraLevelObject_NameTableSize;
extern LEVELOBJECT *ObjTabList;
extern i32 EXTRALEVELOBJECTCOUNT;

struct LEVELSPLINE {
    struct nugscn_s **scene;
    const char *name;
    u16 min_points;
    u16 max_points;
    i16 level;
    i16 area;
};

LEVELSPLINE *LevSplList;

extern i32 LEVELSPLINECOUNT;
extern i32 levspl_i_start;
extern i32 levspl_i_startcam;
extern i32 LEVOBJREF_FIRSTOBJ;
extern i32 LEVOBJREF_LASTOBJ;
extern i32 LEVOBJREF_FIRSTREFOBJ;

void LevelSplines_InitForGame(LEVELSPLINE *splines) {
    LevSplList = splines;
    LEVELSPLINECOUNT = 0;

    if (splines == 0) {
        return;
    }

    for (LEVELSPLINE *spline = splines; spline->name != 0; ++spline) {
        if (levspl_i_start == -1 && NuStrICmp(spline->name, "start") == 0) {
            levspl_i_start = LEVELSPLINECOUNT;
        } else if (levspl_i_startcam == -1 && NuStrICmp(spline->name, "start_cam") == 0) {
            levspl_i_startcam = LEVELSPLINECOUNT;
        }
        ++LEVELSPLINECOUNT;
    }
}

i32 LevelObject_AddExtra(char *name, i32 kind) {
    if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX) {
        return 0;
    }
    if (ExtraLevelObject_NameTable == 0) {
        return 0;
    }
    i32 nameLen = NuStrLen(name);
    i32 index = ExtraLevelObject_NameTableIndex;
    if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize) {
        return 0;
    }
    ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
    char *nameDest = ExtraLevelObject_NameTable + index;
    ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
    LEVELOBJECTCOUNT++;
    EXTRALEVELOBJECTCOUNT++;
    NuStrCpy(nameDest, name);
    ExtraLevelObject_NameTableIndex += nameLen + 1;
    return 1;
}

i32 LevelObject_FindIndexFromName(char *name) {
    if (ObjTabList == 0) {
        return -1;
    }
    for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
        if (NuStrICmp(ObjTabList[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// from saga-pc legoapi/levels.cpp
char *LevelObject_FindNameFromIndex(i32 index) {
    char *name = "";
    if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
        return name;
    }
    name = ObjTabList[index].name;
    return name;
}

// from saga-pc legoapi/levels.cpp
i32 LevelObject_GetReflection(i32 index) {
    if (index != -1 && index >= LEVOBJREF_FIRSTOBJ && index <= LEVOBJREF_LASTOBJ) {
        return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
    }
    return index;
}

// from saga-pc legoapi/levels.cpp
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
    i32 end;
    i32 i;
    if (ObjTabList == NULL) {
        return -1;
    }
    if (LEVOBJREF_FIRSTOBJ == -1) {
        return -1;
    }
    end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
    for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
        if (NuStrICmp(ObjTabList[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void CompleteLevel(WORLDINFO_s *world);

extern WORLDINFO_s *WORLD;
struct Unk5dfbd0;
Unk5dfbd0 *FUN_005dfbd0(i32 id);

extern i32 g_unk0105b528[4];
extern f32 LevTime[16];
extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
typedef void (*LoadLevelFn0060f2c0)(LEVELDATA *, i32, i32, i32);

static i32 FUN_0080e9c0(i32 id, f32 t, i32 idx) {
    switch (((u8 *)g_unk0105b528)[idx]) {
        case 1: {
            f32 ft = FRAMETIME;
            LevTime[0] = LevTime[0] + ft;
            if (LevTime[0] >= t) {
                goto done;
            }
            return 0;
        }
        case 0:
            if (FUN_005dfbd0(id) != 0) {
                if (t <= 0.0f) {
                done:
                    ((u8 *)g_unk0105b528)[idx] = 2;
                    return 1;
                }
                ((u8 *)g_unk0105b528)[idx] = 1;
            }
            break;
    }
    return 0;
}

void FUN_0080ea30(i32 id, i32 idx, f32 t) {
    if (FUN_0080e9c0(id, t, idx)) {
        CompleteLevel(WORLD);
    }
}

struct WORLDINFO_s;
i32 levspl_i_start = -1;

i32 levspl_i_startcam = -1;

i32 LEVOBJREF_FIRSTOBJ = -1;

i32 LEVOBJREF_LASTOBJ = -1;

i32 LEVOBJREF_FIRSTREFOBJ = -1;
