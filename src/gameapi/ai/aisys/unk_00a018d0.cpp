// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct AIBugPitCell48;
struct AIGROUP_s;
struct AIROW_s;
struct BugPitV3;
struct Unk_AIPacketObj;

struct __declspec(align(16)) AIVec {
    float x;
    float y;
    float z;
    float w;

    AIVec() {
    }

    AIVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {
    }
};

struct AIBugPitGridBase {
    u8 pad00[0x1c];
    int width; // 0x1c
    u8 pad20[0x4];
};

struct AIBugPitGrid48 : AIBugPitGridBase {
    AIBugPitCell48 *cells;
    unsigned char clamp;

    void WorldToCell(const AIVec *pos, int *ix, int *iz);
    int IndexOf(int ix, int iz);
    AIVec CellCenter(int ix, int iz);
    AIVec CellCenterOf(const AIBugPitCell48 *cell);
};

struct nuvec_s;
struct numtx_s;
extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);
void NuVecMtxTransform(struct nuvec_s *out, struct nuvec_s *v, struct numtx_s *m);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

float NuAtan2(float, float);
typedef i32 (*NuAtan2_fn)(f32 dx, f32 dy);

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

typedef struct numtx_s NUMTX;

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nuhspecial_s NUHSPECIAL;
struct AISYS_s;
struct AILOCATOR_s;

struct AILOCATOR_s {
    u8 pad00[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[0x28];
};

struct AISYS_s {
    u8 pad00[0x230];
    i32 locator_count;     // 0x230
    AILOCATOR_s *locators; // 0x234
    u8 pad238[0x10];
};

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" i32 (*g_ad6910)(struct AISYS_s *, nuhspecial_s *);

typedef struct AIPATHCNX {
    u8 pad00[0x10];
    u8 node_indices[2]; // 0x10
    i16 rotation;       // 0x12
    u8 pad14[0x4];
    f32 distance; // 0x18
    u8 pad1c[0xc];
} AIPATHCNX;

struct AIPATHNODE {
    u8 pad00[0x4];
    NUVEC position; // 0x4
    f32 radius;     // 0x10
    u8 pad14[0x15];
    u8 flags;         // 0x29
    u8 has_special;   // 0x2a
    u8 runtime_flags; // 0x2b
    u8 pad2c[0x14];
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u8 pad58[0x4];
};

typedef struct AIPATH {
    u8 pad00[0x11];
    u8 flags; // 0x11
    u8 pad12[0x3];
    u8 index; // 0x15
    u8 pad16[0x2];
    u8 updated_node_bits[0x20]; // 0x18
    u8 pad38[0x20];
    u8 inside_node_bits[0x20]; // 0x58
    u8 pad78[0x4];
    AIPATHNODE *nodes; // 0x7c
    u8 pad80[0x28];
} AIPATH;

struct AIPathInfoW {
    struct AIPATH *path; // 0x0
    u8 pad04[0x4];
    u8 direction; // 0x8
    u8 pad09[0x5];

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        struct {
            u8 flags; // 0x0e
            u8 pad0f;
        };
    };

    u8 pad10[0x14];
    struct AIPATHCNX *connection; // 0x24
    u8 pad28[0x8];
    f32 distance; // 0x30
    f32 width;    // 0x34
    u8 pad38[0x4];
};

struct AILOCATOR;

struct AIPACKET {
    u8 pad00[0xa8];
    AILOCATOR *locator; // 0xa8
    u8 padac[0x78];
    i16 inside_path_node; // 0x124
    u8 pad126[0x1e];
    struct AIGROUP *group; // 0x144
    u8 pad148[0x10];
    AIPathInfoW path_info;    // 0x158
    NUVEC last_path_position; // 0x174
    u8 pad180[0x70];

    union {
        u32 flags; // 0x1f0

        struct {
            u32 : 15;
            u32 antinode_clockwise : 1; // 0x8000
        };
    };

    u8 pad1f4[0x1c];
    f32 time_off_path; // 0x210
    u8 pad214[0x88];
};

struct APIOBJECT {
    u8 pad00[0x4];
    NUVEC position; // 0x4
    u8 pad10[0x32];
    i16 supporting_platform_id; // 0x42
    u8 pad44[0x8];

