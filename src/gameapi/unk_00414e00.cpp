// from lb1 batman/unk_004117f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
struct AISYS_s;
struct GameObject_s;
struct TeleportNodeView;
struct Unk5e2220Table;
struct Unk5e22c0;
struct UnkAIResetView;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
struct AISYS_s;

struct PathNode00411d90 {
    u8 pad00[0x4];
    nuvec_s position; // 0x4
    u8 pad10[0x4c];
};

struct Path00411d90 {
    u8 pad00[0x7c];
    PathNode00411d90 *nodes; // 0x7c
};

struct Connection00411d90 {
    u32 traversal_flags[4]; // 0x0
    u8 node_indices[4];     // 0x10
    u8 pad14[0xc];
};

struct Packet00411d90 {
    u8 pad00[0x104];
    nuvec_s movement_destination;   // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x44];
    Path00411d90 *path;             // 0x158
    Connection00411d90 *connection; // 0x15c
    u8 direction;                   // 0x160
    u8 pad161[0x8f];
    u32 flags; // 0x1f0
    u8 pad1f4[0x8];
    u32 capabilities; // 0x1fc
};

struct Owner00412f80 {
    u8 pad00[0x9dc];
};

struct Object00412f80 {
    Owner00412f80 *owner; // 0x0
    u8 pad04[0x25a];
    u16 flags; // 0x25e
};

typedef i32 (*PrepareSpecialMoveFn00414670)(Packet00411d90 *, Object00412f80 *, i32);

struct PrepareSpecialMove00414670 {
    u32 capabilities;                     // 0x0
    PrepareSpecialMoveFn00414670 prepare; // 0x4
};

typedef i32 (*MidSpecialMoveFn00414850)(void *, void *, Object00412f80 *);
extern MidSpecialMoveFn00414850 lb1_var_00935998[];
extern PrepareSpecialMove00414670 lb1_var_009359c0[12];
struct AIPACKET_s;
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct GameObject_s;

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);

i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, i32 checks, i32 ground);

struct TeleportNodeView;
struct UnkAIResetView;
struct Unk5e2220Entry;
struct Unk5e2220Table;
static i32 FUN_00411890(GameObject_s *o);

i32 lb1_fn_0044c150(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

struct Ai445Entry *lb1_fn_005e2220(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                   i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));

i32 lb1_fn_005e22c0(struct Ai445Obj *p_, u8 v);
void UnkAIReset(UnkAIResetView *o);

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern nuvec_s plr_lastpos;
extern nuvec_s v000;

#define TAIL_411890(tpv)                                                                                                                   \
    {                                                                                                                                      \
        UAT(UAT(o, 0x360, char *), 0x5c, nuvec_s) = *(nuvec_s *)(tpv);                                                                     \
        char *t = UAT(o, 0x360, char *);                                                                                                   \
        UAT(o, 0x98, nuvec_s) = UAT(t, 0x5c, nuvec_s);                                                                                     \
        UAT(o, 0x80, nuvec_s) = UAT(t, 0x5c, nuvec_s);                                                                                     \
        plr_lastpos = UAT(o, 0x80, nuvec_s);                                                                                               \
        UAT(o, 0x8c, nuvec_s) = UAT(o, 0x80, nuvec_s);                                                                                     \
        UAT(o, 0x68, nuvec_s) = v000;                                                                                                      \
        if (UAT(o, 0x15d0, i32) != 0) {                                                                                                    \
            if (lb1_fn_005e22c0((struct Ai445Obj *)o, 2) == 0)                                                                             \
                UAT(o, 0x15d0, i32) = 0;                                                                                                   \
        }                                                                                                                                  \
        if (UAT(o, 0x15d0, i32) == 0)                                                                                                      \
            UAT(o, 0x15d0, void *) = (Unk5e2220Entry *)lb1_fn_005e2220(UAT(WORLD, 0x4784, Unk5e2220Table *), (struct Ai445Obj *)o,         \
                                                                       UAT(o, 0x3ec, i32), UAT(o, 0x3f0, u8), 2, 0);                       \
        if (UAT(o, 0x15d0, i32) != 0)                                                                                                      \
            GameObjectSetCanUse(go, UAT(UAT(o, 0x15d0, char *), 4 + (UAT(o, 0x3f0, u8) == 0) * 4, void *), 6, 0, 1.0f);                    \
        loc[0] = UAT(o, 0x80, u32);                                                                                                        \
        loc[1] = UAT(o, 0x84, u32);                                                                                                        \
        loc[2] = UAT(o, 0x88, u32);                                                                                                        \
        hit = Ledge_AttachPoint(o, WORLD, (f32 *)loc, 0, 0, &out, 0, 0, 0);                                                                \
        if (hit != 0)                                                                                                                      \
            Ledge_AttachTo((struct Unk5e1230Obj *)o, hit, (nuvec_s *)loc, out);                                                            \
        AISysGetCharacterPathPos(UAT(WORLD, 0x2bf8, AISYS_s *), (GameObject_s *)o, (AIPACKET_s *)(o + 0x290), 0xff, 1);                    \
        return 1;                                                                                                                          \
    }

