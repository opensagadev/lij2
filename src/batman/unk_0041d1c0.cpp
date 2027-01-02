// from lb1 batman/unk_0041d1c0.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/apiobject_load.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/playplane_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// The characters that code asks for by name. CharacterFixupTable gives each its number
// once the list of characters is loaded; -1 is a character that the game does not have.
// The Harry Potter ones are of the engine of LEGO Harry Potter, which this game shares.
i16 id_WEIRDO1 = -1;
i16 id_WEIRDO2 = -1;
i16 id_HARRY = -1;
i16 id_HARRYBLUESHIRT = -1;
i16 id_HERMOINE = -1;
i16 id_GRYFFINDORGIRL = -1;
i16 id_RAVENCLAWBOY = -1;
i16 id_HUFFLEPUFFGIRL = -1;
i16 id_NEVILLE = -1;
i16 id_RON = -1;
i16 id_HAGRID = -1;
i16 id_GRINGOTTSCARRIAGE = -1;
i16 id_GRIPHOOK = -1;
i16 id_GOBLINKART = -1;
i16 id_KARTGOBLIN = -1;
i16 id_INVISIBILITYCAPE_INGAME = -1;
i16 id_TROLL = -1;
i16 id_QUIRRELL = -1;
i16 id_FILCH = -1;
i16 id_FROG = -1;
i16 id_RAT = -1;
i16 id_CAT = -1;
i16 id_SPIDER = -1;
i16 id_SNAKE = -1;
i16 id_MANDRAKE = -1;
i16 id_FLUFFY = -1;
i16 id_DEVILSNARE = -1;
i16 id_DEVILSNARE_WALL = -1;
i16 id_CORNISHPIXIE = -1;
i16 id_MANNEQUIN = -1;
i16 id_WHITEKNIGHT = -1;
i16 id_BLACKKNIGHT = -1;
i16 id_GINNYWEASLEY = -1;
i16 id_SPIDERSMALL = -1;
i16 id_DEMENTOR = -1;
i16 id_BASSILISK = -1;
i16 id_DUMMYCHAR = -1;
i16 id_FANG = -1;
i16 id_VOLDEMORTFIREBALL = -1;
i16 id_HOVER_BROOM = -1;
i16 id_MOBILEMUSHROOM = -1;
i16 id_WHIP = -1;
i16 id_INDIANAJONES = -1;
i16 id_OXLEY = -1;
i16 id_MONKEY = -1;
i16 id_MONKEY_NOHAT = -1;
i16 id_ALIEN = -1;
i16 id_BICYCLE = -1;
i16 id_HORSE = -1;
i16 id_ELEPHANT = -1;
i16 id_LLAMA = -1;
i16 id_CAMEL = -1;
i16 id_MOTORBIKE = -1;
i16 id_RICKSHAW = -1;
i16 id_ARGACAT = -1;
i16 id_PIAGGIOPLAYER = -1;
i16 id_RICKSHAWTOD = -1;
i16 id_PARACHUTE = -1;
i16 id_CRATE_PARACHUTE = -1;
i16 id_TRIKE = -1;
i16 id_TUKTUK = -1;
i16 id_SMALLBALL = -1;
i16 id_BIGBALL = -1;
i16 id_HOPPINGCHAIR = -1;
i16 id_TREECUTTER = -1;
i16 id_SNOWMOBILE = -1;
i16 id_BIPLANE = -1;
i16 id_PARCELTONGUE = -1;
i16 id_SORTINGHAT = -1;
extern i16 id_SUPER_SHORT;

typedef struct CHARFIXUP_s {
    char *name;
    i16 *id;
} CHARFIXUP;

CHARFIXUP CharacterFixupTable[71] = {
    {"weirdo1", &id_WEIRDO1},
    {"weirdo2", &id_WEIRDO2},
    {"harry", &id_HARRY},
    {"harryblueshirt", &id_HARRYBLUESHIRT},
    {"hermoine", &id_HERMOINE},
    {"ron", &id_RON},
    {"hagrid", &id_HAGRID},
    {"GringottsCarriage", &id_GRINGOTTSCARRIAGE},
    {"GripHook", &id_GRIPHOOK},
    {"goblinKart", &id_GOBLINKART},
    {"kartGoblin", &id_KARTGOBLIN},
    {"InvisibilityCape_ingame", &id_INVISIBILITYCAPE_INGAME},
    {"troll", &id_TROLL},
    {"quirrell", &id_QUIRRELL},
    {"Frog", &id_FROG},
    {"Rat", &id_RAT},
    {"Cat", &id_CAT},
    {"spider", &id_SPIDER},
    {"snake", &id_SNAKE},
    {"Mandrake", &id_MANDRAKE},
    {"Fluffy", &id_FLUFFY},
    {"Devilsnare", &id_DEVILSNARE},
    {"Devilsnare_Wall", &id_DEVILSNARE_WALL},
    {"Cornishpixie", &id_CORNISHPIXIE},
    {"ParcelTongue", &id_PARCELTONGUE},
    {"SortingHat", &id_SORTINGHAT},
    {"Mannequin", &id_MANNEQUIN},
    {"blackknight", &id_BLACKKNIGHT},
    {"whiteknight", &id_WHITEKNIGHT},
    {"filch", &id_FILCH},
    {"GinnyWeasley", &id_GINNYWEASLEY},
    {"GryffindorGirl", &id_GRYFFINDORGIRL},
    {"HufflepuffGirl", &id_HUFFLEPUFFGIRL},
    {"RavenClawBoy", &id_RAVENCLAWBOY},
    {"Hover_Broom", &id_HOVER_BROOM},
    {"Dementor", &id_DEMENTOR},
    {"Neville", &id_NEVILLE},
    {"mobilemushroom", &id_MOBILEMUSHROOM},
    {"Bassilisk", &id_BASSILISK},
    {"dummyChar", &id_DUMMYCHAR},
    {"fang", &id_FANG},
    {"VoldemortFireball", &id_VOLDEMORTFIREBALL},
    {"whip", &id_WHIP},
    {"indianajones", &id_INDIANAJONES},
    {"oxley", &id_OXLEY},
    {"monkey", &id_MONKEY},
    {"Monkey_NoHat", &id_MONKEY_NOHAT},
    {"alien", &id_ALIEN},
    {"bicycle", &id_BICYCLE},
    {"treecutter", &id_TREECUTTER},
    {"snowmobile", &id_SNOWMOBILE},
    {"horse", &id_HORSE},
    {"elephant", &id_ELEPHANT},
    {"llama", &id_LLAMA},
    {"camel", &id_CAMEL},
    {"motorbike", &id_MOTORBIKE},
    {"rickshaw", &id_RICKSHAW},
    {"argaCat", &id_ARGACAT},
    {"piaggioPlayer", &id_PIAGGIOPLAYER},
    {"Parachute", &id_PARACHUTE},
    {"SpiderSmall", &id_SPIDERSMALL},
    {"Crate_Parachute", &id_CRATE_PARACHUTE},
    {"rickshawToD", &id_RICKSHAWTOD},
    {"trike", &id_TRIKE},
    {"tuktuk", &id_TUKTUK},
    {"SmallBall", &id_SMALLBALL},
    {"BigBall", &id_BIGBALL},
    {"super_short", &id_SUPER_SHORT},
    {"HoppingChair", &id_HOPPINGCHAIR},
    {"BiPlane", &id_BIPLANE},
    {0, 0},
};

f32 ComplexShadowBase = 25.0f;

u8 g_unk00936b4c[4] = {2, 4, 6};

u8 g_unk00936b50[4] = {1, 3, 5};

u8 g_unk00936b54[4] = {8, 9, 10};

// The sets of animations, chars\\<name>.apj. FUN_007ee730 finds one by its name.
char *g_unk00df9f48[5] = {"lego", "harry", "indy2", "batmanarcade", 0};

struct GameObject_s;
typedef struct COLLECTION_s COLLECTION;

struct HubCollectionView;
extern HubCollectionView MiniKitCollection;
extern COLLECTION g_unk009c5904;
extern COLLECTION g_unk009c5934;
extern COLLECTION g_unk009c58a0;

COLLECTION *VehicleArea_GetCollection(AREADATA *area) {
    if (area->flags & 4) {
        return (COLLECTION *)&MiniKitCollection;
    }
    if ((area->flags & 0x180001) == 0x80001) {
        return &g_unk009c5904;
    }
    if ((area->flags & 0x180001) == 0x100001) {
        return &g_unk009c5934;
    }
    return &g_unk009c58a0;
}

template <class T> static inline T &At(void *base, int off) {
    return *(T *)((char *)base + off);
}

i32 qrand(void);

struct nuvec_s;
void FUN_0041db30(GameObject_s *obj, void *unused);

void ScaleGameObject(GameObject_s *object);

typedef struct MISSIONSYS_s MISSIONSYS;

struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

void DeactivateGameObject(GameObject_s *obj);

extern i32 FreePlay;

void DeactivateCharacter(char *name) {
    if (Mission_Active(NULL) == NULL && name != NULL) {
        GameObject_s *obj = GetNamedGameObject(WORLD->aiSys2bf8, name);
        if (obj != NULL) {
            if (FreePlay == 0 || (*(u32 *)((char *)obj + 0x48) & 0x400) != 0) {
                DeactivateGameObject(obj);
            }
        }
    }
}

