// from lb1 batman/unk_004117f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct AIPACKET_s;
struct AISYS_s;
struct BugPitCyl;
struct GameObject_s;
struct TeleportNodeView;
struct Unk5e2220Table;
struct Unk5e22c0;
struct UnkAIResetView;
struct AIPACKET_s;
struct AISYS_s;
struct BugPitCyl;
struct GameObject_s;
struct TeleportNodeView;
struct Unk5e2220Table;
struct UnkAIResetView;
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

static f32 FUN_007e8f20(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
i32 FUN_007ea350(void *self, void *p2, void *p3);

struct PathNode00411d90 {
    u8 pad00[0x4];
    nuvec_s position; // 0x4
    u8 pad10[0x4c];
};

struct Path00411d90 {
    u8 pad00[0x38];
    u8 inside_node_bits[0x7c - 0x38]; // 0x38
    PathNode00411d90 *nodes;          // 0x7c
};

struct Connection00411d90 {
    u32 traversal_flags[4]; // 0x0
    u8 node_indices[4];     // 0x10
    u8 pad14[0xc];
};

struct Packet00411d90 {
    u8 pad00[0x100];
    nuvec_s movement_destination; // 0x100
    u8 pad10c[0x4];
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x25];
    u8 path_connection_state; // 0x139
    u8 pad13a[0x1e];
    Path00411d90 *path;             // 0x158
    Connection00411d90 *connection; // 0x15c
    u8 direction;                   // 0x160
    u8 pad161[0xa3];
    u32 flags; // 0x204
    u8 pad208[0xc];
};

struct Owner00412f80 {
    u8 pad00[0x9dc];
};

struct Object00412f80 {
    Owner00412f80 *owner; // 0x0
    u8 pad04[0x25a];
    u16 flags; // 0x25e
};

typedef i32 (*MidSpecialMoveFn00414850)(void *, void *, Object00412f80 *);
extern f32 g_unk00ec7a48;
extern f32 g_unk00ec7a4c;
extern f32 g_unk00ec7a50;
extern i32 g_unk00ec7a54;
extern f32 g_unk00ec7a58;
extern MidSpecialMoveFn00414850 lb1_var_00935998[];
static f32 FUN_007e8f20(f32 a, f32 b);
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);

i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, i32 checks, i32 ground);

struct Unk5e2220Entry;
static i32 FUN_007edab0(GameObject_s *o);

i32 FUN_007e9200(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));

struct Ai445Entry *FUN_0092c9a0(struct Unk5e2220Table *, struct Ai445Obj *, int, unsigned char, short,
                                int(__cdecl *)(struct Unk5e2220Entry *, struct Unk5e22c0 *, int, unsigned char, unsigned char));
typedef struct Ai445Entry *(*FUN_0092c9a0_fn)(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                              i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));

int FUN_0092ca50(struct Ai445Obj *, short);
typedef i32 (*FUN_0092ca50_fn)(struct Ai445Obj *p_, u8 v);

i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
void UnkAIReset(UnkAIResetView *o);

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i32 g_unk0096048c;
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
            if (((FUN_0092ca50_fn)FUN_0092ca50)((struct Ai445Obj *)o, 2) == 0)                                                             \
                UAT(o, 0x15d0, i32) = 0;                                                                                                   \
        }                                                                                                                                  \
        if (UAT(o, 0x15d0, i32) == 0)                                                                                                      \
            UAT(o, 0x15d0, void *) = (Unk5e2220Entry *)((FUN_0092c9a0_fn)FUN_0092c9a0)(                                                    \
                UAT(WORLD, 0x4784, Unk5e2220Table *), (struct Ai445Obj *)o, UAT(o, 0x3ec, i32), UAT(o, 0x3f0, u8), 2, 0);                  \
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

static i32 FUN_007edab0(GameObject_s *go) {
    char *o = (char *)go;
    char *e = UAT(o, 0x244, char *);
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
            tp = (u32 *)(UAT(UAT(g, 0x15c, char *), (UAT(g, 0x160, u8) == 0) + 0x10, u8) * 0x14 + 4 +
                         UAT(UAT(g, 0x158, char *), 0x7c, char *));
            TAIL_411890(tp)
        }
    }
    return 0;
}

