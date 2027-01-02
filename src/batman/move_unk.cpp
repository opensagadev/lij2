// from lb1 batman/move_unk.cpp

#include "../nu2api/numusic/sfx_id.h"
#include "../gameapi/addpart_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/playplane_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
// batman/move_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gameobject_unk.h"
#include "../gameapi/headtarget.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"

double g_unk00851018 = 0.5;
f32 ForceThrowGravity = -2.5f;
f32 ForceThrowSpeed = 5.0f;
f32 ForcePush_Speed = 2.5f;
f32 g_unk00941744 = 0.1f;
f32 g_unk00941748 = 1.2f;
f32 testlaser_sizew = 0.02f;
f32 testlaser_sizel = 0.1f;
f32 testlaser_sizewab = 0.01f;
f32 testlaser_endw = 0.1f;
f32 g_unk0094175c = 1.2f;
// The saber table: 16-byte records, also read from +2 (BladeTab) and +4.
extern i16 g_unk00941770[4][8];
f32 lightning_sizew[2] = {0.02f, 0.02f};
f32 lightning_sizel[2] = {0.1f, 0.1f};
f32 lightning_sizewab[2] = {0.01f, 0.01f};
f32 lightning_endw[2] = {0.1f, 0.1f};
i32 lightning_col[2] = {-8355776, -8355776};
f32 g_unk00942e10 = -0.25f;
f32 g_unk00942e14 = 0.2f;
f32 g_942e18 = 1.0f;
f32 g_unk00942e38 = 10.0f;
f32 g_unk00942e3c = 10.0f;
f32 g_942e40 = 1.0f;
f32 g_942e44 = 1.5f;
f32 g_942e48 = 0.95f;
f32 CombatReactionHorizontalScale = 2.0f;
f32 CombatReactionVerticalScale = 6.0f;
i32 g_unk00942e54 = 1;
f32 g_unk00942e58 = 0.2f;
f32 g_unk00942e5c = 0.1f;
f32 g_unk00942e60 = 4.0f;
f32 g_unk00942e64 = 3.0f;
static f32 ForcePushDuration = 0.8f;
static f32 ForcePushStrongDuration = 2.5f;
static f32 ForcePushMindTrickDuration = 0.4f;
static f32 ForceGlowRadiusMultiplier = 1.125f;
static f32 rocket_speed = 1.2f;
static f32 JumpAnimHoldTime = 0.1f;
f32 g_unk00942e94 = 4.0f;
u8 disorientAxis = 7;
f32 g_unk00942eac = 0.2f;
nuvec_s g_unk00943428 = {-0.2f};
i16 g_943438 = 180;
i32 g_94343c = 200;
f32 g_943440 = 20.0f;
f32 g_943444 = 10.0f;
static f32 rocket_lock_distance = 1.0f;
f32 g_unk0094344c = 0.5f;
f32 g_unk00943450 = 8.0f;
f32 g_unk00943454 = 0.2f;
f32 g_unk0094345c = -3.0f;
f32 g_unk009cb05c = 0.0f;
f32 g_unk009cb060 = 0.0f;
static f32 ForceBackRadius = 0.0f;
static f32 ForceBackRadius2 = 0.0f;
i32 g_9cb06c = 0;
f32 g_unk009cb070 = 0.0f;
nuvec_s poopos[2] = {0};
f32 g_unk009cb090 = 0.0f;
f32 g_unk009cb094 = 0.0f;
i32 testlaser_type = 0;
static GameObject_s *ForceBackObj = NULL;
static NUVEC *ForceBackPos = NULL;
static i32 ForceBackType = 0;
void (*g_unk009cb0a8)(GameObject_s *object) = 0;
i32 g_unk009cb0ac = 0;
i32 g_unk009cb0b0 = 0;
i32 lightning_type = 0;
f32 g_unk009cb0b8 = 0.0f;
// Vertical (gravity) velocity update for a game object, raw offsets only.
// static: the original stores it late, as VC8 does for a file-local global.
static f32 g_unk009cb0bc = 0.0f;
static i32 g_unk009cb0c0 = 0;
f32 g_unk009cb0cc = 0.0f;
i32 g_unk009cb0d4 = 0;
i32 g_unk009cb0d8 = 0;
static i32 ForcePush_Waft = 0;
i32 Unk009cb0e0 = 0;
i32 g_unk009cb0e4 = 0;
i32 Unk009cb0ec = 0;
u16 g_9cb118 = 0;

struct PART_s;
struct ANIMPACKET_s;
struct WORLDINFO_s;
struct bolt_s;
struct GAMEPAD_s;
struct GIZMOSYS_s;

static i16 NuASin(f32 sin);

struct nupad_s;
struct GameObject_s;
extern i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
// JOBJ-BEGIN
struct JPad;
struct JModelData;
struct JModel;
struct JGameChar;
struct JCharData;
struct SOCK_s;
struct SOCKSYS_s;
struct JWorld;
struct JNearest;
struct JBolt;
struct JForce;
struct JObj;

struct JCreature {
    u8 pad0[0xe4];
    u32 e4; // 0xe4
};

struct JTube {
    u8 pad0[0x28];
    f32 angle; // 0x28, degrees
    u8 pad2c[0x34 - 0x2c];
    f32 momentum_y; // 0x34
    u8 pad38[0x44 - 0x38];
    u8 flags; // 0x44
};

// A round zone that turns or pulls a vehicle.
struct JPull {
    nuvec_s position; // 0x00
    f32 radius;       // 0x0c
    f32 pull_scale;   // 0x10
    f32 turn_rate;    // 0x14
    u16 angle;        // 0x18
    u8 flags;         // 0x1a, bit 0: pull, bit 1: turn
};

struct JPad {
    u32 pad0[1];
    u32 buttons_held; // 0x4
    u32 pad8[8];
    f32 input_magnitude; // 0x28
    u32 pad2c[4];
    f32 waggle_magnitude; // 0x3c
    u32 pad40[5];
    nuvec_s *operator_data; // 0x54
};

struct JModelData {
    u32 pad0[26];
    void *anim68; // 0x68
    void *anim6c; // 0x6c
    void *anim70; // 0x70
    u32 pad74[36];
    void *anim104; // 0x104
    u32 pad108[7];
    void *anim124; // 0x124
};

struct JModel {
    u32 pad0[3];
    JModelData *model_data_b; // 0xc
    u32 pad10[1];
    void *poi[0x40]; // 0x14
};

struct JGameChar {
    u8 pad00[0xa4 - 0x0];
    f32 idle_speed;
    // 0xa4
    f32 tiptoe_speed;
    // 0xa8
    f32 walk_speed;
    // 0xac
    f32 run_speed;
    u8 padb4[0xc4 - 0xb4];
    // 0xc0
    f32 jump_duration;
    u8 padc8[0xcc - 0xc8];
    f32 second_jump_speed;
    u8 padd0[0xd8 - 0xd0];
    f32 velocity_seek_rate;
    u8 paddc[0x108 - 0xdc];
    f32 turn_rate;
    // 0x108
    f32 high_speed_turn_rate;
    // 0x10c
    f32 acceleration_time;
    // 0x110
    f32 deceleration_time;
    u8 pad118[0x130 - 0x118];
    f32 lean_factor;
    // 0x130
    f32 second_lean_factor;
    u8 pad138[0x148 - 0x138];
    // 0x144
    u32 flags_148;
    // 0x148
    u32 flags_14c;
    u8 pad150[0x17c - 0x150];
    f32 unknown_bc;
    // 0xbc
    f32 jump_speed;
    u8 pad184[0x204 - 0x184];
    u32 flags_13c;
    u8 pad208[0x210 - 0x208];
    u32 flags_144;
    i8 streak_joints[0x20][2]; // 0x1f8
};

struct JCharData {
    u8 pad00[0x4 - 0x0];
    u32 model_flags;
    u8 pad08[0x2c - 0x8];
    JGameChar *game_character;
    f32 collision_radius;
    u8 pad34[0x3c - 0x34];
    f32 model_scale; // 0x3c
};

struct JWorld {
    u32 pad0[2675];
    SOCKSYS_s *sock_sys; // 0x29cc
};

struct JNearest {
    JObj *owner; // 0x0
};

struct JBolt {
    u32 pad0[1];
    void *owner; // 0x4
    u32 pad8[32];
    nuvec_s position; // 0x88
    u32 pad94[6];
    nuvec_s direction; // 0xac
};

struct JForce {
    u32 pad0[4];
    nuvec_s file_position; // 0x10
    u32 pad1c[21];
    f32 horizontal_range; // 0x70
};

struct JObj {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model; // 0x50
    u8 pad_character_data[0x1f7c];
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e;
    u8 floor_surface; // 0x24f
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects; // 0x253
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870;
    i8 sock_index; // 0x871
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898;
    u8 pad899;
    u8 candidate_count; // 0x89a
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u32 pad97c[3];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u32 pad990[2];
    f32 context_duration; // 0x998
    u32 pad99c[3];
    JObj *force_target; // 0x9a8
    u32 blowup_target;  // 0x9ac
    u32 b9b0;           // 0x9b0
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9bc
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation; // 0x9d0
    u8 pad9d2;
    u8 pad9d3;
    u8 pad9d4;
    u8 turn_direction; // 0x9d5
    u8 pad9d6;
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da;
    u8 character_context; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de;
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags; // 0x9e4
    u32 pad9e8[96];
    u32 glow_pending; // 0xb68
    u32 padb6c[3];
    f32 glow_radius; // 0xb78
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind; // 0xb83
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 pad10e0[19];
    JPad *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObj *takeover_source; // 0x1158
    u32 pad115c[16];
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
    u32 pad11b0[2];
    u32 p11b8; // 0x11b8
    u32 pad11bc[3];
    f32 f11c8; // 0x11c8
    u32 pad11cc[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 pad125c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[35];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;          // 0x130c
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b;
    u8 b131c; // 0x131c
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket; // 0x1325
    u8 pad1326;
    u8 pad1327;
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e; // 0x132e
    u32 pad1330[4];
    f32 turn_seek; // 0x1340
    u32 pad1344[42];
    f32 run_speed_override; // 0x13ec
    u32 pad13f0[7];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u32 pad141c[1];
    u8 use_action; // 0x1420
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x1440
    u32 pad144c[68];
    f32 hover_height_override; // 0x155c
    u32 pad1560[15];
    u16 w159c; // 0x159c
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle; // 0x15aa
    u32 pad15ac[1];
    i16 id; // 0x15b0
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1;
    u8 movement_mode; // 0x15c2
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull; // 0x15fc
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1608
    u32 pad1614[11];
    u16 jump_anim; // 0x1640
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFsign(f32 f);
static i16 NuASin(f32 sin);

// JOBJ-END

static i16 Jumping_AcosFromSin(f32 s) {
    return 0x4000 - NuASin(s);
}

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static void NuVec4NormInline(f32 *out, f32 *v);
static f32 NuVecDotInline(f32 *a, f32 *b);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuVecMagInline(f32 *v);
static void NuMtxSetRotationXInline(f32 *m, i32 a);
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxRotateYInline(f32 *m, i32 a);
static void NuMtxRotateZInline(f32 *m, i32 a);

i16 DefinedLocators_FindIX(char *name);

struct __declspec(align(16)) NUVEC4 {
    f32 x, y, z, w;

    NUVEC4() {
    }

    NUVEC4(const nuvec_s &v);
    f32 Length() const;
    f32 Dot(const NUVEC4 &o) const;
    NUVEC4 operator-(const NUVEC4 &o) const;
    NUVEC4 operator*(f32 s) const;
    void NormaliseXYZ();
};

// NUVEC4's copy constructor, under the name batman/hub_unk.cpp gives it.
struct Vec4Rot_492b00 {
    f32 x, y, z, w;
    Vec4Rot_492b00 *Rot(const Vec4Rot_492b00 *o);
};

// Header inlines (out-of-line copies: 0x00492b00, 0x004a3570, 0x004a35b0,
// 0x004a35f0, 0x00492b50).
inline Vec4Rot_492b00 *Vec4Rot_492b00::Rot(const Vec4Rot_492b00 *o) {
    f32 a = o->y;
    f32 b = o->z;
    f32 c = o->w;
    x = o->x;
    y = a;
    z = b;
    w = c;
    return this;
}

inline NUVEC4::NUVEC4(const nuvec_s &v) {
    f32 vy = v.y;
    f32 vz = v.z;
    x = v.x;
    y = vy;
    z = vz;
    w = 1.0f;
}

inline f32 NUVEC4::Length() const {
    return NuFsqrt(x * x + y * y + z * z);
}

inline NUVEC4 NUVEC4::operator-(const NUVEC4 &o) const {
    NUVEC4 out;
    out.x = x - o.x;
    out.y = y - o.y;
    out.z = z - o.z;
    return out;
}

inline void NUVEC4::NormaliseXYZ() {
    NuVec4NormInline(&x, &x);
}

NUVEC4 NUVEC4::operator*(f32 s) const {
    NUVEC4 out;
    out.x = x * s;
    out.y = y * s;
    out.z = z * s;
    return out;
}

inline f32 NUVEC4::Dot(const NUVEC4 &o) const {
    return o.y * y + o.x * x + o.z * z;
}

struct ThisRet {
    void *Self();
};

void *ThisRet::Self() {
    return this;
}

inline NUVEC4 operator*(f32 s, const NUVEC4 &v) {
    NUVEC4 out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    return out;
}

static f32 InverseLerpFactor(f32 a, f32 b, f32 c) {
    if (b != c) {
        return (a - b) / (c - b);
    }
    if (c > 0.0f) {
        return a / c;
    }
    return 1.0f;
}

struct JumpLinkView {
    char pad0[0x17bc];
    i32 f1160;
    i32 f1164;
    i32 f1168;
    i32 f116c;
};

struct TurnView;
extern GameObject_s *Player[32];

struct AvgView {
    char pad0[0x1fc];
    u8 b1fc;
    char pad1fd[0x10d8 - 0x1fd];
    f32 f10d8;
};

struct JumpScaleInner {
    char pad0[0xa8];
    f32 fa8;
    f32 fac;
    f32 fb0;
};

struct JumpScaleMid {
    char pad0[0x24];
    JumpScaleInner *f24;
};

struct JumpScaleAux {
    char pad0[0x28];
    f32 f28;
};

struct JumpScalePlayer {
    char pad0[0x54];
    JumpScaleMid *f54;
    char pad58[0x112c - 0x58];
    JumpScaleAux *f112c;
};

struct Unk4b8690Inner {
    char pad0[0x11c];
    f32 f11c;
};

struct Unk4b8690Mid {
    char pad0[0x24];
    Unk4b8690Inner *f24;
};

struct Unk4b8690Obj {
    char pad0[0x54];
    Unk4b8690Mid *f54;
    char pad58[0x98c - 0x58];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9db - 0x99c];
    u8 b9db;
};

struct Unk4b8420Inner {
    char pad0[0x28];
    f32 f28;
};

struct Unk4b8420Mid {
    char pad0[0xc4];
    f32 fc4;
};

struct Unk4b8420Mid2 {
    char pad0[0x24];
    Unk4b8420Mid *f24;
};

struct Unk4b8420Obj {
    char pad0[0x54];
    Unk4b8420Mid2 *f54;
    u16 s58;
    u16 s5a;
    f32 f5c;
    char pad60[4];
    f32 f64;
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x17c - 0x74];
    f32 f17c;
    char pad180[0x1e0 - 0x180];
    f32 f1e0;
    char pad1e4[0x1fc - 0x1e4];
    u32 f1fc;
    char pad200[0x21c - 0x200];
    f32 f21c;
    char pad220[0x24d - 0x220];
    u8 b24d;
    char pad24e[0x8a8 - 0x24e];
    f32 f8a8;
    char pad8ac[4];
    f32 f8b0;
    char pad8b4[4];
    f32 f8b8;
    char pad8bc[0x98c - 0x8bc];
    f32 f98c;
    char pad990[0x9db - 0x990];
    u8 b9db;
    char pad9dc[0x112c - 0x9dc];
    Unk4b8420Inner *f112c;
    char pad1130[0x15c0 - 0x1130];
    u8 b15c0;
};

extern i32 VehicleArea;
extern nuvec_s v001;
extern i32 HIGHGAMEOBJECT;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void SetHeadTarget(struct HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5, f32 a6);
void SetWeaponIn(GameObject_s *object);
void PlayerItems_Consume(struct JObj *object, u8 amount);
JObj *ObjOpponent(JObj *object, f32 range, f32 extra_radius, i32 allow_untargeted, i32 mode, i32 player_filter);
JObj *FUN_004c0630(JObj *object, f32 range, i32 arc);
BlowupTarget_s *GizmoBlowUpOpponent(GameObject_s *game_object, f32 range, f32 extra_radius, f32 minimum_radius, i32 mode, i32 mask,
                                    i32 value, i32 require, i32 exclude, i32 no_sa8, i32 only);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);
extern i32 DAT_00965618;
extern i32 g_unk00aca8f8;
extern f32 g_unk00ac7384;

static i32 FUN_004b8420(JObj *object) {
    nuvec_s direction;
    f32 delta;
    f32 threshold;
    f32 delta_x;
    f32 delta_z;
    if (VehicleArea != 0 || (object->flags_1fc & 0x80) == 0 || object->character_context == 0x33) {
        return 0;
    }
    if (object->character_context == 0 && object->context_timer < object->character_data->game_character->jump_duration * 0.5) {
        return 0;
    }
    if (!(object->pad->input_magnitude > 0.0f) && object->velocity_x == 0.0f && object->velocity_z == 0.0f) {
        return 0;
    }
    if ((object->b24d & 2) != 0 || object->unknown_15c0 == 0) {
        return 0;
    }
    if (!(object->unknown_8b8 > NuSinApprox(0x8000)) || !(object->unknown_8b8 < NuSinApprox(0x6000))) {
        return 0;
    }
    delta = object->unknown_17c - object->unknown_21c;
    threshold = object->unknown_1e0 / (f64)0.21f;
    if (!(delta > threshold * (f64)0.035f)) {
        return 0;
    }
    if (object->pad->input_magnitude > 0.0f) {
        NuVecRotateY(&direction, &v001, object->facing_angle);
    } else {
        direction.x = object->velocity_x;
        direction.y = 0.0f;
        direction.z = object->velocity_z;
        NuVecNorm(&direction, &direction);
    }
    delta_x = object->unknown_8b0 - object->position.z;
    delta_z = object->unknown_8a8 - object->position.x;
    return delta_x * direction.z + delta_z * direction.x > 0.0;
}

f32 FUN_004b8690(Unk4b8690Obj *o);

struct Unk4c3920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern WORLDINFO_s *WORLD;
extern WORLDINFO_s *WORLD;
extern WORLDINFO_s *WORLD;
extern WORLDINFO_s *WORLD;

f32 FUN_004b87f0(GameObject_s *object);

extern i32 g_unk00aca584;

extern GameObject_s *player;
extern GameObject_s *player2;

static __inline f32 Unk4b8940Short(f32 a, f32 b) {
    f32 low = a - b;
    if (low < b) {
        return b - low;
    }
    return 0.0f;
}

struct Unk4b9810Obj {
    char pad0[0x58];
    u16 s58;
    u16 s5a;
    nuvec_s pos;
    nuvec_s vel;
    char pad74[0x246 - 0x74];
    u16 s246;
    char pad248[0x11e4 - 0x248];
    f32 f11e4;
    char pad11e8[0x1268 - 0x11e8];
    f32 f1268;
    char pad126c[0x1440 - 0x126c];
    nuvec_s dir;
};

extern nuvec_s v000;
void SeekVec(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate);

extern i16 g_unk00961a88;
extern i16 g_unk009618d0;
extern i32 g_unk00960498;
extern f32 g_unk00ac74f8;
extern f32 g_unk00ad0c04;
extern f32 g_unk00ad0c08;
extern f32 FRAMETIME;
void FUN_006302c0(char *obj, f32 *out);

struct Unk4b8c10Suit {
    u32 pad0[5];
    u32 flags; // 0x14
};

struct Unk426f80Obj;
i32 qrand(void);
i32 rtlDynamicEnable(i32 id, i32 enabled);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00426f80(Unk426f80Obj *obj);
f32 FUN_004b87f0(GameObject_s *object);
static i32 FUN_004b8420(JObj *object);
extern CHEAT_s g_unk00dfb180[74];
extern u32 g_unk00ec63c4;

struct Unk4b8eb0Bits {
    u32 low : 25;
    u32 airborne : 1;
    u32 high : 6;
};

static inline f32 JumpFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

struct Unk4b9a00Data {
    u8 pad0[0xb0];
    f32 fb0;
};

struct Unk4b9a00CharData {
    u8 pad0[0x24];
    Unk4b9a00Data *game_character; // 0x24
};

struct Unk4b9a00Obj {
    u8 pad0[0x54];
    Unk4b9a00CharData *data; // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s pos; // 0x80
    u8 pad8c[0x1414 - 0x8c];
    u32 flags; // 0x1414
    u8 pad1418[0x1440 - 0x1418];
    f32 f1440;
    f32 f1444;
};

extern TIMER g_unk00a95fa4;
i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal, nuvec_s *corrected_point, float normal_offset,
                    float *distance_out);

struct Unk4b9f70Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x1254 - 0x200];
    f32 f1254;
};

extern const f32 g_unk008510d4;

struct Inner4b9d10 {
    char pad0[0xb0];
    f32 fb0;
};

struct Mid4b9d10 {
    char pad0[0x24];
    Inner4b9d10 *f24;
};

struct Pad4b9d10 {
    u32 *pad;
};

struct Obj4b9d10 {
    char pad0[0x54];
    Mid4b9d10 *f54;
    char pad1[0x1e0 - 0x58];
    f32 f1e0;
    char pad2[0x1fc - 0x1e4];
    u8 f1fc;
    char pad3[0x24c - 0x1fd];
    u8 f24c;
    char pad4[0x8a8 - 0x24d];
    nuvec_s f8a8;
    nuvec_s f8b4;
    char pad5[0x9db - 0x8c0];
    u8 f9db;
    char pad6[0x112c - 0x9dc];
    u32 **f112c;
    char pad7[0x128c - 0x1130];
    f32 f128c;
    char pad8[0x1294 - 0x1290];
    f32 f1294;
    char pad9[0x15c0 - 0x1298];
    u8 f15c0;
};

extern TIMER g_unk00a95fa4;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);

struct Unk4ba060Lim {
    char pad0[0xa4];
    f32 fa4;
    char pada8[0xb0 - 0xa8];
    f32 fb0;
};

struct Unk4ba060Mid {
    char pad0[0x24];
    Unk4ba060Lim *p24;
};

struct Unk4ba060Obj {
    char pad0[0x54];
    Unk4ba060Mid *p54;
    char pad58[0x1fc - 0x58];
    u32 f1fc;
    char pad200[0x9db - 0x200];
    i8 b9db;
    char pad9dc[0x1325 - 0x9dc];
    char b1325;
    char pad1326[0x1414 - 0x1326];
    u32 f1414;
};
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
extern i32 g_unk00acb850;

static __inline bool Unk4ba060Lerps(JObj *obj) {
    if ((obj->flags_1fc & 0x80) == 0) {
        return true;
    }
    if (g_unk00acb850 != 0 && obj->in_narrow_socket == 0) {
        return true;
    }
    if ((obj->flags_1414 & 0x8000000) != 0) {
        return true;
    }
    return false;
}

f32 FUN_004ba060(GameObject_s *go, f32 x);

extern CHARCONTEXTINFO *CInfo;

JObj *g_unk009cf40c;
extern u16 id_HOVERGUNKER;
extern f32 g_unk009677f4;
extern i32 MiniCutCam;
struct GIZOBSTACLE_s;
extern GIZOBSTACLE_s *g_fa0[8];
struct GIZMO_s;
extern GIZMO_s *g_unk009ca180[12];
extern i32 g_unk009ca854;
struct AREADATA_s;
extern AREADATA_s *g_unk009ca8d8;
extern u32 g_unk00ec63c0;
extern i32 g_unk00960478;
extern i32 g_unk00960578;
extern i32 g_unk00960588;
extern i32 g_unk00aca588;

struct VehiclePadAnim {
    u8 pad0[0x18];
    u8 flags; // 0x18
};

struct VehiclePadObstacle {
    VehiclePadAnim *anim_set; // 0x00
    u8 pad4[0x1c - 0x04];
    nuvec_s position; // 0x1c
};

struct VehicleContextInfo {
    u8 pad0[8];
    u64 flags; // 0x08
};

struct VehicleSplines {
    u8 pad0[0x40];
    struct nugspline_s *outside; // 0x40
    struct nugspline_s *inside;  // 0x44
};

struct VehicleWorld {
    u8 pad0[0x120];
    i32 level_idx; // 0x120
    u8 pad124[0x12c - 0x124];
    LEVELDATA_s *current_level; // 0x12c
    void *area;                 // 0x130
    u8 pad134[0x29cc - 0x134];
    void *sock_sys; // 0x29cc
    u8 pad29d0[0x2b08 - 0x29d0];
    VehicleSplines *splines; // 0x2b08
};
struct Unk5e5a20Obj;
struct Unk_GameObject112c;
struct gameobject_s;
i32 FUN_005a2640(GameObject_s *obj_, SOCKSYS_s *system, i32 level_index);
i32 Techno_FindOperator(void *target, GAMEPAD_s **pad, GameObject_s **operator_object);
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 Unk_0065c500(char *obj);
f32 Unk_0065c5b0(JObj *object);
i32 FUN_0065cad0(JObj *object);
i32 FUN_005d0910(JObj *object);
void FUN_005f9e70(JObj *object, f32 *vec);
void FUN_006757a0(JObj *object, nuvec_s *out);
int FUN_005e5a20(Unk5e5a20Obj *o);
i32 FUN_005de070(WORLDINFO_s *w, GameObject_s *o);
i32 FUN_00419f90(GameObject_s *object);
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object);
i32 OutSideSplineArea(nuvec_s *position, nugspline_s *spline, nuvec_s *edge_end, nuvec_s *edge_start, i32 inside);

// Mac: class VuVec (16 bytes, 16-aligned), as far as it is used here.
struct __declspec(align(16)) VuVec {
    f32 x, y, z, w;

    VuVec() {
    }

    VuVec(const nuvec_s &v, f32 w) : x(v.x), y(v.y), z(v.z), w(w) {
    }

    VuVec(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
        w = 1.0f;
    }

    void Norm() {
        NuVecNorm((nuvec_s *)this, (nuvec_s *)this);
        w = 1.0f;
    }

    VuVec operator*(f32 s) const {
        return VuVec(x * s, y * s, z * s);
    }

    VuVec &operator=(const VuVec &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
};

#define VEHICLE_WORLD ((VehicleWorld *)WORLD)

#undef VEHICLE_WORLD

struct Unk4bc450Obj {
    char pad0[0x871];
    u8 b871;
    char pad872[0x894 - 0x872];
    u16 s894;
    u16 s896;
    char pad898[0x10dc - 0x898];
    f32 f10dc;
    char pad10e0[0x1440 - 0x10e0];
    nuvec_s pos;
};

static inline void Unk4bc450Set(nuvec_s *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

struct Unk4bc530Obj {
    char pad0[0x68];
    nuvec_s v68;
    char pad74[0x246 - 0x74];
    u16 s246;
    char pad248[0x480 - 0x248];
    u32 f480;
    char pad484[0x871 - 0x484];
    i8 b871;
    char pad872[0x894 - 0x872];
    u16 s894;
    u16 s896;
    char pad898[0x10d8 - 0x898];
    f32 f10d8;
    char pad10dc[0x10e0 - 0x10dc];
    f32 f10e0;
    char pad10e4[0x13e0 - 0x10e4];
    f32 f13e0;
    char pad13e4[0x1414 - 0x13e4];
    u32 f1414;
    char pad1418[0x1440 - 0x1418];
    nuvec_s pos;
};

struct Unk4bc530Ent {
    char pad0[0x70];
    f32 f70;
    char pad74[0x184 - 0x74];
};

struct Unk4bc530Tab {
    Unk4bc530Ent *ents;
};

struct Unk4bc530World {
    char pad0[0x29cc];
    Unk4bc530Tab *p29cc;
};

struct Unk5e5a20Obj;
int FUN_005e5a20(Unk5e5a20Obj *o);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);
void NuMtxGetEulerXYZ(numtx_s *matrix, i32 *x, i32 *y, i32 *z);
i32 FUN_005de070(WORLDINFO_s *w, GameObject_s *o);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
f32 SeekValF(f32 current, f32 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern f32 FRAMETIME;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;

void FUN_004bc680(GameObject_s *go);

void FUN_0062fd70(char *obj);
void Torpedo_UpdateJobbies(struct GameObject_s *obj);
void Tag_Check(GameObject_s *obj);
static i16 Jumping_AcosFromSin(f32 s);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void APIObjectVelocities(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
extern NUVEC4 g_unk00942ed0;
extern f32 FRAMETIME;

#define OF(T, off) (*(T *)(o + (off)))

#undef OF

struct JumpSlotTab {
    char pad0[0x14];
    i32 slots[20];
};

struct JumpLinkA {
    char pad0[0x50];
    JumpSlotTab *tab;
    char pad54[0x1160 - 0x54];
    void *link;
    i32 state;
    i32 f1168;
};

struct JumpLinkB {
    char pad0[0x58];
    i16 s58;
    char pad5a[0x80 - 0x5a];
    nuvec_s pos80;
    char pad8c[0x246 - 0x8c];
    i16 s246;
    char pad248[0xb98 - 0x248];
    char mtx[0x1160 - 0xb98];
    void *link;
    i32 state;
    i32 f1168;
    i32 f116c;
    nuvec_s v1170;
    char pad117c[0x15b0 - 0x117c];
    i16 s15b0;
};

extern i16 id_WRECKINGBALLARM;

struct V3I {
    i32 x, y, z;
};

struct SetupView {
    char pad0[0x5c];
    V3I pos;
    char pad68[0x958 - 0x68];
    V3I v958;
    char pad964[0x9d9 - 0x964];
    u8 b9d9;
    char pad9da;
    u8 b9db;
    char pad9dc[0x1608 - 0x9dc];
    V3I v1608;
};

void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

struct SfxView {
    char pad0[0x80];
    f32 pos[3];
    char pad8c[0x98c - 0x8c];
    f32 f98c;
    f32 f990;
    char pad994[0x998 - 0x994];
    f32 f998;
    char pad99c[0x9d0 - 0x99c];
    i16 s9d0;
    char pad9d2[0x9db - 0x9d2];
    u8 b9db;
    char pad9dc[0x162c - 0x9dc];
    i16 s162c;
};

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);

struct gameobject_s;
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object);
i32 FUN_00419f90(GameObject_s *object);
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
void Hint_SetComplete(i32 id);
u16 GamePad_InputAngle(struct GameObject_s *object, struct GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);
f32 SeekValF(f32 current, f32 target, f32 rate);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern i32 g_unk00960e60;

struct Unk4bd420Bits {
    u32 bits0 : 9;
    u32 bit9 : 1;
    u32 bits10 : 22;
};

void NuMtxPreRotateZ(numtx_s *m, i32 a);

struct TurnView {
    char pad0[0x246];
    u16 u246;
    char pad248[0x9db - 0x248];
    u8 b9db;
    char pad9dc[0x112c - 0x9dc];
    f32 *p112c;
    char pad1130[0x1310 - 0x1130];
    u32 f1310;
};

i32 RotDiff(u16 current, u16 target);

struct nugspline_s;
i32 UnderPlayerControl(GameObject_s *object);

struct TurnAreaSplines {
    char pad0[0x40];
    nugspline_s *outside; // 0x40
    nugspline_s *inside;  // 0x44
};

struct TurnWorldView {
    char pad0[0x2b08];
    TurnAreaSplines *splines; // 0x2b08
};

i32 OutSideSplineArea(nuvec_s *position, nugspline_s *spline, nuvec_s *edge_end, nuvec_s *edge_start, i32 inside);
struct Obj631c70;
void FUN_00631c70(Obj631c70 *obj);
struct Obj0065c530;
i32 Unk_0065c500(char *obj);
void FUN_0065c530(Obj0065c530 *obj);
extern i32 g_unk00acd80c;

struct JHeld {
    u32 pad0[5];
    u32 flags_14; // 0x14
};

f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unk4be500Obj {
    char pad0[0x9db];
    i8 b9db;
    char pad9dc[0x112c - 0x9dc];
    f32 **p112c;
    char pad1130[0x1258 - 0x1130];
    f32 f1258;
    char pad125c[0x1314 - 0x125c];
    u8 b1314[4];
};

extern f32 FRAMETIME;
f32 FUN_004b87f0(GameObject_s *object);

extern f32 FRAMETIME;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimDuration(i32, i32, f32, f32, i32);
extern GameObject_s *PlayerIdToGameObj(i32 id);
extern i32 Cheat_IsOn(CHEAT_s *cheat);
extern void Arcade_Kill(i32 player_index, i32 killed_player);
extern i32 ReleaseHearts(void);
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
extern int GizmoBlowUp_Hit(GameObject_s *p, nuvec_s *pos, i32 a, f32 r, nuvec_s *lo, nuvec_s *hi, bolt_s *b, i32 c, unsigned char *d);
extern void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel, f32 f1, i32 d, f32 f2, f32 f3, GameObject_s *obj, i32 e,
                       i32 f);
