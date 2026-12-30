// from lb1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <float.h>
#include <string.h>
typedef struct cut_load_focus_target_s CUT_LOAD_FOCUS_TARGET;
typedef struct cut_load_trigger_flag_s CUT_LOAD_TRIGGER_FLAG;

typedef struct nugscn_s {
    u8 pad00[0x20c];
} NUGSCN;

struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
    struct nugscn_s *scene;                   // 0x0
    struct nuspecial_s *special;              // 0x4
    struct NUDISPLAYSPECIAL *display_special; // 0x8
};

struct nuinstance_s {
    u8 pad00[0x44];

    union {
        unsigned int flags; // 0x44, bit 0 = visible

        struct {
            unsigned int visible : 1;            // bit 0
            unsigned int on_screen : 1;          // bit 1
            unsigned int bit2 : 1;               // bit 2
            unsigned int no_visibility_test : 1; // bit 3
        };
    };

    u8 pad48[0x8];
};

struct nuspecial_s {
    u8 pad00[0x40];
    struct nuinstance_s *instance; // 0x40
    char *name;                    // 0x44
    unsigned int flags;            // 0x48
    u8 pad4c[0x4];
};

struct NUDISPLAYSPECIAL {
    u8 pad00[0xb4];
    char *name;         // 0xb4
    unsigned int flags; // 0xb8
    u8 padbc[0x14];
};

i32 NuStrICmp(const char *a, const char *b);

typedef struct cut_load_locator_s {
    u8 pad00[0x58];
    u8 flags;      // 0x58
    u8 type_index; // 0x59
    u8 pad5a[0xa];
} CUT_LOAD_LOCATOR;

typedef void (*GCutsceneCallback)(void *);
typedef struct nugscn_s NUGSCN;

typedef struct cut_load_locator_type_s {
    // size 0xc
    char *name;
    u8 flags; // 0x4
    u8 pad05[0x7];
} CUT_LOAD_LOCATOR_TYPE;

