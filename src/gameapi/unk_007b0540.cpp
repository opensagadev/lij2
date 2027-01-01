// from lb1 gameapi/unk_00642690.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct GIZMOBLOWUPTYPE_s;
struct GIZMOBLOWUPTYPE_s;

struct GameObject_s {
    u8 pad00[0x4c];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad50[0x801];
    u8 context_phase;       // 0x851
    char character_context; // 0x852
    u8 pad853[0xdf5];
};

struct GIZMOBLOWUP_s;
extern i32 g_unk01056ac0;

struct GIZMOBLOWUP_s {
    u8 pad00[0xa0];

    union {
        struct {
            u32 blown_up : 1;     // 0xa0
            u32 punched : 1;      // 0xa0 bit 1
            u32 bits2 : 12;       // 0xa0 bits 2-13
            u32 visible : 1;      // 0xa0 bit 14
            u32 b15 : 1;          // 0xa0 bit 15
            u32 b16 : 1;          // 0xa0 bit 16
            u32 b17 : 1;          // 0xa0 bit 17
            u32 b18 : 1;          // 0xa0 bit 18
            u32 b19 : 1;          // 0xa0 bit 19
            u32 anim_playing : 1; // 0xa0 bit 20
            u32 b21 : 1;          // 0xa0 bit 21
            u32 b22 : 1;          // 0xa0 bit 22
            u32 activated : 1;    // 0xa0 bit 23
            u32 b24 : 1;          // 0xa0 bit 24
            u32 bits25 : 3;       // 0xa0 bits 25-27
            u32 secondary : 1;    // 0xa0 bit 28
            u32 b29 : 1;          // 0xa0 bit 29
            u32 bits30 : 2;       // 0xa0 bits 30-31
        };

        u32 flags;       // 0xa0
        u8 output_flags; // 0xa0, bit 0: already blown up
    };

    u8 pada4[0xc];
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    u8 padb4[0x78];
};

struct GameObject_s;

void FUN_007afbd0(void *, int);
typedef void (*FUN_007afbd0_fn)(GIZMOBLOWUP_s *blowup, i32 vis);

extern i32 g_unk00960500;

struct Unk644650Gizmo {
    u8 pad00[0xa0];
    u32 f_a0; // 0xa0
};

struct Unk644650Player {
    u8 pad00[0x4c];
    u32 flags; // 0x4c
    u8 pad50[0x7e0];
    Unk644650Gizmo *gizmo; // 0x830
    u8 pad834[0x20];
    i16 b9db; // 0x854
    u8 pad856[0x186];
};

extern GameObject_s *Player[8];

void FUN_007b0540(struct CreditsObj_s *obj) {
    if (g_unk00960500 != -1) {
        for (i32 i = 0; i < g_unk01056ac0; i++) {
            Unk644650Player *p = (Unk644650Player *)Player[i];
            if (p != 0 && (p->flags & 1) != 0 && (p->flags & 0x2000) != 0 && p->b9db == g_unk00960500) {
                if (p->gizmo != 0) {
                    p->gizmo->f_a0 &= ~0x20000000;
                    p->gizmo->f_a0 &= ~0x40000000;
                    p->gizmo->f_a0 |= 0x800000;
                    ((FUN_007afbd0_fn)FUN_007afbd0)((GIZMOBLOWUP_s *)p->gizmo, 1);
                }
                p->b9db = -1;
            }
        }
    }
}

struct Unk646ee0Obj {
    u8 pad00[0x1e];
    u8 b16; // 0x1e
    u8 pad1f;
};

extern GIZMOBLOWUPTYPE_s *g_unk01058628;

i32 SuperCarry_Carrying(GameObject_s *object) {
    if (g_unk00960500 != -1 && *(i16 *)((u8 *)object + 0x854) == g_unk00960500) {
        if (object->context_phase == 2 || object->context_phase == 3 || object->context_phase == 6) {
            return 1;
        }
    }
    return 0;
}

GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object, GIZMOBLOWUPTYPE_s *type);

// from lij1 gameapi/unk_00619a40.cpp

struct GameObject_sLb1 {
    u8 pad00[0x830];
    struct TECHNO_s *techno; // 0x830
    u8 pad834[0x1d];
    u8 b9d9; // 0x851
    u8 pad852;
    char b9db; // 0x853
    u8 pad854[0x1ba];

    struct {
        f32 m[16];
    } locator_mtx[21]; // 0xb80

    u8 padf4e[0x662];
};

struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_sLb1 {
    u8 pad00[0xa8];
    struct GIZMOBLOWUPTYPE_s *type; // 0xa8
    u8 padac[0x78];
};

struct GameObject_sLb1;
struct GIZMOBLOWUP_sLb1;
extern i32 g_unk00960500;

struct GIZMOBLOWUP_s *SuperCarry_CarryingType(struct GameObject_s *object_, GIZMOBLOWUPTYPE_s *type) {
    GameObject_sLb1 *object = (GameObject_sLb1 *)object_;
    if (g_unk00960500 != -1 && object->b9db == g_unk00960500 && type != 0) {
        // 0x9bc holds the carried blowup while super-carrying.
        GIZMOBLOWUP_sLb1 *blowup = (GIZMOBLOWUP_sLb1 *)object->techno;
        if (blowup != 0 && blowup->type == type && object->b9d9 != 4 && object->b9d9 != 1) {
            return (struct GIZMOBLOWUP_s *)(blowup);
        }
    }
    return (struct GIZMOBLOWUP_s *)(0);
}

i32 FUN_007b2370(Unk646ee0Obj *obj) {
    if (obj->b16 == 0) {
        i32 context = g_unk00960500;
        if (context != -1) {
            GIZMOBLOWUPTYPE_s *type = g_unk01058628;
            for (i32 i = 0; i < 8; i++) {
                GameObject_s *o = (GameObject_s *)Player[i];
                if (o != NULL && (o->b1fc & 0x80) && o->character_context == context && SuperCarry_CarryingType(o, type) == NULL) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