extern i32 BonusArea;
extern i32 Arcade;
struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;

struct Unk4be910Config {
    i32 pad0;
    u8 flags; // 0x4
};

struct Unk4be910Model {
    i32 pad0[2];
    Unk4be910Config **animation_configs; // 0x8
    void **model_data_b;                 // 0xc
};

struct Unk4be910GameChar {
    char pad0[0x1d8];
    u16 coin_value; // 0x1d8
};

struct Unk4be910CharData {
    char pad0[0x24];
    Unk4be910GameChar *game_character; // 0x24
};

struct Unk4be910Obj {
    char pad0[0x8];
    char anim_packet[0x48];            // 0x8
    Unk4be910Model *character_model;   // 0x50
    Unk4be910CharData *character_data; // 0x54
    char pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    char pad1e0[0x24c - 0x1e0];
    i8 player_index; // 0x24c
    i8 ground_flags; // 0x24d
    char pad24e[0x988 - 0x24e];
    f32 context_hover_target_y; // 0x988
    f32 context_timer;          // 0x98c
    char pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    char pad99c[0x9d0 - 0x99c];
    i16 context_animation; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    char pad9dc[0x9e2 - 0x9dc];
    i8 hit_variant; // 0x9e2
    char pad9e3[0x1290 - 0x9e3];
    f32 reset_velocity_y; // 0x1290
    char pad1294[0x1310 - 0x1294];
    u32 flags_1310; // 0x1310
    char pad1314[0x1564 - 0x1314];
    f32 terrain_impact_speed; // 0x1564
    char pad1568[0x15b0 - 0x1568];
    i16 id; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1[0x162c - 0x15c1];
    i16 w162c; // 0x162c
};

void FUN_004be910(GameObject_s *obj);

struct Unk004bf280Ref {
    char pad0[0x24];
    struct Unk004bf280Ext *ext;
};

struct Unk004bf280Ext {
    char pad0[0x13c];
    u32 f13c;
};
struct Obj005dfb50;

struct Unk004bf280View {
    char pad0[0x54];
    Unk004bf280Ref *p54;
    char pad58[0x24c - 0x58];
    u8 b24c;
    char pad24d[0x9db - 0x24d];
    signed char b9db;
    char pad9dc[0x140c - 0x9dc];
    u32 f140c;
};
struct Unk0042f410Obj;
i32 FUN_0042f410(Unk0042f410Obj *o);
i32 CannotKill(struct Obj005dfb50 *obj);

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

extern CHARCONTEXTINFO *CInfo;

struct Unk4bf140Lim {
    char pad0[0x13c];
    u32 f13c;
    char pad140[4];
    u32 f144;
};

struct Unk4bf140Mid {
    char pad0[4];
    u8 f4;
    char pad5[0x24 - 5];
    Unk4bf140Lim *p24;
};

struct Unk4bf140Obj {
    char pad0[0x50];
    char *p50;
    Unk4bf140Mid *p54;
    char pad58[0x1fc - 0x58];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    u8 b24c;
    u8 b24d;
    char pad24e[0x257 - 0x24e];
    u8 b257;
    char pad258[0x9db - 0x258];
    u8 b9db;
    char pad9dc[0x140c - 0x9dc];
    u32 f140c;
};

struct HINT_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;

struct Unk4bee60Msg {
    u8 pad0[0x28];
    f32 value; // 0x28
};

extern GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *message);
extern GIZAIMESSAGESYS_s *gizaimessagesys;

struct Unk4bee60Held {
    u8 pad0[0x257];
    u8 dead; // 0x257
};

struct Unk4bee60Sub {
    u8 pad0[0xe4];
    Unk4bee60Held *held; // 0xe4
};

struct Unk4bee60Data {
    u8 pad0[0x148];
    u32 f148;
    u8 pad14c[0x22b - 0x14c];
    u8 b22b;
};

struct Unk4bee60CharData {
    u8 pad0[0x24];
    Unk4bee60Data *game_character; // 0x24
};

struct Unk4bee60Obj {
    u8 pad0[4];
    Unk4bee60Sub *p4; // 0x04
    u8 pad8[0x54 - 8];
    Unk4bee60CharData *data; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x374 - 0x200];
    void *ai_opponent; // 0x374
    u8 pad378[0x15b0 - 0x378];
    i16 id; // 0x15b0
};

extern i16 id_MRFREEZE;
extern u32 g_unk009c61d4;

extern i32 g_unk00aca58c;

static __forceinline Unk4bee60Obj *Unk4bee60FindById(i16 id) {
    if ((JObj *)Player[0] != 0 && ((Unk4bee60Obj *)(JObj *)Player[0])->id == id) {
        return (Unk4bee60Obj *)(JObj *)Player[0];
    }
    if (Player[1] != 0 && ((Unk4bee60Obj *)Player[1])->id == id) {
        return (Unk4bee60Obj *)Player[1];
    }
    return 0;
}

static __forceinline Unk4bee60Obj *Unk4bee60FindByFlag(u32 mask) {
    if ((JObj *)Player[0] != 0 && (((Unk4bee60Obj *)(JObj *)Player[0])->data->game_character->f148 & mask)) {
        return (Unk4bee60Obj *)(JObj *)Player[0];
    }
    if (Player[1] != 0 && (((Unk4bee60Obj *)Player[1])->data->game_character->f148 & mask)) {
        return (Unk4bee60Obj *)Player[1];
    }
    return 0;
}

// from saga-pc legogame/move.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
#include <float.h>
struct gameobject_sTcs;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
#define APIOBJECT_LOOP_TURN 0x4
#define CHARACTER_CONTEXT_LAUNCH 44
#define CHARACTER_CONTEXT_LOOP 54
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKETTcs {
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

    u8 padb4[0x3b];
    u8 context_phase; // 0xef
    u8 padf0;
    i8 character_context; // 0xf1
    u8 padf2[0x6];

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x0f8
            i8 context_variant_bits; // 0x0f9
            u8 jump_flags;           // 0x0fa
            u8 unknown_7bf[0x1];     // 0x0fb
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x0f8:0
            u32 r2q5_zapped : 1;          // 0x0f8:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x0f8:9
            u32 teleport_reverse : 1;     // 0x0f8:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x0f8:11
            u32 context_invulnerable : 1; // 0x0f8:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x0f8:18
        };
    }; // 0x0f8

    u8 padfc[0x4e4];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x178];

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

    union { // size 0x4
        u32 flags_e24;

        struct {                                                                            // size 0x4
            u32 : 3;                                                                        // 0x760:0
            u32 origin_hold : 1; /* tightrope: hold position taken from the model origin */ // 0x760:3
            u32 : 12;                                                                       // 0x760:4
            u32 hit_side : 3; /* 3 = hit from behind, 4 = from the front */                 // 0x760:16
            u32 : 13;                                                                       // 0x760:19
        };

        struct {                      // size 0x4
            u32 : 3;                  // 0x760:0
            u32 locators_updated : 1; // 0x760:3 (DrawGameObjects: the drawn model's locators are current)
        };
    }; // 0x760

    u8 pad764[0x24];
} PLAYERPACKETTcs;

typedef struct gameobject_sTcs {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x28];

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

    u8 pad50[0x14];
    u16 movement_angle; // 0x64
    u8 pad66[0x6da];
    PLAYERPACKETTcs player; // 0x740
    u8 padec8[0xe2c];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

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

    u8 pad1d00[0x23c];
    NUVEC ai_update_position; // 0x1f3c
} GAMEOBJECTTcs;

typedef void (*Player_ClearContext_fn)(GAMEOBJECTTcs *, i32);
void FUN_007afbd0(void *, int);
typedef void (*FUN_007afbd0_fn_576430)(PLAYERPACKETTcs *);
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKETTcs;

typedef struct GAMEPAD {
    u8 pad00[0x26];
    u16 input_angle; // 0x26
    u8 pad28[0x14];
    f32 waggle_magnitude; // 0x3c
    u8 pad40[0x1a];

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

void StartLaunch(struct GameObject_s *);

void IsTurnRequested(GAMEOBJECTTcs *object, u16 input_angle, i32 *turn, i32 finish_turn) {
    if (object == ((struct gameobject_sTcs **)&Player)[0] || object == ((struct gameobject_sTcs **)&Player)[1]) {
        f32 waggle = object->player.pad->waggle_magnitude;
        f32 magnitude;
        *(u32 *)&magnitude = *(u32 *)&waggle & 0x7fffffff;
        if (magnitude > 0.25f) {
            return;
        }
    }
    if (abs(RotDiff(object->movement_angle, input_angle)) < 0x71c7) {
        return;
    }
    *turn = 1;
    if (object->player.character_context == CHARACTER_CONTEXT_LOOP) {
        if (!finish_turn) {
            *turn = 0;
        }
        object->player.flags_e24 |= APIOBJECT_LOOP_TURN;
    }
}

void StartLaunch(struct GameObject_s *object_) {
    GAMEOBJECTTcs *object = (GAMEOBJECTTcs *)object_;
    if (object->player.character_context == CHARACTER_CONTEXT_LAUNCH) {
        return;
    }
    ((Player_ClearContext_fn)Player_ClearContext)(object, 1);
    ((FUN_007afbd0_fn_576430)FUN_007afbd0)(&object->player);
    object->player.character_context = CHARACTER_CONTEXT_LAUNCH;
    object->player.context_phase = 0;
    object->ai_update_position = object->player.launch_origin = object->position;
}

static i32 Unk_004bf280(GameObject_s *go, GameObject_s *owner) {
    JObj *target = (JObj *)go;
    i8 context;
    u32 flags;
    if (!FUN_0042f410((Unk0042f410Obj *)target) || (owner != NULL && go == owner) || target->player_index != 0xff ||
        (target->flags_140c & 0x80000000) != 0 || CannotKill((Obj005dfb50 *)target) != 0) {
        return 0;
    }
    flags = target->character_data->game_character->flags_13c;
    if ((flags & 0x40) != 0) {
        return 0;
    }
    context = target->character_context;
    if (context == 0x3c || context == 0xf || context == 0x68 || context == 0x47 || context == 0x46 || context == 0x6b || context == 0x6c) {
        return 0;
    }
    return (flags & 0x8000) == 0;
}

struct Unk43d5b0;
struct Unk_GameObject112c;
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void FUN_0043d5b0(Unk43d5b0 *p);
i32 Techno_FindOperator(void *target, GAMEPAD_s **pad, GameObject_s **operator_object);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void PlaySfx(char *name, struct nuvec_s *position);
void GameCam_HitJudder(void);
i32 qrand(void);
extern i32 g_unk00aca580;
extern f32 Unk009612e4;
extern GameObject_s *Obj;

struct Unk4bf8c0Obj {
    char pad0[0x9a8];
    void *f9a8;
    char pad1[0x9db - 0x9ac];
    u8 b9db;
    char pad2[0x1310 - 0x9dc];
    u32 f1310;
};

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

struct Unk4bfe50Cls {
    char pad0[0x138];
    i32 f138;
};

struct Unk4bfe50Mid {
    char pad0[0xc];
    Unk4bfe50Cls *p0c;
};

struct Unk4bfe50Obj {
    char pad0[0x50];
    Unk4bfe50Mid *p50;
    char pad1[0x98c - 0x54];
    f32 f98c;
    char pad2[0x9a8 - 0x990];
    void *f9a8;
    char pad3[0x9d0 - 0x9ac];
    i16 s9d0;
    char pad4[0x9db - 0x9d2];
    u8 b9db;
    char pad5[0x9e4 - 0x9dc];
    u32 f9e4;
    char pad6[0x1310 - 0x9e8];
    u32 f1310;
    char pad7[0x15b0 - 0x1314];
    i16 s15b0;
};

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern f32 FRAMETIME;

extern i32 g_unk00ac7454;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b, i32 c, i32 d);

extern i32 g_unk00965610;

f32 PushingTowardsAngle(u16 input_angle, u16 direction);
i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type);
u32 FUN_0062f2e0(i32 idx, u32 mask);
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_);

JObj *ObjOpponent(JObj *object, f32 range, f32 extra_radius, i32 allow_untargeted, i32 mode, i32 player_filter);

JObj *FUN_004c0630(JObj *object, f32 range, i32 arc);

static void FUN_004c0be0(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != 0xff) {
        return;
    }
    if ((object->character_data->model_flags & 0x2000) != 0) {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 1, 0);
    } else {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 2, 0);
    }
    object->b1328 = (u8)bolt_id;
    object->b131a = (u8)flags;
    object->flags_140c |= 0x8000;
    if (bolt != NULL) {
        object->b1329 = ((u8 *)bolt)[0xfe];
    }
    if (object->character_data->game_character->flags_148 & 0x4000) {
        SetWeaponIn((GameObject_s *)object);
    }
    PlayerItems_Consume(object, 1);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_jumping_unk(f32 *v, f32 a, i32 i) {
    v[2] = NuFabs(a);
    v[5] = NuFsign(a);
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Copy(v + 4, v);
    NuVec4Set(v, a, a, a, a);
    NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_jumping_unk(f32 *v, f32 a, i32 i) {
    v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00575730(f32 *v) {
    NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_005757b0(f32 *v) {
    v[12] = NuVecDotInline(v, v + 4);
}

struct JumpAnimData {
    u8 pad00[0x180 - 0x0];
    f32 jump_speed;
    u8 pad184[0x332 - 0x184];
    u8 mode;
};

struct JumpAnim {
    u8 pad00[0x2c - 0x0];
    JumpAnimData *data;
};

struct JumpObj {
    u8 pad00[0x854 - 0x0];
    i16 state;
    u8 pad856[0x184c - 0x856];
    f32 timer;
    u8 pad1850[0x1a50 - 0x1850];
    u8 jumping;
    u8 pad1a54[0x1fd0 - 0x1a54];
    JumpAnim *anim;
    u8 pad1fd4[0x1fdc - 0x1fd4];
    f32 speed;
};

void PlayJumpSfx(GameObject_s *object_, i32 type);
void FastWeaponOut(GameObject_s *object, i32 force_sound);

struct Unk4c0dc0View {
    char pad0[0x988];
    f32 f988;
    char pad98c[0x9db - 0x98c];
    u8 b9db;
};

struct Unk4c0de0Slots {
    u32 pad0[5];
    u32 slots[1]; // 0x14
};

struct Unk4c0de0Slot {
    nuvec_s pos;
    u32 pad[13];
};

struct Unk4c0de0Obj {
    char pad0[0x50];
    Unk4c0de0Slots *p50;
    JCharData *character_data; // 0x54
    char pad58[0x259 - 0x58];
    u8 b259;
    char pad25a[0x9d2 - 0x25a];
    i16 s9d2;
    char pad9d4[0x9db - 0x9d4];
    u8 b9db;
    char pad9dc[0xbc8 - 0x9dc];
    Unk4c0de0Slot slot_bc8[1];
};

struct Unk4c0de0Add {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity; // 0x08
    void *object;      // 0x0c
    u32 pad10;
    f32 f14;
    f32 f18;
    f32 gravity; // 0x1c
    u32 pad20;
    void *special; // 0x24
    i32 slot;      // 0x28
    u32 flags;     // 0x2c
    u32 pad30[4];
    void *collide; // 0x40
    u32 pad44[(0x9c - 0x44) / 4];
    f32 time_step; // 0x9c
    u32 fa0;       // 0xa0
    u32 pada4[(0xbc - 0xa4) / 4];
    u32 fbc; // 0xbc
    u32 padc0[(0xd8 - 0xc0) / 4];
};

struct Unk4c0de0Part {
    char pad0[0x12c];
    u32 f12c;
    char pad130[0x228 - 0x130];
    u32 f228;
};

struct Unk4c0de0World {
    char pad0[0x2b04];
    LEVEL_OBJECT_RUNTIME_s *lev_objs;
};
struct AddPartParams;
extern AddPartParams Default_ADDPART;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *object);
struct PART_s;
void PartCollide_3D(PART_s *part);

void LetGoOfBalloon(GameObject_s *o_);

// from lb1 batman/move_unk.cpp
#include <xmmintrin.h>
struct AREADATA_s;
struct GAMEPAD_s;
struct nuspecial_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

struct nuhspecial_sLb1 {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct GameObject_sLb1;

struct Unk_GameObject50_0cLb1 {
    u8 pad00[0x2c8];
    i32 i2c8; // 0x2c8
};

struct Unk_GameObject50Lb1 {
    u8 pad00[0xc];

    union {
        Unk_GameObject50_0cLb1 *p0c; // 0x0c
        i32 *animations;             // 0x0c, indexed by animation, 0 = none
    };

    u8 pad10[0x4];
    void *locator_present[1]; // 0x14
};

struct Unk_GameObject54_24Lb1 {
    u8 pad00[0xb8];
    f32 gravity; // 0xb8
    u8 padbc[0x4];
    f32 jump_speed; // 0xc0
    u8 padc4[0x8];
    f32 second_jump_speed; // 0xcc
    u8 padd0[0x6c];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    };

    u8 pad140[0x4];

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    };

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    };

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 21;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    };

    u8 pad150[0x8c];
    u8 b1dc[1]; // 0x1dc
    u8 pad1dd[0x3e];
    i8 poo_locator; // 0x21b
    u8 pad21c[0x1c];
};

struct Unk_GameObject54Lb1 {
    u8 pad00[0x10];

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
        };
    };

    u8 pad14[0x1c];
    Unk_GameObject54_24Lb1 *p24; // 0x30
    u8 pad34[0x10];
};

struct GameObject_sLb1 {
    u8 pad00[0x50];
    Unk_GameObject50Lb1 *p50; // 0x50
    Unk_GameObject54Lb1 *p54; // 0x54
    u8 pad58[0x4];
    nuvec_sLb1 position; // 0x5c
    nuvec_sLb1 velocity; // 0x68
    u8 pad74[0xc];
    nuvec_sLb1 collision_position; // 0x80
    u8 pad8c[0x150];
    f32 radius; // 0x1dc
    u8 pad1e0[0x18];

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

    u8 pad200[0x46];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    char b24c;       // 0x24c
    i8 ground_flags; // 0x24d
    u8 pad24e[0x232];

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

    u8 pad484[0x380];
    f32 context_timer; // 0x804
    f32 f990;          // 0x808
    u8 pad80c[0x4];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    i16 s9d2;              // 0x84a
    u8 pad84c[0x5];
    u8 context_phase;       // 0x851
    u8 big_jump_animation;  // 0x852
    char character_context; // 0x853
    u8 pad854;
    u8 b9dd; // 0x855
    u8 pad856[0x6];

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

    u8 pad860[0xec];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1 launch_origin;
            nuvec_sLb1 v964; // 0x964
        };

        nuvec_sLb1 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad970[0x18];
    f32 f988; // 0x988
    u8 pad98c[0x84];
    numtx_s locator_matrices[20]; // 0xa10
    u8 padf10[0x94];
    GAMEPAD_s *p112c; // 0xfa4
    u8 padfa8[0x90];
    f32 ground_contact_grace_timer; // 0x1038
    u8 pad103c[0x14];
    f32 weapon_scale; // 0x1050
    u8 pad1054[0x7b8];
    f32 combo_input_timer; // 0x180c
    u8 pad1810[0x3c];
    f32 f1228; // 0x184c
    u8 pad1850[0x4];
    f32 nearby_floor_distance; // 0x1854
    u8 pad1858[0x8];
    f32 fall_animation_timer; // 0x1860
    u8 pad1864[0xc0];
    i16 s1300; // 0x1924
    i16 s1302; // 0x1926
    u8 pad1928[0x8];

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

    u8 pad1938[0x20];
    i8 blade; // 0x1958
    u8 pad1959[0xd7];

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

    u8 pad1a40[0x194];
    i16 character_id; // 0x1bd4
    u8 pad1bd6[0x7a];
    i16 s162c; // 0x1c50
    u8 pad1c52[0x1a];
};

struct numtx_s;
struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

struct LEVEL_OBJECT_RUNTIME_sLb1 {
    nuhspecial_sLb1 special; // 0x0
    u8 pad0c[0x2];
    u8 active; // 0xe
    u8 pad0f;
};

struct WORLDINFO_sLb1 {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0x1e8];
    u8 *rooms_visible_ptr; // 0x320
    u8 pad324[0x28];
    LEVEL_OBJECT_RUNTIME_sLb1 *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

extern struct WORLDINFO_s *WORLD;
struct WORLDINFO_sLb1;
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);
i16 DefinedLocators_FindIX(char *name);

// from lij1 gameapi/edtools/unk_0076b500.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
#include <string.h>

void StartBallooning(struct GameObject_s *object_, i32 movement_state) {
    GameObject_sLb1 *object = (GameObject_sLb1 *)object_;
    object->character_context = 0x5d;
    object->context_phase = movement_state;
    if (object->p50->p0c->i2c8 != 0) {
        object->context_animation = 0xc4;
    } else {
        object->context_animation = object->s162c;
    }
    object->f988 = 1000000000.0f;
    object->big_jump_animation = DefinedLocators_FindIX("right_backpack");
    object->big_jump_animation = object->p54->p24->b1dc[object->big_jump_animation];
    object->context_duration = 1.0f;
    object->context_phase = 1;
    if ((*(WORLDINFO_sLb1 **)&WORLD)->lev_objs[0xd7].active) {
        object->s9d2 = 0xd7;
    } else if ((*(WORLDINFO_sLb1 **)&WORLD)->lev_objs[0xd8].active) {
        object->s9d2 = 0xd8;
    } else {
        object->s9d2 = (*(WORLDINFO_sLb1 **)&WORLD)->lev_objs[0xd9].active ? 0xd9 : -1;
    }
}

struct nuhspecial_sLb1;

void FUN_005771f0(GameObject_s *object) {
    LetGoOfBalloon((GameObject_s *)object);
}

static void JumpStart(JumpObj *obj) {
    JumpAnim *anim;
    obj->jumping = 1;
    PlayJumpSfx((GameObject_s *)obj, 0);
    anim = obj->anim;
    obj->speed = anim->data->jump_speed;
    if (anim->data->mode == 2 && obj->state != 7) {
        FastWeaponOut((GameObject_s *)obj, 1);
    }
    obj->timer = 0.0f;
}

void Unk_JumpStartUser(JumpObj *obj) {
    JumpStart(obj);
}

struct FlagView {
    u8 pad00[0x854 - 0x0];
    i16 b9db; // 0x854
    u8 pad856[0x85c - 0x856];
    u32 f9e4; // 0x85c
    u8 pad860[0x1d00 - 0x860];
    u32 f1418; // 0x1d00
};

struct Unk4c11f0B {
    char pad0[0x124];
    i32 f124;
};

struct Unk4c11f0A {
    char pad0[0xc];
    Unk4c11f0B *b;
};

struct Unk4c11f0C {
    char pad0[0xc0];
    f32 f0c0;
    char pad1[0x22b - 0xc4];
    u8 f22b;
};

struct Unk4c11f0D {
    char pad0[0x24];
    Unk4c11f0C *c;
};

struct Unk4c11f0 {
    char pad0[0x50];
    Unk4c11f0A *a;
    Unk4c11f0D *d;
    char pad58[0x6c - 0x58];
    f32 f6c;
    char pad70[0x978 - 0x70];
    f32 f978;
    char pad97c[0x98c - 0x97c];
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    u16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    u8 f9db;
    char pad9dc[0x9df - 0x9dc];
    u8 f9df;
    u8 f9e0;
    char pad9e1[0x9e4 - 0x9e1];
    u32 f9e4;
    char pad9e8[0x11b8 - 0x9e8];
    i32 f11b8;
    char pad11bc[0x131c - 0x11bc];
    u8 f131c;
    char pad131d[0x1640 - 0x131d];
    u16 f1640;
};

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

struct Unk4c1990C {
    char pad0[0xcc];
    f32 fcc;
};

struct Unk4c1990B {
    char pad0[0x24];
    Unk4c1990C *c;
};

struct Unk4c1990 {
    char pad0[0x54];
    Unk4c1990B *a;
    char pad58[0x6c - 0x58];
    f32 f6c;
    char pad70[0x978 - 0x70];
    f32 f978;
    char pad97c[0x98c - 0x97c];
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    i16 f9d0;
    char pad9d2[0x9db - 0x9d2];
    u8 f9db;
    char pad9dc[0x9df - 0x9dc];
    u8 f9df;
    char pad9e0[0x9e4 - 0x9e0];
    u32 f9e4;
    char pad9e8[0x11b8 - 0x9e8];
    i32 f11b8;
    char pad11bc[0x11c8 - 0x11bc];
    f32 f11c8;
    char pad11cc[0x11e4 - 0x11cc];
    f32 f11e4;
    char pad11e8[0x130c - 0x11e8];
    u32 f130c;
    char pad1310[0x140c - 0x1310];
    u32 f140c;
    char pad1410[0x159c - 0x1410];
    u16 f159c;
};

struct Unk4c1650Obj {
    char pad0[0x58];
    u16 f58;
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
    char pad248[0x98c - 0x248];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9ca - 0x99c];
    u16 f9ca;
    char pad9cc[0x9d5 - 0x9cc];
    u8 b9d5;
    char pad9d6[0x9db - 0x9d6];
    u8 b9db;
};

extern f32 FRAMETIME;
void FUN_0063a620(char *obj);

void FUN_004c11f0(GameObject_s *go, i32 fall);

void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
i32 ObjLandReady(GameObject_s *obj_);

void ComboRotateCode(GameObject_s *go, i32 action_held);

struct bolt_s;
struct BoltObj_s;
bolt_s *FindIncomingBolt(BoltObj_s *object, i32 check_owner, i32 mark_hit);
struct bolt_s;
struct BoltObj_s;
bolt_s *FindIncomingBolt(BoltObj_s *o, i32 check_owner, i32 mark_hit);
struct BoltObj_s;

void Bolt_Shoot(BoltObj_s *object, i32 type_id, i32 fire_flags);

static JBolt *BlockFindBolt(JObj *object) {
    void **animations = (void **)object->character_model->model_data_b;
    if (animations[0x1a] != NULL || animations[0x1b] != NULL || animations[0x1c] != NULL) {
        return (JBolt *)FindIncomingBolt((BoltObj_s *)object, 0, 0);
    }
    return NULL;
}

static JObj *BlockFindAttack(JObj *object) {
    i32 i;
    JObj *candidate;
    JModelData *animations = object->character_model->model_data_b;
    if (animations->anim68 == NULL && animations->anim6c == NULL && animations->anim70 == NULL) {
        return NULL;
    }
    candidate = (JObj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
        if (candidate != object && (candidate->flags_1fc & 0x1000) != 0 && candidate->dead == 0 && candidate->character_context == 5 &&
            (candidate->context_flags & 0xc) == 0 && candidate->force_target == object) {
            return candidate;
        }
    }
    return NULL;
}

static JObj *BlockFindSpecialAttack(JObj *object) {
    i32 i;
    JObj *candidate;
    JModelData *animations;
    if ((object->character_data->model_flags & 8) == 0) {
        return NULL;
    }
    animations = object->character_model->model_data_b;
    if (animations->anim68 == NULL && animations->anim6c == NULL && animations->anim70 == NULL) {
        return NULL;
    }
    candidate = (JObj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
        if (candidate != object && (candidate->flags_1fc & 0x1000) != 0 && candidate->dead == 0 && candidate->character_context == 0x26 &&
            candidate->force_target == object) {
            return candidate;
        }
    }
    return NULL;
}

// write it here

struct Unk4c1900Cfg {
    char pad0[0x68];
    i32 f68;
    i32 f6c;
    i32 f70;
};

struct Unk4c1900A {
    char pad0[0xc];
    Unk4c1900Cfg *c;
};

struct Unk4c1900 {
    char pad0[0x50];
    Unk4c1900A *a;
    char pad1[0x80 - 0x54];
    char f80[0x1dc - 0x80];
    f32 f1dc;
    f32 f1e0;
    char pad2[0x24c - 0x1e4];
    u8 f24c;
    i32 run();
};
struct Part8380 *FUN_005f7d90(void *owner, nuvec_s *position, f32 radius, u32 flags, f32 range);

i32 Unk4c1900::run() {
    Unk4c1900 *p = this;
    if (p->f24c == 0xff) {
        return 0;
    }
    Unk4c1900Cfg *c = p->a->c;
    if (c->f68 == 0 && c->f6c == 0 && c->f70 == 0) {
        return 0;
    }
    f32 m = p->f1e0 > p->f1dc ? p->f1e0 : p->f1dc;
    FUN_005f7d90(p, (nuvec_s *)p->f80, m, 10, 0.0f);
    // NOLINTNEXTLINE(clang-diagnostic-return-type)
}

struct Unk4c1a90Obj {
    char pad0[0x98c];
    f32 f98c;
    char pad990[0x9d0 - 0x990];
    u8 b9d0;
    char pad9d1[0x9d8 - 0x9d1];
    u8 b9d8;
    char pad9d9[0x9db - 0x9d9];
    u8 b9db;
    char pad9dc[0x1138 - 0x9dc];
    Unk4c1a90Obj *p1138;
    Unk4c1a90Obj *p113c;
    char pad1140[0x119c - 0x1140];
    Unk4c1a90Obj *p119c;
    Unk4c1a90Obj *p11a0;
    Unk4c1a90Obj *p11a4;
    Unk4c1a90Obj *p11a8;
    Unk4c1a90Obj *p11ac;
    char pad11b0[0x130c - 0x11b0];
    u32 f130c;
    char pad1310[0x1318 - 0x1310];
    u8 b1318;
    u8 b1319;
};
struct Unk63a200Obj;
i32 NewBlockAction(Unk63a200Obj *obj);

// from lb1 batman/move_unk.cpp
struct GAMEPAD_s;
struct JHeld;
struct JModel;
struct JPad;
struct Unk_GameObject50;
struct Unk_GameObject54;

typedef struct nuvec_sLb1_578280 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_578280;

struct GameObject_sLb1_578280;

struct GameObject_sLb1_578280 {
    u8 pad00[0x50];
    Unk_GameObject50 *p50; // 0x50
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x4];
    nuvec_sLb1_578280 position; // 0x5c
    nuvec_sLb1_578280 velocity; // 0x68
    u8 pad74[0xc];
    nuvec_sLb1_578280 collision_position; // 0x80
    u8 pad8c[0x150];
    f32 radius; // 0x1dc
    u8 pad1e0[0x18];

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

    u8 pad200[0x46];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    char b24c;       // 0x24c
    i8 ground_flags; // 0x24d
    u8 pad24e[0x232];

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

    u8 pad484[0x380];
    f32 context_timer; // 0x804
    f32 f990;          // 0x808
    u8 pad80c[0x4];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    i16 s9d2;              // 0x84a
    u8 pad84c[0x5];
    u8 context_phase;       // 0x851
    u8 big_jump_animation;  // 0x852
    char character_context; // 0x853
    u8 pad854;
    u8 b9dd; // 0x855
    u8 pad856[0x6];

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

    u8 pad860[0xec];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1_578280 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1_578280 launch_origin;
            nuvec_sLb1_578280 v964; // 0x964
        };

        nuvec_sLb1_578280 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad970[0x18];
    f32 f988; // 0x988
    u8 pad98c[0x84];
    numtx_s locator_matrices[20]; // 0xa10
    u8 padf10[0x94];
    GAMEPAD_s *p112c; // 0xfa4
    u8 padfa8[0x90];
    f32 ground_contact_grace_timer; // 0x1038
    u8 pad103c[0x14];
    f32 weapon_scale; // 0x1050
    u8 pad1054[0x7b8];
    f32 combo_input_timer; // 0x180c
    u8 pad1810[0x3c];
    f32 f1228; // 0x184c
    u8 pad1850[0x4];
    f32 nearby_floor_distance; // 0x1854
    u8 pad1858[0x8];
    f32 fall_animation_timer; // 0x1860
    u8 pad1864[0xc0];
    i16 s1300; // 0x1924
    i16 s1302; // 0x1926
    u8 pad1928[0x8];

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

    u8 pad1938[0x20];
    i8 blade; // 0x1958
    u8 pad1959[0xd7];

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

    u8 pad1a40[0x194];
    i16 character_id; // 0x1bd4
    u8 pad1bd6[0x7a];
    i16 s162c; // 0x1c50
    u8 pad1c52[0x1a];
};

struct ANIMPACKET_sLb1_578280 {
    u8 pad00[0x30];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 pad31[0x9];

    union {
        i16 requested_animation;
        i16 field_0x3a;
    };

    u8 pad3c[0xc];
};

struct numtx_s;
struct nuvec_sLb1_578280;
typedef struct nuvec_sLb1_578280 NUVECLb1_578280;

struct ANIMPACKET_sLb1_578280;
struct JGameCharLb1_578280;
struct JCharDataLb1_578280;
struct JObjLb1_578280;