void FUN_00461cc0(char *obj) {
    char *src = *(char **)(obj + 0x1fd0);
    *(f32 *)(obj + 0x2018) = *(f32 *)(src + 0x40);
    *(f32 *)(obj + 0x1e34) = *(f32 *)(src + 0x34);
    *(f32 *)(obj + 0x1e28) = *(f32 *)(src + 0x38);
    *(f32 *)(obj + 0x1e2c) = *(f32 *)(src + 0x3c);
    ScaleGameObject((GameObject_s *)obj);
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
void FreeTorpedoPacket(struct TORPEDOPACKET **packet);

void RemoveGameObject(GameObject_s *object, i32 unused);

extern GameObject_s *Player[8];

struct Unk00f12148 {
    void FUN_0040233d();
};

extern Unk00f12148 *g_unk00f12148;

// from lsw2 nu2api/nu3d/nudlist.c
#include <math.h>
#include <stdio.h>
#include <float.h>

typedef struct nuvec_sLsw2 {
    float x;
    float y;
    float z;
} NUVECLsw2;

extern "C" void FUN_004627f0(NUVECLsw2 *v, NUVECLsw2 *v0, float k) {
    v->x = v0->x * k;
    v->y = v0->y * k;
    v->z = v0->z * k;
}

void FUN_00462840() {
    if (g_unk00f12148 != 0) {
        g_unk00f12148->FUN_0040233d();
    }
    char *obj = (char *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x22d0) {
        if ((*(u8 *)(obj + 0x4c) & 1) && (*(u32 *)(obj + 0x48) & 0x400)) {
            FreeTorpedoPacket((struct TORPEDOPACKET **)(obj + 0x1754));
            RemoveGameObject((GameObject_s *)obj, 1);
        }
    }
}

extern f32 FRAMETIME;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim);

struct CharAnimEnt41e930 {
    i32 f0;
    u32 flags;
};

struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;

extern i32 VehicleArea;
extern CHEAT_s g_unk00dfb180[74];
extern f32 FRAMETIME;
void FUN_00423780(char *obj, i32 a);

i32 Cheat_IsOn(CHEAT_s *cheat);

void FUN_00423780(char *obj, i32 flag);

#undef tp

#undef UNK423780_TBL

#undef UNK423780_SET

void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position, i32 snap_to_surface);

extern i32 g_unk01056ac0;

struct UnkShadowObj {
    u8 pad00[0x1ff4 - 0x0];
    f32 y;
    u8 pad1ff8[0x215c - 0x1ff8];
    f32 floor_height;
};

extern i32 VehicleArea;
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance, f32 far_distance);

// from lb1 batman/unk_0041d1c0.cpp
#include <xmmintrin.h>
struct GAMEPAD_s;
struct NuDynamicLight;
struct Unk_GameObject54;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct AIPATHINFO_sLb1 {
    u8 pad00[0xe];

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        u8 flags;
    };

    u8 pad10[0xc];
} AIPATHINFOLb1;

struct GameObjectLight_sLb1 {
    NuDynamicLight *light; // 0x0
    u8 pad04[0x28];
};

struct GameObject_sLb1 {
    u8 pad00[0x54];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x4];
    nuvec_sLb1 position; // 0x5c
    u8 pad68[0x40];
    f32 scale; // 0xa8
    u8 padac[0x14c];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x90];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u32 u290;          // 0x290
            u8 *script294;     // 0x294
            void *ai_state;    // 0x298
            void *action_node; // 0x29c
            void *next_state;  // 0x2a0
            f32 f2a4;          // 0x2a4
            u8 pad2a8[0x2b4 - 0x2a8];
            f32 script_timer; // 0x2b4
            u8 pad2b8[0x2e4 - 0x2b8];
            u32 active_refs[4];                         // 0x2e4
            u32 u2f4;                                   // 0x2f4
            u8 action_data_1;                           // 0x2f8
            u8 action_data_2;                           // 0x2f9
            u16 action_data_6;                          // 0x2fa
            void *action_data_3;                        // 0x2fc
            f32 action_data_4;                          // 0x300
            f32 action_data_5;                          // 0x304
            nuvec_sLb1 script_action_position;          // 0x308
            AIPATHINFOLb1 script_destination_path_info; // 0x314
            f32 action_timer;                           // 0x330
            i32 ai_area;                                // 0x334
            void *ai_locator;                           // 0x338
            void *locator_set;                          // 0x33c
            u8 pad340[0x344 - 0x340];
            u8 creature_set; // 0x344
            u8 pad345[0x358 - 0x345];
            void *takeover_script_link;            // 0x358
            void *alternate_processor;             // 0x35c
            GameObject_sLb1 *ai_owner;             // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;                // 0x364
            f32 nearest_opponent_metric;           // 0x368
            void *pending_nearest_opponent;        // 0x36c
            f32 pending_nearest_metric;            // 0x370
            void *ai_opponent;                     // 0x374
            f32 ai_opponent_metric;                // 0x378
            void *pending_opponent;                // 0x37c
            f32 pending_opponent_metric;           // 0x380
            GameObject_sLb1 *dont_avoid_character; // 0x384
            nuvec_sLb1 creature_origin;            // 0x388
            nuvec_sLb1 movement_destination;       // 0x394
            f32 movement_stopping_distance;        // 0x3a0
            nuvec_sLb1 movement_position;          // 0x3a4
            f32 mover_height;                      // 0x3b0
            i16 s3b4;                              // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                              // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                              // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            u64 route_mask; // 0x3c0
        };
    };

    u8 b3c8; // 0x3c8
    u8 pad3c9[0x5];
    u8 b3ce; // 0x3ce
    u8 pad3cf[0xb1];

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad484[0x560];

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    u8 pad9e8[0x5];

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    };

    u8 pad9ee[0xd42];
    GAMEPAD_s *p112c; // 0x1730
    u8 pad1734[0x28];
    GameObject_sLb1 *p1158; // 0x175c
    u8 pad1760[0x64];
    f32 ground_contact_grace_timer; // 0x17c4
    u8 pad17c8[0x8];
    f32 f11cc; // 0x17d0
    f32 f11d0; // 0x17d4
    u8 pad17d8[0x50];
    f32 terrain_origin_floor_offset; // 0x1828
    u8 pad182c[0x4];
    f32 fall_recovery_timer; // 0x1830
    u8 pad1834[0x6c];
    GameObjectLight_sLb1 lights[2]; // 0x18a0
    u8 pad18f8[0x18];

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1918[0xf8];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    u8 pad1a20[0x12c];
    f32 f1548; // 0x1b4c
    u8 pad1b50[0xfc];
};

struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

int qrand(void);
struct GameObject_sLb1;
i32 qrand(void);

f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

extern f32 animduration_blendouttime;

struct AnimTabs {
    u8 pad00[0x8];
    u8 **a; // 0x8
    i32 *b; // 0xc
};

void ResetCharacterIdle(GameObject_sLb1 *object, i32 mode, i32 anim) {
    char *obj = (char *)object;
    if (anim == 0x9b || anim == 0x18d || anim == 0x192) {
        return;
    }
    f32 d;
    *(f32 *)(obj + 0x98) = 0.0f;
    AnimTabs *t = *(AnimTabs **)(obj + 0x1fcc);
    *(i16 *)(obj + 0xa0) = (i16)anim;
    i32 lo = 0;
    if (t->b[(i16)anim] != 0) {
        lo = t->a[(i16)anim][0x10];
    }
    if (lo > 0) {
        i32 hi = t->a[(i16)anim][0x11];
        if (hi > lo) {
            lo += qrand() / (0xffff / (hi - lo) + 1);
        }
        *(f32 *)(obj + 0x9c) = FUN_007aef20(*(i16 *)(obj + 0x1ec8), *(i16 *)(obj + 0xa0), 0.0f, 0.0f, 0) * lo - animduration_blendouttime;
    } else {
        *(f32 *)(obj + 0x9c) = qrand() * (f64)(1.0f / 65535.0f) * 7.0 + 8.0;
    }
    if (mode > 0) {
        *(f32 *)(obj + 0x94) = 0.0f;
        if (mode > 1) {
            *(i16 *)(obj + 0xa2) = -1;
        }
    }
}

void ResetCharacterIdle(GameObject_sLb1 *object, i32 mode, i32 anim);

// from lb1 batman/unk_0041d1c0.cpp
struct nupad_s;
struct nupad_s;

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32 unused);
void Hint_SetComplete(i32 id);
extern f32 FRAMETIME;
extern i32 g_unk00ec6744;

__declspec(noinline) void FUN_00463560(char *obj) {
    if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
        ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(**(void ***)(obj + 0x1730)), 1, 0);
    }
    if (*(u32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x214) & 0x1000) {
        Hint_SetComplete(g_unk00ec6744);
    }
}

// from lij1 nu2api/nu3d/unk_006db8f0.cpp
extern "C" void NuVecCross(NUVEC *dst, const NUVEC *a, const NUVEC *b);

