// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct nuvec_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    u8 pad_z[0x14];
    f32 z; // 0x8
} NUVEC;

extern i32 g_unk01067d1c[8];
extern i32 g_unk010937c8[8];
typedef struct debris_key_s DEBRISKEY;

struct debris_key_s {
    u8 pad00[0x182 - 0x0];
    i16 effect_index;
    u8 pad184[0x190 - 0x184];
    NUVEC position;
    u8 pad19c[0x1d0 - 0x19c];
    i16 emitter_rotation_x;
    // 0x1d0
    i16 emitter_rotation_y;
    u8 pad1d4[0x1da - 0x1d4];
    u8 orientation_flags;
    u8 pad1db[0x2d8 - 0x1db];
    f32 switch_variable;
    u8 pad2dc[0x300 - 0x2dc];
    i16 render_group;
    u8 pad302[0x309 - 0x302];
    u8 runtime_created;
    u8 pad30a[0x340 - 0x30a];
};

typedef struct edpp_particle_s {
    // size 0x58
    u8 pad_position[0x4];
    NUVEC position;
    u8 pad0c[0x4];
    // 0xc
    i32 instance_id;
    i32 effect_index;
    // 0x10
    i16 rotation_z;
    // 0x14
    i16 rotation_y;
    i16 emitter_rotation_z;
    // 0x20
    i16 emitter_rotation_y;
    // 0x22
    i16 emitter_rotation_x;
    u8 pad26[0x28 - 0x26];
    f32 start_offset;
    u8 pad2c[0x34 - 0x2c];
    // 0x2c
    i32 switch_type;
    // 0x3c
    u8 pad_switch_id[0xc];
    i32 switch_id;
    // 0x40
    f32 switch_variable;
    // 0x44
    i16 reflection_rotation_z;
    u8 pad42[0x44 - 0x42];
    // 0x4a
    f32 reflection_offset;
    // 0x4c
    f32 reflection_bounce;
    // 0x48
    i16 reflection_rotation_y;
    u8 pad4e[0x51 - 0x4e];
    i8 page;
    u8 pad52[0x54 - 0x52];
    // 0x50
    i16 render_group;
    u8 pad56[0x5a - 0x56];
    // 0x59
    i8 detail_levels;
    // 0x5a
    i8 facing_mode;
    // 0x5b
    i16 facing_rotation_x;
    // 0x5c
    i16 facing_rotation_y;
    // 0x28
    char name[16]; // 0x5e
} EDPP_PARTICLE;

void DebrisSetRoomID(i32, struct NUGSCN_s *);
extern "C" struct NUGSCN_s *EdppPageScenes[8];
void DebrisSetFacing(i32, u8, i16, i16);
void DebrisReflectionOrientation(i32, i16, i16, f32, f32);
void DebrisSetTrigger(i32, i32, i32, f32);
void DebrisStartOffsetEx(struct debris_key_s *, f32);
void DebrisEmitterOrientation(i32, i16, i16, i16);
void DebrisOrientation(i32, i16, i16);
extern struct debris_key_s *debkeydata;
void AddDebrisEffect(i32 *, i32, f32, f32, f32);
extern int freeDmaDebType;
extern struct debris_info_s *debtab[];
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z);

struct DebEffectView {
    u8 pad00[0x2f3];
};

extern NUVEC *g_cameraEmitterPos;
extern "C" f32 FUN_0099f140(NUVEC *v0, NUVEC *v1, NUVEC *d);
void DebFree(i32 *handle);

int LookupDebrisEffect(char *);
typedef i32 (*LookupDebrisEffect_fn)(char *name, i8 page, i32 ignore);

struct DebKeyView {
    u8 pad00[0x2d0];
    i32 switch_type;     // 0x2d0
    i32 switch_id;       // 0x2d4
    f32 switch_variable; // 0x2d8
    i16 refl_z;          // 0x2dc
    i16 refl_y;          // 0x2de
    f32 refl_offset;     // 0x2e0
    f32 refl_bounce;     // 0x2e4
    u8 pad2e8[0x58];
};

