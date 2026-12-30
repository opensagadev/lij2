// from lb1 gameapi/unk_005fa140.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct LEVELDATA_s {
    u8 pad00[0x510];
} LEVELDATA;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern WORLDINFO_s *WORLD;

typedef struct AREADATA_s {
    u8 pad00[0x60];
    i16 levels[0xe]; // 0x60
    u8 pad7c[0x9];
    u8 level_count; // 0x85
    u8 pad86[0x7a2];
} AREADATA;

extern i32 g_unk009629c4;
extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
extern i16 *g_AreaIdList_aca5a8;
extern i32 lb1_var_aca5ac;
struct LEVELDATA_s;
struct AREADATA_s;
extern LEVELDATA *LDataList;
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *ms);
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
i32 Area_FindIdInList(i32 id);

struct AreaPosView5fc4d0 {
    u8 pad00[0x8];
    i16 s8;  // 0x8
    i16 sa;  // 0xa
    i16 sc;  // 0xc
    i16 se;  // 0xe
    i16 s10; // 0x10
    i16 s12; // 0x12
    u8 pad14[0xc8];
    i32 fdc; // 0xdc
};

struct AreaEntView5fc4d0 {
    u8 pad00[0x60];
    i16 s60[1]; // 0x60
    u8 pad62[0x23];
    u8 b85; // 0x85
    u8 pad86[0x7a2];
};

struct AreaWorldInner5fc4d0 {
    u8 pad00[0xab];
    i8 bab; // 0xab
};

struct AreaWorld5fc4d0 {
    u8 pad00[0x124];
    i32 f120; // 0x124
    u8 pad128[0x8];
    AreaWorldInner5fc4d0 *p12c; // 0x130
};

void FUN_008508b0(AreaPosView5fc4d0 *v, i32 flag) {
    i32 id;
    v->fdc = 1;
    v->s12 = 0xb;
    id = ((AreaWorld5fc4d0 *)WORLD)->p12c->bab;
    if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
        v->s10 = (i16)(lb1_var_aca5ac - 1);
        if (id != -1) {
            i32 r = Area_FindIdInList(id);
            if (r != -1) {
                v->s8 = v->sc + r;
                goto found;
            }
        }
    } else {
        v->s10 = (i16)(AREACOUNT - 1);
        if (id != -1) {
            v->s8 = v->sc + id;
            goto found;
        }
    }
    goto done;
found: {
    AREADATA *a = &ADataList[id];
    i32 n = a->level_count;
    i32 i;
    for (i = 0; i < n; i++) {
        if (ADataList[id].levels[i] == ((AreaWorld5fc4d0 *)WORLD)->f120) {
            v->sa = v->se + i;
            return;
        }
    }
}
done:
    v->s8 = v->sc;
    v->sa = v->se;
}

struct AreaMenuView5fc600 {
    u8 pad00[0x8];
    i16 s8; // 0x8
    i16 sa; // 0xa
    u16 sc; // 0xc
    u16 se; // 0xe
    u8 pad10[0x24];
    i32 f34; // 0x34
    i32 f38; // 0x38
    u8 pad3c[0x28];
    i32 f64; // 0x64
    i32 f68; // 0x68
};

extern i32 ChallengeMode;
void Mission_Clear(struct MISSIONSYS_s *);
void BackupMenu(void);
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);

void FUN_008509e0(AreaMenuView5fc600 *v, i32 flag) {
    i32 x = v->s8 - (i16)v->sc;
    i32 y = v->sa - (i16)v->se;
    i32 id;
    v->f34 = x;
    v->f38 = y;
    if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
        id = g_AreaIdList_aca5a8[x];
    } else {
        id = x;
    }
    i32 n = ((AreaEntView5fc4d0 *)ADataList)[id].b85;
    if (y >= n) {
        v->f38 = n - 1;
    }
    v->s8 = (i16)(v->f34 + v->sc);
    v->sa = (i16)(v->f38 + v->se);
    if (v->f64 != 0) {
        if ((void *)Mission_Active((struct MISSIONSYS_s *)MissionSys) != 0) {
            g_unk009629c4 = -1;
            Mission_Clear((struct MISSIONSYS_s *)MissionSys);
        }
        ChallengeMode = 0;
        FUN_0060f100(&LDataList[((AreaEntView5fc4d0 *)ADataList)[id].s60[v->f38]], -1, -1, 1);
    } else if (v->f68 != 0) {
        BackupMenu();
    }
}
