#pragma once
// WORLDINFO_s: only fields with evidence.

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"

struct nugscn_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct AISYS_s;
struct AILOCATOR_s;
struct GAMECAMERA_s;
struct GIZTORPMACHINESYS_s;

// 0x2c-byte entries of the list at WORLDINFO_s+0x5220.
struct Unk_WorldInfo5220Entry { // GIZMOPICKUP_s
    char name[8];               // 0x00
    nuvec_s position;           // 0x08
    char type_code;             // 0x14
    u8 b15;                     // 0x15, bit 1: add as a gizmo
    u8 b16;
    u8 b17; // 0x17

    union {
        struct {
            u16 state_bit0 : 1;  // 0x18
            u16 enabled : 1;     // bit 1
            u16 visible : 1;     // bit 2
            u16 collected : 1;   // bit 3
            u16 state_bits4 : 3; //
            u16 activated : 1;   // bit 7
            u16 state_hi : 8;    //
        };

        u16 state; // 0x18
    };

    u8 pad1[0x1c - 0x1a];
    f32 shadow_y;  // 0x1c
    u16 rot_x;     // 0x20
    u16 rot_z;     // 0x22
    u8 b24;        // 0x24, room
    u8 type_index; // 0x25
    u16 s26;       // 0x26
    f32 f28;       // 0x28
};

struct Unk_WorldInfo5220 {
    Unk_WorldInfo5220Entry *list;      // 0x00
    Unk_WorldInfo5220Entry *temp_list; // 0x04
    i32 count;                         // 0x08
    u8 padc[0x10 - 0xc];
    i32 f10;           // 0x10
    f32 draw_distance; // 0x14
    f32 pickup_scale;  // 0x18
    f32 gravity;       // 0x1c
};

// One per level object (0x10 bytes), after saga's LEVEL_OBJECT_RUNTIME: a
// special handle, then what the loader adds. Indexed by level-object id.
struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c, saga name
    u8 active;            // 0x0e, nonzero: the level has this object
    u8 pad0f;
};

