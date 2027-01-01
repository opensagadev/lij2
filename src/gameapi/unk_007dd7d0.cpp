// from lij1 legogame/players_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct GIZMOSYS_s;

typedef struct GIZMO_s {
    void *object;
    // 0xc
    u8 type_id;
    u8 pad09[0xc - 0x9];
    i16 user_index;
    u8 pad0e[0x10 - 0xe];
} GIZMO;

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
typedef char *(*GIZMOGETGIZMONAMEFN)(GIZMO *gizmo);
typedef i32 (*GIZMOGETOUTPUTFN)(GIZMO *gizmo, i32 output, i32 mode);
typedef char *(*GIZMOGETOUTPUTNAMEFN)(GIZMO *gizmo, i32 output);
typedef void (*GIZMOACTIVATEFN)(GIZMO *gizmo, i32 active);
typedef i32 (*GIZMOACTIVATEREVFN)(GIZMO *gizmo, i32 reverse, i32 query);
typedef void (*GIZMOSETVISIBILITYFN)(GIZMO *gizmo, i32 visible);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

typedef struct GIZMOFNS_s {
    u8 pad00[0x18];
    GIZMOGETGIZMONAMEFN get_gizmo_name_fn; // 0x18
    u8 pad1c[0xc];
    GIZMOACTIVATEFN activate_fn; // 0x28
    u8 pad2c[0x4];
    GIZMOSETVISIBILITYFN set_visibility_fn; // 0x30
    u8 pad34[0x28];
} GIZMOFNS;

typedef struct GIZMOTYPE_s {
    u8 pad00[0xc - 0x0];
    char name[0x20];
    // 0xc
    char prefix[8];
    u8 pad34[0x70 - 0x34];
    GIZMOFNS fns;
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
    i32 count; // 0x0
    u8 pad04[0x4];
    GIZMOTYPE *types; // 0x8
} GIZMOTYPES;

typedef struct GIZMOSET_s {
    struct GIZMOTYPE_s *type;
    // 0x0
    i32 count;
    // 0x4
    i32 max_count;
    GIZMO *gizmos;
    u8 pad10[0x20 - 0x10];
} GIZMOSET;

typedef struct GIZMOSYS_s {
    GIZMOSET *sets;  // 0x0
    char *error_log; // 0x4
    u16 flags;       // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

struct GIZMO_s;
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);

i32 FUN_007dd7d0(char *name) {
    i32 name_length = EdFileReadChar();
    if (name_length != 0) {
        EdFileRead(name, name_length);
        return 1;
    }
    if (name != NULL) {
        name[0] = '\0';
    }
    return 0;
}

extern GIZMOTYPES *gizmotypes;
extern i32 gizmoerrorlogsize;
extern "C" i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);

i32 ResetGizmoType(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
    if (type_id == -1 && name != NULL) {
        type_id = GizmoGetTypeIDByName(gizmo_sys, name);
    }
    if (type_id != -1) {
        GIZMOSET *set = &gizmo_sys->sets[type_id];
        set->count = 0;
        memset(set->gizmos, 0, set->max_count * sizeof(GIZMO));
        return 1;
    }
    return 0;
}

struct GIZMOIndy2 { // size 0xc
    u8 pad00[0x8];
    u8 type_id; // 0x8
};

char *GizmoGetName(GIZMO *gizmo) {
    GIZMOTYPES *types = gizmotypes;
    if (types != NULL && gizmo != NULL && ((GIZMOIndy2 *)gizmo)->type_id < types->count) {
        GIZMOGETGIZMONAMEFN get_name = types->types[((GIZMOIndy2 *)gizmo)->type_id].fns.get_gizmo_name_fn;
        if (get_name != NULL) {
            return get_name(gizmo);
        }
    }
    // NOLINTNEXTLINE(clang-diagnostic-return-type)
}

unsigned char NuToUpper(unsigned char c);

i32 GizmoNameUsesPrefix(char *name, char *prefix) {
    if (name == NULL || prefix == NULL) {
        return 0;
    }
    while (*name != '\0') {
        if (NuToUpper(*name) != NuToUpper(*prefix)) {
            return 0;
        }
        ++prefix;
        ++name;
    }
    return 1;
}

void FUN_007defd0(GIZMOSYS_s *gizmo_sys) {
    if (gizmo_sys != NULL && gizmo_sys->error_log != NULL) {
        memset(gizmo_sys->error_log, 0, gizmoerrorlogsize);
    }
    gizmo_sys->flags &= ~3;
}
