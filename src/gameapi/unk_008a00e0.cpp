// from lb1 gameapi/charconfig_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nufile.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct HEADLIGHT_s {
    f32 colour[3];      // 0x00
    f32 angle;          // 0x0c
    f32 flash_on_time;  // 0x10
    f32 flash_off_time; // 0x14
    unsigned char pad18[0x28 - 0x18];
    i32 yrot_speed; // 0x28
    u16 xang;       // 0x2c
    i8 locator;     // 0x2e
    unsigned char pad2f[0x38 - 0x2f];
} HEADLIGHT_s;

typedef struct CCLAYER_s {
    char name[0x18];           // 0x00
    i16 mask_bit;              // 0x18
    i16 hierarchy_layer_index; // 0x1a
} CCLAYER;

typedef struct CHARCONFIG_RUNTIME_s {
    void *layer_fn;
    // 0x00
    CCLAYER *layers;
    u8 pad08[0x18 - 0x8];
    // 0x24
    f32 wheel_front_x;
    // 0x28
    f32 wheel_front_z;
    f32 wheel_back_x;
    // 0x20
    f32 wheel_back_z;
    // 0x2c
    i8 awkward_locator[4];
    // 0x30
    u8 awkward_type[4];
    // 0x34
    f32 awkward_radius[3];
    u8 pad3c[0x44 - 0x3c];
    // 0x38, slot 3 overlaps headlights[0]
    HEADLIGHT_s headlights[5];
    f32 stop_speed;
    // 0xa0
    f32 idle_speed;
    // 0xa4
    f32 tiptoe_speed;
    // 0xa8
    f32 walk_speed;
    // 0xac
    f32 run_speed;
    // 0xd8
    f32 hover_time;
    // 0xb0
    f32 backwards_factor;
    // 0xb4
    f32 air_gravity;
    // 0xb8
    f32 hover_height;
    // 0xbc
    f32 jump_speed;
    u8 pad184[0x18c - 0x184];
    f32 jump_2_speed;
    u8 pad190[0x198 - 0x190];
    f32 acceleration;
    u8 pad19c[0x1a4 - 0x19c];
    f32 maxheadturn;
    // 0xe4
    f32 maxheadtilt;
    // 0xe8
    f32 headrotrate;
    // 0xec
    f32 cloak_up_angle;
    // 0xf0
    f32 cloak_down_angle;
    // 0xf4
    f32 viewrange;
    // 0xf8
    f32 heardistance;
    // 0xfc
    f32 max_viewheight;
    // 0x100
    f32 min_viewheight;
    // 0x104
    f32 turn_rate_1;
    // 0x108
    f32 turn_rate_2;
    // 0x10c
    f32 speed_up_time;
    // 0x110
    f32 slow_down_time;
    // 0x114
    f32 jump_move_speed_scale;
    // 0x118
    f32 loop_height;
    // 0x11c
    f32 blobshadow_size;
    // 0x120
    f32 weight;
    // 0x124
    f32 stun_die_chance;
    // 0x128
    f32 die_air_punch_chance;
    u8 pad1f0[0x1f8 - 0x1f0];
    // 0x12c
    f32 banking;
    // 0x130
    f32 banking2;
    // 0x134
    f32 thrust_draw_scale;
    // 0x138
    u32 gcdata_flags;
    // 0x170
    u32 unk208;
    // 0x174, bit per locator
    u32 unk20c;
    u32 flags144;
    // 0x144
    u32 flags148;
    // 0x148
    u32 flags;
    // 0x14c
    u32 flags150;
    // 0x178
    u32 unk220;
    u32 layer_mask_special; // 0x224
    u32 layer_mask;         // 0x228
    u32 layer_mask_medium;  // 0x22c
    u32 layer_mask_low;     // 0x230
    u32 layer_mask_dead;    // 0x234
    u32 ride_layers_off;    // 0x238
    u8 pad23c[0x244 - 0x23c];
    // 0x168
    f32 mediumres_swapdist;
    // 0x16c
    f32 lowres_swapdist;
    u8 pad24c[0x250 - 0x24c];
    u64 shadow_locators; // 0x250, bit per locator
    u64 thrust_locators; // 0x258
    u64 splat_locators;  // 0x260
    // 0x17c
    f32 ai_update_distance[4];
    // 0x180
    u8 ai_update_interval[4];
    u8 pad27c[0x27e - 0x27c];
    // 0x190
    i16 sfx_misc[6];
    // 0x194
    i16 sfx_die;
    // 0x1a0
    i16 sfx_hurt;
    // 0x1a2
    i16 sfx_doomed;
    // 0x1a4
    i16 sfx_grunt;
    // 0x1a6
    i16 sfx_engine;
    u8 pad294[0x298 - 0x294];
    // 0x1a8
    i16 sfx_shoot;
    // 0x1aa
    i16 sfx_footstep;
    // 0x1ac
    i16 sfx_chatter;
    // 0x1ae
    i16 sfx_sabre;
    // 0x1b0
    i16 sfx_punch;
    // 0x1b2
    i16 sfx_punch_hit;
    // 0x1b4
    i16 sfx_beepbeep;
    // 0x1b6
    i16 sfx_phobia;
    // 0x1b8
    i16 sfx_land_normal;
    // 0x1ba
    i16 sfx_land_lunge;
    // 0x1bc
    i16 sfx_land_slam;
    // 0x1be
    i16 sfx_land_combatroll;
    // 0x1c0
    i16 sfx_siren;
    // 0x1c2
    i16 bolt_type;
    // 0x1c4
    i16 bolt_type_2;
    // 0x227
    i8 hair_layer;
    // 0x228
    i8 hat_layer;
    // 0x1f4
    u8 pad2b8[8];
    i16 weapon_model;
    // 0x1ca
    i16 default_items[5];
    // 0x150
    u32 unk2cc;
    // 0x229
    i8 cape_layer;
    u8 layer_count;
    u8 phobias;
    // 0x236
    u8 transformatron_type;
    u8 pad2d4[0x2d6 - 0x2d4];
    // 0x1cc
    i16 rider_action;
    // 0x1d6
    i16 coin_value;
    // 0x1d8
    u8 blobshadow_alpha;
    // 0x1da
    i8 grapple_gun_locator;
    u8 pad2dc[0x2e0 - 0x2dc];
    // 0x1db
    i8 defined_locators[0x10];
    // 0x1dc
    i8 weapon_locator[4];
    // 0x1ec
    i8 weapon_shoot_locator[4];
    // 0x1f0
    i8 streak_col[4];
    i8 streak_joints[4][2]; // 0x2fc
    // 0x1f8
    u8 streak_time[4];
    // 0x200
    i8 hose_locators[4];
    // 0x204
    i8 hand_locators[2];
    // 0x208
    i8 grapple_locator[2];
    // 0x20a
    i8 pivot_locator_1;
    // 0x20c
    i8 pivot_locator_2;
    // 0x20d
    i8 backpack_locators[2];
    // 0x20e
    i8 debris_locators[2];
    // 0x210
    i8 rocket_locator;
    // 0x212
    i8 shield_locator;
    // 0x213
    i8 head_locator;
    // 0x214
    i8 collision_locator;
    // 0x215
    i8 thingy_locator;
    // 0x216
    i8 helmet_locator;
    // 0x217
    i8 hat_locator;
    // 0x218
    i8 throw_locator;
    // 0x219
    i8 ride_locator;
    // 0x21a
    i8 poo_locator;
    // 0x21b
    i8 boost_locator;
    u8 pad321[0x322 - 0x321];
    // 0x21c
    i8 head_joint;
    // 0x21d
    i8 cloak_joint;
    // 0x21e
    i8 cloak_joint_2;
    // 0x21f
    i8 place_locator;
    // 0x220
    i8 extra_character_locator;
    // 0x221
    i8 charplatform_locator;
    // 0x222
    i8 cable_locator;
    // 0x223
    i8 attracto_count_locator;
    // 0x224
    i8 attracto_suck_locator;
    u8 pad32b[0x32d - 0x32b];
    // 0x225
    u8 hit_points;
    // 0x226
    u8 shield_hit_points;
    u8 pad32f[0x333 - 0x32f];
    i8 backpack_layers[4];
    // 0x22c
    u8 wheel_pivot;
    u8 pad338[0x33a - 0x338];
    // 0x232
    u8 chatter_delay;
    u8 pad33b[0x33e - 0x33b];
    u8 detonator_type;
    u8 pad33f[0x340 - 0x33f];
    // 0x237, 1-based index into 0x00ac73b8
    i16 dance_action;
    u8 pad344[0x54];
} CHARCONFIG_RUNTIME_s;

struct CCAnim00628a70 {
    char *name; // 0x00
    u8 pad4[4];
    i16 action_id; // 0x08
    u8 pada[0x28 - 0xa];
};

struct CCEffect00628a70 {
    i16 character_id; // 0x00
    i16 f2;
    i32 f4[10];
};

struct CCData00628a70 {
    u8 pad00[6];
    i16 name_id; // 0x06
    u8 pad08[0x10 - 0x8];
    // 0x00
    u32 model_flags;
    // 0x10
    u16 animation_count;
    u8 pad16[0x18 - 0x16];
    CCAnim00628a70 *animations;
    u8 pad1c[0x1e - 0x1c];
    // 0x14
    i16 icon;
    u8 pad20[0x24 - 0x20];
    CHARCONFIG_RUNTIME_s *runtime;
    // 0x24
    CCEffect00628a70 *effects;
    u8 pad2c[0x30 - 0x2c];
    // 0x28
    f32 mass;
    // 0x2c
    f32 radius;
    // 0x30
    f32 miny;
    // 0x34
    f32 maxy;
    // 0x38
    f32 scale;
    u8 pad44[0x48 - 0x44];
};

// The parser state (saga's charconfig).
struct CCState00628a70 {
    CCData00628a70 *character;     // 0x00
    CHARCONFIG_RUNTIME_s *runtime; // 0x04

    union {
        u32 flags; // 8/0x10: turn rate 1/2 set

        struct {
            u32 flags_low : 7;
            u32 permanent : 1;
        };
    }; // 0x08

    CCLAYER *layer_scratch; // 0x0c
    u8 named_layers;        // 0x10
    u8 padd[3];
    CCAnim00628a70 *animations; // 0x14

    i32 effect_count; // 0x18
    i32 f1c;
    CCEffect00628a70 *effect_scratch; // 0x20
    i16 character_id;                 // 0x24
    i16 source_id;                    // 0x26
    u16 animation_count;              // 0x28
    u8 pad2a[2];
    VARIPTR *arena;                // 0x2c
    VARIPTR *arena_end;            // 0x30
    char animation_names[246][32]; // 0x34
};

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

void CC_headlight_locator(NUFPAR *parser);

void CC_headlight_colour(NUFPAR *parser);

void CC_headlight_angle(NUFPAR *parser);

void CC_headlight_xang(NUFPAR *parser);

void CC_headlight_yrot_speed(NUFPAR *parser);

void CC_headlight_flash_on_time(NUFPAR *parser);

void CC_headlight_flash_off_time(NUFPAR *parser);

void CC_icon(NUFPAR *parser);

void CC_weapon(NUFPAR *parser);

void CC_blobshadow_alpha(NUFPAR *parser);

void CC_hover_height(NUFPAR *parser);

void CC_maxheadturn(NUFPAR *parser);

void CC_maxheadtilt(NUFPAR *parser);

void CC_headrotrate(NUFPAR *parser);

void CC_name_id(NUFPAR *parser);

void CC_mass(NUFPAR *parser);

void CC_radius(NUFPAR *parser);

void CC_miny(NUFPAR *parser);

void CC_maxy(NUFPAR *parser);

void CC_scale(NUFPAR *parser);

void CC_hair_layer(NUFPAR *parser);

void CC_cape_layer(NUFPAR *parser);

void CC_hat_layer(NUFPAR *parser);

void CC_fixed_layers(NUFPAR *parser);

void CC_crowd_character(NUFPAR *parser);

void CC_layers_special(NUFPAR *parser);

void CC_layers_high(NUFPAR *parser);

void CC_layers_medium(NUFPAR *parser);

void CC_layers_low(NUFPAR *parser);