struct WORLDINFO_s {
    u8 pad00[0x80 - 0x0];
    char config_file[0x80]; // 0x80
    variptr_u buf100;       // 0x100
    variptr_u buf104;       // 0x104
    variptr_u bufEnd108;    // 0x108
    i32 config_count;       // 0x10c
    u8 pad110[0x114 - 0x110];
    i32 i114; // 0x114, nonzero: Game_Exit dumps this world
    u8 pad118[0x11c - 0x118];
    u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
    i32 level_idx;  // 0x120
    i32 i124;       // 0x124, SuperCounter_AreaCheck area
    u8 pad128[0x130 - 0x128];
    struct LEVELDATA_s *current_level; // 0x130
    struct AREADATA_s *area;           // 0x134
    u8 pad138[0x13c - 0x138];
    void *p138; // 0x13c
    u8 pad140[0x184 - 0x140];
    nugscn_s *scn140; // 0x184
    u8 pad188[0x18c - 0x188];
    nugscn_s *scn148; // 0x18c
    u8 pad190[0x214 - 0x190];
    struct SOCKSYS_s *sock_sys;                // 0x214
    struct Unk_WorldApiObjSys *api_object_sys; // 0x218, APIOBJECTSYS_s
    u8 pad21c[0x320 - 0x21c];
    u8 *p2ad8;     // 0x320, one byte per portal room (GizObstacles_Draw)
    i32 page_pp;   // 0x324
    i32 page_part; // 0x328
    u8 pad32c[0x334 - 0x32c];
    void *burnset;      // 0x334
    void *cutscene_sys; // 0x338
    void *rtl_set;      // 0x33c
    u8 pad340[0x34c - 0x340];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c, saga name
    u8 pad350[0x354 - 0x350];
    GIZMOSYS_s *gizmoSys2b0c; // 0x354
    void *p2b10;              // 0x358
    u8 pad35c[0x434 - 0x35c];
    struct CHARPLATFORMSYS_s *char_platform_sys; // 0x434
    u8 pad438[0x440 - 0x438];
    AISYS_s *aiSys2bf8;                           // 0x440
    i32 processor_count;                          // 0x444
    u8 processors[0x4780 - 0x2c00];               // 0x448, 0xdc-byte LEVELSCRIPTPROCESS
    void *ai_path_cnx_control_sys;                // 0x1fc8
    void *ai_path_cnx_helper_sys;                 // 0x1fcc
    struct AITRIGGERSETSYS_s *ai_trigger_set_sys; // 0x1fd0
    u8 pad1fd4[0x1fd8 - 0x1fd4];
    struct TELEPORT_s *teleports; // 0x1fd8
    i32 teleport_count;           // 0x1fdc
    struct ZIPUP_s *zipups;       // 0x1fe0
    i32 zipup_count;              // 0x1fe4
    struct TUBE_s *tubes;         // 0x1fe8
    i32 tube_count;               // 0x1fec
    u8 pad1ff0[0x1ffc - 0x1ff0];
    struct GIZOBSTACLESYS_s *giz_obstacle_sys;         // 0x1ffc
    struct GIZBUILDITSYS_s *giz_buildit_sys;           // 0x2000
    struct GIZFORCESYS_s *giz_force_sys;               // 0x2004
    struct GIZDIGSYS_s *giz_dig_sys;                   // 0x2008
    struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x200c
    i32 equivalent_group_count;                        // 0x2010
    u8 pad2014[0x2018 - 0x2014];
    struct PUSHBLOCK_s *pushblocks; // 0x2018
    i32 pushblock_count;            // 0x201c
    u8 pad2020[0x203c - 0x2020];
    struct SPINNER_s *spinners;            // 0x203c
    i32 spinner_count;                     // 0x2040
    void *spinner_pool;                    // 0x2044
    struct GRABBERSYS_s *grabber_sys;      // 0x2048
    struct RIPPLEEFFECT_s *ripple_effects; // 0x204c
    i32 ripple_effect_count;               // 0x2050
    i32 ripple_effect_indices[2];          // 0x2054
    struct sGizFlockSys *gizflock_sys;     // 0x205c
    u8 pad2060[0x29a8 - 0x2060];
    void *terrain;                       // 0x29a8
    struct GAMEANIMSYS_s *game_anim_sys; // 0x29ac
    u8 pad29b0[0x29b8 - 0x29b0];
    i32 i2974; // 0x29b8
    u8 pad29bc[0x29ec - 0x29bc];
    struct FADER_s *faders; // 0x29ec
    i32 fader_count;        // 0x29f0
    u8 pad29f4[0x2a00 - 0x29f4];
    struct PORTALDOOR_s *portal_doors; // 0x2a00
    i32 portal_door_count;             // 0x2a04
    u8 pad2a08[0x2a10 - 0x2a08];
    struct TIGHTROPE_s *tightropes;     // 0x2a10
    i32 tightrope_count;                // 0x2a14
    struct SIGNAL_s *signals;           // 0x2a18
    i32 signal_count;                   // 0x2a1c
    struct LEVER_s *levers;             // 0x2a20
    i32 lever_count;                    // 0x2a24
    struct GIZPANELSYS_s *gizpanel_sys; // 0x2a28
    u8 pad2a2c[0x2a30 - 0x2a2c];
    struct TECHNO_s *technos;                     // 0x2a30
    i32 techno_count;                             // 0x2a34
    struct GRAPPLE_s *grapples;                   // 0x2a38
    i32 grapple_count;                            // 0x2a3c
    struct SHARD_s *shards;                       // 0x2a40
    i32 shard_count;                              // 0x2a44
    struct WHIPPER_s *whippers;                   // 0x2a48
    i32 whipper_count;                            // 0x2a4c
    struct ATTRACTO_s *attractos;                 // 0x2a50
    i32 attracto_count;                           // 0x2a54
    struct LEDGE_s *ledges;                       // 0x2a58
    i32 ledge_count;                              // 0x2a5c
    struct SECURITYDOORSYS_s *securitydoor_sys;   // 0x2a60
    Unk_WorldInfo5220 *p5220;                     // 0x2a64
    i32 gizmo_blowup_type_count;                  // 0x2a68
    i32 gizmo_blowup_count;                       // 0x2a6c
    struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x2a70
    GIZMOBLOWUP_s *gizmo_blowups;                 // 0x2a74
    u8 pad2a78[0x2a94 - 0x2a78];
    struct numtx_s *gizmo_blowup_mtx_buffer; // 0x2a94
    u8 pad2a98[0x2a9c - 0x2a98];
    i32 gizmo_blowup_extra_types;                     // 0x2a9c
    f32 f525c;                                        // 0x2aa0
    struct MINICUT_s *minicuts;                       // 0x2aa4
    struct MINICUTPART_s *minicut_parts;              // 0x2aa8
    i32 minicut_count;                                // 0x2aac
    struct GIZTIMER_s *giz_timers;                    // 0x2ab0
    i32 giz_timer_count;                              // 0x2ab4
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys; // 0x2ab8, saga name
    struct GIZRANDOMSYS_s *giz_randoms;               // 0x2abc
    struct GIZSPECIALSYS_s *giz_special_sys;          // 0x2ac0
    struct GAMEANTINODESYS_s *game_antinode_sys;      // 0x2ac4
    struct EDGIZSHADOW_s *shadow_editor;              // 0x2ac8
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;          // 0x2acc
    u8 pad2ad0[0x2b3c - 0x2ad0];
    struct PLUGSYS_s *plug_sys;     // 0x2b3c
    struct PUZZLESYS_s *puzzle_sys; // 0x2b40
    u8 pad2b44[0x2bf4 - 0x2b44];
    void *shop; // 0x2bf4, shop_unk.cpp
    u8 pad2bf8[0x2c0c - 0x2bf8];
};

extern WORLDINFO_s *WORLD;
extern GAMECAMERA_s *GameCam;
extern i32 g_unk0095eb8c; // language
extern i32 g_unk010585c8;

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *wi, char *name);
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);
AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
