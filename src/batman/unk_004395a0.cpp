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
// The cheats. Code reaches them by number from the first, so they stay together
// and in this order.
CHEAT_s g_unk00dfb180[74] = {
    {"CHEAT_EXTRATOGGLE", 0, 0x200},
    {"CHEAT_POO", 0, 0},
    {"CHEAT_DISGUISES", 0, 0},
    {"CHEAT_DAISYCHAINS", 0, 0},
    {"CHEAT_C3POBITS", 0, 0},
    {"CHEAT_TOWDEATHSTAR", 0, 0},
    {"CHEAT_SILHOUETTES", 0, 0x1},
    {"CHEAT_BEEPBEEP", 0, 0},
    {"CHEAT_HITBUBBLES", 0, 0},
    {"CHEAT_ICERINK", 0, 0x40000000},
    {"CHEAT_SUPERGONK", 0, 0},
    {"CHEAT_POOMONEY", 0, 0x400000},
    {"CHEAT_WALKIETALKIEDISABLE", 0, 0},
    {"CHEAT_POWERBRICK_DETECTOR", 0, 0x80000},
    {"CHEAT_SUPERSLAP", 0, 0},
    {"CHEAT_MAGICZIPUP", 0, 0x1000000},
    {"CHEAT_STUD_MAGNET", 0, 0x470000},
    {"CHEAT_DISARM_GOONS", 0, 0},
    {"CHEAT_CHARACTER_STUDS", 0, 0x400000},
    {"CHEAT_PERFECTDEFLECT", 0, 0x200000},
    {"CHEAT_EXPLODINGBLASTERBOLTS", 0, 0},
    {"CHEAT_MAGICPULL", 0, 0},
    {"CHEAT_VEHICLESMARTBOMB", 0, 0},
    {"CHEAT_SUPERASTROMECH", 0, 0},
    {"CHEAT_SUPERJEDISLAM", 0, 0},
    {"CHEAT_SUPERTHERMALDETONATOR", 0, 0},
    {"CHEAT_DEFLECTBOLTS", 0, 0x160000},
    {"CHEAT_DARKSIDE", 0, 0},
    {"CHEAT_SUPERBLASTERS", 0, 0x64002},
    {"CHEAT_FASTMAGIC", 0, 0x824000},
    {"CHEAT_SUPERSABRES", 0, 0x24800},
    {"CHEAT_TRACTORBEAM", 0, 0x40000},
    {"CHEAT_INVINCIBILITY", 0, 0x64100},
    {"CHEAT_SCOREX2", 0, 0x460004},
    {"CHEAT_SCOREX3", 0, 0x460008},
    {"CHEAT_SELFDESTRUCT", 0, 0},
    {"CHEAT_FASTBUILD", 0, 0x2c000},
    {"CHEAT_SCOREX4", 0, 0x400010},
    {"CHEAT_REGENERATE_HEARTS", 0, 0x66000},
    {"CHEAT_MINIKIT_DETECTOR", 0, 0x400},
    {"CHEAT_SCOREX6", 0, 0x400020},
    {"CHEAT_SUPERZAPPER", 0, 0x4000},
    {"CHEAT_ROCKETS", 0, 0x4000},
    {"CHEAT_SCOREX8", 0, 0x400040},
    {"CHEAT_SUPEREWOKCATAPULT", 0, 0},
    {"CHEAT_INFINITE_TORPEDOS", 0, 0},
    {"CHEAT_SCOREX10", 0, 0x400080},
    {"CHEAT_FASTDIG", 0, 0x10024000},
    {"CHEAT_FASTFIX", 0, 0x20024000},
    {"CHEAT_INSTANT_CABLEZAP", 0, 0},
    {"CHEAT_SUPERFREEZE", 0, 0},
    {"CHEAT_IMMUNETOFREEZE", 0, 0x800000000ULL},
    {"CHEAT_IMMUNETOPHOBIA", 0, 0},
    {"CHEAT_EXTRAHEARTS", 0, 0},
    {"CHEAT_ALWAYS_SCORE_MULTIPLY", 0, 0x400000},
    {"CHEAT_SNAKEWHIP", 0, 0},
    {"CHEAT_ADAPTIVE_DIFFICULTY", 0, 0x2000000},
    {"CHEAT_SONAR_DISABLE", 0, 0x4000000},
    {"CHEAT_AREA_EFFECT", 0, 0x4000000},
    {"CHEAT_SONARBATS", 0, 0x4000000},
    {"CHEAT_MOREDETONATORS", 0, 0x4000000},
    {"CHEAT_GLIDESLAM", 0, 0x84000000},
    {"CHEAT_MAGNETMOVE", 0, 0x4000000},
    {"CHEAT_MIXERSPEED", 0, 0x104000000ULL},
    {"CHEAT_TECHNODECOY", 0, 0x4000000},
    {"CHEAT_BOOMERANG_MAXTARGET", 0, 0x4000000},
    {"CHEAT_BOOMERANG_MAXDAMAGE", 0, 0x4000000},
    {"CHEAT_BOOMERANGS_FAST", 0, 0x4000000},
    {"CHEAT_SHARDDETECTOR", 0, 0x204000000ULL},
    {"CHEAT_FASTGRAPPLE", 0, 0x404000000ULL},
    {"CHEAT_BOOMERANG_FLAMING", 0, 0x4000000},
    {"CHEAT_BOOMERANG_FREEZE", 0, 0x4000000},
    {"CHEAT_ARMOUR_PLATING", 0, 0x4000000},
    {0, 0, 0},
};