typedef struct cut_load_locator_system_s {
    // size 0xc
    CUT_LOAD_LOCATOR *locators;
    CUT_LOAD_LOCATOR_TYPE *types; // 0x4
    u8 count;                     // 0x8
    u8 pad09[0x3];
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_load_sound_state_s {
    u32 unknown_00[4];
} CUT_LOAD_SOUND_STATE;

typedef struct cut_load_locator_instance_s {
    // size 0x8
    f32 frame;

    union { // size 0x4
        i32 index;
        CUT_LOAD_FOCUS_TARGET *focus;
        CUT_LOAD_SOUND_STATE *sound;
    } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;

typedef struct cut_load_trigger_entry_s {
    // size 0x34
    char *name;
    u8 pad04[0x30];
} CUT_LOAD_TRIGGER_ENTRY;

typedef struct cut_load_trigger_owner_s {
    u8 pad00[0x8];
    i32 count; // 0x8

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRY *entries;
        CUT_LOAD_TRIGGER_FLAG *trigger_states;
    }; // 0xc
} CUT_LOAD_TRIGGER_OWNER;

typedef struct cut_scene_load_s CUT_SCENE_LOAD;

typedef struct cut_load_locator_instance_system_s {
    CUT_LOAD_LOCATOR_INSTANCE *locators;
} CUT_LOAD_LOCATOR_INSTANCE_SYSTEM;

struct nuhspecial_s;

typedef struct cut_load_rigid_s {
    u8 pad00[0x40];
    char *name;             // 0x40
    struct nugscn_s *scene; // 0x44
    void *special;          // 0x48
    u8 pad4c[0x8];

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 pad5b;
} CUT_LOAD_RIGID;

typedef struct cut_load_rigid_system_s {
    CUT_LOAD_RIGID *rigids; // 0x0
    u16 count;              // 0x4
    u8 pad06[0x2];
} CUT_LOAD_RIGID_SYSTEM;

typedef struct cut_load_character_system_s {
    u8 pad00[0x4];
    u16 count; // 0x4
    u8 pad06[0x2];
} CUT_LOAD_CHARACTER_SYSTEM;

typedef struct cut_load_trigger_event_s {
    // size 0xc
    i16 index;
    u8 pad02[0x2];
    char *name; // 0x4
    u8 pad08[0x4];
} CUT_LOAD_TRIGGER_EVENT;

typedef struct cut_load_trigger_system_s {
    i32 count;                      // 0x0
    CUT_LOAD_TRIGGER_EVENT *events; // 0x4
} CUT_LOAD_TRIGGER_SYSTEM;

struct cut_scene_load_s {
    // size 0x5c
    i32 version;
    u8 pad04[0x10];
    CUT_LOAD_RIGID_SYSTEM *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEM *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEM *locator_system;     // 0x1c
    u8 pad20[0x4];
    CUT_LOAD_TRIGGER_SYSTEM *trigger_system; // 0x24
    u8 pad28[0x10];
    u32 flags; // 0x38
    u8 pad3c[0x8];
    struct nugscn_s *scene; // 0x44
    void *extra_scene;      // 0x48
    u8 pad4c[0x10];
};

extern i32 ReleaseLocatorVfxFn;
extern GCutsceneCallback g_cutsceneCallback_ad759c;

static void Unk_006c8d20(...) {
}

static void Unk_006c8d40(...) {
}

extern int NuStrICmp(const char *a, const char *b);

struct cut_load_locator_instance_system_s;
struct cut_load_locator_instance_s;

#define CUTLOC_PERSISTENT                                                                                                                  \
    0x20 /* its debris effect is one instance that follows the locator                                                                     \
            (AddDebrisEffect) */

#define CUTLOCATOR_DEBRIS 0x1 /* a debris effect by name (LookupDebrisEffectPage) */

#define CUTLOCATOR_LOOK_AT 0x8 /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10    /* a visual effect (LookupLocatorVfxFn) */

typedef struct cut_sound_voice_lifecycle_s {
    u8 pad00[0x4];
    f32 first;  // 0x4
    f32 second; // 0x8
    u8 pad0c[0x7c];
} CUT_SOUND_VOICE_LIFECYCLE;

typedef struct cut_sound_owner_lifecycle_s {
    u8 pad00[0xc];
    CUT_SOUND_VOICE_LIFECYCLE **voices; // 0xc
} CUT_SOUND_OWNER_LIFECYCLE;

typedef struct cut_sound_handle_lifecycle_s {
    // size 0x14
    CUT_SOUND_OWNER_LIFECYCLE *owner;
    u8 pad04[0x4];
    i16 active;      // 0x8
    u16 third_voice; // 0xa
    u8 pad0c[0x2];
    u16 first_voice;  // 0xe
    u16 second_voice; // 0x10
    u8 pad12[0x2];
} CUT_SOUND_HANDLE_LIFECYCLE;

void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page);
void DebFreeInstantly(i32 *p);

void CutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance, CUT_LOAD_LOCATOR_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_LOCATOR_INSTANCE *state = &instance->locators[i];
        CUT_LOAD_LOCATOR *locator;
        CUT_LOAD_LOCATOR_TYPE *type;
        state->frame = 0.0f;
        locator = &system->locators[i];
        type = &system->types[locator->type_index];
        if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
            CUT_SOUND_HANDLE_LIFECYCLE *sound = (CUT_SOUND_HANDLE_LIFECYCLE *)state->effect.sound;
            CUT_SOUND_OWNER_LIFECYCLE *owner;
            if (sound->active != 0 && (owner = sound->owner) != NULL) {
                CUT_SOUND_VOICE_LIFECYCLE *voice;
                if (sound->first_voice != 0) {
                    voice = owner->voices[sound->first_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->second_voice != 0) {
                    voice = owner->voices[sound->second_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->third_voice != 0) {
                    voice = owner->voices[sound->third_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
            }
        } else if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
            if ((locator->flags & CUTLOC_PERSISTENT) != 0 && state->effect.index > -1) {
                DebFreeInstantly(&state->effect.index);
            }
        } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
            if ((*(void (*(*))(i32)) & ReleaseLocatorVfxFn) != NULL) {
                (*(void (*(*))(i32)) & ReleaseLocatorVfxFn)(state->effect.index);
            }
            state->effect.index = -1;
            state->frame = 0.0f;
        }
    }
}

