// from lb1 gameapi/carrying_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gizmoblowup_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <string.h>
struct KnMiniKit;
char *minikit_direction_names[6] = {"NegX", "PosX", "NegY", "PosY", "NegZ", "PosZ"};

i32 g_unk00ad10cc = 0;

KnMiniKit **Char_MiniKit = 0;

struct HUBMINIKITPIECE_s {
    nuhspecial_s special; // 0x00
    numtx_s matrix;       // 0x0c
    u8 pad4c[0x64 - 0x4c];
    u8 direction; // 0x64
    u8 pad65[2];
    u8 direction_index; // 0x67
};

struct MINIKIT {
    nugscn_s *gscn;            // 0x00
    HUBMINIKITPIECE_s *pieces; // 0x04
    u8 piece_count;            // 0x08
    i8 field_0x9;              // 0x09
    i16 id;                    // 0x0a
    nuhspecial_s shadow;       // 0x0c
};

struct MiniKitCharData_s {
    u8 pad00[0x18 - 0x0];
    char *file;
    u8 pad1c[0x48 - 0x1c];
};

struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
extern "C" int sprintf(char *buf, const char *fmt, ...);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// from saga-pc legoapi/minikits.cpp
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end) {
    buffer->addr = (buffer->addr + 3) & ~3u;
    (*(MINIKIT ***)&Char_MiniKit) = (MINIKIT **)buffer->void_ptr;
    buffer->addr += (u32)CHARCOUNT * 4u;
}

void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *buf_end) {
    i32 direction_counts[6];
    i32 index;
    i32 direction;
    char name[64];
    if (minikit->gscn != NULL) {
        for (direction = 0; direction < 6; ++direction) {
            direction_counts[direction] = 0;
        }
        buf->addr = (buf->addr + 3) & ~3u;
        minikit->pieces = (HUBMINIKITPIECE_s *)buf->addr;
        minikit->piece_count = 0;
        for (index = 0; index < count; ++index) {
            for (direction = 0; direction < 6; ++direction) {
                sprintf(name, "%s_%s_%i", ((MiniKitCharData_s *)CDataList)[minikit->id].file, minikit_direction_names[direction], index);
                if (NuSpecialFind(minikit->gscn, &minikit->pieces[minikit->piece_count].special, name, 1) != 0) {
                    minikit->pieces[minikit->piece_count].matrix = *NuSpecialGetInstanceMtx(&minikit->pieces[minikit->piece_count].special);
                    minikit->pieces[minikit->piece_count].direction = (u8)direction;
                    minikit->pieces[minikit->piece_count].direction_index = (u8)direction_counts[direction]++;
                    ++minikit->piece_count;
                }
            }
        }
        sprintf(name, "%s_shadow", ((MiniKitCharData_s *)CDataList)[minikit->id].file);
        NuSpecialFind(minikit->gscn, &minikit->shadow, name, 1);
        if (minikit->piece_count > 0) {
            buf->addr += minikit->piece_count * sizeof(HUBMINIKITPIECE_s);
        } else {
            minikit->pieces = NULL;
        }
    } else {
        minikit->field_0x9 = -1;
    }
}

extern "C" void NuRndrEndReflectionRender(void);
extern "C" void NuRndrStartReflectionRender(i32 value);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/minikits.cpp
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis, f32 reflection_plane, f32 reflection_height) {
    MINIKIT *kit;
    i32 i;
    if ((*(MINIKIT ***)&Char_MiniKit) == NULL) {
        return;
    }
    kit = (*(MINIKIT ***)&Char_MiniKit)[id];
    if (kit == NULL) {
        return;
    }
    for (i = 0; i < kit->piece_count; ++i) {
        NUMTX draw_matrix;
        NUMTX reflected;
        if (NuSpecialExistsFn(&kit->pieces[i].special) == 0) {
            continue;
        }
        draw_matrix = kit->pieces[i].matrix;
        NuMtxMul(&draw_matrix, &draw_matrix, matrix);
        NuSpecialDrawAt(&kit->pieces[i].special, &draw_matrix);
        if (reflection_axis != 0 && reflection_plane != 2000000.0f &&
            MatrixReflection(&draw_matrix, reflection_axis, reflection_plane, reflection_height, &reflected) != 0) {
            NuRndrStartReflectionRender(0);
            NuSpecialDrawAt(&kit->pieces[i].special, &reflected);
            NuRndrEndReflectionRender();
        }
    }
}