struct JGameCharLb1_578280 {
    u8 pad00[0x180];
    f32 jump_speed; // 0x180
    u8 pad184[0x8];
    f32 second_jump_speed; // 0x18c
    u8 pad190[0x7c];
    u32 flags_14c; // 0x20c
    u8 pad210[0xa8];
    i8 streak_joints[0x20][2]; // 0x2b8
};

struct JCharDataLb1_578280 {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x24];
    JGameCharLb1_578280 *game_character; // 0x2c
    u8 pad30[0x18];
};

struct JObjLb1_578280 {
    u8 pad00[0x10];
    nuvec_sLb1_578280 position; // 0x10
    u8 pad1c[0x4];
    f32 velocity_y; // 0x20
    u8 pad24[0x7a8];
    nuvec_sLb1_578280 ai_update_position; // 0x7cc
    u8 pad7d8[0x18];
    f32 f978; // 0x7ec
    u8 pad7f0[0x8];
    f32 f988; // 0x7fc
    u8 pad800[0x4];
    f32 context_timer; // 0x804
    u8 pad808[0x4];
    f32 context_duration; // 0x80c
    u8 pad810[0x31];
    u16 w9cc; // 0x841
    u8 pad843[0x4];
    i16 context_animation; // 0x845
    u8 pad847[0x5];
    u8 context_phase; // 0x84e
    u8 pad84f;
    u8 character_context; // 0x850
    u8 pad851;
    u8 b9dd; // 0x852
    u8 pad853;
    u8 pad_b9df[0x3];
    u8 b9df;
    u32 context_flags; // 0x858
    u8 pad85c[0xed4];
    JPad *pad; // 0x1730
    u8 pad1734[0x14];
    struct JHeld *held; // 0x1748
    u8 pad174c[0x8c];
    u32 p11b8; // 0x17d8
    u8 pad17dc[0xc];
    f32 f11c8; // 0x17e8
    u8 pad17ec[0x18];
    f32 f11e4; // 0x1804
    u8 pad1808[0x230];
    u32 flags_130c; // 0x1a38
    u32 flags_1310; // 0x1a3c
    u8 pad1a40[0x8];
    u8 b131c; // 0x1a48
    u8 pad1a49[0x2c3];
    u32 flags_140c; // 0x1d0c
    u8 pad1d10[0x1a8];
    u16 w159c; // 0x1eb8
    u8 pad1eba[0x12];
    i16 id; // 0x1ecc
    u8 pad1ece[0x72];
    nuvec_sLb1_578280 launch_origin; // 0x1f40
    u8 pad1f4c[0x7c];
    JModel *character_model;             // 0x1fc8
    JCharDataLb1_578280 *character_data; // 0x1fcc
    u8 pad1fd0[0x1c];
    nuvec_sLb1_578280 collision_position; // 0x1fec
    u8 pad1ff8[0x150];
    u32 flags_1fc; // 0x2148
    u8 pad214c[0x46];
    u16 movement_angle; // 0x2192
    u8 pad2194[0x5];
    u8 b24d; // 0x2199
    u8 pad219a[0x2];
};

static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);
void PlayJumpSfx(struct GameObject_s *, int);
typedef void (*PlayJumpSfx_fn)(GameObject_sLb1_578280 *object_, i32 type);
void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET_sLb1_578280 *packet, i32 animation);

void FUN_00578280(GameObject_sLb1_578280 *go, i32 variant) {
    JObjLb1_578280 *object = (JObjLb1_578280 *)go;
    object->velocity_y = object->character_data->game_character->second_jump_speed;
    object->context_flags &= 0xfffeffff;
    object->character_context = 0;
    object->b9df = 2;
    if (variant) {
        object->context_animation = 0xc;
        object->context_flags |= 0x2000;
    } else {
        object->context_animation = 0x12;
        object->context_flags &= 0xffffdfff;
    }
    object->flags_130c |= 0x400000;
    object->context_timer = 0.0f;
    object->f11e4 = 0.0f;
    object->context_flags &= 0xfff76fff;
    object->f11c8 = 0.0f;
    object->b24d = 0;
    object->w159c = 0;
    object->p11b8 = 0;
    ((PlayJumpSfx_fn)PlayJumpSfx)((GameObject_sLb1_578280 *)object, 2);
    ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_sLb1_578280 *)((u8 *)object + 8), object->context_animation);
    object->f978 = 0.0f;
    if ((object->flags_1fc & 0x1ff0) != 0) {
        object->flags_140c |= 0x8000;
    }
}

u32 ObjBlocking(GameObject_s *object) {
    FlagView *o = (FlagView *)object;
    u64 f = ((CInfoEntry *)CInfo)[o->b9db].flags;
    if ((f & 0x4000000) != 0 || ((f & 0x8000000) != 0 && (o->f9e4 & 0x20000)) || SpecialMove_VictimIgnoreAttacks((GameObject_s *)o) != 0) {
        return 1;
    }
    return (o->f1418 >> 15) & 1;
}

static JObj *BlockFindAttack(JObj *object);
static JObj *BlockFindSpecialAttack(JObj *object);
static JBolt *BlockFindBolt(JObj *object);

struct HighObjView {
    char pad0[0x1fc];
    u32 f1fc;
    char pad200[0x257 - 0x200];
    u8 b257;
    char pad258[0x9a8 - 0x258];
    void *f9a8;
    char pad9ac[0x9db - 0x9ac];
    u8 b9db;
    char pad9dc[0x9e4 - 0x9dc];
    u8 b9e4;
    char pad9e5[0x1648 - 0x9e5];
};

struct JumpTgtInner {
    char pad0[0x68];
    i32 f68, f6c, f70;
};

struct JumpTgtView {
    char pad0[0x50];

    struct {
        char pad0[0xc];
        JumpTgtInner *p;
    } *f50;
};

extern HighObjView *g_ab364c;

struct JumpAnimView {
    char pad0[0x50];

    struct {
        char pad0[0x14];
        i32 f14[1];
    } *f50;

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x1f8];
            i8 a[1];
        } *p24;
    } *f54;

    char pad58[0x258 - 0x58];
    u8 b258;
    char pad259[0x130c - 0x259];
    u32 f130c;
};

struct SpdView {
    char pad0[0x54];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0x13c];
            u32 f13c;
        } *p24;
    } *p54;

    char pad58[0x15b0 - 0x58];
    u16 s15b0;
};

extern u16 id_TREX;
extern u16 id_RIDECROC;
extern u16 id_RAPTOR;
extern i16 id_POISONBATTRAP;
extern f32 PUNCHGAP;
extern f32 g_unk00965608;

i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

extern f32 FRAMETIME;
extern f32 g_unk00965614;
extern f32 g_unk0096560c;
extern u16 g_961b28;
extern u16 g_961b2c;
extern i32 g_unk009605b0;
extern i32 g_unk009604bc;
extern i32 g_unk00960534;
extern i32 g_unk00936e34;

extern i32 g_unk009c34f8;
extern i32 g_unk009c5a04;
extern i32 g_unk00ace094;
extern i32 g_unk00ac7380;

struct J2340Opp {
    i32 a, b, c, d;
};

i32 Unk_AnimState(struct Unk5e7900Obj *c, f32 *out);
i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask, i16 *out, i32 max);
i32 PickRandomExcluding_005e7660(i16 *list, i32 n, i32 exclude);
i32 Unk_00607140(struct Unk00607140Obj *obj, i32 flag);
i32 Rail_GetRailId(struct List006326a0 *list, struct Big006326e0 *e);
i32 FUN_0063acd0(struct Unk63acd0Obj *obj, i32 idx, Unk5e7600Ent *ents, i32 n, i16 *out, i32 max);
nuvec_s *FUN_0063a750(struct Unk63a750Obj *attacker, struct Unk63a750Obj *target, f32 unused, f32 gap);
void FUN_0063a620(char *obj);
i32 NetCharMatches(struct NetCharView *p, i32 v);
i32 Unk_0040f840(struct Unk40f840Obj *obj);
void FUN_005a0200(char *obj);
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 a, f32 b, i32 c);
struct CONTEXTOPPONENT_s;
void SelectOpponent(GameObject_s *obj, f32 range, f32 angle, i32 a, i32 b, CONTEXTOPPONENT_s *out, u32 flags);
void SetWeaponIn(GameObject_s *object);
void SetWeaponOut(GameObject_s *object);

u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);

#define CLS (*(char **)(*(char **)(o + 0x54) + 0x24))

// What the punch code (0x004c2340) reads, names after saga PunchCode.
struct PunchRail {
    char pad0[0xa70 - 0x0];
    f32 side; // 0xa70
    char pada74[0xa84 - 0xa74];
};

struct PunchRails {
    PunchRail *rails; // 0x0
    char pad4[0x6 - 0x4];
    i16 count; // 0x6
};

struct PunchWorld {
    char pad0[0x528c - 0x0];
    PunchRails *rails; // 0x528c
};

struct PunchType {
    char pad0[0x13c - 0x0];
    u32 flags13c; // 0x13c
    char pad140[0x148 - 0x140];

    union {
        u32 flags148;

        struct {
            u32 : 29;
            u32 rail_fighter : 1;
        };
    };

    u32 flags14c; // 0x14c
};

struct PunchData {
    char pad0[0x24 - 0x0];
    PunchType *type; // 0x24
};

struct PunchModel {
    char pad0[0xc - 0x0];
    void **anims; // 0xc
};

struct PunchPad {
    char pad0[0x26 - 0x0];
    u16 input_angle; // 0x26
    f32 magnitude;   // 0x28
};

struct PunchMove {
    char pad0[0x40 - 0x0];
    f32 timer; // 0x40
    char pad44[0x4c - 0x44];
    f32 duration; // 0x4c
    char pad50[0x5c - 0x50];
    i32 target;   // 0x5c
    i32 blowup;   // 0x60
    i32 target_c; // 0x64
    i32 target_d; // 0x68
    char pad6c[0x70 - 0x6c];
    i32 target_b; // 0x70
    char pad74[0x84 - 0x74];
    i16 animation; // 0x84
    i16 queued;    // 0x86
    u8 branch;     // 0x88
    char pad89[0x8a - 0x89];
    u8 input_latched; // 0x8a
    char pad8b[0x8c - 0x8b];
    u8 stage; // 0x8c
    u8 b8d;   // 0x8d
    u8 b8e;   // 0x8e
    char pad8f[0x92 - 0x8f];
    u8 b92;  // 0x92
    u8 kind; // 0x93
    char pad94[0x98 - 0x94];

    union {
        u32 flags;

        struct {
            u32 combo : 1;
            u32 : 5;
            u32 event_done : 1;
            u32 behind : 1;
            u32 : 22;
            u32 hit_done : 1;
        };
    };
};

struct PunchObj {
    char pad0[0x8 - 0x0];
    u8 anim_packet[0x39 - 8]; // 0x08
    u8 anim_blending;         // 0x39
    char pad3a[0x50 - 0x3a];
    PunchModel *model; // 0x50
    PunchData *data;   // 0x54
    char pad58[0x5a - 0x58];
    u16 movement_angle; // 0x5a
    char pad5c[0x1fc - 0x5c];

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 player : 1;
        };
    };

    char pad200[0x24d - 0x200];
    u8 ground_flags; // 0x24d
    char pad24e[0x254 - 0x24e];
    u8 draw_result; // 0x254
    char pad255[0x94c - 0x255];

    union {
        PunchMove move; // 0x94c

        struct {
            char pad94c[0x9db - 0x94c];
            i8 context; // 0x9db
        };
    };

    char pad9e8[0x10f8 - 0x9e8];
    f32 f10f8; // 0x10f8
    char pad10fc[0x112c - 0x10fc];
    PunchPad *pad; // 0x112c
    char pad1130[0x1148 - 0x1130];
    char *p1148; // 0x1148
    char pad114c[0x11f0 - 0x114c];
    f32 quick_shoot_timer; // 0x11f0
    char pad11f4[0x130c - 0x11f4];
    u32 flags130c; // 0x130c

    union {
        u32 flags1310;

        struct {
            u32 weapon_out : 1;
        };
    };

    char pad1314[0x131d - 0x1314];
    u8 b131d; // 0x131d
    char pad131e[0x132b - 0x131e];
    i8 combo_style; // 0x132b
    char pad132c[0x1418 - 0x132c];
    u32 flags1418; // 0x1418
    char pad141c[0x1420 - 0x141c];
    u8 use_action; // 0x1420
    char pad1421[0x15b0 - 0x1421];
    i16 character; // 0x15b0
    char pad15b2[0x15c1 - 0x15b2];
    u8 b15c1; // 0x15c1
    char pad15c2[0x15c9 - 0x15c2];
    u8 attack_override; // 0x15c9
};

#undef O
#undef R
#undef CLS

extern "C" {}
extern f32 FRAMETIME;

static i32 GetBladeJoints(JObj *object, i32 joints[2], i32 blade, i32 *streak_blade) {
    i32 local_blade;
    if (object->origin_joint_ready == 0 || (object->flags_130c & 0x20000000) == 0) {
        return 0;
    }
    i32 *out = streak_blade ? streak_blade : &local_blade;
    streak_blade = out;
    *streak_blade = blade;
    joints[0] = object->character_data->game_character->streak_joints[*out][0];
    if (joints[0] == -1 || object->character_model->poi[joints[0]] == NULL) {
        return 0;
    }
    joints[1] = object->character_data->game_character->streak_joints[*streak_blade][1];
    if (joints[1] == -1 || object->character_model->poi[joints[1]] == NULL) {
        return 0;
    }
    return 1;
}

struct Unk4c51b0 {
    u8 pad00[0x190c - 0x0];
    i32 a;
    u8 pad1910[0x1940 - 0x1910];
    i32 b;
    i32 c;
    u8 pad1948[0x1978 - 0x1948];
    i32 d;
    i32 e;
    u8 pad1980[0x19b0 - 0x1980];
    i32 f;
    i32 g;
    u8 pad19b8[0x19e8 - 0x19b8];
    i32 h;
    i32 i;
    u8 pad19f0[0x1a20 - 0x19f0];
    i32 j;
};

struct Unk4c4d10 {
    char pad0[0x9db];
    u8 f9db;
    char pad9dc[3];
    u8 f9df;
    char pad9e0[0x131e - 0x9e0];
    u8 f131e;
};

f32 FUN_004b8690(Unk4b8690Obj *o);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

static inline i32 DebrisType004c3920(char *p) {
    i8 s = p[0x1334];
    if (s != -1) {
        return ((i16(*)[8]) & g_unk00941770[0][2])[s][0];
    }
    return -1;
}

// Player/creature fields the sabre (weapon) streak code reads.
struct StreakModel {
    u32 pad0[5];
    void *poi[0x40]; // 0x14
};

struct StreakData {
    u8 pad0[0xac];
    f32 walk_speed; // 0xac
    f32 run_speed;  // 0xb0
    u8 padb4[0x13c - 0xb4];
    u32 flags_13c; // 0x13c
    u8 pad140[0x200 - 0x140];
    u8 streak_time[0x2b]; // 0x200
    u8 variant;           // 0x22b
};

struct StreakCharData {
    u32 pad0[9];
    StreakData *game_character; // 0x24
};

struct StreakMatrix {
    f32 rotation[12];
    nuvec_s translation; // 0x30
    f32 w;
};

struct StreakPad {
    struct nupad_s *bound_pad;
};

struct StreakObj {
    u8 pad0[0x39];
    u8 anim_blending; // 0x39
    u8 pad3a[0x50 - 0x3a];
    StreakModel *character_model;   // 0x50
    StreakCharData *character_data; // 0x54
    u8 pad58[0x68 - 0x58];
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x178 - 0x8c];
    nuvec_s collision_min;  // 0x178
    nuvec_s collision_max;  // 0x184
    f32 pad190;             // 0x190
    nuvec_s upper_position; // 0x194
    nuvec_s lower_position; // 0x1a0
    u8 pad1ac[0x1dc - 0x1ac];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x1fc - 0x1e4];
    u32 in_use : 1; // 0x1fc
    u32 push_immune : 1;
    u32 flag_bits_2 : 5;
    u32 player_active : 1;
    u32 flag_bits_8 : 4;
    u32 on_screen : 1;
    u32 flag_bits_13 : 19;
    f32 movement_direction_x; // 0x200
    f32 pad204;
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x246 - 0x20c];
    u16 movement_angle; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    u8 pad24d[0x254 - 0x24d];
    u8 model_draw_result; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x9ac - 0x258];
    void *blowup_target; // 0x9ac
    u8 pad9b0[0x9d0 - 0x9b0];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d8 - 0x9d2];
    u8 combo_stage;   // 0x9d8
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    u8 pad9dc[0x9df - 0x9dc];
    u8 action_movement_state; // 0x9df
    u8 pad9e0[0xb98 - 0x9e0];
    StreakMatrix locator_matrices[0x15]; // 0xb98
    u8 pad10d8[0x112c - 0x10d8];
    StreakPad *pad; // 0x112c
    u8 pad1130[0x117c - 0x1130];
    struct Unk5d7ee0Node *streaks[4][2]; // 0x117c
    u8 pad119c[0x11d8 - 0x119c];
    f32 weapon_scale; // 0x11d8
    f32 pad11dc;
    f32 sabre_collision_radius; // 0x11e0
    u8 pad11e4[0x131e - 0x11e4];
    u8 sabre_flags;  // 0x131e
    u8 sabre_damage; // 0x131f
    u8 pad1320[0x1330 - 0x1320];
    i8 blade_states[4]; // 0x1330
    u8 pad1334[0x140c - 0x1334];
    u32 flags_140c; // 0x140c
    u8 pad1410[0x1414 - 0x1410];
    u32 flags_1414; // 0x1414
    u8 pad1418[0x1420 - 0x1418];
    u8 use_action; // 0x1420
    u8 pad1421[0x1548 - 0x1421];
    f32 reflection_height; // 0x1548
    u8 pad154c[0x15b0 - 0x154c];
    i16 id; // 0x15b0
    u8 pad15b2[0x15c1 - 0x15b2];
    u8 use_model_origin; // 0x15c1
    u8 pad15c2;
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x1648 - 0x15c4];
};

struct StreakClass {
    u8 pad0[0x1f4];
    i8 blade_colour[4]; // 0x1f4
    u8 pad1f8[0x240 - 0x1f8];
};

struct BladeInfo {
    u8 pad0[4];
    i16 hit_effect; // 0x4
    u8 pad6[4];
    u8 colour[3]; // 0xa
    u8 pad0d[3];
};

struct SoundOwnerInfo {
    u8 pad0[0xf4];
    i16 sfx; // 0xf4
};

struct Unk5d7ee0Node;
struct PART_s;
struct GIZMOBLOWUP_s;
struct APIDEBRISSYS_s;
struct Deflector00435ea0;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern i32 g_unk00962144;
i32 Cheat_PowerUpActive(i32 index);
f32 StreakTimeFloatFromChar(u8 time);
void FUN_005d7a10(nuvec_s *points, f32 duration, u32 colour, Unk5d7ee0Node **handle, i32 mode, void *owner);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float y_radius_a, nuvec_s *position_b, float radius_b, float y_radius_b);
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, u16 z_rotation, u16 y_rotation);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 d);
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
i32 GizmoBlowUp_Hit(GameObject_s *owner, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);
PART_s *HitParts(GameObject_s *excluded_owner, nuvec_s *points, i32 point_count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, u32 flags);
void KillPart(PART_s *part, i32 reason);
void DeflectPart(PART_s *part, Deflector00435ea0 *object, f32 speed, f32 gravity, i32 deflect, i32 debris);
void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, int flag);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

// Weapon streaks, pushes and hits; saga LightSabreStreakCode.
static void FUN_004c3ab0(StreakObj *object, i32 blade, i32 effect) {
    i32 joints[2];
    i32 streak_blade;
    StreakData *data;
    i32 joint_a;
    i32 joint_b;
    nuvec_s points[3];
    nuvec_s difference;
    nuvec_s minimum;
    nuvec_s maximum;
    nuvec_s direction;
    f32 length;
    f32 extent;
    StreakObj *nearest;
    i32 nearest_point;
    f32 nearest_distance;
    i32 i;
    if (object->weapon_scale < 1.0f) {
        return;
    }
    if ((object->character_context == 0 && (object->action_movement_state == 2 || object->action_movement_state == 4)) ||
        object->character_context == 4 || object->character_context == 0x10 || object->character_context == 0xd ||
        object->character_context == 0xe || (object->character_context == 0x1f && object->context_phase == 1) ||
        (object->player_active && Cheat_PowerUpActive(object->player_index))) {
        object->sabre_flags |= 2;
    }
    if (object->sabre_flags == 0) {
        return;
    }
    if (!GetBladeJoints((JObj *)object, joints, blade, &streak_blade)) {
        if (g_unk00962144 == 0) {
            return;
        }
        joint_a = 0;
        joint_b = 1;
    } else {
        joint_b = joints[1];
        joint_a = joints[0];
    }
    object->blade_states[blade] = -1;
    nuvec_s *source = &object->locator_matrices[joint_a].translation;
    points[0] = *source;
    source = &object->locator_matrices[joint_b].translation;
    points[1] = *source;
    if (g_unk009cb0d8 != 0 && (object->sabre_flags & 2) != 0) {
        BladeInfo *info;
        u32 packed;
        if (object->player_index != -1 && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
            object->blade_states[blade] = 0;
        } else if (object->player_index != -1 && FUN_00426f80((Unk426f80Obj *)object)) {
            object->blade_states[blade] = 3;
        } else {
            object->blade_states[blade] = ((StreakClass *)GCDataList)[object->id].blade_colour[blade];
        }
        info = &((BladeInfo *)g_unk00941770)[object->blade_states[blade]];
        packed = 0xff000000u | info->colour[0] | (info->colour[1] << 8) | (info->colour[2] << 16);
        if (object->model_draw_result != 0) {
            length = StreakTimeFloatFromChar(object->character_data->game_character->streak_time[streak_blade]);
            FUN_005d7a10(points, length, packed, &object->streaks[streak_blade][0], 0, object);
            if (object->reflection_enabled != 0 && object->reflection_height != 2000000.0f) {
                f32 plane = *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0) != 2000000.0f
                                ? *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0)
                                : object->reflection_height;
                nuvec_s reflected[2] = {{points[0].x, plane - (points[0].y - plane), points[0].z},
                                        {points[1].x, plane - (points[1].y - plane), points[1].z}};
                FUN_005d7a10(reflected, length, packed, &object->streaks[streak_blade][1], 1, object);
            }
        }
    }
    if (g_unk009cb0d8 == 0) {
        object->sabre_flags &= ~1;
    }
    if ((object->sabre_flags & 7) == 0) {
        return;
    }
    if (object->player_index != -1 && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
        effect = ((BladeInfo *)g_unk00941770)[0].hit_effect;
    } else if (object->player_index != -1 && FUN_00426f80((Unk426f80Obj *)object)) {
        effect = ((BladeInfo *)g_unk00941770)[3].hit_effect;
    }
    data = object->character_data->game_character;
    if (data->variant == 6 && object->character_context == 5 && object->combo_stage == 2 && object->context_animation == 0x34 &&
        object->character_model->poi[4] != NULL) {
        points[0] = object->locator_matrices[4].translation;
        NuVecAdd(&points[1], &points[0], &object->collision_position);
        NuVecScale(&points[1], &points[1], 0.5f);
    }
    length = NuVecDist(&points[0], &points[1], &difference);
    points[2].x = difference.x * 0.5f + points[1].x;
    points[2].y = difference.y * 0.5f + points[1].y;
    points[2].z = difference.z * 0.5f + points[1].z;
    object->sabre_collision_radius = length * 0.25f;
    extent = length * 1.5f;
    minimum.x = points[2].x - extent;
    minimum.y = points[2].y - extent;
    minimum.z = points[2].z - extent;
    maximum.x = points[2].x + extent;
    maximum.y = points[2].y + extent;
    maximum.z = points[2].z + extent;
    if ((object->sabre_flags & 4) != 0) {
        NuVecRotateY(&direction, &v001,
                     (u16)(object->character_context == 0x10 ? (u16)(object->movement_angle + 0x8000) : object->movement_angle));
        NuVecScale(&difference, &direction, 0.2f);
        NuVecAdd(&points[0], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.5f);
        NuVecAdd(&points[1], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.35f);
        NuVecAdd(&points[2], &object->collision_position, &difference);
        if (object->character_context == 0xd) {
            points[0].y = points[1].y = points[2].y =
                (object->upper_position.x - object->lower_position.x) * 0.333f + object->lower_position.x;
        }
        length = NuVecDist(&points[0], &points[1], &difference);
        points[2].x = difference.x * 0.5f + points[1].x;
        points[2].y = difference.y * 0.5f + points[1].y;
        points[2].z = difference.z * 0.5f + points[1].z;
        object->sabre_collision_radius = length * 0.25f;
        extent = length * 1.5f;
        minimum.x = points[2].x - extent;
        minimum.y = points[2].y - extent;
        minimum.z = points[2].z - extent;
        maximum.x = points[2].x + extent;
        maximum.y = points[2].y + extent;
        maximum.z = points[2].z + extent;
    }
    if ((object->sabre_flags & 5) != 0) {
        StreakObj *target;
        nearest = NULL;
        nearest_point = 0;
        nearest_distance = 1000000.0f;
        if (object->player_index != -1 && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
            effect = ((BladeInfo *)g_unk00941770)[0].hit_effect;
        } else if (object->player_index != -1 && FUN_00426f80((Unk426f80Obj *)object)) {
            effect = ((BladeInfo *)g_unk00941770)[3].hit_effect;
        }
        target = (StreakObj *)Obj;
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
            i32 point;
            if (target == object || !target->in_use || !target->on_screen || target->use_model_origin < 2 || target->dead != 0 ||
                target->character_context == 0x3b || target->character_context == 0x39 || target->character_context == 0x3c ||
                (((CInfoEntry *)CInfo)[target->character_context].flags & 0x8000) != 0) {
                continue;
            }
            if ((target->character_data->game_character->flags_13c & 0x8000) != 0) {
                continue;
            }
            if (DAT_00965618 == 0 && (object->flags_1414 & 0x4000) == 0 && (target->flags_1414 & 0x4000) != 0 &&
                object->player_index >= 0 && target->player_index >= 0) {
                continue;
            }
            if (maximum.x < target->collision_min.x || minimum.x > target->collision_max.x || maximum.z < target->collision_min.z ||
                minimum.z > target->collision_max.z || maximum.y < target->collision_min.y || minimum.y > target->collision_max.y) {
                continue;
            }
            for (point = 2; point >= 0; --point) {
                f32 distance;
                if (!SphereSphereOverlapScaleY(&target->collision_position, target->bounds_radius, target->bounds_half_height,
                                               &points[point], object->sabre_collision_radius, object->sabre_collision_radius)) {
                    continue;
                }
                if ((object->sabre_flags & 1) != 0) {
                    if (!target->push_immune && (target->character_data->game_character->flags_13c & 0x1040) == 0) {
                        f32 maximum_speed;
                        f32 magnitude_squared;
                        NuVecSub((nuvec_s *)&difference, (nuvec_s *)&target->collision_position, (nuvec_s *)&object->collision_position);
                        if (difference.x == 0.0f && difference.z == 0.0f) {
                            difference.x = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                            difference.z = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                        }
                        NuVecNorm(&difference, &difference);
                        target->movement_direction_x =
                            target->character_data->game_character->walk_speed * difference.x + target->velocity.x;
                        target->movement_direction_z =
                            target->velocity.z + (target->character_data->game_character->walk_speed * difference.z);
                        maximum_speed = target->character_data->game_character->run_speed;
                        magnitude_squared = target->movement_direction_x * target->movement_direction_x +
                                            target->movement_direction_z * target->movement_direction_z;
                        if (magnitude_squared > maximum_speed * maximum_speed) {
                            length = maximum_speed / NuFsqrt(magnitude_squared);
                            target->movement_direction_x = length * target->movement_direction_x;
                            target->movement_direction_z = length * target->movement_direction_z;
                        }
                    }
                    AddGameDebrisRot((APIDEBRISSYS_s *)((Unk4c3920World *)WORLD)->p138, effect, &points[point],
                                     ParticlesPerSecond(10.0f, FRAMETIME), 0, 0);
                    if (g_unk009cb094 <= 0.0f && object->anim_blending == 0 && object->character_context != 5 &&
                        object->character_context != 0x10 && object->character_context != 0xd && object->character_context != 0xe &&
                        !ObjBlocking((GameObject_s *)object) && target->character_context != 5 && target->character_context != 0x10 &&
                        target->character_context != 0xd && target->character_context != 0xe && !ObjBlocking((GameObject_s *)target)) {
                        GameAudio_PlaySfx(0x57, &points[point], 0, 0);
                        g_unk009cb094 = (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.3f + 0.3f);
                        NewRumble(object->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                        NewRumble(target->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                    }
                }
                distance = NuVecDistSqr(&object->collision_position, &target->collision_position, NULL);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = target;
                    nearest_point = point;
                }
            }
        }
        if (nearest != NULL && (object->sabre_flags & 4) != 0) {
            AddGameDebris((APIDEBRISSYS_s *)(((Unk4c3920World *)WORLD)->p138), effect, &points[nearest_point]);
            if (!CannotKill((Obj005dfb50 *)nearest) && !ObjBlocking((GameObject_s *)nearest)) {
                i32 damage = object->sabre_damage;
                if (damage > 0 && nearest->player_active) {
                    damage = 1;
                    if (object->player_active && Player_HasDoubleWeaponDamage((GameObject_s *)object)) {
                        damage = 2;
                    }
                }
                ObjHitObj((GameObject_s *)object, (GameObject_s *)nearest, damage, ObjHitObj_Flags((GameObject_s *)object) | 0x100, 0, 1);
            } else {
                NewRumble(object->pad->bound_pad, 0.5f, 0);
                NewRumble(nearest->pad->bound_pad, 0.5f, 0);
            }
            return;
        }
        if ((object->player_active || (object->flags_140c & 0x400) != 0 || object->use_action == 5) && (object->sabre_flags & 4) != 0) {
            if (!object->player_active && object->model_draw_result == 0) {
                if (object->blowup_target != NULL) {
                    if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)object->blowup_target, 1, -1, 1, NULL, 1) && g_unk00962144 != 0) {
                        u8 *found = Unk_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
                        if (found != NULL) {
                            i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                            if (sfx != -1) {
                                GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                            }
                        }
                    }
                    AlertSurroundingCreatures((GameObject_s *)object, &points[0], 1);
                }
                return;
            }
            if (GizmoBlowUp_Hit((GameObject_s *)object, points, 3, object->sabre_collision_radius, &minimum, &maximum, NULL, 0, NULL)) {
                for (i = 0; i < 3; ++i) {
                    AddGameDebris((APIDEBRISSYS_s *)(((Unk4c3920World *)WORLD)->p138), effect, &points[i]);
                }
                NewRumble(object->pad->bound_pad, 0.75f, 0);
                if (g_unk00962144 != 0) {
                    u8 *found = Unk_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
                    if (found != NULL) {
                        i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                        if (sfx != -1) {
                            GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                        }
                    }
                }
                return;
            }
        }
    }
    if ((object->sabre_flags & 6) != 0) {
        PART_s *part = HitParts((GameObject_s *)object, points, 3, object->sabre_collision_radius, &minimum, &maximum, 0x8000008);
        if (part != NULL) {
            if ((*(u32 *)((u8 *)part + 0x10c) & 8) == 0) {
                KillPart(part, 0);
            } else {
                DeflectPart(part, (Deflector00435ea0 *)object, ForceThrowSpeed, ForceThrowGravity, 0, effect);
            }
            AlertSurroundingCreatures((GameObject_s *)object, &points[0], 0);
        }
    }
}

i32 rtlDynamicSetPos(i32 id, nuvec_s *position);
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
i32 rtlDynamicSetColours(i32 id, nuvec_s *colour, nuvec_s *secondary);

struct BladeColour {
    u8 pad0[6];
    u8 colour[3];
    u8 pad9[7];
};

struct StreakConfig {
    u8 pad0[0x1f8];
    i8 streak_joints[4][2];
};

struct Unk4c52d0Sub {
    char pad0[4];
    u8 flag;
};

struct Unk4c52d0 {
    char pad0[0x129c];
    Unk4c52d0Sub *a;
    char pad1[0x12c8 - 0x12a0];
    Unk4c52d0Sub *b;
};

struct Unk4c51e0V3 {
    i32 a, b, c;
};

struct Unk4c51e0Src {
    Unk4c51e0V3 v;
    f32 d, e, f;
    char pad1[4];
    i32 g;
    u16 h;
    u8 i;
    char pad2[0x2c - 0x23];
};

struct Unk4c51e0Dst {
    Unk4c51e0V3 v;
    f32 d, e, f;
    u16 g;
    char pad0[2];
    i32 h;
    u16 i;
    u8 j;
    char pad1;
    i32 k;
    char pad2[4];
};