static i32 FUN_00411890(GameObject_s *go) {
    char *o = (char *)go;
    char *e = UAT(o, 0x418, char *);
    u32 *tp;
    i32 hit;
    i32 out;
    u32 loc[3];
    if (e != 0) {
        if (UAT(o, 0x15ca, u8) == 9) {
            tp = (u32 *)(e + 4);
            TAIL_411890(tp)
        }
    } else {
        char *s = UAT(o, 4, char *);
        if (UAT(UAT(s, 0x15c, char *), UAT(s, 0x160, u8) * 4, u32) & UAT(s, 0x1fc, u32) & 0x1000000) {
            char *g = UAT(go, 4, char *);
            tp = (u32 *)(UAT(UAT(g, 0x15c, char *), (UAT(g, 0x160, u8) == 0) + 0x10, u8) * 0x5c + 4 +
                         UAT(UAT(g, 0x158, char *), 0x7c, char *));
            TAIL_411890(tp)
        }
    }
    return 0;
}

struct Unk006be0e0Proc;
struct AISCRIPTPROCESS_s;
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
extern f32 drop_back_in_timer;

static i32 Batman_PreparingForSpecialMove(Packet00411d90 *packet, Object00412f80 *object, i32 checks) {
    char *owner = (char *)object->owner;
    u32 capabilities;
    PrepareSpecialMove00414670 *entry;

    if (packet->connection->traversal_flags[packet->direction] != 0 &&
        (packet->connection->traversal_flags[packet->direction] & 0x40000000) == 0) {
        capabilities = packet->connection->traversal_flags[packet->direction] & packet->capabilities;
        if ((packet->connection->traversal_flags[packet->direction] & 0x8000) != 0 &&
            (UAT(UAT(UAT(owner, 0x54, char *), 0x24, char *), 0x13c, u8) & 0x40) == 0 && UAT(owner, 0x13bc, void *) == 0 &&
            UAT(owner, 0x9db, u8) != 0x3c && (capabilities & 0xffff7fff) == 0) {
            AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)UAT(object, 4, Unk006be0e0Proc *), "TakeOverJump");
            return 1;
        }
        if (capabilities != 0 && (packet->connection->traversal_flags[packet->direction] & 0x98000000) == 0) {
            for (entry = lb1_var_009359c0; entry->prepare != 0; ++entry) {
                if ((entry->capabilities & capabilities) != 0) {
                    if (entry->prepare(packet, object, checks) != 0) {
                        return 1;
                    }
                    break;
                }
            }
        } else {
            packet->movement_destination = UAT(object, 0x5c, nuvec_s);
            packet->movement_stopping_distance = 0.0f;
            object->flags |= 0x2000;
            return 1;
        }
    }
    if ((packet->flags & 0x20000000) != 0 && (UAT(owner, 0x9ed, u8) & 2) == 0 && drop_back_in_timer > 0.0f &&
        (packet->connection->traversal_flags[packet->direction] & 0xd8000000) == 0) {
        lb1_fn_0044c150((GameObject_s *)owner,
                        (TeleportNodeView *)&packet->path->nodes[packet->connection->node_indices[packet->direction == 0]], 0, 0);
    }
    return 0;
}

