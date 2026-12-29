// from lb1 batman/unk_004395a0.cpp

#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/unk_0060f560.h"
#include "../gameapi/zipup_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include <stddef.h>
struct RIPPLE_SET;
extern i16 g_unk009cd9d8;
extern i16 g_unk009cd9dc;
extern i16 g_unk009cd9e0;
extern i16 g_unk009cd9e4;
extern i16 g_unk009cd9e8;
extern i16 g_unk009cd9ec;
extern i16 g_unk009cd9f0;
extern i16 g_unk009cd9f4;
extern i16 g_unk009cd9f8;
extern i16 g_unk009cd9fc;
extern i16 g_unk009cda00;
extern i16 g_unk009cda04;
extern i16 g_unk009cda08;
extern i16 g_unk009cda0c;
extern i16 g_unk009cda10;
extern i16 g_unk009cda14;
extern i16 g_unk009cda18;
extern i16 g_unk009cda1c;
extern i16 g_unk009cda20;
extern i16 g_unk009cda24;
extern i16 g_unk009cda28;
extern i16 g_unk009cda2c;
extern i16 g_unk009cda30;
extern i16 g_unk009cda34;
extern i16 g_unk009cda38;
extern i16 g_unk009cda3c;
extern i16 g_unk009cda40;
extern i16 g_unk009cda44;
extern i16 g_unk009cda48;
extern i16 g_unk009cda4c;
extern i16 g_unk009cda50;
extern i16 g_unk009cda54;
extern i16 g_unk009cda58;
extern i16 g_unk009cdab4;
extern i16 g_unk009cdab8;
extern i16 g_unk009cdabc;
extern i16 g_unk009cdac8;
extern i16 g_unk009cdacc;
extern i16 g_unk009cdad0;
extern i16 g_unk009cdad4;
extern i16 g_unk009cdad8;
extern i16 g_unk009cdadc;
extern i16 g_unk009cdae0;
extern i16 g_unk009cdae4;
extern i16 g_unk009cdae8;
extern i16 g_unk009cdaec;
extern i16 g_unk009cdaf0;
extern i16 g_unk009cdaf4;
extern i16 g_unk009cdaf8;
extern i16 g_unk009cdafc;
extern i16 g_unk009cdb00;
extern i16 g_unk009cdb04;
extern i16 g_unk009cdb08;
extern i16 g_unk009cdb0c;
extern i16 g_unk009cdb10;
extern i16 g_unk009cdb14;
extern i16 g_unk009cdb18;
extern i16 g_unk009cdb1c;
extern i16 g_unk009cdb20;
extern i16 g_unk009cdb24;
extern i16 g_unk009cdb28;
extern i16 g_unk009cdb2c;
extern i16 g_unk009cdb30;
extern i16 g_unk009cdb34;
extern i16 g_unk009cdb38;
extern i16 g_unk009cdb3c;
extern i16 g_unk009cdb40;
extern i16 g_unk009cdb44;
extern i16 g_unk009cdb48;
extern i16 g_unk009cdb4c;
extern i16 g_unk009cdb50;
// The cheats. Code reaches them by number from the first, so they stay together
// and in this order.
extern CHEAT_s g_unk00dfb180[71];

RIPPLE_SET *g_unk009c5b24 = 0;

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GameObject_s;
struct nuvec_s;
extern nuvec_s v010;
struct nuvec_s;
struct WORLDINFO_s;
struct CHEAT_s;
union variptr_u;

struct GameObject_s;
struct Unk5cfc30Obj;
struct WORLDINFO_s;
struct WORLDINFO_s;
static f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle);

// from saga-pc legogame/game_deb.cpp (exact there, same size)
extern u16 temp_xrot;

extern u16 temp_yrot;
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

struct GameObject_s;
struct EXPLOSION;
i32 Cheat_IsOn(CHEAT_s *cheat);

void FUN_005cfc30(struct Unk5cfc30Obj *obj, nuvec_s *start, nuvec_s *end);

EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags, i32 b);

void FUN_00484980(char *obj) {
    f32 pos[3];
    f32 radius;
    f32 strength;
    i32 flags;
    i32 b;
    FUN_005cfc30((struct Unk5cfc30Obj *)obj, (nuvec_s *)pos, NULL);
    flags = 0x17;
    if ((*(u32 *)(obj + 0x4c) & 0x100) && Cheat_IsOn(&g_unk00dfb180[CHEAT_SUPERJEDISLAM])) {
        radius = 1.0f;
        flags = 0x37;
        b = flags - 0x35;
        strength = 0.5f;
    } else {
        radius = 0.6f;
        b = 1;
        strength = 0.3f;
    }
    char *e = (char *)AddExplosion((nuvec_s *)pos, radius, strength, (GameObject_s *)obj, (i8)obj[0x1a5f], flags, -1);
    if (e != NULL) {
        e[0x32] = b;
    }
}