static void OccluderVecSub(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

struct __declspec(align(16)) VuVec_6db8f0 {
    union {
        struct {
            f32 x, y, z;
        };

        NUVEC xyz;
    };

    f32 w;

    VuVec_6db8f0() {
    }

    VuVec_6db8f0(f32 x, f32 y, f32 z, f32 w);
    f32 Dot(const VuVec_6db8f0 &o) const;
    void Cross(const VuVec_6db8f0 &a, const VuVec_6db8f0 &b);

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }

    VuVec_6db8f0 &Set(const VuVec_6db8f0 &v) {
        SetXYZW(v.x, v.y, v.z, v.w);
        return *this;
    }

    VuVec_6db8f0 operator-(const VuVec_6db8f0 &o) const {
        VuVec_6db8f0 difference;
        OccluderVecSub(difference.xyz, xyz, o.xyz);
        return difference;
    }

    VuVec_6db8f0 operator+(const VuVec_6db8f0 &o) const {
        VuVec_6db8f0 result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    VuVec_6db8f0 operator-() const {
        VuVec_6db8f0 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        result.w = 1.0f;
        return result;
    }
};

struct VuVec_6db8f0;
struct nuvec_s;

static inline void OccluderVertexSet(VuVec_6db8f0 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void PostShadowDivide(VuVec_6db8f0 &v, f32 d) {
    f32 inverse = 1.0f / d;
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

static inline VuVec_6db8f0 operator*(f32 scale, const VuVec_6db8f0 &v) {
    VuVec_6db8f0 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

static inline void OccluderCross(NUVEC *dst, const VuVec_6db8f0 &a, const VuVec_6db8f0 &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

static f32 OccluderDot(const VuVec_6db8f0 &a, const VuVec_6db8f0 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline VuVec_6db8f0::VuVec_6db8f0(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSet(this, x, y, z, w);
}

inline f32 VuVec_6db8f0::Dot(const VuVec_6db8f0 &o) const {
    return OccluderDot(*this, o);
}

inline void VuVec_6db8f0::Cross(const VuVec_6db8f0 &a, const VuVec_6db8f0 &b) {
    OccluderCross(&xyz, a, b);
}

// from saga-pc legogame/creature.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct AIPACKET;
struct GAMEPAD;
struct LEVEL_OBJECT_RUNTIME;
struct RTL_SET;
typedef struct sock_s SOCKTcs;
struct numtx_sTcs;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

struct gameobject_s;
struct NUVEC4;
void FUN_00644990(i32);
void FUN_006449c0(void);

typedef struct numtx_sTcs { // size 0x40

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
} NUMTXTcs;

void NuMtxSetScale(struct numtx_s *, struct nuvec_s *);
typedef void (*NuMtxSetScale_fn)(NUMTXTcs *matrix, NUVEC *scale);
void NuMtxTranslate(struct numtx_s *, struct nuvec_s *);
typedef void (*NuMtxTranslate_fn)(NUMTXTcs *matrix, NUVEC *translation);
struct NUGSCN_s;

typedef struct TIMER_sTcs {
    u8 pad00[0xc];
    u32 update_count; // 0xc
} TIMERTcs;

struct WORLDINFO_sTcs;
struct level_data_s;
struct CHARACTER_MODEL_LAYERS;

typedef struct animpacket_s {
    u8 pad00[0x30];
    u8 flags; // 0x30
    u8 pad31[0x13];
} ANIMPACKET;

typedef struct minianimpacket_s {
    u8 pad00[0x18];
    u8 flags; // 0x18
    u8 pad19[0xb];
} MINIANIMPACKET;

typedef struct RTL_DATA {
    u8 pad00[0x144];
} RTL_DATA;

struct RTL_DATA;
struct area_data_s;
extern struct TIMER_s GameTimer;

typedef struct sockrot_s {
    // size 0x4
    u16 x;
    u16 y; // 0x2
} SOCKROTTcs;

typedef struct sockposition_s {
    u8 pad00;
    i8 sock_index; // 0x1
    i16 segment;   // 0x2
    u8 pad04[0x4];
    NUVEC midpoint; // 0x8
    u8 pad14[0x17];
    u8 flags; // 0x2b
    u8 pad2c[0xc];
} SOCKPOSITIONTcs;

typedef struct socksys_s {
    // size 0x8
    SOCKTcs *socks;
    u8 pad04[0x4];
} SOCKSYSTcs;

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCN;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0x2];
    u8 area : 1; // 0x2
    u8 pad03[0x9];

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c

    u8 pad10[0x4];
    void *points_of_interest[16]; // 0x14
} CHARACTER_MODEL_LAYERS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x84];

    union { // size 0x30

        struct {                           // size 0x30
            NUVEC external_force;          // 0x084
            NUVEC launch_origin;           // 0x090
            NUVEC context_position_offset; // 0x09c
            f32 context_animation_timer;   // 0x0a8
            f32 unknown_770;               // 0x0ac
            u8 unknown_774[0x4];           // 0x0b0
        };

        struct {           // size 0x30
            NUVEC entry;   // 0x084
            NUVEC start;   // 0x090
            NUVEC swing;   // 0x09c
            NUVEC landing; // 0x0a8
        } zipup;           /* the zip-up context: the path from where the player grabbed on to the landing */

        struct {                 // size 0x30
            NUVEC basis[3];      // 0x084
            NUVEC drop_position; // 0x0a8
        } supercarry;            /* the super carry context: the carried blowup's offset basis and where it is put down */

        struct {                // size 0x24
            u8 pad_84[0x20];    // 0x084
            f32 obstacle_timer; // 0x0a4
        } push;                 /* the push context: the time left before the push may restart */
    }; // 0x084

    u8 padb4[0x2e];
    u16 takeover_start_angle; // 0xe2
    u8 pade4[0x2];
    i16 context_animation; // 0xe6
    u8 pade8[0x9];
    i8 character_context; // 0xf1
    u8 padf2[0x16];

    union { // size 0x4
        SOCKROTTcs sock_angles;

        struct {                   // size 0x4
            u16 sock_body_pitch;   // 0x108
            u16 sock_body_heading; // 0x10a
        };
    }; // 0x108

    MINIANIMPACKET mini_anim_packet; // 0x10c
    u8 pad130[0x10];
    NUMTXTcs locator_matrices[16]; // 0x140
    u8 pad540[0x40];
    f32 current_speed_mul;  // 0x580
    f32 current_speed_bias; // 0x584
    u8 pad588[0x4];

    union { // size 0x24
        NUVEC weapon_trail_offset;

        struct {                           // size 0x24
            u8 targeting_reserved_c50[12]; // 0x58c
            NUVEC camera_screen_position;  // 0x598
            NUVEC glow_position;           // 0x5a4
        };

        /* The force push target's attention: where its head turns and for how long. */
        struct {                            // size 0x24
            u8 attention_reserved_c50[12];  // 0x58c
            f32 head_facing;                // 0x598
            f32 attention_reserved_c60;     // 0x59c
            f32 attention_timer;            // 0x5a0
            u8 attention_reserved_c68[0xc]; // 0x5a4
        };
    }; // 0x58c

    u8 pad5b0[0x30];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x88];
    /* the shield paraphernalia (1: fully up) */
    f32 shield_scale;
    f32 shield_timer; // 0x670
    u8 pad674[0x40];
    f32 directional_seek_multiplier; // 0x6b4
    u8 pad6b8[0x2c];
    f32 keep_time; // 0x6e4
    u8 pad6e8[0x10];
    f32 hover_blend; // 0x6f8
    u8 pad6fc[0x8];
    f32 speed_boost; // 0x704
    u8 pad708[0x14];
    f32 detonator_hold_time; // 0x71c
    u8 pad720[0x14];
    NUVEC reset_velocity; // 0x734
    u8 pad740[0x1c];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    u8 pad760[0xe];
    u8 jump_variant_state; // 0x76e
    u8 pad76f[0x4];
    u8 wall_run_state;   // 0x773
    u8 shield_hitpoints; // 0x774

    union { // size 0x1
        u8 saved_hitpoints;
        u8 vehicle_secondary_hp;
        u8 protocol_interface_action;
    }; // 0x775

    u8 pad776[0x2];
    u8 in_narrow_socket; // 0x778
    u8 pad779[0xf];
} PLAYERPACKET;

typedef struct gameobject_s {
    // size 0x10d8

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad4c[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x50
    struct characterdata_s *character_data;  // 0x54
    u16 facing_angle;                        // 0x58
    u16 movement_facing_angle;               // 0x5a
    NUVEC position;                          // 0x5c
    NUVEC velocity;                          // 0x68
    u8 pad74[0xc];
    NUVEC collision_position; // 0x80
    NUVEC start_position;     // 0x8c
    NUVEC initial_position;   // 0x98
    u8 pada4[0x110];
    NUVEC last_safe_position; // 0x1b4
    u8 pad1c0[0x38];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad200[0x18];
    f32 previous_floor_height; // 0x218
    u8 pad21c[0x5c];
    u16 pitch_angle;    // 0x278
    u16 movement_angle; // 0x27a
    u16 roll_angle;     // 0x27c
    u8 pad27e[0x2];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 pad281[0x7];
    u8 model_draw_result; // 0x288

    union { // size 0x2
        u8 unknown_0289[2];

        struct {             // size 0x2
            u8 effect_flags; // 0x0289
            u8 unknown_028a; // 0x028a
        };
    }; // 0x0289

    u8 dead;               // 0x28b
    u8 origin_joint_ready; // 0x28c
    /* slot index in the object system (APIObjectCreate) */
    u8 object_id;
    u8 pad28e[0x24a];
    RTL_DATA lighting_packet; // 0x4d8
    u8 pad61c[0x54];

    union { // size 0x38
        SOCKPOSITIONTcs sock_position;

        struct {                  // size 0x30
            u8 unknown_0670;      // 0x0670
            i8 sock_index;        // 0x0671
            u8 unknown_672[0x14]; // 0x0672
            u16 yrot;             // 0x0686
            u8 unknown_688[0x4];  // 0x0688
            f32 unknown_68c;      // 0x068c
            u8 unknown_690[0x6];  // 0x0690
            u16 sock_heading;     // 0x0696
            u8 unknown_0698[8];   // 0x0698
        };
    }; // 0x0670

    u8 pad6a8[0x1c];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0xa4];

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 padef8[0x18];
    f32 offscreen_time; // 0xf10
    u8 padf14[0x1c];
    NUVEC facing_direction; // 0xf30
    u8 padf3c[0xbc];
    f32 collision_scale; // 0xff8
    u8 padffc[0x14];
    f32 invulnerable_timer; // 0x1010
    f32 reflection_height;  // 0x1014
    u8 pad1018[0x30];
    u32 layer_mask; // 0x1048
    u8 pad104c[0x2c];
    u8 contact_count;    // 0x1078
    u8 use_model_origin; // 0x1079
    u8 pad107a;
    u8 reflection_enabled; // 0x107b
    u8 pad107c[0x2];
    u8 max_hitpoints; // 0x107e
    i8 current_hp;    // 0x107f
    u8 pad1080[0x3c];
    NUVEC ai_update_position; // 0x10bc
    u8 pad10c8[0x10];
} GAMEOBJECT;

struct socksys_s;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x124];
    i32 level_idx; // 0x124
    u8 pad128[0x8];
    struct level_data_s *current_level; // 0x130
    struct area_data_s *area;           // 0x134
    u8 pad138[0x4c];
    struct NUGSCN_s *current_gscn; // 0x184
    u8 pad188[0x8c];
    struct socksys_s *sock_sys; // 0x214
    u8 pad218[0x124];
    struct RTL_SET *rtl_set; // 0x33c
    u8 pad340[0xc];
    struct LEVEL_OBJECT_RUNTIME *level_objects; // 0x34c
    u8 pad350[0x4e5c];
} WORLDINFO;

