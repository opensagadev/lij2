#include "../nu2api/nucore/common.h"
#include <stddef.h>

struct nufpar_s;

void FUN_00739d70(void);
void FUN_00739d90(void);
void FUN_00739da0(void);
void FUN_00739e90(void);
void FUN_00739dc0(void);
extern "C" void SockParName(void);
void FUN_00739e10(void);
void FUN_00739e50(void);
void FUN_00739eb0(void);
void FUN_00739ec0(void);
void FUN_00739f90(void);
void FUN_007e3ea0(void);
void FUN_007e41f0(void);
void FUN_007e4500(void);
void FUN_007e5390(void);
void FUN_007e2110(void);
void FUN_007e5bb0(void);
void FUN_007e2130(void);
void FUN_007e2e40(void);
void FUN_007e6950(void);
void FUN_007e6440(void);
void FUN_007e65e0(void);
void LC_BL_mipmapmode(struct nufpar_s *);
void LC_BL_fix_strobing_anims(struct nufpar_s *);
void LC_BL_max_ter_groups(struct nufpar_s *);
void LC_BL_max_ter_platforms(struct nufpar_s *);
void FUN_0080cd40(nufpar_s *parser);
void LC_AL_backr(struct nufpar_s *);
void LC_AL_backg(struct nufpar_s *);
void LC_AL_backb(struct nufpar_s *);
void LC_AL_backr_top(struct nufpar_s *);
void LC_AL_backg_top(struct nufpar_s *);
void LC_AL_backb_top(struct nufpar_s *);
void LC_AL_backr_bottom(struct nufpar_s *);
void LC_AL_backg_bottom(struct nufpar_s *);
void LC_AL_backb_bottom(struct nufpar_s *);
void LC_AL_farclip_hack(struct nufpar_s *);
void LC_AL_farclip(struct nufpar_s *);
void LC_AL_nearclip(struct nufpar_s *);
void FUN_0080d080(nufpar_s *parser);
void LC_AL_hover_height(struct nufpar_s *);
void LC_AL_blobshadow_alpha(struct nufpar_s *);
void LC_AL_blobshadow_fadenear(struct nufpar_s *);
void LC_AL_blobshadow_fadefar(struct nufpar_s *);
void LC_AL_reflect_range(struct nufpar_s *);
void LC_AL_reflect_y(struct nufpar_s *);
void LC_AL_metal(struct nufpar_s *);
void LC_AL_in_space(struct nufpar_s *);
void LC_AL_override_nopickupgravity(struct nufpar_s *);
void FUN_0080d1f0(nufpar_s *parser);
void FUN_0080d230(nufpar_s *parser);
void FUN_0080d260(nufpar_s *parser);
void FUN_0080d290(nufpar_s *parser);
void FUN_0080d2c0(nufpar_s *parser);
void LC_AL_hidden_icons(struct nufpar_s *);
void LC_AL_underwater_hidden_icons(struct nufpar_s *);
void LC_AL_pickups_to_panel(struct nufpar_s *);
void LC_AL_forget_takeovers(struct nufpar_s *);
void LC_AL_narrow_socks(struct nufpar_s *);
void LC_AL_camera_rain(struct nufpar_s *);
void LC_AL_terrain_rain(struct nufpar_s *);
void LC_AL_double_score(struct nufpar_s *);
void LC_AL_flat_terrain(struct nufpar_s *);
void FUN_0080d4b0(nufpar_s *parser);
void LC_AL_cam_tilt(struct nufpar_s *);
void LC_AL_raycaststep(struct nufpar_s *);
void LC_AL_plat_scan_dist(struct nufpar_s *);
extern "C" void FUN_0080d530(nufpar_s *parser);
void FUN_0080d570(nufpar_s *parser);
void FUN_0080d5a0(nufpar_s *parser);
void LC_AL_waterripple_startcol_r(struct nufpar_s *);
void LC_AL_waterripple_startcol_g(struct nufpar_s *);
void LC_AL_waterripple_startcol_b(struct nufpar_s *);
void LC_AL_waterripple_startcol_a(struct nufpar_s *);
void LC_AL_waterripple_endcol_r(struct nufpar_s *);
void LC_AL_waterripple_endcol_g(struct nufpar_s *);
void LC_AL_waterripple_endcol_b(struct nufpar_s *);
void LC_AL_waterripple_endcol_a(struct nufpar_s *);
void LC_AL_waterripple_life(struct nufpar_s *);
void LC_AL_cam_pullback_dist(struct nufpar_s *);
void LC_AL_cam_lateral_dist(struct nufpar_s *);
void LC_AL_cam_look_rot_mul(struct nufpar_s *);
void LC_AL_cam_look_rot_mul_x(struct nufpar_s *);
void LC_AL_cam_look_rot_mul_y(struct nufpar_s *);
void LC_AL_campos_seek(struct nufpar_s *);
void LC_AL_camang_seek(struct nufpar_s *);
void LC_AL_shadowtype(struct nufpar_s *);
void LC_AL_music(struct nufpar_s *);
void LC_AL_music_other(struct nufpar_s *);
void LC_AL_sfx_ambient(struct nufpar_s *);
void LC_AL_conveyor(struct nufpar_s *);
void LC_AL_char_clip_dist(struct nufpar_s *);
void FUN_0080d960(nufpar_s *parser);
void FUN_0080d980(nufpar_s *parser);
void FUN_0080d9a0(nufpar_s *parser);
void FUN_0080d9c0(nufpar_s *parser);
void FUN_0080d9e0(nufpar_s *parser);
void FUN_0080da00(nufpar_s *parser);
void FUN_0080da50(nufpar_s *parser);
void CS_fpsec(struct nufpar_s *);
extern "C" void CS_no_fog(nufpar_s *parser);
void CS_draw_world(struct nufpar_s *);
void CS_in_game(struct nufpar_s *);
void CS_blobshadow_alpha(struct nufpar_s *);
void CS_blobshadow_fadenear(struct nufpar_s *);
void CS_blobshadow_fadefar(struct nufpar_s *);
void CS_reflect_range(struct nufpar_s *);
void CS_render_group(struct nufpar_s *);
void CS_deb_page(struct nufpar_s *);
void CS_stop_debris(struct nufpar_s *);
extern "C" void CS_snap_out(nufpar_s *parser);
void CS_fade_up_at_start(struct nufpar_s *);
void CS_fade_down_at_end(struct nufpar_s *);
extern "C" void CS_wipe_out(nufpar_s *parser);
extern "C" void CS_new_mode(nufpar_s *parser);
extern "C" void CS_cam_only(nufpar_s *parser);
extern "C" void CS_replace_players(nufpar_s *parser);
void CS_burnout_threshold(struct nufpar_s *);
void CS_burnout_intensity(struct nufpar_s *);
void CS_burnout_flare(struct nufpar_s *);
void FUN_00844490(nufpar_s *parser);
extern "C" void CS_start_cam(nufpar_s *parser);
extern "C" void CS_super_widescreen(nufpar_s *parser);
void CS_go_through_door(struct nufpar_s *);
void CS_sfx(struct nufpar_s *);
void CS_play_sfx(struct nufpar_s *);
void FUN_00844770(nufpar_s *parser);
void CS_goto_level(struct nufpar_s *);
void CS_skipto_level(struct nufpar_s *);
void FUN_008448a0(nufpar_s *parser);
void CS_next_cut_scene(struct nufpar_s *);
extern "C" void CS_hold_audio(nufpar_s *parser);
extern "C" void CS_level_intro(nufpar_s *parser);
void FUN_008449a0(nufpar_s *parser);
void FUN_008449b0(nufpar_s *parser);
void CS_tex_anim(struct nufpar_s *);
void CS_fadescreen(struct nufpar_s *);
void CS_fadefog(struct nufpar_s *);
void CS_subtitle(struct nufpar_s *);
void CS_map_overlay(struct nufpar_s *);
extern "C" void CS_playonce(nufpar_s *parser);
extern "C" void CS_nextcutscene_inplayablelevel(nufpar_s *parser);
void CS_cutsceneplayerobj(struct nufpar_s *);
void FUN_00844e30(nufpar_s *parser);
void FUN_00844dc0(nufpar_s *parser);
void FUN_00844db0(nufpar_s *parser);
void CS_nearclip(struct nufpar_s *);
void CS_farclip(struct nufpar_s *);
void CS_draw_gizmo_sys(struct nufpar_s *);
void CS_update_gizmo_flow(struct nufpar_s *);
void FUN_008441a0(nufpar_s *parser);
void FUN_008441b0(nufpar_s *parser);
void CS_replace_suits(struct nufpar_s *);
void FUN_008441c0(nufpar_s *parser);
void FUN_008441d0(nufpar_s *parser);
void FUN_00844520(nufpar_s *parser);
void FUN_00844540(nufpar_s *parser);
void FUN_008616b0(nufpar_s *parser);
void FUN_008615a0(nufpar_s *parser);
void FUN_008615e0(nufpar_s *parser);
void FUN_008615c0(nufpar_s *parser);
void FUN_00861720(nufpar_s *parser);
void FUN_008616d0(nufpar_s *parser);
void FUN_00861770(nufpar_s *parser);
void FUN_008617d0(nufpar_s *parser);
void Grab_radius(struct nufpar_s *);
void Grab_speed(struct nufpar_s *);
void Grab_rotate(struct nufpar_s *);
void Grab_scale(struct nufpar_s *);
void FUN_008774a0(nufpar_s *parser);
void FUN_008774b0(nufpar_s *parser);
void Grab_character(struct nufpar_s *);
void FUN_00877510(nufpar_s *parser);
void FUN_008774c0(nufpar_s *parser);
void Grab_shadow(struct nufpar_s *);
void Grab_minrot(struct nufpar_s *);
void Grab_maxrot(struct nufpar_s *);
void Grab_start_ang(struct nufpar_s *);
void FUN_00877720(nufpar_s *parser);
void FUN_008776b0(nufpar_s *parser);
void FUN_008776c0(nufpar_s *parser);
void Grab_can_bounce_heavy(struct nufpar_s *);
void Grab_seek_to_plug(struct nufpar_s *);
void Grab_magnet(struct nufpar_s *);
void Grab_crane(struct nufpar_s *);
void FUN_00877710(nufpar_s *parser);
void Grab_grabeffect(struct nufpar_s *);
void Grab_grabsoundeffect(struct nufpar_s *);
void Grab_swapblowup(struct nufpar_s *);
void Grab_sfx(struct nufpar_s *);
void Grab_drop_when_disabled(struct nufpar_s *);
void CC_headlight_locator(struct nufpar_s *);
void CC_headlight_colour(struct nufpar_s *);
void CC_headlight_angle(struct nufpar_s *);
void CC_headlight_xang(struct nufpar_s *);
void CC_headlight_yrot_speed(struct nufpar_s *);
void CC_headlight_flash_on_time(struct nufpar_s *);
void CC_headlight_flash_off_time(struct nufpar_s *);
void FUN_008a1eb0(nufpar_s *parser);
void FUN_008a1ee0(nufpar_s *parser);
void FUN_008a1f10(nufpar_s *parser);
void CC_use_model(struct nufpar_s *);
void CC_name_id(struct nufpar_s *);
void CC_name(struct nufpar_s *);
void CC_mass(struct nufpar_s *);
void CC_radius(struct nufpar_s *);
void CC_miny(struct nufpar_s *);
void CC_maxy(struct nufpar_s *);
void CC_scale(struct nufpar_s *);
void CC_load_face_anims(struct nufpar_s *);
void CC_painting_only(struct nufpar_s *);
void CC_painting_never(struct nufpar_s *);
void CC_super_face(struct nufpar_s *);
void CC_super_hat_obj(struct nufpar_s *);
void CC_super_hair_obj(struct nufpar_s *);
void CC_super_head_obj(struct nufpar_s *);
void CC_super_hat_tex(struct nufpar_s *);
void CC_super_hair_tex(struct nufpar_s *);
void CC_super_head_tex(struct nufpar_s *);
void CC_super_head_back_tex(struct nufpar_s *);
void CC_super_cape_tex(struct nufpar_s *);
void CC_super_arms_tex(struct nufpar_s *);
void CC_super_hands_tex(struct nufpar_s *);
void CC_super_body_tex(struct nufpar_s *);
void CC_super_back_tex(struct nufpar_s *);
void CC_super_pants_tex(struct nufpar_s *);
void CC_super_legs_tex(struct nufpar_s *);
void CC_super_beard_tex(struct nufpar_s *);
void CC_super_glasses_left_tex(struct nufpar_s *);
void CC_super_glasses_right_tex(struct nufpar_s *);
void CC_super_skirt_tex(struct nufpar_s *);
void CC_hair_layer(struct nufpar_s *);
void CC_cape_layer(struct nufpar_s *);
void CC_hat_layer(struct nufpar_s *);
void CC_fixed_layers(struct nufpar_s *);
void CC_crowd_character(struct nufpar_s *);
void CC_skin_group(struct nufpar_s *);
void CC_layers_special(struct nufpar_s *);
void CC_layers_high(struct nufpar_s *);
void CC_layers_medium(struct nufpar_s *);
void CC_layers_low(struct nufpar_s *);
void CC_layers_dead(struct nufpar_s *);
void CC_layers_refractionfix(struct nufpar_s *);
void CC_ride_layersoff(struct nufpar_s *);
void CC_super_hair_layer(struct nufpar_s *);
void CC_super_head_layer(struct nufpar_s *);
void CC_super_hat_layer(struct nufpar_s *);
void CC_bsa_default(struct nufpar_s *);
void CC_bsa_always(struct nufpar_s *);
void CC_anim_start(struct nufpar_s *);
void CC_anim_include(struct nufpar_s *);
void CC_collision_locator(struct nufpar_s *);
void CC_weapon_locator_1(struct nufpar_s *);
void CC_weapon_locator_2(struct nufpar_s *);
void CC_weapon_locator_3(struct nufpar_s *);
void CC_weapon_locator_4(struct nufpar_s *);
void CC_weapon_shoot_locator_1(struct nufpar_s *);
void CC_weapon_shoot_locator_2(struct nufpar_s *);
void CC_weapon_shoot_locator_3(struct nufpar_s *);
void CC_weapon_shoot_locator_4(struct nufpar_s *);
void CC_shield_locator(struct nufpar_s *);
void CC_throw_locator(struct nufpar_s *);
void CC_place_locator(struct nufpar_s *);
void CC_grapple_gun_locator(struct nufpar_s *);
void CC_grapple_locator(struct nufpar_s *);
void CC_extra_character_locator(struct nufpar_s *);
void CC_charplatform_locator(struct nufpar_s *);
void CC_cable_locator(struct nufpar_s *);
void CC_attracto_count_locator(struct nufpar_s *);
void CC_attracto_suck_locator(struct nufpar_s *);
void CC_pivot_locator_1(struct nufpar_s *);
void CC_pivot_locator_2(struct nufpar_s *);
void CC_ride_locator(struct nufpar_s *);
void CC_poo_locator(struct nufpar_s *);
void CC_boost_locator(struct nufpar_s *);
void CC_tgtsight_locator(struct nufpar_s *);
void CC_head_locator(struct nufpar_s *);
void CC_rocket_locator(struct nufpar_s *);
void CC_thingy_locator(struct nufpar_s *);
void CC_helmet_locator(struct nufpar_s *);
void CC_hat_locator(struct nufpar_s *);
void CC_shadow_locators(struct nufpar_s *);
void CC_thrust_locators(struct nufpar_s *);
void CC_hand_locators(struct nufpar_s *);
void CC_streak_1_locators(struct nufpar_s *);
void CC_streak_2_locators(struct nufpar_s *);
void CC_streak_3_locators(struct nufpar_s *);
void CC_streak_4_locators(struct nufpar_s *);
void CC_headlight_start(struct nufpar_s *);
void CC_backpack_locators(struct nufpar_s *);
void CC_splat_locators(struct nufpar_s *);
void CC_debris_locators(struct nufpar_s *);
void CC_define_locator(struct nufpar_s *);
void CC_head_joint(struct nufpar_s *);
void CC_cloak_joint(struct nufpar_s *);
void CC_cloak_joint2(struct nufpar_s *);
void CC_sfx_die(struct nufpar_s *);
void CC_sfx_hurt(struct nufpar_s *);
void CC_sfx_doomed(struct nufpar_s *);
void CC_sfx_grunt(struct nufpar_s *);
void CC_sfx_engine(struct nufpar_s *);
void CC_sfx_engine_start(struct nufpar_s *);
void CC_sfx_engine_idle(struct nufpar_s *);
void CC_sfx_shoot(struct nufpar_s *);
void CC_sfx_footstep(struct nufpar_s *);
void CC_sfx_chatter(struct nufpar_s *);
void CC_chatter_delay(struct nufpar_s *);
void CC_sfx_sabre(struct nufpar_s *);
void CC_sfx_punch(struct nufpar_s *);
void CC_sfx_punch_hit(struct nufpar_s *);
void CC_sfx_beepbeep(struct nufpar_s *);
void CC_sfx_phobia(struct nufpar_s *);
void CC_sfx_misc(struct nufpar_s *);
void CC_clear_sfx_misc(struct nufpar_s *);
void CC_sfx_land_normal(struct nufpar_s *);
void CC_sfx_land_lunge(struct nufpar_s *);
void CC_sfx_land_slam(struct nufpar_s *);
void CC_sfx_land_combatroll(struct nufpar_s *);
void CC_sfx_siren(struct nufpar_s *);
void CC_customisable(struct nufpar_s *);
void CC_customiser_identity(struct nufpar_s *);
void CC_alter_ego(struct nufpar_s *);
void CC_hero(struct nufpar_s *);
void CC_villain(struct nufpar_s *);
void CC_no_collision(struct nufpar_s *);
void CC_no_weapon_check(struct nufpar_s *);
void CC_smash_vehicle_proximities(struct nufpar_s *);
void CC_use_awkward_shapes(struct nufpar_s *);
void CC_throw_kill_parts_up(struct nufpar_s *);
void CC_cloak_up_angle(struct nufpar_s *);
void CC_cloak_down_angle(struct nufpar_s *);
void CC_viewrange(struct nufpar_s *);
void CC_heardistance(struct nufpar_s *);
void CC_max_viewheight(struct nufpar_s *);
void CC_min_viewheight(struct nufpar_s *);
void CC_mediumres_swapdist(struct nufpar_s *);
void CC_lowres_swapdist(struct nufpar_s *);
void CC_turn_rate_1(struct nufpar_s *);
void CC_turn_rate_2(struct nufpar_s *);
void CC_banking(struct nufpar_s *);
void CC_banking2(struct nufpar_s *);
void CC_thrust_draw_scale(struct nufpar_s *);
void CC_can_be_towed(struct nufpar_s *);
void CC_use_special(struct nufpar_s *);
void CC_get_torpedos(struct nufpar_s *);
void CC_dragbomb(struct nufpar_s *);
void CC_dont_tb_update(struct nufpar_s *);
void CC_explode_on_impact(struct nufpar_s *);
void CC_immune_to_dragbombs(struct nufpar_s *);
void CC_always_check_anims(struct nufpar_s *);
void CC_torpedo_target(struct nufpar_s *);
void CC_zap_first(struct nufpar_s *);
void CC_zap_only(struct nufpar_s *);
void CC_vehicle_explosion(struct nufpar_s *);
void CC_choke(struct nufpar_s *);
void CC_lightning(struct nufpar_s *);
void CC_levitation(struct nufpar_s *);
void CC_resist_zap(struct nufpar_s *);
void CC_ghost(struct nufpar_s *);
void CC_has_no_turn(struct nufpar_s *);
void CC_speed_up_time(struct nufpar_s *);
void CC_slow_down_time(struct nufpar_s *);
void CC_jump_move_speed_scale(struct nufpar_s *);
void CC_loop_height(struct nufpar_s *);
void CC_no_tiptoe(struct nufpar_s *);
void CC_already_got_hat(struct nufpar_s *);
void CC_not_got_hat(struct nufpar_s *);
void CC_punch_weapon_out(struct nufpar_s *);
void CC_can_take_over(struct nufpar_s *);
void CC_variant_limits_take_over(struct nufpar_s *);
void CC_turning_circle(struct nufpar_s *);
void CC_slide_orientation(struct nufpar_s *);
void CC_can_use_cable(struct nufpar_s *);
void CC_extra_toggle(struct nufpar_s *);
void CC_can_flatten(struct nufpar_s *);
void CC_can_destroy_shiny(struct nufpar_s *);
void CC_flatten_die(struct nufpar_s *);
void CC_can_blend_to_shoot(struct nufpar_s *);
void CC_can_blend_to_punch(struct nufpar_s *);
void CC_supercounter_character(struct nufpar_s *);
void CC_critter(struct nufpar_s *);
void CC_tightrope_walk(struct nufpar_s *);
void CC_car_wheels(struct nufpar_s *);
void CC_cannot_take_over(struct nufpar_s *);
void CC_cannot_release_take_over(struct nufpar_s *);
void CC_auto_release_coupled_take_over(struct nufpar_s *);
void CC_is_a_girl(struct nufpar_s *);
void CC_is_a_boy(struct nufpar_s *);
void CC_icon(struct nufpar_s *);
void CC_weapon(struct nufpar_s *);
void CC_default_item(struct nufpar_s *);
void CC_clear_default_items(struct nufpar_s *);
void CC_shield_hit_points(struct nufpar_s *);
void CC_stop_speed(struct nufpar_s *);
void CC_idle_speed(struct nufpar_s *);
void CC_tiptoe_speed(struct nufpar_s *);
void CC_walk_speed(struct nufpar_s *);
void CC_run_speed(struct nufpar_s *);
void CC_hover_down_speed(struct nufpar_s *);
void CC_backwards_factor(struct nufpar_s *);
void CC_air_gravity(struct nufpar_s *);
void CC_jump_speed(struct nufpar_s *);
void CC_jump_2_speed(struct nufpar_s *);
void CC_acceleration(struct nufpar_s *);
void CC_streak_col(struct nufpar_s *);
void CC_hit_points(struct nufpar_s *);
void CC_furniture(struct nufpar_s *);
void CC_baddie(struct nufpar_s *);
void CC_jedi(struct nufpar_s *);
void CC_droid(struct nufpar_s *);
void CC_protocol(struct nufpar_s *);
void CC_astromech(struct nufpar_s *);
void CC_cannon(struct nufpar_s *);
void CC_bounty_hunter(struct nufpar_s *);
void CC_blaster(struct nufpar_s *);
void CC_teleport(struct nufpar_s *);
void CC_zipup(struct nufpar_s *);
void CC_untargetable(struct nufpar_s *);
void CC_always_targetable(struct nufpar_s *);
void CC_orientate(struct nufpar_s *);
void CC_neutral(struct nufpar_s *);
void CC_complex_shadow(struct nufpar_s *);
void CC_shadow_orientation(struct nufpar_s *);
void CC_can_open_doors(struct nufpar_s *);
void CC_non_stick(struct nufpar_s *);
void CC_can_shoot_offscreen(struct nufpar_s *);
void CC_can_fire(struct nufpar_s *);
void CC_dont_rotate_coupled(struct nufpar_s *);
void CC_use_pilot_skill(struct nufpar_s *);
void CC_pilot_skill_speed(struct nufpar_s *);
void CC_pilot_skill_turn(struct nufpar_s *);
void CC_pilot_skill_lift(struct nufpar_s *);
void CC_pilot_skill_control(struct nufpar_s *);
void CC_pilot_skill_shoot(struct nufpar_s *);
void CC_bolt_type(struct nufpar_s *);
void CC_hold_bolt_type(struct nufpar_s *);
void CC_torpedo_type(struct nufpar_s *);
void CC_not_using_item_sys(struct nufpar_s *);
void CC_can_poo(struct nufpar_s *);
void CC_can_super_carry(struct nufpar_s *);
void CC_can_zap(struct nufpar_s *);
void CC_can_electrocute(struct nufpar_s *);
void CC_put_weapon_away_on_shoot(struct nufpar_s *);
void CC_always_stop_to_shoot(struct nufpar_s *);
void CC_second_shot_only(struct nufpar_s *);
void CC_no_start_punch_sfx(struct nufpar_s *);
void CC_single_jump_slam(struct nufpar_s *);
void CC_dont_draw_rider(struct nufpar_s *);
void CC_shoot_backwards(struct nufpar_s *);
void CC_minikit(struct nufpar_s *);
void CC_minikit_with_scene(struct nufpar_s *);
void CC_minikit_noscenewhenplayable(struct nufpar_s *);
void CC_lift_hover(struct nufpar_s *);
void CC_side_view(struct nufpar_s *);
void CC_sync_rider_anims(struct nufpar_s *);
void CC_freeze_flash(struct nufpar_s *);
void CC_shoot_turning_circle(struct nufpar_s *);
void CC_always_regenerate_hearts(struct nufpar_s *);
void CC_always_fast_build(struct nufpar_s *);
void CC_can_always_dig(struct nufpar_s *);
void CC_can_always_fix(struct nufpar_s *);
void CC_climb_anything(struct nufpar_s *);
void CC_magnet_climb_anything(struct nufpar_s *);
void CC_can_always_magnet_climb(struct nufpar_s *);
void CC_torpedo_respawn(struct nufpar_s *);
void CC_glide_anytime(struct nufpar_s *);
void CC_can_communicate(struct nufpar_s *);
void CC_immune_to_magnets(struct nufpar_s *);
void CC_immune_to_forcepush(struct nufpar_s *);
void CC_cannot_kill(struct nufpar_s *);
void CC_wait_for_weapon_in_out(struct nufpar_s *);
void CC_double_jump_hover(struct nufpar_s *);
void CC_no_category(struct nufpar_s *);
void CC_no_force(struct nufpar_s *);
void CC_white_flash(struct nufpar_s *);
void CC_buck_rider(struct nufpar_s *);
void CC_die_usecurrentlayers(struct nufpar_s *);
void CC_no_weapon_draw(struct nufpar_s *);
void CC_no_jump_fire(struct nufpar_s *);
void CC_hover_over_mud(struct nufpar_s *);
void CC_toggle_if_not_in_collection(struct nufpar_s *);
void CC_toggle_if_in_minikit_bonus(struct nufpar_s *);
void CC_deflect_bolts_in_minikit_bonus(struct nufpar_s *);
void CC_has_grapple(struct nufpar_s *);
void CC_hover_wings(struct nufpar_s *);
void CC_has_whip(struct nufpar_s *);
void CC_can_scream(struct nufpar_s *);
void CC_respawn(struct nufpar_s *);
void CC_vehicle(struct nufpar_s *);
void CC_floating_vehicle(struct nufpar_s *);
void CC_flying_vehicle(struct nufpar_s *);
void CC_helicopter(struct nufpar_s *);
void CC_super_turn(struct nufpar_s *);
void CC_fight_sequential(struct nufpar_s *);
void CC_only_active_when_taken_over(struct nufpar_s *);
void CC_dont_give_over_script_control(struct nufpar_s *);
void CC_only_animate_when_taken_over(struct nufpar_s *);
void CC_beast(struct nufpar_s *);
void CC_prefers_brawling(struct nufpar_s *);
void CC_dontpush(struct nufpar_s *);
void CC_dont_move_out_of_way(struct nufpar_s *);
void CC_dontmove(struct nufpar_s *);
void CC_dontfixtofloor(struct nufpar_s *);
void CC_no_slide(struct nufpar_s *);
void CC_builder_tester(struct nufpar_s *);
void CC_jetpack(struct nufpar_s *);
void CC_oldheadmovement(struct nufpar_s *);
void CC_atatheadmovement(struct nufpar_s *);
void CC_cannotbigjump(struct nufpar_s *);
void CC_no_offpath_teleport(struct nufpar_s *);
void CC_no_kill_parts(struct nufpar_s *);
void CC_high_jump(struct nufpar_s *);
void CC_super_strength(struct nufpar_s *);
void CC_bypass_security(struct nufpar_s *);
void CC_techno(struct nufpar_s *);
void CC_hazard_protection(struct nufpar_s *);
void CC_wall_jump(struct nufpar_s *);
void CC_boomerang(struct nufpar_s *);
void CC_batarang_target(struct nufpar_s *);
void CC_tightrope_tilt(struct nufpar_s *);
void CC_combat_roll(struct nufpar_s *);
void CC_has_scene_element(struct nufpar_s *);
void CC_dont_turn(struct nufpar_s *);
void CC_wheelie(struct nufpar_s *);
void CC_no_jump(struct nufpar_s *);
void CC_no_shoot(struct nufpar_s *);
void CC_no_punch(struct nufpar_s *);
void CC_blobshadow_size(struct nufpar_s *);
void CC_blobshadow_alpha(struct nufpar_s *);
void CC_weight(struct nufpar_s *);
void CC_stun_die_chance(struct nufpar_s *);
void CC_hover_height(struct nufpar_s *);
void CC_hover_time(struct nufpar_s *);
void CC_hover_always(struct nufpar_s *);
void CC_maxheadturn(struct nufpar_s *);
void CC_maxheadtilt(struct nufpar_s *);
void CC_headrotrate(struct nufpar_s *);
void CC_coin_value(struct nufpar_s *);
void CC_set_timebaseupdate1(struct nufpar_s *);
void CC_set_timebaseupdate2(struct nufpar_s *);
void CC_set_timebaseupdate3(struct nufpar_s *);
void CC_set_timebaseupdate4(struct nufpar_s *);
void CC_rider_action(struct nufpar_s *);
void CC_dance_action(struct nufpar_s *);
void CC_idle_action(struct nufpar_s *);
void CC_tiptoe_action(struct nufpar_s *);
void CC_walk_action(struct nufpar_s *);
void CC_run_action(struct nufpar_s *);
void CC_turn_action(struct nufpar_s *);
void CC_special_action1(struct nufpar_s *);
void CC_special_action2(struct nufpar_s *);
void CC_pilot_skill_idle_action(struct nufpar_s *);
void CC_pilot_skill_walk_action(struct nufpar_s *);
void CC_pilot_skill_run_action(struct nufpar_s *);
void CC_pilot_skill_turn_action(struct nufpar_s *);
void CC_pilot_skill_up_action(struct nufpar_s *);
void CC_pilot_skill_down_action(struct nufpar_s *);
void CC_up_action(struct nufpar_s *);
void CC_down_action(struct nufpar_s *);
void CC_phobia(struct nufpar_s *);
void CC_phobia_area(struct nufpar_s *);
void CC_hogwarts_house(struct nufpar_s *);
void CC_awkward_shape(struct nufpar_s *);
void CC_wheel_base(struct nufpar_s *);
void CC_DeflectBolts(struct nufpar_s *);
void CC_HoseLocators(struct nufpar_s *);
void CC_NeedsPaddling(struct nufpar_s *);
void CC_CanMindControl(struct nufpar_s *);
void CC_grabber_control(struct nufpar_s *);
void CC_float_high(struct nufpar_s *);
void CC_use_turnmul(struct nufpar_s *);
void CC_dont_trigger_vehicle_proximity(struct nufpar_s *);
void CC_wall_shuffle_face_wall(struct nufpar_s *);
void CC_DieAir_PunchChance(struct nufpar_s *);
void CC_turbo(struct nufpar_s *);
void CC_boostlength(struct nufpar_s *);
void CC_boostwait(struct nufpar_s *);
void CC_detonator_type(struct nufpar_s *);
void CC_move_on_rails(struct nufpar_s *);
void CC_swimmer(struct nufpar_s *);
void CC_diver(struct nufpar_s *);
void CC_deactivate_backtonormal(struct nufpar_s *);
void CC_ai_terrain_awkwardshape(struct nufpar_s *);
void CC_can_scare(struct nufpar_s *);
void CC_cannot_freeze(struct nufpar_s *);
void CC_sfx_glide_is_brolly(struct nufpar_s *);
void CC_backpack_layer(struct nufpar_s *);
void CC_torpedo_capacity(struct nufpar_s *);
void CC_mixing_ability(struct nufpar_s *);
void CC_disable_transformations(struct nufpar_s *);
void CC_bus_stop_character(struct nufpar_s *);
void CC_spelllist(struct nufpar_s *);
void CC_standard_brawler(struct nufpar_s *);
void CC_advanced_brawler(struct nufpar_s *);
void CC_super_brawler(struct nufpar_s *);
void CC_sniper_brawler(struct nufpar_s *);
void CC_drop_item_when_hit(struct nufpar_s *);
void CC_drop_item_when_stunned(struct nufpar_s *);
void CC_drop_all_items_when_killed(struct nufpar_s *);
void CC_cant_block_if_lost_item(struct nufpar_s *);
void CC_allow_coupled_ai_control(struct nufpar_s *);
void CC_coupled_ai_control_cone(struct nufpar_s *);
void CC_wandspark(struct nufpar_s *);
void CC_clear_builder_abilities(struct nufpar_s *);
void CC_builder_ability(struct nufpar_s *);
void CC_fear(struct nufpar_s *);
void CC_teacher(struct nufpar_s *);
void CC_student(struct nufpar_s *);
void CC_muggle(struct nufpar_s *);
void CC_has_cloak(struct nufpar_s *);
void CC_force_type(struct nufpar_s *);
void CC_joined_always_allow_whip_target(struct nufpar_s *);
void CC_DynoVehicleSetup(struct nufpar_s *);
void FUN_008a8ed0(struct nufpar_s *);
void FUN_008a8f00(nufpar_s *parser);
void FUN_008a8f50(nufpar_s *parser);
void FUN_008a8fa0(nufpar_s *parser);
void FUN_008a8ff0(nufpar_s *parser);
void FUN_008a9040(nufpar_s *parser);
void FUN_008a9090(nufpar_s *parser);
void FUN_008a90c0(nufpar_s *parser);
void FUN_008a90f0(nufpar_s *parser);
void FUN_008a9120(nufpar_s *parser);
void FUN_008a9150(nufpar_s *parser);
void FUN_008a9180(nufpar_s *parser);
void FUN_008a91b0(nufpar_s *parser);
void FUN_008a91e0(nufpar_s *parser);
void FUN_008a9210(nufpar_s *parser);
void FUN_008a9240(nufpar_s *parser);
void FUN_008a9270(struct nufpar_s *);
void FUN_008a92e0(nufpar_s *parser);
void FUN_008a9310(nufpar_s *parser);
void FUN_008a9340(nufpar_s *parser);
void FUN_008a9370(struct nufpar_s *);
void FUN_008a93a0(struct nufpar_s *);
void FUN_008a93d0(nufpar_s *parser);
void FUN_008a9420(nufpar_s *parser);
void FUN_008a9450(nufpar_s *parser);
void FUN_008a9480(nufpar_s *parser);
void FUN_008a94b0(nufpar_s *parser);
void FUN_00900220(nufpar_s *parser);
void FUN_00900280(nufpar_s *parser);
void FUN_009002b0(nufpar_s *parser);
void FUN_009002e0(nufpar_s *parser);
void FUN_00900250(nufpar_s *parser);
void FUN_00900310(nufpar_s *parser);
void FUN_0090b570(nufpar_s *parser);
void FUN_0090b3a0(nufpar_s *parser);
void FUN_0090bb10(nufpar_s *parser);
void FUN_0090bba0(nufpar_s *parser);
void FUN_0090bc30(nufpar_s *parser);
void FUN_0090bcc0(nufpar_s *parser);
void FUN_0090bd50(nufpar_s *parser);
void FUN_00909c50(nufpar_s *parser);
void FUN_00909c80(nufpar_s *parser);
void FUN_00909ca0(nufpar_s *parser);
void FUN_0090b600(nufpar_s *parser);
void FUN_0090b690(nufpar_s *parser);
void FUN_0090b710(nufpar_s *parser);
void FUN_0090b770(nufpar_s *parser);
void FUN_0090b7d0(nufpar_s *parser);
void FUN_0090b870(nufpar_s *parser);
void FUN_0090b8b0(nufpar_s *parser);
void FUN_0090b9f0(nufpar_s *parser);
void FUN_0090ba80(nufpar_s *parser);
void FUN_0090b430(nufpar_s *parser);
void FUN_0090b4c0(nufpar_s *parser);
void Backdrop_piece2(struct nufpar_s *);
void Backdrop_velx(struct nufpar_s *);
void Backdrop_vely(struct nufpar_s *);
void Backdrop_velz(struct nufpar_s *);
void Backdrop_posx(struct nufpar_s *);
void Backdrop_posy(struct nufpar_s *);
void Backdrop_posz(struct nufpar_s *);
void Backdrop_useBB(struct nufpar_s *);
void Backdrop_sizex(struct nufpar_s *);
void Backdrop_sizey(struct nufpar_s *);
void Backdrop_sizez(struct nufpar_s *);
void Backdrop_deletedist(struct nufpar_s *);
void GizFlowConfigCollapse(struct nufpar_s *);
void xParent(struct nufpar_s *);
void xChild(struct nufpar_s *);
void xGizmo(struct nufpar_s *);
void xCondition(struct nufpar_s *);
void xAction(struct nufpar_s *);
void xName(struct nufpar_s *);
void xNumGizmos(struct nufpar_s *);
void xAIAssistID(struct nufpar_s *);
void xConditionType(struct nufpar_s *);
void xGizmoName(struct nufpar_s *);
void xStartInvis(struct nufpar_s *);
void xEndInvis(struct nufpar_s *);
void xEndDeact(struct nufpar_s *);
void xReverse(struct nufpar_s *);
void xReverseInvis(struct nufpar_s *);
void xNotStoryMode(struct nufpar_s *);
void xNotFreeplay(struct nufpar_s *);
void xOutputOnly(struct nufpar_s *);
void xGizTimer(struct nufpar_s *);
void xGizRandomTime(struct nufpar_s *);
void xRand_NumOutputs(struct nufpar_s *);
void xRand_OutputChance(struct nufpar_s *);
void xState(struct nufpar_s *);
void xParam(struct nufpar_s *);
void xConst(struct nufpar_s *);
void xConditionMacro(struct nufpar_s *);
void xActionMacro(struct nufpar_s *);
void xRefScript(struct nufpar_s *);
void xDeriveFromScript(struct nufpar_s *);
void xInclude(struct nufpar_s *);
float Condition_AlwaysTrue(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AlwaysTrueInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_LocatorRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_LocatorRangeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_LocatorRangeXZ(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_LocatorRangeY(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_Timer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_Random(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_GotLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_GotLocatorSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_CurrentLocatorIs(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CurrentLocatorIsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_InTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_InTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_PlayerRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_Player2Range(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float AIUnk_DistToObjPos(struct Unk6a3880Sys *, void *, struct Unk6a3880Obj *);
float AIUnk_DistXZToObjPos(struct Unk6a3880Sys *, void *, struct Unk6a3880Obj *);
void FUN_00976a20(void);
float AIUnk_IsIndexCurrent(struct AIUnk6a3a20Sys *, void *, struct AIUnk6a3a20Obj *, void *, int);
void *Condition_InLevelNodeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float AIUnk_IsIndexCurrentPlayer(struct AIUnk6a3ad0Sys *, void *, void *, void *, int);
void *Condition_PlayerInLevelNodeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float AIUnk_IsIndexCurrentEither(struct AIUnk6a3ad0Sys *, void *, void *, void *, int);
float Condition_NodeRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_LevelNodeRangeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_GotTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_Player1InTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_PlayerInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_Player2InTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_EitherPlayerInTriggerArea(struct AiMaskCtx *, struct AiSlotSrc *, int, int, struct AiSlot *);
float Condition_BaddyInTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BaddyInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_GoodyInTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_GoodyInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_OpponentInTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OpponentInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_GotOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float FUN_00976c80(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OpponentOnSamePath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OpponentRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_NearestOpponentRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_YawToOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OpponentBelow(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OriginRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OriginRangeXZ(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OpponentToOrigin(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_PlayerToOrigin(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OpponentToLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OpponentToLocatorInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_OpponentToLocatorXZ(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OpponentToLocatorY(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float AIUnk_DistToTarget(struct AIUnk6a4260Sys *, struct AIUnk6a4260Packet *, int, void *, struct AIUnk6a4260Obj *);
void *Condition_PlayerToLocatorInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float AIUnk_DistToTargets(struct Unk6a42c0Sys *, struct Unk6a42c0Packet *, int, void *, struct Unk6a42c0Target *);
float Condition_OnPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_PlayerOnPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_OpponentOnPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_TimeOffPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_PathBlocked(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_InterruptID(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_IAm(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IAmInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
float Condition_StuckTime(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
float Condition_Param(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void FUN_00977110(void);
void FUN_009cfae0(void);
int Action_Idle(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetState(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_ResetTimer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_RetreatFromNearestOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_RetreatFromOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_MoveAwayFromPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_MoveAwayFromPlayer2(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetCircleDirection(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_Circle(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_CircleOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_CirclePlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_FollowPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_MoveAwayFromOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_FollowOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_FacePlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_FaceOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_FaceLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_IgnoreWallSplines(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_CheckWallSplines(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_NoTerrain(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_FlatTerrain(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_ShadowTerrain(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_DontUseShadowTerrain(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_DontPush(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_CanSeeBehind(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_RequiresLOS(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetFullPathSearch(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
void FUN_009fff30(void);
void FUN_00a000b0(void);
void FUN_009ffff0(void);
void FUN_00a00170(void);
int Action_SetMoveRadius(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_GoToNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_GoToNodeRandom(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_GoToOrigin(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_GoToLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetRespawnLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_FollowPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_MoveAwayFromNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_BlockPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_PathConnectionObstacle(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_PathConnectionMaxLength(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_NoLosCheck(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_ResetToOrigin(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetInterrupt(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_ClearInterrupt(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetIgnoreAntinodes(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_NoShadows(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetParam(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_SetReturnToState(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_ReturnToState(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_NotifyStateChange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_If(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_Else(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_ElseIf(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_AndIf(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_OrIf(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
int Action_EndIf(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, int, int, float);
void FUN_009781c0(void);
void FUN_009781e0(void);
void fnIfPlatform(struct nufpar_s *);
void FUN_00a3ff10(nufpar_s *parser);
void FUN_00987e10(nufpar_s *parser);
void FUN_00987e50(nufpar_s *parser);
void FUN_00a403f0(nufpar_s *parser);
void fnAudioGroup(struct nufpar_s *);
void FUN_00987e60(nufpar_s *parser);
void FUN_009d6ff0(nufpar_s *parser);
void FUN_009d7020(nufpar_s *parser);
void FUN_009d7050(nufpar_s *parser);
void FUN_009d7080(nufpar_s *parser);
void SockParCircuit(struct nufpar_s *, void *);
void Unk_009b8ad0(struct nufpar_s *, void *);
void SockParMidRangeInner(struct nufpar_s *, void *);
void SockParMidRangeOuter(struct nufpar_s *, void *);
void Unk_009b8b50(struct nufpar_s *, void *);
void SockParMidforce(struct nufpar_s *);
void SockParMidForceDown(struct nufpar_s *, void *);
void Unk_009b8c10(struct nufpar_s *, void *);
void SockParCamScaleLateral(struct nufpar_s *, void *);
void SockParCamLookRatio(struct nufpar_s *, void *);
void SockParCamLockRatioY(struct nufpar_s *, void *);
void SockParCamPosSeek(struct nufpar_s *, void *);
void SockParCamAngSeek(struct nufpar_s *, void *);
void SockParCamSegAhead(struct nufpar_s *, void *);
void SockParCamLateralRatio(struct nufpar_s *, void *);
void Unk_009b8e10(struct nufpar_s *, void *);
void SockParCamOffset(struct nufpar_s *, void *);
void Unk_009b8e70(struct nufpar_s *, void *);
void Unk_009b8e90(struct nufpar_s *, void *);
void Unk_009b8eb0(struct nufpar_s *, void *);
void Unk_009b8ed0(struct nufpar_s *, void *);
void Unk_009b8ef0(struct nufpar_s *, void *);
void SockParOffsetBlendRatio(struct nufpar_s *, void *);
void Unk_009b8f50(struct nufpar_s *, void *);
void Unk_009b8f70(struct nufpar_s *, void *);
void Unk_009b8f90(struct nufpar_s *, void *);
void SockParCamDistToTargetXZ(struct nufpar_s *, void *);
void SockParCamPullBackYRef(struct nufpar_s *, void *);
void FUN_009b8ff0(nufpar_s *parser);
void SockParCamDistToTarget(struct nufpar_s *, void *);
void Unk_009b9020(struct nufpar_s *, void *);
void FUN_009b91e0(struct nufpar_s *, void *);
void SockParYLimits(struct nufpar_s *, void *);
void SockParTurnOff(struct nufpar_s *, void *);
int SockParseName(struct nufpar_s *, void *);
void SockParMoveAngle(struct nufpar_s *, void *);
void SockParCamBehind(struct nufpar_s *, void *);
void Unk_009b90f0(struct nufpar_s *, void *);
void Unk_009b9110(struct nufpar_s *, void *);
void Unk_009b9130(struct nufpar_s *, void *);
void SockParPullbackRatioXZ(struct nufpar_s *, void *);
void SockParCamHeightAboveTerrain(struct nufpar_s *, void *);
void Unk_009b91a0(struct nufpar_s *, void *);
void SockParMisc1(struct nufpar_s *, void *);
void SockParMisc2(struct nufpar_s *, void *);
void SockParObj(struct nufpar_s *, void *);
void SockParBlend(struct nufpar_s *, void *);
void Unk_009b9440(struct nufpar_s *, void *);
extern "C" void SockCamATSTDIST(nufpar_s *parser);
void Unk_009b9480(struct nufpar_s *, void *);
void Unk_009b94a0(struct nufpar_s *, void *);
void Unk_009b94c0(struct nufpar_s *, void *);
void Unk_009b94e0(struct nufpar_s *, void *);
void SockCamATSTTILT(struct nufpar_s *, void *);
void SockCamATSTTILTRATE(struct nufpar_s *, void *);
void Unk_009b9540(struct nufpar_s *, void *);
void Unk_009b9560(struct nufpar_s *, void *);
void Unk_009b9460(struct nufpar_s *, void *);
int SockParCamCutPlayerReset(struct nufpar_s *, void *);
void Unk_009b95f0(struct nufpar_s *, void *);
void FUN_009f2cf0(nufpar_s *parser);
void FUN_009c1b60(nufpar_s *parser);
void FUN_009c1c90(nufpar_s *parser);
void FUN_009c1dd0(nufpar_s *parser);
void FUN_009f2d20(nufpar_s *parser);
void FUN_009c1990(nufpar_s *parser);
void FUN_009c19b0(nufpar_s *parser);
void FUN_009c19d0(nufpar_s *parser);
void FUN_009c1a20(nufpar_s *parser);
void FUN_009c1a60(nufpar_s *parser);
void FUN_009c1ee0(nufpar_s *parser);
void FUN_009f2e20(nufpar_s *parser);
void FUN_009c2060(nufpar_s *parser);
void FUN_009c1b40(nufpar_s *parser);
void FUN_009f3170(nufpar_s *parser);
void FUN_00a51aa0(nufpar_s *parser);
void FUN_009c21e0(nufpar_s *parser);
void FUN_009c2200(nufpar_s *parser);
void FUN_009c2230(nufpar_s *parser);
void FUN_009c2260(nufpar_s *parser);
void FUN_009c2290(nufpar_s *parser);
void FUN_009c22c0(nufpar_s *parser);
void FUN_009c22f0(nufpar_s *parser);
void FUN_009c2320(nufpar_s *parser);
void FUN_009c2350(nufpar_s *parser);
void FUN_009c2380(nufpar_s *parser);
void FUN_009c23b0(nufpar_s *parser);
void FUN_00a51b50(nufpar_s *parser);
void FUN_009c23e0(nufpar_s *parser);
void FUN_009c2410(nufpar_s *parser);
void FUN_009c2440(nufpar_s *parser);
void FUN_009c2470(nufpar_s *parser);
void FUN_00a51b80(nufpar_s *parser);
void FUN_009f3190(struct NuParse *);
void FUN_009c2480(nufpar_s *parser);
void FUN_009c2570(nufpar_s *parser);

struct Entry00ec4ba8 { // size 0x18
    char *name;        // 0x0
    void *fn04;        // 0x4
    char *text08;      // 0x8
    void *fn0c;        // 0xc
    char *text10;      // 0x10
    void *fn14;        // 0x14
};

Entry00ec4ba8 g_unk00ec4ba8[5] = {
    {"<MATERIALS>", (void *)FUN_00739d70, NULL, NULL, "</MATERIALS>", (void *)FUN_00739d90},
    {"<MATERIAL>", (void *)FUN_00739da0, "<MATERIALPAIR>", (void *)FUN_00739e90, NULL, NULL},
    {"</MATERIAL>", (void *)FUN_00739dc0, "NAME", (void *)SockParName, "DENSITY", (void *)FUN_00739e10},
    {"FRICTION", (void *)FUN_00739e50, NULL, NULL, "</MATERIALPAIR>", (void *)FUN_00739eb0},
    {"NAMES", (void *)FUN_00739ec0, "FRICTION", (void *)FUN_00739f90, NULL, NULL},
};

struct Entry00ec533c { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00ec533c g_unk00ec533c[186] = {
    {"PRESS", 8},
    {"ACCEPT", 9},
    {"CANCEL", 10},
    {"YES", 11},
    {"NO", 12},
    {"OK", 13},
    {"SKIP", 14},
    {"PLAYER1", 15},
    {"PLAYER2", 16},
    {"STRANGER", 17},
    {"LOADING", 18},
    {"GAME", 19},
    {"CURRENT_GAME", 20},
    {"DROPOUT_GAME", 21},
    {"EMPTY", 22},
    {"NO_SPACE", 23},
    {"POWERUP", 24},
    {"TEXTCRAWL_DEFAULT", 25},
    {"SELECT", 26},
    {"SELECTING", 27},
    {"SELECTED", 28},
    {"CONFIRMED", 29},
    {"BACK", 30},
    {"BACK_CIRCLE", 31},
    {"DEMO", 32},
    {"RESUME", 33},
    {"OPTIONS", 34},
    {"EXTRA", 35},
    {"EXTRAS", 36},
    {"DROPOUT", 37},
    {"QUIT", 38},
    {"QUIT_HUB", 39},
    {"QUIT_TO_HUB", 40},
    {"QUIT_HUB_CONFIRM", 41},
    {"QUIT_GAME", 42},
    {"RESTART", 43},
    {"RESTART_LEVEL", 44},
    {"RESTART_DEMO", 45},
    {"RESTART_DEMO_QM", 46},
    {"SAVE", 47},
    {"SAVE_AND_EXIT", 48},
    {"SAVE_GAME", 49},
    {"EXIT_NO_SAVE", 50},
    {"STOREPROGRESS_EXIT", 51},
    {"PROGRESS_LOSS", 52},
    {"LEVEL_PROGRESS_LOST", 53},
    {"QUIT_STORY", 54},
    {"QUIT_ADVENTURE", 55},
    {"EXIT_ADVENTURE", 56},
    {"CONTINUE_STORY", 57},
    {"REPLAY_STORY", 58},
    {"FINISH_STORY", 59},
    {"EXIT", 60},
    {"EXIT_LEVEL", 61},
    {"FINAL_CHAPTER_LOCKED", 62},
    {"STORY_CLIPS", 63},
    {"SUPERSTORY", 64},
    {"SUPERSTORY_COMPLETE", 65},
    {"SUPERSTORY_UNLOCKED", 68},
    {"STORY", 66},
    {"ALL_PROGRESS_LOST", 67},
    {"STORY_PROGRESS_LOST", 69},
    {"FREEPLAY", 70},
    {"FREEPLAY_UNLOCKED", 71},
    {"LEVEL_COMPLETE", 72},
    {"HUB", 73},
    {"EXIT_HUB", 74},
    {"EXIT_TO_HUB", 75},
    {"MINIKIT", 76},
    {"MISSION_COMPLETE", 77},
    {"NEXT_CHAPTER_LOCKED", 78},
    {"BESTTIME", 79},
    {"BESTTIME_NEW", 80},
    {"BESTTIME_NO_NEW", 81},
    {"SUPERSTORY_COMPLETE", 82},
    {"SUPERHERO", 83},
    {"SUPERVILLAIN", 84},
    {"CHALLENGE", 85},
    {"CHALLENGE_COMPLETE", 86},
    {"STUD_TOTAL", 87},
    {"WINNER", 88},
    {"HIGHSCORE", 89},
    {"HIGHSCORE_NEW", 90},
    {"HIGHSCORE_NO_NEW", 91},
    {"MISSIONS", 92},
    {"CANCEL", 93},
    {"SELECT", 94},
    {"SELECTED", 95},
    {"SELECTING", 96},
    {"EXIT", 97},
    {"OUT_OF_TIME", 98},
    {"POWERBRICK", 99},
    {"LOCKED", 100},
    {"UNLOCKED", 101},
    {"ON", 102},
    {"OFF", 103},
    {"AVAILABLE_TO_BUY", 104},
    {"CHEAT_SELFDESTRUCT", 105},
    {"ARCADE_MODE_DUEL", 106},
    {"ARCADE_MODE_BATTLE", 107},
    {"ARCADE_MODE_COLLECT", 108},
    {"ARCADE_NAME", 109},
    {"ARCADE_NAME_SHORT", 110},
    {"ARCADE_NEED2PLAYERS", 111},
    {"ARCADE_LEVELLOCKED", 112},
    {"ARCADE_NOTENOUGHCHARACTERS", 113},
    {"ARCADE_RESETSCORES", 114},
    {"ARCADE_OPPONENTWIN", 115},
    {"ARCADE_NOWIN", 116},
    {"OUT_OF_TIME", 117},
    {"ASSIGN_CONTROLLER", 118},
    {"TEST", 119},
    {"CUSTOMISER_SWITCH", 120},
    {"CUSTOMISER_CLEAR", 121},
    {"CUSTOMISER_CHANGECASE", 122},
    {"CUSTOMISER_NAME", 123},
    {"CUSTOMISER_CODE", 124},
    {"CREDITS_CONGRATULATIONS", 125},
    {"CREDITS_YOUHAVECOMPLETED", 126},
    {"AUDIO", 127},
    {"AUDIO_VOLUME", 128},
    {"MUSIC", 129},
    {"MUSIC_VOLUME", 130},
    {"SOUND", 131},
    {"SOUND_VOLUME", 132},
    {"SOUND_STEREO", 133},
    {"SOUND_SURROUND", 134},
    {"SOUND_MONO", 135},
    {"WIDESCREEN", 136},
    {"SCREEN_ADJUST", 137},
    {"SCREEN_LR", 138},
    {"SCREEN_UD", 139},
    {"SCREEN_VSYNC", 191},
    {"SCREEN_MOTIONBLUR", 140},
    {"SCREEN_BRIGHTNESS", 141},
    {"VIBRATION", 142},
    {"STORAGE_DEVICE", 143},
    {"CONTROLLER_OPTIONS", 144},
    {"NETWORK_SYNCING", 145},
    {"PC_EXIT_TO_WINDOWS", 146},
    {"PC_CONTROL_SETUP", 147},
    {"PC_CONTROL_CONFIG", 148},
    {"PC_DEVICE_CHANGE", 149},
    {"PC_DEVICE_NOT_SELECTED", 150},
    {"PC_BUTTON_PRESS_DEVICE", 151},
    {"PC_LOOK_RIGHT", 152},
    {"PC_LOOK_LEFT", 153},
    {"PC_LOOK_UP", 154},
    {"PC_LOOK_DOWN", 155},
    {"PC_ADJUST_SENSITIVE_SETTINGS", 156},
    {"PC_PRESS_X_EDIT_MENU", 157},
    {"PC_SELECT_MENU", 158},
    {"PC_PRESS_ESC_CANCEL", 159},
    {"PC_ADJUST_DEADZONE", 160},
    {"PC_ADJUST_JOYDEADZONE_WITH_JOY", 161},
    {"PC_ADJUST_SENSITIVE_MOUSE_SETTINGS", 162},
    {"PC_ADJUST_MOUSESENSITIVE_WITH_JOY", 163},
    {"PC_ADJUST_SENSITIVE_JOYMOUSE_WITH_JOY", 164},
    {"PC_ADJUST_CURSER_WITH_JOY", 165},
    {"PC_ADJUST_DEADZONE_JOY", 166},
    {"PC_ADJUST_SENSITIVE_MOUSE", 167},
    {"PC_MOVE_LEFT", 168},
    {"PC_MOVE_RIGHT", 169},
    {"PC_MOVE_UP", 170},
    {"PC_MOVE_DOWN", 171},
    {"PC_TAG", 172},
    {"PC_SPECIAL", 173},
    {"PC_JUMP", 174},
    {"PC_ACTION", 175},
    {"PC_TOGGLE_CHAR_UP", 176},
    {"PC_TOGGLE_CHAR_DOWN", 177},
    {"PC_START_PAUSE", 178},
    {"PC_LEFT", 179},
    {"PC_RIGHT", 180},
    {"PC_DOWN", 181},
    {"PC_UP", 182},
    {"PC_RESET_TO_DEFAULTS", 183},
    {"PC_RUN", 184},
    {"PC_WALK", 185},
    {"PC_CONTROL_MOUSE", 186},
    {"PC_DISABLED", 187},
    {"PC_BUTTON_WAIT", 188},
    {"PC_MOUSE_ENABLE", 189},
    {"PC_SETTINGS_VIDEO", 190},
    {"PC_SETTINGS_EFFECTS", 192},
    {"TEXT_ENTRY_CHARACTERS", 0},
};

struct Entry00ec5998 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00ec5998 g_unk00ec5998[311] = {
    {"jump_normal", 0},
    {"jump_astromech", 1},
    {"jump_jedi_normal", 2},
    {"jump_jedi_double", 3},
    {"jump_jedi_lunge", 4},
    {"jump_jedi_slam", 5},
    {"jump_jedi_flip", 6},
    {"jump_magic_normal", 2},
    {"jump_magic_double", 3},
    {"jump_magic_lunge", 4},
    {"jump_magic_slam", 5},
    {"jump_magic_flip", 6},
    {"land_normal", 7},
    {"land_normal_metal", 8},
    {"land_metal", 9},
    {"land_droid_metal", 10},
    {"land_lunge", 11},
    {"land_slam", 12},
    {"land_bigjump", 13},
    {"land_combatroll", 14},
    {"footstep_normal", 15},
    {"footstep_normal_metal", 16},
    {"footstep_droid", 17},
    {"footstep_droid_metal", 18},
    {"footstep_water", 19},
    {"footstep_beast_small", 20},
    {"footstep_beast_medium", 21},
    {"footstep_beast_big", 22},
    {"footstep_beast_huge", 23},
    {"footstep_magnetic_normal", 24},
    {"footstep_magnetic_surface", 25},
    {"footstep_mud", 26},
    {"footstep_climb", 27},
    {"footstep_swim", 28},
    {"footstep_tightrope_walk", 29},
    {"footstep_tightrope_hang", 30},
    {"grunt_beast", 31},
    {"grunt_girl", 32},
    {"grunt_boy", 33},
    {"greet_girl", 34},
    {"greet_boy", 35},
    {"hurt_beast", 36},
    {"hurt_girl", 37},
    {"hurt_boy", 38},
    {"die_vehicle", 39},
    {"die_vehicle", 40},
    {"die_vehicle", 41},
    {"die_vehicle_flying", 40},
    {"die_vehicle_floating", 41},
    {"die_minikit", 42},
    {"die_droid", 43},
    {"die_beast", 44},
    {"die_girl", 45},
    {"die_boy", 46},
    {"tick", 47},
    {"tock", 48},
    {"dropin", 49},
    {"dropout", 50},
    {"tag", 51},
    {"tag_fail", 52},
    {"swap", 53},
    {"toggle_left", 54},
    {"toggle_right", 55},
    {"minikit_appear", 56},
    {"minikit_nearby", 57},
    {"minikit_pickup", 58},
    {"minikit_hitpanel", 59},
    {"heart", 60},
    {"bolt_hit", 61},
    {"bolt_ricochet", 62},
    {"bolt_deflect", 63},
    {"award_100percent", 65},
    {"award_jingle", 64},
    {"screenwipe", 66},
    {"magnet", 67},
    {"pause", 75},
    {"unpause", 76},
    {"menu_move", 68},
    {"menu_select", 69},
    {"menu_back", 70},
    {"menu_noentry", 71},
    {"cutscene_skip", 200},
    {"blowup_destroy", 72},
    {"blowup_damage", 73},
    {"doublescore", 74},
    {"spinner_move", 77},
    {"spinner_stuck", 78},
    {"buildit_clunk", 79},
    {"buildit_piece", 80},
    {"buildit_hop", 81},
    {"lego_click", 82},
    {"lego_clatter", 83},
    {"LegShakeL", 84},
    {"fallapart", 119},
    {"throw", 154},
    {"pickup", 155},
    {"block", 85},
    {"sword_putaway", 86},
    {"sword_getout", 87},
    {"sword_swing", 88},
    {"sword_hit", 89},
    {"sword_spark", 90},
    {"sword_combo1", 91},
    {"sword_combo2", 92},
    {"gun_putaway", 93},
    {"gun_getout", 94},
    {"shoot", 110},
    {"shoot_targeting_loop", 111},
    {"gunshot", 127},
    {"ricochet", 128},
    {"grapple_attach", 95},
    {"grapple_up", 96},
    {"grapple_down", 97},
    {"grapple_swing", 98},
    {"grapple_detach", 99},
    {"mud_sink", 221},
    {"pushblock_start", 108},
    {"pushblock_moving", 109},
    {"supercounter", 126},
    {"suit_change", 129},
    {"explode", 139},
    {"punch_swipe", 112},
    {"punch_hit", 113},
    {"splash", 100},
    {"splash", 101},
    {"splash", 102},
    {"splash", 103},
    {"splash_in", 100},
    {"splash_in", 102},
    {"splash_out", 101},
    {"splash_out", 103},
    {"splash_deep_in", 100},
    {"splash_deep_out", 101},
    {"splash_shallow_in", 102},
    {"splash_shallow_out", 103},
    {"splash_mud", 104},
    {"splash_mud", 105},
    {"splash_mud", 106},
    {"splash_mud", 107},
    {"splash_mud_in", 104},
    {"splash_mud_in", 106},
    {"splash_mud_out", 105},
    {"splash_mud_out", 107},
    {"splash_mud_deep_in", 104},
    {"splash_mud_deep_out", 105},
    {"splash_mud_shallow_in", 106},
    {"splash_mud_shallow_out", 107},
    {"whip_swish", 115},
    {"whip_hit", 116},
    {"whip_miss", 117},
    {"whip_snake", 118},
    {"powerup_pickup_loop", 120},
    {"powerup_pickup_bounce", 121},
    {"powerup_on", 122},
    {"powerup_loop", 123},
    {"powerup_off", 124},
    {"powerup_timeout_loop", 125},
    {"boomerang_target", 130},
    {"boomerang_target", 131},
    {"boomerang_target_p1", 130},
    {"boomerang_target_p2", 131},
    {"boomerang_throw", 132},
    {"boomerang_catch", 133},
    {"boomerang_spin", 134},
    {"zipup_attach", 135},
    {"zipup_wind", 136},
    {"zipup_swing", 137},
    {"zipup_detach", 138},
    {"zipdown", 153},
    {"detonator_drop", 140},
    {"detonator_beep", 141},
    {"detonator_explode", 142},
    {"penguin_bomb", 143},
    {"penguin_bomb_detonate", 144},
    {"grabber_idle", 145},
    {"grabber_move", 146},
    {"grabber_down", 147},
    {"grabber_grab", 148},
    {"grabber_drop", 149},
    {"grabber_up", 150},
    {"grabber_magnet_attach", 151},
    {"grabber_magnet_drop", 152},
    {"trampoline_low", 158},
    {"trampoline_high", 159},
    {"lever_up", 156},
    {"lever_down", 157},
    {"supercarry_impact", 160},
    {"slide", 161},
    {"teleport_hatchopen", 162},
    {"teleport_hatchclose", 163},
    {"dig_spadein", 164},
    {"dig_spadeout", 165},
    {"fix", 169},
    {"sonar", 166},
    {"sonar_smash", 220},
    {"lady_scream", 177},
    {"rideengine_idle", 167},
    {"rideengine_drive", 168},
    {"wheelie", 170},
    {"vehicle_manoeuvre", 197},
    {"vehicle_impact", 198},
    {"vehicle_dive", 199},
    {"skid", 207},
    {"skid_grass", 208},
    {"skid_dirt", 209},
    {"nitro_lp", 210},
    {"nitro_start", 211},
    {"nitro_end", 212},
    {"splash_big_in", 213},
    {"splash_big_out", 214},
    {"VehicleWater_LP", 215},
    {"armourdown", 216},
    {"Jumppower", 217},
    {"powerup", 218},
    {"powerup_fail", 219},
    {"torpedo_fire", 222},
    {"beepbeep", 114},
    {"puzzlesimon", 171},
    {"puzzleright", 172},
    {"puzzlewrong", 173},
    {"puzzlecomplete", 174},
    {"puzzlecursor", 175},
    {"blacksleep_enter", 178},
    {"blacksleep_leave", 179},
    {"knock_panel_single", 176},
    {"icecube_loop", 194},
    {"icecube_smash", 195},
    {"underwater", 188},
    {"techno_operate", 189},
    {"mindcontrol_start", 223},
    {"mindcontrol_loop", 196},
    {"levelselect_rollover", 201},
    {"levelselect_rolloff", 202},
    {"levelselect_radarbeep", 203},
    {"grabthrow", 206},
    {"glide", 180},
    {"glide_start_suit", 190},
    {"glide_end_suit", 191},
    {"glide_start_brolly", 192},
    {"glide_end_brolly", 193},
    {"mixer_target_start", 181},
    {"mixer_target_loop", 182},
    {"mixer_target_end", 183},
    {"mixer_target_collect", 184},
    {"mixer_deposit_plop", 185},
    {"mixer_deposit_loop", 186},
    {"mixer_mix_loop", 187},
    {"tvstatic_2s", 204},
    {"tvstatic_3s", 205},
    {"coin_counter", 234},
    {"coin_bounce1", 235},
    {"coin_bounce2", 236},
    {"electrocute", 224},
    {"electrocute_end", 225},
    {"zap", 226},
    {"magic", 227},
    {"magic_loop", 227},
    {"magic_push", 228},
    {"magic_choke", 229},
    {"magic_mindtrick", 230},
    {"magic_lightning", 231},
    {"magic_lightning_loop", 231},
    {"magic_lego_loop", 232},
    {"magic_leviosa_loop", 233},
    {"Wand_Magic1", 241},
    {"Wand_Magic2", 242},
    {"Wand_Magic3", 243},
    {"Wand_Magic4", 244},
    {"Wand_Magic5", 245},
    {"Wand_Magic6", 246},
    {"Wand_Magic7", 247},
    {"Wand_Magic8", 248},
    {"Wand_Wave1", 249},
    {"Wand_Wave2", 250},
    {"Wand_Wave3", 251},
    {"Wand_Wave4", 252},
    {"Spellit_Tornado_lp1", 253},
    {"Spellit_Tornado_lp2", 254},
    {"Spellit_Tornado_Start", 255},
    {"Spellit_Tornado_End", 256},
    {"Spellit_Whoosh", 257},
    {"lightbeam_emit", 258},
    {"lightbeam_deflect", 259},
    {"lightbeam_damage", 260},
    {"Lightup_activate", 261},
    {"lift_start", 262},
    {"lift_move", 263},
    {"lift_stop", 264},
    {"arcade_aikilled", 238},
    {"tightrope_activate", 239},
    {"hat_machine", 240},
    {"builder_addbaseplate", 265},
    {"builder_addlego", 266},
    {"builder_fail", 267},
    {"stackem_click", 268},
    {"race_clock_tick", 269},
    {"race_clock_fast", 270},
    {"race_start", 271},
    {"race_win", 272},
    {"race_fail", 273},
    {"race_checkpoint", 274},
    {"plug", 275},
    {"buy", 276},
    {"parachute_deploy", 277},
    {"parachute_eject", 278},
    {"parachute_eject_fail", 279},
    {"parachute_fall", 280},
    {"collect_appear", 281},
    {"collect_slide", 282},
    {"collect_click", 283},
    {"sfx_buy", 284},
};

struct Entry00ec6840 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ec6840 g_unk00ec6840[14] = {
    {"Idle animation", 0, 16, 0},
    {"Translate XZ", 0, 32, 0},
    {"No head turn", 0, 64, 0},
    {"Don't load", 0, 1024, 0},
    {"Can play backwards", 0, 128, 0},
    {"Stance start neutral", 0, 0x4000, 0},
    {"Stance start left", 0, 0x8000, 0},
    {"Stance start right", 0, 0x10000, 0},
    {"Stance end neutral", 0, 0x20000, 0},
    {"Stance end left", 0, 0x40000, 0},
    {"Stance end right", 0, 0x80000, 0},
    {"Gun off/Put items away", 0, 0x100000, 0},
    {"Gun on", 0, 0x200000, 0},
    {"Don't scale items.", 0, 0x400000, 0},
};

struct Entry00ec7240 { // size 0x18
    char *name;        // 0x0
    f32 unk04;         // 0x4
    f32 unk08;         // 0x8
    f32 unk0c;         // 0xc
    f32 unk10;         // 0x10
    f32 unk14;         // 0x14
};

Entry00ec7240 g_unk00ec7240[7] = {
    {"Brown", 12.5f, 12.5f, 0.0f, 0.0f, 0.5f},     {"Grey", 12.5f, 12.5f, 0.0f, 0.0f, 0.5f},
    {"Green", 12.5f, 12.5f, 0.0f, 0.0f, 0.5f},     {"Vine", 37.5f, 37.5f, 0.0f, 0.0f, 0.2f},
    {"Chain", 15.625f, 15.625f, 0.0f, 0.0f, 0.5f}, {"Whip", 12.5f, 4.1625f, 0.7f, 0.0f, 0.175f},
    {"Snake", 18.75f, 8.325f, 0.0f, 0.5f, 24.0f},
};

char *g_unk00ec765c[7] = {
    "Play Once", "Open/Close", "Looping", "Play Once Then Reset", "Open/Close(Instant Reverse)", "Push Both Ways", NULL,
};

char *g_unk00ec7678[15] = {
    "AutoStart",
    "Proximity",
    "ProximityGround",
    "No Trigger",
    "Techno Only",
    "In Box",
    "In Box and on ground",
    "Push Only",
    "Coin Counter",
    "Builder Tap",
    "Builder AICreature",
    "Builder Race Start",
    "Builder Race Gate",
    "Builder Goal",
    NULL,
};

char *g_unk00ec76b4[5] = {
    "NONE", "Water", "Mud", "Lava", NULL,
};

char *g_unk00ec76c8[6] = {
    "Player 1", "Player 2", "Player 1 & 2", "P1 Balloons", "P2 Balloons", NULL,
};

char *g_unk00ec7724[10] = {
    "Static", "Wander", "Patrol 90", "Patrol 180", "Patrol 270", "Random", "None", "Attack", "RunAway", "Panic",
};

struct Entry00ec7880 { // size 0x14
    char *name;        // 0x0
    char *text04;      // 0x4
    void *fn08;        // 0x8
    void *fn0c;        // 0xc
    u32 unk10;         // 0x10
};

Entry00ec7880 g_unk00ec7880[14] = {
    {"TrapSaw_ob", "TrapSawBlade", (void *)FUN_007e3ea0, NULL, 0},
    {"TrapSaw3_ob", "TrapSawBlade3", (void *)FUN_007e41f0, NULL, 0},
    {"TrapSaw2_ob", "TrapSawBlade2", (void *)FUN_007e4500, NULL, 0},
    {"MovingPlatform2_ob", "MovingPlatform2", (void *)FUN_007e5390, (void *)FUN_007e2110, 0},
    {"MovingPlatform1_ob", "MovingPlatform1", (void *)FUN_007e5bb0, (void *)FUN_007e2130, 0},
    {"Gate_ob", NULL, (void *)FUN_007e2e40, NULL, 1},
    {"CrusadeGate_ob", NULL, (void *)FUN_007e2e40, NULL, 1},
    {"SpearPlug_Comp", NULL, (void *)FUN_007e6950, NULL, 0},
    {"Trampa_Ob", NULL, (void *)FUN_007e6440, NULL, 0},
    {"Flap_Ob", "FlapLid", (void *)FUN_007e65e0, NULL, 0},
    {"WallOldArch_Ob", NULL, (void *)FUN_007e2e40, NULL, 1},
    {"Wall1_Ob", NULL, NULL, NULL, 1},
    {"Fire1A_Comp", NULL, NULL, NULL, 1},
    {"Fire1B_Comp", NULL, NULL, NULL, 1},
};

struct Entry00ec84f4 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ec84f4 g_unk00ec84f4[7] = {
    {"mipmapmode", (void *)LC_BL_mipmapmode},
    {"fix_strobing_anims", (void *)LC_BL_fix_strobing_anims},
    {"max_ter_groups", (void *)LC_BL_max_ter_groups},
    {"max_ter_platforms", (void *)LC_BL_max_ter_platforms},
    {"AIMessage", (void *)FUN_0080cd40},
    {"Message", (void *)FUN_0080cd40},
    {NULL, NULL},
};

struct Entry00ec8530 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ec8530 g_unk00ec8530[76] = {
    {"backr", (void *)LC_AL_backr},
    {"backg", (void *)LC_AL_backg},
    {"backb", (void *)LC_AL_backb},
    {"backr_top", (void *)LC_AL_backr_top},
    {"backg_top", (void *)LC_AL_backg_top},
    {"backb_top", (void *)LC_AL_backb_top},
    {"backr_bottom", (void *)LC_AL_backr_bottom},
    {"backg_bottom", (void *)LC_AL_backg_bottom},
    {"backb_bottom", (void *)LC_AL_backb_bottom},
    {"farclip_hack", (void *)LC_AL_farclip_hack},
    {"farclip", (void *)LC_AL_farclip},
    {"nearclip", (void *)LC_AL_nearclip},
    {"farclip_pc", (void *)LC_AL_farclip},
    {"nearclip_pc", (void *)LC_AL_nearclip},
    {"use_vfx", (void *)FUN_0080d080},
    {"hover_height", (void *)LC_AL_hover_height},
    {"blobshadow_alpha", (void *)LC_AL_blobshadow_alpha},
    {"blobshadow_fadenear", (void *)LC_AL_blobshadow_fadenear},
    {"blobshadow_fadefar", (void *)LC_AL_blobshadow_fadefar},
    {"reflect_range", (void *)LC_AL_reflect_range},
    {"reflect_y", (void *)LC_AL_reflect_y},
    {"metal", (void *)LC_AL_metal},
    {"in_space", (void *)LC_AL_in_space},
    {"override_nopickupgravity", (void *)LC_AL_override_nopickupgravity},
    {"sock_pullback_useoffset", (void *)FUN_0080d1f0},
    {"sock_pullback_clampdist", (void *)FUN_0080d230},
    {"sock_SplitUpperYRatioOverride", (void *)FUN_0080d260},
    {"sock_SplitLowerYRatioOverride", (void *)FUN_0080d290},
    {"sock_SplitVehicleExtraPullback", (void *)FUN_0080d2c0},
    {"hidden_icons", (void *)LC_AL_hidden_icons},
    {"underwater_hidden_icons", (void *)LC_AL_underwater_hidden_icons},
    {"pickups_to_panel", (void *)LC_AL_pickups_to_panel},
    {"forget_takeovers", (void *)LC_AL_forget_takeovers},
    {"narrow_socks", (void *)LC_AL_narrow_socks},
    {"camera_rain", (void *)LC_AL_camera_rain},
    {"terrain_rain", (void *)LC_AL_terrain_rain},
    {"double_score", (void *)LC_AL_double_score},
    {"flat_terrain", (void *)LC_AL_flat_terrain},
    {"side_view", (void *)FUN_0080d4b0},
    {"cam_tilt", (void *)LC_AL_cam_tilt},
    {"raycaststep", (void *)LC_AL_raycaststep},
    {"plat_scan_dist", (void *)LC_AL_plat_scan_dist},
    {"terlow", (void *)FUN_0080d530},
    {"CacheVehicleSetup", (void *)FUN_0080d570},
    {"UseNightLevelVehiclePFX", (void *)FUN_0080d5a0},
    {"waterripple_startcol_r", (void *)LC_AL_waterripple_startcol_r},
    {"waterripple_startcol_g", (void *)LC_AL_waterripple_startcol_g},
    {"waterripple_startcol_b", (void *)LC_AL_waterripple_startcol_b},
    {"waterripple_startcol_a", (void *)LC_AL_waterripple_startcol_a},
    {"waterripple_endcol_r", (void *)LC_AL_waterripple_endcol_r},
    {"waterripple_endcol_g", (void *)LC_AL_waterripple_endcol_g},
    {"waterripple_endcol_b", (void *)LC_AL_waterripple_endcol_b},
    {"waterripple_endcol_a", (void *)LC_AL_waterripple_endcol_a},
    {"waterripple_life", (void *)LC_AL_waterripple_life},
    {"cam_pullback_dist", (void *)LC_AL_cam_pullback_dist},
    {"cam_lateral_dist", (void *)LC_AL_cam_lateral_dist},
    {"cam_look_rot_mul", (void *)LC_AL_cam_look_rot_mul},
    {"cam_look_rot_mul_x", (void *)LC_AL_cam_look_rot_mul_x},
    {"cam_look_rot_mul_y", (void *)LC_AL_cam_look_rot_mul_y},
    {"campos_seek", (void *)LC_AL_campos_seek},
    {"camang_seek", (void *)LC_AL_camang_seek},
    {"shadowtype", (void *)LC_AL_shadowtype},
    {"shadow_type", (void *)LC_AL_shadowtype},
    {"music", (void *)LC_AL_music},
    {"music_other", (void *)LC_AL_music_other},
    {"sfx_ambient", (void *)LC_AL_sfx_ambient},
    {"conveyor", (void *)LC_AL_conveyor},
    {"char_clip_dist", (void *)LC_AL_char_clip_dist},
    {"special_draw_distance", (void *)FUN_0080d960},
    {"lightup_radius", (void *)FUN_0080d980},
    {"lightup_inner", (void *)FUN_0080d9a0},
    {"split_camdist_effectratio", (void *)FUN_0080d9c0},
    {"is_gate_race", (void *)FUN_0080d9e0},
    {"builder_doorexitname", (void *)FUN_0080da00},
    {"builder_setaimessage", (void *)FUN_0080da50},
    {NULL, NULL},
};

struct Entry00ec8c00 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00ec8c00 g_unk00ec8c00[4] = {
    {"[[triangle]]", 32},
    {"[[circle]]", 128},
    {"[[square]]", 64},
    {"[[cross]]", 3},
};

char *g_unk00ec8c40[41] = {
    "BUILDER_PIECES",       "BUILDER_ACTIONS",       "BUILDER_PICKUP",
    "BUILDER_PICKUPCOPY",   "BUILDER_COPYLAST",      "BUILDER_PUTDOWN",
    "BUILDER_SELECT",       "BUILDER_CANCEL",        "BUILDER_BACK",
    "BUILDER_DELETE",       "BUILDER_TARGET",        "BUILDER_ACTIONSTARGET",
    "BUILDER_NOTAVAILABLE", "BUILDER_LINKFROM",      "BUILDER_LINKTO",
    "BUILDER_UNLINK",       "BUILDER_RAISE",         "BUILDER_LOWER",
    "BUILDER_LEVEL",        "BUILDER_TESTLEVEL",     "BUILDER_UP",
    "BUILDER_DOWN",         "BUILDER_FINISH",        "BUILDER_ON",
    "BUILDER_OFF",          "BUILDER_LOCKED",        "BUILDER_BUY",
    "BUILDER_TEMPITEMHINT", "BUILDER_TEMPPIECEHINT", "BUILDER_LEGOPIECE",
    "BUILDER_TEST",         "BUILDER_BUILD",         "BUILDER_VALIDATED",
    "BUILDER_NOTVALIDATED", "BUILDER_MYLEVEL",       "BUILDER_PLAYLEVEL",
    "BUILDER_BUILDLEVEL",   "BUILDER_EXITBUILDER",   "BUILDER_QUITBUILDER",
    "BUILDER_QUITMESSAGE",  "BUILDER_HINT_CANBUY",
};

char *g_unk00ec8cf8[7] = {
    "LEGOsetsRaiders", "LEGOsetsTemple", "LEGOsetsCrusade", "LEGOsetsSkull1", "LEGOsetsSkull2", "LEGOsetsSkull3", "LEGOsetsBonus",
};

struct EpisodeAreas { // size 0x8
    char *name;       // 0x0
    char *text04;     // 0x4
};

EpisodeAreas g_unk00ec8d30[8] = {
    {"buildertutorial", NULL},   {"builderraiders", "raiders"}, {"buildertemple", "temple"}, {"buildercrusade", "crusade"},
    {"builderskull1", "skull1"}, {"builderskull2", "skull2"},   {"builderskull3", "skull3"}, {"builderbonus", NULL},
};

char *g_unk00ec8fd0[15] = {
    "RaidersInterior", "RaidersExterior", "TempleInterior", "TempleExterior", "CrusadeInterior",
    "CrusadeExterior", "Skull1Interior",  "Skull1Exterior", "Skull2Interior", "Skull2Exterior",
    "Skull3Interior",  "Skull3Exterior",  "BonusInterior",  "BonusExterior",  "1_0_HUB_2Cairo",
};

struct Entry00ec969c { // size 0x14
    char *name;        // 0x0
    char *text04;      // 0x4
    char *text08;      // 0x8
    char *text0c;      // 0xc
    u32 unk10;         // 0x10
};

Entry00ec969c g_unk00ec969c[20] = {
    {"icon_itemspade", "BUILDER_SPADE", "Spade", "BUILDER_HINT_SPADE", 0},
    {"icon_itemdynamite", "BUILDER_DYNAMITE", "Dynamite", "BUILDER_HINT_DYNAMITE", 0},
    {"icon_itemskull", "BUILDER_SKULL", "CrystalSkull", "BUILDER_HINT_SKULL", 0},
    {"icon_itemspanner", "BUILDER_SPANNER", "Spanner", "BUILDER_HINT_SPANNER", 0},
    {"icon_itemspear", "BUILDER_SPEAR", "SpearBlack", "BUILDER_HINT_SPEAR", 0},
    {"icon_itemstaff", "BUILDER_STAFF", "Staff", "BUILDER_HINT_STAFF", 0},
    {"icon_itemsword", "BUILDER_SWORD", "Sword", "BUILDER_HINT_SWORD", 0},
    {"icon_itemmachinegun", "BUILDER_MACHINEGUN", "MachineGun", "BUILDER_HINT_MACHINEGUN", 0},
    {"icon_itembook", "BUILDER_BOOK", "Book", "BUILDER_HINT_BOOK", 0},
    {"icon_itemgrenade", "BUILDER_GRENADE", "Grenade", "BUILDER_HINT_GRENADE", 0},
    {"icon_itemkey", "BUILDER_KEY", "Crank", "BUILDER_HINT_KEY", 0},
    {"icon_itempistol", "BUILDER_PISTOL", "PistolGrey", "BUILDER_HINT_PISTOL", 0},
    {"icon_itemperfume", "BUILDER_PERFUME", "PerfumeBottle", "BUILDER_HINT_PERFUME", 0},
    {"icon_itemblacksleep", "BUILDER_BLACKSLEEP", "BottleBlackSleep", "BUILDER_HINT_BLACKSLEEP", 0},
    {"icon_itemwhip", "BUILDER_WHIP", "Whip_Coiled", "BUILDER_HINT_WHIP", 0},
    {"icon_itembowarrow", "BUILDER_BOWARROW", "BowArrow", "BUILDER_HINT_BOWARROW", 0},
    {"icon_itembanana", "BUILDER_BANANA", "Banana", "BUILDER_HINT_BANANA", 0},
    {"icon_itemtorch", "BUILDER_TORCH", "Torch", "BUILDER_HINT_TORCH", 0},
    {"icon_itembazooka", "BUILDER_BAZOOKA", "Bazooka", "BUILDER_HINT_BAZOOKA", 0},
    {"icon_itembottle", "BUILDER_BOTTLE", "Bottle", "BUILDER_HINT_BOTTLE", 0},
};

char *g_unk00eca07c[5] = {
    "layernone", "layerfallkill", "layerwater", "layermud", "layerlava",
};

struct Entry00eca180 { // size 0x8
    char *name;        // 0x0
    i32 unk04;         // 0x4
};

Entry00eca180 g_unk00eca180[65] = {
    {"BUILDER_T1_S00", -1},       {"BUILDER_T1_S01", -1},       {"BUILDER_T1_S02", -1},       {"BUILDER_T1_S03", -1},
    {"BUILDER_T1_S04", -1},       {"BUILDER_T1_S05", -1},       {"BUILDER_T1_S06", -1},       {"BUILDER_T1_S07", -1},
    {"BUILDER_T1_S08", -1},       {"BUILDER_T1_S09", -1},       {"BUILDER_T1_S10", -1},       {"BUILDER_T1_S11", -1},
    {"BUILDER_T1_S12", -1},       {"BUILDER_T1_S13", -1},       {"BUILDER_T1_S14", -1},       {"BUILDER_T1_S15", -1},
    {"BUILDER_T1_S16", -1},       {"BUILDER_T1_S17", -1},       {"BUILDER_T1_S18", -1},       {"BUILDER_T1_S19", -1},
    {"BUILDER_T2_INTRO", -1},     {"BUILDER_T2_JUMP", -1},      {"BUILDER_T2_MENU", 136},     {"BUILDER_T2_BASIC", -1},
    {"BUILDER_T2_BASIC2", -1},    {"BUILDER_T2_BASIC3", -1},    {"BUILDER_T2_ACTIONS", -1},   {"BUILDER_T2_ACTIONS2", -1},
    {"BUILDER_T2_NUDGE", -1},     {"BUILDER_T2_ACTIONS3", -1},  {"BUILDER_T2_COPY", -1},      {"BUILDER_T2_COPY2", -1},
    {"BUILDER_T2_ACTIONS4", -1},  {"BUILDER_T2_ACTIONS5", -1},  {"BUILDER_T2_COPY3", -1},     {"BUILDER_T2_ACTIONS6", -1},
    {"BUILDER_T2_ACTIONS7", -1},  {"BUILDER_T2_ACTIONS8", -1},  {"BUILDER_T2_CARRY", -1},     {"BUILDER_T2_SHORTCUT", -1},
    {"BUILDER_T2_SHORTCUT2", -1}, {"BUILDER_T2_SHORTCUT3", -1}, {"BUILDER_T2_SHORTCUT4", -1}, {"BUILDER_T2_TARGET", -1},
    {"BUILDER_T2_ACTIONS9", -1},  {"BUILDER_T2_DELETE", -1},    {"BUILDER_T2_BASIC4", -1},    {"BUILDER_T2_BASIC5", -1},
    {"BUILDER_T2_BASIC6", -1},    {"BUILDER_T2_BASIC7", -1},    {"BUILDER_T2_ACTIONS10", -1}, {"BUILDER_T2_ACTIONS11", -1},
    {"BUILDER_T2_ACTIONS12", -1}, {"BUILDER_T2_BASIC8", -1},    {"BUILDER_T2_BASIC9", -1},    {"BUILDER_T2_BASIC10", -1},
    {"BUILDER_T2_BASIC11", -1},   {"BUILDER_T2_BASIC12", -1},   {"BUILDER_T2_ACTIONS13", -1}, {"BUILDER_T2_ACTIONS14", -1},
    {"BUILDER_T2_END", -1},       {"BUILDER_T3_INTRO", -1},     {"BUILDER_T4_INTRO", -1},     {"BUILDER_T5_INTRO", -1},
    {"BUILDER_T6_INTRO", -1},
};

char *g_unk00eca488[8] = {
    "LeftWall%d", "RightWall%d", "BackWall%d", "FrontWall%d", "leftwall", "rightwall", "backwall", "frontwall",
};

char *g_unk00eca4e0[6] = {
    "blackwipe", "stillscreenwipe", "stillscreen", "spinwipe", "crossfade", "blackcrossfade",
};

char *g_unk00eca910[7] = {
    "Plugged", "ID1", "ID2", "ID3", "ID4", "ID5", "NotPlugged",
};

struct Entry00eca9b0 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00eca9b0 g_unk00eca9b0[72] = {
    {"fpsec", (void *)CS_fpsec},
    {"no_fog", (void *)CS_no_fog},
    {"draw_world", (void *)CS_draw_world},
    {"in_game", (void *)CS_in_game},
    {"blobshadow_alpha", (void *)CS_blobshadow_alpha},
    {"blobshadow_fadenear", (void *)CS_blobshadow_fadenear},
    {"blobshadow_fadefar", (void *)CS_blobshadow_fadefar},
    {"reflect_range", (void *)CS_reflect_range},
    {"render_group", (void *)CS_render_group},
    {"deb_page", (void *)CS_deb_page},
    {"stop_debris", (void *)CS_stop_debris},
    {"snap_out", (void *)CS_snap_out},
    {"fade_in_at_start", (void *)CS_fade_up_at_start},
    {"fade_up_at_start", (void *)CS_fade_up_at_start},
    {"fade_out_at_end", (void *)CS_fade_down_at_end},
    {"fade_down_at_end", (void *)CS_fade_down_at_end},
    {"wipe_out", (void *)CS_wipe_out},
    {"new_mode", (void *)CS_new_mode},
    {"cam_only", (void *)CS_cam_only},
    {"replace_players", (void *)CS_replace_players},
    {"burnout_threshold", (void *)CS_burnout_threshold},
    {"burnout_intensity", (void *)CS_burnout_intensity},
    {"burnout_flare", (void *)CS_burnout_flare},
    {"looping", (void *)FUN_00844490},
    {"start_cam", (void *)CS_start_cam},
    {"super_widescreen", (void *)CS_super_widescreen},
    {"go_through_door", (void *)CS_go_through_door},
    {"sfx", (void *)CS_sfx},
    {"play_sfx", (void *)CS_play_sfx},
    {"lsv_scale", (void *)FUN_00844770},
    {"goto_level", (void *)CS_goto_level},
    {"go_to_level", (void *)CS_goto_level},
    {"skipto_level", (void *)CS_skipto_level},
    {"skip_to_level", (void *)CS_skipto_level},
    {"skip_to_level_destdoor", (void *)FUN_008448a0},
    {"next_cut_scene", (void *)CS_next_cut_scene},
    {"holdaudio", (void *)CS_hold_audio},
    {"hold_audio", (void *)CS_hold_audio},
    {"level_intro", (void *)CS_level_intro},
    {"part_of_sequence", (void *)FUN_008449a0},
    {"level_intro_if_in_sequence", (void *)FUN_008449b0},
    {"tex_anim", (void *)CS_tex_anim},
    {"fadescreen", (void *)CS_fadescreen},
    {"fade_screen", (void *)CS_fadescreen},
    {"fadefog", (void *)CS_fadefog},
    {"fade_fog", (void *)CS_fadefog},
    {"subtitle", (void *)CS_subtitle},
    {"map_overlay", (void *)CS_map_overlay},
    {"play_once", (void *)CS_playonce},
    {"nextcutscene_inplayablelevel", (void *)CS_nextcutscene_inplayablelevel},
    {"cutsceneplayerobj", (void *)CS_cutsceneplayerobj},
    {"cutsceneplayer_obj", (void *)CS_cutsceneplayerobj},
    {"dont_draw_special", (void *)FUN_00844e30},
    {"dont_draw_gizmo", (void *)FUN_00844dc0},
    {"dont_draw_any_gizmos", (void *)FUN_00844db0},
    {"nearclip_pc", (void *)CS_nearclip},
    {"farclip_pc", (void *)CS_farclip},
    {"nearclip", (void *)CS_nearclip},
    {"farclip", (void *)CS_farclip},
    {"drawgizmosys", (void *)CS_draw_gizmo_sys},
    {"draw_gizmo_sys", (void *)CS_draw_gizmo_sys},
    {"updategizmoflow", (void *)CS_update_gizmo_flow},
    {"update_gizmo_flow", (void *)CS_update_gizmo_flow},
    {"always_load", (void *)FUN_008441a0},
    {"unskippable", (void *)FUN_008441b0},
    {"replace_suit", (void *)CS_replace_suits},
    {"replace_suits", (void *)CS_replace_suits},
    {"story", (void *)FUN_008441c0},
    {"goto_credits", (void *)FUN_008441d0},
    {"camera_blur_exposure", (void *)FUN_00844520},
    {"character_blur_exposure", (void *)FUN_00844540},
    {NULL, NULL},
};

struct Entry00ecae10 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ecae10 g_unk00ecae10[38] = {
    {"no_deflect", 0, 256, 0},
    {"no_deflected_bolt", 0, 0x100000, 0},
    {"converge", 0, 1024, 0},
    {"2d_angle_check", 0, 0x20000, 0},
    {"no_angle_checks", 0, 0x4000, 0},
    {"no_steal", 0, 8, 0},
    {"single", 0, 512, 0},
    {"orientate", 0, 0x1000, 0},
    {"no_bounce", 0, 0x8000, 0},
    {"no_scale", 0, 0x2000000, 0},
    {"no_terrain", 0, 4, 0},
    {"droideka", 0, 0x2000, 0},
    {"can_damage_shields", 0, 0x4000000, 0},
    {"flung_10", 0, 0x200000, 0},
    {"flung_20", 0, 0x400000, 0},
    {"can_adjust_flung_angle", 0, 0x40000000, 0},
    {"freeze", 0, 0x80000000, 0},
    {"water", 0, 0, 2},
    {"shoot_flash", 0, 0, 32},
    {"can_destroy_shiny", 0, 0, 1},
    {"shoot_along_barrel", 0, 0, 8},
    {"only_target_bosses", 0, 0, 16},
    {"torpedo", 0, 0, 4},
    {"TypeA", 0, 0, 64},
    {"TypeB", 0, 0, 128},
    {"TypeC", 0, 0, 256},
    {"TypeD", 0, 0, 512},
    {"poison", 0, 0, 1024},
    {"No_offscreen_cull", 0, 32, 0},
    {"impact_detonate", 0, 0, 2048},
    {"2DCollision", 0, 0x8000000, 0},
    {"no_target", 0, 2048, 0},
    {"player_deflect", 0, 0, 0x1000},
    {"nonlethal", 0, 0, 0x2000},
    {"vfxgroundimpact", 0, 0, 0x4000},
    {"underslung", 0, 0, 0x8000},
    {"track_target", 0, 0, 0x10000},
    {NULL, 0, 0, 0},
};

struct Entry00ecb2c8 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ecb2c8 g_unk00ecb2c8[9] = {
    {"2DCollision", (void *)FUN_008616b0}, {"player_deflect", (void *)FUN_008615a0}, {"no_target", (void *)FUN_008615e0},
    {"nonlethal", (void *)FUN_008615c0},   {"vfx_hit", (void *)FUN_00861720},        {"vfx_bolt", (void *)FUN_008616d0},
    {"vfx_muzzle", (void *)FUN_00861770},  {"action_hit", (void *)FUN_008617d0},     {NULL, NULL},
};

char *g_unk00ecb310[14] = {
    "Idle",          "Levitate", "Clicking",        "Clicked", "Glued",   "Correcting", "Corrected",
    "Out of bounds", "Respawn",  "Respawn... wait", "Plugged", "Dynamic", "Kinematic",  "Glued",
};

struct nufpcomjmp_s { // size 0x8
    char *name;       // 0x0
    void *fn04;       // 0x4
};

nufpcomjmp_s g_unk00ecb520[27] = {
    {"radius", (void *)Grab_radius},
    {"speed", (void *)Grab_speed},
    {"rotate", (void *)Grab_rotate},
    {"scale", (void *)Grab_scale},
    {"move_zy", (void *)FUN_008774a0},
    {"move_x", (void *)FUN_008774b0},
    {"character_rope", (void *)Grab_character},
    {"character_hand", (void *)FUN_00877510},
    {"invert_x", (void *)FUN_008774c0},
    {"shadow", (void *)Grab_shadow},
    {"min_rot", (void *)Grab_minrot},
    {"max_rot", (void *)Grab_maxrot},
    {"start_ang", (void *)Grab_start_ang},
    {"not_active", (void *)FUN_00877720},
    {"hide_grabber", (void *)FUN_008776b0},
    {"can_drop", (void *)FUN_008776c0},
    {"can_bounce_heavy", (void *)Grab_can_bounce_heavy},
    {"seek_to_plug", (void *)Grab_seek_to_plug},
    {"magnet", (void *)Grab_magnet},
    {"crane", (void *)Grab_crane},
    {"grab_from_top", (void *)FUN_00877710},
    {"grab_effect", (void *)Grab_grabeffect},
    {"grab_sound_effect", (void *)Grab_grabsoundeffect},
    {"swap_blowup", (void *)Grab_swapblowup},
    {"sfx", (void *)Grab_sfx},
    {"drop_when_disabled", (void *)Grab_drop_when_disabled},
    {NULL, NULL},
};

nufpcomjmp_s g_unk00963ff0[11] = {
    {"locator", (void *)CC_headlight_locator},
    {"colour", (void *)CC_headlight_colour},
    {"angle", (void *)CC_headlight_angle},
    {"xang", (void *)CC_headlight_xang},
    {"yrot_speed", (void *)CC_headlight_yrot_speed},
    {"flash_on_time", (void *)CC_headlight_flash_on_time},
    {"flash_off_time", (void *)CC_headlight_flash_off_time},
    {"nearplane", (void *)FUN_008a1eb0},
    {"falloff_start", (void *)FUN_008a1ee0},
    {"falloff_end", (void *)FUN_008a1f10},
    {NULL, NULL},
};

struct Entry00ecc420 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ecc420 g_unk00ecc420[450] = {
    {"use_model", (void *)CC_use_model},
    {"name_id", (void *)CC_name_id},
    {"name", (void *)CC_name},
    {"name_char", (void *)CC_name},
    {"mass", (void *)CC_mass},
    {"radius", (void *)CC_radius},
    {"miny", (void *)CC_miny},
    {"maxy", (void *)CC_maxy},
    {"scale", (void *)CC_scale},
    {"load_face_anims", (void *)CC_load_face_anims},
    {"painting_only", (void *)CC_painting_only},
    {"painting_never", (void *)CC_painting_never},
    {"super_face", (void *)CC_super_face},
    {"super_hat_obj", (void *)CC_super_hat_obj},
    {"super_hair_obj", (void *)CC_super_hair_obj},
    {"super_head_obj", (void *)CC_super_head_obj},
    {"super_hat_tex", (void *)CC_super_hat_tex},
    {"super_hair_tex", (void *)CC_super_hair_tex},
    {"super_head_tex", (void *)CC_super_head_tex},
    {"super_head_front_tex", (void *)CC_super_head_tex},
    {"super_head_back_tex", (void *)CC_super_head_back_tex},
    {"super_cape_tex", (void *)CC_super_cape_tex},
    {"super_arms_tex", (void *)CC_super_arms_tex},
    {"super_hands_tex", (void *)CC_super_hands_tex},
    {"super_body_tex", (void *)CC_super_body_tex},
    {"super_back_tex", (void *)CC_super_back_tex},
    {"super_pants_tex", (void *)CC_super_pants_tex},
    {"super_legs_tex", (void *)CC_super_legs_tex},
    {"super_beard_tex", (void *)CC_super_beard_tex},
    {"super_glasses_left_tex", (void *)CC_super_glasses_left_tex},
    {"super_glasses_right_tex", (void *)CC_super_glasses_right_tex},
    {"super_skirt_tex", (void *)CC_super_skirt_tex},
    {"hair_layer", (void *)CC_hair_layer},
    {"cape_layer", (void *)CC_cape_layer},
    {"hat_layer", (void *)CC_hat_layer},
    {"hair_layer_index", (void *)CC_hair_layer},
    {"cape_layer_index", (void *)CC_cape_layer},
    {"hat_layer_index", (void *)CC_hat_layer},
    {"fixed_layers", (void *)CC_fixed_layers},
    {"crowd_character", (void *)CC_crowd_character},
    {"skin_group", (void *)CC_skin_group},
    {"layers_default", (void *)CC_layers_special},
    {"layers", (void *)CC_layers_special},
    {"layers_special", (void *)CC_layers_special},
    {"layers_high", (void *)CC_layers_high},
    {"layers_medium", (void *)CC_layers_medium},
    {"layers_low", (void *)CC_layers_low},
    {"layers_dead", (void *)CC_layers_dead},
    {"layers_refractionfix", (void *)CC_layers_refractionfix},
    {"ride_layersoff", (void *)CC_ride_layersoff},
    {"super_hair_layer", (void *)CC_super_hair_layer},
    {"super_head_layer", (void *)CC_super_head_layer},
    {"super_hat_layer", (void *)CC_super_hat_layer},
    {"super_hair_layer_index", (void *)CC_super_hair_layer},
    {"super_head_layer_index", (void *)CC_super_head_layer},
    {"super_hat_layer_index", (void *)CC_super_hat_layer},
    {"bsa_default", (void *)CC_bsa_default},
    {"bsa_always", (void *)CC_bsa_always},
    {"anim_start", (void *)CC_anim_start},
    {"anim_include", (void *)CC_anim_include},
    {"collision_locator", (void *)CC_collision_locator},
    {"weapon_locator", (void *)CC_weapon_locator_1},
    {"weapon_locator_1", (void *)CC_weapon_locator_1},
    {"weapon_locator_2", (void *)CC_weapon_locator_2},
    {"weapon_locator_3", (void *)CC_weapon_locator_3},
    {"weapon_locator_4", (void *)CC_weapon_locator_4},
    {"weapon_shoot_locator", (void *)CC_weapon_shoot_locator_1},
    {"weapon_shoot_locator_1", (void *)CC_weapon_shoot_locator_1},
    {"weapon_shoot_locator_2", (void *)CC_weapon_shoot_locator_2},
    {"weapon_shoot_locator_3", (void *)CC_weapon_shoot_locator_3},
    {"weapon_shoot_locator_4", (void *)CC_weapon_shoot_locator_4},
    {"shield_locator", (void *)CC_shield_locator},
    {"throw_locator", (void *)CC_throw_locator},
    {"place_locator", (void *)CC_place_locator},
    {"grapple_gun_locator", (void *)CC_grapple_gun_locator},
    {"grapple_locator", (void *)CC_grapple_locator},
    {"grapple_locators", (void *)CC_grapple_locator},
    {"extra_character_locator", (void *)CC_extra_character_locator},
    {"charplatform_locator", (void *)CC_charplatform_locator},
    {"cable_locator", (void *)CC_cable_locator},
    {"mixer_count_locator", (void *)CC_attracto_count_locator},
    {"mixer_use_locator", (void *)CC_attracto_suck_locator},
    {"pivot_locator", (void *)CC_pivot_locator_1},
    {"pivot_locator_1", (void *)CC_pivot_locator_1},
    {"pivot_locator_2", (void *)CC_pivot_locator_2},
    {"ride_locator", (void *)CC_ride_locator},
    {"poo_locator", (void *)CC_poo_locator},
    {"boost_locator", (void *)CC_boost_locator},
    {"tgtsight_locator", (void *)CC_tgtsight_locator},
    {"head_locator", (void *)CC_head_locator},
    {"rocket_locator", (void *)CC_rocket_locator},
    {"thingy_locator", (void *)CC_thingy_locator},
    {"helmet_locator", (void *)CC_helmet_locator},
    {"hat_locator", (void *)CC_hat_locator},
    {"shadow_locators", (void *)CC_shadow_locators},
    {"thrust_locators", (void *)CC_thrust_locators},
    {"hand_locators", (void *)CC_hand_locators},
    {"streak_locators", (void *)CC_streak_1_locators},
    {"streak_1_locators", (void *)CC_streak_1_locators},
    {"streak_2_locators", (void *)CC_streak_2_locators},
    {"streak_3_locators", (void *)CC_streak_3_locators},
    {"streak_4_locators", (void *)CC_streak_4_locators},
    {"headlight_start", (void *)CC_headlight_start},
    {"backpack_locators", (void *)CC_backpack_locators},
    {"splat_locators", (void *)CC_splat_locators},
    {"debris_locators", (void *)CC_debris_locators},
    {"define_locator", (void *)CC_define_locator},
    {"head_joint", (void *)CC_head_joint},
    {"cloak_joint", (void *)CC_cloak_joint},
    {"cloak_joint2", (void *)CC_cloak_joint2},
    {"sfx_die", (void *)CC_sfx_die},
    {"sfx_hurt", (void *)CC_sfx_hurt},
    {"sfx_doomed", (void *)CC_sfx_doomed},
    {"sfx_grunt", (void *)CC_sfx_grunt},
    {"sfx_engine", (void *)CC_sfx_engine},
    {"sfx_engine_start", (void *)CC_sfx_engine_start},
    {"sfx_engine_idle", (void *)CC_sfx_engine_idle},
    {"sfx_shoot", (void *)CC_sfx_shoot},
    {"sfx_footstep", (void *)CC_sfx_footstep},
    {"sfx_footsteps", (void *)CC_sfx_footstep},
    {"sfx_chatter", (void *)CC_sfx_chatter},
    {"chatter_delay", (void *)CC_chatter_delay},
    {"sfx_sword", (void *)CC_sfx_sabre},
    {"sfx_sabre", (void *)CC_sfx_sabre},
    {"sfx_punch", (void *)CC_sfx_punch},
    {"sfx_punch_hit", (void *)CC_sfx_punch_hit},
    {"sfx_beepbeep", (void *)CC_sfx_beepbeep},
    {"sfx_phobia", (void *)CC_sfx_phobia},
    {"sfx_misc", (void *)CC_sfx_misc},
    {"clear_sfx_misc", (void *)CC_clear_sfx_misc},
    {"sfx_land_normal", (void *)CC_sfx_land_normal},
    {"sfx_land_lunge", (void *)CC_sfx_land_lunge},
    {"sfx_land_slam", (void *)CC_sfx_land_slam},
    {"sfx_land_combatroll", (void *)CC_sfx_land_combatroll},
    {"sfx_siren", (void *)CC_sfx_siren},
    {"customisable", (void *)CC_customisable},
    {"customiser_identity", (void *)CC_customiser_identity},
    {"alter_ego", (void *)CC_alter_ego},
    {"hero", (void *)CC_hero},
    {"villain", (void *)CC_villain},
    {"no_collision", (void *)CC_no_collision},
    {"no_weapon_check", (void *)CC_no_weapon_check},
    {"smash_vehicle_proximities", (void *)CC_smash_vehicle_proximities},
    {"use_awkward_shapes", (void *)CC_use_awkward_shapes},
    {"throw_kill_parts_up", (void *)CC_throw_kill_parts_up},
    {"cloak_up_angle", (void *)CC_cloak_up_angle},
    {"cloak_down_angle", (void *)CC_cloak_down_angle},
    {"viewrange", (void *)CC_viewrange},
    {"heardistance", (void *)CC_heardistance},
    {"max_viewheight", (void *)CC_max_viewheight},
    {"min_viewheight", (void *)CC_min_viewheight},
    {"mediumres_swapdist", (void *)CC_mediumres_swapdist},
    {"lowres_swapdist", (void *)CC_lowres_swapdist},
    {"mediumres_swapdist_pc", (void *)CC_mediumres_swapdist},
    {"lowres_swapdist_pc", (void *)CC_lowres_swapdist},
    {"turn_rate", (void *)CC_turn_rate_1},
    {"turn_rate_1", (void *)CC_turn_rate_1},
    {"turn_rate_2", (void *)CC_turn_rate_2},
    {"banking", (void *)CC_banking},
    {"banking2", (void *)CC_banking2},
    {"thrust_draw_scale", (void *)CC_thrust_draw_scale},
    {"thrust_scale", (void *)CC_thrust_draw_scale},
    {"can_be_towed", (void *)CC_can_be_towed},
    {"use_special", (void *)CC_use_special},
    {"get_torpedos", (void *)CC_get_torpedos},
    {"dragbomb", (void *)CC_dragbomb},
    {"dont_tb_update", (void *)CC_dont_tb_update},
    {"explode_on_impact", (void *)CC_explode_on_impact},
    {"immune_to_explosions", (void *)CC_immune_to_dragbombs},
    {"always_check_anims", (void *)CC_always_check_anims},
    {"torpedo_target", (void *)CC_torpedo_target},
    {"zap_first", (void *)CC_zap_first},
    {"zap_only", (void *)CC_zap_only},
    {"vehicle_explosion", (void *)CC_vehicle_explosion},
    {"choke", (void *)CC_choke},
    {"lightning", (void *)CC_lightning},
    {"levitation", (void *)CC_levitation},
    {"resist_zap", (void *)CC_resist_zap},
    {"ghost", (void *)CC_ghost},
    {"has_no_turn", (void *)CC_has_no_turn},
    {"speed_up_time", (void *)CC_speed_up_time},
    {"speedup_time", (void *)CC_speed_up_time},
    {"slow_down_time", (void *)CC_slow_down_time},
    {"slowdown_time", (void *)CC_slow_down_time},
    {"jump_move_speed_scale", (void *)CC_jump_move_speed_scale},
    {"loop_height", (void *)CC_loop_height},
    {"no_tiptoe", (void *)CC_no_tiptoe},
    {"already_got_hat", (void *)CC_already_got_hat},
    {"not_got_hat", (void *)CC_not_got_hat},
    {"punch_weapon_out", (void *)CC_punch_weapon_out},
    {"can_take_over", (void *)CC_can_take_over},
    {"variant_limits_take_over", (void *)CC_variant_limits_take_over},
    {"turning_circle", (void *)CC_turning_circle},
    {"slide_orientation", (void *)CC_slide_orientation},
    {"can_use_cable", (void *)CC_can_use_cable},
    {"extra_toggle", (void *)CC_extra_toggle},
    {"can_flatten", (void *)CC_can_flatten},
    {"can_destroy_shiny", (void *)CC_can_destroy_shiny},
    {"flatten_die", (void *)CC_flatten_die},
    {"can_blend_to_shoot", (void *)CC_can_blend_to_shoot},
    {"can_blend_to_punch", (void *)CC_can_blend_to_punch},
    {"supercounter_character", (void *)CC_supercounter_character},
    {"critter", (void *)CC_critter},
    {"tightrope_walk", (void *)CC_tightrope_walk},
    {"car_wheels", (void *)CC_car_wheels},
    {"cannot_take_over", (void *)CC_cannot_take_over},
    {"cannot_release_take_over", (void *)CC_cannot_release_take_over},
    {"auto_release_coupled_take_over", (void *)CC_auto_release_coupled_take_over},
    {"is_a_girl", (void *)CC_is_a_girl},
    {"is_a_boy", (void *)CC_is_a_boy},
    {"icon", (void *)CC_icon},
    {"weapon", (void *)CC_weapon},
    {"default_item", (void *)CC_default_item},
    {"clear_default_items", (void *)CC_clear_default_items},
    {"shield_hit_points", (void *)CC_shield_hit_points},
    {"stop_speed", (void *)CC_stop_speed},
    {"idle_speed", (void *)CC_idle_speed},
    {"tiptoe_speed", (void *)CC_tiptoe_speed},
    {"walk_speed", (void *)CC_walk_speed},
    {"run_speed", (void *)CC_run_speed},
    {"hover_down_speed", (void *)CC_hover_down_speed},
    {"backwards_factor", (void *)CC_backwards_factor},
    {"air_gravity", (void *)CC_air_gravity},
    {"jump_speed", (void *)CC_jump_speed},
    {"jump_2_speed", (void *)CC_jump_2_speed},
    {"acceleration", (void *)CC_acceleration},
    {"streak", (void *)CC_streak_col},
    {"streak_col", (void *)CC_streak_col},
    {"hit_points", (void *)CC_hit_points},
    {"furniture", (void *)CC_furniture},
    {"baddie", (void *)CC_baddie},
    {"jedi", (void *)CC_jedi},
    {"magic", (void *)CC_jedi},
    {"droid", (void *)CC_droid},
    {"protocol", (void *)CC_protocol},
    {"astromech", (void *)CC_astromech},
    {"cannon", (void *)CC_cannon},
    {"bounty_hunter", (void *)CC_bounty_hunter},
    {"blaster", (void *)CC_blaster},
    {"teleport", (void *)CC_teleport},
    {"zipup", (void *)CC_zipup},
    {"untargetable", (void *)CC_untargetable},
    {"always_targetable", (void *)CC_always_targetable},
    {"orientate", (void *)CC_orientate},
    {"neutral", (void *)CC_neutral},
    {"complex_shadow", (void *)CC_complex_shadow},
    {"complex_shadows", (void *)CC_complex_shadow},
    {"shadow_orientation", (void *)CC_shadow_orientation},
    {"can_open_doors", (void *)CC_can_open_doors},
    {"non_stick", (void *)CC_non_stick},
    {"can_shoot_offscreen", (void *)CC_can_shoot_offscreen},
    {"can_fire", (void *)CC_can_fire},
    {"dont_rotate_coupled", (void *)CC_dont_rotate_coupled},
    {"use_pilot_skill", (void *)CC_use_pilot_skill},
    {"pilot_skill_speed", (void *)CC_pilot_skill_speed},
    {"pilot_skill_turn", (void *)CC_pilot_skill_turn},
    {"pilot_skill_lift", (void *)CC_pilot_skill_lift},
    {"pilot_skill_control", (void *)CC_pilot_skill_control},
    {"pilot_skill_shoot", (void *)CC_pilot_skill_shoot},
    {"bolt_type", (void *)CC_bolt_type},
    {"hold_bolt_type", (void *)CC_hold_bolt_type},
    {"torpedo_type", (void *)CC_torpedo_type},
    {"not_using_item_sys", (void *)CC_not_using_item_sys},
    {"can_poo", (void *)CC_can_poo},
    {"can_super_carry", (void *)CC_can_super_carry},
    {"can_zap", (void *)CC_can_zap},
    {"can_electrocute", (void *)CC_can_electrocute},
    {"put_weapon_away_on_shoot", (void *)CC_put_weapon_away_on_shoot},
    {"always_stop_to_shoot", (void *)CC_always_stop_to_shoot},
    {"second_shot_only", (void *)CC_second_shot_only},
    {"no_start_punch_sfx", (void *)CC_no_start_punch_sfx},
    {"single_jump_slam", (void *)CC_single_jump_slam},
    {"dont_draw_rider", (void *)CC_dont_draw_rider},
    {"shoot_backwards", (void *)CC_shoot_backwards},
    {"fire_backwards", (void *)CC_shoot_backwards},
    {"minikit", (void *)CC_minikit},
    {"minikit_with_scene", (void *)CC_minikit_with_scene},
    {"minikit_noscenewhenplayable", (void *)CC_minikit_noscenewhenplayable},
    {"lift_hover", (void *)CC_lift_hover},
    {"side_view", (void *)CC_side_view},
    {"sync_rider_anims", (void *)CC_sync_rider_anims},
    {"freeze_flash", (void *)CC_freeze_flash},
    {"shoot_turning_circle", (void *)CC_shoot_turning_circle},
    {"always_regenerate_hearts", (void *)CC_always_regenerate_hearts},
    {"always_fast_build", (void *)CC_always_fast_build},
    {"can_always_dig", (void *)CC_can_always_dig},
    {"can_always_fix", (void *)CC_can_always_fix},
    {"climb_anything", (void *)CC_climb_anything},
    {"magnet_climb_anything", (void *)CC_magnet_climb_anything},
    {"can_always_magnet_climb", (void *)CC_can_always_magnet_climb},
    {"torpedo_respawn", (void *)CC_torpedo_respawn},
    {"glide_anytime", (void *)CC_glide_anytime},
    {"can_communicate", (void *)CC_can_communicate},
    {"immune_to_magnets", (void *)CC_immune_to_magnets},
    {"immune_to_magicpush", (void *)CC_immune_to_forcepush},
    {"immune_to_forcepush", (void *)CC_immune_to_forcepush},
    {"cannot_kill", (void *)CC_cannot_kill},
    {"wait_for_weapon_in_out", (void *)CC_wait_for_weapon_in_out},
    {"double_jump_hover", (void *)CC_double_jump_hover},
    {"no_category", (void *)CC_no_category},
    {"no_force", (void *)CC_no_force},
    {"no_magic", (void *)CC_no_force},
    {"white_flash", (void *)CC_white_flash},
    {"buck_rider", (void *)CC_buck_rider},
    {"die_usecurrentlayers", (void *)CC_die_usecurrentlayers},
    {"no_weapon_draw", (void *)CC_no_weapon_draw},
    {"no_jump_fire", (void *)CC_no_jump_fire},
    {"hover_over_mud", (void *)CC_hover_over_mud},
    {"toggle_if_not_in_collection", (void *)CC_toggle_if_not_in_collection},
    {"toggle_if_in_minikit_bonus", (void *)CC_toggle_if_in_minikit_bonus},
    {"deflect_bolts_in_minikit_bonus", (void *)CC_deflect_bolts_in_minikit_bonus},
    {"has_grapple", (void *)CC_has_grapple},
    {"hover_wings", (void *)CC_hover_wings},
    {"has_whip", (void *)CC_has_whip},
    {"can_scream", (void *)CC_can_scream},
    {"respawn", (void *)CC_respawn},
    {"vehicle", (void *)CC_vehicle},
    {"water_vehicle", (void *)CC_floating_vehicle},
    {"floating_vehicle", (void *)CC_floating_vehicle},
    {"flying_vehicle", (void *)CC_flying_vehicle},
    {"helicopter", (void *)CC_helicopter},
    {"super_turn", (void *)CC_super_turn},
    {"fight_sequential", (void *)CC_fight_sequential},
    {"sequential_fight", (void *)CC_fight_sequential},
    {"only_active_when_taken_over", (void *)CC_only_active_when_taken_over},
    {"dont_give_over_script_control", (void *)CC_dont_give_over_script_control},
    {"only_animate_when_taken_over", (void *)CC_only_animate_when_taken_over},
    {"beast", (void *)CC_beast},
    {"prefers_brawling", (void *)CC_prefers_brawling},
    {"dontpush", (void *)CC_dontpush},
    {"dont_push", (void *)CC_dontpush},
    {"dont_move_out_of_way", (void *)CC_dont_move_out_of_way},
    {"dontmove", (void *)CC_dontmove},
    {"dontfixtofloor", (void *)CC_dontfixtofloor},
    {"no_slide", (void *)CC_no_slide},
    {"builder_tester", (void *)CC_builder_tester},
    {"jetpack", (void *)CC_jetpack},
    {"oldheadmovement", (void *)CC_oldheadmovement},
    {"atatheadmovement", (void *)CC_atatheadmovement},
    {"cannotbigjump", (void *)CC_cannotbigjump},
    {"no_offpath_teleport", (void *)CC_no_offpath_teleport},
    {"no_kill_parts", (void *)CC_no_kill_parts},
    {"high_jump", (void *)CC_high_jump},
    {"super_strength", (void *)CC_super_strength},
    {"bypass_security", (void *)CC_bypass_security},
    {"techno", (void *)CC_techno},
    {"hazard_protection", (void *)CC_hazard_protection},
    {"wall_jump", (void *)CC_wall_jump},
    {"boomerang", (void *)CC_boomerang},
    {"boomerang_target", (void *)CC_batarang_target},
    {"tightrope_tilt", (void *)CC_tightrope_tilt},
    {"combat_roll", (void *)CC_combat_roll},
    {"has_scene_element", (void *)CC_has_scene_element},
    {"dont_turn", (void *)CC_dont_turn},
    {"wheelie", (void *)CC_wheelie},
    {"no_jump", (void *)CC_no_jump},
    {"no_shoot", (void *)CC_no_shoot},
    {"no_punch", (void *)CC_no_punch},
    {"blobshadow_size", (void *)CC_blobshadow_size},
    {"blobshadow_alpha", (void *)CC_blobshadow_alpha},
    {"weight", (void *)CC_weight},
    {"stun_die_chance", (void *)CC_stun_die_chance},
    {"hover_height", (void *)CC_hover_height},
    {"hover_time", (void *)CC_hover_time},
    {"hover_always", (void *)CC_hover_always},
    {"maxheadturn", (void *)CC_maxheadturn},
    {"maxheadtilt", (void *)CC_maxheadtilt},
    {"headrotrate", (void *)CC_headrotrate},
    {"coinvalue", (void *)CC_coin_value},
    {"coin_value", (void *)CC_coin_value},
    {"timebaseupdate1", (void *)CC_set_timebaseupdate1},
    {"timebaseupdate2", (void *)CC_set_timebaseupdate2},
    {"timebaseupdate3", (void *)CC_set_timebaseupdate3},
    {"timebaseupdate4", (void *)CC_set_timebaseupdate4},
    {"rider_action", (void *)CC_rider_action},
    {"ride_action", (void *)CC_rider_action},
    {"dance_action", (void *)CC_dance_action},
    {"idle_action", (void *)CC_idle_action},
    {"tiptoe_action", (void *)CC_tiptoe_action},
    {"walk_action", (void *)CC_walk_action},
    {"run_action", (void *)CC_run_action},
    {"turn_action", (void *)CC_turn_action},
    {"special_action1", (void *)CC_special_action1},
    {"special_action2", (void *)CC_special_action2},
    {"pilot_skill_idle_action", (void *)CC_pilot_skill_idle_action},
    {"pilot_skill_walk_action", (void *)CC_pilot_skill_walk_action},
    {"pilot_skill_run_action", (void *)CC_pilot_skill_run_action},
    {"pilot_skill_turn_action", (void *)CC_pilot_skill_turn_action},
    {"pilot_skill_up_action", (void *)CC_pilot_skill_up_action},
    {"pilot_skill_down_action", (void *)CC_pilot_skill_down_action},
    {"up_action", (void *)CC_up_action},
    {"down_action", (void *)CC_down_action},
    {"phobia", (void *)CC_phobia},
    {"phobia_area", (void *)CC_phobia_area},
    {"hogwarts_house", (void *)CC_hogwarts_house},
    {"awkward_shape", (void *)CC_awkward_shape},
    {"wheel_base", (void *)CC_wheel_base},
    {"wheelbase", (void *)CC_wheel_base},
    {"deflect_bolts", (void *)CC_DeflectBolts},
    {"can_deflect_bolts", (void *)CC_DeflectBolts},
    {"hose_locators", (void *)CC_HoseLocators},
    {"needs_paddling", (void *)CC_NeedsPaddling},
    {"mind_control", (void *)CC_CanMindControl},
    {"grabber_control", (void *)CC_grabber_control},
    {"float_high", (void *)CC_float_high},
    {"use_turnmul", (void *)CC_use_turnmul},
    {"dont_trigger_vehicle_proximity", (void *)CC_dont_trigger_vehicle_proximity},
    {"wall_shuffle_face_wall", (void *)CC_wall_shuffle_face_wall},
    {"DieAir_PunchChance", (void *)CC_DieAir_PunchChance},
    {"turbo", (void *)CC_turbo},
    {"boostlength", (void *)CC_boostlength},
    {"boostwait", (void *)CC_boostwait},
    {"detonator_type", (void *)CC_detonator_type},
    {"move_on_rails", (void *)CC_move_on_rails},
    {"swimmer", (void *)CC_swimmer},
    {"diver", (void *)CC_diver},
    {"deactivate_backtonormal", (void *)CC_deactivate_backtonormal},
    {"ai_terrain_awkwardshape", (void *)CC_ai_terrain_awkwardshape},
    {"can_scare", (void *)CC_can_scare},
    {"cannot_be_frozen", (void *)CC_cannot_freeze},
    {"sfx_glide_is_brolly", (void *)CC_sfx_glide_is_brolly},
    {"backpack_layer", (void *)CC_backpack_layer},
    {"torpedo_capacity", (void *)CC_torpedo_capacity},
    {"mixing_ability", (void *)CC_mixing_ability},
    {"disable_transformations", (void *)CC_disable_transformations},
    {"bus_stop_character", (void *)CC_bus_stop_character},
    {"spelllist", (void *)CC_spelllist},
    {"spell_list", (void *)CC_spelllist},
    {"standard_brawler", (void *)CC_standard_brawler},
    {"advanced_brawler", (void *)CC_advanced_brawler},
    {"super_brawler", (void *)CC_super_brawler},
    {"sniper_brawler", (void *)CC_sniper_brawler},
    {"drop_item_when_hit", (void *)CC_drop_item_when_hit},
    {"drop_item_when_stunned", (void *)CC_drop_item_when_stunned},
    {"drop_all_items_when_killed", (void *)CC_drop_all_items_when_killed},
    {"cant_block_if_lost_item", (void *)CC_cant_block_if_lost_item},
    {"allow_coupled_ai_control", (void *)CC_allow_coupled_ai_control},
    {"coupled_ai_control_cone", (void *)CC_coupled_ai_control_cone},
    {"wandspark", (void *)CC_wandspark},
    {"clear_builder_abilities", (void *)CC_clear_builder_abilities},
    {"builder_ability", (void *)CC_builder_ability},
    {"fear", (void *)CC_fear},
    {"teacher", (void *)CC_teacher},
    {"student", (void *)CC_student},
    {"muggle", (void *)CC_muggle},
    {"has_cloak", (void *)CC_has_cloak},
    {"force_type", (void *)CC_force_type},
    {"joined_always_allow_whip_target", (void *)CC_joined_always_allow_whip_target},
    {"DynoVehicleSetup", (void *)CC_DynoVehicleSetup},
    {NULL, NULL},
};

struct BoltFlagName_s { // size 0x8
    char *name;         // 0x0
    u32 unk04;          // 0x4
};

BoltFlagName_s g_unk00ecd240[14] = {
    {"none", 0},
    {"always_draw_character", 1},
    {"redbrick", 2},
    {"no_guard", 4},
    {"check_access", 8},
    {"knock_first", 16},
    {"use_player_item", 32},
    {"add_out_phase", 64},
    {"fade_at_end", 128},
    {"stick_on_fail", 256},
    {"dont_close_hatch", 512},
    {"turn_180", 1024},
    {"dont_rotate_hatch", 2048},
    {NULL, 0},
};

struct Entry00ecd3b0 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ecd3b0 g_unk00ecd3b0[28] = {
    {"name", (void *)FUN_008a8ed0},        {"frame", (void *)FUN_008a8f00},
    {"leftdoor", (void *)FUN_008a8f50},    {"rightdoor", (void *)FUN_008a8fa0},
    {"lefthatch", (void *)FUN_008a8ff0},   {"righthatch", (void *)FUN_008a9040},
    {"hatchx", (void *)FUN_008a9090},      {"hatchy", (void *)FUN_008a90c0},
    {"hatchz", (void *)FUN_008a90f0},      {"doorx", (void *)FUN_008a9120},
    {"doory", (void *)FUN_008a9150},       {"doorz", (void *)FUN_008a9180},
    {"charoffsetx", (void *)FUN_008a91b0}, {"charoffsety", (void *)FUN_008a91e0},
    {"charoffsetz", (void *)FUN_008a9210}, {"bullet", (void *)FUN_008a9240},
    {"flags", (void *)FUN_008a9270},       {"s_open", (void *)FUN_008a92e0},
    {"s_close", (void *)FUN_008a9310},     {"playeroffset", (void *)FUN_008a9340},
    {"action", (void *)FUN_008a9370},      {"fail_action", (void *)FUN_008a93a0},
    {"mobj", (void *)FUN_008a93d0},        {"miscx", (void *)FUN_008a9420},
    {"miscy", (void *)FUN_008a9450},       {"miscz", (void *)FUN_008a9480},
    {"hintid", (void *)FUN_008a94b0},      {NULL, NULL},
};

struct Entry00ecd53c { // size 0xc
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
};

Entry00ecd53c g_unk00ecd53c[48] = {
    {"GLOW_MAGIC_MAGICOBJECT", 6, 0},
    {"GLOW_MAGIC_GAMEOBJECT", 1, 0},
    {"GLOW_MAGIC_PART", 4, 0},
    {"GLOW_MAGIC_GIZMOOBSTACLE", 8, 0},
    {"GLOW_MAGICPUSH_GAMEOBJECT", 1, 0},
    {"GLOW_MAGIC_LOCOMOTE", 23, 8},
    {"GLOW_CABLE_GAMEOBJECT", 1, 4},
    {"GLOW_CABLE_GIZMOOBSTACLE", 8, 4},
    {"GLOW_THROW_OBJ", 1, 128},
    {"GLOW_THROW_BLOWUP", 2, 128},
    {"GLOW_THROW_PLUG", 3, 128},
    {"GLOW_THROW_NO_TGT", 0, 136},
    {"GLOW_PICKUP_ITEM", 22, 130},
    {"GLOW_PLUG_ITEM", 3, 2},
    {"GLOW_PLUG_SUPERCARRY_ITEM", 3, 2},
    {"GLOW_UNCLIP_ITEM", 3, 2},
    {"GLOW_GRABTHROW_ITEM", 2, 2},
    {"GLOW_WHIP_PICKUP_ITEM", 22, 50},
    {"GLOW_WHIP_PICKUP_SUPERCARRY_ITEM", 22, 34},
    {"GLOW_WHIP_WHIPPER", 10, 40},
    {"GLOW_WHIP_GAMEOBJ_NEAR", 1, 40},
    {"GLOW_WHIP_GAMEOBJ_MID", 1, 40},
    {"GLOW_WHIP_GAMEOBJ_FAR", 1, 40},
    {"GLOW_WHIP_BLOWUP_NEAR", 2, 40},
    {"GLOW_WHIP_BLOWUP_MID", 2, 40},
    {"GLOW_WHIP_BLOWUP_FAR", 2, 40},
    {"GLOW_WHIP_AIRCRACK", 0, 40},
    {"GLOW_WHIP_SPECIALMOVE", 1, 40},
    {"GLOW_WHIP_GRAPPLE", 24, 40},
    {"GLOW_WHIP_OBSTACLE", 7, 40},
    {"GLOW_BUILDIT", 11, 8},
    {"GLOW_SPELLIT", 12, 8},
    {"GLOW_DIG", 13, 8},
    {"GLOW_PUZZLE", 15, 8},
    {"GLOW_GIZPUZZLE", 14, 8},
    {"GLOW_TECHNO", 16, 8},
    {"GLOW_TECHNO_ATTACH_CRANK", 16, 2},
    {"GLOW_ITEM_IN_OUT", 0, 8},
    {"GLOW_TELEPORT", 17, 8},
    {"GLOW_TRANSFORM_OBST", 8, 0},
    {"GLOW_GIZMIXER", 18, 2},
    {"GLOW_PULLCHAIN", 19, 8},
    {"GLOW_SWITCH", 20, 8},
    {"GLOW_HATMACHINE", 21, 0},
    {"GLOW_LIGHTBEAM_FOCUS", 26, 2},
    {"GLOW_LIGHTBEAM_PLUG", 3, 64},
    {"GLOW_MAGIC_BOLT", 25, 0},
    {"GLOW_GREET", 1, 0},
};

char *g_unk00ecd7e8[24] = {
    "BCDFGHJKLMNPQRSTVWXYZbcdfghjklmnpqrstvwxyz",
    "Hat",
    "Hair",
    "Head",
    "Whip_Coiled",
    "PistolGrey",
    "Spanner",
    "Walkie_Talkie",
    "Banana",
    "Spade",
    "Bazooka",
    "Bazooka_WW2_spalko",
    "GrailSword",
    "Sword",
    "mightySabre",
    "SpearBlack",
    "Bottle",
    "Rifle",
    "SniperRifle",
    "MachineGun",
    "BowArrow",
    "BottleBlackSleep",
    "PerfumeBottle",
    "RapierSword",
};

char *g_unk00ecf66c[5] = {
    "CanUse", "Occupied", "MultiOccupied", "SetOccupied", "SetMultiOccupied",
};

struct Entry00ecfb30 { // size 0x20
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    u32 unk10;         // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
};

Entry00ecfb30 g_unk00ecfb30[174] = {
    {"GizSpellIt_Click", 0, 0, 0, 0, 0, 0, 0x10000},
    {"GizSpellIt_Spark", 1, 0, 0, 0, 0, 0, 0x10000},
    {"GizSpellIt_Ripple", 2, 0, 0, 0, 0, 0, 0x10000},
    {"GizSpellIt_Flash", 3, 0, 0, 0, 0, 0, 0x10000},
    {"GizSpellIt_Sparks", 4, 0, 0, 0, 0, 0, 0x10000},
    {"GizSpellIt_Dust", 5, 0, 0, 0, 0, 0, 0x10000},
    {"GizSpellIt_Trail", 6, 0, 0, 0, 0, 0, 0x10000},
    {"GizMixer_SimSmoke", 7, 0, 0, 0, 0, 0, 0x10000},
    {"GizMixer_BoilSmoke", 8, 0, 0, 0, 0, 0, 0x10000},
    {"GizMixer_Spark", 9, 0, 0, 0, 0, 0, 0x10000},
    {"GizMixer_Bubble", 10, 0, 0, 0, 0, 0, 0x10000},
    {"GizMixer_Done", 11, 0, 0, 0, 0, 0, 0x10000},
    {"GizMixer_PanelPoof", 12, 0, 0, 0, 0, 0, 0x10000},
    {"GizMixer_SwitchMixer", 13, 0, 0, 0, 0, 0, 0x10000},
    {"GizLightBeam_LightBeam1", 14, 0, 0, 0, 0, 0, 0},
    {"GizLightBeam_LightBeam2", 15, 0, 0, 0, 0, 0, 0},
    {"GizLightBeam_MoonBeam1", 16, 0, 0, 0, 0, 0, 0},
    {"GizLightBeam_MoonBeam2", 17, 0, 0, 0, 0, 0, 0},
    {"GizMagic_Red", 18, 0, 0, 0, 0, 0, 0x10000},
    {"GizMagic_Green", 19, 0, 0, 0, 0, 0, 0x10000},
    {"GizMagic_Blue", 20, 0, 0, 0, 0, 0, 0x10000},
    {"GizMagic_Purple", 21, 0, 0, 0, 0, 0, 0x10000},
    {"GizMagic_Good", 22, 0, 0, 0, 0, 0, 0x10000},
    {"GizMagic_Evil", 23, 0, 0, 0, 0, 0, 0x10000},
    {"GizBuildIt_Red", 24, 0, 0, 0, 0, 0, 0},
    {"GizBuildIt_Green", 25, 0, 0, 0, 0, 0, 0},
    {"GizBuildIt_Blue", 26, 0, 0, 0, 0, 0, 0},
    {"GizBuildIt_Purple", 27, 0, 0, 0, 0, 0, 0},
    {"GizBuildIt_Yellow", 28, 0, 0, 0, 0, 0, 0},
    {"GizBuildIt_Orange", 29, 0, 0, 0, 0, 0, 0},
    {"GizBuildIt_Cyan", 30, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Dig1", 31, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Dig2", 32, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Digging", 33, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Fix1", 34, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Fix2", 35, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Red", 36, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Green", 37, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Blue", 38, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Purple", 39, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Yellow", 40, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Orange", 41, 0, 0, 0, 0, 0, 0},
    {"GizDigIt_Cyan", 42, 0, 0, 0, 0, 0, 0},
    {"GizHint_Red", 43, 0, 0, 0, 0, 0, 0},
    {"GizHint_Green", 44, 0, 0, 0, 0, 0, 0},
    {"GizHint_Blue", 45, 0, 0, 0, 0, 0, 0},
    {"GizHint_Purple", 46, 0, 0, 0, 0, 0, 0},
    {"GizHint_Yellow", 47, 0, 0, 0, 0, 0, 0},
    {"GizHint_Orange", 48, 0, 0, 0, 0, 0, 0},
    {"GizHint_Cyan", 49, 0, 0, 0, 0, 0, 0},
    {"GizBlowUp_Shiny1", 50, 0, 0, 0, 0, 0, 0},
    {"GizBlowUp_Shiny2", 51, 0, 0, 0, 0, 0, 0},
    {"Toggle", 52, 0, 0, 0, 0, 0, 0},
    {"BlueTrail", 53, 0, 0, 0, 0, 0, 0},
    {"PurpleTrail", 54, 0, 0, 0, 0, 0, 0},
    {"Explode1", 55, 0, 0, 0, 0, 0, 0},
    {"Explode2", 56, 0, 0, 0, 0, 0, 0},
    {"Explode3", 57, 0, 0, 0, 0, 0, 0},
    {"Explode4", 58, 0, 0, 0, 0, 0, 0},
    {"Explode5", 59, 0, 0, 0, 0, 0, 0},
    {"Explode6", 60, 0, 0, 0, 0, 0, 0},
    {"Detonator_Detonate1", 61, 0, 0, 0, 0, 0, 0},
    {"Detonator_Detonate2", 62, 0, 0, 0, 0, 0, 0},
    {"Detonator_Detonate3", 63, 0, 0, 0, 0, 0, 0},
    {"Detonator_Impact", 64, 0, 0, 0, 0, 0, 0},
    {"Photon", 65, 0, 0, 0, 0, 0, 0},
    {"PhotonExplode", 66, 0, 0, 0, 0, 0, 0},
    {"PhotonExplode_s", 67, 0, 0, 0, 0, 0, 0},
    {"Transfiguration_1", 68, 0, 0, 0, 0, 0, 0x10000},
    {"Transfiguration_2", 69, 0, 0, 0, 0, 0, 0x10000},
    {"BlackSleep1", 70, 0, 0, 0, 0, 0, 0},
    {"BlackSleep2", 71, 0, 0, 0, 0, 0, 0},
    {"BlackSleep3", 72, 0, 0, 0, 0, 0, 0},
    {"BlackSleep4", 73, 0, 0, 0, 0, 0, 0},
    {"BlackSleepDizzy", 74, 0, 0, 0, 0, 0, 0},
    {"PerfumeCharActive1", 75, 0, 0, 0, 0, 0, 0},
    {"PerfumeCharActive2", 76, 0, 0, 0, 0, 0, 0},
    {"Perfume1", 77, 0, 0, 0, 0, 0, 0},
    {"Perfume2", 78, 0, 0, 0, 0, 0, 0},
    {"PerfumeDizzy", 79, 0, 0, 0, 0, 0, 0},
    {"Sabre_Red", 80, 0, 0, 0, 0, 0, 0},
    {"Sabre_Green", 81, 0, 0, 0, 0, 0, 0},
    {"Sabre_Blue", 82, 0, 0, 0, 0, 0, 0},
    {"Sabre_Purple", 83, 0, 0, 0, 0, 0, 0},
    {"Sabre_RedCombo", 84, 0, 0, 0, 0, 0, 0},
    {"Sabre_GreenCombo", 85, 0, 0, 0, 0, 0, 0},
    {"Sabre_BlueCombo", 86, 0, 0, 0, 0, 0, 0},
    {"Sabre_PurpleCombo", 87, 0, 0, 0, 0, 0, 0},
    {"Sabre_RedSpark", 88, 0, 0, 0, 0, 0, 0},
    {"Sabre_GreenSpark", 89, 0, 0, 0, 0, 0, 0},
    {"Sabre_BlueSpark", 90, 0, 0, 0, 0, 0, 0},
    {"Sabre_PurpleSpark", 91, 0, 0, 0, 0, 0, 0},
    {"Splash", 92, 0, 0, 0, 0, 0, 0},
    {"Splash_Shallow", 93, 0, 0, 0, 0, 0, 0},
    {"Splash_Deep", 94, 0, 0, 0, 0, 0, 0},
    {"Splash_Big", 95, 0, 0, 0, 0, 0, 0},
    {"Splash_Mud", 96, 0, 0, 0, 0, 0, 0},
    {"Foot_splash", 97, 0, 0, 0, 0, 0, 0},
    {"Mist", 98, 0, 0, 0, 0, 0, 0},
    {"RailSpark", 99, 0, 0, 0, 0, 0, 0},
    {"MindControlSpark", 100, 0, 0, 0, 0, 0, 0x30000},
    {"CableSpark", 101, 0, 0, 0, 0, 0, 0},
    {"Magno1", 102, 0, 0, 0, 0, 0, 0},
    {"Magno2", 103, 0, 0, 0, 0, 0, 0},
    {"Flash_Pistol", 104, 0, 0, 0, 0, 0, 0},
    {"Flash_Whip", 105, 0, 0, 0, 0, 0, 0},
    {"Zap", 106, 0, 0, 0, 0, 0, 0},
    {"ZapFail", 107, 0, 0, 0, 0, 0, 0x30000},
    {"Electrocute", 108, 0, 0, 0, 0, 0, 0x30000},
    {"ElectrocuteEnd", 109, 0, 0, 0, 0, 0, 0},
    {"Transform1", 110, 0, 0, 0, 0, 0, 0},
    {"Transform1", 111, 0, 0, 0, 0, 0, 0},
    {"IceCube", 112, 0, 0, 0, 0, 0, 0},
    {"Frozen", 113, 0, 0, 0, 0, 0, 0},
    {"Torpedo_Impact", 114, 0, 0, 0, 0, 0, 0},
    {"Torpedo_Trail", 115, 0, 0, 0, 0, 0, 0},
    {"Minikit", 116, 0, 0, 0, 0, 0, 0},
    {"Death1", 117, 0, 0, 0, 0, 0, 0},
    {"Death2", 118, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_1A", 119, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_1B", 120, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_1C", 121, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_1D", 122, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_1AV", 123, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_1BV", 124, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_1CV", 125, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_2A", 126, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_2B", 127, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_2C", 128, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_3A", 129, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_3C", 130, 0, 0, 0, 0, 0, 0},
    {"ExplodeOrange_4A", 131, 0, 0, 0, 0, 0, 0},
    {"CoinBlue", 132, 0, 0, 0, 0, 0, 0},
    {"R2D2Thruster", 133, 0, 0, 0, 0, 0, 0},
    {"Heart", 134, 0, 0, 0, 0, 0, 0},
    {"HeartBig", 135, 0, 0, 0, 0, 0, 0},
    {"Minikit_1", 136, 0, 0, 0, 0, 0, 0},
    {"Minikit_2", 137, 0, 0, 0, 0, 0, 0},
    {"Minikit_3", 138, 0, 0, 0, 0, 0, 0},
    {"TerrainSurfaceSpark", 139, 0, 0, 0, 0, 0, 0},
    {"TagBlue", 140, 0, 0, 0, 0, 0, 0},
    {"TagGreen", 141, 0, 0, 0, 0, 0, 0},
    {"LavaDie", 142, 0, 0, 0, 0, 0, 0},
    {"Rain", 143, 0, 0, 0, 0, 0, 0},
    {"CharGhost", 144, 0, 0, 0, 0, 0, 0},
    {"TractorBeam_1", 145, 0, 0, 0, 0, 0, 0},
    {"TractorBeam_2", 146, 0, 0, 0, 0, 0, 0},
    {"Punch_1", 147, 0, 0, 0, 0, 0, 0},
    {"Punch_2", 148, 0, 0, 0, 0, 0, 0},
    {"Torch_1", 149, 0, 0, 0, 0, 0, 0},
    {"Torch_2", 150, 0, 0, 0, 0, 0, 0},
    {"Torch_3", 151, 0, 0, 0, 0, 0, 0},
    {"VehicleDust", 152, 0, 0, 0, 0, 0, 0},
    {"VehicleMud", 153, 0, 0, 0, 0, 0, 0},
    {"VehicleWater", 154, 0, 0, 0, 0, 0, 0},
    {"CharDust", 155, 0, 0, 0, 0, 0, 0},
    {"CharMud", 156, 0, 0, 0, 0, 0, 0},
    {"CharWater", 157, 0, 0, 0, 0, 0, 0},
    {"GlassVehicleSmall", 158, 0, 0, 0, 0, 0, 0},
    {"GlassVehicleMedium", 159, 0, 0, 0, 0, 0, 0},
    {"GlassVehicleLarge", 160, 0, 0, 0, 0, 0, 0},
    {"BatCarJet", 161, 0, 0, 0, 0, 0, 0x30000},
    {"BatFlame", 162, 0, 0, 0, 0, 0, 0x30000},
    {"BatIce", 163, 0, 0, 0, 0, 0, 0x30000},
    {"MobSmoke", 164, 0, 0, 0, 0, 0, 0},
    {"MobSpark", 165, 0, 0, 0, 0, 0, 0},
    {"Goop", 166, 0, 0, 0, 0, 0, 0x30000},
    {"GoopStep", 167, 0, 0, 0, 0, 0, 0x30000},
    {"BulletHit", 168, 0, 0, 0, 0, 0, 0},
    {"WandSparkHarry", 169, 0, 0, 0, 0, 0, 0x10000},
    {"WandSparkRon", 170, 0, 0, 0, 0, 0, 0x10000},
    {"WandSparkHermione", 171, 0, 0, 0, 0, 0, 0x10000},
    {"WandSparkGeneric", 172, 0, 0, 0, 0, 0, 0x10000},
    {"ColdBreath", 173, 0, 0, 0, 0, 0, 0x10000},
};

struct Entry00ed12ec { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ed12ec g_unk00ed12ec[7] = {
    {"grid_size", (void *)FUN_00900220},
    {"pos_x", (void *)FUN_00900280},
    {"pos_y", (void *)FUN_009002b0},
    {"pos_z", (void *)FUN_009002e0},
    {"tile_width", (void *)FUN_00900250},
    {"safety", (void *)FUN_00900310},
    {NULL, NULL},
};

struct Entry00ed1348 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ed1348 g_unk00ed1348[25] = {
    {"icon_name", (void *)FUN_0090b570},
    {"start_obst", (void *)FUN_0090b3a0},
    {"prox", (void *)FUN_0090bb10},
    {"blowup", (void *)FUN_0090bba0},
    {"blowup_fail", (void *)FUN_0090bc30},
    {"blowup_complete", (void *)FUN_0090bcc0},
    {"gateup", (void *)FUN_0090bd50},
    {"fastflash", (void *)FUN_0090bd50},
    {"gategreendown", (void *)FUN_0090bd50},
    {"gatereddown", (void *)FUN_0090bd50},
    {"stage_count", (void *)FUN_00909c50},
    {"flashtime", (void *)FUN_00909c80},
    {"fastflashtime", (void *)FUN_00909ca0},
    {"aimsg", (void *)FUN_0090b600},
    {"trigger_msg", (void *)FUN_0090b690},
    {"racechar1", (void *)FUN_0090b710},
    {"racechar2", (void *)FUN_0090b770},
    {"racetype", (void *)FUN_0090b7d0},
    {"propellername", (void *)FUN_0090b870},
    {"final_obj", (void *)FUN_0090b8b0},
    {"trigger_obst", (void *)FUN_0090b9f0},
    {"cointrail", (void *)FUN_0090ba80},
    {"firstgate", (void *)FUN_0090b430},
    {"raceicon", (void *)FUN_0090b4c0},
    {NULL, NULL},
};

nufpcomjmp_s g_unk009673a8[13] = {
    {"obj", (void *)Backdrop_piece2},
    {"velx", (void *)Backdrop_velx},
    {"vely", (void *)Backdrop_vely},
    {"velz", (void *)Backdrop_velz},
    {"startposx", (void *)Backdrop_posx},
    {"startposy", (void *)Backdrop_posy},
    {"startposz", (void *)Backdrop_posz},
    {"useBB", (void *)Backdrop_useBB},
    {"sizex", (void *)Backdrop_sizex},
    {"sizey", (void *)Backdrop_sizey},
    {"sizez", (void *)Backdrop_sizez},
    {"deletedist", (void *)Backdrop_deletedist},
    {NULL, NULL},
};

char *g_unk00ed1838[18] = {
    "hat",  "hair", "heads", "hat", "hair",   "heads",   "cape",    "arm",       "hand",
    "body", "back", "hips",  "leg", "beards", "glasses", "glasses", "headbacks", "skirts",
};

struct Entry00ed1a80 { // size 0x10
    char *name;        // 0x0
    void *fn04;        // 0x4
    char *text08;      // 0x8
    void *fn0c;        // 0xc
};

Entry00ed1a80 g_unk00ed1a80[5] = {
    {"Collapse", (void *)GizFlowConfigCollapse, NULL, NULL},
    {"Parent", (void *)xParent, "Child", (void *)xChild},
    {"Gizmo", (void *)xGizmo, "Condition", (void *)xCondition},
    {"Action", (void *)xAction, "Name", (void *)xName},
    {"Num_Gizmos", (void *)xNumGizmos, "AIAssistId", (void *)xAIAssistID},
};

struct Entry00ed1b00 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ed1b00 g_unk00ed1b00[15] = {
    {"Type", (void *)xConditionType},
    {"Name", (void *)xGizmoName},
    {"StartInvisible", (void *)xStartInvis},
    {"FinishedInvisible", (void *)xEndInvis},
    {"FinishedDeactive", (void *)xEndDeact},
    {"Reverse", (void *)xReverse},
    {"RevInvis", (void *)xReverseInvis},
    {"NotStoryMode", (void *)xNotStoryMode},
    {"NotFreeplay", (void *)xNotFreeplay},
    {"OutputOnly", (void *)xOutputOnly},
    {"Timer", (void *)xGizTimer},
    {"RandomTime", (void *)xGizRandomTime},
    {"NumRandomOutputs", (void *)xRand_NumOutputs},
    {"RandomOutputChance", (void *)xRand_OutputChance},
    {NULL, NULL},
};

char *g_unk00ed1e24[5] = {
    "ConnectionIn", "ConnectionOut", "Input", "Output", NULL,
};

struct Entry00ed2188 { // size 0x20
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
};

Entry00ed2188 g_unk00ed2188[5] = {
    {"Don't Save", 0, 0x10000000, 0, NULL, 0, 0, 0},
    {"Area as Cylinder", 0, 1, 0, NULL, 0, 0, 0},
    {"Ignore Wall Splines", 0, 1, 0, "Script Parameter 0 Set", 0, 2, 0},
    {"Script Parameter 1 Set", 0, 4, 0, "Script Parameter 2 Set", 0, 8, 0},
    {"Script Parameter 3 Set", 0, 16, 0, "Allow Spawn Off Graph", 0, 32, 0},
};

struct Entry00ed2248 { // size 0x40
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
    char *text20;      // 0x20
    u32 unk24;         // 0x24
    u32 unk28;         // 0x28
    u32 unk2c;         // 0x2c
    char *text30;      // 0x30
    u32 unk34;         // 0x34
    u32 unk38;         // 0x38
    u32 unk3c;         // 0x3c
};

Entry00ed2248 g_unk00ed2248[11] = {
    {"Area", 0, 1, 0, "Script", 0, 2, 0, NULL, 0, 0, 0, "Make Node", 0, 16, 0},
    {"Ignore CRC Check", 0, 64, 0, NULL, 0, 0, 0, "Block All Direct Regular Edges", 0, 1, 0, NULL, 0, 0, 0},
    {"Hide Locators", 0, 1, 0, "Highlight Locators", 0, 2, 0, "Race Track Style", 0, 4, 0, NULL, 0, 0, 0},
    {"Import and Process", 0, 3, 0, "Import Only", 0, 1, 0, "Ignore", 0, 0, 0, NULL, 0, 0, 0},
    {"Adjacent Nodes", 0, 0, 0, "All Reachable Nodes", 0, 1, 0, "All Unreachable Nodes", 0, 2, 0, NULL, 0, 0, 0},
    {"No", 0, 0, 0, "No, but keep quads.", 0, 1, 0, "Yes", 0, 2, 0, NULL, 0, 0, 0},
    {"Zone A", 0, 1, 0, "Zone B", 0, 2, 0, "Zone C", 0, 4, 0, "Zone D", 0, 8, 0},
    {"Zone E", 0, 16, 0, "Zone F", 0, 32, 0, "Zone G", 0, 64, 0, "Zone H", 0, 128, 0},
    {"Recovery Zone", 0, 256, 0, NULL, 0, 0, 0, "None", 0, 0, 0, "Zone A", 0, 1, 0},
    {"Zone B", 0, 2, 0, "Zone C", 0, 3, 0, "Zone D", 0, 4, 0, "Zone E", 0, 5, 0},
    {"Zone F", 0, 6, 0, "Zone G", 0, 7, 0, "Zone H", 0, 8, 0, "Recovery Zone", 0, 9, 0},
};

struct Entry00ed2540 { // size 0x30
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
    char *text20;      // 0x20
    u32 unk24;         // 0x24
    u32 unk28;         // 0x28
    u32 unk2c;         // 0x2c
};

Entry00ed2540 g_unk00ed2540[4] = {
    {"AABB", 0, 0, 0, "Sphere", 0, 1, 0, NULL, 0, 0, 0},
    {"No Polys", 0, 1, 0, "No Polys (Outside)", 0, 2, 0, "No Jump Links", 0, 4, 0},
    {"Block Regular Edges", 0, 64, 0, "Group Edges", 0, 8, 0, "Avoid Box", 0, 16, 0},
    {"Remove Un-connected Nodes", 0, 32, 0, "No auto-created links", 0, 128, 0, NULL, 0, 0, 0},
};

struct nufpcomjmp_sTcs_975710 { // size 0x8
    char *name;                 // 0x0
    void *fn04;                 // 0x4
};

nufpcomjmp_sTcs_975710 AIScriptCommands[9] = {
    {"STATE", (void *)xState},
    {"PARAM", (void *)xParam},
    {"CONST", (void *)xConst},
    {"CONDITIONMACRO", (void *)xConditionMacro},
    {"ACTIONMACRO", (void *)xActionMacro},
    {"REFERENCESCRIPT", (void *)xRefScript},
    {"DERIVEFROMSCRIPT", (void *)xDeriveFromScript},
    {"INCLUDE", (void *)xInclude},
    {NULL, NULL},
};

struct AICONDITIONDEFTcs_974b50 { // size 0xc
    char *name;                   // 0x0
    void *fn04;                   // 0x4
    void *fn08;                   // 0x8
};

AICONDITIONDEFTcs_974b50 api_aiconditiondefs[55] = {
    {"PreviousResult", NULL, NULL},
    {"AlwaysTrue", (void *)Condition_AlwaysTrue, (void *)Condition_AlwaysTrueInit},
    {"LocatorRange", (void *)Condition_LocatorRange, (void *)Condition_LocatorRangeInit},
    {"LocatorRangeXZ", (void *)Condition_LocatorRangeXZ, (void *)Condition_LocatorRangeInit},
    {"LocatorRangeY", (void *)Condition_LocatorRangeY, (void *)Condition_LocatorRangeInit},
    {"Timer", (void *)Condition_Timer, NULL},
    {"Random", (void *)Condition_Random, NULL},
    {"GotLocator", (void *)Condition_GotLocator, NULL},
    {"GotLocatorSet", (void *)Condition_GotLocatorSet, NULL},
    {"CurrentLocatorIs", (void *)Condition_CurrentLocatorIs, (void *)Condition_CurrentLocatorIsInit},
    {"InTriggerArea", (void *)Condition_InTriggerArea, (void *)Condition_InTriggerAreaInit},
    {"PlayerRange", (void *)Condition_PlayerRange, NULL},
    {"Player2Range", (void *)Condition_Player2Range, NULL},
    {"NearestPlayerRange", (void *)AIUnk_DistToObjPos, NULL},
    {"NearestPlayerXZRange", (void *)AIUnk_DistXZToObjPos, NULL},
    {"NearestPlayerYRange", (void *)FUN_00976a20, NULL},
    {"InLevelNode", (void *)AIUnk_IsIndexCurrent, (void *)Condition_InLevelNodeInit},
    {"PlayerInLevelNode", (void *)AIUnk_IsIndexCurrentPlayer, (void *)Condition_PlayerInLevelNodeInit},
    {"EitherPlayerInLevelNode", (void *)AIUnk_IsIndexCurrentEither, (void *)Condition_PlayerInLevelNodeInit},
    {"NodeRange", (void *)Condition_NodeRange, (void *)Condition_LevelNodeRangeInit},
    {"GotTriggerArea", (void *)Condition_GotTriggerArea, NULL},
    {"PlayerInTriggerArea", (void *)Condition_Player1InTriggerArea, (void *)Condition_PlayerInTriggerAreaInit},
    {"Player2InTriggerArea", (void *)Condition_Player2InTriggerArea, (void *)Condition_PlayerInTriggerAreaInit},
    {"EitherPlayerInTriggerArea", (void *)Condition_EitherPlayerInTriggerArea, (void *)Condition_PlayerInTriggerAreaInit},
    {"BaddyInTriggerArea", (void *)Condition_BaddyInTriggerArea, (void *)Condition_BaddyInTriggerAreaInit},
    {"GoodyInTriggerArea", (void *)Condition_GoodyInTriggerArea, (void *)Condition_GoodyInTriggerAreaInit},
    {"OpponentInTriggerArea", (void *)Condition_OpponentInTriggerArea, (void *)Condition_OpponentInTriggerAreaInit},
    {"GotOpponent", (void *)Condition_GotOpponent, NULL},
    {"OpponentIsAThreat", (void *)FUN_00976c80, NULL},
    {"OpponentOnSamePath", (void *)Condition_OpponentOnSamePath, NULL},
    {"OpponentRange", (void *)Condition_OpponentRange, NULL},
    {"NearestOpponentRange", (void *)Condition_NearestOpponentRange, NULL},
    {"YawToOpponent", (void *)Condition_YawToOpponent, NULL},
    {"OpponentBelow", (void *)Condition_OpponentBelow, NULL},
    {"OriginRange", (void *)Condition_OriginRange, NULL},
    {"OriginRangeXZ", (void *)Condition_OriginRangeXZ, NULL},
    {"OpponentToOrigin", (void *)Condition_OpponentToOrigin, NULL},
    {"PlayerToOrigin", (void *)Condition_PlayerToOrigin, NULL},
    {"OpponentToLocator", (void *)Condition_OpponentToLocator, (void *)Condition_OpponentToLocatorInit},
    {"OpponentToLocatorXZ", (void *)Condition_OpponentToLocatorXZ, (void *)Condition_OpponentToLocatorInit},
    {"OpponentToLocatorY", (void *)Condition_OpponentToLocatorY, (void *)Condition_OpponentToLocatorInit},
    {"PlayerToLocator", (void *)AIUnk_DistToTarget, (void *)Condition_PlayerToLocatorInit},
    {"NearestPlayerToLocator", (void *)AIUnk_DistToTargets, (void *)Condition_PlayerToLocatorInit},
    {"OnPath", (void *)Condition_OnPath, NULL},
    {"PlayerOnPath", (void *)Condition_PlayerOnPath, NULL},
    {"OpponentOnPath", (void *)Condition_OpponentOnPath, NULL},
    {"TimeOffPath", (void *)Condition_TimeOffPath, NULL},
    {"PathBlocked", (void *)Condition_PathBlocked, NULL},
    {"InterruptID", (void *)Condition_InterruptID, NULL},
    {"IAm", (void *)Condition_IAm, (void *)Condition_IAmInit},
    {"StuckTime", (void *)Condition_StuckTime, NULL},
    {"Param", (void *)Condition_Param, NULL},
    {"PlatformWii", (void *)FUN_00977110, NULL},
    {"APIMenuOnScreen", (void *)FUN_009cfae0, NULL},
    {NULL, NULL, NULL},
};

struct AIACTIONENTRY_s { // size 0xc
    char *name;          // 0x0
    void *fn04;          // 0x4
    u32 unk08;           // 0x8
};

AIACTIONENTRY_s ai_builtin_actions[62] = {
    {"Idle", (void *)Action_Idle, 0},
    {"SetState", (void *)Action_SetState, 0},
    {"ResetTimer", (void *)Action_ResetTimer, 0},
    {"RetreatFromNearestOpponent", (void *)Action_RetreatFromNearestOpponent, 0},
    {"RetreatFromOpponent", (void *)Action_RetreatFromOpponent, 0},
    {"MoveAwayFromPlayer", (void *)Action_MoveAwayFromPlayer, 0},
    {"MoveAwayFromPlayer2", (void *)Action_MoveAwayFromPlayer2, 0},
    {"SetCircleDirection", (void *)Action_SetCircleDirection, 0},
    {"Circle", (void *)Action_Circle, 0},
    {"CircleOpponent", (void *)Action_CircleOpponent, 0},
    {"CirclePlayer", (void *)Action_CirclePlayer, 0},
    {"FollowPlayer", (void *)Action_FollowPlayer, 0},
    {"MoveAwayFromOpponent", (void *)Action_MoveAwayFromOpponent, 0},
    {"FollowOpponent", (void *)Action_FollowOpponent, 0},
    {"FacePlayer", (void *)Action_FacePlayer, 0},
    {"FaceOpponent", (void *)Action_FaceOpponent, 0},
    {"FaceLocator", (void *)Action_FaceLocator, 0},
    {"IgnoreWallSplines", (void *)Action_IgnoreWallSplines, 0},
    {"CheckWallSplines", (void *)Action_CheckWallSplines, 0},
    {"NoTerrain", (void *)Action_NoTerrain, 0},
    {"FlatTerrain", (void *)Action_FlatTerrain, 0},
    {"ShadowTerrain", (void *)Action_ShadowTerrain, 0},
    {"DontUseShadowTerrain", (void *)Action_DontUseShadowTerrain, 0},
    {"DontPush", (void *)Action_DontPush, 0},
    {"CanSeeBehind", (void *)Action_CanSeeBehind, 0},
    {"RequiresLOS", (void *)Action_RequiresLOS, 0},
    {"SetFullPathSearch", (void *)Action_SetFullPathSearch, 0},
    {"SetViewDistance", (void *)FUN_009fff30, 0},
    {"SetMaxViewHeight", (void *)FUN_00a000b0, 0},
    {"SetMinViewHeight", (void *)FUN_009ffff0, 0},
    {"SetHearDistance", (void *)FUN_00a00170, 0},
    {"SetMoveRadius", (void *)Action_SetMoveRadius, 0},
    {"GoToNode", (void *)Action_GoToNode, 0},
    {"GoToNodeRandom", (void *)Action_GoToNodeRandom, 0},
    {"GoToOrigin", (void *)Action_GoToOrigin, 0},
    {"GoToLocator", (void *)Action_GoToLocator, 0},
    {"SetLocator", (void *)Action_SetLocator, 0},
    {"SetRespawnLocator", (void *)Action_SetRespawnLocator, 0},
    {"FollowPath", (void *)Action_FollowPath, 0},
    {"MoveAwayFromNode", (void *)Action_MoveAwayFromNode, 0},
    {"BlockPath", (void *)Action_BlockPath, 0},
    {"PathConnectionObstacle", (void *)Action_PathConnectionObstacle, 0},
    {"PathConnectionMaxLength", (void *)Action_PathConnectionMaxLength, 0},
    {"NoLosCheck", (void *)Action_NoLosCheck, 0},
    {"ResetToOrigin", (void *)Action_ResetToOrigin, 0},
    {"SetInterrupt", (void *)Action_SetInterrupt, 0},
    {"ClearInterrupt", (void *)Action_ClearInterrupt, 0},
    {"SetIgnoreAntinodes", (void *)Action_SetIgnoreAntinodes, 0},
    {"NoShadows", (void *)Action_NoShadows, 0},
    {"SetParam", (void *)Action_SetParam, 0},
    {"SetReturnToState", (void *)Action_SetReturnToState, 0},
    {"ReturnToState", (void *)Action_ReturnToState, 0},
    {"NotifyStateChange", (void *)Action_NotifyStateChange, 0},
    {"If", (void *)Action_If, 0},
    {"Else", (void *)Action_Else, 0},
    {"ElseIf", (void *)Action_ElseIf, 0},
    {"AndIf", (void *)Action_AndIf, 0},
    {"OrIf", (void *)Action_OrIf, 0},
    {"EndIf", (void *)Action_EndIf, 0},
    {"Label", (void *)FUN_009781c0, 0},
    {"GotoLabel", (void *)FUN_009781e0, 0},
    {NULL, NULL, 0},
};

struct Entry00ed2ce8 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ed2ce8 g_unk00ed2ce8[12] = {
    {"IfPlatform", (void *)fnIfPlatform}, {"BasePath", (void *)FUN_00a3ff10},   {"Default", (void *)FUN_00987e10},
    {"Audio", (void *)FUN_00987e50},      {"Sample", (void *)FUN_00a403f0},     {"Group", (void *)fnAudioGroup},
    {"Reverb", (void *)FUN_00987e60},     {"VolScale3D", (void *)FUN_009d6ff0}, {"BleedNear", (void *)FUN_009d7020},
    {"BleedFar", (void *)FUN_009d7050},   {"BleedMax", (void *)FUN_009d7080},   {NULL, NULL},
};

struct Entry00ed3018 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed3018 g_unk00ed3018[8] = {
    {"PC", 0, 16, 0},   {"X360", 0, 64, 0}, {"PS3", 0, 32, 0}, {"PSP", 0, 8, 0},
    {"WII", 0, 128, 0}, {"PS2", 0, 1, 0},   {"XBOX", 0, 2, 0}, {NULL, 0, 0, 0},
};

struct Entry00ed3098 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed3098 g_unk00ed3098[6] = {
    {"None", 0, 0, 0},          {"Ragdoll", 0, 1, 0}, {"Drive To Animation", 0, 2, 0},
    {"Drive To Pose", 0, 3, 0}, {"Freeze", 0, 4, 0},  {NULL, 0, 0, 0},
};

char *g_unk00ed3130[18] = {
    "as",     "_an3_pc.pak", "_an3_ps3.pak", "_an3_360.pak", "_an3_wii.pak", "_bsa.pak", "_cbs.pak", "_ran.pak",
    "PC AN3", "PS3 AN3",     "360 AN3",      "WII AN3",      "BSA",          "CBS",      "RAN",      "destroy project file",
    "PC AN3", NULL,
};

struct Entry00ed3180 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed3180 g_unk00ed3180[7] = {
    {"PS3 AN3", 0, 2, 0}, {"360 AN3", 0, 4, 0}, {"WII AN3", 0, 8, 0}, {"BSA", 0, 16, 0},
    {"CBS", 0, 32, 0},    {"RAN", 0, 64, 0},    {NULL, 0, 0, 0},
};

struct Entry00ed31f0 { // size 0x20
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
};

Entry00ed31f0 g_unk00ed31f0[6] = {
    {"X Axis", 0, 1, 0, "Y Axis", 0, 2, 0},   {"Z Axis", 0, 4, 0, NULL, 0, 0, 0}, {"None", 0, 1, 0, "XZ Axes", 0, 2, 0},
    {"Y Axis", 0, 4, 0, "XYZ Axes", 0, 6, 0}, {"At End", 0, 8, 0, NULL, 0, 0, 0}, {"None", 0, 1, 0, "Y Axes", 0, 2, 0},
};

struct Entry00ed32c0 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed32c0 g_unk00ed32c0[5] = {
    {"Monitor Only", 0, 1, 0}, {"Controller Only", 0, 2, 0}, {"Monitor and Controller", 0, 3, 0}, {"At Terrain Height", 0, 4, 0},
    {NULL, 0, 0, 0},
};

struct Entry00ed3310 { // size 0x20
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
};

Entry00ed3310 g_unk00ed3310[4] = {
    {"Track Locators", 0, 1, 0, "Spawn Upright", 0, 2, 0},
    {"At Terrain Height", 0, 4, 0, NULL, 0, 0, 0},
    {"Track Locators", 0, 1, 0, "Use Particle Rate (if not tracking)", 0, 2, 0},
    {"At Terrain Height", 0, 4, 0, NULL, 0, 0, 0},
};

struct Entry00ed3400 { // size 0x30
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
    u32 unk20;         // 0x20
    u32 unk24;         // 0x24
    u32 unk28;         // 0x28
    u32 unk2c;         // 0x2c
};

Entry00ed3400 g_unk00ed3400[4] = {
    {"Yes", 0, 1, 0, "No", 0, 0, 0, 0, 0, 0, 0},
    {"On", 0, 1, 0, "Off", 0, 0, 0, 0, 0, 0, 0},
    {"Open", 0, 1, 0, "Closed", 0, 0, 0, 0, 0, 0, 0},
    {"Left", 0, 0, 0, "Right", 0, 1, 0, 0, 0, 0, 0},
};

struct Entry00ed35f0 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed35f0 g_unk00ed35f0[7] = {
    {"10", 0, 1024, 0},   {"11", 0, 2048, 0},   {"12", 0, 0x1000, 0}, {"13", 0, 0x2000, 0},
    {"14", 0, 0x4000, 0}, {"15", 0, 0x8000, 0}, {NULL, 0, 0, 0},
};

struct Entry00ed3700 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed3700 g_unk00ed3700[13] = {
    {"10", 0, 1024, 0},     {"11", 0, 2048, 0},     {"12", 0, 0x1000, 0},   {"13", 0, 0x2000, 0},  {"14", 0, 0x4000, 0},
    {"15", 0, 0x8000, 0},   {"16", 0, 0x10000, 0},  {"17", 0, 0x20000, 0},  {"18", 0, 0x40000, 0}, {"19", 0, 0x80000, 0},
    {"20", 0, 0x100000, 0}, {"21", 0, 0x200000, 0}, {"22", 0, 0x400000, 0},
};

struct Entry00ed3910 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed3910 g_unk00ed3910[13] = {
    {"10", 0, 1024, 0},     {"11", 0, 2048, 0},     {"12", 0, 0x1000, 0},   {"13", 0, 0x2000, 0},  {"14", 0, 0x4000, 0},
    {"15", 0, 0x8000, 0},   {"16", 0, 0x10000, 0},  {"17", 0, 0x20000, 0},  {"18", 0, 0x40000, 0}, {"19", 0, 0x80000, 0},
    {"20", 0, 0x100000, 0}, {"21", 0, 0x200000, 0}, {"22", 0, 0x400000, 0},
};

struct Entry00ed3c90 { // size 0x30
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
    char *text20;      // 0x20
    u32 unk24;         // 0x24
    u32 unk28;         // 0x28
    u32 unk2c;         // 0x2c
};

Entry00ed3c90 g_unk00ed3c90[5] = {
    {"Active", 0, 1, 0, "Inactive", 0, 0, 0, NULL, 0, 0, 0},         {"Normal", 0, 0, 0, "Radial", 0, 6, 0, "Radial Rotor", 0, 7, 0},
    {"Spheroid", 0, 8, 0, "BounceY", 0, 9, 0, "BounceXZ", 0, 10, 0}, {"Improved Radial", 0, 11, 0, "Star Radial", 0, 12, 0, NULL, 0, 0, 0},
    {"Active", 0, 1, 0, "Inactive", 0, 0, 0, NULL, 0, 0, 0},
};

char *g_unk00ed3d80[19] = {
    "Position X", "Position Y", "Position Z", "Scale X", "Scale Y",  "Scale Z", "Rotation X", "Rotation Y", "Rotation Z", "Matrix",
    "Float",      "Int",        "Char",       "Short",   "Rotation", "Colour",  "Colour R",   "Colour G",   "Colour B",
};

char *g_unk00ed3e48[35] = {
    "none",
    "timelinepause",
    "init",
    "time",
    "timereset",
    "abouttoplay",
    "play",
    "pause",
    "resume",
    "reset",
    "finished",
    "inputup",
    "inputdown",
    "inputleft",
    "inputright",
    "inputselect",
    "inputstart",
    "inputa",
    "inputb",
    "inputx",
    "inputy",
    "timelinejump",
    "timelinelabel",
    "gotoevent",
    "gotoframe",
    "user",
    "gotopage",
    "setinputfocus",
    "gainedinputfocus",
    "timelineplayclip",
    "timelinesetvisibility",
    "timelineresume",
    "lostinputfocus",
    "pagedisplayfinished",
    NULL,
};

char *g_unk00ed3f60[43] = {
    "Position X",
    "Position Y",
    "Position Z",
    "Scale X",
    "Scale Y",
    "Scale Z",
    "Rotation X",
    "Rotation Y",
    "Rotation Z",
    "TopLeft U",
    "TopLeft V",
    "BottomRight U",
    "BottomRight V",
    "Colour R",
    "Colour G",
    "Colour B",
    "Colour A",
    "Ambient Light R",
    "Ambient Light G",
    "Ambient Light B",
    "Directional Light 1 R",
    "Directional Light 1 G",
    "Directional Light 1 B",
    "Directional Light 1 X",
    "Directional Light 1 Y",
    "Directional Light 1 Z",
    "Directional Light 2 R",
    "Directional Light 2 G",
    "Directional Light 2 B",
    "Directional Light 2 X",
    "Directional Light 2 Y",
    "Directional Light 2 Z",
    "Directional Light 3 R",
    "Directional Light 3 G",
    "Directional Light 3 B",
    "Directional Light 3 X",
    "Directional Light 3 Y",
    "Directional Light 3 Z",
    "Visible",
    "Volume",
    "FMVScaleX",
    "FMVScaleY",
    "Frame",
};

char *g_unk00ed4520[22] = {
    "DECAL_1P",    "DECAL_2P",        "DECAL_RYing", "DECAL_PART1",  "Decal_Centre", "TrebRock_decal",   "decal_crack", "decal_crack",
    "decal_crack", "decal_crack",     "decal_crack", "decal_crack",  "roadcracks",   "roadexplodamage",  "grasscracks", "grassexplodamage",
    "sandcracks",  "sandexplodamage", "tyretracks",  "ShadowCircle", "ShadowSquare", "LFootPrint_DECAL",
};

char *g_unk00ed4660[7] = {
    "English", "Fran??ais", "Deutsch", "Italiano", "Espa??ol", "Dansk", "Nederlands",
};

struct Entry00ed5b50 { // size 0x40
    char *name;        // 0x0
    u32 unk04;         // 0x4
    u32 unk08;         // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    u32 unk1c;         // 0x1c
    char *text20;      // 0x20
    u32 unk24;         // 0x24
    u32 unk28;         // 0x28
    u32 unk2c;         // 0x2c
    char *text30;      // 0x30
    u32 unk34;         // 0x34
    u32 unk38;         // 0x38
    u32 unk3c;         // 0x3c
};

Entry00ed5b50 g_unk00ed5b50[7] = {
    {"Directional", 0, 0, 0, "Point", 0, 1, 0, "Spot", 0, 2, 0, NULL, 0, 0, 0},
    {"Slices along view dir", 0, 0, 0, "Centered on character", 0, 1, 0, NULL, 0, 0, 0, "Automatic Spot Lights", 0, 2, 0},
    {"Cube map", 0, 3, 0, "Dual paraboloid", 0, 4, 0, NULL, 0, 0, 0, "Additive No Shadows", 0, 0, 0},
    {"Additive With Shadows", 0, 1, 0, "Modulative Shadows Only", 0, 2, 0, "Additive No Shadows (Low Quality)", 0, 3, 0, NULL, 0, 0, 0},
    {"Deferred", 0, 1, 0, "Forward", 0, 0, 0, NULL, 0, 0, 0, "Bloom", 0, 0, 0},
    {"Depth of Field", 0, 1, 0, "Exposure", 0, 2, 0, "Process Colour", 0, 3, 0, "SSAO", 0, 4, 0},
    {"LOTR Ring", 0, 5, 0, "Fog", 0, 6, 0, "Lens Filter", 0, 7, 0, "Acc Motion Blur", 0, 8, 0},
};

char *g_unk00ed5de4[12] = {
    "sock_cam_",  "sock_a_",     "sock_b_",    "sock_c_",       "sock_d_",       "sock_mid_",
    "sock_left_", "sock_right_", "sock_look_", "sock_lateral_", "sock_trackin_", "sock_limit_",
};

nufpcomjmp_s SockSys_ConfigKeywords[61] = {
    {"circuit", (void *)SockParCircuit},
    {"current_speed", (void *)Unk_009b8ad0},
    {"mid_range_inner", (void *)SockParMidRangeInner},
    {"mid_range_outer", (void *)SockParMidRangeOuter},
    {"mid_force_yscale", (void *)Unk_009b8b50},
    {"mid_force", (void *)SockParMidforce},
    {"mid_force_down", (void *)SockParMidForceDown},
    {"mid_force_yscale", (void *)Unk_009b8c10},
    {"cam_scale_lateral", (void *)SockParCamScaleLateral},
    {"cam_look_ratio", (void *)SockParCamLookRatio},
    {"cam_look_ratio_y", (void *)SockParCamLockRatioY},
    {"campos_seek", (void *)SockParCamPosSeek},
    {"camang_seek", (void *)SockParCamAngSeek},
    {"cam_segments_ahead", (void *)SockParCamSegAhead},
    {"cam_lateral_ratio", (void *)SockParCamLateralRatio},
    {"cam_vertical_ratio", (void *)Unk_009b8e10},
    {"cam_offset", (void *)SockParCamOffset},
    {"cam_x_offset", (void *)Unk_009b8e70},
    {"cam_y_offset", (void *)Unk_009b8e90},
    {"cam_z_offset", (void *)Unk_009b8eb0},
    {"cam_rail_offset", (void *)Unk_009b8ed0},
    {"cam_arena_offset", (void *)Unk_009b8ef0},
    {"offset_blend_ratio", (void *)SockParOffsetBlendRatio},
    {"offset_blend_x_ratio", (void *)Unk_009b8f50},
    {"offset_blend_y_ratio", (void *)Unk_009b8f70},
    {"offset_blend_z_ratio", (void *)Unk_009b8f90},
    {"cam_dist_to_target_xz", (void *)SockParCamDistToTargetXZ},
    {"cam_pullback_yref", (void *)SockParCamPullBackYRef},
    {"cam_offset_y_rail", (void *)FUN_009b8ff0},
    {"cam_dist_to_target", (void *)SockParCamDistToTarget},
    {"cam_dist_ratio", (void *)Unk_009b9020},
    {"ignore_socks", (void *)FUN_009b91e0},
    {"y_limits", (void *)SockParYLimits},
    {"turn_off", (void *)SockParTurnOff},
    {"name", (void *)SockParseName},
    {"move_angle", (void *)SockParMoveAngle},
    {"cam_behind_setting", (void *)SockParCamBehind},
    {"cam_blend_time", (void *)Unk_009b90f0},
    {"cam_1player_zoom", (void *)Unk_009b9110},
    {"cam_pullback_ratio", (void *)Unk_009b9130},
    {"cam_pullback_ratio_xz", (void *)SockParPullbackRatioXZ},
    {"cam_height_above_terrain", (void *)SockParCamHeightAboveTerrain},
    {"cam_shake", (void *)Unk_009b91a0},
    {"set_misc_1", (void *)SockParMisc1},
    {"set_misc_2", (void *)SockParMisc2},
    {"obj", (void *)SockParObj},
    {"blend", (void *)SockParBlend},
    {"CamCharCloseLift", (void *)Unk_009b9440},
    {"CamMinDist", (void *)SockCamATSTDIST},
    {"CamRangeOfEffect", (void *)Unk_009b9480},
    {"CamTiltAngChange", (void *)Unk_009b94a0},
    {"CamTiltAngRate", (void *)Unk_009b94c0},
    {"CamTiltDist", (void *)Unk_009b94e0},
    {"CamTiltHeight", (void *)SockCamATSTTILT},
    {"ManCam_MAX_X", (void *)SockCamATSTTILTRATE},
    {"ManCam_MAX_Y", (void *)Unk_009b9540},
    {"TerrainCamInActive", (void *)Unk_009b9560},
    {"MaxPoiCamBackoffDist", (void *)Unk_009b9460},
    {"CamCutPlayerReset", (void *)SockParCamCutPlayerReset},
    {"GAME", (void *)Unk_009b95f0},
    {NULL, NULL},
};

char *g_unk00ed6000[5] = {
    "Japanese", "Korean", "English", "American", "Deutsch",
};

char *g_unk00ed601c[14] = {
    "Italiano", "Nederlands", "Portuguese", "Dansk",   "Norwegian", "Swedish", "Finnish",
    "Greek",    "Czech",      "Polish",     "Russian", "Brazilian", "Chinese", "Hungarian",
};

char *g_unk00ed6078[32] = {
    "JPN",
    "KOR",
    "ENG",
    "USA",
    "GER",
    "FRC",
    "SPN",
    "ITA",
    "DUT",
    "POR",
    "DAN",
    "NOR",
    "SWE",
    "FIN",
    "GRE",
    "CZE",
    "POL",
    "RUS",
    "BRA",
    "CHI",
    "360",
    "PS3",
    "PS2",
    "WII",
    "PSP",
    "PC",
    "nxg\\nxgconv.exe",
    "nxg\\nxgconv.exe",
    "ps2\\ps2conv.exe",
    "ngc\\ngcconv.exe",
    "psp\\pspconv.exe",
    "nxg\\nxgconv.exe",
};

struct Entry00ed6108 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ed6108 g_unk00ed6108[33] = {
    {"Begin", (void *)FUN_009f2cf0},
    {"Particle", (void *)FUN_009c1b60},
    {"PART", (void *)FUN_009c1c90},
    {"SFX", (void *)FUN_009c1dd0},
    {"VFX", (void *)FUN_009f2d20},
    {"Wait", (void *)FUN_009c1990},
    {"WaitUntil", (void *)FUN_009c19b0},
    {"Move", (void *)FUN_009c19d0},
    {"MoveTo", (void *)FUN_009c1a20},
    {"Matrix", (void *)FUN_009c1a60},
    {"Param", (void *)FUN_009c1ee0},
    {"Special", (void *)FUN_009f2e20},
    {"Callback", (void *)FUN_009c2060},
    {"Flags", (void *)FUN_009c1b40},
    {"End", (void *)FUN_009f3170},
    {"BEAM_BEGIN", (void *)FUN_00a51aa0},
    {"BEAM_TYPE", (void *)FUN_009c21e0},
    {"BEAM_FADEOUT", (void *)FUN_009c2200},
    {"BEAM_MAXSECTIONLENGTH", (void *)FUN_009c2230},
    {"BEAM_MINSECTIONLENGTH", (void *)FUN_009c2260},
    {"BEAM_DEVIATION", (void *)FUN_009c2290},
    {"BEAM_DEVIATIONCAP", (void *)FUN_009c22c0},
    {"BEAM_STARTWIDTH", (void *)FUN_009c22f0},
    {"BEAM_ENDWIDTH", (void *)FUN_009c2320},
    {"BEAM_DRIFTTIMEMIN", (void *)FUN_009c2350},
    {"BEAM_DRIFTTIMEMAX", (void *)FUN_009c2380},
    {"BEAM_UNITSPERREPEATU", (void *)FUN_009c23b0},
    {"BEAM_MATERIALSPECIAL", (void *)FUN_00a51b50},
    {"BEAM_MINALPHA", (void *)FUN_009c23e0},
    {"BEAM_MAXALPHA", (void *)FUN_009c2410},
    {"BEAM_ALPHASEEKSPEED", (void *)FUN_009c2440},
    {"BEAM_END", (void *)FUN_009c2470},
    {NULL, NULL},
};

struct Entry00ed6210 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00ed6210 g_unk00ed6210[5] = {
    {"Begin_inst", (void *)FUN_00a51b80},
    {"VFX", (void *)FUN_009f3190},
    {"Matrix", (void *)FUN_009c2480},
    {"End_inst", (void *)FUN_009c2570},
    {NULL, NULL},
};

struct Entry00ed6c18 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed6c18 g_unk00ed6c18[41] = {
    {"viewProj", 7, -1, 20},
    {"SEMANTIC_MTXVIEWPROJECTION", 1, 0, 2},
    {"fog_params", 5, -1, 68},
    {"SEMANTIC_FOG_PARAMS", 1, 4, 1},
    {"vs_view", 7, -1, 19},
    {"SEMANTIC_MTXVIEW", 1, 5, 1},
    {"vs_viewInverseTranspose", 21, -1, 89},
    {"SEMANTIC_VIEWINVERSETRANSPOSE", 1, 5, 1},
    {"worldCamPos", 5, -1, 90},
    {"SEMANTIC_WORLDCAMPOS", 1, 9, 0},
    {"vs_projection_params", 5, -1, 69},
    {"SEMANTIC_PROJECTION_PARAMS", 1, 10, 1},
    {"vs_inverse_projection_xy", 5, -1, 143},
    {"SEMANTIC_INVERSE_PROJECTION_XY", 1, 54, 1},
    {"vs_frustum_params", 5, -1, 70},
    {"SEMANTIC_FRUSTUM_PARAMS", 1, 11, 1},
    {"ps2ShineMtx", 7, -1, 72},
    {"SEMANTIC_MTXSHINEPS2", 1, 13, 1},
    {"vs_screenSize", 5, -1, 63},
    {"SEMANTIC_SCREENSIZE", 1, 17, 1},
    {"uvOffset01", 5, -1, 65},
    {"SEMANTIC_UVOFFSET01", 1, 18, 0},
    {"vs_layer0_diffuse", 5, -1, 147},
    {"SEMANTIC_DIFFUSECOLOR0_VS", 0, 19, 0},
    {"bitangentFlip", 1, -1, 10},
    {"SEMANTIC_BINORMALFLIP", 0, 20, 0},
    {"dappleLimit", 1, -1, 81},
    {"SEMANTIC_DAPPLELIMIT", 0, 21, 0},
    {"vtf_kOffset", 1, -1, 109},
    {"SEMANTIC_KVTFOFFSET", 0, 22, 0},
    {"vtf_kHeight", 1, -1, 15},
    {"SEMANTIC_KVTFHEIGHT", 0, 23, 0},
    {"vs_incandescentGlow", 5, -1, 145},
    {"SEMANTIC_INCANDESCENTGLOW_VS", 1, 24, 0},
    {"vs_ambientColor", 5, -1, 146},
    {"SEMANTIC_AMBIENTCOLOR_VS", 1, 25, 0},
    {"uvOffset23", 5, -1, 66},
    {"SEMANTIC_UVOFFSET23", 0, 26, 0},
    {"fxAttributes", 5, -1, 79},
    {"SEMANTIC_FXATTRIBUTES", 0, 27, 0},
    {"wind_params", 5, -1, 87},
};

struct Entry00ed6ed8 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed6ed8 g_unk00ed6ed8[5] = {
    {"vs_lightParams", 5, 7, 3},           {"SEMANTIC_LIGHTPARAMS_VS", 1, 28, 2}, {"vs_lightColors", 5, 4, 34},
    {"SEMANTIC_LIGHTCOLORS_VS", 1, 28, 2}, {"vs_sceneAmbientColor", 5, -1, 144},
};

struct Entry00ed7578 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed7578 g_unk00ed7578[13] = {
    {"fs_projection_params", 5, -1, 69},
    {"SEMANTIC_PROJECTION_PARAMS", 1, 35620, 1},
    {"fs_inverse_projection_xy", 5, -1, 143},
    {"SEMANTIC_INVERSE_PROJECTION_XY", 1, 71, 1},
    {"fs_frustum_params", 5, -1, 70},
    {"SEMANTIC_FRUSTUM_PARAMS", 1, 37, 1},
    {"fs_viewportScaleBias", 5, -1, 121},
    {"SEMANTIC_VIEWPORT_SCALEBIAS", 1, 70, 0},
    {"envRotation", 6, -1, 107},
    {"SEMANTIC_MTXENVROTATION", 0, 35878, 0},
    {"layer0_diffuse", 5, -1, 52},
    {"SEMANTIC_DIFFUSECOLOR0", 0, -1, 0},
    {"incandescentGlow", 5, -1, 2},
};

struct Entry00ed7658 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00ed7658 g_unk00ed7658[82] = {
    {"layer1_diffuse", 5, -1, 53},
    {"SEMANTIC_DIFFUSECOLOR1", 0, -1, 0},
    {"specular_params", 5, -1, 13},
    {"SEMANTIC_SPECULAR_PARAMS", 0, -1, 0},
    {"fresnel_params", 5, -1, 120},
    {"SEMANTIC_FRESNEL_PARAMS", 0, -1, 0},
    {"surface_params", 5, -1, 11},
    {"SEMANTIC_SURFACE_PARAMS", 0, -1, 0},
    {"ambientColor", 5, -1, 0},
    {"SEMANTIC_AMBIENTCOLOR", 1, 15, 0},
    {"envmap_params", 5, -1, 14},
    {"SEMANTIC_ENVMAP_PARAMS", 0, -1, 0},
    {"surface_params2", 5, -1, 12},
    {"SEMANTIC_SURFACE_PARAMS2", 0, -1, 0},
    {"specular_specular", 4, -1, 58},
    {"SEMANTIC_SPECULARCOLOR", 0, -1, 0},
    {"layer2_diffuse", 5, -1, 54},
    {"SEMANTIC_DIFFUSECOLOR2", 0, -1, 0},
    {"layer3_diffuse", 5, -1, 55},
    {"SEMANTIC_DIFFUSECOLOR3", 0, -1, 0},
    {"diffenv_params", 5, -1, 91},
    {"SEMANTIC_DIFFENV_PARAMS", 0, -1, 0},
    {"refraction_color", 5, -1, 60},
    {"SEMANTIC_REFRACTCOLOR", 0, -1, 0},
    {"refraction_kIndex", 1, -1, 61},
    {"SEMANTIC_KREFRACTIVEINDEX", 0, -1, 0},
    {"lego_params", 5, -1, 71},
    {"SEMANTIC_LEGO_PARAMS", 0, -1, 0},
    {"specular2_specular", 4, -1, 59},
    {"SEMANTIC_SPECULARCOLOR2", 0, -1, 0},
    {"vtf_kNormal", 1, -1, 16},
    {"SEMANTIC_KVTFNORMAL", 0, -1, 0},
    {"carpaint_params", 5, -1, 83},
    {"SEMANTIC_CARPAINT_PARAMS", 0, -1, 0},
    {"brdf_params", 5, -1, 17},
    {"SEMANTIC_BRDF_PARAMS", 0, -1, 0},
    {"carpaint_tints", 5, 4, 84},
    {"SEMANTIC_CARPAINT_TINTS", 0, -1, 0},
    {"fractal_params", 5, -1, 92},
    {"SEMANTIC_FRACTAL_PARAMS", 0, -1, 0},
    {"layer_kOpacities", 5, -1, 56},
    {"SEMANTIC_KOPACITIES", 0, -1, 0},
    {"perm_sampler", 18, -1, 93},
    {"SEMANTIC_TEXTUREPERM", 0, -1, 0},
    {"permgrad_sampler", 18, -1, 94},
    {"SEMANTIC_TEXTUREPERMGRAD", 0, -1, 0},
    {"texAnimMap_sampler", 18, -1, 97},
    {"SEMANTIC_TEXTUREANIMMAP", 0, -1, 0},
    {"texAnimCurves_sampler", 18, -1, 98},
    {"SEMANTIC_TEXTUREANIMCURVES", 0, -1, 0},
    {"layer0_sampler", 18, -1, 37},
    {"SEMANTIC_TEXTUREDIFFUSEA", 0, -1, 0},
    {"layer1_sampler", 18, -1, 38},
    {"SEMANTIC_TEXTUREDIFFUSEB", 0, -1, 0},
    {"layer2_sampler", 18, -1, 39},
    {"SEMANTIC_TEXTUREDIFFUSEC", 0, -1, 0},
    {"layer3_sampler", 18, -1, 40},
    {"SEMANTIC_TEXTUREDIFFUSED", 0, -1, 0},
    {"specular_sampler", 18, -1, 41},
    {"SEMANTIC_TEXTURESPECULAR", 0, -1, 0},
    {"specular2_sampler", 18, -1, 42},
    {"SEMANTIC_TEXTURESPECULAR2", 0, -1, 0},
    {"surface_sampler", 18, -1, 43},
    {"SEMANTIC_TEXTUREBUMP", 0, -1, 0},
    {"surface2_sampler", 18, -1, 44},
    {"SEMANTIC_TEXTUREBUMP2", 0, -1, 0},
    {"detailSurface_sampler", 18, -1, 45},
    {"SEMANTIC_TEXTUREDETAILBUMP", 0, -1, 0},
    {"ps2_shinemap_sampler", 18, -1, 49},
    {"SEMANTIC_TEXTUREPS2SHINE", 0, -1, 0},
    {"vtfNormal_sampler", 18, -1, 50},
    {"SEMANTIC_TEXTUREVTFNORMAL", 0, -1, 0},
    {"backBuffer_sampler", 18, -1, 62},
    {"SEMANTIC_BACKBUFFER", 0, -1, 0},
    {"diffenvmap_samplerCube", 20, -1, 82},
    {"SEMANTIC_TEXTUREDIFFENVCUBE", 0, -1, 0},
    {"envmap_samplerCube", 20, -1, 47},
    {"SEMANTIC_TEXTUREENVCUBE", 0, -1, 0},
    {"stencil_sampler", 18, -1, 140},
    {"SEMANTIC_TEXTURESTENCIL", 0, -1, 0},
    {"colour_sampler", 18, -1, 141},
    {"SEMANTIC_TEXTURECOLOUR", 0, -1, 0},
};

char *g_unk00ed8610[7] = {
    "X360", "Ps3", "Ps2", "Wii", "Psp", "Pc", NULL,
};

char *g_unk00ed8630[22] = {
    "Japanese",  "Korean",  "English", "American", "German", "French", "Spanish", "Italian",   "Dutch",   "Portugese", "Danish",
    "Norwegian", "Swedish", "Finnish", "Greek",    "Czech",  "Polish", "Russian", "Brazilian", "Chinese", "Hungarian", NULL,
};

char *g_unk00ed9448[5] = {
    "Disabled", "Queued", "Enabled", "Unchanged", NULL,
};

char *g_unk00eda290[7] = {
    "10", "11", "12", "13", "14", "15", NULL,
};

char *g_unk00edb5f0[8] = {
    "Anim File Packed2", "BSA File Packed2", "Anim Ran File Packed2", "BSA Ran File Packed2",
    "Anim File Packed",  "BSA File Packed",  "Anim Ran File Packed",  "BSA Ran File Packed",
};

char *g_unk00edb614[5] = {
    "PlaySelected", "PingPongSelected", "PingPongSelectedSnapDesel", "UseLabelMarkers", NULL,
};

char *g_unk00edb838[8] = {
    "Anim File Packed2", "BSA File Packed2", "Anim Ran File Packed2", "BSA Ran File Packed2",
    "Anim File Packed",  "BSA File Packed",  "Anim Ran File Packed",  "BSA Ran File Packed",
};