static __forceinline void DebSetTriggerInline(i32 id, i32 type, i32 switch_id, f32 variable) {
    if (id != -1) {
        ((DebKeyView *)debkeydata)[id].switch_type = type;
        ((DebKeyView *)debkeydata)[id].switch_id = switch_id;
        ((DebKeyView *)debkeydata)[id].switch_variable = variable;
    }
}

static __forceinline void DebReflectionInline(i32 id, i16 z, i16 y, f32 offset, f32 bounce) {
    if (id != -1) {
        ((DebKeyView *)debkeydata)[id].refl_z = z;
        ((DebKeyView *)debkeydata)[id].refl_y = y;
        ((DebKeyView *)debkeydata)[id].refl_offset = offset;
        ((DebKeyView *)debkeydata)[id].refl_bounce = bounce;
    }
}

void FUN_00a30d40(void) {
    for (i32 i = 0; i < 512; i++) {
        if (((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id == -1) {
            continue;
        }
        ((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id = -1;
        ((EDPP_PARTICLE *)&freeDmaDebType)[i].effect_index =
            ((LookupDebrisEffect_fn)LookupDebrisEffect)(((EDPP_PARTICLE *)&freeDmaDebType)[i].name, 0, 0);
        AddDebrisEffect(&((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[i].effect_index,
                        ((EDPP_PARTICLE *)&freeDmaDebType)[i].position.x, ((EDPP_PARTICLE *)&freeDmaDebType)[i].position.y,
                        ((EDPP_PARTICLE *)&freeDmaDebType)[i].position.z);
        if (((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id != -1) {
            debkeydata[((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id].runtime_created = 0;
            DebrisOrientation(((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[i].rotation_z,
                              ((EDPP_PARTICLE *)&freeDmaDebType)[i].rotation_y);
            DebrisEmitterOrientation(
                ((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[i].emitter_rotation_z,
                ((EDPP_PARTICLE *)&freeDmaDebType)[i].emitter_rotation_y, ((EDPP_PARTICLE *)&freeDmaDebType)[i].emitter_rotation_x);
            DebrisStartOffsetEx(&debkeydata[((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id],
                                ((EDPP_PARTICLE *)&freeDmaDebType)[i].start_offset);
            DebSetTriggerInline(((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[i].switch_type,
                                ((EDPP_PARTICLE *)&freeDmaDebType)[i].switch_id, ((EDPP_PARTICLE *)&freeDmaDebType)[i].switch_variable);
            DebReflectionInline(
                ((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[i].reflection_rotation_z,
                ((EDPP_PARTICLE *)&freeDmaDebType)[i].reflection_rotation_y, ((EDPP_PARTICLE *)&freeDmaDebType)[i].reflection_offset,
                ((EDPP_PARTICLE *)&freeDmaDebType)[i].reflection_bounce);
            DebrisSetFacing(((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[i].facing_mode,
                            ((EDPP_PARTICLE *)&freeDmaDebType)[i].facing_rotation_x,
                            ((EDPP_PARTICLE *)&freeDmaDebType)[i].facing_rotation_y);
            if (((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id != -1) {
                debkeydata[((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id].render_group =
                    ((EDPP_PARTICLE *)&freeDmaDebType)[i].render_group;
            }
            DebrisSetRoomID(((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id, EdppPageScenes[((EDPP_PARTICLE *)&freeDmaDebType)[i].page]);
        } else {
            ((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id = 99999;
        }
        g_unk010937c8[((EDPP_PARTICLE *)&freeDmaDebType)[i].page] = 1;
    }
}

void edppStartSingleEffect(i32 index) {
    if (((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id != -1) {
        return;
    }
    AddDebrisEffect(&((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[index].effect_index,
                    ((EDPP_PARTICLE *)&freeDmaDebType)[index].position.x, ((EDPP_PARTICLE *)&freeDmaDebType)[index].position.y,
                    ((EDPP_PARTICLE *)&freeDmaDebType)[index].position.z);
    if (((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id == -1) {
        return;
    }
    debkeydata[((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id].runtime_created = 0;
    DebrisOrientation(((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[index].rotation_z,
                      ((EDPP_PARTICLE *)&freeDmaDebType)[index].rotation_y);
    DebrisEmitterOrientation(
        ((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[index].emitter_rotation_z,
        ((EDPP_PARTICLE *)&freeDmaDebType)[index].emitter_rotation_y, ((EDPP_PARTICLE *)&freeDmaDebType)[index].emitter_rotation_x);
    DebrisStartOffsetEx(&debkeydata[((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id],
                        ((EDPP_PARTICLE *)&freeDmaDebType)[index].start_offset);
    DebrisSetTrigger(((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[index].switch_type,
                     ((EDPP_PARTICLE *)&freeDmaDebType)[index].switch_id, ((EDPP_PARTICLE *)&freeDmaDebType)[index].switch_variable);
    DebrisReflectionOrientation(
        ((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[index].reflection_rotation_z,
        ((EDPP_PARTICLE *)&freeDmaDebType)[index].reflection_rotation_y, ((EDPP_PARTICLE *)&freeDmaDebType)[index].reflection_offset,
        ((EDPP_PARTICLE *)&freeDmaDebType)[index].reflection_bounce);
    DebrisSetFacing(((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id, ((EDPP_PARTICLE *)&freeDmaDebType)[index].facing_mode,
                    ((EDPP_PARTICLE *)&freeDmaDebType)[index].facing_rotation_x,
                    ((EDPP_PARTICLE *)&freeDmaDebType)[index].facing_rotation_y);
    if (((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id != -1) {
        debkeydata[((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id].render_group =
            ((EDPP_PARTICLE *)&freeDmaDebType)[index].render_group;
    }
    DebrisSetRoomID(((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id, EdppPageScenes[((EDPP_PARTICLE *)&freeDmaDebType)[index].page]);
    debkeydata[((EDPP_PARTICLE *)&freeDmaDebType)[index].instance_id].orientation_flags =
        (u8)((EDPP_PARTICLE *)&freeDmaDebType)[index].detail_levels;
}

extern i32 g_unk0109b1ac;

struct Unk581730Eff {
    u8 pad00[0x34];
    f32 f34; // 0x34
    f32 f38; // 0x38
};

void FUN_00a31140(i32 count) {
    i32 first;
    i32 end;
    if (count < 1) {
        first = 0;
        end = 0x200;
    } else {
        first = g_unk0109b1ac;
        end = g_unk0109b1ac + count;
        if (end >= 0x200) {
            end = 0x200;
            g_unk0109b1ac = 0;
        } else {
            g_unk0109b1ac = end;
        }
    }
    for (i32 i = first; i < end; i++) {
        if (((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id != -1 && g_unk010937c8[((EDPP_PARTICLE *)&freeDmaDebType)[i].page] != 0 &&
            ((EDPP_PARTICLE *)&freeDmaDebType)[i].effect_index != -1 &&
            ((i32 *)(*(struct DebEffectView ***)&debtab))[((EDPP_PARTICLE *)&freeDmaDebType)[i].effect_index] != 0) {
            Unk581730Eff *e = 0;
            f32 dist = 0.0f;
            if (g_unk01067d1c[((EDPP_PARTICLE *)&freeDmaDebType)[i].page] != 0) {
                dist =
                    g_cameraEmitterPos != 0 ? FUN_0099f140(&((EDPP_PARTICLE *)&freeDmaDebType)[i].position, g_cameraEmitterPos, 0) : 0.0f;
                e = ((Unk581730Eff **)(*(struct DebEffectView ***)&debtab))[((EDPP_PARTICLE *)&freeDmaDebType)[i].effect_index];
            }
            i32 start = 0;
            i32 stop = 0;
            if (((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id == 99999) {
                start = 1;
                if (g_unk01067d1c[((EDPP_PARTICLE *)&freeDmaDebType)[i].page] != 0 && (dist < e->f34 || (e->f38 > 0.0f && e->f38 < dist))) {
                    start = 0;
                }
            } else if (g_unk01067d1c[((EDPP_PARTICLE *)&freeDmaDebType)[i].page] != 0 &&
                       (dist < e->f34 || (e->f38 > 0.0f && e->f38 < dist))) {
                stop = 1;
            }
            if (start) {
                ((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id = -1;
                edppStartSingleEffect(i);
                if (((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id == -1) {
                    ((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id = 99999;
                }
            } else if (stop) {
                DebFree(&((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id);
                ((EDPP_PARTICLE *)&freeDmaDebType)[i].instance_id = 99999;
            }
        }
    }
}
