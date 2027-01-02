// from saga-pc legoapi/gizmo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stdio.h>
struct AISYS;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZMOPICKUP;
struct GIZSPINNER_s;
struct GIZTURRET_s;
struct LEDGE_s;
struct NUPORTAL;
struct SHARD_s;
struct SIGNAL_s;
struct TUBE;
struct gizforce_s;
struct pushblock_s;
struct techno_s;
struct zipup_s;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileClose(void);
extern "C" void EdFileWrite(void *data, i32 len);
extern "C" void EdFileWriteChar(char value);
extern "C" void EdFileWriteInt(i32 value);
struct gizmo_s;
struct NUGSCN_s;
struct nuhspecial_s;

typedef struct gizmo_s {
    u8 pad00[0x1f7c];

    // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s *bomb_generator;
        struct LEDGE_s *ledge;
        struct zipup_s *zipup;
        struct TIGHTROPE_s *tightrope;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct gizforce_s *force;
        struct gizobstacle_s *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_s *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_s *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    u8 pad1f80[0x2];
    u8 type_id; // 0x1f82
    u8 pad1f83;
} GIZMO;

struct gizmoset_s;

typedef struct gizmofns_s {
    u8 pad00[0xc];
    void *add_gizmos_fn; // 0xc
    u8 pad10[0x24];
    i32 (*activate_rev_fn)(struct gizmo_s *gizmo, i32 reverse, i32 visibility); // 0x34
    u8 pad38[0x4];
    i32 (*get_visibility_fn)(struct gizmo_s *gizmo); // 0x3c
    u8 pad40[0x34];
} GIZMOFNS;

typedef struct gizmotype_s {
    // size 0x9c
    char name[32];
    char prefix[8]; // 0x20
    GIZMOFNS fns;   // 0x28
    u8 pad98[0x4];
} GIZMOTYPE;

typedef struct gizmotypes_s {
    // size 0xc
    i32 count;
    u8 pad04[0x4];
    GIZMOTYPE *types; // 0x8
} GIZMOTYPES;

typedef struct gizmoset_s {
    // size 0x14
    GIZMOTYPE *type;
    i32 count; // 0x4
    u8 pad08[0x4];
    GIZMO *gizmos; // 0xc
    void *data;    // 0x10
    u8 pad14[0x4];
} GIZMOSET;

typedef struct gizmosys_s {
    GIZMOSET *sets; // 0x0
    u8 pad04[0x8];
} GIZMOSYS;

extern struct GIZMOTYPES_s *gizmotypes;
extern "C" char *GizmoGetOutputName(void *system, void *gizmo, i32 output);
extern "C" char *GizmoGetName(struct gizmo_s *gizmo);

typedef struct GIZACTIONDEF {
    // size 0x8
    const char *name;
    u8 pad04[0x8];
} GIZACTIONDEF;

struct GIZACTIONDEF;
extern "C" struct GIZACTIONDEF *gizactiondefs;
extern i32 gizspecial_gizmotype_id;

typedef struct NUVEC4 {
    u8 pad00[0x10];
} NUVEC4;