#define STOP00413470(packet, p2)                                                                                                           \
    {                                                                                                                                      \
        (packet)->movement_stopping_distance = 0.0f;                                                                                       \
        UAT(p2, 0x25e, u16) |= 0x2000;                                                                                                     \
        return 1;                                                                                                                          \
    }

i32 FUN_007edfa0(Packet00411d90 *packet, void *p2, void *p3) {
    char *go = UAT(p2, 0, char *);
    nuvec_s pos;
    if (UAT(go, 0x1ef8, f32) <= g_unk00ec7a58) {
        Connection00411d90 *connection = packet->connection;
        u8 dir = packet->direction;
        PathNode00411d90 *source = &packet->path->nodes[connection->node_indices[dir]];
        PathNode00411d90 *destination = &packet->path->nodes[connection->node_indices[dir == 0]];
        if (connection->traversal_flags[dir] & 0x800) {
            packet->movement_destination = source->position;
            packet->flags |= 0x800000;
            STOP00413470(packet, p2);
        }
        if (FUN_007e9200((GameObject_s *)go, (TeleportNodeView *)destination, 0, FUN_007edab0)) {
            return 1;
        }
        if (UAT(go, 0x1ef4, i32) != 0) {
            if (((FUN_0092ca50_fn)FUN_0092ca50)((struct Ai445Obj *)go, 2) == 0) {
                UAT(go, 0x1ef4, i32) = 0;
            }
        }
        if (UAT(go, 0x1ef4, i32) == 0) {
            UAT(go, 0x1ef4, void *) = (Unk5e2220Entry *)((FUN_0092c9a0_fn)FUN_0092c9a0)(
                UAT(WORLD, 0x1fcc, Unk5e2220Table *), (struct Ai445Obj *)go, UAT(go, 0x20c, i32), UAT(go, 0x210, u8), 2, 0);
        }
        if (UAT(go, 0x1ef4, i32) != 0) {
            void *other = UAT(UAT(go, 0x1ef4, char *), 4 + (packet->direction == 0) * 4, void *);
            if (UAT(go, 0x9db, i8) == g_unk0096048c && (other == UAT(go, 0x9bc, void *) || other == 0)) {
                pos.x = UAT(go, 0x14, f32);
                pos.y = UAT(go, 0x7c8, f32);
                pos.z = UAT(go, 0x64, f32);
                if (BugPitPosInCylinder((nuvec_s *)&pos, (BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            pos = destination->position;
            pos.y = pos.y - (UAT(go, 0x194, f32) - UAT(go, 0x18, f32));
            StartBigJump((GameObject_s *)go, &pos, 0, g_unk00ec7a48, 1.0f, 0, 0);
            if (UAT(go, 0x9db, i8) == 0x1f) {
                if (other != 0) {
                    UAT(go, 0x64, i16) = UAT(go, 0x1fd4, i16) = UAT(go, 0x90, i16) = UAT(other, 0x44, i16) + (i16)0x8000;
                }
                SetSpecialMove((UnkAIResetView *)go, (u32)destination, 0, 9);
                f32 d = g_unk00ec7a54 != 0 ? NuVecDist(&source->position, &pos, 0) : NuVecDist((nuvec_s *)(go + 0x80), &pos, 0);
                if (g_unk00ec7a4c > 0.0f) {
                    d = FUN_007e8f20(d, g_unk00ec7a4c * UAT(UAT(UAT(go, 0x54, char *), 0x24, char *), 0xb0, f32));
                    UAT(go, 0x810, f32) = d;
                    if (UAT(go, 0x810, f32) < g_unk00ec7a50) {
                        UAT(go, 0x810, f32) = g_unk00ec7a50;
                    }
                }
            }
        } else {
            return FUN_007ea350(packet, p2, p3);
        }
    }
    packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x14);
    STOP00413470(packet, p2);
}

extern f32 FRAMETIME;

i32 Batman_MidSpecialMove(void *system, void *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    UAT(owner, 0x1ef8, f32) -= FRAMETIME;
    if (UAT(owner, 0x244, char *) != 0) {
        if (UAT(owner, 0x15ca, u8) != 4 &&
            FUN_007e9200((GameObject_s *)owner, UAT(owner, 0x244, TeleportNodeView *), 0, FUN_007edab0) != 0) {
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