extern struct WORLDINFO_s *WORLD;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct area_data_s {
    u8 pad00[0x7a];
    u16 flags; // 0x7a
    u8 pad7c[0x20];
} AREA_DATA;

struct PLAYERPACKET;

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x220];
    u32 layer_mask; // 0x220
    u8 pad224[0xf3];

    union { // size 0x1
        i8 shield_locator;
        i8 collision_origin_joint;
    }; // 0x10d

    u8 pad318[0x16];
    u8 shield_hitpoints; // 0x32e
    u8 pad32f;
} PLAYERCHARACTERCONFIG;

struct animpacket_s;

typedef struct characterdata_s {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x24
    u8 pad28[0x18];
    u8 flags; // 0x40
    u8 pad41[0xb];
} CHARACTERDATA;

typedef struct level_data_s {
    u8 pad00[0x6c];
    u32 flags; // 0x6c
    u8 pad70[0xbc];
    f32 reflection_y; // 0x12c
} LEVELDATA;

int MatrixReflection(struct numtx_s *, int, float, float, struct numtx_s *);
typedef i32 (*MatrixReflection_fn)(NUMTXTcs *, i32, f32, f32, NUMTXTcs *);
int Draw3DObjectMtx(struct WORLDINFO_s *, int, struct numtx_s *);
typedef i32 (*Draw3DObjectMtx_fn)(WORLDINFO *, i32, NUMTXTcs *);
struct nuvec_s;
extern "C" GAMEOBJECT *player;

void ParaphernaliaShield(GAMEOBJECT *object, i32 reflection) {
    PLAYERCHARACTERCONFIG *config = object->character_data->game_character;
    i32 locator = config->shield_locator;
    NUVEC scaling;
    NUMTXTcs matrix;
    NUMTXTcs reflected;
    if (object->player.shield_hitpoints == 0 && config->shield_hitpoints > 0 && object->player.shield_timer > 0.0f) {
        if (((*(TIMERTcs *)&GameTimer).update_count & 3u) >= 2) {
            return;
        }
        scaling.x = 1.0f;
    } else {
        if (object->player.shield_scale <= 0.0f) {
            return;
        }
        scaling.x = object->player.shield_scale;
    }
    scaling.y = scaling.z = scaling.x;
    ((NuMtxSetScale_fn)NuMtxSetScale)(&matrix, &scaling);
    if (locator != -1 && object->character_model->points_of_interest[locator] != NULL) {
        ((NuMtxTranslate_fn)NuMtxTranslate)(&matrix, &object->player.locator_matrices[locator].translation);
    } else {
        ((NuMtxTranslate_fn)NuMtxTranslate)(&matrix, &object->collision_position);
    }
    ((Draw3DObjectMtx_fn)Draw3DObjectMtx)(NULL, object->player.shield_timer > 0.0f ? 0x70 : 0x6f, &matrix);
    if (reflection != 0 && ((MatrixReflection_fn)MatrixReflection)(&matrix, object->reflection_enabled, object->reflection_height,
                                                                   (*(WORLDINFO **)&WORLD)->current_level->reflection_y, &reflected)) {
        FUN_00644990(0);
        ((Draw3DObjectMtx_fn)Draw3DObjectMtx)(NULL, object->player.shield_timer > 0.0f ? 0x93 : 0x92, &reflected);
        FUN_006449c0();
    }
}

// from saga-pc legogame/creature.cpp
struct AIPACKET;
struct PLAYERCHARACTERCONFIG;
struct numtx_sTcs_464420;
extern "C" NUVEC g_unk010598c8;
void NuVecSinCosScale(float *, float, int);
typedef void (*NuVecSinCosScale_fn)(NUVEC *out, f32 magnitude, NUANG angle);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);
struct gameobject_sTcs_464420;
struct NUVEC4;

typedef struct numtx_sTcs_464420 { // size 0x40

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
} NUMTXTcs_464420;

typedef void (*NuMtxPreScale_fn)(NUMTXTcs_464420 *matrix, NUVEC *scale);
extern "C" void saga_fn_NuMtxPreRotateY(NUMTXTcs_464420 *, NUANG);
extern "C" f32 NuTrigTable[32768];
struct nuhspecial_sTcs_464420;
typedef struct nuhspecial_sTcs_464420 nuhspecial_sTcs_464420;

struct nuhspecial_sTcs_464420 {
    u8 pad00[0x4];
    NUMTXTcs_464420 *special; // 0x4
    u8 pad08[0x4];
};

struct NUGSCN_s;
struct WORLDINFO_sTcs_464420;
struct level_data_s;
struct CHARACTER_MODEL_LAYERS;
void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(MINIANIMPACKET *, i32);
typedef f32 *(*AnimPlaying_fn)(ANIMPACKET *, i32, i32, i32);

typedef struct RTL_SET {
    u8 pad00[0x4f84];
} RTL_SET;

struct RTL_DATA;
struct area_data_s;
extern "C" u32 ResetBits;
extern "C" struct area_data_s *DOGFIGHT_ADATA;

typedef struct sockrot_sTcs_464420 {
    // size 0x4
    u16 x;
    u16 y; // 0x2
} SOCKROTTcs_464420;

typedef struct socksegment_s {
    u8 pad00[0x18];
    NUVEC planes[6]; // 0x18
    NUVEC midpoint;  // 0x60
    u8 pad6c[0x14];
} SOCKSEGMENTTcs_464420;

typedef struct sockposition_sTcs_464420 {
    u8 pad00;
    i8 sock_index; // 0x1
    i16 segment;   // 0x2
    u8 pad04[0x4];
    NUVEC midpoint; // 0x8
    u8 pad14[0x17];
    u8 flags; // 0x2b
    u8 pad2c[0xc];
} SOCKPOSITIONTcs_464420;

extern "C" void FUN_007f4170(SOCKROTTcs_464420 *);
#define SOCK_FLAG_NO_CD 0x1

typedef struct sock_sTcs_464420 {
    u8 pad00[0x32];
    u8 valid; // 0x32
    u8 pad33;
    struct socksegment_s *segments; // 0x34
    u8 pad38[0x30];
    u16 flags; // 0x68
    u8 pad6a[0xd2];
} SOCKTcs_464420;

typedef struct socksys_sTcs_464420 {
    // size 0x8
    SOCKTcs_464420 *socks;
    u8 pad04[0x4];
} SOCKSYSTcs_464420;