    union {
        u32 flags_low; // 0x1fc

        struct {
            u32 : 7;
            u32 player_controlled : 1; // 0x80
        };
    };

    u8 pad50[0x10];
};

typedef struct AIGROUP {
    u8 pad00[0x4c];
    i32 member_is_alive; // 0x4c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 flags_bit_3 : 1;
            u32 is_row_turning : 1;
        };
    };

    u8 pad54[0xe0];
    f32 radius; // 0x134
    u8 pad138[0xc];
} AIGROUP;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);

typedef struct AIANTINODE {
    // size 0x58
    NUVEC position;
    f32 radius;                  // 0xc
    f32 min_y;                   // 0x10
    f32 min_y_offset;            // 0x14
    f32 max_y;                   // 0x18
    f32 max_y_offset;            // 0x1c
    nuhspecial_s special_handle; // 0x20
    NUVEC special_position;      // 0x2c
    i32 rotation;                // 0x38
    i32 rotation_offset;         // 0x3c
    u8 pad40[0xa];
    u8 type;        // 0x4a
    u8 has_special; // 0x4b
    u8 pad4c[0xc];
} AIANTINODE;

extern AIANTINODE dynamic_antinodes[64];
#define AIGROUP_IN_USE 0x1
#define AIGROUP_ALL_DEAD 0x2
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
i32 NuAngAdd(i32 a, i32 b);

struct AILOCATORV {
    u8 pad00[0x10];
    NUVEC position;        // 0x10
    i32 rotation;          // 0x1c
    AIPathInfoW path_info; // 0x20
    i32 rotation_offset;   // 0x3c
    u8 pad40[0x4];
};

struct AISYSV {
    u8 pad00[0x230];
    i32 locator_count;    // 0x230
    AILOCATORV *locators; // 0x234
    u8 pad238[0x98];
    AIGROUP groups[16];    // 0x2d0
    i32 antinode_count;    // 0x1710
    AIANTINODE *antinodes; // 0x1714
    u8 pad1718[0x8];
    APIOBJECT *player_1; // 0x1720
    APIOBJECT *player_2; // 0x1724
};

void FUN_00a018d0(AISYSV *system, APIOBJECT *player_1, APIOBJECT *player_2) {
    AIGROUP *group;
    AIANTINODE *antinode;
    AILOCATORV *locator;
    AIPATHNODE *start;
    AIPATHNODE *end;
    i32 index;
    numtx_s *draw_matrix;
    NUVEC rotated;
    NUVEC forward = {0.0f, 0.0f, 1.0f};
    NUVEC delta;
    NUVEC direction;
    NUVEC offset;
    f32 radius;
    f32 direction_x;
    i32 path_angle;
    if (system == NULL) {
        return;
    }
    system->player_1 = player_1;
    system->player_2 = player_2;
    for (index = 0; index < system->antinode_count + 64; ++index) {
        i32 antinode_count = system->antinode_count;
        antinode = index < antinode_count ? &system->antinodes[index] : &dynamic_antinodes[index - antinode_count];
        if (antinode->has_special == 0) {
            continue;
        }
        if (g_ad6910 != NULL && NuSpecialGetVisibilityFn(&antinode->special_handle) == 0) {
            g_ad6910((AISYS_s *)system, &antinode->special_handle);
        }
        if (NuSpecialGetVisibilityFn(&antinode->special_handle) == 0) {
            continue;
        }
        draw_matrix = NuSpecialGetDrawMtx(&antinode->special_handle);
        NuVecMtxTransform(&antinode->position, &antinode->special_position, draw_matrix);
        antinode->min_y = antinode->min_y_offset + antinode->position.y;
        antinode->max_y = antinode->max_y_offset + antinode->position.y;
        if (antinode->type != 0) {
            NuVecMtxRotate(&rotated, &forward, draw_matrix);
            antinode->rotation = ((NuAtan2_fn)NuAtan2)(rotated.x, rotated.z);
            antinode->rotation = NuAngAdd(antinode->rotation, antinode->rotation_offset);
        }
    }
    locator = system->locators;
    for (index = 0; index < system->locator_count; ++index, ++locator) {
        if (locator->path_info.path != NULL &&
            ((locator->path_info.path->nodes[locator->path_info.connection->node_indices[0]].runtime_flags & 0x02) != 0 ||
             (locator->path_info.path->nodes[locator->path_info.connection->node_indices[1]].runtime_flags & 0x02) != 0)) {
            start = &locator->path_info.path->nodes[locator->path_info.connection->node_indices[0]];
            end = &locator->path_info.path->nodes[locator->path_info.connection->node_indices[1]];
            NuVecSub(&delta, &end->position, &start->position);
            NuVecNorm(&direction, &delta);
            if (locator->path_info.distance > 1.0f) {
                radius = end->radius;
            } else if (locator->path_info.distance < 0.0f) {
                radius = start->radius;
            } else {
                radius = (1.0f - locator->path_info.distance) * start->radius + end->radius * locator->path_info.distance;
            }
            direction_x = direction.x;
            direction.x = direction.z * radius;
            direction.z = -direction_x * radius;
            locator->position = start->position;
            NuVecScale(&offset, &delta, locator->path_info.distance);
            NuVecAdd(&locator->position, &locator->position, &offset);
            NuVecScale(&offset, &direction, locator->path_info.width);
            NuVecAdd(&locator->position, &locator->position, &offset);
            path_angle = (i32)(((NuAtan2_fn)NuAtan2)(delta.x, delta.z) * (f64)10430.378f);
            locator->rotation = NuAngAdd(path_angle, locator->rotation_offset);
        }
    }
    for (index = 0; index < 16; ++index) {
        group = &system->groups[index];
        if ((group->flags & AIGROUP_IN_USE) != 0) {
            if (group->member_is_alive != 0) {
                group->flags &= ~AIGROUP_ALL_DEAD;
            } else {
                group->flags |= AIGROUP_ALL_DEAD;
            }
        }
    }
}