struct Unk4c51e0Table {
    char pad0[0x4c];
    Unk4c51e0Src src[2];
};

struct Unk4c51e0Inner {
    char pad0[0x24];
    Unk4c51e0Table *table;
};

struct Unk4c51e0 {
    char pad0[0x54];
    Unk4c51e0Inner *inner;
    char pad1[0x12a0 - 0x58];
    Unk4c51e0Dst dst[2];
};

struct Unk4c6980Obj {
    u8 pad0[0x1f8];
    u32 flags1f8;
    u8 pad1fc[0x9db - 0x1fc];
    u8 b9db;
    u8 pad9dc[0xb64 - 0x9dc];
    i32 ib64;
    i32 ib68;
    u8 padb6c[0x130c - 0xb6c];
    u32 flags130c;
};

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

struct nuvec_s;
i32 GameAudio_GetSfxId(i32 sfx);
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);

struct Unk4c5300Fx {
    i32 kind;
    u8 b4;
    u8 b5;
    u8 pad6[0xa];
    VuVec pos10;
    VuVec dir20;
    f32 f30;
    f32 f34;
    f32 f38;
    u32 pad3c;
    f32 f40;
    u32 pad44;
    nuvec_s v48;
};

struct Unk4c5300Slot {
    Unk4c5300Fx *fx; // 0x00
    nuvec_s v;       // 0x04
    f32 f10;         // 0x10, asin argument
    f32 a;           // 0x14
    f32 b;           // 0x18
    u16 ang;         // 0x1c
    u16 pad1e;
    i32 spin; // 0x20
    u16 rotx; // 0x24
    i8 idx;   // 0x26
    u8 pad27;
    nuvec_s *target; // 0x28
};

struct Unk4c5300Joint {
    u32 m[12];
    nuvec_s pos;
    u32 pad3c;
};

struct Unk4c5300Obj {
    char pad0[0x50];
    u32 *p50;
    char pad54[0x80 - 0x54];
    nuvec_s pos80;
    char pad8c[0x246 - 0x8c];
    u16 s246;
    char pad248[0x9db - 0x248];
    u8 b9db;
    char pad9dc[0xb98 - 0x9dc];
    Unk4c5300Joint joints[1];
    char padbd8[0x129c - 0xbd8];
    Unk4c5300Slot slots[2];
};
struct Cam00705500 *NuDynamicLightAlloc(void);

static __inline void Unk4c5300_SetCone(Unk4c5300Fx *fx, f32 sin) {
    fx->f38 = Jumping_AcosFromSin(sin) * 0.0054931640625;
    fx->f40 = 1.0f;
}

static __inline void Unk4c5300_SetRange(Unk4c5300Fx *fx) {
    fx->f30 = g_943444;
    fx->f34 = g_943440;
}

static __inline void Unk4c5300_SetPos(Unk4c5300Fx *fx, nuvec_s *pos) {
    fx->pos10 = VuVec(*pos, 1.0f);
}

static __inline void Unk4c5300_SetColour(Unk4c5300Fx *fx, nuvec_s *colour) {
    fx->v48 = *colour;
}

static __inline void Unk4c5300_SetDir(Unk4c5300Fx *fx, nuvec_s *dir) {
    fx->dir20 = VuVec(*dir, 1.0f);
}

#define JF(T, o) (*(T *)(obj + (o)))

// from lb1 batman/move_unk.cpp
struct GAMEPAD_s;
struct Unk426f80Obj;
struct Unk_GameObject50;
struct Unk_GameObject54;
struct Unk426f80Obj;

typedef struct nuvec_sLb1_578890 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_578890;

struct GameObject_sLb1_578890;

struct GameObject_sLb1_578890 {
    u8 pad00[0x50];
    Unk_GameObject50 *p50; // 0x50
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x4];
    nuvec_sLb1_578890 position; // 0x5c
    nuvec_sLb1_578890 velocity; // 0x68
    u8 pad74[0xc];
    nuvec_sLb1_578890 collision_position; // 0x80
    u8 pad8c[0x150];
    f32 radius; // 0x1dc
    u8 pad1e0[0x18];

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

    u8 pad200[0x46];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    char b24c;       // 0x24c
    i8 ground_flags; // 0x24d
    u8 pad24e[0x232];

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

    u8 pad484[0x380];
    f32 context_timer; // 0x804
    f32 f990;          // 0x808
    u8 pad80c[0x4];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    i16 s9d2;              // 0x84a
    u8 pad84c[0x5];
    u8 context_phase;       // 0x851
    u8 big_jump_animation;  // 0x852
    char character_context; // 0x853
    u8 pad854;
    u8 b9dd; // 0x855
    u8 pad856[0x6];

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

    u8 pad860[0xec];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1_578890 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1_578890 launch_origin;
            nuvec_sLb1_578890 v964; // 0x964
        };

        nuvec_sLb1_578890 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad970[0x18];
    f32 f988; // 0x988
    u8 pad98c[0x84];
    numtx_s locator_matrices[20]; // 0xa10
    u8 padf10[0x94];
    GAMEPAD_s *p112c; // 0xfa4
    u8 padfa8[0x90];
    f32 ground_contact_grace_timer; // 0x1038
    u8 pad103c[0x14];
    f32 weapon_scale; // 0x1050
    u8 pad1054[0x7b8];
    f32 combo_input_timer; // 0x180c
    u8 pad1810[0x3c];
    f32 f1228; // 0x184c
    u8 pad1850[0x4];
    f32 nearby_floor_distance; // 0x1854
    u8 pad1858[0x8];
    f32 fall_animation_timer; // 0x1860
    u8 pad1864[0xc0];
    i16 s1300; // 0x1924
    i16 s1302; // 0x1926
    u8 pad1928[0x8];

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

    u8 pad1938[0x20];
    i8 blade; // 0x1958
    u8 pad1959[0xd7];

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

    u8 pad1a40[0x194];
    i16 character_id; // 0x1bd4
    u8 pad1bd6[0x7a];
    i16 s162c; // 0x1c50
    u8 pad1c52[0x1a];
};

typedef struct CHEAT_sLb1_578890 {
    u8 pad00[0x8];
    u64 flags; // 0x8
} CHEAT_sLb1_578890;

enum CheatIndexLb1_578890 {
    CHEAT_EXTRATOGGLELb1_578890,
    CHEAT_POOLb1_578890,
    CHEAT_DISGUISESLb1_578890,
    CHEAT_DAISYCHAINSLb1_578890,
    CHEAT_C3POBITSLb1_578890,
    CHEAT_TOWDEATHSTARLb1_578890,
    CHEAT_SILHOUETTESLb1_578890,
    CHEAT_BEEPBEEPLb1_578890,
    CHEAT_HITBUBBLESLb1_578890,
    CHEAT_ICERINKLb1_578890,
    CHEAT_SUPERGONKLb1_578890,
    CHEAT_POOMONEYLb1_578890,
    CHEAT_WALKIETALKIEDISABLELb1_578890,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAPLb1_578890,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECTLb1_578890,
    CHEAT_EXPLODINGBLASTERBOLTSLb1_578890,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMBLb1_578890,
    CHEAT_SUPERASTROMECHLb1_578890,
    CHEAT_SUPERJEDISLAMLb1_578890,
    CHEAT_SUPERTHERMALDETONATORLb1_578890,
    CHEAT_DEFLECTBOLTSLb1_578890,
    CHEAT_DARKSIDELb1_578890,
    CHEAT_SUPERBLASTERSLb1_578890,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRESLb1_578890,
    CHEAT_TRACTORBEAMLb1_578890,
    CHEAT_INVINCIBILITYLb1_578890,
    CHEAT_SCOREX2Lb1_578890,
    CHEAT_SELFDESTRUCTLb1_578890,
    CHEAT_FASTBUILDLb1_578890,
    CHEAT_SCOREX4Lb1_578890,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6Lb1_578890,
    CHEAT_SUPERZAPPERLb1_578890,
    CHEAT_ROCKETSLb1_578890,
    CHEAT_SCOREX8Lb1_578890,
    CHEAT_SUPEREWOKCATAPULTLb1_578890,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10Lb1_578890,
    CHEAT_FASTDIGLb1_578890,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZELb1_578890,
    CHEAT_IMMUNETOFREEZELb1_578890,
    CHEAT_EXTRAHEARTSLb1_578890,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATSLb1_578890,
    CHEAT_MOREDETONATORSLb1_578890,
    CHEAT_GLIDESLAMLb1_578890,
    CHEAT_MAGNETMOVELb1_578890,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOYLb1_578890,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTORLb1_578890,
    CHEAT_FASTGRAPPLELb1_578890,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

struct numtx_s;
struct nuvec_sLb1_578890;
typedef struct nuvec_sLb1_578890 NUVECLb1_578890;

float NuVecDist(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef f32 (*NuVecDist_fn)(NUVECLb1_578890 *v0, NUVECLb1_578890 *v1, NUVECLb1_578890 *d);
void NuVecAdd(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVECLb1_578890 *out, NUVECLb1_578890 *a, NUVECLb1_578890 *b);
void NuVecScale(struct nuvec_s *, struct nuvec_s *, float);
typedef void (*NuVecScale_fn)(NUVECLb1_578890 *out, NUVECLb1_578890 *v, float s);
int qrand(void);
extern struct CHEAT_s g_unk00dfb180[];
extern i16 g_unk00941770[4][8];
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);
extern struct nuvec_s v000;
i32 qrand(void);
i32 rtlDynamicEnable(i32 id, i32 enabled);
int Cheat_IsOn(struct CHEAT_s *);
typedef i32 (*Cheat_IsOn_fn)(CHEAT_sLb1_578890 *cheat);
i32 FUN_00465310(Unk426f80Obj *obj);
int rtlDynamicSetPos(int, struct nuvec_s *);
typedef i32 (*rtlDynamicSetPos_fn)(i32 id, nuvec_sLb1_578890 *position);
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
int rtlDynamicSetColours(int, struct nuvec_s *, struct nuvec_s *);
typedef i32 (*rtlDynamicSetColours_fn)(i32 id, nuvec_sLb1_578890 *colour, nuvec_sLb1_578890 *secondary);

struct BladeColourLb1_578890 {
    u8 pad00[0x6];
    u8 colour[3]; // 0x6
    u8 pad09[0x7];
};

struct StreakConfigLb1_578890 {
    u8 pad00[0x1f8];
    i8 streak_joints[4][2]; // 0x1f8
};

void FUN_00578890(GameObject_sLb1_578890 *go) {
    char *o = (char *)go;
    if (*(i32 *)(o + 0x1908) != -1) {
        nuvec_sLb1_578890 colour;
        nuvec_sLb1_578890 position;
        nuvec_sLb1_578890 delta;
        char *target;
        if (*(u8 *)(o + 0x9db) == 0x1b && (*(u32 *)(o + 0x1a3c) & 0x100) != 0 && (*(u32 *)(o + 0x1a3c) & 0x400) == 0 &&
            (target = *(char **)(o + 0x820)) != 0) {
            f32 radius;
            rtlDynamicEnable(*(i32 *)(o + 0x1908), 1);
            radius =
                (f32)(((NuVecDist_fn)NuVecDist)((nuvec_sLb1_578890 *)(target + 0x1ff0), (nuvec_sLb1_578890 *)(o + 0x1ff0), &delta) * 0.5);
            rtlDynamicSetRadii(*(i32 *)(o + 0x1908), radius, (f32)(radius + 0.5));
            colour.x = 0.0f;
            colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
            colour.z = colour.y;
            ((rtlDynamicSetColours_fn)rtlDynamicSetColours)(*(i32 *)(o + 0x1908), &colour, 0);
            position.x = (f32)(delta.x * 0.5 + *(f32 *)(o + 0x1ff0));
            position.y = (f32)(delta.y * 0.5 + *(f32 *)(o + 0x1ff4));
            position.z = (f32)(delta.z * 0.5 + *(f32 *)(o + 0x1ff8));
            ((rtlDynamicSetPos_fn)rtlDynamicSetPos)(*(i32 *)(o + 0x1908), &position);
        } else if (*(f32 *)(o + 0x17fc) > 0.0f && *(u8 *)(o + 0x1a52) != 0) {
            i32 i;
            i32 point_count;
            f32 radius;
            f32 brightness;
            i32 blade;
            position = (*(nuvec_sLb1_578890 *)&v000);
            point_count = 0;
            for (i = 0; i < 4; ++i) {
                StreakConfigLb1_578890 *data;
                i32 first;
                i32 second;
                if (*(u8 *)(o + 0x258) == 0 || (*(u32 *)(o + 0x1a3c) & 0x20000000) == 0) {
                    continue;
                }
                data = *(StreakConfigLb1_578890 **)(*(char **)(o + 0x1fd0) + 0x2c);
                first = data->streak_joints[i][0];
                if (first == -1 || *(i32 *)(*(char **)(o + 0x1fcc) + 0x14 + first * 4) == 0) {
                    continue;
                }
                second = data->streak_joints[i][1];
                if (second == -1 || *(i32 *)(*(char **)(o + 0x1fcc) + 0x14 + second * 4) == 0) {
                    continue;
                }
                ((NuVecAdd_fn)NuVecAdd)(&position, &position, (nuvec_sLb1_578890 *)(o + 0xbc8 + first * 20));
                ((NuVecAdd_fn)NuVecAdd)(&position, &position, (nuvec_sLb1_578890 *)(o + 0xbc8 + second * 20));
                point_count += 2;
            }
            if (point_count <= 0) {
                return;
            }
            ((NuVecScale_fn)NuVecScale)(&position, &position, 1.0f / point_count);
            rtlDynamicEnable(*(i32 *)(o + 0x1908), 1);
            radius = (f32)(*(f32 *)(o + 0x1804) * 3.0 * *(f32 *)(o + 0x17fc) * *(f32 *)(o + 0x2018));
            rtlDynamicSetRadii(*(i32 *)(o + 0x1908), (f32)(radius + 0.25), (f32)(radius + 0.5));
            brightness = qrand() < 0x8000 ? 0.003921569f : 0.007843138f;
            blade = -1;
            if (*(i8 *)(o + 0x6c) != -1 && ((Cheat_IsOn_fn)Cheat_IsOn)(&((CHEAT_sLb1_578890 *)&g_unk00dfb180)[CHEAT_DARKSIDELb1_578890])) {
                blade = 0;
            } else if (*(i8 *)(o + 0x6c) != -1 && FUN_00465310((Unk426f80Obj *)go)) {
                blade = 3;
            } else {
                blade = *(i8 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x1f4);
            }
            if (blade != -1) {
                colour.x = ((BladeColourLb1_578890 *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[0] * brightness;
                colour.y = ((BladeColourLb1_578890 *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[1] * brightness;
                colour.z = ((BladeColourLb1_578890 *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[2] * brightness;
            }
            ((rtlDynamicSetColours_fn)rtlDynamicSetColours)(*(i32 *)(o + 0x1908), &colour, 0);
            ((rtlDynamicSetColours_fn)rtlDynamicSetColours)(*(i32 *)(o + 0x1908), &colour, 0);
            ((rtlDynamicSetPos_fn)rtlDynamicSetPos)(*(i32 *)(o + 0x1908), &position);
        }
    }
}

i32 Unk_00579000(void) {
    return 0;
}

#undef JF

static void Unk_PlaySfx59(char *obj) {
    FUN_005a0300(GameAudio_GetSfxId(0x59), obj, (nuvec_s *)(obj + 0x80), 0);
}

struct Unk0063a5a0View;
void FUN_0063a5a0(Unk0063a5a0View *o, u8 v);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);

f32 AnimStopFrame(CHARACTERMODEL_s *model, i32 animation);
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
struct Unk0063a2a0Obj;
void FUN_0063a2a0(Unk0063a2a0Obj *obj);
void SlowWeaponOut(GameObject_s *object);
void SlowWeaponIn(GameObject_s *object);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern i32 g_unk00962144;

#define OF(T, off) (*(T *)((char *)object + (off)))
#define ANIMS ((void **)object->character_model->model_data_b)
// The hit strength is passed as a whole int here.
#define COMBO_HIT(o, v) ((void (*)(Unk0063a5a0View *, i32))FUN_0063a5a0)((Unk0063a5a0View *)(o), (v))

#undef COMBO_HIT
#undef ANIMS
#undef OF

void Unk_ResetJumpCamera(Unk4c6980Obj *obj, i32);

struct Unk4c6e90Pos {
    f32 x, y, z, w;
};

struct Unk4c6e90Slot {
    char pad0[0x14];
    i32 v14[1];
};

struct Unk4c6e90Info {
    char pad0[0x208];
    char i208;
    char i209;
};

struct Unk4c6e90Mid {
    char pad0[0x24];
    Unk4c6e90Info *p24;
};

struct Unk4c6e90Obj {
    char pad0[0x50];
    i32 *p50;
    Unk4c6e90Mid *p54;
    char pad58[0x28];
    Unk4c6e90Pos v80;
    char pad8c[0xbc8 - 0x8c];
    Unk4c6e90Pos tab[1];
};

struct Unk4c6e90V3 {
    i32 a, b, c;
};

static void FUN_004c69f0(JObj *object, JForce *force, u8 *animation) {
    object->flags_130c |= 0x100000;
    if (animation != NULL) {
        object->glow_pending = (u32)animation;
        object->glow_pending_kind = 1;
        if (force != NULL) {
            object->glow_radius = force->horizontal_range;
        } else {
            object->glow_radius = 1.0f;
        }
        nuvec_s *pos = NuSpecialGetDrawPos((nuhspecial_s *)(animation + 4));
        SetHeadTarget((struct HeadObj *)object, pos, 2, 2.0f, 5.0f, 10.0f);
    } else {
        object->glow_pending = (u32)force;
        object->glow_pending_kind = 0;
        if (force != NULL) {
            SetHeadTarget((struct HeadObj *)object, &force->file_position, 2, 2.0f, 5.0f, 10.0f);
        }
    }
    if (force != NULL) {
        SetHeadTarget((struct HeadObj *)object, &force->file_position, 2, 2.0f, 5.0f, 10.0f);
    }
}

i32 GizForce_Complete(GIZFORCE_s *force);
i32 Unk_HasMatchingListId(struct UnkIdObj *obj, struct UnkIdSrc *src);
struct AiAlertObj;
void AlertSurroundingCreatures(GameObject_s *obj, struct nuvec_s *pos, i32 flag);
u16 GizForces_AngleToForce(nuvec_s *position, GIZFORCE_s *force);
i32 FUN_00489c60(GIZFORCESYS_s *system, GameObject_s *game_object);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
#define JF(T, o) (*(T *)(obj + (o)))

#undef JF

void ForceLightning_Origin(GameObject_s *obj_, nuvec_s *out_, nuvec_s *p_);

struct Unk4c6fa0Tgt {
    char pad0[0xe8];
    f32 fe8;
    char padec[0x216 - 0xec];
    u8 b216;
};

struct Unk4c6fa0Obj {
    char pad0[0x1fc];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    u8 b24c;
    char pad24d[0x9a8 - 0x24d];
    Unk4c6fa0Obj *p9a8;
    char pad9ac[0x9db - 0x9ac];
    i8 b9db;
    char pad9dc[0x1140 - 0x9dc];
    Unk4c6fa0Tgt *p1140;
};

void Unk_ResetJumpCamera(Unk4c6980Obj *obj, i32);

void FUN_004c6fa0(GameObject_s *obj_, i32 arg);

struct MoveCharData {
    union {
        i32 anims[1]; // 0x00, indexed by animation
        char pad0[0x14];
    };

    i32 i14; // 0x14
    char pad18[0xac - 0x18];
    i32 i0ac; // 0xac
    char pad0b0[0x104 - 0xb0];
    i32 i104; // 0x104
    char pad108[0x14c - 0x108];
    i32 i14c; // 0x14c
    i32 i150; // 0x150
    char pad154[0x164 - 0x154];
    i32 i164; // 0x164
    char pad168[0x1ac - 0x168];
    i32 i1ac; // 0x1ac
    char pad1b0[0x2d8 - 0x1b0];
    i32 i2d8; // 0x2d8
    char pad2dc[0x2e4 - 0x2dc];
    i32 i2e4; // 0x2e4
};

struct MoveCharConfig {
    char pad0[0xbc];
    f32 hover_height; // 0xbc
    char padc0[0x13c - 0xc0];
    u32 flags_13c; // 0x13c
    char pad140[4];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    char pad14c[0x1f0 - 0x14c];
    i8 aim_locator; // 0x1f0
    char pad1f1[0x212 - 0x1f1];
    i8 rocket_locator; // 0x212
};

struct MoveCharacter {
    char pad0[0x10];
    u32 model_flags; // 4
    char pad8[0x10];
    MoveCharConfig *config; // 0x24
};

struct MoveModel {
    char pad0[0xc];
    MoveCharData *data; // 0xc
    char pad10[4];
    void *points_of_interest[1]; // 0x14
};

struct MovePad {
    nupad_s *bound_pad; // 0x00
    char pad4[8 - 4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    char pad2c[0x5a - 0x2c];

    union {
        u8 runtime_flags; // 0x5a

        struct {
            u8 low_flags : 4;
            u8 forced_flag : 1;
        } bits;

        struct {
            u16 low_flags : 4;
            u16 forced_flag : 1;
        } wbits;
    };
};
struct MoveObj;

struct MoveThrowAnimSet {
    char pad0[8];
    u8 object_count; // 8
    char pad9[0x24 - 9];
    void *objects; // 0x24 (entries hold the special handle at +4)
};

struct MoveThrowForce {
    char pad0[0x28];
    MoveThrowAnimSet *anim_set; // 0x28
    char pad2c[0x38 - 0x2c];
    MoveObj *using_object; // 0x38
    char pad3c[0x74 - 0x3c];
    u8 config_flags; // 0x74
};
struct MoveGlowPart;

// Local view of the player object: only the fields these functions use.
struct MoveGlow {
    nuvec_s glow_position; // +0xb58
    void *glow_object;     // +0xb64
    void *glow_pending;    // +0xb68
    f32 glow_alpha;        // +0xb6c
    f32 glow_target;       // +0xb70
    f32 glow_recovery;     // +0xb74
    f32 glow_radius;       // +0xb78
    f32 glow_hold;         // +0xb7c
    i16 glow_model;        // +0xb80
    u8 glow_kind;          // +0xb82
    u8 glow_pending_kind;  // +0xb83
};

struct MoveAnimPacket {
    i32 pad[12];
};

struct MoveObj {
    char pad0[0x8];
    MoveAnimPacket anim_packet; // 0x08
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    char pad3a[0x3e - 0x3a];
    u16 animation_index; // 0x3e
    char pad40[0x1f86];
    i16 requested_animation; // 0x42
    char pad44[0x4];
    MoveModel *model;              // 0x50
    MoveCharacter *character_data; // 0x54
    u16 facing_angle;              // 0x58
    u16 move_angle;                // 0x5a
    nuvec_s position;              // 0x5c
    f32 velocity_x;                // 0x68
    f32 velocity_y;                // 0x6c
    f32 velocity_z;                // 0x70
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    char pad180[0x188 - 0x180];
    f32 f188; // 0x188
    char pad18c[0x194 - 0x18c];
    f32 upper_y; // 0x194
    char pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    char pad1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0

    union {
        u8 flags_1f8; // 0x1f8
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc; // 0x1fc

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1; // 0x80
            u32 mid : 4;
            u32 character : 1; // 0x1000
        } b1fc;
    };

    char pad200[0x2];
    i8 player_index;          // 0x24c
    u8 ground_flags;          // 0x24d
    u8 previous_ground_flags; // 0x24e
    char pad24f[0x254 - 0x24f];
    u8 model_draw_result; // 0x254
    char pad255[2];
    u8 dead; // 0x257
    char pad258[1];
    u8 object_id; // 0x259
    char pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y; // 0x8b8
    char pad8bc[0x94c - 0x8bc];
    f32 external_force_x; // 0x94c
    f32 external_force_y; // 0x950
    f32 external_force_z; // 0x954
    char pad958[0x988 - 0x958];
    f32 context_hover_target_y; // 0x988
    f32 context_timer;          // 0x98c
    char pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    char pad99c[0x9a8 - 0x99c];
    MoveObj *force_target; // 0x9a8
    char pad9ac[0x9bc - 0x9ac];
    MoveGlowPart *force_throw_part; // 0x9bc
    char pad9c0[0x9d0 - 0x9c0];
    i16 context_animation; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    char pad9da[0x9db - 0x9da];

    union {
        u8 character_context; // 0x9db
        i8 context_id;
    };

    char pad9dc[0x9df - 0x9dc];
    u8 action_movement_state; // 0x9df
    char pad9e0[0x9e2 - 0x9e0];
    i8 hit_variant; // 0x9e2
    char pad9e3;

    union {
        u32 context_variant_flags; // 0x9e4

        struct {
            u32 low : 9;
            u32 b9 : 1; // 0x200
        } v9e4;
    };

    char pad9e8[0xb58 - 0x9e8];
    MoveGlow glow; // 0xb58
    char padb84[0x1108 - 0xb84];
    nuvec_s attack_target_position; // 0x1108
    u32 attack_target_velocity[3];  // 0x1114
    char pad1120[0x112c - 0x1120];
    MovePad *pad; // 0x112c
    char pad1130[0x1160 - 0x1130];
    MoveObj *parent_object; // 0x1160
    i32 parent_mode;        // 0x1164
    char pad1168[0x11b4 - 0x1168];
    MoveObj *force_throw_target; // 0x11b4
    char pad11b8[4];
    MoveObj *force_action_target; // 0x11bc

    f32 ground_contact_grace_timer; // 0x11c0
    char pad11c4[0x11c8 - 0x11c4];
    f32 airborne_input_timer; // 0x11c8
    char pad11cc[0x11d4 - 0x11cc];
    f32 communicate_blend; // 0x11d4
    char pad11d8[0x1204 - 0x11d8];
    f32 quick_shoot_timer; // 0x1204
    char pad1208[0x120c - 0x1208];
    f32 hud_icon_timer; // 0x120c
    char pad1210[0x1230 - 0x1210];
    f32 nearby_floor_distance; // 0x1230
    char pad1234[0x123c - 0x1234];
    f32 fall_animation_timer; // 0x123c
    char pad1240[0x127c - 0x1240];
    f32 f127c; // 0x127c
    char pad1280[0x12f6 - 0x1280];
    u16 force_heading; // 0x12f6
    char pad12f8[0x130c - 0x12f8];

    union {
        u32 flags_e20; // 0x130c

        struct {
            u32 low : 7;
            u32 choke : 1;          // 0x80
            u32 lightning : 1;      // 0x100
            u32 take_over : 1;      // 0x200
            u32 highlight_only : 1; // 0x400
            u32 mid : 9;
            u32 glowing : 1; // 0x100000
        } e20;
    };

    u32 flags_e24; // 0x1310
    char pad1314[0x131b - 0x1314];
    char rocket_shot_fired; // 0x131b
    u8 jump_variant_state;  // 0x131c
    char pad131d[0x1323 - 0x131d];
    u8 bolt_fire_phase; // 0x1323
    char pad1324[0x140c - 0x1324];
    u32 portal_flags; // 0x140c
    u32 flags_1410;   // 0x1410
    u32 flags_ef0;    // 0x1414
    char pad1418[0x1440 - 0x1418];
    f32 target_velocity_x; // 0x1440
    char pad1444[4];
    f32 target_velocity_z; // 0x1448
    char pad144c[0x1464 - 0x144c];
    f32 facing_x; // 0x1464
    char pad1468[4];
    f32 facing_z; // 0x146c
    char pad1470[0x1548 - 0x1470];
    f32 reflection_height; // 0x1548
    char pad154c[0x15b0 - 0x154c];
    i16 character_id; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1;
    u8 movement_mode;      // 0x15c2
    u8 reflection_enabled; // 0x15c3
    u8 reflection_active;  // 0x15c4
    char pad15c5;
    u8 max_hitpoints; // 0x15c6
    i8 current_hp;    // 0x15c7
    char pad15c8[0x1618 - 0x15c8];
    MoveThrowForce *gizforce_target; // 0x1618
    char pad161c[0x1624 - 0x161c];
    void *gizforce_target_object; // 0x1624
    char pad1628[0x162c - 0x1628];
    u16 default_idle; // 0x162c
};

struct MoveGlowPart {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0xe0 - 0x3c];
    f32 glow_radius; // 0xe0
    char pade4[0x148 - 0xe4];
    u32 active; // 0x148
    char pad14c[0x150 - 0x14c];
    i32 special; // 0x150
};

void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos, nuvec_s *dir, i32 col, f32 endw, f32 len);
void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble, nuvec_s *start, nuvec_s *delta, i32 colour, f32 end_width,
                f32 length);

static inline f32 MoveFabs(f32 value);
i32 CurrentAnim(ANIMPACKET_s *packet);
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
extern i32 FreePlay;

struct MoveCInfo {
    char pad0[8];
    u64 flags; // 0x08
};

void PlayHurtSfx(GameObject_s *object);
void KillRumble(GameObject_s *object);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);
void SetFlicker(GameObject_s *object, f32 duration);
i32 CurrentAnim(void *packet);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);
void NewBuzz(nupad_s *pad, float duration, i32 a);
struct GameObject_s;
struct GameObject_s;

struct ANIMPACKET_s;
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration, float speed);
void NewBuzz(void *pad, f32 time, i32 frames);

struct MoveObjectSys {
    char pad0[8];
    u64 line_of_sight[1]; // 0x08
};

i32 SuperWeirdo(GameObject_s *object);
void PlayGruntSfx(GameObject_s *object);

i32 SuperWeirdo(GameObject_s *object);

struct Obj005dfb50;
i32 CannotKill(Obj005dfb50 *obj);

struct MvInner {
    char pad0[0x13c];
    u8 b13c;
    char pad13d[0x144 - 0x13d];
    u32 f144;
};

struct MvLink {
    char pad0[4];
    u32 f4;
    char pad8[0x24 - 8];
    MvInner *p24;
};

struct MvObj {
    char pad0[0x54];
    MvLink *p54;
    char pad58[0x1fc - 0x58];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    u8 b24c;
    char pad24d[0x257 - 0x24d];
    u8 b257;
    char pad258[0x140c - 0x258];
    u32 f140c;
};

static u32 Move_CanGrab(MvObj *o, MvObj *a, MvObj *b) {
    if ((o->f1fc & 1) && (o->f1fc & 0x1000) && o->b257 == 0 && o != a && o != b && o->b24c == 0xff && !(o->f140c & 0x80000000) &&
        CannotKill((Obj005dfb50 *)o) == 0) {
        MvLink *l = o->p54;
        if ((l->f4 & 0x4002010) == 0x10 && !(l->p24->b13c & 0x40)) {
            return ~(l->p24->f144 >> 21) & 1;
        }
    }
    return 0;
}

extern i16 *g_unk00ac7464;
void Arcade_AIKilled(i32 p);
void Arcade_AIKilled(i32 player);

// from saga-pc legogame/move.cpp ForcePushed_MoveCode (object in edi)
static void ForcePushed_MoveCode(MoveObj *object) {
    MoveObj *source;
    i16 angle;
    if (object->character_context != 0x1c) {
        return;
    }
    source = object->force_target;
    if (source == NULL || source->character_context != 0x1b || (source->flags_e20 & 0x100) != 0 || (object->flags_e20 & 0x80) != 0 ||
        (object->flags_e20 & 0x200) != 0) {
        return;
    }
    if (object->action_movement_state == 4 && Cheat_IsOn(&g_unk00dfb180[CHEAT_MAGICPULL])) {
        if ((source->collision_identity_mask & object->collision_contact_mask) != 0) {
            angle = (i16)NuAtan2D(source->collision_position.x - object->collision_position.x,
                                  source->collision_position.z - object->collision_position.z);
            g_unk00ac7464 = &angle;
            if (ObjHitObj(NULL, (GameObject_s *)object, -1, 0, 0, 1) == 2) {
                NewRumble(source->pad->bound_pad, 0.5f, 0);
                NewBuzz(source->pad->bound_pad, 0.1f, 0);
                GameCam_HitJudder();
            }
        }
    } else if (Unk009cb0e0 != 0) {
        MoveObj *target = (MoveObj *)Obj;
        i32 index;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, target = (MoveObj *)((u8 *)target + 0x1648)) {
            if (!Move_CanGrab((MvObj *)target, (MvObj *)object, (MvObj *)source)) {
                continue;
            }
            if ((target->collision_identity_mask & object->collision_contact_mask) == 0) {
                continue;
            }
            angle = (i16)NuAtan2D(target->collision_position.x - object->collision_position.x,
                                  target->collision_position.z - object->collision_position.z);
            g_unk00ac7464 = &angle;
            if (ObjHitObj(NULL, (GameObject_s *)target, -1, 0, 0, 1) != 2) {
                continue;
            }
            if ((source->player_index == 0 || source->player_index == 1) && target->player_index == -1 && Arcade != 0) {
                Arcade_AIKilled(source->player_index);
            }
            NewRumble(source->pad->bound_pad, 0.5f, 0);
            NewBuzz(source->pad->bound_pad, 0.1f, 0);
            GameCam_HitJudder();
        }
    }
}