typedef void (*ComplexSockPosition_fn)(SOCKSYSTcs_464420 *, NUVEC *, i32, i32, SOCKPOSITIONTcs_464420 *);
extern "C" i32 complexsockposition_forcesock;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_sTcs_464420 *, NUMTXTcs_464420 *);
struct GAMEPAD;
struct characterdata_s;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#define APIOBJECT_DETONATOR_WAIT_RELEASE 0x8000
#define CHARACTER_CONTEXT_DOOMED 43
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKETTcs_464420 {
    u8 pad00[0x84];

    union { // size 0x30

        struct {                           // size 0x30
            NUVEC external_force;          // 0x084
            NUVEC launch_origin;           // 0x090
            NUVEC context_position_offset; // 0x09c
            f32 context_animation_timer;   // 0x0a8
            f32 unknown_770;               // 0x0ac
            u8 unknown_774[0x4];           // 0x0b0
        };

        struct {           // size 0x30
            NUVEC entry;   // 0x084
            NUVEC start;   // 0x090
            NUVEC swing;   // 0x09c
            NUVEC landing; // 0x0a8
        } zipup;           /* the zip-up context: the path from where the player grabbed on to the landing */

        struct {                 // size 0x30
            NUVEC basis[3];      // 0x084
            NUVEC drop_position; // 0x0a8
        } supercarry;            /* the super carry context: the carried blowup's offset basis and where it is put down */

        struct {                // size 0x24
            u8 pad_84[0x20];    // 0x084
            f32 obstacle_timer; // 0x0a4
        } push;                 /* the push context: the time left before the push may restart */
    }; // 0x084

    u8 padb4[0x2e];
    u16 takeover_start_angle; // 0xe2
    u8 pade4[0x2];
    i16 context_animation; // 0xe6
    u8 pade8[0x9];
    i8 character_context; // 0xf1
    u8 padf2[0x16];

    union { // size 0x4
        SOCKROTTcs_464420 sock_angles;

        struct {                   // size 0x4
            u16 sock_body_pitch;   // 0x108
            u16 sock_body_heading; // 0x10a
        };
    }; // 0x108

    MINIANIMPACKET mini_anim_packet; // 0x10c
    u8 pad130[0x10];
    NUMTXTcs_464420 locator_matrices[16]; // 0x140
    u8 pad540[0x40];
    f32 current_speed_mul;  // 0x580
    f32 current_speed_bias; // 0x584
    u8 pad588[0x4];

    union { // size 0x24
        NUVEC weapon_trail_offset;

        struct {                           // size 0x24
            u8 targeting_reserved_c50[12]; // 0x58c
            NUVEC camera_screen_position;  // 0x598
            NUVEC glow_position;           // 0x5a4
        };

        /* The force push target's attention: where its head turns and for how long. */
        struct {                            // size 0x24
            u8 attention_reserved_c50[12];  // 0x58c
            f32 head_facing;                // 0x598
            f32 attention_reserved_c60;     // 0x59c
            f32 attention_timer;            // 0x5a0
            u8 attention_reserved_c68[0xc]; // 0x5a4
        };
    }; // 0x58c

    u8 pad5b0[0x30];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x88];
    /* the shield paraphernalia (1: fully up) */
    f32 shield_scale;
    f32 shield_timer; // 0x670
    u8 pad674[0x40];
    f32 directional_seek_multiplier; // 0x6b4
    u8 pad6b8[0x2c];
    f32 keep_time; // 0x6e4
    u8 pad6e8[0x10];
    f32 hover_blend; // 0x6f8
    u8 pad6fc[0x8];
    f32 speed_boost; // 0x704
    u8 pad708[0x14];
    f32 detonator_hold_time; // 0x71c
    u8 pad720[0x14];
    NUVEC reset_velocity; // 0x734
    u8 pad740[0x1c];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    u8 pad760[0xe];
    u8 jump_variant_state; // 0x76e
    u8 pad76f[0x4];
    u8 wall_run_state;   // 0x773
    u8 shield_hitpoints; // 0x774

    union { // size 0x1
        u8 saved_hitpoints;
        u8 vehicle_secondary_hp;
        u8 protocol_interface_action;
    }; // 0x775

    u8 pad776[0x2];
    u8 in_narrow_socket; // 0x778
    u8 pad779[0xf];
} PLAYERPACKETTcs_464420;

typedef struct gameobject_sTcs_464420 {
    // size 0x10d8

    union { // size 0x4c

        struct {                                   // size 0x4c
            struct gameobject_sTcs_464420 *objptr; // 0x0000
            AIPACKET *ai;                          // 0x0004
            ANIMPACKET anim_packet;                // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad4c[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x50
    struct characterdata_s *character_data;  // 0x54
    u16 facing_angle;                        // 0x58
    u16 movement_facing_angle;               // 0x5a
    NUVEC position;                          // 0x5c
    NUVEC velocity;                          // 0x68
    u8 pad74[0xc];
    NUVEC collision_position; // 0x80
    NUVEC start_position;     // 0x8c
    NUVEC initial_position;   // 0x98
    u8 pada4[0x110];
    NUVEC last_safe_position; // 0x1b4
    u8 pad1c0[0x38];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad200[0x18];
    f32 previous_floor_height; // 0x218
    u8 pad21c[0x5c];
    u16 pitch_angle;    // 0x278
    u16 movement_angle; // 0x27a
    u16 roll_angle;     // 0x27c
    u8 pad27e[0x2];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 pad281[0x7];
    u8 model_draw_result; // 0x288

    union { // size 0x2
        u8 unknown_0289[2];

        struct {             // size 0x2
            u8 effect_flags; // 0x0289
            u8 unknown_028a; // 0x028a
        };
    }; // 0x0289

    u8 dead;               // 0x28b
    u8 origin_joint_ready; // 0x28c
    /* slot index in the object system (APIObjectCreate) */
    u8 object_id;
    u8 pad28e[0x24a];
    RTL_DATA lighting_packet; // 0x4d8
    u8 pad61c[0x54];

    union { // size 0x38
        SOCKPOSITIONTcs_464420 sock_position;

        struct {                  // size 0x30
            u8 unknown_0670;      // 0x0670
            i8 sock_index;        // 0x0671
            u8 unknown_672[0x14]; // 0x0672
            u16 yrot;             // 0x0686
            u8 unknown_688[0x4];  // 0x0688
            f32 unknown_68c;      // 0x068c
            u8 unknown_690[0x6];  // 0x0690
            u16 sock_heading;     // 0x0696
            u8 unknown_0698[8];   // 0x0698
        };
    }; // 0x0670

    u8 pad6a8[0x1c];
    PLAYERPACKETTcs_464420 player; // 0x6c4
    u8 pade4c[0xa4];

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 padef8[0x18];
    f32 offscreen_time; // 0xf10
    u8 padf14[0x1c];
    NUVEC facing_direction; // 0xf30
    u8 padf3c[0xbc];
    f32 collision_scale; // 0xff8
    u8 padffc[0x14];
    f32 invulnerable_timer; // 0x1010
    f32 reflection_height;  // 0x1014
    u8 pad1018[0x30];
    u32 layer_mask; // 0x1048
    u8 pad104c[0x2c];
    u8 contact_count;    // 0x1078
    u8 use_model_origin; // 0x1079
    u8 pad107a;
    u8 reflection_enabled; // 0x107b
    u8 pad107c[0x2];
    u8 max_hitpoints; // 0x107e
    i8 current_hp;    // 0x107f
    u8 pad1080[0x3c];
    NUVEC ai_update_position; // 0x10bc
    u8 pad10c8[0x10];
} GAMEOBJECTTcs_464420;

struct LEVEL_OBJECT_RUNTIME;
struct socksys_sTcs_464420;

typedef struct WORLDINFO_sTcs_464420 {
    u8 pad00[0x124];
    i32 level_idx; // 0x124
    u8 pad128[0x8];
    struct level_data_s *current_level; // 0x130
    struct area_data_s *area;           // 0x134
    u8 pad138[0x4c];
    struct NUGSCN_s *current_gscn; // 0x184
    u8 pad188[0x8c];
    struct socksys_sTcs_464420 *sock_sys; // 0x214
    u8 pad218[0x124];
    struct RTL_SET *rtl_set; // 0x33c
    u8 pad340[0xc];
    struct LEVEL_OBJECT_RUNTIME *level_objects; // 0x34c
    u8 pad350[0x4e5c];
} WORLDINFOTcs_464420;

typedef struct RUMBLE_PACKET_RESOURCE {
    u8 pad00[0x10];
    u8 active; // 0x10
    u8 pad11[0x3];
} RUMBLE_PACKET_RESOURCE;

extern "C" f32 GetHoverPosY(GAMEOBJECTTcs_464420 *object);
extern "C" i32 DEFAULT_PLAYERHITPOINTS;
extern NUVEC plr_lastpos;

typedef struct player_position_record_s {
    // size 0x10
    NUVEC *position;
    u8 pad04[0x8];
    i16 angle; // 0xc
    u8 pad0e[0x2];
} PLAYER_POSITION_RECORD;

struct nuvec_s *Player_StartPos(struct GameObject_s *);
typedef NUVEC *(*Player_StartPos_fn)(GAMEOBJECTTcs_464420 *);
extern struct PLAYERSTARTENTRY_s PlayerStart[];
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKETTcs_464420;

typedef struct GAMEPAD {
    u8 pad00[0x40];
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    u8 pad54[0x6];

    union { // size 0x2
        u16 runtime_flags;

        struct {               // size 0x2
            u16 allocated : 1; // 0x5a:0 (GamePad_Allocate)
            u16 : 2;           // 0x5a:1
            u16 waggle : 1;    // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 12;          // 0x5a:4
        };
    }; // 0x5a

    u8 pad5c[0x4];
} GAMEPAD;

extern "C" f32 FindGunshipHoverHeight(struct gameobject_sTcs_464420 *);
void CurrentStart(struct GameObject_s *, int, int);
typedef void (*CurrentStart_fn)(struct gameobject_sTcs_464420 *object, i32 allow_any_level, i32 use_socket_rotation);
float FUN_0057e380(struct GameObject_sLb1 *, float);
typedef f32 (*FUN_0057e380_fn)(struct gameobject_sTcs_464420 *, f32);
struct animpacket_s;
#define CHARACTER_MODEL_VEHICLE 0x2000
int FUN_007f3860(struct GameObject_s *, struct SOCKSYS_s *, int);
typedef i32 (*FUN_007f3860_fn)(GAMEOBJECTTcs_464420 *, SOCKSYSTcs_464420 *, i32);

typedef struct LEVEL_OBJECT_RUNTIME {
    u8 pad00[0x1f7c];
    // size 0x10
    nuhspecial_sTcs_464420 special;
    u8 pad1f88[0x2];
    u8 active; // 0x1f8a
    u8 pad1f8b;
} LEVEL_OBJECT_RUNTIME;

typedef void (*ResetPlayerMoves_fn_464420)(struct GameObject_s *);
void ResetPlayerMoves(GameObject_s *object_);
typedef void (*ResetPlayerMoves_fn)(GAMEOBJECTTcs_464420 *);
extern "C" void ResetPlayerAI(GAMEOBJECTTcs_464420 *);
typedef f32 (*AnimListFrame_fn)(CHARACTER_MODEL_LAYERS *, i32, i32);
extern "C" void ResetRumble(RUMBLE_PACKET_RESOURCE *);
extern "C" void GizForce_ResetLOS(struct gameobject_sTcs_464420 *);

void PortalGameObject(struct GameObject_s *, int, int, i16, struct nugscn_s *);
typedef void (*PortalGameObject_fn)(GAMEOBJECTTcs_464420 *, i32, i32, i16, NUGSCN *);

extern "C" void GameObjectDimensions(GAMEOBJECTTcs_464420 *);
extern "C" void GetTopBot(GAMEOBJECTTcs_464420 *);
void GameObjectOrigin(struct GameObject_s *);
typedef void (*GameObjectOrigin_fn)(GAMEOBJECTTcs_464420 *);
typedef i32 (*MatrixReflection_fn_464420)(NUMTXTcs_464420 *, i32, f32, f32, NUMTXTcs_464420 *);
extern "C" i32 Door_NextSock;
void FUN_0083bd40(void *, void *, void *);
typedef void (*FUN_0083bd40_fn)(NUVEC *, struct RTL_DATA *, void *);
void InitSurfaceInfo(struct GameObject_s *);
typedef void (*InitSurfaceInfo_fn)(GAMEOBJECTTcs_464420 *object);
int SetObjOnSurface(struct GameObject_s *, int);
typedef i32 (*SetObjOnSurface_fn)(GAMEOBJECTTcs_464420 *object, i32 mode);
extern "C" struct area_data_s *BONUS_GUNSHIP_ADATA;
struct nuvec_s;

typedef union levflag_u { // size 0x10
    i32 words[4];
    u8 bytes[16];

    struct {               // size 0x2
        u8 state;          // 0x0
        u8 mushroom_state; // 0x1
    } podrace;

    struct {          // size 0x2
        u8 progress;  // 0x0
        u8 secondary; // 0x1
    } gunship;

    struct {                  // size 0x1
        u8 starfighter_state; // 0x0
    } cruiser;

    struct {        // size 0x1
        u8 started; // 0x0
    } cloud_city;

    struct {               // size 0x9
        u8 first;          // 0x0
        u8 light_flags[4]; // 0x1
        u8 arrow_flags[4]; // 0x5
    } emperor_fight;
} LEVFLAG;

extern "C" LEVFLAG LevFlag;
extern "C" struct level_data_s *BONUS_GUNSHIPA_LDATA;
float FUN_007ad2f0(struct CHARACTERMODEL_s *, int);
typedef f32 (*FUN_007ad2f0_fn)(void *);
extern "C" i32 movegamecamera_forcesock;
void ResetPlayerAI(GAMEOBJECTTcs_464420 *object);

void ParaphernaliaRemove(GAMEOBJECTTcs_464420 *object, i32 model, i32 locator, i32 reflection) {
    NUVEC scaling;
    NUMTXTcs_464420 matrix;
    NUMTXTcs_464420 reflected;
    f32 *frame;
    f32 end;
    f32 start;
    f32 fade_start;
    f32 fade_end;
    i32 extra_model;
    if ((*(WORLDINFOTcs_464420 **)&WORLD)->level_objects[model].active == 0 || locator == -1 ||
        object->character_model->points_of_interest[locator] == NULL) {
        return;
    }
    frame = ((AnimPlaying_fn)AnimPlaying)(&object->anim_packet, object->player.context_animation, 1, 0);
    if (frame == NULL) {
        return;
    }
    end = ((FUN_007ad2f0_fn)FUN_007ad2f0)(object->character_model->model_data_b[object->player.context_animation]);
    start = ((AnimListFrame_fn)AnimListFrame)(object->character_model, object->player.context_animation, 0);
    if (start >= end) {
        return;
    }
    if (start < 1.0f) {
        start = 1.0f;
    }
    if (*frame < start) {
        return;
    }
    fade_start = ((AnimListFrame_fn)AnimListFrame)(object->character_model, object->player.context_animation, 1);
    if (fade_start <= start) {
        return;
    }
    fade_end = ((AnimListFrame_fn)AnimListFrame)(object->character_model, object->player.context_animation, 2);
    if (fade_end < fade_start) {
        fade_end = fade_start;
    }
    if (end < fade_start) {
        fade_start = end;
    }
    if (end < fade_end) {
        fade_end = end;
    }
    if (*frame <= fade_start) {
        scaling.x = 1.0f;
    } else {
        if (!(*frame < fade_end) || !(fade_start < fade_end)) {
            return;
        }
        scaling.x = 1.0f - (*frame - fade_start) / (fade_end - fade_start);
    }
    scaling.y = scaling.z = scaling.x;
    matrix = object->player.locator_matrices[locator];
    if (model == 0xec) {
        extra_model = 0xed;
        saga_fn_NuMtxPreRotateY(&matrix, object->player.takeover_start_angle);
    } else {
        extra_model = -1;
    }
    ((NuMtxPreScale_fn)NuMtxPreScale)(&matrix, &scaling);
    ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&(*(WORLDINFOTcs_464420 **)&WORLD)->level_objects[model].special, &matrix);
    if (extra_model != -1 && (*(WORLDINFOTcs_464420 **)&WORLD)->level_objects[extra_model].active != 0) {
        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&(*(WORLDINFOTcs_464420 **)&WORLD)->level_objects[extra_model].special, &matrix);
    }
    if (reflection != 0 &&
        ((MatrixReflection_fn_464420)MatrixReflection)(&matrix, object->reflection_enabled, object->reflection_height,
                                                       (*(WORLDINFOTcs_464420 **)&WORLD)->current_level->reflection_y, &reflected)) {
        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&(*(WORLDINFOTcs_464420 **)&WORLD)->level_objects[model].special, &reflected);
        /* Draws the attachment with the unreflected matrix here. */
        if (extra_model != -1 && (*(WORLDINFOTcs_464420 **)&WORLD)->level_objects[extra_model].active != 0) {
            ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&(*(WORLDINFOTcs_464420 **)&WORLD)->level_objects[extra_model].special, &matrix);
        }
    }
}