void CC_layers_dead(NUFPAR *parser);

void CC_ride_layersoff(NUFPAR *parser);

void CC_is_a_girl(NUFPAR *parser);

void CC_is_a_boy(NUFPAR *parser);

void CC_blobshadow_size(NUFPAR *parser);

void CC_weight(NUFPAR *parser);

void CC_stun_die_chance(NUFPAR *parser);

void CC_hover_time(NUFPAR *parser);

void CC_awkward_shape(NUFPAR *parser);

void CC_wheel_base(NUFPAR *parser);

void CC_CanMindControl(NUFPAR *parser);

void CC_DeflectBolts(NUFPAR *parser);

void CC_DieAir_PunchChance(NUFPAR *parser);

void CC_HoseLocators(NUFPAR *parser);

void CC_NeedsPaddling(NUFPAR *parser);

void CC_acceleration(NUFPAR *parser);

void CC_ai_terrain_awkwardshape(NUFPAR *parser);

void CC_air_gravity(NUFPAR *parser);

void CC_already_got_hat(NUFPAR *parser);

void CC_always_check_anims(NUFPAR *parser);

void CC_always_fast_build(NUFPAR *parser);

void CC_always_regenerate_hearts(NUFPAR *parser);

void CC_always_stop_to_shoot(NUFPAR *parser);

void CC_astromech(NUFPAR *parser);

void CC_atatheadmovement(NUFPAR *parser);

void CC_attracto_count_locator(NUFPAR *parser);

void CC_attracto_suck_locator(NUFPAR *parser);

void CC_backpack_layer(NUFPAR *parser);

void CC_backpack_locators(NUFPAR *parser);

void CC_backwards_factor(NUFPAR *parser);

void CC_baddie(NUFPAR *parser);

void CC_banking(NUFPAR *parser);

void CC_banking2(NUFPAR *parser);

void CC_batarang_target(NUFPAR *parser);

void CC_beast(NUFPAR *parser);

void CC_blaster(NUFPAR *parser);

void CC_bolt_type(NUFPAR *parser);

void CC_boost_locator(NUFPAR *parser);

void CC_bounty_hunter(NUFPAR *parser);

void CC_buck_rider(NUFPAR *parser);

void CC_bypass_security(NUFPAR *parser);

void CC_cable_locator(NUFPAR *parser);

void CC_can_be_towed(NUFPAR *parser);

void CC_can_blend_to_punch(NUFPAR *parser);

void CC_can_blend_to_shoot(NUFPAR *parser);

void CC_can_communicate(NUFPAR *parser);

void CC_can_electrocute(NUFPAR *parser);

void CC_can_fire(NUFPAR *parser);

void CC_can_flatten(NUFPAR *parser);

void CC_can_open_doors(NUFPAR *parser);

void CC_can_poo(NUFPAR *parser);

void CC_can_scare(NUFPAR *parser);

void CC_can_scream(NUFPAR *parser);

void CC_can_shoot_offscreen(NUFPAR *parser);

void CC_can_super_carry(NUFPAR *parser);

void CC_can_take_over(NUFPAR *parser);

void CC_can_use_cable(NUFPAR *parser);

void CC_can_zap(NUFPAR *parser);

void CC_cannon(NUFPAR *parser);

void CC_cannot_freeze(NUFPAR *parser);

void CC_cannot_kill(NUFPAR *parser);

void CC_cannotbigjump(NUFPAR *parser);

void CC_car_wheels(NUFPAR *parser);

void CC_charplatform_locator(NUFPAR *parser);

void CC_chatter_delay(NUFPAR *parser);

void CC_choke(NUFPAR *parser);

void CC_cloak_down_angle(NUFPAR *parser);

void CC_cloak_joint(NUFPAR *parser);

void CC_cloak_joint2(NUFPAR *parser);

void CC_cloak_up_angle(NUFPAR *parser);

void CC_coin_value(NUFPAR *parser);

void CC_collision_locator(NUFPAR *parser);

void CC_combat_roll(NUFPAR *parser);

void CC_complex_shadow(NUFPAR *parser);

void CC_critter(NUFPAR *parser);

void CC_dance_action(NUFPAR *parser);

void CC_deactivate_backtonormal(NUFPAR *parser);

void CC_debris_locators(NUFPAR *parser);

void CC_default_item(NUFPAR *parser);

void CC_define_locator(NUFPAR *parser);

void CC_deflect_bolts_in_minikit_bonus(NUFPAR *parser);

void CC_detonator_type(NUFPAR *parser);

void CC_die_usecurrentlayers(NUFPAR *parser);

void CC_diver(NUFPAR *parser);

void CC_dont_draw_rider(NUFPAR *parser);

void CC_dont_move_out_of_way(NUFPAR *parser);

void CC_dont_trigger_vehicle_proximity(NUFPAR *parser);

void CC_dont_turn(NUFPAR *parser);

void CC_dontmove(NUFPAR *parser);

void CC_dontpush(NUFPAR *parser);

void CC_double_jump_hover(NUFPAR *parser);

void CC_dragbomb(NUFPAR *parser);

void CC_droid(NUFPAR *parser);

void CC_explode_on_impact(NUFPAR *parser);

void CC_extra_character_locator(NUFPAR *parser);

void CC_extra_toggle(NUFPAR *parser);

void CC_fight_sequential(NUFPAR *parser);

void CC_flatten_die(NUFPAR *parser);

void CC_float_high(NUFPAR *parser);

void CC_floating_vehicle(NUFPAR *parser);

void CC_flying_vehicle(NUFPAR *parser);

void CC_freeze_flash(NUFPAR *parser);

void CC_get_torpedos(NUFPAR *parser);

void CC_ghost(NUFPAR *parser);

void CC_glide_anytime(NUFPAR *parser);

void CC_grabber_control(NUFPAR *parser);

void CC_grapple_gun_locator(NUFPAR *parser);

void CC_grapple_locator(NUFPAR *parser);

void CC_hand_locators(NUFPAR *parser);

void CC_has_grapple(NUFPAR *parser);

void CC_has_no_turn(NUFPAR *parser);

void CC_has_scene_element(NUFPAR *parser);

void CC_has_whip(NUFPAR *parser);

void CC_hat_locator(NUFPAR *parser);

void CC_hazard_protection(NUFPAR *parser);

void CC_head_joint(NUFPAR *parser);

void CC_head_locator(NUFPAR *parser);

void CC_headlight_start(NUFPAR *parser);

void CC_heardistance(NUFPAR *parser);

void CC_helicopter(NUFPAR *parser);

void CC_helmet_locator(NUFPAR *parser);

void CC_hero(NUFPAR *parser);

void CC_high_jump(NUFPAR *parser);

void CC_hit_points(NUFPAR *parser);

void CC_hover_over_mud(NUFPAR *parser);

void CC_hover_wings(NUFPAR *parser);

void CC_idle_speed(NUFPAR *parser);

void CC_immune_to_dragbombs(NUFPAR *parser);

void CC_immune_to_forcepush(NUFPAR *parser);

void CC_immune_to_magnets(NUFPAR *parser);

void CC_jedi(NUFPAR *parser);

void CC_jetpack(NUFPAR *parser);

void CC_jump_2_speed(NUFPAR *parser);

void CC_jump_move_speed_scale(NUFPAR *parser);

void CC_jump_speed(NUFPAR *parser);

void CC_lift_hover(NUFPAR *parser);

void CC_lightning(NUFPAR *parser);

void CC_loop_height(NUFPAR *parser);

void CC_lowres_swapdist(NUFPAR *parser);

void CC_max_viewheight(NUFPAR *parser);

void CC_mediumres_swapdist(NUFPAR *parser);

void CC_min_viewheight(NUFPAR *parser);

void CC_minikit(NUFPAR *parser);

void CC_minikit_noscenewhenplayable(NUFPAR *parser);

void CC_minikit_with_scene(NUFPAR *parser);

void CC_move_on_rails(NUFPAR *parser);

void CC_neutral(NUFPAR *parser);

void CC_no_category(NUFPAR *parser);

void CC_no_collision(NUFPAR *parser);

void CC_no_force(NUFPAR *parser);

void CC_no_jump(NUFPAR *parser);

void CC_no_jump_fire(NUFPAR *parser);

void CC_no_kill_parts(NUFPAR *parser);

void CC_no_offpath_teleport(NUFPAR *parser);

void CC_no_shoot(NUFPAR *parser);

void CC_no_start_punch_sfx(NUFPAR *parser);

void CC_no_tiptoe(NUFPAR *parser);

void CC_no_weapon_check(NUFPAR *parser);

void CC_no_weapon_draw(NUFPAR *parser);

void CC_non_stick(NUFPAR *parser);

void CC_not_using_item_sys(NUFPAR *parser);

void CC_oldheadmovement(NUFPAR *parser);

void CC_only_active_when_taken_over(NUFPAR *parser);

void CC_only_animate_when_taken_over(NUFPAR *parser);

void CC_orientate(NUFPAR *parser);

void CC_phobia(NUFPAR *parser);

void CC_pivot_locator_1(NUFPAR *parser);

void CC_pivot_locator_2(NUFPAR *parser);

void CC_place_locator(NUFPAR *parser);

void CC_poo_locator(NUFPAR *parser);

void CC_prefers_brawling(NUFPAR *parser);

void CC_protocol(NUFPAR *parser);

void CC_punch_weapon_out(NUFPAR *parser);

void CC_put_weapon_away_on_shoot(NUFPAR *parser);

void CC_resist_zap(NUFPAR *parser);

void CC_respawn(NUFPAR *parser);

void CC_ride_locator(NUFPAR *parser);

void CC_rider_action(NUFPAR *parser);

void CC_rocket_locator(NUFPAR *parser);

void CC_run_speed(NUFPAR *parser);

void CC_second_shot_only(NUFPAR *parser);

void CC_set_timebaseupdate1(NUFPAR *parser);

void CC_set_timebaseupdate2(NUFPAR *parser);

void CC_set_timebaseupdate3(NUFPAR *parser);

void CC_set_timebaseupdate4(NUFPAR *parser);

void CC_sfx_beepbeep(NUFPAR *parser);

void CC_sfx_chatter(NUFPAR *parser);

void CC_sfx_die(NUFPAR *parser);

void CC_sfx_doomed(NUFPAR *parser);

void CC_sfx_engine(NUFPAR *parser);

void CC_sfx_footstep(NUFPAR *parser);

void CC_sfx_glide_is_brolly(NUFPAR *parser);

void CC_sfx_grunt(NUFPAR *parser);

void CC_sfx_hurt(NUFPAR *parser);

void CC_sfx_land_combatroll(NUFPAR *parser);

void CC_sfx_land_lunge(NUFPAR *parser);

void CC_sfx_land_normal(NUFPAR *parser);

void CC_sfx_land_slam(NUFPAR *parser);

void CC_sfx_misc(NUFPAR *parser);

void CC_sfx_phobia(NUFPAR *parser);

void CC_sfx_punch(NUFPAR *parser);

void CC_sfx_punch_hit(NUFPAR *parser);

void CC_sfx_sabre(NUFPAR *parser);

void CC_sfx_shoot(NUFPAR *parser);

void CC_sfx_siren(NUFPAR *parser);

void CC_shadow_locators(NUFPAR *parser);

void CC_shadow_orientation(NUFPAR *parser);

void CC_shield_hit_points(NUFPAR *parser);

void CC_shield_locator(NUFPAR *parser);

void CC_shoot_backwards(NUFPAR *parser);

void CC_shoot_turning_circle(NUFPAR *parser);

void CC_single_jump_slam(NUFPAR *parser);

void CC_slide_orientation(NUFPAR *parser);

void CC_slow_down_time(NUFPAR *parser);

void CC_smash_vehicle_proximities(NUFPAR *parser);

void CC_speed_up_time(NUFPAR *parser);

void CC_splat_locators(NUFPAR *parser);

void CC_stop_speed(NUFPAR *parser);

void CC_streak_1_locators(NUFPAR *parser);

void CC_streak_2_locators(NUFPAR *parser);

void CC_streak_3_locators(NUFPAR *parser);

void CC_streak_4_locators(NUFPAR *parser);

