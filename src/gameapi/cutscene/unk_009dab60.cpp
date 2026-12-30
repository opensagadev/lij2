// from lb1 gameapi/cutscene/gcutscn.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <float.h>
#include <string.h>

typedef struct nugscn_s {
    u8 pad00[0x1d4];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCN;

struct nugscn_s;
i32 NuStrLen(const char *str);
i32 NuStrCpy(char *dst, const char *src);

typedef struct cut_load_locator_s {
    u8 pad00[0x50];
    struct NUANIMDATA2_SKELETAL *animation; // 0x50
    u8 pad54[0x4];
    u8 flags; // 0x58
    u8 pad59[0xb];
} CUT_LOAD_LOCATOR;

typedef struct NUANIMDATA2 {
    u8 pad00[0x14];
} NUANIMDATA2;

typedef struct NUANIMDATA2_SKELETAL {
    u8 pad00[0x18];
} NUANIMDATA2_SKELETAL;

typedef struct ANI3_HEADER {
    u8 pad00[0x3c];
} ANI3_HEADER;

typedef struct nugscn_s NUGSCN;

typedef struct state_anim_s {
    // size 0xc
    u16 count;
    u8 pad02[0xa];
} STATE_ANIM;

typedef struct cut_load_bounds_s {
    u8 pad00[0x18];
} CUT_LOAD_BOUNDS;

struct cut_load_character_s {
    u8 pad00[0x40];
    char *name;                             // 0x40
    struct NUANIMDATA2_SKELETAL *animation; // 0x44
    struct ANI3_HEADER *face_animation;     // 0x48
    struct NUANIMDATA2 *extra_animation;    // 0x4c
    u8 pad50[0x4];

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    u8 pad58[0x4];
    u8 flags; // 0x5c
    u8 pad5d[0x7];
};

typedef struct cut_load_character_s CUT_LOAD_CHARACTER;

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
    u8 type_count;                // 0x9
    u8 pad0a[0x2];
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_scene_load_s CUT_SCENE_LOAD;

typedef struct cut_load_rigid_s {
    u8 pad00[0x40];
    char *name;             // 0x40
    struct nugscn_s *scene; // 0x44
    u8 pad48[0x4];
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIM *state_animation;            // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    u8 flags; // 0x58
    u8 pad59[0x3];
} CUT_LOAD_RIGID;

typedef struct cut_load_rigid_system_s {
    CUT_LOAD_RIGID *rigids; // 0x0
    u16 count;              // 0x4
    u8 pad06[0x2];
} CUT_LOAD_RIGID_SYSTEM;

typedef struct cut_load_character_system_s {
    CUT_LOAD_CHARACTER *characters; // 0x0
    u16 count;                      // 0x4
    u8 pad06[0x2];
} CUT_LOAD_CHARACTER_SYSTEM;

typedef struct cut_load_camera_s {
    u8 pad00[0x40];
    u8 flags; // 0x40
    u8 pad41[0xf];
} CUT_LOAD_CAMERA;

typedef struct cut_load_camera_system_s {
    // size 0x24
    i32 count;
    CUT_LOAD_CAMERA *cameras;    // 0x4
    void *animation;             // 0x8
    STATE_ANIM *state_animation; // 0xc
    u8 pad10[0xc];
    void *focus_animation;             // 0x1c
    STATE_ANIM *focus_state_animation; // 0x20
} CUT_LOAD_CAMERA_SYSTEM;

typedef struct cut_load_trigger_event_s {
    u8 pad00[0x4];
    char *name;                  // 0x4
    STATE_ANIM *state_animation; // 0x8
} CUT_LOAD_TRIGGER_EVENT;

typedef struct cut_load_trigger_system_s {
    i32 count;                      // 0x0
    CUT_LOAD_TRIGGER_EVENT *events; // 0x4
} CUT_LOAD_TRIGGER_SYSTEM;

struct cut_scene_load_s {
    // size 0x5c
    i32 version;
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings;                               // 0xc
    CUT_LOAD_CAMERA_SYSTEM *camera_system;       // 0x10
    CUT_LOAD_RIGID_SYSTEM *rigid_system;         // 0x14
    CUT_LOAD_CHARACTER_SYSTEM *character_system; // 0x18
    CUT_LOAD_LOCATOR_SYSTEM *locator_system;     // 0x1c
    CUT_LOAD_BOUNDS *bounds;                     // 0x20
    CUT_LOAD_TRIGGER_SYSTEM *trigger_system;     // 0x24
    i32 relocation_delta;                        // 0x28
    char *filename;                              // 0x2c
    void *stream_buffer_0;                       // 0x30
    void *stream_buffer_1;                       // 0x34
    u32 flags;                                   // 0x38
    i32 stream_buffer_size;                      // 0x3c
    u8 pad40[0x4];
    struct nugscn_s *scene; // 0x44
    u8 pad48[0x4];
    u32 stream_buffer_offset;                                    // 0x4c
    struct cut_load_character_animation_s *character_animations; // 0x50
    u8 pad54[0x4];
    i32 loaded_size; // 0x58
};

typedef struct cut_load_character_animation_s {
    u8 pad00[0x4];
    void *animation; // 0x4
    u8 pad08[0x8];
} CUT_LOAD_CHARACTER_ANIMATION;

extern i32 g_unk00ed33a0;

static void Unk_006c8d20(...) {
}

void CutSceneRemapFocus(CUT_SCENE_LOAD *scene, VARIPTR *buffer);

struct cut_load_character_animation_s;
struct ANI3_HEADER;
struct CutLocAnim;

struct CutLocEntry {
    u8 pad00[0x50];
    CutLocAnim *animation; // 0x50
    u8 pad54[0x10];
};

struct CutLocType {
    char *name; // 0x0
    u8 pad04[0x8];
};

struct CutLocSys {
    CutLocEntry *locators; // 0x0
    CutLocType *types;     // 0x4
    u8 count;              // 0x8
    u8 type_count;         // 0x9
    u8 pad0a[0x2];
};

struct CutLocScene {
    u8 pad00[0xc];
    char *strings; // 0xc
    u8 pad10[0xc];
    CutLocSys *locator_system; // 0x1c
};

struct AnimFixHdr0072c390 *lb1_fn_0072c390(struct AnimFixHdr0072c390 *data, u32 delta, i32 external_delta, u32 flags);

struct CutSceneFixView {
    i32 version;      // 0x0
    i32 string_delta; // 0x4
    u8 pad08[0x4];
    char *strings;          // 0xc
    void *camera_system;    // 0x10
    void *rigid_system;     // 0x14
    void *character_system; // 0x18
    void *locator_system;   // 0x1c
    char *bounds;           // 0x20
    void *trigger_system;   // 0x24
};

struct CutCamFixState;
struct CutCamFixAnim;

struct CutCamFixSys {
    u8 pad00[0x4];
    void *cameras;                   // 0x4
    CutCamFixAnim *animation;        // 0x8
    CutCamFixState *state_animation; // 0xc
    u8 pad10[0xc];
    CutCamFixAnim *focus_animation;        // 0x1c
    CutCamFixState *focus_state_animation; // 0x20
};

STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta);