void AIPathNodeUpdatePos(struct AISYS_s *, struct AIPATH_s *, struct AIPATHNODE_s *);
typedef void (*AIPathNodeUpdatePos_fn)(void *context, AIPATH *path, AIPATHNODE *node);

struct AILOCATOR {
    u8 pad00[0x10];
    nuvec_s position;      // 0x10
    i32 rotation;          // 0x1c
    AIPathInfoW path_info; // 0x20
    i32 rotation_offset;   // 0x3c
    u8 pad40[0x4];
};

struct AISYS {
    u8 pad00[0x230];
    i32 locator_count;   // 0x230
    AILOCATOR *locators; // 0x234
    u8 pad238[0x1450];
    i32 antinode_count;    // 0x1688
    AIANTINODE *antinodes; // 0x168c
    u8 pad1690[0x14];
};

extern i32 AIPathDefaultChecks;

void AISysGetCharacterPathPos(struct AISYS_s *, struct GameObject_s *, struct AIPACKET_s *, int, int);
typedef void (*AISysGetCharacterPathPos_fn)(AISYS *system, APIOBJECT *object, AIPACKET *packet, i32 checks, i32 ground);

struct __declspec(align(16)) BugPitFrP {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrP &operator=(const BugPitFrP &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrP operator*(const BugPitFrP &a, f32 s) {
    BugPitFrP r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

struct BugPitCallee : AIBugPitGrid48 {
    void FUN_009d52b0(int a, float b, float c);
};

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, Unk_AIPacketObj *leader);
void NuVecAdd(BugPitV3 *out, BugPitV3 *a, BugPitV3 *b);

void FUN_00a01cc0(AISYS *system, APIOBJECT *object, AIPACKET *packet, i32 ground, f32 elapsed) {
    i32 should_find_path = (packet->flags & 0x2000000) == 0 &&
                           (((object->flags_low & 4) == 0 || (packet->path_info.flags & 1) == 0) || object->supporting_platform_id != -1);

    if (should_find_path) {
        if (packet->path_info.path != 0) {
            if (object->flags_low & 0x100000) {
                ((AISysGetCharacterPathPos_fn)AISysGetCharacterPathPos)(system, object, packet, 0, ground);
            } else {
                ((AISysGetCharacterPathPos_fn)AISysGetCharacterPathPos)(system, object, packet, AIPathDefaultChecks, ground);
            }
        } else {
            packet->last_path_position = object->position;
        }
        packet->flags &= ~0x2000000;
        if ((packet->path_info.flags & 1) == 0) {
            packet->time_off_path += elapsed;
        } else {
            packet->time_off_path = 0.0f;
        }
    } else {
        if (packet->path_info.path != 0 && packet->path_info.connection != 0) {
            AIPATH *path = packet->path_info.path;
            AIPATHNODE *first = &path->nodes[packet->path_info.connection->node_indices[0]];
            AIPATHNODE *second = &path->nodes[packet->path_info.connection->node_indices[1]];
            if (first->has_special != 0 && (path->updated_node_bits[packet->path_info.connection->node_indices[0] / 8] &
                                            (1 << (packet->path_info.connection->node_indices[0] % 8))) == 0) {
                ((AIPathNodeUpdatePos_fn)AIPathNodeUpdatePos)(system, path, first);
            }
            if (second->has_special != 0 && (packet->path_info.path->updated_node_bits[packet->path_info.connection->node_indices[1] / 8] &
                                             (1 << (packet->path_info.connection->node_indices[1] % 8))) == 0) {
                ((AIPathNodeUpdatePos_fn)AIPathNodeUpdatePos)(system, packet->path_info.path, second);
            }
        }
        if (packet->inside_path_node != -1 && packet->path_info.path != 0) {
            packet->path_info.path->inside_node_bits[packet->inside_path_node / 8] |= 1 << (packet->inside_path_node % 8);
        }
        packet->flags &= ~0x2000000;
        packet->time_off_path = 0.0f;
    }
}

struct BugPitNode {
    BugPitNode *next; // 0x0
    u8 pad04[0x1df4];
    BugPitCallee *obj; // 0x1df8
};

struct BugPitList {
    BugPitNode *head; // 0x0
    void FUN_00a04d90(int a, float b, float c);
};

// from lb1 gameapi/ai/aisys/AIBugPit.cpp
typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

extern NUMTX numtx_identity;
struct numtx_s;
struct nuvec_sLb1;
typedef struct nuvec_sLb1 NUVECLb1;

struct GameObject_s {
    u8 pad00[0x1dc];
    f32 radius; // 0x1dc
    u8 pad1e0[0x79];
    u8 b259; // 0x259
    u8 pad25a[0x13ee];
};

struct AISYS_sLb1;
struct AILOCATORSET_s;

struct AILOCATORSET_s {
    u8 pad00[0x1c];
};

struct AISYS_sLb1 {
    u8 pad00[0x16a4];
};

void NuVecMtxTransform(struct nuvec_sLb1 *out, struct nuvec_sLb1 *v, struct numtx_s *m);

float NuVecDistSqr(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef f32 (*NuVecDistSqr_fn)(nuvec_sLb1 *a, nuvec_sLb1 *b, nuvec_sLb1 *d);
u32 NuRandInt(void);

struct Unk6af250Obj {
    u8 pad00[0x238];
};

struct Unk6af250Arg {
    u8 pad00[0x10];
    signed char count; // 0x10
    u8 pad11[0x3];
    unsigned char *a14; // 0x14
    unsigned char *a18; // 0x18
};

void AILocatorSet_CheckLocatorsStillAssigned(Unk6af250Obj *obj, Unk6af250Arg *arg);

struct Unk6af2e0Inner {
    u8 pad00[0xa8];
    void *a8; // 0xa8
};

struct Unk6af2e0Ent {
    u8 pad00[0xc];
    Unk6af2e0Inner *inner; // 0xc
    u8 pad10[0x251];
    unsigned char b259; // 0x261
};

struct Unk6af2e0Obj {
    u8 pad00[0x234];
    char *arr; // 0x234
};

extern "C++" int lb1_fn_NuCameraClipTestSphere(nuvec_sLb1 *v, f32 r, numtx_s *m);
extern numtx_s numtx_identity;
extern "C++" unsigned int NuRandInt(void);

// from saga-pc gameapi/aisysall.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct AIREFSCRIPT;
struct AISCRIPT;
struct AISTATE;
struct nuhspecial_s;
struct numtx_sTcs;
f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

typedef struct NUVEC4 {
    u8 pad00[0x10];
} NUVEC4;

typedef struct numtx_sTcs { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXTcs;

typedef struct nulistlnk_s {
    u8 pad00[0x8];
} NULISTLNK;

typedef struct AIPATHINFO {
    u8 pad00[0x18];
} AIPATHINFO;

typedef struct AILOCATORTcs {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0x20];
} AILOCATORTcs;

typedef struct AISCRIPTPROCESS AISCRIPTPROCESS;

typedef struct AISCRIPTPROCESSSTACK {
    u8 pad00[0x14];
} AISCRIPTPROCESSSTACK;

struct AISCRIPTPROCESS {
    u8 pad00[0xa4];
    struct AILOCATORTcs *locator;     // 0xa4
    struct AILOCATORSET *locator_set; // 0xa8
    u8 padac[0x1c];
};

struct AIPACKETTcs;
struct AISYSTcs;
struct APIOBJECTTcs;
struct AISCRIPTPROCESS;
typedef struct AISYSTcs AISYSTcs;

typedef struct AILOCATORSET {
    u8 pad00[0x10];
    i8 locator_count; // 0x10
    u8 pad11[0x3];
    u8 *locator_entries; // 0x14
    u8 *assigned;        // 0x18
} AILOCATORSET;

struct AISYSTcs {
    u8 pad00[0x24];
    i32 locator_count;      // 0x24
    AILOCATORTcs *locators; // 0x28
    u8 pad2c[0x136c];
};

void AILocatorSet_CheckLocatorsStillAssigned(struct Unk6af250Obj *, struct Unk6af250Arg *);
typedef void (*AILocatorSet_CheckLocatorsStillAssigned_fn)(AISYSTcs *, AILOCATORSET *);
extern "C" void AILocatorSet_AssignNearestLocator(AISYSTcs *, AILOCATORSET *, struct APIOBJECTTcs *, f32, NUVEC *, NUVEC *, f32, i32);
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYSTcs *systemTcs, struct nuhspecial_s *special);
struct NUVEC4;
struct nuvec_s;
extern "C" i32 saga_fn_NuCameraClipTestSphere(NUVEC *, f32, NUMTXTcs *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
typedef struct AIPACKETTcs AIPACKETTcs;

struct AIPACKETTcs {
    // size 0x20c

    union { // size 0xd0
        AISCRIPTPROCESS script_processor;

        struct {                                     // size 0xd0
            struct AISCRIPT *base_script;            // 0x000
            struct AISCRIPT *script;                 // 0x004
            struct AISTATE *state;                   // 0x008
            struct nulistlnk_s *action_node;         // 0x00c
            struct AISTATE *next_state;              // 0x010
            f32 params[4];                           // 0x014
            f32 script_timer;                        // 0x024
            AISCRIPTPROCESSSTACK param_stack[2];     // 0x028
            u8 unknown_50[0x4];                      // 0x050
            struct AIREFSCRIPT *active_refs[4];      // 0x054
            i32 active_ref_count;                    // 0x064
            u8 action_data_1;                        // 0x068
            u8 action_data_2;                        // 0x069
            u16 action_data_6;                       // 0x06a
            void *action_data_3;                     // 0x06c
            f32 action_data_4;                       // 0x070
            f32 action_data_5;                       // 0x074
            NUVEC script_action_position;            // 0x078
            AIPATHINFO script_destination_path_info; // 0x084
            f32 action_timer;                        // 0x09c
            void *area;                              // 0x0a0 (the creature's area)
            struct AILOCATORTcs *locator;            // 0x0a4
            struct AILOCATORSET *locator_set;        // 0x0a8
            u8 unknown_ac[0x4];                      // 0x0ac
            u8 creature_set;                         // 0x0b0
            u8 unknown_0b1[0x17];                    // 0x0b1

            union { // size 0x4
                u8 unknown_0c8[4];
                void *takeover_script_link;
            }; // 0x0c8

            AISCRIPTPROCESS *alternate_processor; // 0x0cc
        };
    }; // 0x000

    u8 padd0[0x13c];
};

typedef struct APIOBJECTTcs {
    u8 pad00[0xc];
    AIPACKETTcs *ai; // 0xc
    u8 pad10[0x54];
    NUVEC position; // 0x64
    u8 pad70[0x225];
    u8 object_id; // 0x295
    u8 pad296[0x2a];
} APIOBJECTTcs;

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" NUMTXTcs NuMtxSetIdentityTemplate;

void AILocatorSet_AssignNearestLocator(AISYSTcs *systemTcs, AILOCATORSET *locator_set, APIOBJECTTcs *object, f32 max_range, NUVEC *position,
                                       NUVEC *second_position, f32 off_screen_radius, i32 ignore_assigned) {
    f32 nearest_distance = FLT_MAX;
    NUVEC difference;
    i32 nearest_index = -1;
    i32 index;
    if (locator_set != NULL && object != NULL && object->ai != NULL && position != NULL) {
        if (max_range > 0.0f) {
            nearest_distance = max_range * max_range;
        }
        if (ignore_assigned != 0) {
            ((AILocatorSet_CheckLocatorsStillAssigned_fn)AILocatorSet_CheckLocatorsStillAssigned)(systemTcs, locator_set);
        }
        for (index = 0; index < locator_set->locator_count; ++index) {
            AILOCATORTcs *locator;
            f32 first_distance;
            if (ignore_assigned != 0 && locator_set->assigned[index] != 0xff) {
                continue;
            }
            locator = &systemTcs->locators[locator_set->locator_entries[index]];
            if (off_screen_radius != 0.0f &&
                saga_fn_NuCameraClipTestSphere(&locator->position, off_screen_radius, &NuMtxSetIdentityTemplate) == 0) {
                continue;
            }
            first_distance = NuVecDistSqr(position, &locator->position, &difference);
            if (first_distance < nearest_distance) {
                nearest_distance = first_distance;
                nearest_index = index;
            }
            if (second_position != NULL) {
                f32 second_distance = NuVecDistSqr(second_position, &locator->position, &difference);
                if (second_distance < nearest_distance) {
                    nearest_distance = second_distance;
                    nearest_index = index;
                }
            }
        }
        if (nearest_index != -1) {
            object->ai->locator = &systemTcs->locators[locator_set->locator_entries[nearest_index]];
            locator_set->assigned[nearest_index] = object->object_id;
        }
    }
}

void AILocatorSet_AssignRandomLocator(AISYS_sLb1 *obj_, AILOCATORSET_s *arg_, GameObject_s *ent_, f32 r, nuvec_sLb1 *pos, f32 radius,
                                      int flag) {
    Unk6af2e0Obj *obj = (Unk6af2e0Obj *)obj_;
    Unk6af250Arg *arg = (Unk6af250Arg *)arg_;
    Unk6af2e0Ent *ent = (Unk6af2e0Ent *)ent_;
    f32 best = (f32)3.4028234663852886e38;
    nuvec_sLb1 tmp;
    int n;
    int i;
    int pick;
    if (arg && ent && ent->inner) {
        if (!pos) {
            pos = (nuvec_sLb1 *)((char *)ent + 0x14);
        }
        if (r > 0.0f) {
            best = r * r;
        }
        if (flag) {
            AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)obj, arg);
        }
        n = 0;
        for (i = 0; i < arg->count; i++) {
            if (flag && arg->a18[i] != 0xff) {
                continue;
            }
            char *item = obj->arr + arg->a14[i] * 0x44;
            if (radius != 0.0f && !lb1_fn_NuCameraClipTestSphere((nuvec_sLb1 *)(item + 0x10), radius, &numtx_identity)) {
                continue;
            }
            if (((NuVecDistSqr_fn)NuVecDistSqr)(pos, (nuvec_sLb1 *)(item + 0x10), &tmp) <= best) {
                n++;
            }
        }
        if (n) {
            pick = NuRandInt() % n;
            n = 0;
            for (i = 0; i < arg->count; i++) {
                if (flag && arg->a18[i] != 0xff) {
                    continue;
                }
                char *item = obj->arr + arg->a14[i] * 0x44;
                if (((NuVecDistSqr_fn)NuVecDistSqr)(pos, (nuvec_sLb1 *)(item + 0x10), &tmp) <= best) {
                    if (pick == n) {
                        ent->inner->a8 = item;
                        arg->a18[i] = ent->b259;
                        return;
                    }
                    n++;
                }
            }
        }
    }
}

void BugPitList::FUN_00a04d90(int a, float b, float c) {
    for (BugPitNode *n = head; n; n = n->next) {
        n->obj->FUN_009d52b0(a, b, c);
    }
}