void CC_streak_col(NUFPAR *parser);

void CC_super_strength(NUFPAR *parser);

void CC_super_turn(NUFPAR *parser);

void CC_supercounter_character(NUFPAR *parser);

void CC_swimmer(NUFPAR *parser);

void CC_techno(NUFPAR *parser);

void CC_teleport(NUFPAR *parser);

void CC_thingy_locator(NUFPAR *parser);

void CC_throw_kill_parts_up(NUFPAR *parser);

void CC_throw_locator(NUFPAR *parser);

void CC_thrust_draw_scale(NUFPAR *parser);

void CC_thrust_locators(NUFPAR *parser);

void CC_tightrope_tilt(NUFPAR *parser);

void CC_tightrope_walk(NUFPAR *parser);

void CC_tiptoe_speed(NUFPAR *parser);

void CC_toggle_if_in_minikit_bonus(NUFPAR *parser);

void CC_toggle_if_not_in_collection(NUFPAR *parser);

void CC_torpedo_target(NUFPAR *parser);

void CC_turn_rate_1(NUFPAR *parser);

void CC_turn_rate_2(NUFPAR *parser);

void CC_turning_circle(NUFPAR *parser);

void CC_untargetable(NUFPAR *parser);

void CC_use_awkward_shapes(NUFPAR *parser);

void CC_use_special(NUFPAR *parser);

void CC_use_turnmul(NUFPAR *parser);

void CC_vehicle(NUFPAR *parser);

void CC_vehicle_explosion(NUFPAR *parser);

void CC_viewrange(NUFPAR *parser);

void CC_villain(NUFPAR *parser);

void CC_wait_for_weapon_in_out(NUFPAR *parser);

void CC_walk_speed(NUFPAR *parser);

void CC_wall_jump(NUFPAR *parser);

void CC_wall_shuffle_face_wall(NUFPAR *parser);

void CC_weapon_locator_1(NUFPAR *parser);

void CC_weapon_locator_2(NUFPAR *parser);

void CC_weapon_locator_3(NUFPAR *parser);

void CC_weapon_locator_4(NUFPAR *parser);

void CC_weapon_shoot_locator_1(NUFPAR *parser);

void CC_weapon_shoot_locator_2(NUFPAR *parser);

void CC_weapon_shoot_locator_3(NUFPAR *parser);

void CC_weapon_shoot_locator_4(NUFPAR *parser);

void CC_wheelie(NUFPAR *parser);

void CC_white_flash(NUFPAR *parser);

void CC_zap_first(NUFPAR *parser);

void CC_zipup(NUFPAR *parser);

extern i32 g_unk00963fec;
extern NUFPCOMJMP g_unk00963ff0[];
extern i32 g_unk00acb85c;
extern CCState00628a70 CCS;
extern char **DefinedLocatorNames;
extern i32 DefinedLocatorCount;
extern void *g_unk00acd770;
// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);

static f32 NuSinApprox(i32 angle);

struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
NUFPAR *NuFParOpen(int file_handle);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

void NuFParClose(NUFPAR *parser);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern i32 g_unk00962144;

void FUN_008a00e0(char *path, void *buf, void *buf_end) {
    i32 count = 0;
    if (g_unk00962144 == 0 || path == 0) {
        return;
    }
    int file = NuFileOpen(path, 0);
    if (file == 0) {
        return;
    }
    NUFPAR *parser = NuFParOpen(file);
    if (parser != 0) {
        while (NuFParGetLine(parser) != 0) {
            if (NuFParGetWord(parser) != 0) {
                count++;
            }
        }
        NuFParClose(parser);
        if (count != 0) {
            DefinedLocatorNames = (char **)GameBufferAlloc((variptr_u *)buf, (variptr_u *)buf_end, count * 4);
            if (DefinedLocatorNames != 0) {
                parser = NuFParOpen(file);
                if (parser != 0) {
                    DefinedLocatorCount = 0;
                    while (NuFParGetLine(parser) != 0) {
                        if (NuFParGetWord(parser) != 0 && DefinedLocatorCount < count) {
                            char *s = (char *)GameBufferAlloc((variptr_u *)buf, (variptr_u *)buf_end, NuStrLen(parser->word_buf) + 1);
                            DefinedLocatorNames[DefinedLocatorCount] = s;
                            NuStrCpy(s, parser->word_buf);
                            DefinedLocatorCount++;
                        }
                    }
                }
            }
        }
    }
    NuFileClose(file);
}

i16 DefinedLocators_FindIX(char *name) {
    if (g_unk00962144 != 0 && DefinedLocatorNames != 0) {
        for (i32 i = 0; i < DefinedLocatorCount; i++) {
            char *locator = DefinedLocatorNames[i];
            if (locator != 0 && NuStrICmp(locator, name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

void NuFParDestroy(NUFPAR *parser);

i32 Text_StripComments(char *text, char *destination, i32 separators);

i32 CharIDFromName(char *name);

char *DefinedLocator_GetName(i16 i) {
    if (g_unk00962144 != 0 && DefinedLocatorNames && i >= 0 && i < DefinedLocatorCount) {
        return DefinedLocatorNames[i];
    }
    return 0;
}

// from saga legoapi/characters/core/charconfig.cpp
static i32 RedirectTextFile(char *text, char *filename, i32 name_size, i32 *char_id) {
    i32 result = 0;
    NUFPAR *parser = NuFParCreateMem("redirect", text, 0xffff);
    if (parser != 0) {
        while (NuFParGetLine(parser) != 0) {
            if (Text_StripComments(parser->line_buf, parser->line_buf, 1) == 0) {
                continue;
            }
            if (NuFParGetWord(parser) == 0) {
                continue;
            }
            if (NuStrICmp(parser->word_buf, "txt_file") == 0) {
                if (result == 0 && NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < name_size) {
                    NuStrCpy(filename, parser->word_buf);
                    result = 1;
                    *char_id = CharIDFromName(filename);
                }
            } else if (result != 0) {
                NuFParDestroy(parser);
                return 2;
            }
        }
        NuFParDestroy(parser);
    }
    return result;
}

i32 NuFParGetInt(NUFPAR *parser);

// The settings Indy 2 added to lb1's. The names are the ones in the exe's own
// table (0x00ecc420). Many belong to the wizard game that shares this engine.

struct CCSpell {
    i8 slot;  // 0x00, -1: free
    u8 bolt;  // 0x01
    i8 level; // 0x02
};

// CHARCONFIG_RUNTIME_s again, with only the fields that are new.
struct CCIndyRuntime {
    u8 pad000[0x158];
    void *boomerang; // 0x158
    u8 pad15c[0x170 - 0x15c];
    f32 hover_down_speed; // 0x170
    u8 pad174[0x19c - 0x174];
    f32 hover_time; // 0x19c
    u8 pad1a0[0x1ec - 0x1a0];
    f32 turbo;       // 0x1ec
    f32 boostlength; // 0x1f0
    f32 boostwait;   // 0x1f4
    u8 pad1f8[0x204 - 0x1f8];
    u32 gcdata_flags; // 0x204
    u8 pad208[0x20c - 0x208];
    u32 builder_abilities; // 0x20c
    u8 pad210[0x21c - 0x210];

    // 0x21c
    u32 abilities_0 : 2;
    u32 can_always_dig : 1;
    u32 can_always_fix : 1;
    u32 climb_anything : 1;
    u32 magnet_climb_anything : 1;
    u32 can_always_magnet_climb : 1;
    u32 torpedo_respawn : 1;
    u32 abilities_8 : 2;
    u32 side_view : 1;
    u32 sync_rider_anims : 1;
    u32 mixing_ability : 1;
    u32 cannot_take_over : 1;
    u32 cannot_release_take_over : 1;
    u32 auto_release_coupled_take_over : 1;
    u32 dont_give_over_script_control : 1;
    u32 no_punch : 1;
    u32 dontfixtofloor : 1;
    u32 no_slide : 1;
    u32 disable_transformations : 1;
    u32 bus_stop_character : 1;
    u32 builder_tester : 1;
    u32 student : 1;
    u32 teacher : 1;
    u32 super_small : 1;
    u32 has_cloak : 1;
    u32 choke : 1;
    u32 lightning : 1;
    u32 levitation : 1;
    u32 joined_always_allow_whip_target : 1;
    u32 use_pilot_skill : 1;

    // 0x220
    u32 pilot_skill_shoot : 1;
    u32 hover_always : 1;
    u32 brawler : 3; // 1: standard, 2: advanced, 3: super, 4: sniper
    u32 drop_item_when_hit : 1;
    u32 drop_item_when_stunned : 1;
    u32 drop_all_items_when_killed : 1;
    u32 cant_block_if_lost_item : 1;
    u32 muggle : 1;
    u32 allow_coupled_ai_control : 1;
    u32 always_targetable : 1;
    u32 zap_only : 1;
    u32 can_destroy_shiny : 1;
    u32 dont_rotate_coupled : 1;
    u32 more_15 : 17;

    u8 pad224[0x23c - 0x224];
    u32 layers_refractionfix; // 0x23c
    void *wandspark;          // 0x240
    u8 pad244[0x27c - 0x244];
    i16 alter_ego; // 0x27c
    i16 sfx_misc;  // 0x27e
    u8 pad280[0x294 - 0x280];
    i16 sfx_engine_start; // 0x294
    i16 sfx_engine_idle;  // 0x296
    u8 pad298[0x2b6 - 0x298];
    i16 hold_bolt_type[2]; // 0x2b6
    i16 torpedo_type[2];   // 0x2ba
    u8 pad2be[0x2c2 - 0x2be];

    struct {
        i16 item; // -1: none
        u16 always_got : 1;
    } default_items[5]; // 0x2c2

    u8 pad2d6[0x2dc - 0x2d6];
    u8 pilot_skill_speed;   // 0x2dc
    u8 pilot_skill_turn;    // 0x2dd
    u8 pilot_skill_lift;    // 0x2de
    u8 pilot_skill_control; // 0x2df
    u8 pad2e0[0x321 - 0x2e0];
    i8 tgtsight_locator; // 0x321
    u8 pad322[0x32b - 0x322];
    u8 take_over_variant; // 0x32b
    u8 skin_group;        // 0x32c
    u8 pad32d[0x32f - 0x32d];
    i8 hair_layer; // 0x32f
    i8 hat_layer;  // 0x330
    i8 cape_layer; // 0x331
    u8 pad332[0x339 - 0x332];
    u8 torpedo_capacity; // 0x339
    u8 pad33a[0x342 - 0x33a];
    i16 idle_action;             // 0x342
    i16 tiptoe_action;           // 0x344
    i16 walk_action;             // 0x346
    i16 run_action;              // 0x348
    i16 turn_action;             // 0x34a
    i16 up_action;               // 0x34c
    i16 down_action;             // 0x34e
    i16 special_action1;         // 0x350
    i16 special_action2;         // 0x352
    i16 pilot_skill_idle_action; // 0x354
    i16 pilot_skill_walk_action; // 0x356
    i16 pilot_skill_run_action;  // 0x358
    i16 pilot_skill_turn_action; // 0x35a
    i16 pilot_skill_up_action;   // 0x35c
    i16 pilot_skill_down_action; // 0x35e
    i16 fear;                    // 0x360
    u8 phobia;                   // 0x362
    u8 phobia_area;              // 0x363
    u8 hogwarts_house;           // 0x364
    i8 die_air_punch_chance;     // 0x365, percent
    u8 force_type;               // 0x366
    u8 pad367;
    i16 whip_character;          // 0x368
    u8 whip_tex;                 // 0x36a
    u8 customisable;             // 0x36b
    i16 customiser_identity;     // 0x36c
    u16 coupled_ai_control_cone; // 0x36e
    u8 pad370[0x374 - 0x370];
    CCSpell spells[3];             // 0x374
    char dyno_vehicle_setup[0x17]; // 0x37d
};

// CCData00628a70 again, with only the fields that are new.
struct CCIndyData {
    u8 pad00[8];
    char *name;    // 0x08
    i16 use_model; // 0x0c
    u8 flags_0 : 1;
    u8 load_face_anims : 1; // 0x0e
    u8 flags_2 : 6;
    u8 painting; // 0x0f, 1: only, 2: never
};

extern i16 g_unk0105dbcc; // the character being read
#define CC_CHARACTER_ID g_unk0105dbcc
#define CC_INDY ((CCIndyRuntime *)CCS.runtime)

static __forceinline f32 CC_Abs(f32 f) {
    return f >= 0.0f ? f : -f;
}

#define CC_INDY_DATA ((CCIndyData *)CCS.character)
#define CC_READ_SWITCH(parser) (NuFParGetWord(parser) == 0 || NuStrICmp((parser)->word_buf, "off") != 0)

// The parts of a character that is put together from other characters.
struct CCSuperCharacter {
    char hat_obj[0x30];           // 0x000
    char hair_obj[0x30];          // 0x030
    char head_obj[0x30];          // 0x060
    i32 hat_layer;                // 0x090
    i32 hair_layer;               // 0x094
    i32 head_layer;               // 0x098
    char hat_tex[0x24];           // 0x09c
    char hair_tex[0x24];          // 0x0c0
    char head_tex[0x24];          // 0x0e4, the front
    char cape_tex[0x24];          // 0x108
    char arms_tex[0x24];          // 0x12c
    char hands_tex[0x24];         // 0x150
    char body_tex[0x24];          // 0x174
    char back_tex[0x24];          // 0x198
    char pants_tex[0x24];         // 0x1bc
    char legs_tex[0x24];          // 0x1e0
    char beard_tex[0x24];         // 0x204
    char glasses_left_tex[0x24];  // 0x228
    char glasses_right_tex[0x24]; // 0x24c
    char head_back_tex[0x24];     // 0x270
    char skirt_tex[0x24];         // 0x294
    u8 pad2b8[0x2cc - 0x2b8];
    i16 face; // 0x2cc
    u8 used;  // 0x2ce
};

extern CCSuperCharacter g_unk0105dbdc;
extern char g_unk0105dec8[20][0x100]; // the names of the skin groups
extern i32 g_unk0105f2c8;             // how many there are
extern u32 g_unk00e0c17c;
extern u32 g_unk00e0c184;
extern u32 g_unk00e0c188;

struct CCStringTable {
    char *Get(i32 index);
    i32 Has(char *string);
};

struct CCBuilderAbilities {
    u32 Find(char *name);
};

extern CCStringTable g_unk00ec52e8;
extern CCBuilderAbilities *g_unk0105b664;

void *FUN_008eb670(char *name);
u8 FUN_0087b1e0(char *name); // a detonator type by its name
i32 FUN_007ba030(char *name, u8 unk);
struct WORLDINFO_s;
i32 FUN_0079d830(struct WORLDINFO_s *world, char *name); // a player item type by its name
void *FUN_008c42b0(char *name);
u8 FUN_008c6c30(char *name); // a phobia area by its name
void FUN_005f6220(char *group);
char *FUN_00653cb0(char *string, i32 unk);
i32 CharVariant_Find(char *name);

void CC_name_id(NUFPAR *parser) {
    CCS.character->name_id = NuFParGetInt(parser);
}

static inline f32 NuFabsU(f32 f);

f32 NuFParGetFloat(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

void CC_mass(NUFPAR *parser) {
    CCS.character->mass = NuFParGetFloat(parser);
}

void CC_radius(NUFPAR *parser) {
    CCS.character->radius = NuFParGetFloat(parser);
}

void CC_miny(NUFPAR *parser) {
    CCS.character->miny = NuFParGetFloat(parser);
}

void CC_maxy(NUFPAR *parser) {
    CCS.character->maxy = NuFParGetFloat(parser);
}

void CC_scale(NUFPAR *parser) {
    CCS.character->scale = NuFParGetFloat(parser);
}

// One flag word of CHARCONFIG_RUNTIME_s seen as bits (CC_hero and friends
// assign single bits from an on/off keyword).
struct CCBits {
    u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
    u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
    u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
};

void CC_fixed_layers(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b15 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_crowd_character(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b16 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

i32 LayerFromName(struct GCDATA_s *character, char *name);

void CC_hair_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->hair_layer = NuAToI(parser->word_buf);
        g_unk0105dbdc.hair_layer = CC_INDY->hair_layer;
    }
}

void CC_cape_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->cape_layer = NuAToI(parser->word_buf);
    }
}

void CC_hat_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->hat_layer = NuAToI(parser->word_buf);
        g_unk0105dbdc.hat_layer = CC_INDY->hat_layer;
    }
}

static i32 CC_ParseLayerNumbers(u32 *mask, NUFPAR *parser) {
    i32 count = 0;
    *mask = 0;
    while (NuFParGetWord(parser) != 0) {
        u32 layer = NuAToI(parser->word_buf);
        if (layer <= 31) {
            *mask |= 1u << layer;
            count++;
        }
    }
    return count;
}

void CC_layers_special(NUFPAR *parser) {
    u32 *mask = &CCS.runtime->layer_mask_special;
    i32 count = CC_ParseLayerNumbers(mask, parser);
    if (count != 0) {
        CCS.runtime->layer_mask = CCS.runtime->layer_mask_medium = CCS.runtime->layer_mask_low = CCS.runtime->layer_mask_dead =
            CCS.runtime->layer_mask_special;
    }
}

void CC_layers_high(NUFPAR *parser) {
    u32 *mask = &CCS.runtime->layer_mask;
    i32 count = CC_ParseLayerNumbers(mask, parser);
    if (count != 0) {
        CCS.runtime->layer_mask_medium = CCS.runtime->layer_mask_low = CCS.runtime->layer_mask;
    }
}

void CC_layers_medium(NUFPAR *parser) {
    u32 *mask = &CCS.runtime->layer_mask_medium;
    i32 count = CC_ParseLayerNumbers(mask, parser);
    if (count != 0) {
        CCS.runtime->layer_mask_low = CCS.runtime->layer_mask_medium;
    }
}

void CC_layers_low(NUFPAR *parser) {
    u32 *mask = &CCS.runtime->layer_mask_low;
    CC_ParseLayerNumbers(mask, parser);
}

void CC_layers_dead(NUFPAR *parser) {
    u32 *mask = &CCS.runtime->layer_mask_dead;
    CC_ParseLayerNumbers(mask, parser);
}

void CC_ride_layersoff(NUFPAR *parser) {
    u32 *mask = &CCS.runtime->ride_layers_off;
    CC_ParseLayerNumbers(mask, parser);
}

i32 NuFParGetWord(NUFPAR *parser);

int NuAToI(const char *s);

i32 NuFParGetLine(NUFPAR *parser);

#undef CCL

i32 ActionFromName(const char *name);

static void CC_set_locator(NUFPAR *parser, i8 *locator) {
    if (NuFParGetWord(parser) != 0) {
        i32 value = NuAToI(parser->word_buf);
        if (value >= -1 && value < 50) {
            *locator = (i8)value;
        }
    }
}

void CC_collision_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->collision_locator);
}

