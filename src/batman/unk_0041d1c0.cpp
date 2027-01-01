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
