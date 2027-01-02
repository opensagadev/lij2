// from saga-pc legogame/gizactions.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct gameobject_s;
struct WORLDINFO_s;
struct level_progress_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x80];
    NUVEC collision_position; // 0x80
    u8 pad8c[0xfd8];
    i16 id; // 0x1064
    u8 pad1066[0x72];
} GAMEOBJECT;

extern struct WORLDINFO_s *WORLD;
struct FLOWBOX;
struct GIZFLOW;
struct GIZMOPICKUP;
typedef struct GIZMOPICKUPRUNTIMESYS_s GIZMOPICKUPRUNTIMESYS_s;

struct GIZMOPICKUPRUNTIMESYS_s {
    // size 0x1c
    struct GIZMOPICKUP *pickups;
    u8 pad04[0x4];
    i32 pickup_count; // 0x8
    u8 pad0c[0x10];
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct GIZFLOW {
    u8 pad00[0x4];
    i32 flowbox_count;         // 0x4
    struct FLOWBOX *flowboxes; // 0x8
    u8 pad0c[0x4];
} GIZFLOW;

typedef struct FLOWBOX FLOWBOX;

struct FLOWBOX {
    u8 pad00[0xa];

    union { // size 0x2
        u16 state_flags;

        struct {                       // size 0x2
            u16 enabled : 1;           // 0x0a:0
            u16 finished : 1;          // 0x0a:1
            u16 start_invisible : 1;   // 0x0a:2
            u16 end_invisible : 1;     // 0x0a:3
            u16 end_deactivated : 1;   // 0x0a:4
            u16 latched : 1;           // 0x0a:5
            u16 reverse : 1;           // 0x0a:6
            u16 reverse_invisible : 1; // 0x0a:7
            u16 triggered : 1;         // 0x0a:8
            u16 monitor_inputs : 1;    // 0x0a:9
            u16 output_state : 1;      // 0x0a:10
            u16 unknown_0a_11 : 1;     // 0x0a:11
            u16 output_only : 1;       // 0x0a:12
            u16 freeplay : 1;          // 0x0a:13
            u16 story_mode : 1;        // 0x0a:14
        };
    }; // 0x0a

    u8 pad0c[0x10];
    char *name; // 0x1c
};

typedef struct GIZMOPICKUP {
    // size 0x2c
    char name[8];
    u8 pad08[0xf];

    union { // size 0x1
        u8 flags;

        struct {                         // size 0x1
            u8 state_active : 1;         // 0x17:0
            u8 state_enabled : 1;        // 0x17:1
            u8 state_visible : 1;        // 0x17:2
            u8 state_collected : 1;      // 0x17:3
            u8 state_drawn : 1;          // 0x17:4
            u8 state_draw_visible : 1;   // 0x17:5
            u8 state_alternate_type : 1; // 0x17:6
            u8 state_activated : 1;      // 0x17:7
        };
    }; // 0x17

    u8 activation_group; // 0x18
    u8 pad19[0x13];
} GIZMOPICKUP;

struct Unk_WorldInfo5220Entry *GizmoPickup_FindByName(struct WORLDINFO_s *, char *);
typedef GIZMOPICKUP *(*GizmoPickup_FindByName_fn)(struct WORLDINFO_s *, char *);

typedef struct WORLDINFO_s {
    // size 0x51ac
    char name[0x80];
    u8 pad80[0xb0];
    struct level_progress_s *level_progress; // 0x130
    u8 pad134[0x4f84];
    struct GIZMOPICKUPRUNTIMESYS_s *pickup_runtime_sys; // 0x50b8
    u8 pad50bc[0xf0];
} WORLDINFO;

extern "C" WORLDINFO *saga_var_WORLD;
extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void);
extern "C" i32 PARTLookupType(char *name);
extern "C" i32 saga_fn_AddFiniteShotPART(i32, NUVEC *, i32);

int Unk_SetWorldFlagBit(struct UnkBitWorld *, unsigned int, int);
typedef void (*Unk_SetWorldFlagBit_fn)(char *name, i32 visible);

typedef struct level_progress_s {
    u8 pad00[0x2e28];
} LEVEL_PROGRESS;

extern "C" i32 EffectOffProgress_Update(LEVEL_PROGRESS *progress, char *name, i32 enabled);

int NuAToI(char const *);
typedef i32 (*NuAToI_fn)(char *text);

i32 NuStrLen(const char *text);
i32 NuStrICmp(const char *a, const char *b);
char *NuStrIStr(char *text, char *substring);

extern "C" void GizAction_ActivateEffect(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    char *name;
    i32 visible;
    i32 index;
    name = NULL;
    visible = 1;
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "effect");
        if (value != NULL) {
            name = value + NuStrLen("effect") + 1;
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            visible = 0;
        }
    }
    if (name != NULL) {
        ((Unk_SetWorldFlagBit_fn)Unk_SetWorldFlagBit)(name, visible);
        EffectOffProgress_Update(WorldInfo_CurrentlyActive()->level_progress, name, visible);
    }
}

extern "C" void GizAction_ActivatePartEffect(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "part_effect");
        if (value != NULL) {
            name = value + NuStrLen("part_effect") + 1;
        } else {
            NuStrICmp(params[i], "FALSE");
        }
    }
    if (name != NULL) {
        i32 type_id = PARTLookupType(name);
        saga_fn_AddFiniteShotPART(type_id, &((struct gameobject_s **)&WORLD)[0]->collision_position, 50);
    }
}

extern "C" void GizActions_SetPickupVisibility(GIZFLOW *flow, FLOWBOX *box, char **params, i32 count) {
    i32 i;
    i32 id = -1;
    i32 visible = 1;
    GIZMOPICKUP *pickup = NULL;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            value += NuStrLen("name=");
            pickup = ((GizmoPickup_FindByName_fn)GizmoPickup_FindByName)(saga_var_WORLD, value);
        } else if ((value = NuStrIStr(params[i], "id=")) != NULL) {
            value += NuStrLen("id") + 1;
            id = ((NuAToI_fn)NuAToI)(value);
        } else if (NuStrIStr(params[i], "FALSE") != NULL) {
            visible = 0;
        }
    }
    if (pickup != NULL) {
        pickup->state_enabled = visible;
        pickup->state_visible = visible;
        pickup->state_activated = visible;
        return;
    }
    if (id < 0) {
        return;
    }
    pickup = saga_var_WORLD->pickup_runtime_sys->pickups;
    for (i = 0; pickup != NULL && i < saga_var_WORLD->pickup_runtime_sys->pickup_count; ++i, ++pickup) {
        if (pickup->state_collected == 0 && pickup->activation_group == id) {
            pickup->state_enabled = visible;
            pickup->state_visible = visible;
            pickup->state_activated = visible;
        }
    }
}
