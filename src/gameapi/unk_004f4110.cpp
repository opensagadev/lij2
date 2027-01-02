// from saga-pc legogame/gizactions.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AISYS;
struct nuhspecial_s;
struct gizmosys_s;
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

struct FLOWBOX;
struct GIZFLOW;
#pragma pack(push, 1)
#pragma pack(pop)
struct gizmo_s;

typedef struct gizmo_s {
    u8 pad00[0x6];
    u8 type_id; // 0x6
    u8 pad07;
} GIZMO;

typedef struct gizmosys_s {
    u8 pad00[0xc];
} GIZMOSYS;

struct GIZMO_s *FUN_007e0a60(struct GIZMOSYS_s *, int, char *);
typedef GIZMO *(*FUN_007e0a60_fn)(GIZMOSYS *gizmo_sys, i32 type_id, char *name);

extern "C" void GizmoSetVisibility(void *system, void *gizmo, i32 visible, i32 mode);
extern "C" void GizmoActivate(void *system, void *gizmo, i32 active, i32 mode);
extern "C" i32 GizmoGetTypeIDByName(void *, char *);

typedef struct GIZFLOW {
    // size 0x10
    void *gizmo_sys;
    u8 pad04[0xc];
} GIZFLOW;

typedef struct FLOWBOX FLOWBOX;

struct FLOWBOX {
    u8 pad00[0x1c];
    char *name; // 0x1c
};

char *NuStrIStr(char *text, char *substring);

extern "C" void GizActions_SetGizmoVisibility(GIZFLOW *flow, FLOWBOX *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 type_id = -1;
    i32 visible = 1;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            name = value + 5;
        } else {
            value = NuStrIStr(params[i], "type=");
            if (value != NULL) {
                type_id = GizmoGetTypeIDByName(flow->gizmo_sys, value + 5);
            } else if (NuStrIStr(params[i], "FALSE") != NULL) {
                visible = 0;
            }
        }
    }
    if (name != NULL) {
        void *gizmo = ((FUN_007e0a60_fn)FUN_007e0a60)((GIZMOSYS *)flow->gizmo_sys, type_id, name);
        if (gizmo != NULL) {
            GizmoSetVisibility(flow->gizmo_sys, gizmo, visible, 1);
        }
    }
}

extern "C" void GizActions_ActivateGizmo(GIZFLOW *flow, FLOWBOX *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 type_id = -1;
    i32 active = 1;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            name = value + 5;
        } else {
            value = NuStrIStr(params[i], "type=");
            if (value != NULL) {
                type_id = GizmoGetTypeIDByName(flow->gizmo_sys, value + 5);
            } else if (NuStrIStr(params[i], "FALSE") != NULL) {
                active = 0;
            }
        }
    }
    if (name != NULL) {
        void *gizmo = ((FUN_007e0a60_fn)FUN_007e0a60)((GIZMOSYS *)flow->gizmo_sys, type_id, name);
        if (gizmo != NULL) {
            GizmoActivate(flow->gizmo_sys, gizmo, active, 1);
        }
    }
}