extern f32 FRAMETIME;

static i32 Batman_MidSpecialMove(void *system, void *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    UAT(owner, 0x15d4, f32) -= FRAMETIME;
    if (UAT(owner, 0x418, char *) != 0) {
        if (UAT(owner, 0x15ca, u8) != 4 &&
            lb1_fn_0044c150((GameObject_s *)owner, UAT(owner, 0x418, TeleportNodeView *), 0, FUN_00411890) != 0) {
            UnkAIReset((UnkAIResetView *)owner);
        } else {
            MidSpecialMoveFn00414850 function = lb1_var_00935998[UAT(owner, 0x15ca, i8)];
            if (function != 0) {
                return function(system, packet, object);
            }
        }
    }
    return 0;
}

i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);

struct LineVertex004148f0 {
    nuvec_s position; // 0x0
    u8 pad0c[0xc];
    u32 colour; // 0x18
    u8 pad1c[0x4];
    f32 v; // 0x20
};

static void Batman_PathCnxCallback(nuvec_s *start, f32 size, nuvec_s *end, u32 flags, u32 colour) {
    nuvec_s direction;
    f32 length;
    LineVertex004148f0 vertices[2];

    if (flags == 0) {
        return;
    }
    length = NuVecXZDist(end, start, &direction);
    if (length > 0.0f) {
        direction.x /= length;
        direction.z /= length;
    }
    vertices[0].position = *start;
    vertices[0].colour = colour;
    vertices[1].position = *end;
    vertices[1].colour = colour;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    NuVecScale(&vertices[0].position, &direction, size * 0.5);
    vertices[0].position.y = 0.0f;
    NuVecAdd(&vertices[0].position, &vertices[0].position, start);
    vertices[1].position = *start;
    vertices[1].position.x += size * direction.z * 0.5;
    vertices[1].position.z -= size * direction.x * 0.5;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    vertices[1].position = *start;
    vertices[1].position.x -= size * direction.z * 0.5;
    vertices[1].position.z += size * direction.x * 0.5;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    if (flags & 2) {
        nuvec_s centre = vertices[0].position;
        NuVecScale(&vertices[0].position, &direction, size);
        vertices[0].position.y = 0.0f;
        NuVecAdd(&vertices[0].position, &vertices[0].position, start);
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.5;
        vertices[1].position.z -= size * direction.x * 0.5;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.5;
        vertices[1].position.z += size * direction.x * 0.5;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 4) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 8) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 0x10) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * 0.25;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    } else if (flags & 0x40) {
        nuvec_s centre = vertices[0].position;
        vertices[1].position = centre;
        vertices[1].position.x += size * direction.z * 0.25;
        vertices[1].position.z -= size * direction.x * (f64)0.15f;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
        vertices[1].position = centre;
        vertices[1].position.x -= size * direction.z * 0.25;
        vertices[1].position.z += size * direction.x * (f64)0.15f;
        NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    }
}

void lb1_fn_004151c0(void *ent);
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;
extern int g_unk00961664;
extern unsigned char g_unk00ec79dc;
extern u32 LEGO_AIPATHCNX_FORBADDIES;
extern u32 LEGO_AIPATHCNX_FORGOODIES;
extern u32 LEGO_AIPATHCNX_JUMP;
extern u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 LEGO_AIPATHCNX_REQUIRESPERMISSION;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
extern u32 g_unk01059b30;
extern u32 g_unk01059b2c;
extern u32 LEGO_AIPATHCNX_UNK1000000;
extern u32 LEGO_AIPATHCNX_UNK8;
extern u32 LEGO_AIPATHCNX_UNK2000000;
extern i32 lb1_var_ac74ec;
void AISysClearAllPathCnxTypes(void);
void AISysRegisterDefaultPathCnxTypes(void);