static void CutCameraFixPtrs(CutSceneFixView *scene, i32 string_delta, i32 relocation_delta, i32 mode);

static void CutCameraFixPtrs(CutSceneFixView *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CutCamFixSys *system;
    if (scene->camera_system != NULL) {
        system = (CutCamFixSys *)((u32)scene->camera_system + string_delta);
        scene->camera_system = system;
        system->cameras = system->cameras ? (void *)((u32)system->cameras + string_delta) : NULL;
        if (relocation_delta != 0) {
            if ((scene->version & 0xff) >= 5) {
                if (system->focus_animation != NULL) {
                    system->focus_animation =
                        (CutCamFixAnim *)lb1_fn_0072c390((struct AnimFixHdr0072c390 *)system->focus_animation, relocation_delta, mode, 0);
                }
                system->focus_state_animation =
                    (CutCamFixState *)StateAnimFixPtrs((STATE_ANIM *)system->focus_state_animation, relocation_delta);
            }
            if (system->animation != NULL) {
                system->animation =
                    (CutCamFixAnim *)lb1_fn_0072c390((struct AnimFixHdr0072c390 *)system->animation, relocation_delta, mode, 0);
            }
            system->state_animation = (CutCamFixState *)StateAnimFixPtrs((STATE_ANIM *)system->state_animation, relocation_delta);
        }
    }
}

static void CutLocatorFixPtrs(CutLocScene *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CutLocSys *system;
    i32 i;
    u32 old = (u32)scene->locator_system;
    if (old != 0) {
        system = (CutLocSys *)(old + string_delta);
        scene->locator_system = system;
        system->locators = system->locators ? (CutLocEntry *)((u32)system->locators + string_delta) : 0;
        if (system->locators != 0 && relocation_delta != 0) {
            for (i = 0; i < system->count; ++i) {
                CutLocEntry *locator = &system->locators[i];
                if (locator->animation != 0) {
                    locator->animation =
                        (CutLocAnim *)lb1_fn_0072c390((struct AnimFixHdr0072c390 *)locator->animation, relocation_delta, mode, 0);
                }
            }
        }
        system->types = system->types ? (CutLocType *)((u32)system->types + string_delta) : 0;
        if (system->types != 0) {
            for (i = 0; i < system->type_count; ++i) {
                CutLocType *type = &system->types[i];
                if (type->name != 0) {
                    if (mode == 0) {
                        type->name = scene->strings + (u32)type->name - 1;
                    } else {
                        type->name = (char *)((u32)type->name + string_delta);
                    }
                }
            }
        }
    }
}

