// from lb1 batman/unk_0042dc90.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct Unk_GameObject54;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

extern NUMTX numtx_identity;

struct GameObject_s {
    u8 pad00[0x4];
    nuvec_s position; // 0x4
    nuvec_s velocity; // 0x10
    u8 pad1c[0xc];
    nuvec_s collision_position; // 0x28
    nuvec_s start_position;     // 0x34
    u8 pad40[0x14];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x104];
    nuvec_s last_safe_position; // 0x15c
    u8 pad168[0x18];
    f32 respawn_timer; // 0x180
    f32 radius;        // 0x184
    u8 pad188[0x6d];
    i8 ground_flags; // 0x1f5
    u8 pad1f6[0x73e];
    f32 context_timer; // 0x934
    u8 pad938[0x8];
    f32 context_duration; // 0x940
    u8 pad944[0x3f];
    char character_context; // 0x983
    u8 pad984[0x11];

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    };

    u8 pad996[0xc5a];
};

struct nuvec_s;
struct numtx_s;

typedef struct numtx_s NUMTX;

struct Unk0042Obj {
    u8 pad00[0x14];
    nuvec_s position; // 0x14
    u8 pad20[0x24];
    f32 respawn_timer; // 0x44
    u8 pad48[0x7b3];
    i8 context; // 0x7fb
    u8 pad7fc[0x11];
    u8 tag_flags; // 0x80d
    u8 pad80e[0xf5a];
    void *takeover; // 0x1768
    u8 pad176c[0x868];
    nuvec_s velocity; // 0x1fd4
    u8 pad1fe0[0x10];
    nuvec_s collision_position; // 0x1ff0
    nuvec_s start_position;     // 0x1ffc
    u8 pad2008[0x100];
    nuvec_s last_safe_position; // 0x2108
    u8 pad2114[0x1c];
    f32 radius; // 0x2130
    u8 pad2134[0x49];
    u16 angle; // 0x217d
    u8 pad217f[0xb];
    u8 draw_result; // 0x218b
};

struct Unk0042World {
    u8 pad00[0x138];
    void *debris; // 0x138
    u8 pad13c[0x2ac0];
};

extern i32 g_unk00ecf55c;
extern i32 g_unk00ecf560;
extern i32 VehicleArea;
struct GameObject_s;
struct WORLDINFO_s;
extern WORLDINFO_s *g_unk01060418;
#define g_unk01060418 ((Unk0042World *)g_unk01060418)
extern nuvec_s g_unk010598c0;
extern i32 FreePlay;
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);

struct CHARCONTEXTINFO {
    u8 pad00[0x8];
    u64 flags; // 0x8
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk01059c84;
extern GameObject_s *player;
extern i32 lb1_var_00966620;
extern numtx_s numtx_identity;
extern i32 g_unk01059bc0;
i32 lb1_fn_NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void ResetPlayerMoves(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void FUN_0078af90(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);

void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

i32 FUN_008c8540(Unk0042Obj *object) {
    if (FreePlay != 0 && g_unk00ecf55c >= 2 && (VehicleArea == 0 || g_unk01059bc0 == 0) && (g_unk01059c84 != 0 || g_unk00ecf560 != 0) &&
        object->takeover == 0 && (((CHARCONTEXTINFO *)CInfo)[object->context].flags & 0x8000) == 0 && object->context != 0x2b &&
        object->draw_result == 0 && (object->tag_flags & 2) == 0) {
        nuvec_s position = ((Unk0042Obj *)player)->last_safe_position;
        if (position.x == ((Unk0042Obj *)player)->position.x && position.y == ((Unk0042Obj *)player)->position.y &&
            position.z == ((Unk0042Obj *)player)->position.z) {
            position.z = (f32)((f64)position.z + (f64)0.01f);
        }
        if (lb1_fn_NuCameraClipTestSphere(&position, object->radius, &numtx_identity) == 0) {
            ResetPlayerMoves((GameObject_s *)object);
            Player_ClearContext((GameObject_s *)object, 1);
            FUN_0078af90((GameObject_s *)object);
            object->start_position = position;
            object->position = position;
            object->velocity = g_unk010598c0;
            object->angle = ((Unk0042Obj *)player)->angle;
            ResetPlayerMoves((GameObject_s *)object);
            object->respawn_timer = 0.0f;
            InitSurfaceInfo((GameObject_s *)object);
            SetObjOnSurface((GameObject_s *)object, 1);
            GameObjectOrigin((GameObject_s *)object);
            ((FUN_008eb690_fn)FUN_008eb690)((struct APIDEBRISSYS_s *)g_unk01060418->debris, lb1_var_00966620, &object->collision_position);
            return 1;
        }
    }
    return 0;
}