void CC_weapon_locator_1(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_locator[0]);
}

void CC_weapon_locator_2(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_locator[1]);
}

void CC_weapon_locator_3(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_locator[2]);
}

void CC_weapon_locator_4(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_locator[3]);
}

void CC_weapon_shoot_locator_1(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_shoot_locator[0]);
}

void CC_weapon_shoot_locator_2(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_shoot_locator[1]);
}

void CC_weapon_shoot_locator_3(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_shoot_locator[2]);
}

void CC_weapon_shoot_locator_4(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->weapon_shoot_locator[3]);
}

void CC_shield_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->shield_locator);
}

void CC_throw_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->throw_locator);
}

void CC_place_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->place_locator);
}

void CC_grapple_gun_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->grapple_gun_locator);
}

void CC_grapple_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->grapple_locator[0]);
    CC_set_locator(parser, &CCS.runtime->grapple_locator[1]);
}

void CC_extra_character_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->extra_character_locator);
}

void CC_charplatform_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->charplatform_locator);
}

void CC_cable_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->cable_locator);
}

void CC_attracto_count_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->attracto_count_locator);
}

void CC_attracto_suck_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->attracto_suck_locator);
}

void CC_pivot_locator_1(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->pivot_locator_1);
}

void CC_pivot_locator_2(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->pivot_locator_2);
}

void CC_ride_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->ride_locator);
}

void CC_poo_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->poo_locator);
}

void CC_head_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->head_locator);
}

void CC_rocket_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->rocket_locator);
}

void CC_thingy_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->thingy_locator);
}

void CC_helmet_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->helmet_locator);
}

void CC_hat_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->hat_locator);
}

// MATCH-EXCEPTION: the original inlines this reader into both callers with no
// out-of-line copy and without rotating the loop; a static inline function
// leaves a COMDAT in the object, so it is written as a macro.
#define CC_READ_LOCATOR_INDEX(parser, locator) (NuFParGetWord(parser) == 0 ? 0 : (*(locator) = NuAToI((parser)->word_buf), 1))

void CC_shadow_locators(NUFPAR *parser) {
    u32 locator;
    CCS.runtime->shadow_locators = 0;
    while (CC_READ_LOCATOR_INDEX(parser, &locator)) {
        if (locator <= 49) {
            CCS.runtime->shadow_locators |= (u64)1 << locator;
        }
    }
}

void CC_thrust_locators(NUFPAR *parser) {
    u32 locator;
    CCS.runtime->thrust_locators = 0;
    while (CC_READ_LOCATOR_INDEX(parser, &locator)) {
        if (locator <= 49) {
            CCS.runtime->thrust_locators |= (u64)1 << locator;
        }
    }
}

void CC_hand_locators(NUFPAR *parser) {
    for (i32 i = 0; i < 2; i++) {
        CCS.runtime->hand_locators[i] = -1;
        if (NuFParGetWord(parser) != 0) {
            u32 locator = NuAToI(parser->word_buf);
            if (locator <= 49) {
                CCS.runtime->hand_locators[i] = (i8)locator;
            }
        }
    }
}

void CC_debris_locators(NUFPAR *parser) {
    for (i32 i = 0; i < 2; i++) {
        CCS.runtime->debris_locators[i] = -1;
        if (NuFParGetWord(parser) != 0) {
            u32 locator = NuAToI(parser->word_buf);
            if (locator <= 49) {
                CCS.runtime->debris_locators[i] = (i8)locator;
            }
        }
    }
}

void CC_backpack_locators(NUFPAR *parser) {
    for (i32 i = 0; i < 2; i++) {
        CCS.runtime->backpack_locators[i] = -1;
        if (NuFParGetWord(parser) != 0) {
            u32 locator = NuAToI(parser->word_buf);
            if (locator <= 49) {
                CCS.runtime->backpack_locators[i] = (i8)locator;
            }
        }
    }
}

i16 DefinedLocators_FindIX(char *name);

i32 NuFParPushCom(nufpar_s *parser, void *commands);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParInterpretWord(NUFPAR *parser);

void NuFParPopCom(NUFPAR *parser);

// parser arrives in esi (static custom convention)
static i32 ParseStreakCol(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "red") == 0) {
            return 0;
        }
        if (NuStrICmp(parser->word_buf, "green") == 0) {
            return 1;
        }
        if (NuStrICmp(parser->word_buf, "blue") == 0) {
            return 2;
        }
        if (NuStrICmp(parser->word_buf, "purple") == 0) {
            return 3;
        }
        if (NuStrICmp(parser->word_buf, "orange") == 0) {
            return 4;
        }
    }
    return -1;
}

u8 StreakTimeCharFromFloat(f32 time);

static void CC_set_streak_locators(NUFPAR *parser, i8 *joints, i8 *col, u8 *time) {
    for (i32 i = 0; i < 2; i++) {
        joints[i] = -1;
        if (NuFParGetWord(parser) != 0) {
            u32 locator = NuAToI(parser->word_buf);
            if (locator <= 49) {
                joints[i] = locator;
            }
        }
    }
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "col") == 0 || NuStrICmp(parser->word_buf, "colour") == 0) {
            i32 c = ParseStreakCol(parser);
            if (col != 0) {
                *col = c;
            }
        } else if (NuStrICmp(parser->word_buf, "time") == 0) {
            f32 t = NuFParGetFloat(parser);
            if (time != 0) {
                *time = StreakTimeCharFromFloat(t);
            }
        }
    }
}