extern const f32 ForcePushApproachInnerSquare;

struct MvFaceTarget {
    char pad0[0x9db];
    u8 b9db;
    char pad9dc[0x130c - 0x9dc];
    u32 f130c;
};

struct MvFaceObj {
    char pad0[0x5a];
    u16 f5a;
    char pad5c[0x68 - 0x5c];
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x9a8 - 0x74];
    MvFaceTarget *p9a8;
    char pad9ac[0x9df - 0x9ac];
    u8 b9df;
};

i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

struct MvPair {
    char pad0[0x9a8];
    MvFaceTarget *p9a8;
    char pad9ac[0x9db - 0x9ac];
    u8 b9db;
    char pad9dc[0x9df - 0x9dc];
    u8 b9df;
};

extern i32 Unk00960e5c;

struct Part8380 *FindPartBySpecial(nuhspecial_s *special);
// Out-of-line helpers behind ILT thunks (0x4013ca etc. target 0x443e60, ...).
PART_s *GizForce_Throw(GameObject_s *object, GIZFORCE_s *force, f32 speed, f32 gravity, i32 unused);

// from saga-pc legogame/move.cpp ForceThrowCode (object in eax, pressed on
// the stack)
static void ForceThrowCode(MoveObj *object, i32 pressed) {
    f32 distance = 1.0e9f;
    MoveGlowPart *part;
    if (object->character_context == 0x12) {
        f32 previous;
        f32 remaining;
        f32 speed;
        f32 gravity;
        MoveThrowForce *force;
        AlertSurroundingCreatures((GameObject_s *)object, &object->collision_position, 0);
        if (((i32 *)object->model->data)[(i16)object->context_animation] != 0 &&
            CurrentAnim((ANIMPACKET_s *)&object->anim_packet) != (i16)object->context_animation) {
            return;
        }
        previous = object->context_timer;
        remaining = object->context_timer - FRAMETIME;
        object->context_timer = remaining;
        if (remaining <= 0.0f) {
            object->character_context = 0xff;
            object->gizforce_target = NULL;
            return;
        }
        NewRumble(object->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5), 0);
        part = object->force_throw_part;
        if (part != NULL) {
            if ((part->active & 1) != 0) {
                object->force_heading = (u16)NuAtan2D(part->position.x - object->position.x, part->position.z - object->position.z);
                SetHeadTarget((struct HeadObj *)object, &object->force_throw_part->position, 3, 1.0f, 0.0f, 0.0f);
            } else {
                object->character_context = 0xff;
            }
        } else {
            force = object->gizforce_target;
            if (force != NULL) {
                if ((object->context_variant_flags & 0x40) != 0) {
                    object->flags_e20 |= 0x100000;
                    if (force->anim_set != NULL && force->anim_set->object_count == 1) {
                        part = (MoveGlowPart *)FindPartBySpecial((nuhspecial_s *)((u8 *)force->anim_set->objects + 4));
                        if (part != NULL) {
                            object->glow.glow_pending = part;
                            object->glow.glow_pending_kind = 3;
                            SetHeadTarget((struct HeadObj *)object, &part->position, 3, 1.0f, 0.0f, 0.0f);
                            object->force_heading =
                                (u16)NuAtan2D(part->position.x - object->position.x, part->position.z - object->position.z);
                            object->glow.glow_object = object->glow.glow_pending;
                            object->glow.glow_kind = object->glow.glow_pending_kind;
                        }
                    }
                } else {
                    FUN_004c69f0((JObj *)object, (JForce *)force, (u8 *)object->gizforce_target_object);
                    object->force_heading = GizForces_AngleToForce(&object->position, (GIZFORCE_s *)object->gizforce_target);
                }
            }
        }
        if (!(previous > 1.0f) || !(object->context_timer <= 1.0f)) {
            return;
        }
        speed = ForceThrowSpeed;
        gravity = ForceThrowGravity;
        object->force_throw_part =
            (MoveGlowPart *)GizForce_Throw((GameObject_s *)object, (GIZFORCE_s *)object->gizforce_target, speed, gravity, 1);
        object->context_variant_flags |= 0x40;
        return;
    }
    if (pressed == 0 && (object->pad->runtime_flags & 4) == 0) {
        return;
    }
    if ((object->flags_1fc & 0x80) != 0) {
        FUN_00489c60((GIZFORCESYS_s *)WORLD->giz_force_sys, (GameObject_s *)object);
    }
    if (object->gizforce_target == NULL || (object->gizforce_target->config_flags & 0x80) == 0) {
        return;
    }
    object->character_context = 0x12;
    object->context_animation = 0x27;
    if (((i32 *)object->model->data)[0x27] == 0) {
        object->context_animation = 0xb;
    }
    object->context_variant_flags &= ~0x40;
    object->context_timer = 2.0f;
    object->force_throw_part = NULL;
    object->force_throw_target = NULL;
    {
        i32 i;
        for (i = 0; i < 8; ++i) {
            MoveObj *player = (MoveObj *)Player[i];
            f32 next;
            if (player == NULL || (player->flags_1fc & 1) == 0 || (player->flags_1fc & 0x1000) == 0 || player->dead != 0 ||
                (*(u32 *)((u8 *)player->character_data + 4) & 0x80000) != 0) {
                continue;
            }
            next = NuVecDistSqr(&object->position, &player->position, NULL);
            if (object->force_throw_target != NULL) {
                if (((object->flags_1fc & 0x80) != 0 || (object->force_throw_target->flags_1fc & 0x80) == 0) && next < distance) {
                    object->force_throw_target = (MoveObj *)Player[i];
                    distance = next;
                }
            } else {
                object->force_throw_target = (MoveObj *)Player[i];
                distance = next;
            }
        }
    }
    NewRumble(object->pad->bound_pad, 0.6f, 0);
    object->gizforce_target->using_object = object;
    GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
    object->force_heading = GizForces_AngleToForce(&object->position, (GIZFORCE_s *)object->gizforce_target);
    if (object->flags_1fc & 0x80) {
        Hint_SetComplete(Unk00960e5c);
    }
}

struct Unk004cb750Src {
    char pad0[0x58];
    u32 pos[3];
};

struct Unk004cb750Obj {
    char pad0[0x1108];
    u32 pos[3];
    u32 dir[3];
    char pad1114[0x1150 - 0x1120];
    Unk004cb750Src *area;
    char pad1154[0x130c - 0x1154];
    u32 flags;
};

struct Unk004caa70Lim {
    char pad0[0xa8];
    f32 a8;
    f32 ac;
    f32 b0;
};

struct Unk004caa70Inner {
    char pad0[0x24];
    Unk004caa70Lim *lim;
};

struct Unk004caa70Tbl {
    char pad0[0xc];
    i32 *table;
};

struct Unk004caa70 {
    char pad0[0x42];
    i16 state;
    char pad44[0x50 - 0x44];
    Unk004caa70Tbl *tbl;
    Unk004caa70Inner *inner;
    char pad58[0x162e - 0x58];
    i16 s0;
    i16 s1;
    i16 s2;
};

struct nuhspecial_s;
typedef numtx_s DrawMtx;
int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
DrawMtx *NuSpecialGetDrawMtx(nuhspecial_s *sp);
struct SetMtxSpecial;
struct SetMtxM;
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
void NuSpecialUpdate(nuhspecial_s *sp);
static inline i32 ForceBack_Ignores(MoveObj *object);

static void Unk004caa70Pick(Unk004caa70 *self, f32 x, i32 flag);

// Keeps the register-convention Pick alive until its callers are ported.
void MoveUnk4caa70Keep(Unk004caa70 *self, f32 x, i32 flag) {
    Unk004caa70Pick(self, x, flag);
}

extern f32 FRAMETIME;
extern u16 id_WATER_CANNON;

typedef numtx_s MoveMtx;

struct MoveNuCam {
    char pad0[0x30];
    nuvec_s translation; // 0x30
};
struct nucamera_s;
extern nucamera_s *pNuCam;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32 enable);
f32 NuFmod(f32 a, f32 b);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, MoveMtx *matrix, f32 alpha);

// PART view for BobaRocket_Move (LB1 PART is 0x250 bytes, saga-pc's 0x220:
// fields from rotation_x on sit 4 bytes later).
struct MovePart {
    nuvec_s mtx_rows[3]; // 0x00
    nuvec_s pad_rows;    // 0x24..0x30
    nuvec_s position;    // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0xbc - 0x8c];
    nuvec_s guided_target; // 0xbc
    char padc8[0xd4 - 0xc8];
    GameObject_s *owner;     // 0xd4
    GameObject_s *recipient; // 0xd8
    char padd8[0xe8 - 0xdc];
    f32 gravity; // 0xe8
    char padec[0xfc - 0xec];
    f32 scale_time;     // 0xfc
    f32 time_remaining; // 0x100
    char pad104[0x134 - 0x104];
    i32 spin_rate; // 0x134 (saga spin_rates[3])
    char pad138[0x13c - 0x138];
    u16 rotation_x; // 0x13c
    u8 pad_rotation_y[0x14];
    u16 rotation_y; // 0x13e
    u16 rotation_z; // 0x140
    char pad142[0x148 - 0x142];
    u32 active; // 0x148
};

i32 NuAngAdd(i32 a, i32 b);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 ParticlesPerFrame(f32 particles_per_frame, f32 frame_time);
struct APIDEBRISSYS_s;
i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, nuvec_s *momentum);

struct nupad_s;

struct MoveGlowForce {
    char pad0[0x1c];
    nuvec_s position; // 0x1c
    char pad28[0x68 - 0x28];
    f32 radius; // 0x68
    char pad6c[0x70 - 0x6c];
    f32 horizontal_range; // 0x70
    char pad74[0xa0 - 0x74];
    u32 runtime_flags; // 0xa0
};

struct MoveGlowForceData {
    char pad0[4];
    u32 glow_flags; // 4
};

struct MoveGlowAnim {
    char pad0[4];
    i32 special; // 4
    char pad8[0x24 - 0x8];
    MoveGlowForceData *force_data; // 0x24
};

struct MoveGlowTarget {
    char pad0[0x30];
    nuvec_s position; // 0x30 (y at 0x34)
    char pad3c[0x60 - 0x3c];
    f32 position_y; // 0x60
    char pad64[0x80 - 0x64];
    f32 collision_x; // 0x80
    char pad84[0x88 - 0x84];
    f32 collision_z; // 0x88
    char pad8c[0xa8 - 0x8c];
    f32 origin_scale; // 0xa8
    char padac[0x1dc - 0xac];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    char pad1e4[0x1524 - 0x1e4];
    f32 character_bottom; // 0x1524
    f32 character_top;    // 0x1528
};

extern f32 ForceGlowTime;
extern f32 ForceGlowHoldDuration;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
void FUN_00623f10(nuvec_s *out, nuvec_s *v, DrawMtx *m);
struct Unk0062bf20;
void Unk0062bf20_Init(Unk0062bf20 *p);
MoveGlowTarget *FUN_0062bf60(MoveObj *object);

// flags_1fc bit 7 as ForceGlowCode tests it
struct ForceGlowBits {
    char pad0[0x1fc];
    u32 b0 : 7;
    u32 b7 : 1;
};

static inline i32 ForceGlow_Dead(MoveObj *object) {
    if (object->dead != 0) {
        return 1;
    }
    return 0;
}

// from saga-pc legogame/move.cpp ForceGlowCode; register-convention static
// (object in eax), its caller is in this TU.
static void ForceGlowCode(MoveObj *object, i32 model) {
    f32 target;
    f32 previous;
    if (Unk009cb0ec != 0) {
        return;
    }
    if (ForceGlow_Dead(object) || FadeSys.fade != 0.0f) {
        Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
        return;
    }
    if (object->glow.glow_recovery > 0.0f) {
        object->glow.glow_recovery -= FRAMETIME;
        return;
    }
    if (object->glow.glow_alpha == 0.0f) {
        object->glow.glow_object = object->glow.glow_pending;
        object->glow.glow_kind = object->glow.glow_pending_kind;
    }
    if (object->glow.glow_object == NULL || object->glow.glow_object != object->glow.glow_pending) {
        if (object->glow.glow_alpha == ForceGlowTime && object->glow.glow_hold > 0.0f) {
            object->glow.glow_hold -= FRAMETIME;
            target = ForceGlowTime;
        } else {
            target = 0.0f;
        }
    } else if (((ForceGlowBits *)object)->b7 == 0 && object->glow.glow_kind == 0 && object->character_context != 8 &&
               AnimPlaying((ANIMPACKET_s *)&object->anim_packet, 0xb, 1, 1) == NULL &&
               AnimPlaying((ANIMPACKET_s *)&object->anim_packet, 0x27, 1, 1) == NULL) {
        target = 0.0f;
    } else {
        target = ForceGlowTime;
    }
    if (object->glow.glow_alpha == object->glow.glow_target) {
        object->glow.glow_target = target;
    } else {
        previous = object->glow.glow_alpha;
        if (object->glow.glow_target < object->glow.glow_alpha) {
            object->glow.glow_alpha = (f32)((f64)object->glow.glow_alpha - (f64)FRAMETIME * 0.5);
            if (object->glow.glow_alpha < 0.0f) {
                object->glow.glow_alpha = 0.0f;
            }
        } else {
            object->glow.glow_alpha = object->glow.glow_alpha + FRAMETIME;
            if (object->glow.glow_alpha > object->glow.glow_target) {
                object->glow.glow_alpha = object->glow.glow_target;
            }
        }
        if (object->glow.glow_alpha == ForceGlowTime && previous != ForceGlowTime) {
            object->glow.glow_hold = ForceGlowHoldDuration;
        }
    }
    if (object->glow.glow_alpha > 0.0f && object->glow.glow_object == NULL) {
        Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
    }
    if (!(object->glow.glow_alpha > 0.0f) || object->glow.glow_object == NULL) {
        return;
    }
    switch (object->glow.glow_kind) {
        case 0: {
            MoveGlowForce *force = (MoveGlowForce *)object->glow.glow_object;
            if (((u8)force->runtime_flags & 1) == 0) {
                Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
                return;
            }
            object->glow.glow_radius = force->radius;
            object->glow.glow_radius *= force->horizontal_range;
            object->glow.glow_model = (i16)model;
            object->glow.glow_position = force->position;
            force->runtime_flags |= 0x20000;
            break;
        }
        case 1: {
            MoveGlowAnim *animation = (MoveGlowAnim *)object->glow.glow_object;
            f32 scale = object->glow.glow_radius;
            if (!NuSpecialExistsFn((nuhspecial_s *)&animation->special)) {
                Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
                return;
            }
            NuSpecialGetRadius((nuhspecial_s *)&animation->special, &object->glow.glow_position, &object->glow.glow_radius);
            DrawMtx *mtx = NuSpecialGetDrawMtx((nuhspecial_s *)&animation->special);
            FUN_00623f10(&object->glow.glow_position, &object->glow.glow_position, mtx);
            object->glow.glow_model = (i16)model;
            object->glow.glow_radius = scale * object->glow.glow_radius;
            if (animation->force_data != NULL) {
                animation->force_data->glow_flags |= 1;
            }
            break;
        }
        case 2: {
            MoveGlowTarget *target_object = FUN_0062bf60(object);
            f32 radius;
            radius = target_object->bounds_radius > target_object->bounds_half_height ? target_object->bounds_radius
                                                                                      : target_object->bounds_half_height;
            object->glow.glow_model = (i16)model;
            object->glow.glow_radius = radius * 1.75f;
            object->glow.glow_position.x = target_object->collision_x;
            object->glow.glow_position.y =
                (f32)(target_object->character_bottom * target_object->origin_scale + target_object->position_y +
                      ((f64)target_object->character_top - target_object->character_bottom) * 0.5 * target_object->origin_scale);
            object->glow.glow_position.z = target_object->collision_z;
            break;
        }
        case 3: {
            MoveGlowPart *part = (MoveGlowPart *)object->glow.glow_object;
            if ((part->active & 1) == 0) {
                Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
                return;
            }
            if (NuSpecialExistsFn((nuhspecial_s *)&part->special)) {
                nuvec_s center;
                NuSpecialGetRadius((nuhspecial_s *)&part->special, &center, &object->glow.glow_radius);
                object->glow.glow_radius += object->glow.glow_radius;
            } else {
                object->glow.glow_radius = part->glow_radius + part->glow_radius;
            }
            object->glow.glow_model = (i16)model;
            object->glow.glow_position = part->position;
            break;
        }
    }
    object->glow.glow_radius = (f32)((f64)ForceGlowRadiusMultiplier * object->glow.glow_radius);
}

// Keeps the register-convention static alive until its in-TU caller is ported.
void MoveForceGlowKeep(MoveObj *object, i32 model) {
    ForceGlowCode(object, model);
}
struct nupad_s;
struct Unk5e6150Obj;
struct APIANIMPACKET;
void NewRumble(nupad_s *pad, f32 strength, i32 a);
i32 qrand(void);
struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);
void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, i32 a);
void Hint_SetComplete(i32 id);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
static void ForceThrowCode(MoveObj *object, i32 pressed);

void MoveForceThrowKeep(MoveObj *object, i32 pressed) {
    ForceThrowCode(object, pressed);
}

extern u32 g_unk00ec63cc;
void PlaySfx(char *name, nuvec_s *position);
struct GAMEMESSAGE_s;
i32 FindGameMsgs(i32 type, i32 unused, i32 clear, i32 player, GAMEMESSAGE_s *a, GAMEMESSAGE_s **b);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 a);
void PartRandomizeSeedsUnk(char *p);
static void FireBountyHunterRocket(MoveObj *object);

void MoveRocketKeep(MoveObj *object) {
    FireBountyHunterRocket(object);
}

extern i32 Arcade;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, u16 flags, i32 probe, i32 context);
void GameCam_HitJudder(void);
static void ForcePushed_MoveCode(MoveObj *object);

void MoveForcePushedKeep(MoveObj *object) {
    ForcePushed_MoveCode(object);
}

void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

static inline i32 ForceBack_Ignores(MoveObj *object) {
    if (object->flags_ef0 & 1) {
        return 1;
    }
    return 0;
}

struct CABLE_s;
struct Unk418870Slot;
GameObject_s *FUN_00418550(GameObject_s *obj, nuvec_s *pos, f32 radius);
Unk418870Slot *Unk_00418870(char *obj, i32 pos, f32 radius);
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx, u8 flags);
CABLE_s *CreateCable2(GameObject_s *source, GameObject_s *target, i32 sfx, u8 flags);
extern f32 g_unk00936040;
extern u32 g_unk009ca8c0;
extern i16 id_POLICECHOPPER;
extern u16 id_BATMOBILE;
extern u16 id_BATBIKE;
extern u16 id_BATBOAT;
extern u16 id_JOKERCOPTER;
extern u16 id_BATCOPTER;
extern i32 g_unk00960ebc;
extern i32 g_unk00960ec0;
extern i32 g_unk00960ec4;
extern i32 g_unk00960ec8;
extern u32 g_unk009c61d4;

extern f32 Unk009612e4;
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 FUN_0042f410(GameObject_s *o);
i32 CannotKill(GameObject_s *obj);
static void CommunicateCode(MoveObj *object, i32 pressed, i32 mode);

void MoveCommunicateKeep(MoveObj *object, i32 pressed, i32 mode) {
    CommunicateCode(object, pressed, mode);
}

void ForceLightning_Origin(GameObject_s *obj, nuvec_s *primary, nuvec_s *secondary);
extern CHARCONTEXTINFO *CInfo;
struct GAMEPAD_s;
struct Unk4c6fa0Obj;
// 0x40147e is the thunk of 0x4c6980 (saga EndForce), 0x4c6fa0 is ReleaseForce.
void FUN_004c6fa0(GameObject_s *obj_, i32 arg);
void FastWeaponIn(GameObject_s *obj, i32 force_sound);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);

extern "C" int abs(int);

union MoveFloatBits {
    f32 f;
    u32 u;
};

static inline f32 MoveFabs(f32 value) {
    MoveFloatBits in;
    MoveFloatBits out;
    in.f = value;
    out.u = in.u & 0x7fffffff;
    return out.f;
}

struct NetCharView;

extern i32 MiniCutCam;
struct Unk5e6220Target;

static void Unk004caa70Pick(Unk004caa70 *self, f32 x, i32 flag) {
    if (flag != 0 && (self->inner->lim->ac + self->inner->lim->a8) * 0.5 >= x) {
        self->state = self->s0;
    } else if ((self->inner->lim->b0 + self->inner->lim->ac) * 0.5 >= x) {
        self->state = self->s1;
    } else {
        self->state = self->s2;
    }
    for (i32 i = 0; self->tbl->table[self->state] == 0 && i < 3; i++) {
        if (self->state == self->s0) {
            self->state = self->s1;
        } else if (self->state == self->s1) {
            self->state = self->s2;
        } else if (self->state == self->s2) {
            self->state = self->s1;
        }
    }
}

struct MvActInfo004cab90 {
    u32 f0;
    u32 flags;
};
struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
i32 GetAnimBlendMode(void);

struct MvAnim004cab90 {
    char pad0[0x39];
    u8 b39;
    char pad3a[0x40 - 0x3a];
    i16 cur40;
    i16 req42;
    char pad44[0x1218 - 0x44];
    f32 f1218;
    f32 f121c;
    char pad1220[0x1300 - 0x1220];
    i16 s1300;
    i16 s1302;
};

static void Unk_004cab90(MvAnim004cab90 *o) {
    if (GetAnimBlendMode() == 1) {
        return;
    }
    i16 b = o->s1302;
    if (b == -1 && o->req42 != o->cur40) {
        u32 rf = ((MvActInfo004cab90 *)APIActionInfo)[o->req42].flags;
        if (((rf & 7) != 0 || o->req42 == 1 || o->req42 == 0x19) && (((MvActInfo004cab90 *)APIActionInfo)[o->cur40].flags & 7) != 0) {
            if ((rf & 4) == 0) {
                i16 pend = o->s1300;
                if (pend != -1) {
                    f32 t = o->f1218 - FRAMETIME;
                    o->f1218 = t;
                    if (t <= 0.0f) {
                        o->s1300 = -1;
                    } else {
                        o->req42 = pend;
                    }
                } else {
                    o->f1218 = 0.1f;
                    if (o->b39 == 0) {
                        if ((o->cur40 == 3 && (o->req42 == 0 || o->req42 == 4 || o->req42 == 1)) ||
                            (o->cur40 == 0x17 && (o->req42 == 0x40 || o->req42 == 0x3f || o->req42 == 0x19))) {
                            o->req42 = o->cur40;
                            o->s1300 = o->cur40;
                        }
                    }
                }
            } else {
                o->f1218 = 0.1f;
                o->s1300 = -1;
            }
        } else {
            o->f1218 = 0.1f;
            o->s1300 = -1;
        }
    } else {
        o->f1218 = 0.1f;
        o->s1300 = -1;
    }
    if (o->s1300 == -1 && o->req42 != o->cur40) {
        u32 rf = ((MvActInfo004cab90 *)APIActionInfo)[o->req42].flags;
        if ((((MvActInfo004cab90 *)APIActionInfo)[o->req42].flags & 7) != 0 && (o->cur40 == 1 || o->cur40 == 0x19) && (rf & 4) == 0) {
            if (b != -1) {
                f32 t = o->f121c - FRAMETIME;
                o->f121c = t;
                if (t <= 0.0f) {
                    o->f121c = -1.0f;
                } else {
                    o->req42 = b;
                }
            } else {
                o->f1218 = 0.1f;
                if (o->b39 == 0 && (o->cur40 == 1 || o->cur40 == 0x19) &&
                    ((((MvActInfo004cab90 *)APIActionInfo)[o->req42].flags & 1) ||
                     (((MvActInfo004cab90 *)APIActionInfo)[o->req42].flags & 2))) {
                    o->req42 = o->cur40;
                    o->s1302 = o->cur40;
                }
            }
            return;
        }
    }
    o->s1302 = -1;
    o->f121c = 0.1f;
}

// Keeps the register-convention helper above alive until its callers are
// matched.
void Unk_UserOf_004cab90(MvAnim004cab90 *o) {
    Unk_004cab90(o);
}

// from saga-pc legogame/move.cpp BobaRocket_Move
void BobaRocket_Move(MovePart *part, f32 elapsed) {
    nuvec_s delta;
    nuvec_s next;
    nuvec_s scale;
    GameObject_s *recipient = part->recipient;
    if ((part->active & 0x80) != 0) {
        i32 yaw;
        i32 pitch;
        f32 delta_x;
        NuVecSub(&delta, &part->guided_target, &part->position);
        delta_x = delta.x;
        yaw = NuAtan2D(delta_x, delta.z);
        NuVecRotateY(&delta, &delta, -yaw);
        pitch = -NuAtan2D(delta.y, delta.z);
        part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 8.0f);
        part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 8.0f);
        part->spin_rate = (i32)SeekValF((f32)part->spin_rate, 0.0f, 1.0f);
    } else {
        if (recipient != NULL) {
            f32 horizontal_squared;
            i32 yaw;
            i32 pitch;
            NuVecSub(&delta, &recipient->v80, &part->position);
            horizontal_squared = delta.x * delta.x + delta.z * delta.z;
            yaw = NuAtan2D(delta.x, delta.z);
            NuVecRotateY(&delta, &delta, -yaw);
            delta.y = (f32)((f64)recipient->v80.y + 0.5 - (f64)part->position.y);
            pitch = -NuAtan2D(delta.y, delta.z);
            part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 1.0f);
            part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 4.0f);
            if (horizontal_squared < rocket_lock_distance * rocket_lock_distance) {
                part->active |= 0x80;
                NuVecSub(&delta, &recipient->v80, &part->position);
                NuVecScale(&delta, &delta, 5.0f);
                NuVecAdd(&part->guided_target, &part->position, &delta);
                part->recipient = NULL;
                horizontal_squared += delta.y * delta.y;
                horizontal_squared = NuFsqrt(horizontal_squared);
                part->time_remaining = horizontal_squared / rocket_speed;
            }
        }
        part->spin_rate = 60000;
    }
    part->rotation_z += (i32)((f32)part->spin_rate * FRAMETIME);
    part->velocity.x = 0.0f;
    part->velocity.y = 0.0f;
    part->velocity.z = rocket_speed;
    NuVecRotateX(&part->velocity, &part->velocity, part->rotation_x);
    NuVecRotateY(&part->velocity, &part->velocity, part->rotation_y);
    next.x = part->velocity.x * elapsed + part->position.x;
    next.y = part->velocity.y * elapsed + part->position.y + part->gravity * elapsed;
    next.z = part->velocity.z * elapsed + part->position.z;
    NuMtxSetRotationX((numtx_s *)part, NuAngAdd(part->rotation_x, 0x4000));
    NuMtxRotateY((numtx_s *)part, part->rotation_y);
    NuMtxPreRotateY((numtx_s *)part, part->rotation_z);
    NuMtxTranslate((numtx_s *)part, &next);
    if (part->scale_time < (f64)0.2f) {
        scale.x = scale.y = scale.z = (f32)((f64)part->scale_time / (f64)0.2f);
        NuMtxPreScale((DrawMtx *)part, &scale);
    }
    if ((part->active & 0x80) != 0) {
        i32 count = ParticlesPerFrame(1.0f, FRAMETIME);
        delta.x = -part->velocity.x;
        delta.y = -part->velocity.y;
        delta.z = -part->velocity.z;
        AddGameDebrisMom((APIDEBRISSYS_s *)WORLD->p138, 5, &next, count, &delta);
    }
}

struct EXPLOSION {
    u8 pad0[8];
    GameObject_s *owner; // 0x08
    u8 pad0c[0x24 - 0xc];
    u32 flags; // 0x24
};

EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);

void BobaRocket_Kill(MovePart *part);

void Unk_004cb370(char *part);

struct MoveBolt {
    char pad0[0x10];
    f32 speed;    // 0x10
    f32 duration; // 0x14
    char pad18[0x58 - 0x18];
    u64 flags; // 0x58
};

extern u16 id_CLOWNWALKERP2;

struct BTObject_s;
f32 Bolt_ObjTargetPosYAdjust(BTObject_s *object);

i32 FUN_004cb620(char *a, char *b);

i32 FUN_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src);

struct Unk004cb7e0Src {
    char pad0[0x30];
    nuvec_s mid_position;
    char pad3c[0x80 - 0x3c];
    nuvec_s dir;
};

struct Unk004cb7e0Obj {
    char pad0[0x1108];
    nuvec_s attack_target_position;
    nuvec_s attack_target_velocity;
    char pad1114[0x1150 - 0x1120];
    void *collision_target;
    char pad1154[0x130c - 0x1154];
    u32 flags;
};

i32 FUN_004cb7e0(Unk004cb7e0Obj *object, Unk004cb7e0Src *target);

struct MoveBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(MoveObj *object, nuvec_s *origin); // 0x14
    i32 (*shoot_direction)(MoveObj *object, nuvec_s *direction,
                           MoveBolt *bolt); // 0x18
};
struct Unk415bc0Obj;
i32 PlayerItems_GetSlotValue(GameObject_s *obj_, i32 fallback);
struct BTWorld_s;
struct BoltTypeKw_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
u32 Techno_GetFlag25(struct TechnoFlagView *t);
i32 FUN_00631c30(Unk631c30Obj *o);
GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id, f32 min_range_squared, GameObject_s *only, i32 any_side);
i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *gizmo_sys, WORLDINFO_s *world, char *object, nuvec_s *origin, nuvec_s *direction, f32 range,
                               f32 range_squared, i32 target_mode, i32 zero, i32 bolt_id);
void *FUN_005ddcd0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional, i32 planar,
                   i32 bolt_id, i32 require);
struct Part8380 *FUN_005f80c0(GameObject_s *object_, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, i32 directional,
                              i32 bolt_id);

void SetWeaponIn(GameObject_s *object);

#define MFO(T, off) (*(T *)((u8 *)object + (off)))
#undef MFO
struct GizForceBoltSys;
extern GizForceBoltSys *BoltSys;
extern i32 BonusWinner;
extern f32 BoltOverridePlayerSpeed;
extern f32 BoltOverridePlayerDuration;
extern i32 FireBoltCreatureMinikit;
extern i32 FireBoltCreatureDefault;
extern i32 FireBoltCreatureLarge;
extern i32 FireBoltCreatureSmall;
extern nuvec_s v001;
static void FireCode(MoveObj *object, i32 pressed, i32 held, f32 fire_delay, f32 delay_threshold);

// Keeps the register-convention FireCode alive until Move_VEHICLE/Move_CANNON
// are ported.
void MoveFireKeep(MoveObj *object, i32 pressed, i32 held, f32 fire_delay, f32 delay_threshold) {
    FireCode(object, pressed, held, fire_delay, delay_threshold);
}

// from saga-pc legogame/move.cpp FireBountyHunterRocket (object in esi)
static void FireBountyHunterRocket(MoveObj *object) {
    if (object->character_context == 0x14) {
        f32 *playing = AnimPlaying((ANIMPACKET_s *)&object->anim_packet, (i16)object->context_animation, 1, 0);
        f32 release_frame;
        f32 remaining;
        if (playing == NULL) {
            return;
        }
        if ((object->rocket_shot_fired & 1) == 0) {
            release_frame = AnimListFrame((CHARACTERMODEL_s *)object->model, (i16)object->context_animation, 0);
            if (release_frame >= 1.0f && *playing >= release_frame) {
                object->rocket_shot_fired |= 1;
                object->flags_e20 |= 0x10;
                PlaySfx("JgRocket", &object->collision_position);
            }
        }
        remaining = object->context_timer - FRAMETIME;
        object->context_timer = remaining;
        if (remaining <= 0.0f) {
            object->character_context = 0xff;
        }
        return;
    }
    if (object->character_context != 0xff || (object->pad->buttons_pressed & g_unk00ec63cc) == 0) {
        return;
    }
    if ((object->character_data->model_flags & 0x1000000) == 0) {
        return;
    }
    {
        i32 locator = object->character_data->config->rocket_locator;
        i16 animation;
        if (locator == -1 || object->model->points_of_interest[locator] == NULL) {
            return;
        }
        if (object->player_index != -1 && ((object->flags_1fc & 0x1ff0) == 0 || Cheat_IsOn(&g_unk00dfb180[CHEAT_SUPERZAPPER]) == 0)) {
            return;
        }
        if (object->hud_icon_timer == 2.0f) {
            object->hud_icon_timer = 0.0f;
            FindGameMsgs(3, 0, 1, -1, NULL, NULL);
        }
        animation = object->ground_flags != 0 ? 3 : 77;
        object->context_animation = animation;
        f32 *timer = &object->context_timer;
        *timer = AnimDuration(object->character_id, animation, 0.0f, 0.0f, 1);
        object->rocket_shot_fired = 0;
        if (*timer > 0.0f) {
            object->character_context = 0x14;
        }
    }
}

