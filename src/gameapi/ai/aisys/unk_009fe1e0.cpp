// from lb1 gameapi/ai/aisys/AIBugPit.cpp

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nu3d/nuspecial.h"
#include "../../../nu2api/nucore/common.h"
#include "../../../nu2api/nucore/nufile.h"
#include "../../../nu2api/nucore/nulist.h"
#include "../../../nu2api/nucore/numem.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../../../nu2api/nucore/nuthread.h"
#include "../../../nu2api/nufile/nufpar.h"
#include "../../../nu2api/numath/nufloat.h"
#include "../../../nu2api/numath/nuinline_unk.h"
#include "../../../nu2api/numath/numtx_inline_unk.h"
#include "../../../nu2api/numath/nuplane.h"
#include "../../../nu2api/numath/nurand.h"
#include "../../../nu2api/numath/nutrig.h"
#include "../../../nu2api/numath/nutrig_unk.h"
#include "../../emptystring_unk.h"
#include "../../gameapi_types.h"
#include "../ai_types.h"
#include "../aisys_alloc.h"
#include "../aisys_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

struct AISYS_s;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
#undef BE0L

#undef BE0N

#undef BE0HEAD

#undef BEND

#undef BEEO

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
struct AISYS_s;
extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);

struct BugPitScriptOwner {
    u8 pad0[8];
    char *list_owner;
    NULISTLNK *cur;
    u32 f10;
    u8 pad14[0x38 - 0x14];
    u8 f38;
    u8 pad39[0x50 - 0x39];
    u32 flags50;
    u8 pad54[0xb5 - 0x54];
    u8 flagsb5;
    u16 fb6;
};

struct BugPitScriptEntry {
    u8 pad0[4];
    void *fn;
};

struct BugPitScriptLink {
    u8 pad0[0x10];
    BugPitScriptEntry *entry;
};

static __forceinline NULISTLNK *BugPitSkipToElse(BugPitScriptOwner *self, NULISTLNK *node) {
    if ((self->flagsb5 & 3) != 0) {
        do {
            void *fn = ((BugPitScriptLink *)node)->entry->fn;
            if (fn == (void *)Action_Else || fn == (void *)Action_ElseIf || fn == (void *)Action_OrIf || fn == (void *)Action_AndIf ||
                fn == (void *)Action_EndIf) {
                return node;
            }
            node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), node);
        } while (node != 0);
    }
    return node;
}

static i32 FUN_006b9670(BugPitScriptOwner *self) {
    NULISTLNK *node;
    if (self != 0) {
        if (self->cur != 0) {
            node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), self->cur);
        } else {
            node = NuListGetHead((NULISTHDR *)(self->list_owner + 0x10));
        }
        if (node != 0) {
            node = BugPitSkipToElse(self, node);
            if (node != 0) {
                self->flags50 |= 1;
                self->cur = node;
                return 1;
            }
        }
        self->cur = 0;
        return 1;
    }
    return 0;
}

void FUN_009fe1e0(BugPitScriptOwner *self, char *owner) {
    if (self != 0 && owner != 0) {
        if ((self->flags50 & 4) == 0) {
            self->fb6 = 0;
        }
        self->flagsb5 &= 0xfc;
        self->flags50 &= ~4u;
        self->list_owner = owner;
        self->cur = 0;
        self->f10 = 0;
        self->f38 = 1;
        FUN_006b9670(self);
    }
}

void FUN_009fe1e0(BugPitScriptOwner *self, char *owner);