struct MtlView439e00 {
    u8 pad0[0x40];
    u32 f40;
    u8 pad44[0x70 - 0x44];
    f32 f70;
    u16 s74;
};

numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);

void NuMtlUpdate(numtl_s *mtl);

void NuMtlDestroy(struct MtlFlags *material);

int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

void InitRippleMtl(char *name, MtlView439e00 **out, variptr_u *buf, void **tex) {
    i32 *cursor = (i32 *)buf;
    char path[0x40] = "stuff\\";
    if (name != NULL) {
        *out = (MtlView439e00 *)NuMtlCreateEx3D(1, 1);
        (*out)->f40 &= 0xfffffcff;
        (*out)->f40 &= 0xfffff3ff;
        (*out)->f70 = 1.0f;
        (*out)->f40 = ((*out)->f40 & 0xffff7fff) | 0x4000;
        (*out)->f40 = ((*out)->f40 & 0xfffffff2) | 2;
        (*out)->f40 = ((*out)->f40 & 0xffffffdf) | 0x10;
        (*out)->f40 = ((*out)->f40 & 0xfffeffff) | 0x20000;
        NuStrCat(path, name);
        *cursor = (*cursor + 0xf) & 0xfffffff0;
        (*out)->s74 = (u16)NuTexRead(path, (struct Unk6e6060Tex **)cursor, *tex);
        if ((*out)->s74 == 0) {
            NuMtlDestroy((struct MtlFlags *)(*out));
            *out = NULL;
        } else {
            NuMtlUpdate((numtl_s *)(*out));
        }
        return;
    }
    *out = NULL;
}

void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16, u16) {
    FindAnglesXY(normal, NULL, NULL);
    NuMtxSetRotationX(matrix, temp_xrot);
    NuMtxRotateY(matrix, temp_yrot);
    NuMtxTranslate(matrix, position);
}

// 0x28 bytes, the array at world+0x4808
union RippleColor00484e90 {
    u32 value;

    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };
};

struct RippleType00484e90 {
    RippleColor00484e90 start_color;
    RippleColor00484e90 end_color;
    f32 lifetime;
    f32 initial_size;
    f32 end_size;
    char pad14[0x24 - 0x14];
    void *material;
};

struct World00484e90 {
    char pad0[0x204c];
    RippleType00484e90 *ripple_effects;
    u8 pad_ripple_effect_count[0x27bc];
    i32 ripple_effect_count;

    union {
        struct {
            i32 water_ripple_effect;
            i32 sabre_ripple_effect;
        };

        i32 ripple_effect_of_type[2];
    };
};

struct Obj00484e90 {
    char pad0[0x54];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0xb0];
            f32 run_speed;
        } *game_character;
    } *character_data;

    char pad58[0x68 - 0x58];
    nuvec_s velocity;
    char pad74[0x80 - 0x74];
    nuvec_s collision_position;
    char pad8c[0x20a0];
    f32 bounds_radius;
    char pad1e0[0x220 - 0x1e0];
    f32 water_height;
    char pad224[0x246 - 0x224];
    u16 angle;
    char pad248[0x253 - 0x248];
    u8 water_intersects;
    u8 model_draw_result;
    char pad255[0x257 - 0x255];
    u8 dead;
    char pad258[0x8a8 - 0x258];
    nuvec_s contact_position;
    nuvec_s contact_normal;
    u8 contact_material;
    char pad8c1[0x112c - 0x8c1];

    struct {
        char pad0[0x28];
        f32 input_magnitude;
    } *pad;

    char pad1130[0x15c0 - 0x1130];
    u8 contact_count;
};

extern i32 g_unk00aca588;

void PlaySfx(char *name, struct nuvec_s *position);

void VecRotateAxis(nuvec_s *vector, u16 angle, nuvec_s *axis);

struct RIPPLE_SET;
void AddRipple(struct RIPPLE_SET *set, NUMTX *matrix, f32 size, f32 growth, f32 lifetime, f32 delay, u32 start_color, u32 end_color,
               i32 flags, void *material, NUVEC *velocity);