typedef struct numtx_s { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    // size 0xc
    struct NUGSCN_s *scene;
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;

typedef struct nuvisibilityresult_s {
    u8 pad00[0x2c];
} NUVISIBILITYRESULT;

typedef struct NUGSCN_s {
    u8 pad00[0x120];
    NUVISIBILITYRESULT visibility; // 0x120
    u8 pad14c[0x88];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCN;

i32 NuFileExists(char *filepath);
i32 NuFileCopy(char *destination, char *source);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

struct gizmosys_s;

typedef struct level_script_process_s {
    // size 0xdc
    char name[16];
    u8 pad10[0xcc];
} LEVEL_SCRIPT_PROCESS;

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
struct gizobstacle_s;
typedef struct GIZSPECIAL_s GIZSPECIAL_s;

typedef struct gizobstacle_s {
    // size 0xa0
    char name[16];
    u8 pad10[0x81];
    u8 mode; // 0x91
    u8 pad92[0xe];
} GIZOBSTACLE;

struct GIZSPECIAL_s {
    // size 0x28
    char name[32];
    u8 pad20[0x8];
};

#pragma pack(push, 1)
#pragma pack(pop)
char *NuSpecialGetName(nuhspecial_s *special);
i32 NuStrLen(const char *text);
i32 NuGScnNumSpecials(NUGSCN *);
extern "C" void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);
char *GizmoGetName(GIZMO *gizmo);
extern "C" i32 GizmoGetNumOutputs(void *system, GIZMO *gizmo);
char *GizmoGetOutputName(void *system, void *gizmo_ptr, i32 output);

extern "C" i32 GizmoSysWriteInfo(GIZMOSYS *gizmo_sys, char *path, NUGSCN *scene) {
    static i32 GizmoInfoVersion = 4;
    nuhspecial_s special;
    char backup[256];
    GIZMOTYPE *type;
    GIZMOSET *set;
    GIZMO *entry;
    GIZACTIONDEF *definition;
    char *name;
    i32 type_index;
    i32 gizmo_index;
    i32 output_index;
    i32 length;
    i32 outputs;
    i32 count;
    if ((*(GIZMOTYPES **)&gizmotypes) != NULL) {
        if (NuFileExists(path)) {
            sprintf(backup, "%s.bak", path);
            NuFileCopy(backup, path);
        }
        EdFileSetMedia(1);
        if (EdFileOpen(path, 1)) {
            EdFileWriteInt(GizmoInfoVersion);
            EdFileWriteInt((*(GIZMOTYPES **)&gizmotypes)->count);
            if ((*(GIZMOTYPES **)&gizmotypes)->count != 0) {
                type = (*(GIZMOTYPES **)&gizmotypes)->types;
                set = gizmo_sys->sets;
                for (type_index = 0; type_index < (*(GIZMOTYPES **)&gizmotypes)->count; ++type_index, ++type, ++set) {
                    length = strlen(type->name) + 1;
                    EdFileWriteInt(length);
                    if (length != 0) {
                        EdFileWrite(type->name, length);
                    }
                    if (GizmoInfoVersion >= 4) {
                        length = NuStrLen(type->prefix) + 1;
                        EdFileWriteChar((char)length);
                        if (length != 0) {
                            EdFileWrite(type->prefix, length);
                        }
                    }
                    EdFileWriteInt(set->count);
                    entry = set->gizmos;
                    for (gizmo_index = 0; gizmo_index < set->count; ++gizmo_index, ++entry) {
                        name = GizmoGetName(entry);
                        length = name != NULL ? strlen(name) + 1 : 0;
                        EdFileWriteInt(length);
                        if (length != 0) {
                            EdFileWrite(name, length);
                        }
                        outputs = GizmoGetNumOutputs(gizmo_sys, entry);
                        EdFileWriteInt(outputs);
                        for (output_index = 0; output_index < outputs; ++output_index) {
                            name = GizmoGetOutputName(gizmo_sys, entry, output_index);
                            length = name != NULL ? strlen(name) + 1 : 0;
                            EdFileWriteInt(length);
                            if (length != 0) {
                                EdFileWrite(name, length);
                            }
                        }
                    }
                }
            }
            if (GizmoInfoVersion == 1) {
                if (gizactiondefs != NULL) {
                    definition = gizactiondefs;
                    while (definition->name != NULL) {
                        GIZACTIONDEF *cursor;
                        count = 0;
                        for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
                            ++count;
                        }
                        EdFileWriteInt(count);
                        for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
                            length = strlen(cursor->name) + 1;
                            EdFileWriteInt(length);
                            if (length != 0) {
                                EdFileWrite((void *)cursor->name, length);
                            }
                        }
                    }
                }
            }
            if (GizmoInfoVersion >= 3) {
                if (GizmoInfoVersion >= 4 && gizspecial_gizmotype_id != -1) {
                    GIZMO gizmo;
                    type = &(*(GIZMOTYPES **)&gizmotypes)->types[gizspecial_gizmotype_id];
                    length = NuStrLen(type->prefix) + 1;
                    EdFileWriteChar((char)length);
                    if (length != 0) {
                        EdFileWrite(type->prefix, length);
                    }
                    gizmo.type_id = (u8)gizspecial_gizmotype_id;
                    outputs = GizmoGetNumOutputs(gizmo_sys, &gizmo);
                    EdFileWriteChar((char)outputs);
                    for (output_index = 0; output_index < outputs; ++output_index) {
                        name = GizmoGetOutputName(gizmo_sys, &gizmo, output_index);
                        length = name != NULL ? NuStrLen(name) + 1 : 0;
                        EdFileWriteInt(length);
                        if (length != 0) {
                            EdFileWrite(name, length);
                        }
                    }
                }
                count = NuGScnNumSpecials(scene);
                EdFileWriteInt(count);
                for (output_index = 0; output_index < count; ++output_index) {
                    NuGScnGetSpecial(&special, scene, output_index);
                    name = NuSpecialGetName(&special);
                    length = strlen(name) + 1;
                    EdFileWriteInt(length);
                    EdFileWrite(name, length);
                }
            }
            EdFileClose();
            return 1;
        }
    }
    return 0;
}