extern variptr_u characterbuffer_ptr;

struct AreaData008ea680 {
    u8 pad00[0xc0 - 0x0];
    u32 flags;
    u8 padc4[0x828 - 0xc4];
};

struct AREADATA_s;
extern AREADATA_s *ADataList;
extern int AREACOUNT;

struct Unk647660Flags {
    u8 pad00[0xc0 - 0x0];
    u32 flags;
};

struct Unk647660Obj {
    u8 pad00[0x134 - 0x0];
    Unk647660Flags *f130;
    u8 pad138[0x1c0 - 0x138];
    void *p297c;
    i32 i2980;
    u8 b2984;
    u8 pad1c9[0x210 - 0x1c9];
    i32 **p29c8;
    u8 pad214[0x29cc - 0x214];
};

void NuGScnRemove(nugscn_s *obj_);

void CharacterMiniKits_Dump(Unk647660Obj *o) {
    i32 i;
    if (o->p297c) {
        NuGScnRemove((nugscn_s *)o->p297c);
        o->p297c = 0;
        o->i2980 = 0;
        o->b2984 = 0;
    }
    if (o->p29c8) {
        if (o->f130 && (o->f130->flags & 5) == 5) {
            if ((*(MINIKIT ***)&Char_MiniKit)) {
                for (i = 0; i < CHARCOUNT; i++) {
                    if (o->p29c8[i] && *o->p29c8[i]) {
                        NuGScnRemove((nugscn_s *)*o->p29c8[i]);
                        *o->p29c8[i] = 0;
                    }
                    (*(MINIKIT ***)&Char_MiniKit)[i] = 0;
                }
                (*(i32 *)&characterbuffer_ptr) = g_unk00ad10cc;
            }
        } else {
            for (i = 0; i < AREACOUNT; i++) {
                if (o->p29c8[i] && *o->p29c8[i]) {
                    NuGScnRemove((nugscn_s *)*o->p29c8[i]);
                    *o->p29c8[i] = 0;
                }
            }
        }
    }
}

// from lb1 gameapi/carrying_unk.cpp
#include <xmmintrin.h>

struct numtx_s;

typedef struct AREASAVE_sLb1_8ea610 {
    u8 pad00[0x6];
    u8 minikit_complete; // 0x6
    u8 pad07[0xd];
    u8 pad_0x4[0x2]; // 0x14
    u8 pad16[0x6];
} AREASAVE_sLb1_8ea610;

struct AreaData006477f0 {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
    u8 padc4[0x764];
};

struct AREADATA_s;
extern AREADATA_s *ADataList;
extern int AREACOUNT;
void lb1_fn_005fcbd0(i32 v);

void CollectAllMiniKits(AREASAVE_sLb1_8ea610 *save, u8 *count) {
    if (save != NULL) {
        if (count != NULL) {
            *count = 0;
        }
        for (i32 i = 0; i < AREACOUNT; i++) {
            if (((AreaData006477f0 *)ADataList)[i].flags & 0x10) {
                save[i].minikit_complete = 1;
                save[i].pad_0x4[1] = 10;
                if (count != NULL) {
                    save[i].pad_0x4[0] = *count;
                    *count += 1;
                } else {
                    save[i].pad_0x4[0] = 0;
                }
            }
        }
        if (count != NULL) {
            lb1_fn_005fcbd0(*count);
        }
    }
}

