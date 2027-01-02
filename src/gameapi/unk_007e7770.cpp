// from saga-pc legoapi/gizmo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <string.h>
#include <stdio.h>
struct AISYS;
struct nuhspecial_s;
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 FUN_007e3430(void);
extern "C" void EdFileRead(void *buffer, i32 length);
extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
struct gizmoset_s;

typedef struct gizmofns_s {
    u8 pad00[0x64];
    i32 (*load_fn)(void *world, void *data);       // 0x64
    void (*post_load_fn)(void *world, void *data); // 0x68
    u8 pad6c[0x4];
} GIZMOFNS;

typedef struct gizmotype_s {
    u8 pad00[0x28];
    GIZMOFNS fns; // 0x28
    u8 pad98[0x4];
} GIZMOTYPE;

typedef struct gizmotypes_s {
    // size 0xc
    i32 count;
    u8 pad04[0x10];
    GIZMOTYPE *types; // 0x14
} GIZMOTYPES;

typedef struct gizmoset_s {
    // size 0x14
    GIZMOTYPE *type;
    i32 count; // 0x4
    u8 pad08[0x8];
    void *data; // 0x10
} GIZMOSET;

typedef struct gizmosys_s {
    GIZMOSET *sets;  // 0x0
    char *error_log; // 0x4
    u16 flags;       // 0x8
    u8 pad0a[0x2];
} GIZMOSYS;

extern struct GIZMOTYPES_s *gizmotypes;
extern i32 gizmoerrorlogsize;
extern "C" i32 GizmoGetTypeIDByName(void *, char *);
extern "C" void GizmoDiagnostic(char *format, ...);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

struct gizmosys_s;

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void LoadGizmoSys(void *system, void *world, char *config_file);
extern "C" void GizmoNameDiagnostic(char *name, ...);
void GizmoDiagnostic(char *format, ...);
extern i32 gizmoerrorlogsize;

static void GizmoSysPostLoad(GIZMOSYS *system, void *world) {
    GIZMOTYPE *type;
    GIZMOSET *set;
    i32 index;
    if ((*(GIZMOTYPES **)&gizmotypes) == NULL || system == NULL) {
        return;
    }
    type = (*(GIZMOTYPES **)&gizmotypes)->types;
    set = system->sets;
    for (index = 0; index < (*(GIZMOTYPES **)&gizmotypes)->count; ++index, ++set, ++type) {
        if (type->fns.post_load_fn != NULL) {
            type->fns.post_load_fn(world, set->data);
        }
    }
}

extern "C" i32 GizmoGetTypeIDByName(void *system, char *name);

static void GizmoClearErrorLog(GIZMOSYS *system) {
    if (system != NULL && system->error_log != NULL) {
        memset(system->error_log, 0, gizmoerrorlogsize);
    }
    system->flags &= ~3;
}

void LoadGizmoSys(void *system_ptr, void *world, char *config_file) {
    GIZMOSYS *system = (GIZMOSYS *)system_ptr;
    char gizmo_name[32];
    char path[256];
    i32 name_length;
    i32 data_length;
    i32 type_id;

    if (system == NULL) {
        return;
    }
    system->flags |= 4;
    GizmoClearErrorLog(system);
    if ((*(GIZMOTYPES **)&gizmotypes) != NULL) {
        sprintf(path, "%s.giz", config_file);
        EdFileSetMedia(1);
        if (EdFileOpen(path, 0) != 0) {
            EdFileReadInt();
            name_length = EdFileReadInt();
            while (name_length != 0) {
                if (name_length > (i32)sizeof(gizmo_name)) {
                    ((void (*)())GizmoDiagnostic)();
                }
                memset(gizmo_name, 0, sizeof(gizmo_name));
                EdFileRead(gizmo_name, name_length);
                GizmoNameDiagnostic(gizmo_name);
                data_length = EdFileReadInt();
                type_id = GizmoGetTypeIDByName(system, gizmo_name);
                i32 loaded = 0;
                if (type_id >= 0 && data_length > 0 && type_id < (*(GIZMOTYPES **)&gizmotypes)->count &&
                    (*(GIZMOTYPES **)&gizmotypes)->types[type_id].fns.load_fn != NULL) {
                    GIZMOSET *set = &system->sets[type_id];
                    loaded = (*(GIZMOTYPES **)&gizmotypes)->types[type_id].fns.load_fn(world, set->data);
                }
                if (loaded != 0) {
                    GizmoNameDiagnostic(gizmo_name);
                } else {
                    GizmoNameDiagnostic(gizmo_name);
                    while (data_length != 0) {
                        EdFileReadChar();
                        --data_length;
                    }
                }
                name_length = EdFileReadInt();
            }
            FUN_007e3430();
        }
    }
    GizmoSysPostLoad(system, world);
    system->flags &= ~4;
}
