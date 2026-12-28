// from lb1 gameapi/area_unk.cpp

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <stdio.h>
#include "../batman/leveldata_unk.h"
#include "timer_unk.h"
#include <string.h>
extern APICHARACTERMODELLIST_s Area_PlayerModelList[9];
extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
extern i16 *g_AreaIdList_aca5a8;
extern i32 g_AreaIdCount_aca5ac;

AREADATA *Area_FindByName(char *name, i32 *indexDest) {
    if (name != 0) {
        for (i32 i = 0; i < AREACOUNT; i++) {
            if (NuStrICmp(ADataList[i].file, name) == 0) {
                if (indexDest != 0) {
                    *indexDest = i;
                }
                return &ADataList[i];
            }
        }
    }

    if (indexDest != 0) {
        *indexDest = -1;
    }

    return 0;
}

struct AreaExtraModel {
    i16 *model_list; // 0x0
    i32 type;        // 0x4
    i16 *extra_id;   // 0x8
};

struct AreaGCDataView {
    char pad0[0x22b];
    i8 movement_type; // 0x22b
    char pad22c[0x240 - 0x22c];
};

extern i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;

static void AddToModelList(APICHARACTERMODELLIST_s *list, i32 *count, i32 max, i32 id, i32 type, AreaExtraModel *extra, u8 flag) {
    i32 index;
    i32 sel;
    i16 *m;
    i16 *e;
    i16 v;

    if (InModelList(list, id, &index) != 0) {
        if (type == 2) {
            list[index].load = 2;
        }
    } else if (*count < max) {
        list[*count].model_id = (i16)id;
        list[*count].load = (u8)type;
        list[*count].flags = flag;
        *count = *count + 1;
        list[*count].model_id = -1;
    }
    if (extra != 0 && list != Area_PlayerModelList && type != 0) {
        sel = -1;
        for (; (m = extra->model_list) != 0 || extra->type != -1; extra++) {
            if ((e = extra->extra_id) != 0 && (v = *e) != -1) {
                if (m != 0) {
                    if (*m != -1 && id == *m) {
                        sel = v;
                    }
                } else if (((AreaGCDataView *)GCDataList)[id].movement_type == extra->type) {
                    sel = v;
                }
                if (sel != -1 && *count < max) {
                    if (InModelList(list, sel, 0) == 0) {
                        list[*count].model_id = (i16)sel;
                        list[*count].load = (u8)type;
                        list[*count].flags = 2;
                        *count = *count + 1;
                        list[*count].model_id = -1;
                    }
                }
            }
        }
    }
}

i32 Area_FindIdInList(i32 id) {
    if (g_AreaIdList_aca5a8 == NULL) {
        return -1;
    }
    for (i32 i = 0; i < g_AreaIdCount_aca5ac; i++) {
        if (g_AreaIdList_aca5a8[i] == id) {
            return i;
        }
    }
    return -1;
}