static void CutRigidFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CUT_LOAD_RIGID_SYSTEM *system;
    i32 i;
    if (scene->rigid_system != NULL) {
        system = (CUT_LOAD_RIGID_SYSTEM *)((u32)scene->rigid_system + string_delta);
        scene->rigid_system = system;
        system->rigids = system->rigids ? (CUT_LOAD_RIGID *)((u32)system->rigids + string_delta) : NULL;
        if (system->rigids != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_RIGID *rigid = &system->rigids[i];
                if (rigid->name != NULL) {
                    rigid->name = mode == 0 ? scene->strings + (u32)rigid->name - 1 : (char *)((u32)rigid->name + string_delta);
                }
                if (relocation_delta != 0) {
                    if (rigid->animation != NULL) {
                        rigid->animation = (NUANIMDATA2_SKELETAL *)lb1_fn_0072c390((struct AnimFixHdr0072c390 *)rigid->animation,
                                                                                   relocation_delta, mode, 0);
                    }
                    rigid->state_animation = StateAnimFixPtrs(rigid->state_animation, relocation_delta);
                }
            }
        }
    }
}

static void CutCharacterFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CUT_LOAD_CHARACTER_SYSTEM *system;
    i32 i;
    if (scene->character_system != NULL) {
        system = (CUT_LOAD_CHARACTER_SYSTEM *)((u32)scene->character_system + string_delta);
        scene->character_system = system;
        system->characters = system->characters ? (CUT_LOAD_CHARACTER *)((u32)system->characters + string_delta) : NULL;
        if (system->characters != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_CHARACTER *character = &system->characters[i];
                if (character->name != NULL) {
                    if (mode == 0) {
                        character->name = scene->strings + (u32)character->name - 1;
                    } else {
                        character->name = (char *)((u32)character->name + string_delta);
                    }
                }
                if (relocation_delta != 0) {
                    if (character->animation != NULL) {
                        character->animation = (NUANIMDATA2_SKELETAL *)lb1_fn_0072c390((struct AnimFixHdr0072c390 *)character->animation,
                                                                                       relocation_delta, mode, 0);
                    }
                    if (character->face_animation != NULL) {
                        character->face_animation = (ANI3_HEADER *)lb1_fn_0072c390((struct AnimFixHdr0072c390 *)character->face_animation,
                                                                                   relocation_delta, mode, 0);
                    }
                    if (character->extra_animation != NULL) {
                        character->extra_animation = (NUANIMDATA2 *)lb1_fn_0072c390((struct AnimFixHdr0072c390 *)character->extra_animation,
                                                                                    relocation_delta, mode, 0);
                    }
                }
            }
        }
        if ((scene->version & 0xff) >= 4) {
            scene->character_animations =
                scene->character_animations ? (CUT_LOAD_CHARACTER_ANIMATION *)((u32)scene->character_animations + string_delta) : NULL;
            if (system->characters != NULL && scene->character_animations != NULL) {
                for (i = 0; i < system->count; ++i) {
                    if (scene->character_animations[i].animation != NULL) {
                        scene->character_animations[i].animation = (CutLocAnim *)lb1_fn_0072c390(
                            (struct AnimFixHdr0072c390 *)scene->character_animations[i].animation, relocation_delta, mode, 0);
                    }
                }
            }
        }
    }
}

static void CutTriggerFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta) {
    CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
    i32 i;
    if (system != NULL) {
        system = (CUT_LOAD_TRIGGER_SYSTEM *)((u32)system + string_delta);
        scene->trigger_system = system;
        system->events = system->events ? (CUT_LOAD_TRIGGER_EVENT *)((u32)system->events + string_delta) : NULL;
        if (system->events != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
                event->name = event->name ? (char *)((u32)event->name + string_delta) : NULL;
                event->state_animation = StateAnimFixPtrs(event->state_animation, string_delta);
            }
        }
    }
}

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
extern "C" int NuFileExtConvert(char *dest, char *path, int size);
bool IsUnk0094c0bbSet(void);

void NuStrSubstituteString(char *dst, char *src, char *search, char *replacement);