void CC_streak_1_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, CCS.runtime->streak_joints[0], &CCS.runtime->streak_col[0], &CCS.runtime->streak_time[0]);
}

void CC_streak_2_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, CCS.runtime->streak_joints[1], &CCS.runtime->streak_col[1], &CCS.runtime->streak_time[1]);
}

void CC_streak_3_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, CCS.runtime->streak_joints[2], &CCS.runtime->streak_col[2], &CCS.runtime->streak_time[2]);
}

void CC_streak_4_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, CCS.runtime->streak_joints[3], &CCS.runtime->streak_col[3], &CCS.runtime->streak_time[3]);
}

void CC_headlight_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->headlights[g_unk00963fec].locator);
}

void CC_headlight_colour(NUFPAR *parser) {
    CCS.runtime->headlights[g_unk00963fec].colour[0] = NuFParGetFloat(parser);
    CCS.runtime->headlights[g_unk00963fec].colour[1] = NuFParGetFloat(parser);
    CCS.runtime->headlights[g_unk00963fec].colour[2] = NuFParGetFloat(parser);
}

void CC_headlight_angle(NUFPAR *parser) {
    f32 angle = NuSinApprox(0x4000 - (i32)((NuFParGetFloat(parser) * 65536.0f) / -360.0f));
    CCS.runtime->headlights[g_unk00963fec].angle = angle;
}

void CC_headlight_xang(NUFPAR *parser) {
    f32 f = NuFParGetFloat(parser);
    CCS.runtime->headlights[g_unk00963fec].xang = (u16)(f * 182.04445f);
}

void CC_headlight_yrot_speed(NUFPAR *parser) {
    f32 f = NuFParGetFloat(parser);
    CCS.runtime->headlights[g_unk00963fec].yrot_speed = (i32)(f * 65536.0f / 360.0f);
}

void CC_headlight_flash_off_time(NUFPAR *parser) {
    f32 f = NuFParGetFloat(parser);
    if (f > 0.0f) {
        CCS.runtime->headlights[g_unk00963fec].flash_off_time = f;
    }
}

void CC_headlight_flash_on_time(NUFPAR *parser) {
    f32 f = NuFParGetFloat(parser);
    if (f > 0.0f) {
        CCS.runtime->headlights[g_unk00963fec].flash_on_time = f;
    }
}

void CC_headlight_start(NUFPAR *parser) {
    if (parser != 0 && NuFParGetWord(parser) != 0) {
        g_unk00963fec = NuAToI(parser->word_buf) - 1;
        if (g_unk00963fec >= 0 && g_unk00963fec < 5) {
            NuFParPushCom(parser, g_unk00963ff0);
            while (NuFParGetLine(parser)) {
                if (NuFParGetWord(parser)) {
                    if (NuStrICmp(parser->word_buf, "}") == 0) {
                        break;
                    }
                    NuFParInterpretWord(parser);
                }
            }
            NuFParPopCom(parser);
        }
        g_unk00963fec = -1;
    }
}

void CC_splat_locators(NUFPAR *parser) {
    CCS.runtime->splat_locators = 0;
    while (NuFParGetWord(parser) != 0) {
        u32 locator = NuAToI(parser->word_buf);
        if (locator <= 49) {
            CCS.runtime->splat_locators |= (u64)1 << locator;
        }
    }
}

void CC_define_locator(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        i32 index = DefinedLocators_FindIX(parser->word_buf);
        if (index >= 0 && index < 0x10) {
            CCS.runtime->defined_locators[index] = (i8)NuFParGetInt(parser);
        }
    }
}

void CC_boost_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CCS.runtime->boost_locator);
}

static void CC_set_joint(NUFPAR *parser, i8 *joint) {
    if (NuFParGetWord(parser) != 0) {
        i32 value = NuAToI(parser->word_buf);
        if (value >= 0) {
            *joint = (i8)value;
        }
    }
}

void CC_head_joint(NUFPAR *parser) {
    CC_set_joint(parser, &CCS.runtime->head_joint);
}

void CC_cloak_joint(NUFPAR *parser) {
    CC_set_joint(parser, &CCS.runtime->cloak_joint);
}

void CC_cloak_joint2(NUFPAR *parser) {
    CC_set_joint(parser, &CCS.runtime->cloak_joint_2);
}

static void CC_set_sfx(NUFPAR *parser, i16 *sfx) {
    if (NuFParGetWord(parser) != 0) {
        *sfx = (i16)g_unk01096610->GetSfxId(parser->word_buf);
    }
}

void CC_sfx_die(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_die);
}

void CC_sfx_hurt(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_hurt);
}

void CC_sfx_doomed(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_doomed);
}

void CC_sfx_grunt(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_grunt);
}

void CC_sfx_engine(NUFPAR *parser) {
    i16 *engine = &CCS.runtime->sfx_engine;
    if (NuFParGetWord(parser) != 0) {
        *engine = (i16)g_unk01096610->GetSfxId(parser->word_buf);
    }
    CCS.runtime->flags &= ~0x20;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "move_only") == 0) {
        CCS.runtime->flags |= 0x20;
    }
}

void CC_sfx_shoot(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_shoot);
}

void CC_sfx_footstep(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_footstep);
}

void CC_sfx_chatter(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_chatter);
}

void CC_chatter_delay(NUFPAR *parser) {
    CCS.runtime->chatter_delay = (u8)NuFParGetInt(parser);
}

void CC_sfx_sabre(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_sabre);
}

void CC_sfx_punch(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_punch);
}

void CC_sfx_punch_hit(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_punch_hit);
}

void CC_sfx_beepbeep(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_beepbeep);
}

void CC_sfx_phobia(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_phobia);
}

void CC_sfx_misc(NUFPAR *parser) {
    i32 index;
    for (index = 0; index < 6; index++) {
        if (CCS.runtime->sfx_misc[index] == -1) {
            break;
        }
    }
    if (index < 6 && NuFParGetWord(parser) != 0) {
        CCS.runtime->sfx_misc[index] = (i16)g_unk01096610->GetSfxId(parser->word_buf);
    }
    index++;
    if (index < 6) {
        CCS.runtime->sfx_misc[index] = -1;
    }
}

void CC_sfx_land_normal(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_land_normal);
}

void CC_sfx_land_lunge(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_land_lunge);
}

void CC_sfx_land_slam(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_land_slam);
}

void CC_sfx_land_combatroll(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_land_combatroll);
}

void CC_sfx_siren(NUFPAR *parser) {
    CC_set_sfx(parser, &CCS.runtime->sfx_siren);
}

void CC_hero(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b20 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_villain(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b21 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_collision(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b27 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_weapon_check(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b28 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_smash_vehicle_proximities(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b29 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_use_awkward_shapes(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b30 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_throw_kill_parts_up(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b31 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_cloak_up_angle(NUFPAR *parser) {
    CCS.runtime->cloak_up_angle = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_cloak_down_angle(NUFPAR *parser) {
    CCS.runtime->cloak_down_angle = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_viewrange(NUFPAR *parser) {
    CCS.runtime->viewrange = NuFParGetFloat(parser);
}

void CC_heardistance(NUFPAR *parser) {
    CCS.runtime->heardistance = NuFParGetFloat(parser);
}

void CC_max_viewheight(NUFPAR *parser) {
    CCS.runtime->max_viewheight = NuFParGetFloat(parser);
}

void CC_min_viewheight(NUFPAR *parser) {
    CCS.runtime->min_viewheight = NuFParGetFloat(parser);
}

void CC_mediumres_swapdist(NUFPAR *parser) {
    CCS.runtime->mediumres_swapdist = NuFParGetFloat(parser);
}

void CC_lowres_swapdist(NUFPAR *parser) {
    CCS.runtime->lowres_swapdist = NuFParGetFloat(parser);
}

void CC_turn_rate_1(NUFPAR *parser) {
    f32 rate = NuFParGetFloat(parser);
    if (rate > 0.0f) {
        CCS.runtime->turn_rate_1 = rate;
        CCS.flags |= 0x2;
    }
}

void CC_turn_rate_2(NUFPAR *parser) {
    f32 rate = NuFParGetFloat(parser);
    if (rate > 0.0f) {
        CCS.runtime->turn_rate_2 = rate;
        CCS.flags |= 0x4;
    }
}

void CC_banking(NUFPAR *parser) {
    CCS.runtime->banking = NuFParGetFloat(parser);
}

void CC_banking2(NUFPAR *parser) {
    CCS.runtime->banking2 = NuFParGetFloat(parser);
}

void CC_thrust_draw_scale(NUFPAR *parser) {
    CCS.runtime->thrust_draw_scale = NuFParGetFloat(parser);
}

void CC_can_be_towed(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b0 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_use_special(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b1 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_get_torpedos(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b2 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_torpedo_target(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b5 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_zap_first(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b6 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_vehicle_explosion(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b9 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_dragbomb(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b3 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_explode_on_impact(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b7 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_immune_to_dragbombs(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b8 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_always_check_anims(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b21 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

static void CC_SetGCDataFlagsj(NUFPAR *parser, u32 flags) {
    CCS.runtime->gcdata_flags |= flags;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        CCS.runtime->gcdata_flags &= ~flags;
    }
}

void CC_choke(NUFPAR *parser) {
    CC_INDY->choke = CC_READ_SWITCH(parser);
}

void CC_lightning(NUFPAR *parser) {
    CC_INDY->lightning = CC_READ_SWITCH(parser);
}

void CC_resist_zap(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x4000);
}

void CC_has_no_turn(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x10000);
}

void CC_ghost(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x8000);
}

void CC_speed_up_time(NUFPAR *parser) {
    CCS.runtime->speed_up_time = NuFParGetFloat(parser);
}

void CC_slow_down_time(NUFPAR *parser) {
    CCS.runtime->slow_down_time = NuFParGetFloat(parser);
}

void CC_jump_move_speed_scale(NUFPAR *parser) {
    CCS.runtime->jump_move_speed_scale = NuFParGetFloat(parser);
}

void CC_loop_height(NUFPAR *parser) {
    CCS.runtime->loop_height = NuFParGetFloat(parser);
}

void CC_no_tiptoe(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x8);
}

void CC_already_got_hat(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x10);
}

void CC_punch_weapon_out(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x20);
}

void CC_can_take_over(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x40);
}

void CC_turning_circle(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x100);
}

void CC_slide_orientation(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x200);
}

void CC_can_use_cable(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x400);
}

void CC_extra_toggle(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x80000000);
}

void CC_can_flatten(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x1000);
}

void CC_tightrope_walk(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x80000);
}

void CC_car_wheels(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x100000);
}

void CC_is_a_girl(NUFPAR *parser) {
    CCS.runtime->gcdata_flags |= 0x20000;
}

void CC_is_a_boy(NUFPAR *parser) {
    CCS.runtime->gcdata_flags &= ~0x20000;
}

i32 LevelObject_FindIndexFromName(char *name);

i32 LevelObject_AddExtra(char *name, i32 kind);

void CC_icon(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.character->icon = LevelObject_FindIndexFromName(parser->word_buf);
        if (CCS.character->icon == -1 && g_unk00acb85c != 0 && LevelObject_AddExtra(parser->word_buf, 4) != 0) {
            CCS.character->icon = LevelObject_FindIndexFromName(parser->word_buf);
            NuStrCat(parser->word_buf, "1");
            LevelObject_AddExtra(parser->word_buf, 4);
        }
    }
}

void CC_weapon(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->weapon_model = LevelObject_FindIndexFromName(parser->word_buf);
        if (CCS.runtime->weapon_model == -1 && g_unk00acb85c != 0) {
            char name[96];
            i32 kind = 0;
            NuStrCpy(name, parser->word_buf);
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "level_scene") == 0) {
                    kind = 2;
                } else if (NuStrICmp(parser->word_buf, "area_scene") == 0) {
                    kind = 3;
                } else if (NuStrICmp(parser->word_buf, "icon_scene") == 0) {
                    kind = 4;
                } else if (NuStrICmp(parser->word_buf, "vehicle_scene") == 0) {
                    kind = 6;
                }
            }
            if (LevelObject_AddExtra(name, kind) != 0) {
                CCS.runtime->weapon_model = LevelObject_FindIndexFromName(name);
            }
        }
    }
}