void ResetPlayer(char *object_, i32 reset_moves, struct nuvec_s *position_, i32 snap_to_surface) {
    GAMEOBJECTTcs_464420 *object = (GAMEOBJECTTcs_464420 *)object_;
    NUVEC *position = (NUVEC *)position_;
    f32 surface_y = 2000000.0f;
    i32 restore_hitpoints;
    i32 player_index;
    PLAYER_POSITION_RECORD *starts = ((PLAYER_POSITION_RECORD *)&PlayerStart);
    if (object == NULL) {
        return;
    }
    restore_hitpoints = object->player_index != -1 && object->player.character_context == CHARACTER_CONTEXT_DOOMED;
    if (reset_moves != 0) {
        if (position == NULL) {
            position = ((Player_StartPos_fn)Player_StartPos)(object);
        }
        if (position != NULL) {
            object->position = *position;
        }
        if (object->player_index != -1) {
            object->flags_ef4 |= 0x40;
        }
        ((ResetPlayerMoves_fn)((ResetPlayerMoves_fn_464420)ResetPlayerMoves))(object);
        object->collision_position = object->position;
        object->initial_position = object->position;
        plr_lastpos = object->collision_position;
        object->start_position = object->collision_position;
        object->player.reset_velocity = g_unk010598c8;
        object->velocity = object->player.reset_velocity;
        GetTopBot(object);
        GameObjectDimensions(object);
        object->player.flags_e20 &= ~0x08000000u;
        object->use_model_origin = 0;
        object->origin_joint_ready = 0;
        ((GameObjectOrigin_fn)GameObjectOrigin)(object);
        ResetRumble(&object->player.pad->rumble);
        ((FUN_0083bd40_fn)FUN_0083bd40)(&object->position, &object->lighting_packet, (*(WORLDINFOTcs_464420 **)&WORLD)->rtl_set);
        ((FUN_007a9e50_fn)FUN_007a9e50)(&object->player.mini_anim_packet, -1);
        object->sock_position.sock_index = -1;
        object->sock_position.segment = -1;
        if ((*(WORLDINFOTcs_464420 **)&WORLD)->sock_sys != NULL) {
            if (Door_NextSock != -1 && (*(WORLDINFOTcs_464420 **)&WORLD)->sock_sys->socks[Door_NextSock].valid != 0) {
                complexsockposition_forcesock = Door_NextSock;
                movegamecamera_forcesock = Door_NextSock;
            }
            ((ComplexSockPosition_fn)ComplexSockPosition)((*(WORLDINFOTcs_464420 **)&WORLD)->sock_sys, &object->position,
                                                          object->sock_position.sock_index, object->sock_position.segment,
                                                          &object->sock_position);
            FUN_007f4170(&object->player.sock_angles);
            i32 sock_index = object->sock_position.sock_index;
            if (object->player_index < 2 && sock_index != -1) {
                if (BONUS_GUNSHIP_ADATA != NULL && (*(WORLDINFOTcs_464420 **)&WORLD)->area == BONUS_GUNSHIP_ADATA) {
                    object->position = object->sock_position.midpoint;
                    surface_y = FindGunshipHoverHeight(object);
                    snap_to_surface = 0;
                    if ((*(WORLDINFOTcs_464420 **)&WORLD)->current_level == BONUS_GUNSHIPA_LDATA && (LevFlag.words[0] & 0xff) != 0) {
                        object->position.x = (f32)((f64)object->position.x + 12.0);
                    }
                } else if (DOGFIGHT_ADATA != NULL && (*(WORLDINFOTcs_464420 **)&WORLD)->area == DOGFIGHT_ADATA) {
                    if (((*(WORLDINFOTcs_464420 **)&WORLD)->sock_sys->socks[sock_index].flags & SOCK_FLAG_NO_CD) == 0) {
                        object->position = object->sock_position.midpoint;
                        if (((struct gameobject_sTcs_464420 **)&Player)[0] != NULL &&
                            (((struct gameobject_sTcs_464420 **)&Player)[0]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 &&
                            ((struct gameobject_sTcs_464420 **)&Player)[1] != NULL &&
                            (((struct gameobject_sTcs_464420 **)&Player)[1]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
                            NUVEC offset;
                            f32 side = object == ((struct gameobject_sTcs_464420 **)&Player)[0] ? -1.0f : 1.0f;
                            NuVecNorm(&offset, &(*(WORLDINFOTcs_464420 **)&WORLD)
                                                    ->sock_sys->socks[sock_index]
                                                    .segments[object->sock_position.segment]
                                                    .planes[4]);
                            NuVecScale(&offset, &offset, side);
                            ((NuVecAdd_fn)NuVecAdd)(&object->position, &object->position, &offset);
                        }
                        object->collision_position = object->position;
                        object->initial_position = object->position;
                        plr_lastpos = object->collision_position;
                        object->start_position = object->collision_position;
                    }
                    snap_to_surface = 0;
                }
            }
        }
        if (object->player_index >= 0 && object->player_index < 8) {
            player_index = object->player_index;
        } else {
            player_index = object->object_id;
        }
        object->pitch_angle = 0;
        object->movement_angle = object->facing_angle = object->movement_facing_angle = (u16)starts[player_index].angle;
        object->roll_angle = 0;
        ((NuVecSinCosScale_fn)NuVecSinCosScale)(&object->facing_direction, 1.0f, object->facing_angle);
        object->player.current_speed_mul = 1.0f;
        object->player.current_speed_bias = 0.0f;
        ((CurrentStart_fn)CurrentStart)(object, 0, 1);
        object->player.flags_e20 &= ~0x08000000u;
        object->flags_ef0 &= ~0x02040000u;
        object->model_draw_result = 1;
        object->use_model_origin = 0;
        object->origin_joint_ready = 0;
        object->contact_count = 0;
        ((InitSurfaceInfo_fn)InitSurfaceInfo)(object);
        if ((f64)surface_y == 2000000.0) {
            surface_y = GetHoverPosY(object);
        }
        if (snap_to_surface != 0 && (object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0) {
            ((SetObjOnSurface_fn)SetObjOnSurface)(object, 0);
        } else if ((f64)surface_y != 2000000.0) {
            object->position.y = surface_y;
            object->collision_position = object->position;
            object->initial_position = object->position;
            plr_lastpos = object->collision_position;
            object->start_position = object->collision_position;
        }
        GizForce_ResetLOS(object);
        ((PortalGameObject_fn)PortalGameObject)(object, 1, 1, -1, (*(WORLDINFOTcs_464420 **)&WORLD)->current_gscn);
        if ((ResetBits & 2) != 0 || object->dead != 0 || restore_hitpoints != 0) {
            object->current_hp = DEFAULT_PLAYERHITPOINTS;
            if (object->current_hp > object->max_hitpoints) {
                object->current_hp = (i8)object->max_hitpoints;
            }
            object->player.vehicle_secondary_hp = 4;
        }
        if ((ResetBits & 8) != 0) {
            if (PlayerProgress[object->player_index].jump_variant != 0) {
                object->player.jump_variant_state = 1;
            }
            object->player.vehicle_secondary_hp = PlayerProgress[object->player_index].saved_hitpoints;
        }
        ResetPlayerAI(object);
        object->last_safe_position = object->position;
        object->ai_update_position = object->position;
        if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
            object->player.in_narrow_socket = ((FUN_007f3860_fn)FUN_007f3860)(object, (*(WORLDINFOTcs_464420 **)&WORLD)->sock_sys,
                                                                              (*(WORLDINFOTcs_464420 **)&WORLD)->level_idx);
            object->player.speed_boost = ((FUN_0057e380_fn)FUN_0057e380)(object, 0.0f);
        } else {
            object->player.speed_boost = 0.0f;
        }
        if (object->player.speed_boost > 0.0f) {
            object->velocity.x = NuTrigTable[object->facing_angle >> 1] * object->player.speed_boost;
            object->velocity.z = NuTrigTable[((object->facing_angle + 0x4000) >> 1) & 0x7fff] * object->player.speed_boost;
        }
    } else {
        object->player.speed_boost = 0.0f;
    }
    object->flags_1fc_word &= 0xfffdfa83u;
    object->collision_scale = 1.0f;
    object->flags_ef0 |= 0x80;
    object->invulnerable_timer = 0.0f;
    object->player.keep_time = 0.0f;
    object->player.directional_seek_multiplier = 1.0f;
    object->dead = 0;
    object->player.wall_run_state = 0;
    object->previous_floor_height = 2000000.0f;
    object->effect_flags = 0;
    // MATCH-EXCEPTION: the original clears bit 8 as or 0x100 then xor 0x100 in a register; a plain &= ~0x100
    // emits a memory and.
    object->flags_1f8 |= 0x100;
    object->flags_1f8 ^= 0x100;
    object->player.flags_e20 |= APIOBJECT_DETONATOR_WAIT_RELEASE;
    object->player.hover_blend = 0.0f;
    object->offscreen_time = 0.0f;
    object->player.camera_screen_position.z = -1.0f;
    object->player.detonator_hold_time = 0.0f;
}

void ConfigureComplexShadow(UnkShadowObj *object) {
    NUVEC direction;
    f32 distance;
    if (object != NULL) {
        direction.x = 65536.0f;
        direction.y = object->y;
        direction.z = object->floor_height - 0.1f;
    } else {
        direction.x = 0.0f;
        direction.y = -ComplexShadowBase * 0.25;
        direction.z = 0.0f;
    }
    distance = VehicleArea != 0 ? 150.0f : 30.0f;
    NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;

struct Unk426f80Obj {
    u8 pad00[0x18d4 - 0x0];
    f32 powerup_time;
};

struct GameObject_s;

static void FUN_00465250(char *obj) {
    *(u32 *)(obj + 0x1584) = 0x81;
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b54[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b50[qrand() / 21846];
    *(u32 *)(obj + 0x1584) |= 1 << g_unk00936b4c[qrand() / 21846];
}

// from lb1 batman/unk_0041d1c0.cpp
struct GAMEPAD_s;
struct NuDynamicLight;
struct Unk_GameObject54;

extern struct GameObject_s *Player[];

struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object) {
    struct gameobject_s *other = 0;
    if (object == (gameobject_s *)Player[0]) {
        other = (gameobject_s *)Player[1];
    } else if (object == (gameobject_s *)Player[1]) {
        other = (gameobject_s *)Player[0];
    } else {
        return 0;
    }
    if (other != 0) {
        if (*(u32 *)((u8 *)other + 0x4c) & 0x100) {
            return other;
        }
    }
    return 0;
}

// from saga-pc legogame/creature.cpp
struct AIPACKET;
struct CHARACTER_MODEL_LAYERS;
struct GAMEPAD;
struct PLAYERCHARACTERCONFIG;
struct numtx_sTcs_465250;
struct gameobject_sTcs_465250;
struct NUVEC4;

typedef struct numtx_sTcs_465250 { // size 0x40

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
} NUMTXTcs_465250;

struct RTL_DATA;

typedef struct sockrot_sTcs_465250 {
    // size 0x4
    u16 x;
    u16 y; // 0x2
} SOCKROTTcs_465250;

typedef struct sockposition_sTcs_465250 {
    u8 pad00;
    i8 sock_index; // 0x1
    i16 segment;   // 0x2
    u8 pad04[0x4];
    NUVEC midpoint; // 0x8
    u8 pad14[0x17];
    u8 flags; // 0x2b
    u8 pad2c[0xc];
} SOCKPOSITIONTcs_465250;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct characterdata_s;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKETTcs_465250 {
    u8 pad00[0x84];

    union { // size 0x30

        struct {                           // size 0x30
            NUVEC external_force;          // 0x084
            NUVEC launch_origin;           // 0x090
            NUVEC context_position_offset; // 0x09c
            f32 context_animation_timer;   // 0x0a8
            f32 unknown_770;               // 0x0ac
            u8 unknown_774[0x4];           // 0x0b0
        };

        struct {           // size 0x30
            NUVEC entry;   // 0x084
            NUVEC start;   // 0x090
            NUVEC swing;   // 0x09c
            NUVEC landing; // 0x0a8
        } zipup;           /* the zip-up context: the path from where the player grabbed on to the landing */

        struct {                 // size 0x30
            NUVEC basis[3];      // 0x084
            NUVEC drop_position; // 0x0a8
        } supercarry;            /* the super carry context: the carried blowup's offset basis and where it is put down */

        struct {                // size 0x24
            u8 pad_84[0x20];    // 0x084
            f32 obstacle_timer; // 0x0a4
        } push;                 /* the push context: the time left before the push may restart */
    }; // 0x084

    u8 padb4[0x2e];
    u16 takeover_start_angle; // 0xe2
    u8 pade4[0x2];
    i16 context_animation; // 0xe6
    u8 pade8[0x9];
    i8 character_context; // 0xf1
    u8 padf2[0x16];

    union { // size 0x4
        SOCKROTTcs_465250 sock_angles;

        struct {                   // size 0x4
            u16 sock_body_pitch;   // 0x108
            u16 sock_body_heading; // 0x10a
        };
    }; // 0x108

    MINIANIMPACKET mini_anim_packet; // 0x10c
    u8 pad130[0x10];
    NUMTXTcs_465250 locator_matrices[16]; // 0x140
    u8 pad540[0x40];
    f32 current_speed_mul;  // 0x580
    f32 current_speed_bias; // 0x584
    u8 pad588[0x4];

    union { // size 0x24
        NUVEC weapon_trail_offset;

        struct {                           // size 0x24
            u8 targeting_reserved_c50[12]; // 0x58c
            NUVEC camera_screen_position;  // 0x598
            NUVEC glow_position;           // 0x5a4
        };

        /* The force push target's attention: where its head turns and for how long. */
        struct {                            // size 0x24
            u8 attention_reserved_c50[12];  // 0x58c
            f32 head_facing;                // 0x598
            f32 attention_reserved_c60;     // 0x59c
            f32 attention_timer;            // 0x5a0
            u8 attention_reserved_c68[0xc]; // 0x5a4
        };
    }; // 0x58c

    u8 pad5b0[0x30];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x88];
    /* the shield paraphernalia (1: fully up) */
    f32 shield_scale;
    f32 shield_timer; // 0x670
    u8 pad674[0x40];
    f32 directional_seek_multiplier; // 0x6b4
    u8 pad6b8[0x2c];
    f32 keep_time; // 0x6e4
    u8 pad6e8[0x10];
    f32 hover_blend; // 0x6f8
    u8 pad6fc[0x8];
    f32 speed_boost; // 0x704
    u8 pad708[0x14];
    f32 detonator_hold_time; // 0x71c
    u8 pad720[0x14];
    NUVEC reset_velocity; // 0x734
    u8 pad740[0x1c];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    u8 pad760[0xe];
    u8 jump_variant_state; // 0x76e
    u8 pad76f[0x4];
    u8 wall_run_state;   // 0x773
    u8 shield_hitpoints; // 0x774

    union { // size 0x1
        u8 saved_hitpoints;
        u8 vehicle_secondary_hp;
        u8 protocol_interface_action;
    }; // 0x775

    u8 pad776[0x2];
    u8 in_narrow_socket; // 0x778
    u8 pad779[0xf];
} PLAYERPACKETTcs_465250;

typedef struct gameobject_sTcs_465250 {
    // size 0x10d8

    union { // size 0x4c

        struct {                                   // size 0x4c
            struct gameobject_sTcs_465250 *objptr; // 0x0000
            AIPACKET *ai;                          // 0x0004
            ANIMPACKET anim_packet;                // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad4c[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x50
    struct characterdata_s *character_data;  // 0x54
    u16 facing_angle;                        // 0x58
    u16 movement_facing_angle;               // 0x5a
    NUVEC position;                          // 0x5c
    NUVEC velocity;                          // 0x68
    u8 pad74[0xc];
    NUVEC collision_position; // 0x80
    NUVEC start_position;     // 0x8c
    NUVEC initial_position;   // 0x98
    u8 pada4[0x110];
    NUVEC last_safe_position; // 0x1b4
    u8 pad1c0[0x38];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad200[0x18];
    f32 previous_floor_height; // 0x218
    u8 pad21c[0x5c];
    u16 pitch_angle;    // 0x278
    u16 movement_angle; // 0x27a
    u16 roll_angle;     // 0x27c
    u8 pad27e[0x2];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 pad281[0x7];
    u8 model_draw_result; // 0x288

    union { // size 0x2
        u8 unknown_0289[2];

        struct {             // size 0x2
            u8 effect_flags; // 0x0289
            u8 unknown_028a; // 0x028a
        };
    }; // 0x0289

    u8 dead;               // 0x28b
    u8 origin_joint_ready; // 0x28c
    /* slot index in the object system (APIObjectCreate) */
    u8 object_id;
    u8 pad28e[0x24a];
    RTL_DATA lighting_packet; // 0x4d8
    u8 pad61c[0x54];

    union { // size 0x38
        SOCKPOSITIONTcs_465250 sock_position;

        struct {                  // size 0x30
            u8 unknown_0670;      // 0x0670
            i8 sock_index;        // 0x0671
            u8 unknown_672[0x14]; // 0x0672
            u16 yrot;             // 0x0686
            u8 unknown_688[0x4];  // 0x0688
            f32 unknown_68c;      // 0x068c
            u8 unknown_690[0x6];  // 0x0690
            u16 sock_heading;     // 0x0696
            u8 unknown_0698[8];   // 0x0698
        };
    }; // 0x0670

    u8 pad6a8[0x1c];
    PLAYERPACKETTcs_465250 player; // 0x6c4
    u8 pade4c[0xa4];

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 padef8[0x18];
    f32 offscreen_time; // 0xf10
    u8 padf14[0x1c];
    NUVEC facing_direction; // 0xf30
    u8 padf3c[0xbc];
    f32 collision_scale; // 0xff8
    u8 padffc[0x14];
    f32 invulnerable_timer; // 0x1010
    f32 reflection_height;  // 0x1014
    u8 pad1018[0x30];
    u32 layer_mask; // 0x1048
    u8 pad104c[0x2c];
    u8 contact_count;    // 0x1078
    u8 use_model_origin; // 0x1079
    u8 pad107a;
    u8 reflection_enabled; // 0x107b
    u8 pad107c[0x2];
    u8 max_hitpoints; // 0x107e
    i8 current_hp;    // 0x107f
    u8 pad1080[0x3c];
    NUVEC ai_update_position; // 0x10bc
    u8 pad10c8[0x10];
} GAMEOBJECTTcs_465250;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKETTcs_465250;
struct animpacket_s;
struct nuvec_s;

void SetLayersCantina(GAMEOBJECTTcs_465250 *object) {
    static u8 CreatureCantinaLegs[3] = {2, 5, 8};
    static u8 CreatureCantinaBody[3] = {1, 4, 7};
    static u8 CreatureCantinaHead[3] = {0, 3, 6};
    object->layer_mask = 0;
    object->layer_mask |= 1u << CreatureCantinaHead[qrand() / 0x5556];
    object->layer_mask |= 1u << CreatureCantinaBody[qrand() / 0x5556];
    object->layer_mask |= 1u << CreatureCantinaLegs[qrand() / 0x5556];
}

i32 FUN_00465310(Unk426f80Obj *obj) {
    if (Cheat_IsOn(&g_unk00dfb180[CHEAT_SUPERSABRES])) {
        return 1;
    }
    if (obj != NULL && obj->powerup_time > 0.0f) {
        return 1;
    }
    return 0;
}

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

extern nuvec_s v000;
extern f32 TOGGLEHOLDTIME;
void FUN_00423780(char *object, i32 a);

void FUN_0041db30(GameObject_s *obj, void *unused);

void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 anim);

void FUN_004b8c10(GameObject_s *object, i32 a);

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet);

void SetFlicker(GameObject_s *object, f32 duration);

void ResetCoinPacket(COINPACKET_s *packet);

void ResetPlayerMoves(GameObject_s *object_) {
    char *object = (char *)object_;
    char *character_data;
    FUN_00423780(object, 1);
    FUN_0041db30((GameObject_s *)object, OF(char *, object, 0x1fd0));
    OF(f32, object, 0x1e80) = 0.0f;
    OF(nuvec_s, object, 0x214c) = v000;
    OF(f32, object, 0x1848) = 0.0f;
    OF(f32, object, 0x1878) = TOGGLEHOLDTIME;
    OF(u32, object, 0x1410) |= 0x800;
    ResetCharacterIdle((GameObject_s *)object, 2, OF(i16, object, 0x1f68));
    if (OF(void *, OF(char *, OF(char *, object, 0x1fcc), 0xc), OF(i16, object, 0x1f68) * 4) != NULL) {
        ResetAnimPacket((ANIMPACKET_s *)(object + 0x1fa8), OF(i16, object, 0x1f68));
        SetAnimTimeRandom((CHARACTERMODEL_s *)OF(void *, object, 0x1fcc), (ANIMPACKET_s *)(object + 0x1fa8));
    } else {
        ResetAnimPacket((ANIMPACKET_s *)(object + 0x1fa8), -1);
    }
    character_data = OF(char *, object, 0x1fd0);
    OF(u8, object, 0x2184) = 0;
    OF(u8, object, 0x6d) = 0;
    OF(f32, object, 0x2018) = OF(f32, character_data, 0x40);
    OF(f32, object, 0x1e34) = OF(f32, character_data, 0x34);
    OF(f32, object, 0x1e28) = OF(f32, character_data, 0x38);
    OF(f32, object, 0x1e2c) = OF(f32, character_data, 0x3c);
    ScaleGameObject((GameObject_s *)object);
    OF(f32, object, 0x1e38) = 0.0f;
    SetFlicker((GameObject_s *)object, 0.0f);
    ResetCoinPacket((COINPACKET_s *)OF(void *, object, 0x9fc));
    OF(u32, object, 0x1fc) &= ~0x2000u;
    OF(f32, object, 0x44) = 0.0f;
    FUN_004b8c10((GameObject_s *)object, 1);
    OF(u32, object, 0x1eb0) = 0;
}

struct AISYS_s;
struct GameObject_s;
extern i32 HIGHGAMEOBJECT;
extern WORLDINFO_s *WORLD;
extern nuvec_s v000;
void ResetPlayerMoves(GameObject_s *object);

extern i32 FreePlay;
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position, i32 snap_to_surface);

// from saga-pc legogame/creature.cpp
extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
    i32 i;
    NUVEC offset = {0.0f, 0.0f, 0.2f};
    for (i = 0; i < g_unk01056ac0; i++) {
        NUVEC position = {x, y, z};
        NuVecAdd(&position, &position, &offset);
        ResetPlayer((char *)Player[i], 1, &position, 1);
        NuVecRotateY(&offset, &offset, 0x2000);
    }
}

void FUN_00461cc0(char *object);

extern f32 FRAMETIME;
i32 FUN_00465310(Unk426f80Obj *obj);

struct ANIMPACKET_s;
typedef void (*PostAnimateFn)(char *);