static void NuGCutSceneFixPtrs(CutSceneFixView *scene, i32 relocation_delta, i32 mode) {
    scene->strings = scene->strings ? (char *)((u32)scene->strings + scene->string_delta) : 0;
    if (scene->camera_system != 0) {
        CutCameraFixPtrs(scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->locator_system != 0) {
        CutLocatorFixPtrs((CutLocScene *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->rigid_system != 0) {
        CutRigidFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->character_system != 0) {
        CutCharacterFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->trigger_system != 0) {
        CutTriggerFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta);
    }
    scene->bounds = scene->bounds ? (char *)((u32)scene->bounds + scene->string_delta) : 0;
}

void *FUN_009dac10(char *path, VARIPTR *buffer, VARIPTR *end, i32 no_stream_buffers) {
    char filename[1024];
    i32 capacity = end->addr - buffer->addr;
    i32 size;
    CUT_SCENE_LOAD *scene;
    u32 addr;

    NuFileExtConvert(filename, path, 1024);
    buffer->addr = (buffer->addr + 15) & ~15;
    size = NuFileLoadBuffer(filename, buffer->void_ptr, capacity);
    // The original tests all of eax: this TU saw an int return.
    if (!((i32(*)(void))IsUnk0094c0bbSet)() && size == 0) {
        NuStrSubstituteString(filename, filename, "_lr", "");
        size = NuFileLoadBuffer(filename, buffer->void_ptr, capacity);
    }
    if (size == 0) {
        return NULL;
    }
    scene = (CUT_SCENE_LOAD *)buffer->void_ptr;
    if (scene->version >= 10) {
        if ((scene->version & 0xff) <= 7) {
            *(f32 *)((u8 *)scene + 0x5c) = 0.0f;
        }
        scene->loaded_size = size;
        scene->string_delta = (i32)scene - scene->string_delta;
        scene->relocation_delta = (i32)scene - scene->relocation_delta;
        if ((scene->flags & 8) == 0) {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, scene->relocation_delta, 0);
            if ((scene->flags & 1) != 0 && no_stream_buffers == 0) {
                addr = scene->stream_buffer_offset + buffer->addr;
                scene->stream_buffer_0 = (void *)((addr + 15) & ~15);
                addr = ((addr + 15) & ~15) + scene->stream_buffer_size + 0x400;
                if (g_unk00ed33a0 == 0) {
                    addr += 15;
                    scene->stream_buffer_1 = (void *)(addr & ~15);
                    addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
                }
                buffer->addr = addr;
                i32 length = NuStrLen(path);
                char *name = (char *)buffer->void_ptr;
                buffer->addr += length + 4;
                NuStrCpy(name, path);
                scene->filename = name;
            } else {
                buffer->addr += size;
            }
        } else {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, 0, 0);
            buffer->addr += size;
        }
        CutSceneRemapFocus(scene, buffer);
        if (buffer->addr >= end->addr) {
            Unk_006c8d20(path, buffer->addr - end->addr);
        }
    } else {
        i32 relocation_delta;
        if (scene->version > 2) {
            Unk_006c8d20(path, scene->version);
        }
        scene->string_delta = (i32)scene - scene->string_delta;
        if (scene->version >= 2) {
            relocation_delta = scene->relocation_delta = (i32)scene - scene->relocation_delta;
        } else {
            relocation_delta = scene->string_delta;
        }
        if (scene->version >= 2 && (scene->flags & 8) != 0) {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, 0, 0);
            buffer->addr += size;
        } else {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, relocation_delta, 0);
            if (scene->version >= 2 && (scene->flags & 1) != 0 && no_stream_buffers == 0) {
                void *animation = NULL;
                if (scene->camera_system != NULL && scene->camera_system->animation != NULL) {
                    animation = scene->camera_system->animation;
                } else if (scene->rigid_system != NULL && scene->rigid_system->rigids->animation != NULL) {
                    animation = scene->rigid_system->rigids->animation;
                } else if (scene->character_system != NULL && scene->character_system->characters->animation != NULL) {
                    animation = scene->character_system->characters->animation;
                } else if (scene->character_system != NULL && scene->character_system->characters->face_animation != NULL) {
                    animation = scene->character_system->characters->face_animation;
                }
                if (scene->stream_buffer_offset != 0) {
                    animation = (void *)(buffer->addr + scene->stream_buffer_offset);
                }
                addr = (u32)animation + 15;
                scene->stream_buffer_0 = (void *)(addr & ~15);
                addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
                if (g_unk00ed33a0 == 0) {
                    addr += 15;
                    scene->stream_buffer_1 = (void *)(addr & ~15);
                    addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
                }
                buffer->addr = addr;
                i32 length = NuStrLen(path);
                char *name = (char *)buffer->void_ptr;
                buffer->addr += length + 4;
                NuStrCpy(name, path);
                scene->filename = name;
            } else {
                buffer->addr += size;
            }
        }
        if (buffer->addr > end->addr) {
            Unk_006c8d20(path, buffer->addr - end->addr);
        }
    }
    return scene;
}