int AllMiniKitsDone(char *p, u32 mask) {
    if (!p) {
        return 1;
    }
    u32 m = mask | 0x10;
    for (int i = 0; i < AREACOUNT; i++) {
        if ((((AreaData008ea680 *)ADataList)[i].flags & m) == m && (p[20 + i * 28] & 1) == 0) {
            return 0;
        }
    }
    return 1;
}

float NuFmod(float a, float b);

struct Unk00647eb0Msg {
    u8 pad00[0xea - 0x0];
    u16 fe2;
    u8 padec[0x106 - 0xec];
    u16 ffa;
};

int FindGameMsgs(int type, int unused, int clear, int player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out, int unk);

void FUN_008ea7b0(void) {
    Unk00647eb0Msg *msgs[0x80];
    i32 n = FindGameMsgs(6, 0, 0, -1, 0, (GAMEMESSAGE_s **)msgs, 0);
    for (i32 i = 0; i < n; i++) {
        msgs[i]->fe2 = (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0);
        msgs[i]->ffa = 0;
    }
}

struct Unk00648040Ent {
    void *ptr;
    i32 val;
    u8 flag;
    char pad[0x0f];
};

struct Unk00648040Obj {
    u8 pad00[0x1d8 - 0x0];
    Unk00648040Ent ents[2];
    u8 pad208[0x29c4 - 0x208];
};

// from lb1 gameapi/carrying_unk.cpp
#include <xmmintrin.h>
i32 NuStrCpy(char *dst, const char *src);

typedef struct AREASAVE_sLb1 {
    u8 pad00[0x6];
    u8 minikit_complete; // 0x6
    u8 pad07[0xd];
    u8 pad_0x4[0x2]; // 0x14
    u8 pad16[0x6];
} AREASAVE_sLb1;

extern i32 g_unk00aca428;

struct Unk00647f80Save {
    u8 pad00[0x1f89];
    u8 count5; // 0x1f89
    u8 pad1f8a[0x2];
};

struct Unk00647f80Rec {
    char name[8]; // 0x0
    u8 pad08[0x18];
    i16 idx; // 0x20
    u8 pad22[0x2];
};

struct Unk00647f80Entry {
    char names[0x50]; // 0x0
    u8 pad50[0xf0];
    u8 n; // 0x140
    u8 pad141[0xb];
};

extern struct AREASAVE_s *Game_AreaSave;
struct SC_LEVELSAVE;
extern SC_LEVELSAVE *g_unk00aca8fc;
struct SC_MINI;
extern SC_MINI g_unk00ad10e0[];

void FUN_008ea860(i32 idx) {
    if (idx != -1 && ((Unk00647f80Save *)(*(AREASAVE_sLb1 **)&Game_AreaSave)) != 0 && (Unk00647f80Entry *)g_unk00aca8fc != 0) {
        for (i32 i = 0; i < g_unk00aca428; i++) {
            if (((Unk00647f80Save *)(*(AREASAVE_sLb1 **)&Game_AreaSave))[idx].count5 < 10) {
                ((Unk00647f80Save *)(*(AREASAVE_sLb1 **)&Game_AreaSave))[idx].count5++;
            }
            i32 k = ((Unk00647f80Rec *)g_unk00ad10e0)[i].idx;
            if (((Unk00647f80Entry *)g_unk00aca8fc)[k].n < 10) {
                NuStrCpy(((Unk00647f80Entry *)g_unk00aca8fc)[k].names + ((Unk00647f80Entry *)g_unk00aca8fc)[k].n * 8,
                         ((Unk00647f80Rec *)g_unk00ad10e0)[i].name);
                ((Unk00647f80Entry *)g_unk00aca8fc)[k].n++;
            }
        }
    }
}

void FUN_008ea930(Unk00648040Obj *o) {
    for (i32 i = 0; i < 2; i++) {
        if (o->ents[i].ptr != 0) {
            NuGScnRemove((nugscn_s *)o->ents[i].ptr);
            o->ents[i].ptr = 0;
            o->ents[i].val = 0;
            o->ents[i].flag = 0;
        }
    }
}