// from saga-pc legogame/move.cpp FireCode
static void FireCode(MoveObj *object, i32 pressed, i32 held, f32 fire_delay, f32 delay_threshold) {
    MoveBolt *bolt;
    MoveObj *target;
    void *blowup;
    void *part;
    nuvec_s origin;
    nuvec_s direction;
    nuvec_s lateral;
    nuvec_s position;
    f32 range;
    f32 range_squared;
    f32 lead;
    i32 bolt_id;
    i32 target_mode;
    i32 angle;
    i32 animation;

    if (object->quick_shoot_timer > 0.0f) {
        object->quick_shoot_timer -= FRAMETIME;
    }
    if (BonusWinner != -1 || object->dead != 0) {
        return;
    }
    if ((i8)object->character_context != -1 && FUN_00631c30((Unk631c30Obj *)object) == 0 && object->character_context != 0x36 &&
        object->character_context != 0x3a && object->character_context != 0x4b) {
        return;
    }
    if (object->character_context == 0x36) {
        lead = 1.0f - object->context_timer / object->context_duration;
        if (lead > (f64)0.2f && lead < 0.666f) {
            return;
        }
    }
    if ((delay_threshold > 0.0f && object->quick_shoot_timer >= delay_threshold) ||
        (pressed == 0 && (held == 0 || !(object->quick_shoot_timer <= 0.0f)))) {
        return;
    }
    if ((object->character_data->model_flags & 0x4000000) != 0) {
        bolt_id = PlayerItems_GetSlotValue((GameObject_s *)object, FireBoltCreatureMinikit);
    } else if ((object->character_data->model_flags & 0x2000) != 0) {
        if ((object->character_data->config->flags_148 & 0x200000) != 0) {
            bolt_id = PlayerItems_GetSlotValue((GameObject_s *)object, FireBoltCreatureLarge);
        } else {
            bolt_id = PlayerItems_GetSlotValue((GameObject_s *)object, FireBoltCreatureSmall);
        }
    } else {
        bolt_id = PlayerItems_GetSlotValue((GameObject_s *)object, FireBoltCreatureDefault);
    }
    bolt = (MoveBolt *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
    target_mode = (bolt->flags & 0x4000) != 0 ? 0 : 1;
    if ((object->flags_1fc & 0x80) != 0 || Techno_GetFlag25((struct TechnoFlagView *)object) != 0) {
        ((MoveBoltSys *)BoltSys)->shoot_direction(object, &direction, bolt);
        range = BoltOverridePlayerSpeed != 0.0f && BoltOverridePlayerDuration != 0.0f ? BoltOverridePlayerSpeed * BoltOverridePlayerDuration
                                                                                      : bolt->speed * bolt->duration;
        animation = object->context_animation;
        object->context_animation = 2;
        range_squared = range * range;
        ((MoveBoltSys *)BoltSys)->shoot_origin(object, &origin);
        if ((bolt->flags & 0x800) == 0) {
            target = (MoveObj *)TargetGameObject((GameObject_s *)object, &origin, &direction, range, range_squared, 0, target_mode, 0,
                                                 bolt_id, 0.0f, NULL, 0);
            if (target != NULL) {
                FUN_004cb620((char *)object, (char *)target);
                if (((void *)VehicleArea) != 0 && (target->character_data->model_flags & 0x2000) != 0) {
                    angle = NuAtan2D(target->velocity_x, target->velocity_z) + 0x4000;
                    NuVecRotateY(&lateral, &v001, angle);
                    lead = MoveFabs(lateral.x * direction.x + lateral.z * direction.z);
                    f64 half = lead * 0.5;
                    lead = half * bolt->duration;
                    position.x = target->collision_position.x + target->velocity_x * lead;
                    position.y = target->collision_position.y + target->velocity_y * lead;
                    position.z = target->collision_position.z + target->velocity_z * lead;
                    NuVecSub(&position, &position, &origin);
                    NuVecNorm(&position, &position);
                    NuVecScale(&position, &position, range);
                    NuVecAdd(&object->attack_target_position, &origin, &position);
                }
            } else if ((bolt->flags & 0x1000000000ULL) == 0) {
                if (GizmoSys_SetBestBoltTarget(WORLD->gizmoSys2b0c, WORLD, (char *)object, &origin, &direction, range, range_squared,
                                               target_mode, 0, bolt_id) == 0) {
                    blowup = FUN_005ddcd0((GameObject_s *)object, &origin, &direction, range, range_squared, target_mode, 0, bolt_id, 0);
                    if (blowup != NULL) {
                        FUN_004cb750((Unk004cb750Obj *)object, (Unk004cb750Src *)blowup);
                    } else {
                        part =
                            (void *)FUN_005f80c0((GameObject_s *)object, &origin, &direction, range, range_squared, target_mode, bolt_id);
                        if (part != NULL) {
                            FUN_004cb7e0((Unk004cb7e0Obj *)object, (Unk004cb7e0Src *)part);
                        } else if ((bolt->flags & 0x400) != 0) {
                            object->attack_target_position.x = direction.x * range + origin.x + object->velocity_x * bolt->duration;
                            object->attack_target_position.z = direction.z * range + origin.z + object->velocity_z * bolt->duration;
                            object->attack_target_position.y = object->movement_mode == 4
                                                                   ? direction.y * range + origin.y + object->velocity_y * bolt->duration
                                                                   : origin.y;
                            object->attack_target_velocity[0] = ((u32 *)&v000)[0];
                            object->attack_target_velocity[1] = ((u32 *)&v000)[1];
                            object->attack_target_velocity[2] = ((u32 *)&v000)[2];
                            object->flags_e20 |= 0x800;
                        }
                    }
                }
            }
        }
        object->context_animation = animation;
    } else if ((object->flags_e20 & 0x1000) != 0) {
        object->flags_e20 |= 0x800;
    }
    FUN_004c0be0((JObj *)object, (JBolt *)NULL, bolt_id, 3);
    object->quick_shoot_timer = fire_delay;
    object->bolt_fire_phase = object->bolt_fire_phase == 0;
}

void FUN_004cc1e0(GameObject_s *object, i32 flag, f32 unused);

// from saga-pc legogame/move.cpp CommunicateCode (object in eax)
static void CommunicateCode(MoveObj *object, i32 pressed, i32 mode) {
    MoveObj *target;
    f32 *frame;
    f32 events[4];
    f32 elapsed;
    i32 i;
    i32 random;
    if (object->character_context == 0x1a) {
        frame = AnimPlaying((ANIMPACKET_s *)&object->anim_packet, object->context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        if (mode == 0) {
            AnimListFrameArray((CHARACTERMODEL_s *)object->model, object->context_animation, events);
            if (events[0] >= 1.0f && events[1] >= 1.0f && events[2] >= 1.0f && events[3] >= 1.0f) {
                if (*frame <= events[0]) {
                    object->communicate_blend = 0.0f;
                } else if (*frame < events[1]) {
                    object->communicate_blend = (*frame - events[0]) / (events[1] - events[0]);
                } else if (*frame < events[2]) {
                    object->communicate_blend = 1.0f;
                } else if (*frame < events[3]) {
                    object->communicate_blend = 1.0f - ((*frame - events[2]) / (events[3] - events[2]));
                } else {
                    object->communicate_blend = 0.0f;
                }
            }
        }
        elapsed = object->context_timer + FRAMETIME;
        object->context_timer = elapsed;
        if (elapsed >= object->context_duration) {
            object->communicate_blend = 0.0f;
            object->character_context = -1;
            if ((object->flags_1fc & 0x1ff0) != 0 && Cheat_IsOn(&g_unk00dfb180[CHEAT_WALKIETALKIEDISABLE])) {
                target = (MoveObj *)Obj;
                for (i = 0; i < HIGHGAMEOBJECT; ++i, target = (MoveObj *)((u8 *)target + 0x22d0)) {
                    if (Unk_004bf280((GameObject_s *)target, (GameObject_s *)object) &&
                        NuVecDistSqr(&object->collision_position, &target->collision_position, NULL) < 9.0f &&
                        DeactivatePlayer((GameObject_s *)target, Unk009612e4, (GameObject_s *)object)) {
                        PlaySfx("R2Zap", &target->collision_position);
                        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, (g_unk00941770[0][2]), &target->collision_position);
                        GameCam_HitJudder();
                        target->action_movement_state = 2;
                        random = qrand();
                        target->context_variant_flags |= 0x200;
                        target->context_hover_target_y = (f32)((f64)random * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
                        return;
                    }
                }
            }
        }
        return;
    }
    if (pressed == 0 || object->character_context != 0xff || (object->character_data->config->flags_144 & 0x80000) == 0 ||
        object->model->data->i1ac == 0) {
        return;
    }
    object->context_timer = 0.0f;
    object->character_context = 0x1a;
    object->context_animation = 0x6f;
    object->context_duration = AnimDuration(object->character_id, 0x6f, 0.0f, 0.0f, 1);
    if (mode != 0) {
        FastWeaponOut((GameObject_s *)object, 0);
    }
}

extern const f64 g_unk00851048;
extern const f32 g_unk0085425c;

struct MoveUnk4cc880Obj {
    void Update();
};

// saga-pc JumpAnimCode
void MoveUnk4cc880Obj::Update() {
    MoveObj *object = (MoveObj *)this;
    i32 landing = (object->context_variant_flags >> 15) & 1;
    if (landing) {
        i32 animation = -1;
        if (object->action_movement_state == 8 && object->model->data->i2d8 != 0) {
            animation = 0xb6;
        } else if (object->model->data->i14 != 0) {
            animation = 5;
        }
        if (animation != -1) {
            object->requested_animation = animation;
            return;
        }
    }
    object->requested_animation = object->context_animation;
    if (landing || object->context_animation == 0x49) {
        return;
    }
    if (object->action_movement_state != 0 && object->action_movement_state != 1 && object->action_movement_state != 6 &&
        object->action_movement_state != 7 && object->action_movement_state != 9) {
        return;
    }
    if (object->blending == 0 && object->animation_index == (u16)object->context_animation && (object->anim_flags & 1) != 0) {
        if (JumpAnimHoldTime > 0.0f) {
            f32 old = object->airborne_input_timer;
            object->airborne_input_timer = FRAMETIME + old;
        } else {
            object->context_variant_flags |= 0x8000;
        }
    } else {
        object->airborne_input_timer = 0.0f;
    }
    if (JumpAnimHoldTime > 0.0f && object->airborne_input_timer >= JumpAnimHoldTime &&
        (object->nearby_floor_distance == 2000000.0 || object->nearby_floor_distance > 0.35f)) {
        object->context_variant_flags |= 0x8000;
    }
}

// saga-pc SetDefaultCharacterAnim
void MoveUnk4cc9f0Obj::Update() {
    MoveObj *object = (MoveObj *)this;
    object->requested_animation = 5;
    if (object->character_context == 0x2b) {
        return;
    }
    if (object->ground_flags != 0 || object->ground_contact_grace_timer > 0.0f || object->model->data->i14 == 0 ||
        (object->fall_animation_timer < (f64)0.2f && object->nearby_floor_distance != 2000000.0 && object->nearby_floor_distance < 0.25f &&
         object->velocity_y < 0.0f)) {
        if (!(object->character_data->config->hover_height > 0.0f) || object->ground_flags != 0 || object->model->data->i14 == 0) {
            object->requested_animation = object->default_idle;
        }
    }
}

// from saga-pc legogame/move.cpp
#include <new>
#include <stdio.h>
#include <float.h>
struct AIPACKET;
struct GAMEPAD;
struct gameobject_s;
struct CHARACTER_MODEL_LAYERS;

typedef struct animpacket_s {
    u8 pad00[0x3a];
    i16 requested_animation; // 0x3a
    u8 pad3c[0x8];
} ANIMPACKET;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define CHARACTER_CONTEXT_DOOMED 43

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0xc];

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c

    u8 pad10[0x44];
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

    u8 padb4[0x4];
    f32 context_timer; // 0xb8
    u8 padbc[0x2a];
    i16 context_animation; // 0xe6
    u8 pade8[0x9];
    i8 character_context; // 0xf1
    u8 padf2[0x4ee];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x7c];
    f32 ground_contact_grace_timer; // 0x660
    u8 pad664[0x14];
    f32 weapon_scale; // 0x678
    u8 pad67c[0xc];
    f32 combo_input_timer; // 0x688
    u8 pad68c[0x14];
    f32 jump_variant_timer; // 0x6a0
    u8 pad6a4[0x38];
    f32 nearby_floor_distance; // 0x6dc
    u8 pad6e0[0x8];
    f32 fall_animation_timer; // 0x6e8
    u8 pad6ec[0x4];
    f32 fall_hover_height; // 0x6f0
    u8 pad6f4[0x7a];
    u8 jump_variant_state; // 0x76e
    u8 pad76f[0x19];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x20];
    NUVEC velocity; // 0x20
    u8 pad2c[0x20];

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

    u8 pad50[0x1d];
    u8 ground_flags; // 0x6d
    u8 pad6e[0x1116];
    PLAYERPACKET player; // 0x1184
    u8 pad190c[0x5bc];
    i16 id; // 0x1ec8
    u8 pad1eca[0xb2];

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

    u8 pad1fc8[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x1fcc
    struct characterdata_s *character_data;  // 0x1fd0
    u8 pad1fd4[0x1c];
    NUVEC collision_position; // 0x1ff0
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x28];
    f32 hover_height; // 0x28
    f32 jump_speed;   // 0x2c
    u8 pad30[0xe6];

    union { // size 0x1
        u8 hover_fall_mode;
        i8 variant;
        u8 use_standard_idle; /* 0: the idle code may pick the character's own idles */
    }; // 0x116

    u8 pad117[0x9];
} PLAYERCHARACTERCONFIG;

struct animpacket_s;

typedef struct characterdata_s {
    u8 pad00[0x10];
    u32 model_flags; // 0x10
    u8 pad14[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x30
    u8 pad34[0x1c];
} CHARACTERDATA;

#define ACTION_FALL 5
bool FUN_007ad700(struct CHARACTERMODEL_s *, int);
typedef i32 (*FUN_007ad700_fn)(GAMEOBJECT *);

void SetDefaultCharacterAnim(GAMEOBJECT *object) {
    object->anim_packet.requested_animation = ACTION_FALL;
    if (object->player.character_context == CHARACTER_CONTEXT_DOOMED) {
        return;
    }
    if (object->ground_flags != 0 || object->player.ground_contact_grace_timer > 0.0f || object->character_model->model_data_b[5] == NULL ||
        (object->player.fall_animation_timer < (f64)0.2f && object->player.nearby_floor_distance != 2000000.0 &&
         object->player.nearby_floor_distance < 0.25f && object->velocity.y < 0.0f)) {
        if (!(object->character_data->game_character->hover_height > 0.0f) || object->ground_flags != 0 ||
            object->character_model->model_data_b[5] == NULL) {
            object->anim_packet.requested_animation = (i16)((FUN_007ad700_fn)FUN_007ad700)(object);
        }
    }
}

// saga-pc UpdateFallAnimationTimer
static void UpdateFallAnimationTimer(MoveObj *object) {
    i16 animation = object->requested_animation;
    if (animation == 5 ||
        ((object->character_data->model_flags & 0x20) != 0 && (animation == 0x28 || animation == 0x4c || animation == 0x4d))) {
        *(f32 *)((u8 *)object + 0x1880) += FRAMETIME;
    } else {
        *(f32 *)((u8 *)object + 0x1880) = 0.0f;
    }
}

// Keeps UpdateFallAnimationTimer alive and static until its caller is in this
// file.
void Unk_InlineUser_004ccad0(MoveObj *a, MoveObj *b) {
    UpdateFallAnimationTimer(a);
    UpdateFallAnimationTimer(b);
}

i32 FUN_005cfe60(struct MoveObj *obj_, i32 action);

// BeastStartFallCode (saga-pc move.cpp); register-convention static (object in
// esi).
static void BeastStartFallCode(MoveObj *object) {
    if (object->character_context == 0xff && object->jump_variant_state == 0 && object->ground_flags != 0 &&
        object->previous_ground_flags == 0 && object->f127c <= 0.0f) {
        if ((object->fall_animation_timer >= 0.2f || (object->flags_e24 & 0x100000) != 0) &&
            ((object->flags_e24 & 0x100000) != 0 || object->pad->input_magnitude == 0.0f ||
             ((object->flags_1fc & 0x100) == 0 && object->model->data->i164 != 0))) {
            FUN_005cfe60(object, -1);
        }
    }
    if (object->ground_flags != 0) {
        object->flags_e24 &= ~0x100000;
    }
}

float NuRandFloat(void);
extern i16 id_CIVVY;
extern nuvec_s g_alertPosB;
extern AiAlertObj *g_alertObjB;

void KeepWeaponOut(GameObject_s *object);

void MoveBeastStartFallKeep(MoveObj *object) {
    BeastStartFallCode(object);
}

void PartStop_Flickerer(PART_s *part);

// from lb1 batman/move_unk.cpp
struct GAMEPAD_s;
struct LEVEL_OBJECT_RUNTIME_s;
struct Unk_GameObject50;
struct Unk_GameObject54;

typedef struct nuvec_sLb1_57a330 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_57a330;

struct GameObject_sLb1_57a330;

struct GameObject_sLb1_57a330 {
    u8 pad00[0x50];
    Unk_GameObject50 *p50; // 0x50
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x4];
    nuvec_sLb1_57a330 position; // 0x5c
    nuvec_sLb1_57a330 velocity; // 0x68
    u8 pad74[0xc];
    nuvec_sLb1_57a330 collision_position; // 0x80
    u8 pad8c[0x150];
    f32 radius; // 0x1dc
    u8 pad1e0[0x18];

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

    u8 pad200[0x46];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    char b24c;       // 0x24c
    i8 ground_flags; // 0x24d
    u8 pad24e[0x232];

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

    u8 pad484[0x380];
    f32 context_timer; // 0x804
    f32 f990;          // 0x808
    u8 pad80c[0x4];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    i16 s9d2;              // 0x84a
    u8 pad84c[0x5];
    u8 context_phase;       // 0x851
    u8 big_jump_animation;  // 0x852
    char character_context; // 0x853
    u8 pad854;
    u8 b9dd; // 0x855
    u8 pad856[0x6];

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

    u8 pad860[0xec];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1_57a330 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1_57a330 launch_origin;
            nuvec_sLb1_57a330 v964; // 0x964
        };

        nuvec_sLb1_57a330 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad970[0x18];
    f32 f988; // 0x988
    u8 pad98c[0x84];
    numtx_s locator_matrices[20]; // 0xa10
    u8 padf10[0x94];
    GAMEPAD_s *p112c; // 0xfa4
    u8 padfa8[0x90];
    f32 ground_contact_grace_timer; // 0x1038
    u8 pad103c[0x14];
    f32 weapon_scale; // 0x1050
    u8 pad1054[0x7b8];
    f32 combo_input_timer; // 0x180c
    u8 pad1810[0x3c];
    f32 f1228; // 0x184c
    u8 pad1850[0x4];
    f32 nearby_floor_distance; // 0x1854
    u8 pad1858[0x8];
    f32 fall_animation_timer; // 0x1860
    u8 pad1864[0xc0];
    i16 s1300; // 0x1924
    i16 s1302; // 0x1926
    u8 pad1928[0x8];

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

    u8 pad1938[0x20];
    i8 blade; // 0x1958
    u8 pad1959[0xd7];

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

    u8 pad1a40[0x194];
    i16 character_id; // 0x1bd4
    u8 pad1bd6[0x7a];
    i16 s162c; // 0x1c50
    u8 pad1c52[0x1a];
};

struct numtx_s;
struct nuvec_sLb1_57a330;

typedef struct CHARCONTEXTINFO_sLb1_57a330 {
    u8 pad00[0x8];
    u64 flags; // 0x8
} CHARCONTEXTINFOLb1_57a330;

typedef struct nuvec_sLb1_57a330 NUVECLb1_57a330;

float NuRandFloat(void);

struct WORLDINFO_sLb1_57a330 {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0x1e8];
    u8 *rooms_visible_ptr; // 0x320
    u8 pad324[0x28];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

extern struct WORLDINFO_s *WORLD;
extern const double g_unk00851018Lb1_57a330 = 0.5;
extern struct CHARCONTEXTINFO_s *CInfo;
extern f32 g_unk00e0b7c0;
struct WORLDINFO_sLb1_57a330;
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);
extern f32 FRAMETIME;
struct AREADATA_s;
int FUN_00852af0(struct GameObject_s *);
typedef i32 (*FUN_00852af0_fn)(GameObject_sLb1_57a330 *obj_);
struct AiAlertObj;

struct MoveCInfoLb1_57a330 {
    u8 pad00[0x8];
    u64 flags; // 0x8
};

extern i16 id_CIVVY;
extern struct nuvec_s g_alertPosB;
extern AiAlertObj *g_alertObjB;

void FUN_0057a330(char *o) {
    i32 a = 0;
    i32 b = 0;
    if (*(i32 *)(*(char **)(*(char **)(o + 0x1fcc) + 0xc) + 0x684) != 0 && *(char *)(o + 0x6c) == -1 &&
        (*(u32 *)(o + 0x1f8) & 0x10000) == 0) {
        if (*(i16 *)(o + 0x1ec8) == id_CIVVY) {
            a = 1;
        } else if (*(char *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x22b) == '\n') {
            a = 1;
        }
        if ((*(WORLDINFO_sLb1_57a330 **)&WORLD)->area != 0 &&
            (*(u32 *)((char *)(*(WORLDINFO_sLb1_57a330 **)&WORLD)->area + 0x7c) & 0x8000) != 0) {
            if ((*(u32 *)(o + 0x1f8) & 5) == 0) {
                a = 0;
            }
        } else if (*(u32 *)(o + 0x1f8) & 1) {
            a = 0;
        }
        if (a && g_alertObjB != 0 && (*(WORLDINFO_sLb1_57a330 **)&WORLD)->rooms_visible_ptr[*(i16 *)(o + 0x15b6)] != 0) {
            nuvec_sLb1_57a330 d;
            d.x = (*(nuvec_sLb1_57a330 *)&g_alertPosB).x - *(f32 *)(o + 0x1ff0);
            if (d.x < *(f32 *)(o + 0x58)) {
                d.z = (*(nuvec_sLb1_57a330 *)&g_alertPosB).z - *(f32 *)(o + 0x1ff8);
                if (d.z < *(f32 *)(o + 0x58)) {
                    d.y = (*(nuvec_sLb1_57a330 *)&g_alertPosB).y - *(f32 *)(o + 0x1ff4);
                    if (d.y < *(f32 *)(o + 0x5c) && d.y > *(f32 *)(o + 0x60)) {
                        f32 dist = d.x * d.x + d.z * d.z;
                        if (dist < *(f32 *)(o + 0x58) * *(f32 *)(o + 0x58)) {
                            b = 1;
                        }
                    }
                }
            }
        }
    }
    if (*(char *)(o + 0x9db) == 'y') {
        if (a) {
            if (b) {
                *(f32 *)(o + 0x804) = *(f32 *)(o + 0x810);
                return;
            }
            *(f32 *)(o + 0x804) -= FRAMETIME;
            if (!(*(f32 *)(o + 0x804) < 0.0f)) {
                return;
            }
        }
        *(char *)(o + 0x9db) = -1;
    } else if (a && ((FUN_00852af0_fn)FUN_00852af0)((GameObject_sLb1_57a330 *)o) != 0) {
        if ((((MoveCInfoLb1_57a330 *)(*(CHARCONTEXTINFOLb1_57a330 **)&CInfo))[*(char *)(o + 0x9db)].flags & 0x8000) == 0 &&
            (((MoveCInfoLb1_57a330 *)(*(CHARCONTEXTINFOLb1_57a330 **)&CInfo))[*(char *)(o + 0x9db)].flags & 0x40000000000ULL) == 0 && b) {
            *(i16 *)(o + 0x848) = 0x1a1;
            *(char *)(o + 0x9db) = 0x79;
            f32 r = (f32)(((f64)NuRandFloat() * g_unk00851018Lb1_57a330 + 1.0) * g_unk00e0b7c0);
            *(f32 *)(o + 0x810) = r;
            *(f32 *)(o + 0x804) = r;
        }
    }
}

void PartStop_Poo(PART_s *part) {
    PartStop_Flickerer(part);
    PlaySfx("lego_PLOP", &part->pos);
}

i32 Cheat_IsOn(CHEAT_s *cheat);
void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                     unsigned char green, unsigned char blue, u32 flags, float duration);

extern CHARCONTEXTINFO *CInfo;

struct Unk4cd9a0Ent {
    char pad0[0x12c];
    i32 f12c;
    char pad130[0x528 - 0x130];
    i32 f528; // 0x528, tractor beam debris effect
};

struct Unk4cd9a0Sys {
    char pad0[8];
    Unk4cd9a0Ent *ent;
};

struct PooLevObj {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 pad0f;
};

struct Unk4cd9a0Area {
    u8 pad0[0x7c];
    u8 flags; // 0x7c, bit 0: vehicle area
};
struct GravityLevel;

struct Unk4cd9a0World {
    u8 pad00[0x12c - 0x0];
    GravityLevel *level;
    u8 pad130[0x134 - 0x130];
    // 0x12c
    Unk4cd9a0Area *area;
    Unk4cd9a0Sys *sys;
    u8 pad13c[0x2b04 - 0x13c];
    PooLevObj *lev_objs; // 0x2b04
};

extern f32 FRAMETIME;

struct SmartBombPads {
    nupad_s *bound_pad;
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
};

extern u32 g_unk00ec63c8;

struct PooGameCharData {
    u8 pad0[0x148];
    u32 flags148; // 0x148
    u8 pad14c[0x21b - 0x14c];
    i8 poo_locator; // 0x21b
};

struct PooTopData {
    u8 pad0[0x24];
    PooGameCharData *game_character; // 0x24
};

struct PooModel {
    u8 pad0[0x14];
    void *points_of_interest[1]; // 0x14
};

struct PooObj {
    u8 pad0[0x50];
    PooModel *model;  // 0x50
    PooTopData *data; // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u8 flags_1fc; // 0x1fc
    u8 pad1fd[0x246 - 0x1fd];
    u16 angle; // 0x246
    u8 pad248[0x24c - 0x248];
    i8 player_index; // 0x24c
    u8 on_ground;    // 0x24d
    u8 pad24e[0x98c - 0x24e];
    f32 context_timer; // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 duration; // 0x998
    u8 pad99c[0x9d0 - 0x99c];
    i16 context_anim; // 0x9d0
    u8 pad9d2[0x9db - 0x9d2];
    i8 context; // 0x9db
    u8 pad9dc[0xb98 - 0x9dc];
    numtx_s joint_matrices[16]; // 0xb98
    u8 padf98[0x112c - 0xf98];
    SmartBombPads *pad; // 0x112c
    u8 pad1130[0x1228 - 0x1130];
    f32 volume; // 0x1228
    u8 pad122c[0x162c - 0x122c];
    i16 anim162c; // 0x162c
};

struct PooAddPart {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity; // 0x08
    void *owner;       // 0x0c
    u32 pad10;
    f32 radius;  // 0x14
    f32 radius2; // 0x18
    f32 gravity; // 0x1c
    u32 pad20;
    nuhspecial_s *special; // 0x24
    i32 id;                // 0x28
    u32 flags;             // 0x2c
    u32 pad30[8];
    void (*stop_fn)(PART_s *part); // 0x50
    u32 pad54;
    i32 (*draw_fn)(PART_s *part); // 0x58
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step; // 0x9c
    u32 pada0[(0xb4 - 0xa0) / 4];
    f32 fb4; // 0xb4
    u32 padb8[(0xd4 - 0xb8) / 4];
    u8 fd4; // 0xd4
    u8 padd5;
    u16 padd6;
};
struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern i32 g_unk00963240;
void PlaySfxAndSetVolume(char *name, nuvec_s *pos, f32 volume);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
PART_s *AddPart(AddPartParams *params);
PART_s *FindPart(nuvec_s *position, i32 player, void *owner);

f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 PartDraw_Flickerer(PART_s *part);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel, f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

struct BeastView {
    u8 pad0[0x42];
    i16 anim; // 0x42
    u8 pad1[0x50 - 0x44];
    u8 *p50;
    u8 *p54;
    u8 pad2[0x112c - 0x58];
    u8 *p112c;
    u8 pad3[0x1630 - 0x1130];
    u16 a1630;
    u16 a1632;
};

static __inline i32 Beast_HasAnim(i32 *table, i16 anim) {
    if (table[anim] != 0) {
        return 1;
    }
    return 0;
}

struct Unk4cdfd0Anim {
    char pad0[8];
    u32 f8[1];
};

struct Unk4cdfd0Info {
    char pad0[8];
    u32 **anims;
};

struct Unk4cdfd0Obj {
    char pad0[8];
    char packet[0x48];
    Unk4cdfd0Info *info;
    char pad54[0x10f0];
    i32 f1144;
    char pad1148[0x8c];
    f32 f11d4;
    char pad11d8[0x3d8];
    u16 f15b0;
};

extern f32 FRAMETIME;
extern i16 id_MRFREEZE;
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk4cdef0Obj {
    u8 pad00[0x64 - 0x0];
    u16 angle_246; // 0x64
    u8 pad66[0x7c4 - 0x66];
    u32 v94c[3]; // 0x7c4
    u8 pad7d0[0x804 - 0x7d0];
    f32 f98c; // 0x804
    f32 f990; // 0x808
    u8 pad80c[0x853 - 0x80c];
    u8 b9db; // 0x853
    u8 pad854[0x1ff0 - 0x854];
    f32 v80[3]; // 0x1ff0
    u8 pad1ffc[0x214c - 0x1ffc];
    nuvec_s velocity; // 0x214c
    u8 pad2158[0x2180 - 0x2158];
    u16 pitch_angle; // 0x2180
    u16 roll_angle;  // 0x2182
};

void FUN_0057af60(Unk4cdef0Obj *o, void *p);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);

struct SmartBombCharData {
    u8 pad0[4];
    u32 model_flags; // 0x04
};

struct SmartBombObj {
    char pad0[0x54];
    SmartBombCharData *character_data; // 0x54
    char pad58[0x80 - 0x58];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];
    u8 flags_1fc; // 0x1fc
    char pad1fd[0x112c - 0x1fd];
    SmartBombPads *pad; // 0x112c
    char pad1130[0x11e8 - 0x1130];
    f32 combo_input_timer; // 0x11e8
    char pad11ec[0x15b0 - 0x11ec];
    i16 id; // 0x15b0
};
struct GAMECAMERA_s;
struct CollectEntry_s;
struct EXPLOSION;
extern f32 AreaPickupScale;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
EXPLOSION *AddExplosion(nuvec_s *position, f32 radius, f32 strength, GameObject_s *object, i32 a, i32 flags, i32 b);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);

void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);

struct Unk4cd9a0Obj {
    char pad0[0x80];
    f32 v80[3];
    char pad8c[0x98 - 0x8c];
    f32 v98[3];
    char padA4[0x1e8 - 0xa4];
    u64 f1e8;
    u64 f1f0;
    char pad1f8[4];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    u8 b24c;
    char pad24d[0x1158 - 0x24d];
    i32 f1158;
    char pad115c[0x154c - 0x115c];
    f32 f154c;
    char pad1550[0x15c7 - 0x1550];
    i8 b15c7;
};

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);
int ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);

struct NURAND_s;
extern NURAND_s GAMERAND;
float NuFloatRand(struct NURAND *rand);
u16 SeekRot(u16 current, u16 target, f32 rate);

// from saga-pc legogame/move.cpp
struct AIPACKET;
struct CHARACTER_MODEL_LAYERS;
struct GAMEPAD;
struct PLAYERCHARACTERCONFIG;
struct gameobject_s;
typedef void (*PlaySfxByIdAndSetVolume_fn_57aef0)(i32, NUVEC *, f32);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct characterdata_s;
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
struct animpacket_s;
#define CHARACTER_MODEL_BADDIE 0x4
extern "C" i16 id_IMPERIALGUARD;
extern "C" i16 id_BODYGUARD;
extern "C" i32 saga_fn_GetSfxId(char *name);

void AnimationWeaponEffect(GAMEOBJECT *object) {
    i32 sound;
    if (object->id == id_IMPERIALGUARD || !(object->player.weapon_scale > 0.0f)) {
        return;
    }
    if (object->id == id_BODYGUARD) {
        sound = saga_fn_GetSfxId("Grv_GuardWeaponLp");
    } else if ((object->character_data->model_flags & CHARACTER_MODEL_BADDIE) != 0) {
        sound = saga_fn_GetSfxId("SaberLoopB");
    } else {
        sound = saga_fn_GetSfxId("SaberLoopJ");
    }
    ((PlaySfxByIdAndSetVolume_fn_57aef0)PlaySfxByIdAndSetVolume)(sound, &object->collision_position, object->player.weapon_scale);
}