i16 PlayerItemType_FindIXFromName(char *name);

void CC_clear_default_items(NUFPAR *parser);

void CC_default_item(NUFPAR *parser) {
    if ((CCS.flags & 0x10) == 0) {
        CCS.flags |= 0x10;
        for (i32 j = 0; j < 5; j++) {
            CC_INDY->default_items[j].item = -1;
            CC_INDY->default_items[j].always_got = 0;
        }
    }
    if (NuFParGetWord(parser) != 0) {
        i32 i;
        for (i = 0; i < 5; i++) {
            if (CC_INDY->default_items[i].item == -1) {
                break;
            }
        }
        if (i < 5) {
            CC_INDY->default_items[i].item = FUN_0079d830(0, parser->word_buf);
            if (CC_INDY->default_items[i].item != -1) {
                while (NuFParGetWord(parser) != 0) {
                    if (NuStrICmp("always_got", parser->word_buf) == 0) {
                        CC_INDY->default_items[i].always_got = 1;
                    }
                }
            }
        }
    }
}

void CC_shield_hit_points(NUFPAR *parser) {
    CCS.runtime->shield_hit_points = NuFParGetInt(parser);
}

void CC_stop_speed(NUFPAR *parser) {
    CCS.runtime->stop_speed = NuFParGetFloat(parser);
}

void CC_idle_speed(NUFPAR *parser) {
    CCS.runtime->idle_speed = NuFParGetFloat(parser);
}

void CC_tiptoe_speed(NUFPAR *parser) {
    CCS.runtime->tiptoe_speed = NuFParGetFloat(parser);
}

void CC_walk_speed(NUFPAR *parser) {
    CCS.runtime->walk_speed = NuFParGetFloat(parser);
}

void CC_run_speed(NUFPAR *parser) {
    CCS.runtime->run_speed = NuFParGetFloat(parser);
}

void CC_backwards_factor(NUFPAR *parser) {
    CCS.runtime->backwards_factor = NuFParGetFloat(parser);
}

void CC_air_gravity(NUFPAR *parser) {
    CCS.runtime->air_gravity = NuFParGetFloat(parser);
}

void CC_jump_speed(NUFPAR *parser) {
    CCS.runtime->jump_speed = NuFParGetFloat(parser);
}

void CC_jump_2_speed(NUFPAR *parser) {
    CCS.runtime->jump_2_speed = NuFParGetFloat(parser);
}

void CC_acceleration(NUFPAR *parser) {
    CCS.runtime->acceleration = NuFParGetFloat(parser);
}

// keywords "streak" and "streak_col"
void CC_streak_col(NUFPAR *parser) {
    CCS.runtime->streak_col[0] = ParseStreakCol(parser);
    CCS.runtime->streak_col[1] = CCS.runtime->streak_col[0];
    CCS.runtime->streak_col[2] = CCS.runtime->streak_col[0];
    CCS.runtime->streak_col[3] = CCS.runtime->streak_col[0];
}

void CC_hit_points(NUFPAR *parser) {
    CCS.runtime->hit_points = NuFParGetInt(parser);
}

static void CC_SetCDataFlagsj(NUFPAR *parser, u32 flags) {
    CCS.character->model_flags |= flags;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        CCS.character->model_flags &= ~flags;
    }
}

void CC_baddie(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4);
}

void CC_jedi(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8);
}

void CC_droid(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10);
}

void CC_protocol(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x30);
}

void CC_astromech(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x50);
}

void CC_cannon(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x800);
}

void CC_bounty_hunter(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x1000000);
}

void CC_blaster(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000080);
}

void CC_teleport(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x40000);
}

void CC_zipup(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x100000);
}

void CC_untargetable(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x80000);
}

void CC_orientate(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x100);
}

void CC_neutral(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x200);
}

void CC_complex_shadow(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000);
}

void CC_shadow_orientation(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x200000);
}

void CC_can_open_doors(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x400);
}

void CC_non_stick(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x800);
}

void CC_can_shoot_offscreen(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x1000);
}

void CC_can_fire(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000000);
}

i32 BoltType_FindIDByName(char *name, struct BTWorld_s *world);

void CC_bolt_type(NUFPAR *parser) {
    CCS.runtime->bolt_type = NuFParGetWord(parser) != 0 ? BoltType_FindIDByName(parser->word_buf, 0) : -1;
    CCS.runtime->bolt_type_2 = CCS.runtime->bolt_type;
}

void CC_not_using_item_sys(NUFPAR *parser) {
    CCS.runtime->flags148 |= 0x80000000;
}

void CC_minikit(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000000);
}

void CC_minikit_with_scene(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000000);
    ((CCBits *)&CCS.runtime->flags144)->b11 = CCS.character->model_flags >> 26;
}

