// from saga-pc legogame/game_obj.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct gameobject_s;

int KillGameObject(struct GameObject_s *, int, int);
typedef i32 (*KillGameObject_fn)(struct gameobject_s *, i32, i32);

extern i32 g_unk01056b88;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x48];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    u8 pad4c[0x20];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 pad6d;
    u8 dead; // 0x6e
    u8 pad6f[0x1dc9];
    f32 spawn_protection_timer; // 0x1e38
} GAMEOBJECT;

extern "C" i32 KillPlayer(GAMEOBJECT *, i32, i32, NUVEC *);
extern "C" struct gameobject_s *Player[8];
#pragma pack(push, 1)
#pragma pack(pop)

void FUN_007f5260(void *);
typedef void (*FUN_007f5260_fn)(i32, i32);

struct nuvec_s;

i32 KillPlayer(GAMEOBJECT *object, i32 reason, i32 ignore_spawn_protection, NUVEC *unused) {
    i32 other;
    i32 active;
    if (object->dead != 0) {
        return 0;
    }
    if (ignore_spawn_protection != 0) {
        object->spawn_protection_timer = 0.0f;
    } else if (object->spawn_protection_timer > 0.0f) {
        return 0;
    }
    if (g_unk01056b88 != 0) {
        active = 0;
        other = -1;
        if (object->player_slot == 0) {
            other = 1;
        } else if (object->player_slot == 1) {
            other = 0;
        }
        if (other != -1) {
            if (Player[other] != NULL && (Player[other]->flags_1f8 & 0x40000) != 0) {
                active = 1;
            }
            ((FUN_007f5260_fn)FUN_007f5260)(other, active);
        }
    }
    return ((KillGameObject_fn)KillGameObject)(object, reason, 0);
}