void FUN_0057af60(Unk4cdef0Obj *obj, void *destination) {
    i32 elapsed = (i32)obj->f98c;
    if (elapsed % 2 == 0) {
        f32 seconds = (f32)elapsed;
        if (obj->f990 != seconds) {
            obj->f990 = seconds;
            disorientAxis = 0;
            while ((disorientAxis & 5) == 0) {
                if (NuFloatRand((struct NURAND *)&GAMERAND) < 0.5f) {
                    disorientAxis |= 1;
                }
                if (NuFloatRand((struct NURAND *)&GAMERAND) < 0.5f) {
                    disorientAxis |= 2;
                }
                if (NuFloatRand((struct NURAND *)&GAMERAND) < 0.5f) {
                    disorientAxis |= 4;
                }
            }
        }
    }

    if ((disorientAxis & 1) != 0) {
        obj->pitch_angle = SeekRot(obj->pitch_angle, (u16)(obj->pitch_angle + 0x4000), 3.0f);
    }
    if ((disorientAxis & 2) != 0) {
        obj->angle_246 = SeekRot(obj->angle_246, (u16)(obj->angle_246 + 0x4000), 3.0f);
    }
    if ((disorientAxis & 4) != 0) {
        obj->roll_angle = SeekRot(obj->roll_angle, (u16)(obj->roll_angle + 0x4000), 3.0f);
    }

    nuvec_s delta;
    f32 distance_squared = NuVecDistSqr((nuvec_s *)obj->v80, (nuvec_s *)obj->v94c, (nuvec_s *)&delta);
    f32 speed = 75.0 / (distance_squared / 6.0 + 1.0);
    f32 ratio = (delta.x + (f64)0.01f) / (delta.z + (f64)0.01f);
    nuvec_s velocity;
    velocity.x = (1.0f - 1.0f / ratio) * speed;
    velocity.y = 0.0f;
    velocity.z = 1.0f / ratio * speed;
    if (velocity.x > 100.0) {
        velocity.x = 100.0f;
    } else if (velocity.z > 100.0) {
        velocity.z = 100.0f;
    }
    if ((delta.x < 0.0f && velocity.x > 0.0f) || (delta.x > 0.0f && velocity.x < 0.0f)) {
        velocity.x = -velocity.x;
    }
    if ((delta.z < 0.0f && velocity.z > 0.0f) || (delta.z > 0.0f && velocity.z < 0.0f)) {
        velocity.z = -velocity.z;
    }
    obj->velocity = velocity;
}

struct CHARACTER_MODEL_LAYERS;
struct MINIANIMPACKET_s;
struct DETONATOR_s;
struct SMObj0062f070;
struct MvAnim004cab90;
struct Unk004caa70;

struct Unk4ce100Model {
    u8 pad0[0xc];
    i32 *action_animations; // 0x0c
    u8 pad10[0x6c - 0x10];
};

struct Unk4ce100CharSys {
    u8 pad0[0x18];
    Unk4ce100Model *models; // 0x18
    i16 *model_index;       // 0x1c
};
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
extern i32 LEGOCONTEXT_SPECIALMOVE;
extern i32 g_unk0096052c;
extern i16 id_PENGUIN;
extern u16 id_BOSSBOT;
extern i16 id_GLIDEPACK;
extern i16 id_UMBRELLA;
extern u32 g_unk00ec63c0;
extern f32 g_unk00960f94;
extern i32 (*g_unk00967804)(GameObject_s *);
i32 Techno_FindOperator(void *target, GAMEPAD_s **pad, GameObject_s **operator_object);
void SpecialMove_PickAnim_0062f070(SMObj0062f070 *obj);
u32 ActionInfoFlags(i32 action);
DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model_, MINIANIMPACKET_s *mini_packet, f32 frame_step, f32 movement_speed, f32 blend_step);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       struct numtx_s *particle_orientation);
void FUN_0041e930(GameObject_s *obj);
i32 Unk005cfd70(char *obj);
i32 Unk_0065c4c0(char *obj);

extern GameObject_s *player;
void GetRotationAngles(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       struct numtx_s *particle_orientation);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void NewRumble(nupad_s *pad, float strength, i32 a);

void TractorBeamCode(GameObject_s *object);

static f32 InverseLerpFactor(f32 a, f32 b, f32 c);
i32 RotDiff(u16 current, u16 target);
void AddVariableShotDebrisEffectTimed5(i32 effect_index, nuvec_s *position, nuvec_s *momentum, nuvec_s *position_delta, i32 count,
                                       f32 duration, numtx_s *emitter_orientation, numtx_s *particle_orientation, u16 a, i8 b);
f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
void FUN_0050db90(struct Unk0050db90Obj *obj, struct Unk0050db90Out *out);

extern i32 g_unk00aca588;
extern nuvec_s v001;

extern u16 id_DUSTBINLORRY;
extern u16 id_KILLERCROCJETSKI;
extern u16 id_PENGUIN_UBOAT;
extern u16 id_PENGUIN_SUB;
extern u16 id_POLICEJETSKI;
extern u16 id_ROBINJETSKI;
extern u16 id_ROBINSUB;
extern u16 id_HOVERGUNKER;

struct Unk4ceac0Effect {
    i32 effect; // 0x00
    u8 pad4[0x14 - 4];
};

struct Unk4cfe00Info {
    char pad0[0x28];
    f32 f28;
    char pad2c[0x5a - 0x2c];
    u8 b5a;
};

extern ACTIONINFO_s *APIActionInfo;
i32 GetAnimBlendMode(void);

extern i32 (*g_unk00ac757c)(char *, i32);

struct Unk4cfbb0Sub {
    char pad0[0x14];
    i32 f14;
};

struct Unk4cfbb0Res {
    char pad0[0xc];
    Unk4cfbb0Sub *p;
};

i32 RotDiff(u16 current, u16 target);

// from saga-pc legogame/move.cpp
struct AIPACKET;
struct CHARACTER_MODEL_LAYERS;
struct GAMEPAD;
struct PLAYERCHARACTERCONFIG;
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct characterdata_s;
#define CHARACTER_CONTEXT_NONE (-1)
#define CHARACTER_CONTEXT_DISORIENTATE 64
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
typedef void (*FUN_0057af60_fn)(struct gameobject_s *, NUVEC *);
void FUN_007afbd0(void *, int);
typedef void (*FUN_007afbd0_fn)(struct gameobject_s *);
struct animpacket_s;
extern "C" void DisorientateCode(GAMEOBJECT *, NUVEC *, f32);

void DisorientateCode(GAMEOBJECT *object, NUVEC *target, f32 distance) {
    if (target != NULL) {
        if (object->player.character_context != CHARACTER_CONTEXT_DISORIENTATE) {
            object->player.context_timer = 0.0f;
        }
        object->player.character_context = CHARACTER_CONTEXT_DISORIENTATE;
        object->player.external_force = *target;
    }
    if (object->player.character_context != CHARACTER_CONTEXT_DISORIENTATE) {
        return;
    }
    ((FUN_0057af60_fn)FUN_0057af60)(object, &object->player.external_force);
    object->player.context_timer += FRAMETIME;
    if (NuVecDistSqr(&object->collision_position, &object->player.external_force, NULL) > (f64)distance * 1.5 &&
        object->player.context_timer > 3.0f) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        ((FUN_007afbd0_fn)FUN_007afbd0)(object);
    }
}

void Cheat_SpecialHits(float damage, nuvec_s *position) {
    char *hits[14] = {"Pow!",    "Smack!", "Bing!", "KaPow!", "Krakt!", "Zowie!", "Clank!",
                      "Crunch!", "Zap!",   "Slap!", "Zoink!", "Splat!", "Biff!",  "Crack!"};
    if (damage != 0.0f && Cheat_IsOn(&g_unk00dfb180[CHEAT_HITBUBBLES])) {
        AddGameMessage(hits[qrand() / (0xffff / 14 + 1)], position, 0.0f, 0, 2.0f, 0xff, 0xff, 0xff, 0x47, 0.2f);
    }
}

GravityLevel *g_unk009ca80c;
GravityLevel *g_unk009ca810;
GravityLevel *g_unk009ca878;
GravityLevel *g_unk009ca85c;
GravityLevel *g_unk009ca860;
GravityLevel *g_unk009ca864;
extern u16 id_MANBAT;
extern u16 id_KILLERMOTH;

extern u16 id_CLOWNWALKER;
extern i16 g_unk00961a88;
extern i32 g_unk00960578;
struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern f32 g_unk00960be0;
extern TIMER g_unk00a95fa4;
f32 NuSinApprox(i32 angle);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 GetUnk009cf408(void);
bool IsByte9e1NotEight(struct Byte9e1View *p);
i32 Unk_0065c4c0(char *obj);

struct GravityLevel {
    char pad0[0x64 - 0x0];
    u32 flags; // 0x64
};

struct GravityType {
    char pad0[0xb8 - 0x0];
    f32 gravity; // 0xb8
    char padbc[0xdc - 0xbc];
    f32 jump_hold_duration; // 0xdc
    char pade0[0x13c - 0xe0];
    u32 flags13c; // 0x13c
    char pad140[0x144 - 0x140];
    u32 flags144; // 0x144
    char pad148[0x14c - 0x148];
    u32 flags14c; // 0x14c
    char pad150[0x22b - 0x150];
    i8 hover_fall_mode; // 0x22b
};

struct GravityData {
    char pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    char pad8[0x24 - 0x8];
    GravityType *type; // 0x24
};

struct GravityModel {
    char pad0[0xc - 0x0];
    void **anims; // 0xc
};

// What ApplyGravity (0x004cffa0) reads, names after the saga GAMEOBJECT.
struct GravityObj {
    char pad0[0x39 - 0x0];
    u8 anim_blending; // 0x39
    char pad3a[0x3e - 0x3a];
    i16 animation; // 0x3e
    char pad40[0x50 - 0x40];
    GravityModel *model; // 0x50
    GravityData *data;   // 0x54
    char pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    char pad74[0x84 - 0x74];
    f32 collision_y; // 0x84
    char pad88[0xa8 - 0x88];
    f32 scale; // 0xa8
    char padac[0x194 - 0xac];
    f32 upper_y; // 0x194
    char pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    char pad1a4[0x1ac - 0x1a4];
    f32 origin_y; // 0x1ac
    char pad1b0[0x1fc - 0x1b0];
    u32 flags1fc; // 0x1fc
    char pad200[0x21c - 0x200];
    f32 floor_height; // 0x21c
    f32 water_height; // 0x220
    char pad224[0x24c - 0x224];
    u8 b24c;         // 0x24c
    u8 ground_flags; // 0x24d
    char pad24e[0x24f - 0x24e];
    u8 ground_layer; // 0x24f
    char pad250[0x251 - 0x250];
    i8 surface; // 0x251
    char pad252[0x254 - 0x252];
    u8 draw_result; // 0x254
    char pad255[0x8ac - 0x255];
    f32 contact_y; // 0x8ac
    char pad8b0[0x988 - 0x8b0];
    f32 hover_target_y; // 0x988
    f32 f98c;           // 0x98c
    char pad990[0x9a8 - 0x990];
    GravityObj *force_target; // 0x9a8
    char pad9ac[0x9d0 - 0x9ac];
    u16 action; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    char pad9da[0x9db - 0x9da];
    i8 context; // 0x9db
    char pad9dc[0x9df - 0x9dc];
    u8 jump_kind; // 0x9df
    char pad9e0[0x9e4 - 0x9e0];
    u32 flags9e4; // 0x9e4
    char pad9e8[0x112c - 0x9e8];
    SmartBombPads *pad; // 0x112c
    char pad1130[0x1158 - 0x1130];
    i32 takeover_source; // 0x1158
    char pad115c[0x1160 - 0x115c];
    GravityObj *p1160; // 0x1160
    i32 i1164;         // 0x1164
    char pad1168[0x1210 - 0x1168];
    f32 jump_timer; // 0x1210
    char pad1214[0x1224 - 0x1214];
    f32 terrain_offset; // 0x1224
    char pad1228[0x122c - 0x1228];
    f32 fall_recovery_timer; // 0x122c
    char pad1230[0x1244 - 0x1230];
    f32 fall_hover_height; // 0x1244
    char pad1248[0x127c - 0x1248];
    f32 f127c; // 0x127c
    char pad1280[0x130c - 0x1280];
    u32 flags130c; // 0x130c
    char pad1310[0x131c - 0x1310];
    u8 jump_state; // 0x131c
    char pad131d[0x137c - 0x131d];
    i32 i137c; // 0x137c
    char pad1380[0x1410 - 0x1380];
    u8 b1410; // 0x1410
    char pad1411[0x1418 - 0x1411];
    u32 flags1418; // 0x1418
    char pad141c[0x1450 - 0x141c];
    f32 surface_normal_y; // 0x1450
    char pad1454[0x1524 - 0x1454];
    f32 bottom; // 0x1524
    f32 top;    // 0x1528
    char pad152c[0x155c - 0x152c];
    f32 hover_override; // 0x155c
    char pad1560[0x1570 - 0x1560];
    f32 fall_timer; // 0x1570
    char pad1574[0x15b0 - 0x1574];
    u16 character; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1[0x15c2 - 0x15c1];
    u8 movement_mode; // 0x15c2
    char pad15c3[0x15f4 - 0x15c3];
    i32 i15f4; // 0x15f4
};

void ApplyGravity(void *obj, f32 *gravity, f32 hover_height, f32 seek_rate, f32 *ground_height);

// ---- 0x004d1100

struct __declspec(align(16)) Unk4d1100VuVec {
    f32 x, y, z, w;

    Unk4d1100VuVec(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
        w = 1.0f;
    }

    void Norm() {
        NuVecNorm((nuvec_s *)this, (nuvec_s *)this);
        w = 1.0f;
    }

    Unk4d1100VuVec operator*(f32 s) const {
        return Unk4d1100VuVec(x * s, y * s, z * s);
    }
};

struct Unk4d1100GameChar {
    u8 pad00[0xac];
    f32 walk_speed;       // 0xac
    f32 run_speed;        // 0xb0
    f32 backwards_factor; // 0xb4
    u8 padb8[0xc4 - 0xb8];
    f32 jump_duration; // 0xc4
    u8 padc8[0xd8 - 0xc8];
    f32 velocity_seek_rate; // 0xd8
    u8 paddc[0x108 - 0xdc];
    f32 turn_rate; // 0x108
    f32 f10c;      // 0x10c, turn rate at run speed
    u8 pad110[0x118 - 0x110];
    f32 jump_move_speed_scale; // 0x118
    u8 pad11c[0x130 - 0x11c];
    f32 banking; // 0x130
    f32 f134;    // 0x134, the same for 0x132e in a vehicle area
    u8 pad138[0x13c - 0x138];
    u32 flags13c; // 0x13c
    u8 pad140[0x144 - 0x140];
    u32 flags144; // 0x144
    u32 flags148; // 0x148
    u32 flags14c; // 0x14c
};

struct Unk4d1100CharData {
    u8 pad00[4];
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 8];
    Unk4d1100GameChar *game_character; // 0x24
};

struct Unk4d1100AnimConfig {
    u8 pad00[4];
    u8 flags; // 0x04, 2 = cycles
};

struct Unk4d1100Model {
    u8 pad00[8];
    Unk4d1100AnimConfig **animation_configs; // 0x08
    void **animation_data;                   // 0x0c
};

struct Unk4d1100Pad {
    nupad_s *bound_pad; // 0x00
    u32 buttons_held;   // 0x04
    u8 pad08[0x26 - 8];
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x54 - 0x2c];
    nuvec_s *operator_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u8 flags5a; // 0x5a
};

// What +0x9bc points at; its type goes with the context.
union Unk4d1100Attached {
    struct {
        u8 pad00[0x28];
        f32 yaw28; // 0x28, degrees
        u8 pad2c[0x34 - 0x2c];
        f32 speed34; // 0x34
        u8 pad38[0x44 - 0x38];
        u8 flags44; // 0x44
    } tube;

    struct {
        u8 pad00[0x40];
        nuvec_s floor_position; // 0x40
    } lever;

    struct {
        u8 pad00[0x76];
        u8 flags76; // 0x76
    } buildit;

    struct {
        u8 pad00[0x58];
        nuvec_s position; // 0x58
    } context6d;

    struct {
        u8 pad00[0x28];
        nuvec_s position; // 0x28
        u8 pad34[0x72 - 0x34];
        u16 state72; // 0x72
    } context64;

    struct {
        u8 pad00[0x9c];
        nuvec_s hook_origin; // 0x9c
        u8 pada8[0xd0 - 0xa8];
        nuvec_s rider_target_position; // 0xd0
        u8 paddc[0xe0 - 0xdc];
        u16 pitch_adjustment; // 0xe0
        u8 pade2[0xe8 - 0xe2];
        u8 flagse8; // 0xe8
    } zipup;
};

struct Unk4d1100Bolt {
    u8 pad00[0x88];
    nuvec_s position; // 0x88
    u8 pad94[0x102 - 0x94];
    u8 active; // 0x102
};

struct Unk4d1100Part {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x148 - 0x3c];
    u8 active; // 0x148, 1 = in use
};

struct Unk4d1100Climb {
    u8 pad00[0x14];
    u8 flags14; // 0x14
};

struct Unk4d1100Push {
    void *surface; // 0x00
    u8 pad04[0x14 - 4];
    i16 kind14; // 0x14
};

struct Unk4d1100Grabber {
    u8 pad00[0x654];
    f32 turn_scale; // 0x654
    u8 pad658[0x680 - 0x658];
    u16 angle_min; // 0x680
    u16 angle_max; // 0x682
    u8 pad684[0x68a - 0x684];
    u16 last_angle; // 0x68a
    u8 pad68c[0x694 - 0x68c];
    u32 flags694; // 0x694
};

struct Unk4d1100Debris {
    u8 pad00[0x1e0];
    i32 effect1e0; // 0x1e0
};

struct Unk4d1100DebrisSys {
    u8 pad00[8];
    Unk4d1100Debris *entries; // 0x08
};

struct Unk4d1100World {
    u8 pad00[0x138];
    Unk4d1100DebrisSys *debris; // 0x138
    u8 pad13c[0x4800 - 0x13c];
    Unk4d1100Grabber *grabber; // 0x4800
};

struct Unk4d1100Level {
    u8 pad00[0x148];
    f32 f148; // 0x148
    f32 f14c; // 0x14c
};

struct Unk4d1100Action {
    u8 pad00[4];
    u32 flags; // 0x04
};

struct Unk4d1100Obj {
    u8 pad00[8];
    u8 anim_packet[0x10];  // 0x08
    f32 blend_source_time; // 0x18
    u8 pad1c[0x38 - 0x1c];
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    i16 blend_source_animation; // 0x3a
    u8 pad3c[0x50 - 0x3c];
    Unk4d1100Model *character_model;   // 0x50
    Unk4d1100CharData *character_data; // 0x54
    u16 facing_angle;                  // 0x58
    u16 movement_facing_angle;         // 0x5a
    nuvec_s position;                  // 0x5c
    nuvec_s velocity;                  // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u8 pada4[0xac - 0xa4];
    f32 collision_radius; // 0xac
    u8 padb0[0x178 - 0xb0];
    nuvec_s collision_min;  // 0x178
    nuvec_s collision_max;  // 0x184
    nuvec_s upper_position; // 0x190
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x1f8 - 0x1a8];
    u32 flags1f8;               // 0x1f8
    u32 flags1fc;               // 0x1fc
    nuvec_s movement_direction; // 0x200
    u8 pad20c[0x220 - 0x20c];
    f32 water_height; // 0x220
    u8 pad224[0x244 - 0x224];
    u16 pitch_angle;    // 0x244
    u16 movement_angle; // 0x246
    u16 roll_angle;     // 0x248
    u8 pad24a[0x24c - 0x24a];
    i8 player_index; // 0x24c
    u8 ground_flags; // 0x24d
    u8 pad24e[0x251 - 0x24e];
    i8 floor_surface; // 0x251
    u8 pad252[0x257 - 0x252];
    u8 dead; // 0x257
    u8 pad258[0x94c - 0x258];
    nuvec_s external_force;   // 0x94c
    nuvec_s context_position; // 0x958
    f32 f964;                 // 0x964
    f32 f968;                 // 0x968
    u8 pad96c[0x988 - 0x96c];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u8 pad990[0x9a0 - 0x990];
    f32 airborne_action_timer; // 0x9a0
    u8 pad9a4[0x9a8 - 0x9a4];
    void *force_target; // 0x9a8
    u8 pad9ac[0x9bc - 0x9ac];
    Unk4d1100Attached *attached; // 0x9bc
    u8 pad9c0[0x9c8 - 0x9c0];
    u16 saved_pitch; // 0x9c8
    u8 pad9ca[0x9d0 - 0x9ca];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 context_phase;     // 0x9d9
    u8 pad9da;            // 0x9da
    i8 character_context; // 0x9db
    u8 pad9dc;            // 0x9dc
    u8 context_variant;   // 0x9dd
    i8 special_move;      // 0x9de
    u8 movement_state;    // 0x9df
    u8 pad9e0[4];
    u32 context_flags; // 0x9e4
    u8 pad9e8[0x1108 - 0x9e8];
    nuvec_s attack_target_position; // 0x1108
    u8 pad1114[0x112c - 0x1114];
    Unk4d1100Pad *pad; // 0x112c
    u8 pad1130[0x1138 - 0x1130];
    Unk4d1100Part *incoming_part; // 0x1138
    Unk4d1100Part *blocked_part;  // 0x113c
    Unk4d1100Part *force_part;    // 0x1140
    Unk4d1100Climb *p1144;        // 0x1144
    u8 pad1148[0x119c - 0x1148];
    Unk4d1100Obj *block_attacker; // 0x119c
    Unk4d1100Obj *incoming_melee; // 0x11a0
    u8 pad11a4[0x11a8 - 0x11a4];
    Unk4d1100Bolt *incoming_bolt; // 0x11a8
    Unk4d1100Bolt *blocked_bolt;  // 0x11ac
    u8 pad11b0[0x11e4 - 0x11b0];
    f32 delayed_turn_timer; // 0x11e4
    u8 pad11e8[0x1220 - 0x11e8];
    f32 directional_seek_multiplier; // 0x1220
    u8 pad1224[0x1254 - 0x1224];
    f32 speed_boost; // 0x1254
    u8 pad1258[0x127c - 0x1258];
    f32 f127c; // 0x127c
    u8 pad1280[0x12f4 - 0x1280];
    u16 delayed_turn_target_angle; // 0x12f4
    u16 force_heading;             // 0x12f6
    u16 current_input_angle;       // 0x12f8
    u8 pad12fa[0x1304 - 0x12fa];
    u16 movement_lean_angle;  // 0x1304
    u16 secondary_lean_angle; // 0x1306
    u16 tertiary_lean_angle;  // 0x1308
    u8 pad130a[0x130c - 0x130a];
    u32 flags130c; // 0x130c
    u8 pad1310[0x1319 - 0x1310];
    u8 block_latch; // 0x1319
    u8 pad131a[0x131c - 0x131a];
    u8 jump_variant_state; // 0x131c
    u8 pad131d[0x132e - 0x131d];
    u16 lean132e; // 0x132e
    u8 pad1330[0x133c - 0x1330];
    f32 seek_scale133c; // 0x133c
    u8 pad1340[0x1350 - 0x1340];
    void *p1350; // 0x1350
    u8 pad1354[0x13c4 - 0x1354];
    nuvec_s *context_target_position; // 0x13c4
    u8 pad13c8[0x1404 - 0x13c8];
    f32 max_y_rot_seek; // 0x1404
    u8 pad1408[0x140c - 0x1408];
    u32 flags140c; // 0x140c
    u32 flags1410; // 0x1410
    u32 flags1414; // 0x1414
    u32 flags1418; // 0x1418
    u8 pad141c[0x1440 - 0x141c];
    nuvec_s target_velocity; // 0x1440
    u8 pad144c[0x1568 - 0x144c];
    f32 animation_speed_multiplier; // 0x1568
    u8 pad156c[0x1578 - 0x156c];
    Unk4d1100Push *push1578; // 0x1578
    u8 pad157c[0x15aa - 0x157c];
    u16 previous_movement_angle; // 0x15aa
    u8 pad15ac[0x15b0 - 0x15ac];
    u16 id15b0; // 0x15b0
    u8 pad15b2[0x15c2 - 0x15b2];
    u8 movement_mode; // 0x15c2
};

extern i32 g_unk00960498;
extern i32 g_unk0096052c;
extern nuvec_s v010;
extern i32 g_unk0095fc20;

extern i32 BonusWinner;
extern u16 id_POISONIVY;
extern f32 g_unk00abe2f0;
extern f32 g_unk00960be4;
extern LEVELDATA_s *levelconfig_ldata;
extern i16 g_unk00961b24;
extern f32 g_unk009677f8;
extern i32 g_unk00ad1fd8;
extern TERRSURFACE_s SurfaceTypes[32];

struct WORLDINFO_s;
struct Unk5d7ee0Node;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 Techno_FindOperator(void *target, GAMEPAD_s **pad, GameObject_s **operator_object);
i32 MovingBackwards(GameObject_s *object);
i32 GameAudio_GetSfxId(i32 sfx);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);
i32 RotatingSameDirection(u16 a, u16 b, u16 c);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
void SeekRotToFacing(struct RotSeekView *o);
void SeekRotToBack(struct RotSeekView *o);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
i32 NuAtan2D(f32 dx, f32 dy);
void *FUN_00601460(struct Unk00601460 *p, struct Unk00601460Mtx *out);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);
i32 FUN_004f4280(char *obj);
void GizGetBuildItPlayerPos(GameObject_s *player, nuvec_s *position, nuvec_s *target);
void GizBuildItPushAwayFromStart(GameObject_s *player, struct GIZBUILDIT_s *buildit);
i32 FUN_006451c0(GameObject_s *obj, i32 target);
void FUN_00659c10(struct Unk659c10Obj *obj);
i32 FUN_005f2420(char *obj);
i32 Unk005f1fa0(struct Unk005f1fa0Obj *obj);
i32 SuperCarry_Carrying(GameObject_s *object);
i32 WhipObjCheck(struct WhipObjView *o);
u32 FUN_0062eed0(struct SMObjView2_s *obj);
u32 FUN_0062f2b0(char *obj);
i32 SpecialMove_HasNextPhase(GameObject_s *object);
static f32 InverseLerpFactor(f32 a, f32 b, f32 c);
i32 FUN_005e5a20(Unk5e5a20Obj *object);
i32 FUN_00659d40(struct Unk659d40Obj *obj, u16 input);
int FUN_0065a0a0(struct Unk0065a0a0Obj *obj);
i32 FUN_005e2c60(struct Unk005e2c60Obj *o);
i32 FUN_00678170(struct Unk678170Obj *o);
i32 FUN_00608980(struct Unk00608980Obj *o);
i32 Unk5e1e80_Calc(struct Unk5e1e80 *p);
i32 FUN_00637430(struct Unk00637430Obj *o);
i32 Unk_ClimbVelocity_005e4790(struct Unk5e4790Obj *o);
i32 FUN_005e4080(struct Unk5e4080Obj *o, u16 input);
void Techno_SetUnk15c2(struct TechnoView_005ade50 *t);
i32 FUN_005adc70(char *self);
extern "C" void Hat_GetAbsTargetPos(Unk4d1100Attached *machine, nuvec_s *position, i32 a);
i32 FUN_005a7cc0(struct TechnoSteerView *obj);
i32 Unk_0040c410(struct Unk0040c410Obj *obj);
i32 SteerTowardsTarget(struct SteerObj *o);
i32 FUN_004f2810(struct Unk004f2810 *p);
i32 FUN_0064bfd0(char *o);
i32 FUN_005d0910(JObj *object);
i32 FUN_00644dc0(GameObject_s *object, f32 speed, u16 target);
i32 FUN_005f1ff0(char *o);
void FUN_0062ffc0(char *obj);
void FUN_00630320(char *obj);
void FUN_0042fec0(struct Unk42fec0Obj *obj);
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
f32 AnimStopFrame(CHARACTERMODEL_s *model, i32 animation);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
extern "C" f32 NuAnimEndFrame(void *animation_data);
i32 FUN_0063a2f0(struct Unk0063a2f0Obj *obj);
i32 StepBackFromTarget(struct Unk0063a360Obj *object);
u64 Cheats_CheckFlags(u64 flags);
i32 FUN_005f9ce0(struct Obj005f9ce0 *o, u16 a2, f32 a3, f32 a4, f32 a5);
i32 FUN_005f23e0(char *obj);
void FUN_005d7a10(nuvec_s *points, f32 duration, u32 colour, Unk5d7ee0Node **handle, i32 mode, void *owner);
f32 Obj_GetAnimSpeed(struct Obj0065cc10 *obj);
f32 FUN_008eec60(void *surf, nuvec_s *pos, nuvec_s *out, i32 *outA, i32 *outB, f32 *frac, f32 *frac2, f32 *total);
void FUN_006757a0(JObj *object, nuvec_s *out);
f32 Unk_0065c5b0(JObj *object);
void FUN_005f9e70(JObj *object, f32 *vec);
i32 WorldApplyOffset(f32 *pos);
i32 FUN_0065cad0(JObj *object);
i32 FUN_005de070(WORLDINFO_s *world, GameObject_s *object);

struct BeastWalkChar {
    u8 pad00[0xa8];
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
};

struct BeastWalkCharData {
    u8 pad00[0x24];
    BeastWalkChar *game_character; // 0x24
};

struct BeastWalkView {
    u8 pad00[0x54];
    BeastWalkCharData *character_data; // 0x54
    u8 pad58[0x112c - 0x58];
    Unk4d1100Pad *pad; // 0x112c
};

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct DragWorld {
    char pad0[0x130];
    char *area;
};

extern f32 FRAMETIME;
extern char *AREA_9ca8e8;
extern char *AREA_9ca928;
struct CableWorldInner;
extern CableWorldInner *AREA_9ca900;
extern char *AREA_9ca938;
void DropInOutCode(struct Unk42de40 *o);
void ApplyGravity(void *o, f32 *a, f32 b, f32 c, f32 *d);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void FUN_004bc680(GameObject_s *o);
f32 Unk_0065c5b0(JObj *obj);
f32 SeekValF(f32 current, f32 target, f32 rate);
char *FUN_005de890(WORLDINFO_s *w, nuvec_s *pos, f32 r, i32 flags);
struct CHARACTERMODEL_s;
struct BoltTypeKw_s;
struct BTWorld_s;
struct GizmoBlowUp_s;

struct MoveVehBoltSys {
    char pad0[0x14];
    void (*shoot_origin)(GameObject_s *object, nuvec_s *origin); // 0x14
    void (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                            BoltTypeKw_s *bolt); // 0x18
};

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id, f32 min_range_squared, GameObject_s *only, i32 any_side);
i32 FUN_004cb620(char *a, char *b);
i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *gizmo_sys, WORLDINFO_s *world, char *object, nuvec_s *origin, nuvec_s *direction, f32 range,
                               f32 range_squared, i32 target_mode, i32 zero, i32 bolt_id);

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 loop);

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

void SetWeaponIn(GameObject_s *o);

i32 FaceOpponent(GameObject_s *o, nuvec_s *position);
i32 FUN_005f1480(GameObject_s *o);
void FUN_005cf760(char *o, i32 type, i32 sfx);

struct MoveVehCInfoEntry {
    u64 pad0;
    u64 flags; // 0x08
};

extern CHARCONTEXTINFO *CInfo;

struct MoveVehBladeInfo {
    i16 glow; // 0x00 from table start
    i16 hit_effect;
    i16 effect_6;
    i16 effect_8;
    u8 colour[3];
    u8 padb[5];
};

#define BladeTab ((MoveVehBladeInfo *)&g_unk00941770[0][1])
extern i32 g_unk00960578;
extern f32 g_unk00960be4;
extern f32 g_unk00abe2f0;
struct SOCKSYS_s;
u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);

void FUN_0062fd70(char *o);
void Tag_Check(GameObject_s *o);
void TorpedoCode(struct Unk004fe0c0Obj *obj, i32 fire, f32 fire_cooldown);
void Unk_0066d180(GameObject_s *o);
void TractorBeamCode(GameObject_s *o);
void APIObjectVelocities(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
void AddSurfaceRipples(GameObject_s *o);

#define OF(T, off) (*(T *)(object + (off)))

struct NetCharView;
struct Unk4c6fa0Obj;
struct HeadObj;
struct MovePart;
struct GAMECAMERA_s;
struct nupad_s;
extern nuvec_s v001;
extern GameObject_s *player;
i32 qrand(void);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);

void BobaRocket_Move(MovePart *part, f32 elapsed);
void PartRandomizeSeedsUnk(char *p);
void FUN_004c6fa0(GameObject_s *obj_, i32 arg);
Part8380 *FUN_005f7d90(void *owner, nuvec_s *position, f32 radius, u32 flags, f32 range);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void PlaySfx(char *name, nuvec_s *position);

struct PART_s;
struct JObj;
struct FlagView;
struct Unk42f3a0;
struct Unk004fdce0Obj;
struct Unk5d7ee0Node;
struct Unk631040Obj;
struct APIDEBRISSYS_s;