void CC_minikit_noscenewhenplayable(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b22 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_lift_hover(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b17 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_freeze_flash(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b22 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_shoot_turning_circle(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b23 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_always_regenerate_hearts(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b25 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_always_fast_build(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags150)->b1 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_flatten_die(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b4 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_blend_to_shoot(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b6 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_blend_to_punch(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b7 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_supercounter_character(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b9 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_critter(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b10 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_poo(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b11 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_super_carry(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b12 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_zap(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b13 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_electrocute(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags150)->b0 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_put_weapon_away_on_shoot(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b14 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_always_stop_to_shoot(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b15 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_second_shot_only(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b16 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_start_punch_sfx(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b17 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_single_jump_slam(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b18 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_dont_draw_rider(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b19 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_shoot_backwards(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b22 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_glide_anytime(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b18 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_communicate(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b19 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_immune_to_magnets(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b20 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_immune_to_forcepush(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b21 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_cannot_kill(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b23 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_wait_for_weapon_in_out(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b24 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_double_jump_hover(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b25 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_category(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b26 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_force(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b27 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_white_flash(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b28 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_buck_rider(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b29 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_die_usecurrentlayers(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b30 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_weapon_draw(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b1 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_jump_fire(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b2 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_hover_over_mud(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b3 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_toggle_if_not_in_collection(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b4 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_toggle_if_in_minikit_bonus(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b5 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_deflect_bolts_in_minikit_bonus(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b6 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_has_grapple(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b7 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_hover_wings(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b8 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_has_whip(NUFPAR *parser) {
    CCS.runtime->flags148 |= 0x200;
    CC_INDY->whip_character = CharIDFromName("whip");
    CC_INDY->whip_tex = 5;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            CCS.runtime->flags148 &= ~0x200;
            CC_INDY->whip_character = -1;
            return;
        }
        if (NuStrICmp(parser->word_buf, "char") == 0) {
            if (NuFParGetWord(parser) != 0) {
                CC_INDY->whip_character = CharIDFromName(parser->word_buf);
            }
        } else if (NuStrICmp(parser->word_buf, "tex") == 0 && NuFParGetWord(parser) != 0) {
            CC_INDY->whip_tex = FUN_007ba030(parser->word_buf, CC_INDY->whip_tex);
        }
    }
}

void CC_can_scream(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b23 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_fight_sequential(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b16 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_helicopter(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b15 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_super_turn(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b26 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_respawn(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8000000);
}

void CC_vehicle(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x2000);
    CCS.runtime->flags148 |= 0x80000000;
}

void CC_floating_vehicle(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x2000);
    ((CCBits *)&CCS.runtime->flags)->b13 = CCS.character->model_flags >> 13;
}

void CC_flying_vehicle(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x2000);
    ((CCBits *)&CCS.runtime->flags)->b14 = CCS.character->model_flags >> 13;
}

void CC_only_active_when_taken_over(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x20000000);
}

void CC_beast(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x40000000);
}

void CC_prefers_brawling(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x80000000);
}

void CC_dontpush(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000);
}

void CC_dont_move_out_of_way(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x2000);
}

void CC_dontmove(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x80);
}

void CC_jetpack(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8000);
}

void CC_oldheadmovement(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x20000);
}

void CC_atatheadmovement(NUFPAR *parser) {
    CCS.runtime->flags148 |= 0x400;
}

void CC_cannotbigjump(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x200000);
}

void CC_no_offpath_teleport(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x400000);
}

void CC_no_kill_parts(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x2000000);
}

void CC_high_jump(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x400000);
}

void CC_super_strength(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x800000);
}

void CC_bypass_security(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x2000000);
}

void CC_techno(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x1);
}

void CC_hazard_protection(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x4000000);
}

void CC_wall_jump(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x8000000);
}

void CC_tightrope_tilt(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x10000000);
}

void CC_combat_roll(NUFPAR *parser) {
    CCS.runtime->gcdata_flags |= 0x40000000;
    CCS.runtime->flags144 &= ~0x80000000;
    CCS.runtime->flags148 &= ~1;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            CCS.runtime->gcdata_flags &= ~0x40000000;
        } else if (NuStrICmp(parser->word_buf, "can_get_up") == 0) {
            CCS.runtime->flags144 |= 0x80000000;
        } else if (NuStrICmp(parser->word_buf, "can_direct_land") == 0) {
            CCS.runtime->flags148 |= 1;
        }
    }
}

void CC_only_animate_when_taken_over(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b19 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_has_scene_element(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b10 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_dont_turn(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b12 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_wheelie(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b3 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_jump(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b13 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_shoot(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b14 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_blobshadow_size(NUFPAR *parser) {
    CCS.runtime->blobshadow_size = CC_Abs(NuFParGetFloat(parser));
}

void CC_blobshadow_alpha(NUFPAR *parser) {
    CCS.runtime->blobshadow_alpha = NuFParGetInt(parser);
}

void CC_weight(NUFPAR *parser) {
    CCS.runtime->weight = CC_Abs(NuFParGetFloat(parser));
}

void CC_stun_die_chance(NUFPAR *parser) {
    CCS.runtime->stun_die_chance = CC_Abs(NuFParGetFloat(parser));
}

void CC_hover_height(NUFPAR *parser) {
    CCS.runtime->hover_height = NuFParGetFloat(parser);
}

void CC_hover_time(NUFPAR *parser) {
    CC_INDY->hover_time = CC_Abs(NuFParGetFloat(parser));
}

void CC_maxheadturn(NUFPAR *parser) {
    CCS.runtime->maxheadturn = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_maxheadtilt(NUFPAR *parser) {
    CCS.runtime->maxheadtilt = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_headrotrate(NUFPAR *parser) {
    CCS.runtime->headrotrate = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_coin_value(NUFPAR *parser) {
    i32 value = NuFParGetInt(parser);
    if (value > 10000) {
        value = 10000;
    } else if (value < 0) {
        value = 0;
    }
    CCS.runtime->coin_value = (value / 10) * 10;
}

float NuAToF(const char *s);

static void CC_set_timebaseupdatei(NUFPAR *parser, i32 index) {
    if (NuFParGetWord(parser) != 0) {
        f32 distance = NuAToF(parser->word_buf);
        if (NuFParGetWord(parser) != 0) {
            i32 frames = NuAToI(parser->word_buf);
            CCS.runtime->ai_update_distance[index] = distance;
            CCS.runtime->ai_update_interval[index] = frames;
            CCS.flags |= 0x8;
        }
    }
}

// All four pass slot 0 in the shipped code.
void CC_set_timebaseupdate1(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_set_timebaseupdate2(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_set_timebaseupdate3(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_set_timebaseupdate4(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_rider_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->rider_action = ActionFromName(parser->word_buf);
    }
}

void CC_dance_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->dance_action = ActionFromName(parser->word_buf);
    }
}

static void CC_ParsePhobiaAreas(u8 *areas, NUFPAR *parser) {
    if (areas != NULL && NuFParGetWord(parser) != 0) {
        u8 area = FUN_008c6c30(parser->word_buf);
        if (area != 0) {
            if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
                *areas &= ~area;
            } else {
                *areas |= area;
            }
        }
    }
}

void CC_phobia(NUFPAR *parser) {
    CC_ParsePhobiaAreas(&CC_INDY->phobia, parser);
}

void CC_DeflectBolts(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b24 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_HoseLocators(NUFPAR *parser) {
    i32 i;
    for (i = 0; i < 4; i++) {
        if (NuFParGetWord(parser) == 0) {
            break;
        }
        i32 locator = NuAToI(parser->word_buf);
        if ((u32)locator > 49) {
            break;
        }
        CCS.runtime->hose_locators[i] = locator;
    }
    for (; i < 4; i++) {
        CCS.runtime->hose_locators[i] = -1;
    }
}

void CC_DieAir_PunchChance(NUFPAR *parser) {
    i32 chance = NuFParGetInt(parser);
    if (chance > 0) {
        CC_INDY->die_air_punch_chance = chance > 100 ? 100 : chance;
    }
}

void CC_NeedsPaddling(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b25 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_CanMindControl(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b26 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_grabber_control(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b27 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_float_high(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b28 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_use_turnmul(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b0 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_dont_trigger_vehicle_proximity(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b1 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_wall_shuffle_face_wall(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b2 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

static inline f32 PositiveFloat(f32 f) {
    return f >= 0.0f ? f : -f;
}

void CC_awkward_shape(NUFPAR *parser) {
    i32 i;
    for (i = 0; i < 4; i++) {
        if (CCS.runtime->awkward_locator[i] == -1) {
            break;
        }
    }
    if (i >= 4) {
        return;
    }
    CCS.runtime->awkward_locator[i] = -1;
    CCS.runtime->awkward_type[i] = 0;
    CCS.runtime->awkward_radius[i] = 0.0f;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "locator") == 0) {
            u32 locator = NuFParGetInt(parser);
            if (locator <= 49) {
                CCS.runtime->awkward_locator[i] = locator;
            }
        } else if (NuStrICmp(parser->word_buf, "terrain") == 0) {
            CCS.runtime->awkward_type[i] = 1;
        } else if (NuStrICmp(parser->word_buf, "terrain_xz") == 0) {
            CCS.runtime->awkward_type[i] = 2;
        } else if (NuStrICmp(parser->word_buf, "terrain_xz_with_radius") == 0) {
            CCS.runtime->awkward_type[i] = 3;
        } else if (NuStrICmp(parser->word_buf, "terrain_xz_loc") == 0) {
            CCS.runtime->awkward_type[i] = 4;
        } else if (NuStrICmp(parser->word_buf, "radius") == 0) {
            CCS.runtime->awkward_radius[i] = PositiveFloat(NuFParGetFloat(parser));
        }
    }
}

void CC_wheel_base(NUFPAR *parser) {
    CCS.runtime->gcdata_flags |= 0x200000;
    CCS.runtime->wheel_pivot = 0;
    CCS.runtime->flags &= ~0x100;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            CCS.runtime->gcdata_flags &= ~0x200000;
            return;
        }
        if (NuStrICmp(parser->word_buf, "front_x") == 0) {
            CCS.runtime->wheel_front_x = PositiveFloat(NuFParGetFloat(parser));
        } else if (NuStrICmp(parser->word_buf, "front_z") == 0) {
            CCS.runtime->wheel_front_z = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "back_x") == 0) {
            CCS.runtime->wheel_back_x = PositiveFloat(NuFParGetFloat(parser));
        } else if (NuStrICmp(parser->word_buf, "back_z") == 0) {
            CCS.runtime->wheel_back_z = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "pivot") == 0) {
            if (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "centre") == 0) {
                    CCS.runtime->wheel_pivot = 1;
                } else if (NuStrICmp(parser->word_buf, "back_only") == 0) {
                    CCS.runtime->wheel_pivot = 2;
                } else if (NuStrICmp(parser->word_buf, "front_only") == 0) {
                    CCS.runtime->wheel_pivot = 3;
                } else if (NuStrICmp(parser->word_buf, "back_to_front") == 0) {
                    CCS.runtime->wheel_pivot = 4;
                } else if (NuStrICmp(parser->word_buf, "front_to_back") == 0) {
                    CCS.runtime->wheel_pivot = 5;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "one_back_wheel") == 0) {
            CCS.runtime->flags |= 0x100;
        }
    }
}

void CC_detonator_type(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->detonator_type = FUN_0087b1e0(parser->word_buf);
    }
}

void CC_swimmer(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b30 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_diver(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b4 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_move_on_rails(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags148)->b29 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_deactivate_backtonormal(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b11 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_ai_terrain_awkwardshape(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b12 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_batarang_target(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b17 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_scare(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b18 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_cannot_freeze(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b20 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_sfx_glide_is_brolly(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags)->b24 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_backpack_layer(NUFPAR *parser) {
    i32 i;
    for (i = 0; i < 4; i++) {
        if (NuFParGetWord(parser) == 0) {
            break;
        }
        i32 layer = NuAToI(parser->word_buf);
        if ((u32)layer > 31) {
            break;
        }
        CCS.runtime->backpack_layers[i] = layer;
    }
    // The shipped code clears the hose locators here, not the layers.
    for (; i < 4; i++) {
        CCS.runtime->hose_locators[i] = -1;
    }
}

void NuFParDestroy(NUFPAR *parser);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 buffer_size);

i32 Text_StripComments(char *text, char *dest, i32 separators);

struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;

void CharConfig_SetGCDataFlagsOnAll(u32 flags) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        ((CHARCONFIG_RUNTIME_s *)GCDataList)[i].gcdata_flags |= flags;
    }
}

void CharConfig_ClearGCDataFlagsOnAll(u32 flags) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        ((CHARCONFIG_RUNTIME_s *)GCDataList)[i].gcdata_flags &= ~flags;
    }
}

i32 CharIDFromName(char *name);

i32 NuFParInterpretWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

#undef CCDATA

static inline f32 NuFabsU(f32 f) {
    f32 r;
    *(u32 *)&r = *(u32 *)&f & 0x7fffffff;
    return r;
}

void CC_zap_only(NUFPAR *parser) {
    CC_INDY->zap_only = CC_READ_SWITCH(parser);
}

void CC_levitation(NUFPAR *parser) {
    CC_INDY->levitation = CC_READ_SWITCH(parser);
}

void CC_cannot_take_over(NUFPAR *parser) {
    CC_INDY->cannot_take_over = CC_READ_SWITCH(parser);
}

void CC_cannot_release_take_over(NUFPAR *parser) {
    CC_INDY->cannot_release_take_over = CC_READ_SWITCH(parser);
}

void CC_auto_release_coupled_take_over(NUFPAR *parser) {
    CC_INDY->auto_release_coupled_take_over = CC_READ_SWITCH(parser);
}

void CC_always_targetable(NUFPAR *parser) {
    CC_INDY->always_targetable = CC_READ_SWITCH(parser);
}

void CC_dont_rotate_coupled(NUFPAR *parser) {
    CC_INDY->dont_rotate_coupled = CC_READ_SWITCH(parser);
}

void CC_side_view(NUFPAR *parser) {
    CC_INDY->side_view = CC_READ_SWITCH(parser);
}

void CC_sync_rider_anims(NUFPAR *parser) {
    CC_INDY->sync_rider_anims = CC_READ_SWITCH(parser);
}

void CC_climb_anything(NUFPAR *parser) {
    CC_INDY->climb_anything = CC_READ_SWITCH(parser);
}

void CC_magnet_climb_anything(NUFPAR *parser) {
    CC_INDY->magnet_climb_anything = CC_READ_SWITCH(parser);
}

void CC_can_always_magnet_climb(NUFPAR *parser) {
    CC_INDY->can_always_magnet_climb = CC_READ_SWITCH(parser);
}

void CC_torpedo_respawn(NUFPAR *parser) {
    CC_INDY->torpedo_respawn = CC_READ_SWITCH(parser);
}

void CC_dont_give_over_script_control(NUFPAR *parser) {
    CC_INDY->dont_give_over_script_control = CC_READ_SWITCH(parser);
}

void CC_dontfixtofloor(NUFPAR *parser) {
    CC_INDY->dontfixtofloor = CC_READ_SWITCH(parser);
}

void CC_no_slide(NUFPAR *parser) {
    CC_INDY->no_slide = CC_READ_SWITCH(parser);
}

void CC_builder_tester(NUFPAR *parser) {
    CC_INDY->builder_tester = CC_READ_SWITCH(parser);
}

void CC_no_punch(NUFPAR *parser) {
    CC_INDY->no_punch = CC_READ_SWITCH(parser);
}

void CC_mixing_ability(NUFPAR *parser) {
    CC_INDY->mixing_ability = CC_READ_SWITCH(parser);
}

void CC_disable_transformations(NUFPAR *parser) {
    CC_INDY->disable_transformations = CC_READ_SWITCH(parser);
}

void CC_bus_stop_character(NUFPAR *parser) {
    CC_INDY->bus_stop_character = CC_READ_SWITCH(parser);
}

void CC_drop_item_when_hit(NUFPAR *parser) {
    CC_INDY->drop_item_when_hit = CC_READ_SWITCH(parser);
}

void CC_drop_item_when_stunned(NUFPAR *parser) {
    CC_INDY->drop_item_when_stunned = CC_READ_SWITCH(parser);
}

void CC_drop_all_items_when_killed(NUFPAR *parser) {
    CC_INDY->drop_all_items_when_killed = CC_READ_SWITCH(parser);
}

void CC_cant_block_if_lost_item(NUFPAR *parser) {
    CC_INDY->cant_block_if_lost_item = CC_READ_SWITCH(parser);
}

void CC_allow_coupled_ai_control(NUFPAR *parser) {
    CC_INDY->allow_coupled_ai_control = CC_READ_SWITCH(parser);
}

void CC_teacher(NUFPAR *parser) {
    CC_INDY->teacher = CC_READ_SWITCH(parser);
}

void CC_student(NUFPAR *parser) {
    CC_INDY->student = CC_READ_SWITCH(parser);
}

void CC_muggle(NUFPAR *parser) {
    CC_INDY->muggle = CC_READ_SWITCH(parser);
}

void CC_has_cloak(NUFPAR *parser) {
    CC_INDY->has_cloak = CC_READ_SWITCH(parser);
}

void CC_joined_always_allow_whip_target(NUFPAR *parser) {
    CC_INDY->joined_always_allow_whip_target = CC_READ_SWITCH(parser);
}

void CC_use_pilot_skill(NUFPAR *parser) {
    CC_INDY->use_pilot_skill = CC_READ_SWITCH(parser);
}

void CC_can_always_dig(NUFPAR *parser) {
    CC_INDY->can_always_dig = CC_READ_SWITCH(parser);
}

void CC_can_always_fix(NUFPAR *parser) {
    CC_INDY->can_always_fix = CC_READ_SWITCH(parser);
}

void CC_pilot_skill_shoot(NUFPAR *parser) {
    CC_INDY->pilot_skill_shoot = CC_READ_SWITCH(parser);
}

void CC_standard_brawler(NUFPAR *parser) {
    i32 on = CC_READ_SWITCH(parser);
    CC_INDY->brawler = on ? 1 : 0;
}

void CC_advanced_brawler(NUFPAR *parser) {
    i32 on = CC_READ_SWITCH(parser);
    CC_INDY->brawler = on ? 2 : 0;
}

void CC_super_brawler(NUFPAR *parser) {
    i32 on = CC_READ_SWITCH(parser);
    CC_INDY->brawler = on ? 3 : 0;
}

void CC_sniper_brawler(NUFPAR *parser) {
    i32 on = CC_READ_SWITCH(parser);
    CC_INDY->brawler = on ? 4 : 0;
}

void CC_super_hat_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.hat_obj, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_hair_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.hair_obj, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_head_obj(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.head_obj, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_hat_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.hat_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_hair_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.hair_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_head_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.head_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_head_back_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.head_back_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_cape_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.cape_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_arms_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.arms_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_hands_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.hands_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_body_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.body_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_back_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.back_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_pants_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.pants_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_legs_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.legs_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_beard_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.beard_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_glasses_left_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.glasses_left_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_glasses_right_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.glasses_right_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_skirt_tex(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
        NuStrCpy(g_unk0105dbdc.skirt_tex, parser->word_buf);
        g_unk0105dbdc.used |= 1;
    }
}

void CC_super_hair_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        g_unk0105dbdc.hair_layer = NuAToI(parser->word_buf);
    }
}

void CC_super_head_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        g_unk0105dbdc.head_layer = NuAToI(parser->word_buf);
    }
}

void CC_super_hat_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        g_unk0105dbdc.hat_layer = NuAToI(parser->word_buf);
    }
}

void CC_idle_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->idle_action = ActionFromName(parser->word_buf);
    }
}

void CC_tiptoe_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->tiptoe_action = ActionFromName(parser->word_buf);
    }
}

void CC_walk_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->walk_action = ActionFromName(parser->word_buf);
    }
}

void CC_run_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->run_action = ActionFromName(parser->word_buf);
    }
}

void CC_turn_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->turn_action = ActionFromName(parser->word_buf);
    }
}

void CC_special_action1(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->special_action1 = ActionFromName(parser->word_buf);
    }
}

void CC_special_action2(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->special_action2 = ActionFromName(parser->word_buf);
    }
}

void CC_pilot_skill_idle_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->pilot_skill_idle_action = ActionFromName(parser->word_buf);
    }
}

void CC_pilot_skill_walk_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->pilot_skill_walk_action = ActionFromName(parser->word_buf);
    }
}

void CC_pilot_skill_run_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->pilot_skill_run_action = ActionFromName(parser->word_buf);
    }
}

void CC_pilot_skill_turn_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->pilot_skill_turn_action = ActionFromName(parser->word_buf);
    }
}

void CC_pilot_skill_up_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->pilot_skill_up_action = ActionFromName(parser->word_buf);
    }
}

