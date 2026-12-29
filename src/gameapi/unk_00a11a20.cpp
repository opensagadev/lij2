// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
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

typedef struct numtx_s NUMTX;
extern f32 panelglobaltime;
extern f32 globaltime;

typedef struct debris_info_s {
    u8 pad00[0x12];
    u8 cutscene_only; // 0x12
    u8 pad13[0x19];
    i8 generator_type; // 0x2c
    u8 pad2d;
    i8 particle_type; // 0x2e
    u8 pad2f[0x9];
    f32 clip_extent; // 0x38
    f32 sound_range; // 0x3c
    u8 pad40[0x4];
    f32 camera_cutoff_radius; // 0x44
    u8 pad48[0xf8];
    f32 particle_parameter_a; // 0x140
    f32 particle_parameter_b; // 0x144
    u8 pad148[0x160];
    struct debris_part_header_s *native_data; // 0x2a8
    f32 last_render_time;                     // 0x2ac
    u8 pad2b0[0x43];
    u8 use_explicit_clip_box; // 0x2f3
    u8 pad2f4[0x4];
    NUVEC particle_box; // 0x2f8
    u8 pad304[0xcc];
    i16 particle_keys[8]; // 0x3d0
    u8 pad3e0[0x32];
    i8 camera_facing; // 0x412
    u8 pad413[0x15];
} DEBRIS_INFO;

typedef struct debris_key_s DEBRISKEY;

struct debris_key_s {
    u8 pad00[0x28];
    // size 0x330
    NUMTX clip_matrix;
    NUMTX effect_orientation; // 0x68
    u8 pada8[0x18];
    NUMTX particle_orientation; // 0xc0
    u8 pad100[0x90];
    NUVEC position; // 0x190
    u8 pad19c[0x30];
    DEBRISKEY *next; // 0x1cc
    u8 pad1d0[0x104];
    i32 trigger_second; // 0x2d4
    u8 pad2d8[0x1e];
    u8 visible; // 0x2f6
    u8 pad2f7[0xb];
    i16 portal_room; // 0x302
    u8 pad304[0x3];
    u8 draw_enabled; // 0x307
    u8 pad308[0x2];
    u8 custom_facing; // 0x30a
    u8 pad30b;
    struct NUGSCN_s *gscene; // 0x30c

    union { // size 0x4
        f32 orientation_dirty;
        f32 clip_radius;
    }; // 0x300

    NUVEC clip_min;      // 0x314
    NUVEC clip_max;      // 0x320
    f32 cutoff_distance; // 0x32c
    u8 pad330[0x10];
};

extern struct debris_key_s *debkeydata;
extern i32 debinf_count;

static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

struct DdChunk {
    // size 0x64
    void *particle_chunk;
    struct DdEffect *effect;  // 0x4
    DEBRISKEY *key;           // 0x8
    NUMTX effect_orientation; // 0xc
    NUVEC position;           // 0x4c
    u8 pad58[0x4];
    DdChunk *next; // 0x5c
    u8 pad60[0x4];
};

struct DdEffect {
    u8 pad00[0x11];
    u8 cutscene_only; // 0x11
    u8 pad12[0x1a];
    u8 generator_type; // 0x2c
    u8 pad2d;
    i8 particle_type; // 0x2e
    u8 pad2f[0x9];
    f32 clip_extent; // 0x38
    f32 sound_range; // 0x3c
    u8 pad40[0x4];
    f32 camera_cutoff_radius; // 0x44
    u8 pad48[0x100];
    f32 particle_parameter_a; // 0x148
    f32 particle_parameter_b; // 0x14c
    u8 pad150[0x160];
    void *native_data;    // 0x2b0
    f32 last_render_time; // 0x2b4
    u8 pad2b8[0x43];
    u8 use_explicit_clip_box; // 0x2fb
    u8 pad2fc[0x4];
    NUVEC particle_box; // 0x300
    u8 pad30c[0xcc];
    i16 particle_keys[8]; // 0x3d8
    u8 pad3e8[0x32];
    u8 camera_facing; // 0x41a
    u8 pad41b;
};

struct DdMaterial {
    u8 pad00[0x74];
    i16 texture_id; // 0x74
};

extern i32 debris_suspended;
extern DdMaterial *DebMat[];
extern i16 debris_rt;
extern DdChunk *ParticleChunkRenderStack[];
extern i32 DebrisCutSceneMode;
extern i32 DebrisSuspendDrawObjectSwitch;
extern i32 freeDmaDebType;
extern i32 EDPP_MAX_DMADEBTYPES;
extern i32 *edbits_editor_enabled;
extern i32 edbits_editmode;
extern i32 g_renderingDebris;
extern f32 debris_render_scale;
extern f32 debris_render_panel_time;
extern f32 debris_render_global_time;
extern NUMTX xzfacingmtx;
void DebrisFreeOldestDmaDebTypeTable(void);
void FUN_00a10e60(DdEffect *effect);
void DebrisDrawCalculateClipBoxes(debris_info_s *, debris_key_s *);
i32 NuPortalClipTest(struct NUGSCN_s *, NUVEC *, f32, i16);
i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);
void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);
extern "C" void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
extern "C" NUMTX *NuCameraGetMtx(void);
void FUN_005e6c20(NUMTX *);
void NuMtxPreScaleX(NUMTX *matrix, f32 scale_x);
void FUN_006fce70(void *, void *, DdMaterial *, f32, NUMTX *, i32, f32, f32, f32, f32);
void NuRndrSetDebBox(NUVEC *);

void NuTimeBarSlotBegin(int, int, int);
typedef void (*NuTimeBarSlotBegin_fn)(i32 bar, i32 slot, const char *name);

i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
f32 CameraEmitterDistance(NUVEC *pos);

