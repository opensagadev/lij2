// from lb1 gameapi/playeritems_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct nupad_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nupad_s;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

i32 NuStrICmp(const char *a, const char *b);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

struct PLAYERITEMTYPE_s;
void lb1_fn_005ed9a0(...);
extern f32 lb1_var_962148;

struct Unk5edb40Type {
    u8 pad00[0x40];
    u64 flags; // 0x40
};

struct Unk5edb40Item {
    u8 pad00[0xa8];
    Unk5edb40Type *type; // 0xa8
    u8 padac[0x32];
    u8 f24; // 0xde
    u8 f25; // 0xdf
    u8 pade0[0x4];
};

i32 FUN_00799b80(Unk5edb40Item *item) {
    if (lb1_var_962148 > 0.0f && (item->type->flags & 1) != 0 && (item->f25 & 1) == 0 && item->f24 == 0) {
        return 1;
    }
    return 0;
}

struct Unk5ee210Loc {
    i16 id;               // 0x0
    u16 mask;             // 0x2
    f32 off0, off1, off2; // 0x4
    i32 rot0, rot1, rot2; // 0x10
    f32 scale;            // 0x1c
    u8 flags;             // 0x20
    u8 pad21[0x3];
};

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
i16 DefinedLocators_FindIX(char *name);

#define Unk5ee210Init(l)                                                                                                                   \
    do {                                                                                                                                   \
        memset((l), 0, sizeof(*(l)));                                                                                                      \
        (l)->scale = 1.0f;                                                                                                                 \
        (l)->id = -1;                                                                                                                      \
    } while (0)

i16 PlayerItemTypeSys_ParseLocator(NUFPAR *par, PLAYERITEMTYPE_s *type, i32 mode) {
    Unk5ee210Loc local;
    Unk5ee210Loc *loc = &local;
    Unk5ee210Init(loc);
    if (NuFParGetLine(par) != 0) {
        do {
            if (NuFParGetWord(par) == 0) {
                continue;
            }
            if (NuStrICmp(par->word_buf, "}") == 0) {
                break;
            }
            if (NuStrICmp(par->word_buf, "locator") == 0) {
                if (NuFParGetWord(par) == 0) {
                    continue;
                }
                i32 ix = DefinedLocators_FindIX(par->word_buf);
                if (ix < 0) {
                    continue;
                }
                switch (mode) {
                    case 0:
                        loc = (Unk5ee210Loc *)((u8 *)type + 0x88);
                        if (loc->id == ix) {
                            goto set;
                        }
                        break;
                    case 1: {
                        Unk5ee210Loc *a = (Unk5ee210Loc *)((u8 *)type + 0xac);
                        Unk5ee210Loc *b = (Unk5ee210Loc *)((u8 *)type + 0xa4);
                        loc = 0;
                        for (i32 j = 0; j < 2; j++) {
                            Unk5ee210Loc *s = (Unk5ee210Loc *)((u8 *)type + 0xac) + j;
                            if (s->id == ix) {
                                loc = s;
                            }
                        }
                        if (loc != 0) {
                            goto set;
                        }
                        i8 *cnt = (i8 *)type + 0xfd;
                        if (*cnt >= 2) {
                            goto set;
                        }
                        loc = (Unk5ee210Loc *)((u8 *)type + 0xac + *cnt * 0x24);
                        (*cnt)++;
                        break;
                    }
                    default:
                        goto set;
                }
                Unk5ee210Init(loc);
            set:
                loc->id = ix;
            } else if (NuStrICmp(par->word_buf, "maya_offset") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    f32 f = NuFParGetFloat(par) * 0.1f;
                    (&loc->off0)[i] = f;
                    if (f != 0.0f) {
                        loc->flags |= 1;
                    }
                }
                loc->off2 = -loc->off2;
            } else if (NuStrICmp(par->word_buf, "offset") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    f32 f = NuFParGetFloat(par);
                    (&loc->off0)[i] = f;
                    if (f != 0.0f) {
                        loc->flags |= 1;
                    }
                }
            } else if (NuStrICmp(par->word_buf, "maya_rot") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
                    if ((&loc->rot0)[i] != 0) {
                        loc->flags |= 2;
                    }
                }
                loc->rot0 = -loc->rot0;
                loc->rot1 = -loc->rot1;
            } else if (NuStrICmp(par->word_buf, "rot") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
                    if ((&loc->rot0)[i] != 0) {
                        loc->flags |= 2;
                    }
                }
            } else if (NuStrICmp(par->word_buf, "scale") == 0) {
                loc->scale = NuFParGetFloat(par);
            } else if (NuStrICmp(par->word_buf, "also_occupies") == 0) {
                if (NuFParGetWord(par) != 0) {
                    i32 ix = DefinedLocators_FindIX(par->word_buf);
                    if (ix < 0) {
                        lb1_fn_005ed9a0(par->word_buf);
                    } else if (ix > 0x10) {
                        lb1_fn_005ed9a0(par->word_buf);
                    } else {
                        loc->mask |= (u16)(1 << ix);
                    }
                }
            }
        } while (NuFParGetLine(par) != 0);
        if (loc->id != -1) {
            loc->mask |= (u16)(1 << loc->id);
        }
    }
    return loc->id;
}

extern void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);

struct Unk5f0ec0Pad;

void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32);

i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk5f0ec0Type {
    u8 pad00[0x124];
    i16 sfx; // 0x124
    u8 pad126[0x2];
};

struct Unk5f0ec0Obj {
    u8 pad00[0x1ff0];
    nuvec_s pos; // 0x1ff0
    u8 pad1ffc[0x1678];
    Unk5f0ec0Pad **pad; // 0x3674
};

void FUN_00799ad0(Unk5f0ec0Obj *obj, Unk5f0ec0Type *type) {
    if (type == 0 || type->sfx == -1) {
        GameAudio_PlaySfx(0x9b, &obj->pos, GameAudio_GetPlrSfxBits(obj), 0);
    } else {
        GameAudio_PlaySfxById(type->sfx, &obj->pos, 0, 0);
    }
    ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(**(void ***)((u8 *)obj + 0x1730)), 1, 0);
}

void FUN_00799b40(Unk5f0ec0Obj *obj) {
    GameAudio_PlaySfx(0x9a, &obj->pos, GameAudio_GetPlrSfxBits(obj), 0);
    ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(*obj->pad), 1, 0);
}

struct PLAYERITEMTYPE_s {
    u8 pad00[0x30];
    u64 flags; // 0x30
    u8 pad38[0xc8];
};