struct Unk004d6360Special {
    u32 words[4];
};

extern AddPartParams Default_ADDPART;
extern i32 g_unk00961c14;
extern i32 g_unk00aca580;
extern i32 g_unk00962144;
extern i32 g_unk00ace09c;
extern i32 g_unk00ace098;
extern u16 id_POLICECHOPPERBOSS;
extern u32 g_unk009623b4;

extern u16 id_BATCAR;
extern i32 g_unk0093a4c4[2];
extern i32 g_unk00aca588;
void FUN_004fdce0(Unk004fdce0Obj *obj);
f32 StreakTimeFloatFromChar(u8 time);
void FUN_005d7a10(nuvec_s *points, f32 duration, u32 colour, Unk5d7ee0Node **handle, i32 mode, void *owner);
__int64 PlayerItems_GetField64(char *p);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void Cheat_SpecialHits(float damage, nuvec_s *position);
void FUN_00439d10(char *obj);
void FUN_0040e1e0(char *object, i32 mode);
void FUN_00643ec0(char *obj, i32 mode);
void BobaRocket_Kill(MovePart *part);
void Unk_004cb370(char *part);
PART_s *AddPart(AddPartParams *parameters);

void FUN_004fa390(GameObject_s *object);
void FUN_004fa900(GameObject_s *object, i32 mode, f32 spread, i32 idx);
char *FUN_0042f3a0(Unk42f3a0 *o);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
void AddVariableShotDebrisEffectTimed5(i32 effect_index, nuvec_s *position, nuvec_s *momentum, nuvec_s *position_delta, i32 count,
                                       f32 duration, NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 render_priority,
                                       i8 timed_flags);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" f32 NewRayCastGetTOFI(void);
u32 ObjBlocking(GameObject_s *object);
i32 GameAudio_GetSfxId(i32 sfx);
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
i32 GetMenuID();
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void DebFreeInstantly(i32 *handle);
void FUN_0048b7b0(char *world, nuvec_s *pos);
void Unk631040(Unk631040Obj *obj, f32 *m, nuvec_s *out);
i32 RotDiff(u16 current, u16 target);

struct GameDebrisEntry {
    i32 effect;
    char pad4[0x10];
};

struct GameDebrisSys {
    char pad0[8];
    GameDebrisEntry *entries; // 0x08
};

// The game's own character data (character_data + 0x24).
struct Unk004d6360GameChar {
    char pad0[0xb0];
    f32 run_speed; // 0xb0
    char padb4[0x13c - 0xb4];
    u32 flags_13c;
    char pad140[4];
    u32 flags_144;
    char pad148[4];
    u32 flags_14c;
    char pad150[0x178 - 0x150];
    u32 spark_joints; // 0x178: one bit per point of interest
    char pad17c[0x1f4 - 0x17c];
    i8 streak_colours[4];
    i8 streak_joints[4][2];
    u8 streak_times[4];
    char pad204[0x210 - 0x204];
    i8 foot_joints[2]; // 0x210
    i8 rocket_joint;   // 0x212
};

struct Unk004d6360CharData {
    char pad0[4];
    u32 model_flags;
    char pad8[0x24 - 8];
    Unk004d6360GameChar *game_character;
};

struct Unk004d6360Anim {
    char pad0[0xa];
    i8 locator;
};

struct Unk004d6360Model {
    char pad0[8];
    Unk004d6360Anim **animations;
    char padc[8];
    void *points_of_interest[20]; // 0x14
};

struct StreakObj;
void FUN_004c3ab0(StreakObj *object, i32 blade, i32 effect);

static __forceinline u32 PackColour(i32 r, i32 g, i32 b, i32 a) {
    return (a << 24) | ((b & 0xff) << 16) | ((g & 0xff) << 8) | (r & 0xff);
}

struct PlayerPad {
    u32 pad0;
    u32 lo;
    u32 hi;
};

extern u32 g_unk00ec63c0;
extern u32 g_unk00ec63c4;
extern u32 g_unk00ec63c8;

extern i16 id_POLICECHOPPER;
extern u16 id_DODGEM;
extern f32 FRAMETIME;
extern char *g_unk009ca88c;
extern i32 g_unk00aca580;

struct VehCharData {
    char pad0[0x13c];
    u32 flags; // 0x13c
    char pad140[0x240 - 0x140];
};

struct VehJoint {
    f32 rotation_x, rotation_y, rotation_z;
    char pad0c[0x24];
    u8 joint_index; // 0x30
    u8 flags;       // 0x31
    char pad32[2];
};

struct GRAPPLE;
struct Unk415bc0Obj;
struct Unk43d5b0;
i32 Techno_FindOperator(void *object, GAMEPAD_s **pad, GameObject_s **out);
void KeepWeaponOut(GameObject_s *o);

void FUN_005051d0(char *self);
i32 FUN_004fb660(GameObject_s *o, i32 alt);
void FUN_004cc1e0(GameObject_s *o, i32 pressed, f32 time);
i32 Cheat_IsOn(CHEAT_s *cheat);
void TractorBeamCode(GameObject_s *o);
void FUN_0065cc60(char *o);
void FUN_005e5850(GameObject_s *obj_, WORLDINFO_s *world);

void FUN_005d0400(char *obj);
void FUN_00631120(struct Unk631120Obj *obj);
void FUN_004317e0(GameObject_s *o, f32 dt);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void EngineNoiseCode(struct Unk59f6d0Obj *obj, i32 flag, i32 amount);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);
i32 GCData_GetSfxId(i32 index);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
i32 RotDiff(u16 current, u16 target);
GRAPPLE_s *DynamicGrapple_Attach(void *object, u8 value);
i32 FUN_005de070(WORLDINFO_s *w, GameObject_s *o);

i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void FUN_0043d5b0(Unk43d5b0 *p);
extern f32 Unk009612e4;

f32 FUN_004ba060(GameObject_s *go, f32 x);

f32 FUN_004b87f0(GameObject_s *object);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);

i32 FUN_00631c30(GameObject_s *o);

struct CollectEntry_s;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
struct EXPLOSION;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags, i32 b);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume);
extern f32 AreaPickupScale;

int ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);

#define VEH_DATA (*(char **)(OF(char *, 0x54) + 0x24))

static inline i32 VehPlayerSfxBits(char *object) {
    if ((OF(u8, 0x1fc) & 0x80) && (OF(u8, 0x24c) == 0 || OF(u8, 0x24c) == 1)) {
        return 1 << OF(u8, 0x24c);
    }
    return 0;
}

#define VEH_JOINT ((VehJoint *)(object + 0x1470))

#undef VEH_JOINT
#undef VEH_DATA
void FUN_004be910(GameObject_s *o);
void FUN_005f9b90(char *obj);
void FUN_00631960(GameObject_s *o);
void JumpCode(GameObject_s *o, i32 a, i32 b, u32 c, i32 d, i32 e, i32 f);
void FUN_00645f20(WORLDINFO_s *world, GameObject_s *object);
void FUN_006386f0(char *object, i32 flag);
i32 NuAtan2D(f32 x, f32 z);
extern i32 g_unk00ac7454;
extern i32 g_unk00965498;

void FUN_00500590(struct FzWorld *world, GameObject_s *obj_, i32 flag, f32 radius);

extern i16 id_MRFREEZE;
extern i32 BonusArea;
extern char *g_unk009ca828;
extern i32 g_unk009c5a00;
extern i32 g_unk00ac74f0;
struct LEVELDATA_s;
extern LEVELDATA_s *BatcaveLevels[6];

extern i32 g_unk00962144;
extern u16 id_POISONIVY;
extern i16 id_CLAYFACE;
extern u16 id_STOMPYROBOT;
extern i32 g_unk00960574;

i32 Techno_FindOperator(void *object, GAMEPAD_s **pad, GameObject_s **out);
void KeepWeaponOut(GameObject_s *o);

void FUN_00637200(struct Unk637200Obj *o);
void FUN_004c11f0(GameObject_s *o, i32 a);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *o, nuvec_s *pos, f32 h, i32 mask);
extern "C" i32 ShadowInfo(void);
void FUN_00663fb0(void *unused, struct Unk663fb0Obj *obj);
void Signal_MoveCode(char *world, GameObject_s *object_);
void FUN_004be910(GameObject_s *o);

void FUN_00645660(struct Unk645660Obj *obj, i32 unused);

void FUN_00631960(GameObject_s *o);
void FUN_005e4500(struct Unk5e4500Obj *o);
void FUN_005e1490(void *world, struct Unk5e1490Obj *obj);
void FUN_005e25e0(GameObject_s *o);
void FUN_005e3850(struct Unk5e3850Obj *o);
void FUN_0064b630(char *o, i32 jump);

void FUN_004317e0(char *obj, f32 dt);
i32 FUN_0065a100(struct Unk65a100Obj *obj, struct Unk65a100Input *input);
void PushCode(struct PushObj *object, i32 allow_push);
void FUN_005d0160(char *obj);
void TakeOverCode(GameObject_s *o, i32 a);
void FUN_0062fd70(char *obj);
void FUN_00630910(char *obj, u32 mask, i32 a3, i32 a4, f32 dt);

void FUN_005fd990(GameObject_s *o, u32 a, u32 b);
void GizPanel_MoveCode(WORLDINFO_s *w, GameObject_s *o, i32 a);
void Grapple_MoveObject(struct GrappleMoveObj *obj);
i32 FUN_004fb2d0(GameObject_s *object);

void FUN_00665380(GameObject_s *o);
i32 FUN_005de070(WORLDINFO_s *w, GameObject_s *o);
void WeaponOutCode(GameObject_s *o);
void WeaponInCode(GameObject_s *o);
void FUN_0063a110(struct Obj0063a110 *o);
void FUN_0063a690(GameObject_s *o);
void FUN_0062b9a0(struct Unk62acf0World *world, char *o);
void FUN_006073a0(GameObject_s *o, i32 a);
void FUN_005f56d0(GameObject_s *o, u32 a, u32 b, i32 c);
void HatTimerUpdate(GameObject_s *o);
struct TechnoHoldWorld;
struct TechnoHoldPlayer;
void FUN_005a8400(TechnoHoldWorld *world, TechnoHoldPlayer *player);
void BuildIt_MoveCode(GameObject_s *o);
void FUN_0063ca10(GameObject_s *o);
void FUN_00676fc0(GameObject_s *o, i32 a);
void Lever_MoveCode(WORLDINFO_s *w, GameObject_s *o);
i32 Cheat_IsOn(CHEAT_s *cheat);
void FUN_005d6d10(struct DETWORLD_s *world, struct Unk5d6d10Obj *o);
void FUN_004f37e0(void *w, GameObject_s *o);

void FUN_0066d190(GameObject_s *o, i32 a);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *o);
void FUN_0040ca00(WORLDINFO_s *w, GameObject_s *o);
void FUN_0040fc20(GameObject_s *o);
void ElectricShock_MoveCode(GameObject_s *go, int unused, int pressed);
void FUN_004b6540(GameObject_s *o, i32 a);
void FUN_0042f4e0(GameObject_s *obj_, i32 unused, i32 pressed);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void HeadMovement(GameObject_s *o);
void CloakMovement(GameObject_s *o);
void HairMovement(GameObject_s *o);

f32 SeekLinearF(f32 current, f32 target, f32 step);
void ConstantRumble(GameObject_s *object, f32 strength, f32 duration);
i32 Cheat_PowerUpActive(i32 index);
void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume);
void ComboRotateCode(GameObject_s *o, i32 action_held);
extern i32 Arcade;
void GameCam_HitJudder(void);

extern i16 id_BAT;

struct Unk4d9290Cfg {
    char pad0[0x1ae];
    i16 f1ae;
    char pad1[0x233 - 0x1b0];
    u8 f233;
};

struct Unk4d9290A {
    char pad0[0x18];
    i32 f18;
    char pad1[0x24 - 0x1c];
    Unk4d9290Cfg *c;
};

struct Unk4d9290 {
    char pad0[0x54];
    Unk4d9290A *a;
    char pad1[0x1308 - 0x58];
    u16 f1308;
    char pad2[0x1312 - 0x130a];
    u8 f1312;
    char pad3[0x15c9 - 0x1313];
    u8 f15c9;
};

void FUN_0062c8e0(char *arg);
extern void ChatterSfx(GameObject_s *g, i32 a, f32 b);

struct Unk62c8e0Rgb;
extern Unk62c8e0Rgb g_unk00960694[];
extern f32 animduration_blendouttime;
void FUN_00423780(char *obj, i32 flag);
i32 GetUnk5f10c0(struct Unk5f10c0View *p);
__int64 GetUnk5f10f0(GameObject_s *p_);
struct PLAYERITEM_s *FUN_005f1260(GameObject_s *obj, u64 mask);
void FUN_005f25e0(struct Unk005f25e0Msg *message, nuvec_s *position, f32 scale);

#define SHOOT_CONFIG (*(char **)(OF(char *, 0x54) + 0x24))
#define SHOOT_HAS_ANIM(anim) ((*(void ***)(OF(char *, 0x50) + 0xc))[anim] != NULL)

#undef SHOOT_HAS_ANIM
#undef SHOOT_CONFIG

i32 FUN_00465310(Unk426f80Obj *obj);

i32 FUN_0045a160(GameObject_s *object);

void Uncouple_Objects(GameObject_s *body, GameObject_s *trailer) {
    JumpLinkView *a = (JumpLinkView *)body;
    JumpLinkView *b = (JumpLinkView *)trailer;
    if (a != 0 && b != 0 && a->f1164 == 1 && b->f1164 == 2) {
        a->f1164 = 0;
        a->f1160 = 0;
        a->f1168 = -1;
        b->f1164 = 0;
        b->f1160 = 0;
        b->f1168 = -1;
        b->f116c = -1;
    }
}

static void Jump_StartSfx(SfxView *o) {
    i16 anim = o->s162c;
    o->b9db = 0x2a;
    o->s9d0 = anim;
    o->f998 = g_942e40;
    o->f98c = g_942e40;
    o->f990 = o->f98c;
    GameAudio_PlaySfx(0xbb, (nuvec_s *)o->pos, 0, 0);
    HitRumble((GameObject_s *)o);
}

i32 FUN_0045a160(GameObject_s *object);

void FUN_00575c80(GameObject_s *go, i32 jump_pressed, i32 unused, void *pad, i32 allow_loop) {
    char *o = (char *)go;
    f32 timer;
    if (*(u8 *)(o + 0x9db) == 0x3a) {
        timer = *(f32 *)(o + 0x804) - FRAMETIME;
        *(f32 *)(o + 0x804) = timer;
        if (timer <= 0.0f) {
            *(u8 *)(o + 0x9db) = 0xff;
        }
        return;
    }
    if (*(u8 *)(o + 0x9db) == 0x36) {
        timer = *(f32 *)(o + 0x804) - FRAMETIME;
        *(f32 *)(o + 0x804) = timer;
        if (timer <= 0.0f) {
            *(u8 *)(o + 0x9db) = 0xff;
            *(i16 *)(o + 0x1a36) = 0;
            *(f32 *)(o + 0x1808) = 0.3f;
        } else {
            u16 angle =
                (u16)((1.0 - (NuSinApprox(0x4000 - (i32)((1.0f - *(f32 *)(o + 0x804) / *(f32 *)(o + 0x810)) * -32768.0)) + 1.0f) * 0.5) *
                      65536.0);
            if ((*(u32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x218) & 0x8000) != 0 && *(f32 *)(o + 0x810) - timer < 0.1f) {
                *(i16 *)(o + 0x1a36) = (i32)SeekValF((f32) * (i16 *)(o + 0x1a36), (f32)angle, 15.0f);
            } else {
                *(u16 *)(o + 0x1a36) = angle;
            }
        }
        return;
    }
    if (*(f32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0x1dc) > 0.0f && *(u8 *)(o + 0x9db) == 0xff) {
        char *other = (char *)GetOtherActivePlayer((struct gameobject_s *)o);
        i32 loop_request = 0;
        i32 roll_request = 0;
        i32 turn_request = 0;
        if (allow_loop != 0 && *(u8 *)(o + 0x1a59) != 0 && other != 0 && *(u8 *)(other + 0x1a59) != 0 && *(u8 *)(other + 0x9db) == 0x36 &&
            *(f32 *)(other + 0x804) < *(f32 *)(other + 0x810) - (f64)0.2f && *(f32 *)(other + 0x804) > 0.3f &&
            FUN_0045a160((GameObject_s *)other) == FUN_0045a160(go)) {
            loop_request = 2;
            jump_pressed = 1;
            goto check;
        } else if (*(f32 *)(o + 0x1808) <= 0.0f) {
            i32 difference = RotDiff(*(u16 *)(o + 0x246), GamePad_InputAngle(go, (GAMEPAD_s *)pad));
            if (*(i32 *)(o + 0x137c) == 0 && *(f32 *)((char *)pad + 0x28) > 0.0f) {
                roll_request = 0;
                if ((u32)(difference + 0x5fff) <= 0x58e2) {
                    roll_request = 2;
                } else if ((u32)(difference - 0x71d) <= 0x58e2) {
                    roll_request = 1;
                }
                if (roll_request == 0) {
                    if (abs(difference) >= 0x4000) {
                        turn_request = 1;
                    } else {
                        loop_request = 1;
                    }
                    goto check;
                }
            } else {
                loop_request = 1;
            check:
                if (allow_loop == 0) {
                    loop_request = 0;
                    turn_request = 0;
                }
            }
        }
        if (jump_pressed == 0) {
            return;
        }
        if (loop_request != 0) {
            if (loop_request != 2 && *(u8 *)(o + 0x1a59) != 0 && other != 0 &&
                (*(u8 *)(other + 0x9db) == 0x2a || *(u8 *)(other + 0x9db) == 0x36 || *(u8 *)(other + 0x9db) == 0x3a)) {
                return;
            }
            *(u8 *)(o + 0x9db) = 0x36;
            *(i16 *)(o + 0x9d0) = *(i16 *)(o + 0x162c);
            *(f32 *)(o + 0x810) = g_942e44;
            *(f32 *)(o + 0x804) = g_942e44;
            ((Unk4bd420Bits *)(o + 0x9e4))->bit9 = qrand() >= 0x8000;
            GameAudio_PlaySfx(0xbb, (nuvec_s *)(o + 0x80), 0, 0);
            Hint_SetComplete(g_unk00960e60);
        } else if (roll_request != 0) {
            if (*(u8 *)(o + 0x1a59) != 0 && other != 0 && (*(u8 *)(other + 0x9db) == 0x2a || *(u8 *)(other + 0x9db) == 0x36)) {
                return;
            }
            *(u8 *)(o + 0x9db) = 0x3a;
            *(i16 *)(o + 0x9d0) = *(i16 *)(o + 0x162c);
            *(f32 *)(o + 0x804) = *(f32 *)(o + 0x810) = 0.75f;
            *(u8 *)(o + 0x9d9) = (u8)(roll_request - 1);
            GameAudio_PlaySfx(0xbb, (nuvec_s *)(o + 0x80), 0, 0);
        } else if (turn_request != 0) {
            if (*(u8 *)(o + 0x1a59) != 0 && other != 0 &&
                (FUN_00631c30((Unk631c30Obj *)other) != 0 || *(u8 *)(other + 0x9db) == 0x36 || *(u8 *)(other + 0x9db) == 0x3a)) {
                return;
            }
            Jump_StartSfx((SfxView *)o);
        }
    }
}

void Jump_ContextSway(JObj *o, numtx_s *m) {
    f32 timer;
    f32 pitch_duration;
    f32 turn_duration;
    if (o->character_data->game_character->unknown_bc > 0.0f) {
        timer = o->context_timer;
        g_94343c = 200;
        g_9cb118 = 0x14;
        pitch_duration = (f32)(o->context_duration * 0.5) * 0.5f;
        turn_duration = g_942e48 * o->context_duration;
        if (!(timer < turn_duration)) {
            return;
        }
        if (pitch_duration > timer) {
            f32 s = NuCosApprox((i32)((1.0f - timer * (1.0f / pitch_duration)) * 16384.0 + 32768.0));
            NuMtxPreRotateX(m, (i16)(i32)((s + 1.0) * -3640.0));
        }
        f32 s = NuSinApprox(0x4000 - (i32)((1.0f - timer * (1.0f / turn_duration)) * -32768.0));
        NuMtxPreRotateZ(m, (i16)(i32)((1.0f - (s + 1.0f) * 0.5f) * (((i32)g_943438 << 16) / 360)));
    } else {
        f32 s = NuSinApprox(0x4000 - (i32)((1.0f - o->context_timer / o->context_duration) * -32768.0));
        NuMtxPreRotateY(m, (i32)((1.0 - (s + 1.0) * 0.5) * 32768.0));
    }
}

void SetBallooningHeight(GameObject_s *p, f32 v) {
    if (p->b9db == 0x5a) {
        p->f988 = v;
    }
}

void LetGoOfBalloon(GameObject_s *o_) {
    Unk4c0de0Obj *o = (Unk4c0de0Obj *)o_;
    if (o->b9db != 0x5d) {
        return;
    }
    i16 idx = o->s9d2;
    o->b9db = 0xff;
    if (((Unk4c0de0World *)WORLD)->lev_objs[idx].active == 0) {
        return;
    }
    i32 k = o->character_data->game_character->streak_joints[8][0];
    if (k == -1) {
        return;
    }
    if (o->p50->slots[k] == 0) {
        return;
    }
    nuvec_s vc[2];
    Unk4c0de0Add p;
    numtx_s m;
    NuMtxSetTranslation(&m, &o->slot_bc8[k].pos);
    vc[0].x = 0.0f;
    vc[0].y = 0.0f;
    vc[0].z = 0.2f;
    NuVecMtxRotate(&vc[0], &vc[0], &m);
    p = (*(Unk4c0de0Add *)&Default_ADDPART);
    p.matrix = &m;
    p.velocity = &vc[0];
    NuSpecialGetRadius((nuhspecial_s *)(&((Unk4c0de0World *)WORLD)->lev_objs[o->s9d2]), &vc[1], &p.f14);
    p.f18 = p.f14;
    p.slot = o->s9d2;
    p.special = &((Unk4c0de0World *)WORLD)->lev_objs[o->s9d2];
    p.time_step = FRAMETIME;
    p.flags = 0x8100200;
    p.gravity = 0.5f;
    p.object = o;
    p.fa0 = o->b259;
    p.collide = (void *)PartCollide_3D;
    if (((Unk4c0de0World *)WORLD)->lev_objs[215].active != 0) {
        p.fbc = (u16)(NuFmod(GameTimer.time_elapsed, 0.4f) / (f64)0.4f * 65536.0);
    } else if (((Unk4c0de0World *)WORLD)->lev_objs[216].active == 0 && ((Unk4c0de0World *)WORLD)->lev_objs[217].active != 0) {
        p.fbc = (u16)(NuFmod(GameTimer.time_elapsed, 3.0f) / 3.0 * 65536.0);
    }
    Unk4c0de0Part *part = (Unk4c0de0Part *)AddPart((AddPartParams *)&p);
    if (part == 0) {
        return;
    }
    part->f228 = ObjHitObj_Flags((GameObject_s *)o);
    if (((Unk4c0de0World *)WORLD)->lev_objs[215].active != 0) {
        part->f12c = 0x28000;
        return;
    }
    if (((Unk4c0de0World *)WORLD)->lev_objs[216].active == 0 && ((Unk4c0de0World *)WORLD)->lev_objs[217].active != 0) {
        part->f12c = 0x5555;
    }
}

void FUN_007afbd0(void *context, i32 value);

void FUN_00577200(JObj *o_, f32 elapsed) {
    u8 *o = (u8 *)o_;
    if (*(u16 *)(o + 0x854) != 0x5a || *(o + 0x851) != 2) {
        return;
    }
    f32 remaining = *(f32 *)(o + 0x810) - elapsed * 2.0f;
    *(f32 *)(o + 0x810) = remaining;
    if (remaining <= 0.0f) {
        FUN_007afbd0(o + 0x7c4, -1);
    }
}

i32 Unk_JumpSlotFromId(i32 id, i32 *next_out) {
    i32 slot = -1;
    i32 next = -1;
    if (id == 0x70) {
        slot = 0;
        next = id + 1;
    } else if (id == 0x72) {
        slot = 1;
        next = id + 1;
    } else if (id == 0x74) {
        slot = 2;
        next = id + 1;
    } else if (id == 0x76) {
        slot = 3;
        next = id + 1;
    }
    if (next_out != 0) {
        *next_out = next;
    }
    return slot;
}

static void FUN_00578890(GameObject_s *go) {
    char *o = (char *)go;
    if (*(i32 *)(o + 0x1298) != -1) {
        nuvec_s colour;
        nuvec_s position;
        nuvec_s delta;
        char *target;
        if (*(u8 *)(o + 0x9db) == 0x1b && (*(u32 *)(o + 0x130c) & 0x100) != 0 && (*(u32 *)(o + 0x130c) & 0x400) == 0 &&
            (target = *(char **)(o + 0x9a8)) != 0) {
            f32 radius;
            rtlDynamicEnable(*(i32 *)(o + 0x1298), 1);
            radius = (f32)(NuVecDist((nuvec_s *)(target + 0x80), (nuvec_s *)(o + 0x80), &delta) * 0.5);
            rtlDynamicSetRadii(*(i32 *)(o + 0x1298), radius, (f32)(radius + 0.5));
            colour.x = 0.0f;
            colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
            colour.z = colour.y;
            rtlDynamicSetColours(*(i32 *)(o + 0x1298), &colour, 0);
            position.x = (f32)(delta.x * 0.5 + *(f32 *)(o + 0x80));
            position.y = (f32)(delta.y * 0.5 + *(f32 *)(o + 0x84));
            position.z = (f32)(delta.z * 0.5 + *(f32 *)(o + 0x88));
            rtlDynamicSetPos(*(i32 *)(o + 0x1298), &position);
        } else if (*(f32 *)(o + 0x11d8) > 0.0f && *(u8 *)(o + 0x131e) != 0) {
            i32 i;
            i32 point_count;
            f32 radius;
            f32 brightness;
            i32 blade;
            position = v000;
            point_count = 0;
            for (i = 0; i < 4; ++i) {
                StreakConfig *data;
                i32 first;
                i32 second;
                if (*(u8 *)(o + 0x258) == 0 || (*(u32 *)(o + 0x130c) & 0x20000000) == 0) {
                    continue;
                }
                data = *(StreakConfig **)(*(char **)(o + 0x54) + 0x24);
                first = data->streak_joints[i][0];
                if (first == -1 || *(i32 *)(*(char **)(o + 0x50) + 0x14 + first * 4) == 0) {
                    continue;
                }
                second = data->streak_joints[i][1];
                if (second == -1 || *(i32 *)(*(char **)(o + 0x50) + 0x14 + second * 4) == 0) {
                    continue;
                }
                NuVecAdd(&position, &position, (nuvec_s *)(o + 0xbc8 + first * 64));
                NuVecAdd(&position, &position, (nuvec_s *)(o + 0xbc8 + second * 64));
                point_count += 2;
            }
            if (point_count <= 0) {
                return;
            }
            NuVecScale(&position, &position, 1.0f / point_count);
            rtlDynamicEnable(*(i32 *)(o + 0x1298), 1);
            radius = (f32)(*(f32 *)(o + 0x11e0) * 3.0 * *(f32 *)(o + 0x11d8) * *(f32 *)(o + 0xa8));
            rtlDynamicSetRadii(*(i32 *)(o + 0x1298), (f32)(radius + 0.25), (f32)(radius + 0.5));
            brightness = qrand() < 0x8000 ? 0.003921569f : 0.007843138f;
            blade = -1;
            if (*(i8 *)(o + 0x24c) != -1 && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
                blade = 0;
            } else if (*(i8 *)(o + 0x24c) != -1 && FUN_00465310((Unk426f80Obj *)go)) {
                blade = 3;
            } else {
                blade = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x1f4);
            }
            if (blade != -1) {
                colour.x = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[0] * brightness;
                colour.y = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[1] * brightness;
                colour.z = ((BladeColour *)((i16(*)[8]) & g_unk00941770[0][2]))[blade].colour[2] * brightness;
            }
            rtlDynamicSetColours(*(i32 *)(o + 0x1298), &colour, 0);
            rtlDynamicSetColours(*(i32 *)(o + 0x1298), &colour, 0);
            rtlDynamicSetPos(*(i32 *)(o + 0x1298), &position);
        }
    }
}

void Unk4c51b0_Clear(Unk4c51b0 *p) {
    if (p != 0) {
        p->a = 0;
        p->b = 0;
        p->c = 0;
        p->d = 0;
        p->e = 0;
        p->f = 0;
        p->g = 0;
        p->h = 0;
        p->i = 0;
        p->j = 0;
    }
}

// from saga-pc legogame/move.cpp BobaRocket_Kill
void BobaRocket_Kill(MovePart *part) {
    EXPLOSION *explosion = Detonate(&part->position, 0x27, 0.75f);
    GameObject_s *owner;
    if (explosion == 0 || (u8)Arcade == 0) {
        return;
    }
    owner = part->owner;
    if (owner != 0 && (owner == Player[0] || owner == Player[1]) && (owner->flags1fc & 1) != 0 && (owner->flags1fc & 0x2000) != 0 &&
        (owner->b24c == 0 || owner->b24c == 1)) {
        explosion->flags |= 0x10000;
        explosion->owner = owner;
    }
}

void Unk_00579a00(char *part) {
    *(u32 *)(part + 0x11c) = (*(u32 *)(part + 0x11c) & ~0x4000) | 0x80;
    PartRandomizeSeedsUnk(part);
}

void FUN_004cdef0(Unk4cdef0Obj *obj, u32 *pos, f32 range);

void FUN_00463020(GameObject_s *obj);

void TractorBeamCode(GameObject_s *object) {
    f32 range;
    f32 range_squared;
    i32 index;
    if (object == 0 || ((Unk4cd9a0World *)WORLD)->area == 0 || (((Unk4cd9a0World *)WORLD)->area->flags & 1) == 0) {
        return;
    }
    if ((object->flags1fc & 0x80) == 0) {
        return;
    }
    if (!Cheat_IsOn(&g_unk00dfb180[CHEAT_TRACTORBEAM]) && !(object->powerup_time > 0.0f)) {
        return;
    }
    if ((object->p54->model_flags & 0x2000) == 0) {
        return;
    }
    range = object->radius * 10.0;
    range_squared = range * range;
    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        GameObject_s *candidate = &Obj[index];
        nuvec_s direction;
        f32 distance;
        f32 collision_range;
        f32 collision_squared;
        if (candidate == 0 || (candidate->flags1fc & 1) == 0 || (candidate->flags1fc & 0x2000) == 0 ||
            (candidate->p54->model_flags & 4) == 0 || (candidate->flags1418 & 0x20) != 0 || (candidate->flags140c & 0x80000000) != 0 ||
            candidate->b24c != -1 || candidate->b24d != 0) {
            continue;
        }
        distance = NuVecDistSqr(&candidate->v80, &object->v80, &direction);
        collision_range = candidate->radius + object->radius;
        collision_squared = collision_range * collision_range;
        if (distance <= collision_squared) {
            ObjHitObj(0, candidate, -1, 0, 0, 1);
            NewRumble(object->p112c->pad0, 0.5f, 0);
            NewBuzz(object->p112c->pad0, 0.1f, 0);
            continue;
        }
        if (range_squared > distance) {
            u16 z;
            u16 y;
            f32 seek_rate;
            GetRotationAngles(&direction, &z, &y);
            AddVariableShotDebrisEffectTimed1(((Unk4cd9a0World *)WORLD)->sys->ent->f528, &object->position, 90, FRAMETIME, z, y, 0);
            seek_rate = (1.0 + NuCosApprox((i32)((1.0 - distance / range_squared) * 16384.0 + 32768.0))) * 25.0;
            NuVecNeg(&direction, &direction);
            NuVecAdd(&direction, &direction, &object->velocity);
            SeekVec(&candidate->velocity, &candidate->velocity, &direction, seek_rate);
            direction.x = 1.0e9f;
            direction.y = 1.0e9f;
            direction.z = 1.0e9f;
            FUN_004cdef0((Unk4cdef0Obj *)candidate, (u32 *)&direction, range);
        }
    }
    PlaySfx("env_tractorbeam_lp", &player->v80);
}

// from saga legoapi/characters/motion/gameanim.cpp
void Animate_CANNON(GameObject_s *obj) {
    if ((CInfo[obj->b9db].flags & 0x10) != 0) {
        obj->requested_anim = obj->s9d0;
    } else {
        obj->requested_anim = obj->s162c;
    }
}

void Animate_SpecialHalf(GameObject_s *obj) {
    Unk4cfe00Info *info;
    obj->requested_anim = obj->s162c;
    info = *(Unk4cfe00Info **)((char *)obj + 0x1730);
    if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
        obj->requested_anim = *(u16 *)((char *)obj + 0x1f6c);
    }
    FUN_00463020(obj);
}

void Unk_00579a00(char *part);