void DebrisDraw(i32 unused, i32 pass) {
    NUVEC minimum;
    NUVEC maximum;
    DdChunk *chunk;
    NUMTX matrix;
    NUVEC position;
    i32 visible;
    // Not steering: the Mac build (GCC) also stores and reloads `pass` here.
    i32 saved_pass = pass;
    i32 drawn = 0;
    if (debris_suspended != 0) {
        return;
    }
    if (pass == 4) {
        pass = saved_pass;
    }
    ((NuTimeBarSlotBegin_fn)NuTimeBarSlotBegin)(0, 12, "deb");
    DebMat[7]->texture_id = debris_rt;
    chunk = ParticleChunkRenderStack[pass];
    while (chunk != NULL) {
        if (chunk->particle_chunk != NULL) {
            DdEffect *effect;
            DEBRISKEY *key;
            f32 render_time;
            effect = chunk->effect;
            key = chunk->key;
            if (DebrisCutSceneMode != 0 && effect->cutscene_only != 0) {
                chunk = chunk->next;
                continue;
            }
            if (DebrisSuspendDrawObjectSwitch != -1 && key != NULL && key->trigger_second == DebrisSuspendDrawObjectSwitch) {
                chunk = chunk->next;
                continue;
            }
            if (effect->native_data == NULL) {
                if (freeDmaDebType == EDPP_MAX_DMADEBTYPES) {
                    DebrisFreeOldestDmaDebTypeTable();
                }
                FUN_00a10e60(effect);
            }
            if (effect->native_data != NULL) {
                visible = 1;
                if (key != NULL) {
                    i32 assigned = 0;
                    i32 i;
                    for (i = 0; i < 8; ++i) {
                        if (effect->particle_keys[i] != -1 && &debkeydata[effect->particle_keys[i]] == key) {
                            assigned = 1;
                            break;
                        }
                    }
                    if (!assigned && effect->sound_range > 0.0f && effect->use_explicit_clip_box == 0 &&
                        key->cutoff_distance > effect->sound_range) {
                        visible = 0;
                    }
                    if (key->draw_enabled == 0) {
                        visible = 0;
                    }
                    if (pass != 4 && visible && effect->generator_type == 0 && effect->use_explicit_clip_box == 0 && !assigned) {
                        if (key->clip_radius == 0.0f || *edbits_editor_enabled != 0) {
                            DebrisDrawCalculateClipBoxes((debris_info_s *)effect, key);
                        }
                        if (edbits_editmode == 0 && key->gscene != NULL && key->portal_room != -1) {
                            if (NuPortalClipTest(key->gscene, &key->position, key->clip_radius, key->portal_room) == 0) {
                                visible = 0;
                            }
                        }
                        minimum = key->clip_min;
                        maximum = key->clip_max;
                        if (NuCameraClipTestExtents(&minimum, &maximum, &key->clip_matrix, 0.0f, 0) == 0) {
                            visible = 0;
                        }
                    }
                    if (visible) {
                        NuMtxCopyInline((f32 *)&matrix, (f32 *)&key->effect_orientation);
                        position.x = key->position.x;
                        position.y = key->position.y;
                        position.z = key->position.z;
                    }
                } else {
                    if (effect->sound_range > 0.0f && effect->use_explicit_clip_box == 0 &&
                        CameraEmitterDistance(&chunk->position) > effect->sound_range) {
                        visible = 0;
                    }
                    if (visible) {
                        matrix = chunk->effect_orientation;
                        position.x = chunk->position.x;
                        position.y = chunk->position.y;
                        position.z = chunk->position.z;
                    }
                }
                if (visible) {
                    drawn = 1;
                    NuMtxTranslate(&matrix, &position);
                    if (pass == 4) {
                        NuMtxMulVU0(&matrix, &matrix, NuCameraGetMtx());
                        render_time = debris_render_global_time;
                        effect->last_render_time = globaltime;
                    } else {
                        render_time = debris_render_panel_time;
                        effect->last_render_time = panelglobaltime;
                    }
                    if (key != NULL && key->custom_facing != 0) {
                        FUN_005e6c20(&key->particle_orientation);
                    } else if (effect->camera_facing != 0) {
                        FUN_005e6c20(&xzfacingmtx);
                    } else {
                        FUN_005e6c20(NULL);
                    }
                    NuMtxPreScaleX(&matrix, debris_render_scale);
                    if (effect->particle_type == 7) {
                        FUN_006fce70(chunk->particle_chunk, chunk->effect->native_data, DebMat[chunk->effect->particle_type], render_time,
                                     &matrix, 4, effect->particle_parameter_a, effect->particle_parameter_b, effect->clip_extent,
                                     effect->camera_cutoff_radius);
                    } else if (effect->use_explicit_clip_box != 0) {
                        NuRndrSetDebBox(&effect->particle_box);
                        FUN_006fce70(chunk->particle_chunk, chunk->effect->native_data, DebMat[chunk->effect->particle_type], render_time,
                                     &matrix, 6, effect->particle_parameter_a, effect->particle_parameter_b, effect->clip_extent,
                                     effect->camera_cutoff_radius);
                    } else {
                        FUN_006fce70(chunk->particle_chunk, chunk->effect->native_data, DebMat[chunk->effect->particle_type], render_time,
                                     &matrix, 0, effect->particle_parameter_a, effect->particle_parameter_b, effect->clip_extent,
                                     effect->camera_cutoff_radius);
                    }
                }
            }
        }
        chunk = chunk->next;
    }
    if (drawn != 0) {
        g_renderingDebris = g_renderingDebris == 0;
    }
    NuTimeBarSlotEnd(0, 12);
}

extern i32 debris_suspended, globalframes;
extern i32 g_unk00932180, freeDmaDebType, g_unk00a23ff8, debinf_count;