void FUN_007e8f90(char *name, char *short_name, u32 connection_flag, void *context, u32 flags);

void lb1_fn_00ad6954(i32 v);
void lb1_fn_00ad6958(i32 v);

void Batman_GameAISysInit(void) {
    AISysClearAllPathCnxTypes();
    AISysRegisterDefaultPathCnxTypes();
    FUN_007e8f90("Link With Jump", "Jump", 0x1, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link With Combat Roll", "CombatRoll", 0x2, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link With Super Jump", "SuperJump", 0x20, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link Bat Glide", "BatGlide", 0x4, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link Grapple", "Grapple", 0x8, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link Use Hatch", "UseHatch", 0x10, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link HoverTube", "HoverTube", 0x40, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link BigJump", "BigJump", 0x1000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("NoDestinationCheck", "NoDestCheck", 0x200, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("JumpNow", "JumpNow", 0x400, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("DontJumpNow", "DontJumpNow", 0x800, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("For Goodies", "ForGoodies", 0x80, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("For Baddies", "ForBaddies", 0x100, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Requires Permission", "ReqPermission", 0x2000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link Blockage", "Blockage", 0x4000, (void *)Batman_PathCnxCallback, 1);
    FUN_007e8f90("TakeOver Jump Link", "TakeOver", 0x8000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Vehicle Only", "Vehicle", 0x10000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Party Only", "Party", 0x20000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Tightrope (Robin)", "TightropeRobin", 0x40000, (void *)Batman_PathCnxCallback, 1);
    FUN_007e8f90("Tightrope (Batman)", "TightropeBatman", 0x80000, (void *)Batman_PathCnxCallback, 1);
    FUN_007e8f90("Link with Climb", "Climb", 0x100000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("Link with Magnet", "MagnetClimb", 0x200000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("WallShuffle", "WallShuffle", 0x400000, (void *)Batman_PathCnxCallback, 1);
    FUN_007e8f90("HazardProtection", "HazardProtection", 0x800000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("LedgeMove", "LedgeMove", 0x1000000, (void *)Batman_PathCnxCallback, 0);
    FUN_007e8f90("DontToggle", "DontToggle", 0x2000000, (void *)Batman_PathCnxCallback, 0);
    (*(u32 *)&g_unk00961664) = 0x4000;
    (*(u32 *)&g_unk00ec79dc) = 0x400000;
    LEGO_AIPATHCNX_VARIANT_FLAG0 = 0x100000;
    LEGO_AIPATHCNX_VARIANT_FLAG1 = 0x200000;
    LEGO_AIPATHCNX_JUMP = 1;
    LEGO_AIPATHCNX_FORGOODIES = 0x80;
    LEGO_AIPATHCNX_FORBADDIES = 0x100;
    LEGO_AIPATHCNX_BIGJUMP = 0x1000;
    LEGO_AIPATHCNX_REQUIRESPERMISSION = 0x2000;
    LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x200;
    g_unk01059b30 = 0x400;
    g_unk01059b2c = 0x800;
    LEGO_AIPATHCNX_UNK1000000 = 0x1000000;
    LEGO_AIPATHCNX_UNK8 = 8;
    LEGO_AIPATHCNX_UNK2000000 = 0x2000000;
    lb1_fn_00ad6954((i32)Batman_PreparingForSpecialMove);
    lb1_fn_00ad6958((i32)Batman_MidSpecialMove);
    lb1_var_ac74ec = (u32)lb1_fn_004151c0;
}
