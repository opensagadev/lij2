#pragma once
// What a character carries and how it aims in Indy 2, offsets from the exe.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct GameObject_s;

// The flags 0xd06278 lists by name.
#define ITEM_THROW 0x20
#define ITEM_WHIP 0x4000

struct ItemSlotIndy { // size 0x24
    u16 mask;
    u8 pad02[0x24 - 0x2];
};

struct ItemTypeIndy {
    u8 pad000[0x40];
    u64 flags; // 0x040
    u8 pad048[0x58 - 0x48];
    nuvec_s shoot_offset; // 0x058
    u8 pad064[0x88 - 0x64];
    i16 id; // 0x088
    u8 pad08a[0xae - 0x8a];
    ItemSlotIndy slots[2]; // 0x0ae
    i16 shoot_animation;   // 0x0f6
    i16 unk0f8;
    u16 throw_animation; // 0x0fa
    i16 unk0fc;
    u8 pad0fe[0x140 - 0xfe];
    u8 slot_count : 2; // 0x140
    u8 unk140 : 6;
    u8 pad141;
    u16 kinds; // 0x142
    u8 pad144[0x164 - 0x144];
    i8 bolt_type; // 0x164
    i8 priority;  // 0x165
    u8 category;  // 0x166
    u8 pad167[0x16a - 0x167];
    i16 debris[3]; // 0x16a
    i16 parts[3];  // 0x170
};

struct ItemThingIndy {
    u8 pad00[0x88];
    void *special; // 0x88
};

struct ItemIndy {
    u8 pad00[0x94];
    nuvec_s position; // 0x94
    u8 pada0[0xa8 - 0xa0];
    ItemTypeIndy *type; // 0xa8
    u8 padac[0xb8 - 0xac];
    void *holder; // 0xb8
    u8 padbc[0xc4 - 0xbc];
    ItemThingIndy *thing; // 0xc4
    f32 radius;           // 0xc8
    u8 padcc[0xd8 - 0xcc];
    u16 kinds; // 0xd8
    u16 da_low : 8;
    u16 held : 1; // 0xda:8
    u16 da_high : 7;
    u16 dc_low : 5; // 0xdc
    u16 used : 1;   // 0xdc:5
    u16 dc_high : 10;
    u8 ammo; // 0xde
};

struct ItemPlaceIndy {
    i16 joint; // 0x00
    u16 mask;  // 0x02
    nuvec_s offset;
    nuvec_s rotation;    // 0x10
    u8 unk1c[4];         // 0x1c
    u8 has_offset : 1;   // 0x20:0
    u8 has_rotation : 1; // 0x20:1
};

// One item somebody has: in the hand, on the belt and so on.
struct ItemLinkIndy { // size 0x20
    NULISTLNK link;
    ItemIndy *item;       // 0x08
    ItemPlaceIndy *place; // 0x0c
    u8 pad10[0x1c - 0x10];
    u8 state; // 0x1c
};

struct CharConfigIndy {
    u8 pad000[0x214];
    u32 flags214; // 0x214
    u8 pad218[0x2b2 - 0x218];
    i16 bolt_type; // 0x2b2
    u8 pad2b4[0x2e0 - 0x2b4];
    i8 joints[0x2c]; // 0x2e0
    i8 item_joint;   // 0x30c
};

struct CharDataIndy {
    u8 pad00[0x10];
    u32 flags10; // 0x10
    u8 pad14[0x2c - 0x14];
    CharConfigIndy *config; // 0x2c
};

struct PadIndy {
    i32 *rumble;
    u32 held; // 0x04
    u8 pad08[0x2c - 0x8];
    f32 stick_x; // 0x2c
    f32 stick_y; // 0x30
};

struct ItemObjIndy {
    u8 pad0000[0x14];
    nuvec_s head; // 0x0014
    u8 pad0020[0x48 - 0x20];
    u32 flags48;
    u32 flags4c; // 0x004c
    u8 pad0050[0x6c - 0x50];
    u8 player;    // 0x006c
    u8 on_ground; // 0x006d
    u8 dead;      // 0x006e
    u8 pad006f[0x90 - 0x6f];
    i16 angle; // 0x0090
    u8 pad0092[0x7c4 - 0x92];
    nuvec_s cursor;          // 0x07c4: the context starts here, size 0xa0
    nuvec_s cursor_velocity; // 0x07d0
    u8 pad07dc[0x804 - 0x7dc];
    f32 timer; // 0x0804
    u8 pad0808[0x80c - 0x808];
    f32 unk080c;
    f32 lock_timer; // 0x0810
    u8 pad0814[0x820 - 0x814];
    ItemObjIndy *move_target; // 0x0820
    u8 pad0824[0x830 - 0x824];
    void *context_object; // 0x0830
    i32 lock_group;       // 0x0834
    u8 pad0838[0x848 - 0x838];
    i16 animation; // 0x0848
    u8 pad084a[0x851 - 0x84a];
    u8 phase; // 0x0851
    u8 pad0852;
    u8 lock_type; // 0x0853
    i16 context;  // 0x0854
    i8 lock_kind; // 0x0856
    i8 move;      // 0x0857
    u8 unk0858;
    u8 pad0859;
    u8 what; // 0x085a
    u8 pad085b;

    union {
        u32 aim_flags; // 0x085c

        struct {
            u32 aim_low : 8;
            u32 unk85d : 1; // 0x085c:8
            u32 aim_high : 23;
        };
    };

