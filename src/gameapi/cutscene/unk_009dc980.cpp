// from lb1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <float.h>
#include <string.h>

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

struct numtx_s;
typedef struct numtx_s NUMTX;

typedef struct nugscn_s {
    u8 pad00[0x24];
    struct nuinstance_s *instances; // 0x24
    u8 pad28[0x1e8];
} NUGSCN;

struct nugscn_s;

struct nuinstanim_s {
    struct numtx_s mtx; // 0x0
    u8 pad40[0x20];
};

struct nuinstance_s {
    struct numtx_s mtx; // 0x0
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
    struct nuinstanim_s *animation; // 0x48
    u8 pad4c[0x4];
};

struct nuvec_s;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
typedef struct nugscn_s NUGSCN;
typedef struct cut_trigger_set_s CUT_TRIGGER_SET;

typedef struct cut_trigger_entry_s {
    u8 pad00[0x4];
    i32 kind;      // 0x4
    i16 threshold; // 0x8
    u8 pad0a[0x2];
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

struct cut_trigger_set_s {
    // size 0x3c
    CUT_TRIGGER_SET *next;
    u8 pad04[0x4];
    CUT_TRIGGER_FILE *file;    // 0x8
    CUT_TRIGGER_STATE *states; // 0xc
    NUGSCN *scene;             // 0x10
    u8 pad14[0x24];
    u32 flags; // 0x38
};

extern CUT_TRIGGER_SET *lb1_var_00ad74d4;

i32 CutTriggerEntryTestMtx(CUT_TRIGGER_ENTRY *entry, NUMTX *mtx, NUVEC *pos, f32 radius);

i32 CutTriggerEntryTest(CUT_TRIGGER_ENTRY *entry, NUVEC *pos_in, f32 radius);

int CutScriptRun(struct cut_script_s *, char *, struct nugscn_s *, struct cut_trigger_set_s *);
typedef void (*CutScriptRun_fn)(CUT_TRIGGER_SET *set, CUT_TRIGGER_ENTRY *entry, CUT_TRIGGER_STATE *state, i32 on);

i32 CutTriggerHit(NUVEC *pos, f32 radius, i16 amount) {
    for (CUT_TRIGGER_SET *set = lb1_var_00ad74d4; set != NULL; set = set->next) {
        CUT_TRIGGER_FILE *file = set->file;
        NUGSCN *gscene = set->scene;
        if (set->flags & 1) {
            continue;
        }
        for (i32 i = 0; i < file->count; i++) {
            CUT_TRIGGER_ENTRY *entry = &file->entries[i];
            CUT_TRIGGER_STATE *state = &set->states[i];
            if ((state->pulled & 1) || state->state != 0xff) {
                continue;
            }
            switch (entry->kind) {
                case 2:
                    if (entry->scene_instance >= 0) {
                        nuinstance_s *instance = &gscene->instances[entry->scene_instance];
                        if (!(instance->flags & 1)) {
                            break;
                        }
                        if (instance->animation != NULL) {
                            if (CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos, radius) != 0) {
                                state->count += amount;
                                if (state->count >= entry->threshold) {
                                    ((CutScriptRun_fn)CutScriptRun)(set, entry, state, 1);
                                }
                                return 1;
                            }
                        } else if (CutTriggerEntryTestMtx(entry, &instance->mtx, pos, radius) != 0) {
                            state->count += amount;
                            if (state->count >= entry->threshold) {
                                ((CutScriptRun_fn)CutScriptRun)(set, entry, state, 1);
                            }
                            return 1;
                        }
                    } else if (CutTriggerEntryTest(entry, pos, radius) != 0) {
                        state->count += amount;
                        if (state->count >= entry->threshold) {
                            ((CutScriptRun_fn)CutScriptRun)(set, entry, state, 1);
                        }
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}