void AddSurfaceRipples(GameObject_s *obj) {
    Obj00484e90 *object = (Obj00484e90 *)obj;
#define RIPPLE_WORLD ((World00484e90 *)WORLD)
    NUVEC position;
    NUVEC normal;
    NUVEC seed;
    NUVEC velocity;
    NUMTX matrix;
    if (RIPPLE_WORLD->ripple_effects == NULL || object->dead != 0) {
        return;
    }
    if (object->contact_count == 1 && object->contact_material == 12) {
        f32 rate = object->pad->input_magnitude / object->character_data->game_character->run_speed * 100.0;
        if (rate < 0.5f) {
            rate = 0.5f;
        }
        i32 count = ParticlesPerSecond(rate, FRAMETIME);
        if (count > 0) {
            position = object->contact_position;
            normal = object->contact_normal;
            BuildRippleMtx(&matrix, &normal, &position, 0, 0);
            seed = normal;
            seed.x = FRAMETIME * seed.x;
            seed.y = FRAMETIME * seed.y;
            seed.z = FRAMETIME * seed.z;
            f32 swap_y = seed.y;
            seed.y = -seed.z;
            f32 swap_x = seed.x;
            seed.x = swap_y;
            seed.z = -swap_x;
            for (i32 i = 0; i < count; ++i) {
                u16 angle = (u16)qrand();
                velocity = seed;
                VecRotateAxis(&velocity, angle, &normal);
                ((void (*)(void *, NUMTX *, f32, f32, f32, f32, RippleColor00484e90, RippleColor00484e90, i32, void *, NUVEC *))AddRipple)(
                    (struct ripple_set_s *)g_unk009c5b24, &matrix,
                    RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect].initial_size,
                    RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect].end_size,
                    RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect].lifetime, 0.0f,
                    RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect].start_color,
                    RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect].end_color, 15,
                    RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->sabre_ripple_effect].material, &velocity);
            }
        }
        // The position stays unwritten when no particles are emitted.
        if (ParticlesPerSecond(1.0f, FRAMETIME) > 0) {
            PlaySfx("SabFField", &position);
        }
    } else {
        if (object->water_intersects == 0 || object->model_draw_result == 0) {
            return;
        }
        f32 speed = NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z) /
                    object->character_data->game_character->run_speed;
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        f32 rate = speed * 7.5;
        if (rate < 1.0f) {
            rate = 1.0f;
        }
        i32 count = ParticlesPerSecond(rate, FRAMETIME);
        if (count <= 0) {
            return;
        }
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        BuildRippleMtx(&matrix, &v010, &position, 0, 0);
        for (i32 i = 0; i < count; ++i) {
            f32 radius = object->bounds_radius;
            f32 size;
            f32 growth;
            matrix.m30 = (qrand() * (f64)(1.0f / 65535.0f) - 0.5) * radius + object->collision_position.x;
            matrix.m31 = object->water_height + (f64)0.001f;
            matrix.m32 = (qrand() * (f64)(1.0f / 65535.0f) - 0.5) * radius + object->collision_position.z;
            f32 offset = object->bounds_radius * 0.75 * speed;
            matrix.m30 += NuSinApprox(object->angle) * offset;
            matrix.m32 += NuCosApprox(object->angle) * offset;
            if (g_unk00aca588 != 0) {
                size = (1.0 - qrand() * (f64)(1.0f / 65535.0f) * 0.5) * object->bounds_radius;
                growth = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.5) * object->bounds_radius;
            } else {
                size = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 0.0) * object->bounds_radius;
                if (size < (f64)0.2f) {
                    size = qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f + (f64)0.15f;
                }
                growth = (qrand() * (f64)(1.0f / 65535.0f) * 0.5 + 1.25) * object->bounds_radius;
                if (growth < 0.3f) {
                    growth = qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f + 0.25;
                }
            }
            ((void (*)(void *, NUMTX *, f32, f32, f32, f32, RippleColor00484e90, RippleColor00484e90, i32, void *, NUVEC *))AddRipple)(
                (struct ripple_set_s *)g_unk009c5b24, &matrix, size, growth,
                RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect].lifetime, 0.0f,
                RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect].start_color,
                RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect].end_color, 7,
                RIPPLE_WORLD->ripple_effects[RIPPLE_WORLD->water_ripple_effect].material, NULL);
        }
    }
#undef RIPPLE_WORLD
}