    u32 flags860; // 0x0860
    u8 pad0864[0x980 - 0x864];
    NULISTHDR items;       // 0x0980
    ItemLinkIndy *current; // 0x0988
    u8 pad098c[0x990 - 0x98c];
    i32 near_group; // 0x0990
    u8 near_kind;   // 0x0994
    u8 near_type;   // 0x0995
    u8 pad0996[0x9a8 - 0x996];
    u64 carried_flags;     // 0x09a8
    u64 current_flags;     // 0x09b0
    u64 used_categories;   // 0x09b8
    u16 carried_kinds;     // 0x09c0
    u16 carried_throwable; // 0x09c2
    u8 pad09c4[0x9d4 - 0x9c4];
    void *target;     // 0x09d4
    void *old_target; // 0x09d8
    u8 pad09dc[0x9f2 - 0x9dc];
    u8 target_kind;     // 0x09f2
    u8 old_target_kind; // 0x09f3
    u8 target_type;     // 0x09f4
    u8 pad09f5[0xa14 - 0x9f5];
    numtx_s joints[0x33]; // 0x0a14
    u8 pad16d4[0x16f0 - 0x16d4];
    f32 screen_x; // 0x16f0
    f32 screen_y; // 0x16f4
    u8 pad16f8[0x1708 - 0x16f8];
    nuvec_s shoot_position; // 0x1708
    nuvec_s shoot_velocity; // 0x1714
    u8 pad1720[0x1730 - 0x1720];
    PadIndy *pad; // 0x1730
    u8 pad1734[0x1750 - 0x1734];
    u8 *unk1750;
    u8 pad1754[0x1758 - 0x1754];
    void *shoot_target;       // 0x1758
    ItemObjIndy *shoot_enemy; // 0x175c
    u8 pad1760[0x17fc - 0x1760];
    f32 weapon_out; // 0x17fc
    u8 pad1800[0x1838 - 0x1800];
    f32 unk1838;
    u8 pad183c[0x18c4 - 0x183c];
    f32 button_time;  // 0x18c4
    f32 button_time2; // 0x18c8
    u8 pad18cc[0x1a3c - 0x18cc];
    u32 flags1a3c; // 0x1a3c
    u8 pad1a40[0x1a4e - 0x1a40];
    u8 shots; // 0x1a4e
    u8 pad1a4f[0x1a51 - 0x1a4f];
    u8 weapon_phase; // 0x1a51
    u8 pad1a52[0x1a58 - 0x1a52];
    u8 fired; // 0x1a58
    u8 pad1a59[0x1a5d - 0x1a59];
    u8 shoot_type;     // 0x1a5d
    u8 shoot_category; // 0x1a5e
    u8 pad1a5f[0x1c9c - 0x1a5f];
    ItemObjIndy *unk1c9c;
    u8 pad1ca0[0x1cf4 - 0x1ca0];
    u32 flags1cf4; // 0x1cf4
    u32 flags1cf8; // 0x1cf8
    u8 pad1cfc[0x1d04 - 0x1cfc];
    u32 d04_low : 12;
    u32 use_head : 1; // 0x1d04:12
    u32 d04_high : 19;
    u8 pad1d08[0x1d10 - 0x1d08];
    u16 bolt_type; // 0x1d10
    u8 pad1d12[0x1f68 - 0x1d12];
    i16 shoot_animation; // 0x1f68
    u8 pad1f6a[0x1fa8 - 0x1f6a];
    u8 anim_packet[0x24];         // 0x1fa8
    CHARACTERMODEL_s *model;      // 0x1fcc
    CharDataIndy *character_data; // 0x1fd0
    u8 pad1fd4[0x1ff0 - 0x1fd4];
    nuvec_s centre; // 0x1ff0
    u8 pad1ffc[0x2024 - 0x1ffc];
    numtx_s item_matrix; // 0x2024
};

// Context numbers, set by 0x00481870; the names are from the table at 0x00e08f48.
extern i32 g_unk00960500;
extern i32 g_unk00ec6ec8; // SpecialMoveTargeting
extern i32 g_unk00ec6ed4; // Whip_Target
extern i32 g_unk00ec6f7c; // ShootTargetting
extern i32 g_unk00ec7004; // GizItem
extern i32 g_unk00ec7020; // Throw_Targeting

i32 FUN_00799bb0(ItemIndy *item);
ItemLinkIndy *FUN_00799c20(GameObject_s *object);
i32 FUN_0079a1c0(GameObject_s *object);
u64 FUN_0079a270(GameObject_s *object);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
i32 FUN_0079a2e0(GameObject_s *object);
ItemLinkIndy *FUN_007a3500(GameObject_s *object, u64 flags, u64 without, i32 a, i32 b);
bool FUN_007ad700(CHARACTERMODEL_s *model, i32 animation);
i32 FUN_007adb60(CHARACTERMODEL_s *model, i32 joint);
void FUN_007afbd0(void *context, i32 value);
void FUN_007afc00(GameObject_s *object, nuvec_s *position, nuvec_s *velocity);
void *FUN_007b00b0(GameObject_s *object, nuvec_s *locked, i32 last);
void *FUN_007b02b0(GameObject_s *object, nuvec_s *locked, i32 type);
void FUN_007b02c0(GameObject_s *object);
i32 FUN_00852af0(GameObject_s *object);