void DebFreeInstantly(i32 *handle);

struct RfHandle {
    void *scene;           // 0x0
    void *special;         // 0x4
    void *display_special; // 0x8
};

struct RfRigid {
    u8 pad00[0x40];
    char *name;    // 0x40
    void *scene;   // 0x44
    void *special; // 0x48
    u8 pad4c[0x8];
    i32 locator;      // 0x54
    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 pad5b;
};

struct RfSys {
    RfRigid *rigids; // 0x0
    u16 count;       // 0x4
    u8 pad06[0x2];
};

struct RfLocSys {
    char *locators;
};

struct RfScene {
    u8 pad00[0x14];
    RfSys *rigid_system; // 0x14
    u8 pad18[0x4];
    RfLocSys *locator_system; // 0x1c
};

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused);

static void CutSceneRigidFixUp(RfScene *scene, void *gscene) {
    RfSys *system = scene->rigid_system;
    RfLocSys *locators = scene->locator_system;
    RfHandle handle;
    i32 i;
    if (gscene != 0) {
        for (i = 0; i < system->count; ++i) {
            RfRigid *rigid = &system->rigids[i];
            if (NuSpecialFind((nugscn_s *)gscene, (nuhspecial_s *)&handle, rigid->name, 1) != 0) {
                rigid->flags |= 4;
                rigid->scene = handle.scene;
                if (handle.display_special != 0) {
                    rigid->special = handle.display_special;
                } else {
                    rigid->special = handle.special;
                }
            } else {
                Unk_006c8d40(rigid->name);
            }
            if (rigid->uses_locator != 0 && rigid->locator < 255) {
                rigid->locator_index = (u8)rigid->locator;
                rigid->locator = (i32)(locators->locators + rigid->locator * 0x64);
            } else {
                rigid->locator_index = 255;
            }
        }
    }
}

struct TfEvent {
    i16 index; // 0x0
    u8 pad02[0x2];
    char *name; // 0x4
    u8 pad08[0x4];
};

struct TfSys {
    i32 count;       // 0x0
    TfEvent *events; // 0x4
};

static void CutSceneTriggerFixUp(CUT_SCENE_LOAD *scene, CUT_LOAD_TRIGGER_OWNER *owner) {
    CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
    i32 i;
    i32 j;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
        for (j = 0; j < owner->count; ++j) {
            event->index = -1;
            if (NuStrICmp(event->name, owner->entries[j].name) == 0) {
                event->index = (i16)j;
                break;
            }
        }
        if (event->index == -1) {
            Unk_006c8d20(event->name);
        }
    }
}

struct CutFixView {
    i32 version; // 0x0
    u8 pad04[0x10];
    void *rigid_system;     // 0x14
    void *character_system; // 0x18
    void *locator_system;   // 0x1c
    u8 pad20[0x4];
    TfSys *trigger_system; // 0x24
    u8 pad28[0x1c];
    void *scene;       // 0x44
    void *extra_scene; // 0x48
};

void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page) {
    CutFixView *scene = (CutFixView *)asset;
    if (scene != 0) {
        if (scene->version >= 2) {
            scene->scene = gscene;
            scene->extra_scene = extra_scene;
        }
        if (scene->rigid_system != 0) {
            CutSceneRigidFixUp((RfScene *)scene, gscene);
        }
        if (scene->character_system != 0) {
            if (g_cutsceneCallback_ad759c != 0) {
                g_cutsceneCallback_ad759c(scene);
            }
        }
        if (scene->locator_system != 0) {
            CutSceneLocatorFixUp((cut_scene_load_s *)scene, page);
        }
        if (scene->trigger_system != 0 && extra_scene != NULL) {
            CutSceneTriggerFixUp((CUT_SCENE_LOAD *)scene, (CUT_LOAD_TRIGGER_OWNER *)extra_scene);
        }
    }
}