// The kinds of character that a character can be.
CHARVARIANT g_unk00dfb630[28] = {{"weirdo"},
                                 {"stormtrooper"},
                                 {"fett"},
                                 {"battledroid"},
                                 {"clone"},
                                 {"tie"},
                                 {"luke"},
                                 {"critter"},
                                 {"henchman"},
                                 {"police"},
                                 {"civvy"},
                                 {"joker"},
                                 {"catwoman"},
                                 {"wreckingball"},
                                 {"indianajones"},
                                 {"enemysoldier"},
                                 {"marion"},
                                 {"willie"},
                                 {"salah"},
                                 {"pupil"},
                                 {"pixie"},
                                 {"harry"},
                                 {"chesspiece_pawn"},
                                 {"chesspiece_king"},
                                 {"chesspiece_queen"},
                                 {"chesspiece_rook"},
                                 {"chesspiece_bishop"},
                                 {"chesspiece_knight"}};

// A suit of Batman or Robin, left over from LEGO Batman.
struct SUIT_s {
    char *character;
    char *other_character;
    char *model;
    char *name;
    i16 *text_id;
    i32 unk14;
    u32 flags;
    u8 character_letter; // 0x1c
    u8 suit_letter;      // 0x1d
    i16 unk1e;
    u32 abilities[4]; // 0x20
    u32 unk30;
    u32 other_abilities[4]; // 0x34
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
};

extern i16 g_unk00f11de8;
extern i16 g_unk00f11dec;
extern i16 g_unk00f11df0;
extern i16 g_unk00f11df4;
extern i16 g_unk00f11df8;
extern i16 g_unk00f11dfc;
extern i16 g_unk00f11e00;
extern i16 g_unk00f11e04;
extern i16 g_unk00f11e08;
extern i16 g_unk00f11e0c;