void CC_pilot_skill_down_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->pilot_skill_down_action = ActionFromName(parser->word_buf);
    }
}

void CC_up_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->up_action = ActionFromName(parser->word_buf);
    }
}

void CC_down_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->down_action = ActionFromName(parser->word_buf);
    }
}

void CC_alter_ego(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->alter_ego = CharIDFromName(parser->word_buf);
    }
}

void CC_fear(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->fear = CharIDFromName(parser->word_buf);
    }
}

void CC_bsa_always(NUFPAR *parser) {
}

void CC_anim_start(NUFPAR *parser) {
}

void CC_anim_include(NUFPAR *parser) {
}

void CC_furniture(NUFPAR *parser) {
}

void CC_hover_down_speed(NUFPAR *parser) {
    CC_INDY->hover_down_speed = NuFParGetFloat(parser);
}

void CC_turbo(NUFPAR *parser) {
    CC_INDY->turbo = NuFParGetFloat(parser);
}

void CC_boostlength(NUFPAR *parser) {
    CC_INDY->boostlength = NuFParGetFloat(parser);
}

void CC_boostwait(NUFPAR *parser) {
    CC_INDY->boostwait = NuFParGetFloat(parser);
}

void CC_pilot_skill_speed(NUFPAR *parser) {
    i32 skill = (i32)NuFParGetFloat(parser);
    CC_INDY->pilot_skill_speed = skill;
}

void CC_pilot_skill_turn(NUFPAR *parser) {
    i32 skill = (i32)NuFParGetFloat(parser);
    CC_INDY->pilot_skill_turn = skill;
}

void CC_pilot_skill_lift(NUFPAR *parser) {
    i32 skill = (i32)NuFParGetFloat(parser);
    CC_INDY->pilot_skill_lift = skill;
}

void CC_pilot_skill_control(NUFPAR *parser) {
    i32 skill = (i32)NuFParGetFloat(parser);
    CC_INDY->pilot_skill_control = skill;
}

void CC_name(NUFPAR *parser) {
    CC_INDY_DATA->name = g_unk00ec52e8.Get(6);
    if (NuFParGetWord(parser) != 0) {
        FUN_005f6220("char");
        CC_INDY_DATA->name = FUN_00653cb0(parser->word_buf, 0);
        FUN_005f6220(NULL);
    }
    if (g_unk00ec52e8.Has(CC_INDY_DATA->name) != 0) {
        CC_INDY_DATA->name = g_unk00ec52e8.Get(5);
    }
}

void CC_painting_only(NUFPAR *parser) {
    CC_INDY_DATA->painting = 1;
}

void CC_painting_never(NUFPAR *parser) {
    CC_INDY_DATA->painting = 2;
}

void CC_sfx_engine_start(NUFPAR *parser) {
    CC_set_sfx(parser, &CC_INDY->sfx_engine_start);
}

void CC_sfx_engine_idle(NUFPAR *parser) {
    CC_set_sfx(parser, &CC_INDY->sfx_engine_idle);
}

void CC_can_destroy_shiny(NUFPAR *parser) {
    CC_INDY->can_destroy_shiny = 1;
}

void CC_hover_always(NUFPAR *parser) {
    CC_INDY->hover_always = 1;
}

void CC_hold_bolt_type(NUFPAR *parser) {
    CC_INDY->hold_bolt_type[0] = NuFParGetWord(parser) != 0 ? BoltType_FindIDByName(parser->word_buf, 0) : -1;
    CC_INDY->hold_bolt_type[1] = CC_INDY->hold_bolt_type[0];
}

void CC_torpedo_type(NUFPAR *parser) {
    CC_INDY->torpedo_type[0] = NuFParGetWord(parser) != 0 ? BoltType_FindIDByName(parser->word_buf, 0) : -1;
    CC_INDY->torpedo_type[1] = CC_INDY->torpedo_type[0];
}

void CC_spelllist(NUFPAR *parser) {
    i32 index;
    for (index = 0; index < 3; index++) {
        if (CC_INDY->spells[index].slot == -1) {
            break;
        }
    }
    if (index < 3) {
        CC_INDY->spells[index].slot = -1;
        while (NuFParGetWord(parser) != 0) {
            CC_INDY->spells[index].slot = index;
            if (NuStrICmp(parser->word_buf, "level") == 0) {
                u32 level = NuFParGetInt(parser);
                if (level <= 3) {
                    CC_INDY->spells[index].level = level - 1;
                }
            } else if (NuStrICmp(parser->word_buf, "name") == 0 && NuFParGetWord(parser) != 0) {
                if ((i32)g_unk00e0c17c > 0 && NuStrICmp(parser->word_buf, "mindcontrol") == 0) {
                    CC_INDY->spells[index].bolt = g_unk00e0c17c;
                } else if ((i32)g_unk00e0c184 > 0 && NuStrICmp(parser->word_buf, "serpensortia") == 0) {
                    CC_INDY->spells[index].bolt = g_unk00e0c184;
                } else if ((i32)g_unk00e0c188 > 0 && NuStrICmp(parser->word_buf, "incarcerous") == 0) {
                    CC_INDY->spells[index].bolt = g_unk00e0c188;
                } else {
                    CC_INDY->spells[index].bolt = BoltType_FindIDByName(parser->word_buf, 0);
                }
            }
        }
    }
}

void CC_use_model(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "Super_Small") == 0) {
            CC_INDY->super_small = 1;
        }
        CC_INDY_DATA->use_model = CharIDFromName(parser->word_buf);
        if (CC_INDY_DATA->use_model == CC_CHARACTER_ID) {
            CC_INDY_DATA->use_model = -1;
        }
    }
}

void CC_load_face_anims(NUFPAR *parser) {
    i32 on = CC_READ_SWITCH(parser);
    CC_INDY_DATA->load_face_anims = on;
}

void CC_super_face(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        g_unk0105dbdc.face = CharIDFromName(parser->word_buf);
        if (g_unk0105dbdc.face != -1) {
            g_unk0105dbdc.used |= 1;
        }
    }
}

void CC_skin_group(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        char *name = parser->word_buf;
        for (i32 i = 0; i < g_unk0105f2c8; i++) {
            if (NuStrICmp(name, g_unk0105dec8[i]) == 0) {
                CC_INDY->skin_group = i;
                break;
            }
        }
        if (CC_INDY->skin_group == 0xff) {
            NuStrCpy(g_unk0105dec8[g_unk0105f2c8], name);
            i32 count = g_unk0105f2c8;
            CC_INDY->skin_group = count;
            g_unk0105f2c8 = count + 1;
        }
    }
}

void CC_layers_refractionfix(NUFPAR *parser) {
    CC_ParseLayerNumbers(&CC_INDY->layers_refractionfix, parser);
}

void CC_bsa_default(NUFPAR *parser) {
    NuFParGetWord(parser);
}

void CC_tgtsight_locator(NUFPAR *parser) {
    CC_set_locator(parser, &CC_INDY->tgtsight_locator);
}

void CC_clear_sfx_misc(NUFPAR *parser) {
    CC_INDY->sfx_misc = -1;
}

void CC_customisable(NUFPAR *parser) {
    CC_INDY->customisable = NuFParGetInt(parser);
}

void CC_customiser_identity(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->customiser_identity = CharIDFromName(parser->word_buf) + 1;
    }
}

void CC_dont_tb_update(NUFPAR *parser) {
    CC_INDY->gcdata_flags |= 4;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        CC_INDY->gcdata_flags &= ~4;
    }
}

void CC_not_got_hat(NUFPAR *parser) {
    CC_INDY->gcdata_flags &= ~0x10;
}

void CC_variant_limits_take_over(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->take_over_variant = CharVariant_Find(parser->word_buf);
    }
}

void CC_clear_default_items(NUFPAR *parser) {
    CCS.flags |= 0x10;
    for (i32 i = 0; i < 5; i++) {
        CC_INDY->default_items[i].item = -1;
        CC_INDY->default_items[i].always_got = 0;
    }
}

void CC_boomerang(NUFPAR *parser) {
    CC_INDY->boomerang = NULL;
    CC_INDY->gcdata_flags &= ~0x20000000;
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->boomerang = FUN_008c42b0(parser->word_buf);
        if (CC_INDY->boomerang != NULL) {
            CC_INDY->gcdata_flags |= 0x20000000;
        }
    }
}

void CC_phobia_area(NUFPAR *parser) {
    CC_ParsePhobiaAreas(&CC_INDY->phobia_area, parser);
}

void CC_hogwarts_house(NUFPAR *parser) {
    while (NuFParGetWord(parser) != 0) {
        CC_INDY->hogwarts_house = 0;
        if (NuStrICmp(parser->word_buf, "Gryffindor") == 0) {
            CC_INDY->hogwarts_house |= 1;
        } else if (NuStrICmp(parser->word_buf, "Ravenclaw") == 0) {
            CC_INDY->hogwarts_house |= 2;
        } else if (NuStrICmp(parser->word_buf, "Hufflepuff") == 0) {
            CC_INDY->hogwarts_house |= 4;
        } else if (NuStrICmp(parser->word_buf, "Slytherin") == 0) {
            CC_INDY->hogwarts_house |= 8;
        } else if (NuStrICmp(parser->word_buf, "Special") == 0) {
            CC_INDY->hogwarts_house |= 0x10;
        } else if (NuStrICmp(parser->word_buf, "All") == 0) {
            CC_INDY->hogwarts_house |= 0xf;
        }
    }
}

void CC_force_type(NUFPAR *parser) {
    while (NuFParGetWord(parser) != 0) {
        CC_INDY->force_type = 0;
        if (NuStrICmp(parser->word_buf, "XY") == 0) {
            CC_INDY->force_type |= 1;
        } else if (NuStrICmp(parser->word_buf, "Y") == 0) {
            CC_INDY->force_type |= 2;
        }
    }
}

void CC_torpedo_capacity(NUFPAR *parser) {
    i32 capacity = NuFParGetInt(parser);
    CC_INDY->torpedo_capacity = capacity < 1 ? 1 : capacity > 5 ? 5 : capacity;
}

void CC_coupled_ai_control_cone(NUFPAR *parser) {
    CC_INDY->coupled_ai_control_cone = (u16)(NuFParGetFloat(parser) * 182.04445f);
}

void CC_wandspark(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->wandspark = FUN_008eb670(parser->word_buf);
    }
}

void CC_clear_builder_abilities(NUFPAR *parser) {
    CC_INDY->builder_abilities = 0;
}

void CC_builder_ability(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CC_INDY->builder_abilities |= g_unk0105b664->Find(parser->word_buf);
    }
}

void CC_DynoVehicleSetup(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        NuStrNCpy(CC_INDY->dyno_vehicle_setup, parser->word_buf, 0x17);
    }
}
