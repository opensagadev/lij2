// from lij1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <float.h>
i32 NuStrICmp(const char *a, const char *b);
struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

void lij1_fn_0069fd80(char *name);
extern int NuStrICmp(const char *a, const char *b);
typedef struct numtx_s NUMTX;
struct nugscn_s;

struct nuinstanim_s {
    numtx_s mtx; // 0x0
    u8 pad40[0x20];
};

struct nuinstance_s {
    numtx_s mtx; // 0x0
    u8 pad40[0x4];

    union {
        unsigned int flags; // 0x44, bit 0 = visible

        struct {
            unsigned int visible : 1;            // bit 0
            unsigned int on_screen : 1;          // bit 1
            unsigned int bit2 : 1;               // bit 2
            unsigned int no_visibility_test : 1; // bit 3
        };
    };

    nuinstanim_s *animation; // 0x48
    u8 pad4c[0x4];
};

struct nugscn_s {
    u8 pad00[0x24];
    nuinstance_s *instances; // 0x24
    u8 pad28[0xf0];
};

typedef struct nugscn_s NUGSCN;
typedef struct cut_script_node_s CUT_SCRIPT_NODE;
typedef struct cut_script_s CUT_SCRIPT;

typedef struct cut_trigger_entry_s {
    // size 0x34
    char *name;
    i32 kind; // 0x4
    u8 pad08[0x4];
    u8 flags; // 0xc
    u8 pad0d[0x3];
    f32 radius; // 0x10
    u8 pad14[0x1a];
    i16 scene_instance; // 0x2e
    u8 pad30[0x4];
} CUT_TRIGGER_ENTRY;

typedef struct cut_trigger_file_s {
    u8 pad00[0x8];
    i32 count;                  // 0x8
    CUT_TRIGGER_ENTRY *entries; // 0xc
} CUT_TRIGGER_FILE;

typedef struct cut_trigger_state_s {
    // size 0x4
    i16 count;
    u8 state;  // 0x2
    u8 pulled; // 0x3
} CUT_TRIGGER_STATE;

typedef struct cut_trigger_set_s CUT_TRIGGER_SET;

struct cut_script_node_s {
    // size 0x18
    CUT_SCRIPT_NODE *next;
    u8 pad04[0x4];

    union { // size 0x4
        char *name;
        i32 param;
        u8 bytes[4];
    } a; // 0x08

    union { // size 0x4
        char *name;
        i32 value;
        CUT_SCRIPT_NODE *block;
    } b; // 0x0c

    u8 pad10[0x8];
};

struct cut_script_s {
    // size 0xc
    CUT_SCRIPT *next;
    char *name;             // 0x4
    CUT_SCRIPT_NODE *nodes; // 0x8
};

struct cut_trigger_set_s {
    // size 0x3c
    CUT_TRIGGER_SET *next;
    u8 pad04[0x4];
    CUT_TRIGGER_FILE *file;    // 0x8
    CUT_TRIGGER_STATE *states; // 0xc
    NUGSCN *scene;             // 0x10
    CUT_SCRIPT *scripts;       // 0x14
    u8 pad18[0x20];
    u32 flags; // 0x38
};

struct CsAppCommand;
extern CsAppCommand *g_unk00ad75dc;
extern CUT_TRIGGER_SET *lij1_var_00ad8424;
i32 CutTriggerEntryTestMtx(CUT_TRIGGER_ENTRY *entry, NUMTX *mtx, NUVEC *pos, f32 radius);
i32 CutTriggerEntryTest(CUT_TRIGGER_ENTRY *entry, NUVEC *pos_in, f32 radius);
struct CsNode;

struct CsNode {
    CsNode *next; // 0x0
    u8 pad04[0x4];

    union {
        char *name;
        i8 bytes[2];
        i32 param;
    } a;

    union {
        char *name;
        i32 value;
        CsNode *block;
    } b;

    u8 pad10[0x8];
};

struct CsSet {
    u8 pad00[0x38];
};

struct CsAppCommand {
    char *name;         // 0x0
    void (*fn)(char *); // 0x4
};

void CutScriptExecute(CsNode *node, void *scene, CsSet *set);
int NuStrNICmp(const char *a, const char *b, int n);

i32 CutScriptRun(CUT_SCRIPT *scripts, char *name, NUGSCN *scene, CUT_TRIGGER_SET *set) {
    CsAppCommand *command = g_unk00ad75dc;
    if (NuStrNICmp(name, "Fn", 2) == 0) {
        for (; command != NULL && command->name != NULL; command++) {
            if (NuStrICmp(name + 2, command->name) == 0) {
                lij1_fn_0069fd80(name);
                if (command->fn != NULL) {
                    command->fn(0);
                }
                return 0;
            }
        }
        return 0;
    }
    for (CUT_SCRIPT *script = scripts; script != NULL; script = script->next) {
        if (NuStrICmp(script->name, name) == 0) {
            lij1_fn_0069fd80(name);
            CutScriptExecute((CsNode *)script->nodes, scene, (CsSet *)set);
            return 0;
        }
    }
    lij1_fn_0069fd80(name);
    return 0;
}

void CutTriggerFire(CUT_TRIGGER_SET *set, CUT_TRIGGER_ENTRY *entry, CUT_TRIGGER_STATE *state, i32 on);

void CutTriggerUpdate(NUVEC *pos, f32 radius, i32 include_hidden) {
    for (CUT_TRIGGER_SET *set = lij1_var_00ad8424; set != NULL; set = set->next) {
        CUT_TRIGGER_FILE *file = set->file;
        NUGSCN *gscene = set->scene;
        if (set->flags & 1) {
            continue;
        }
        for (i32 i = 0; i < file->count; i++) {
            CUT_TRIGGER_ENTRY *entry = &file->entries[i];
            CUT_TRIGGER_STATE *state = &set->states[i];
            i32 inside = 0;
            if (state->state == 0xff && (!(state->pulled & 1) || (entry->flags & 4))) {
                switch (entry->kind) {
                    case 0:
                        inside = 1;
                        break;
                    case 1:
                        if ((entry->flags & 8) && include_hidden == 0 && !(state->pulled & 1)) {
                            break;
                        }
                        if (entry->scene_instance >= 0) {
                            nuinstance_s *instance = &gscene->instances[entry->scene_instance];
                            if (!(instance->flags & 1)) {
                                break;
                            }
                            if (instance->animation != NULL) {
                                inside = CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos, radius);
                            } else {
                                inside = CutTriggerEntryTestMtx(entry, &instance->mtx, pos, radius);
                            }
                        } else {
                            inside = CutTriggerEntryTest(entry, pos, radius);
                        }
                        break;
                }
            }
            if (inside) {
                if (!(state->pulled & 1)) {
                    CutTriggerFire(set, entry, state, 1);
                }
            } else if ((state->pulled & 1) && (entry->flags & 4)) {
                CutTriggerFire(set, entry, state, 0);
            }
        }
    }
}