SUIT_s g_unk00dfb8b0[10] = {
    {"batman",
     "batgirl",
     "SUIT_BATSUIT",
     0,
     &g_unk00f11de8,
     0,
     0,
     'b',
     'b',
     -1,
     {0x100919, 0x100919, 0x100919, 0x100919},
     0x110008,
     {0x100900, 0x100900, 0x100900, 0x100900},
     0,
     0,
     0,
     0},
    {"batman",
     "batgirl",
     "SUIT_HEATSUIT",
     "heat",
     &g_unk00f11dec,
     0,
     0x1,
     'b',
     'i',
     -1,
     {0x40448c, 0x40448c, 0x40448c, 0x40448c},
     0x480008,
     {0x404400, 0x404400, 0x404400, 0x404400},
     0,
     0,
     0,
     0},
    {"batman",
     "batgirl",
     "SUIT_GLIDESUIT",
     "glide",
     &g_unk00f11df0,
     0,
     0x302,
     'b',
     'a',
     -1,
     {0x100819, 0x100819, 0x100819, 0x100819},
     0x110008,
     {0x100800, 0x100800, 0x100800, 0x100800},
     0,
     0x4,
     0,
     0},
    {"batman",
     "batgirl",
     "SUIT_DEMOSUIT",
     "demolition",
     &g_unk00f11df4,
     0,
     0x304,
     'b',
     'c',
     -1,
     {0x80a029, 0x80a029, 0x80a029, 0x80a029},
     0x828008,
     {0x80a000, 0x80a000, 0x80a000, 0x80a000},
     0,
     0,
     0,
     0},
    {"batman",
     "batgirl",
     "SUIT_SONARSUIT",
     "sonar",
     &g_unk00f11df8,
     0,
     0x8,
     'b',
     'h',
     -1,
     {0x20124a, 0x20124a, 0x20124a, 0x20124a},
     0x240008,
     {0x201200, 0x201200, 0x201200, 0x201200},
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "SUIT_ROBINSUIT",
     0,
     &g_unk00f11dfc,
     0,
     0,
     'r',
     'r',
     -1,
     {0x200399, 0x200399, 0x200399, 0x200399},
     0x20018,
     {0x2002a0, 0x2002a0, 0x2002a0, 0x2002a0},
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "SUIT_WATERSUIT",
     "scuba",
     &g_unk00f11e00,
     0,
     0x110,
     'r',
     'w',
     -1,
     {0x404589, 0x404589, 0x404589, 0x404589},
     0x44008,
     {0x404420, 0x404420, 0x404420, 0x404420},
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "SUIT_TECHSUIT",
     "techno",
     &g_unk00f11e04,
     0,
     0x120,
     'r',
     't',
     -1,
     {0x9199, 0x9199, 0x9199, 0x9199},
     0x108018,
     {0x9020, 0x9020, 0x9020, 0x9020},
     0,
     0,
     0,
     0},
    {"robin",
     "nightwing",
     "SUIT_MAGNOSUIT",
     "magno",
     &g_unk00f11e08,
     0,
     0x40,
     'r',
     'm',
     -1,
     {0x2999, 0x2999, 0x2999, 0x2999},
     0x82018,
     {0x2820, 0x2820, 0x2820, 0x2820},
     0,
     0x200000,
     0,
     0},
    {"robin",
     "nightwing",
     "SUIT_ATTROSUIT",
     "attracto",
     &g_unk00f11e0c,
     0,
     0x180,
     'r',
     'd',
     -1,
     {0x10399, 0x10399, 0x10399, 0x10399},
     0x30018,
     {0x10220, 0x10220, 0x10220, 0x10220},
     0,
     0,
     0,
     0},
};

extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
i16 *g_unk00dfbbf8[3] = {&id_WEIRDO1, &id_WEIRDO2, 0};

// What the game asks for by name besides characters.
struct NAMEDID_s {
    char *name;
    i32 *id;
};

extern i32 g_unk0106060c;
extern i32 g_unk01060610;
extern i32 dat_00ad1fd0;
extern i32 g_unk01060618;
extern i32 g_unk0106061c;
extern i32 g_unk01060620;
extern i32 g_unk01060624;
extern i32 g_unk01060628;

NAMEDID_s g_unk00dfbc30[9] = {
    {"flock_batman", &dat_00ad1fd0},  {"climb_batman", &g_unk01060610}, {"pushobstacle_batman", &g_unk0106060c},
    {"penguin_bomb", &g_unk01060618}, {"ghost_harry", &g_unk01060620},  {"Bug_Swarm", &g_unk0106061c},
    {"Parachute", &g_unk01060624},    {"Wander", &g_unk01060628},       {0, 0},
};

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
