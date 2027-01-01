// from lij1 legogame/gizmopickup_0048ba90.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct Unk0048d720Obj;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct TIMER_s {
    // size 0x10
    f32 time_elapsed;
    u8 pad04[0xc];
} TIMER;

struct WORLDINFO_s;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_s { // size 0x40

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
} NUMTX;

struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct PART;
struct nuvec4_s;

typedef struct PART {
    u8 pad00[0x80];
    NUVEC velocity; // 0x80
    u8 pad8c[0x50];
    f32 radius; // 0xdc
    u8 pade0[0x8];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x10];

    union { // size 0x4
        u32 flags;

        struct {                       // size 0x4
            u32 : 3;                   // 0x10c:0
            u32 damage_characters : 1; // 0x10c:3 (PART_FLAG_DAMAGE_CHARACTERS)
            u32 : 28;                  // 0x10c:4
        };
    }; // 0x10c

    u8 pad110[0x2e];
    u16 rotation_y; // 0x13e
    u8 pad140[0x8];

    union { // size 0x4
        u32 active;

        struct {                        // size 0x4
            u32 : 1;                    // 0x148:0
            u32 stopped : 1;            // 0x148:1 it has stopped moving
            u32 impact_pending : 1;     // 0x148:2 CastPart found an impact within this step
            u32 : 1;                    // 0x148:3
            u32 impact_on_platform : 1; // 0x148:4 the pending impact is on a platform (platform_id)
            u32 scale_state : 2;        // 0x148:5 1: growing, 2: shrinking
            u32 : 1;                    // 0x148:7
            u32 below_cutoff : 1;       // 0x148:8 fell below its cutoff height
            u32 : 23;                   // 0x148:9
        };
    }; // 0x148

    u8 pad14c[0x4];
    nuhspecial_s special; // 0x150
    u8 pad15c[0xf4];
} PART;

typedef struct ADDPART {
    // size 0xd8
    struct numtx_s *matrix;
    u8 pad04[0x4];
    NUVEC *velocity; // 0x8
    u8 pad0c[0x10];
    f32 gravity; // 0x1c
    u8 pad20[0x4];
    struct nuhspecial_s *special; // 0x24
    u8 pad28[0x4];
    u32 flags; // 0x2c
    u8 pad30[0x5c];
    f32 time_step; // 0x8c
    u8 pad90[0x48];
} ADDPART;

extern "C" void PartCollide_2D(struct PART *);
extern f32 AreaPickupGravity;
extern TIMER GameTimer;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 VehicleArea;
#pragma pack(push, 1)
#pragma pack(pop)
struct LEVEL_OBJECT_RUNTIME;

typedef struct WORLDINFO_s {
    u8 pad00[0x2ad0];
    struct LEVEL_OBJECT_RUNTIME *level_objects; // 0x2ad0
    u8 pad2ad4[0x285c];
} WORLDINFO;

extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void);

void PartStop_Flickerer(struct PART_s *);
typedef void (*PartStop_Flickerer_fn)(PART *);

void FUN_008fa8f0(struct PART_s *);
typedef void (*FUN_008fa8f0_fn)(PART *);

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART *(*FUN_00a830b0_fn)(ADDPART *);

extern struct MagicPartIndy g_unk00ed5a10;
struct nuvec_s;

typedef struct LEVEL_OBJECT_RUNTIME {
    // size 0x10
    nuhspecial_s special;
    u8 pad0c[0x4];
} LEVEL_OBJECT_RUNTIME;

f32 NuFmod(f32 a, f32 b);

struct Unk48d2c0Add {
    u8 pad00[0x4];
    void *matrix;   // 0x4
    void *velocity; // 0x8
    u8 pad0c[0x8];
    f32 f14;     // 0x14
    f32 f18;     // 0x18
    f32 gravity; // 0x1c
    u8 pad20[0x4];
    void *special; // 0x24
    i32 f28;       // 0x28
    u32 flags;     // 0x2c
    u8 pad30[0x4];
    u32 f34; // 0x34
    u8 pad38[0x4];
    void *f3c; // 0x3c
    void *f40; // 0x40
    u8 pad44[0x8];
    u32 f4c;   // 0x4c
    void *f50; // 0x50
    u8 pad54[0x4];
    void *f58; // 0x58
    u8 pad5c[0x3c];
    f32 f98;       // 0x98
    f32 time_step; // 0x9c
    u8 pada0[0x30];
    f32 fd0; // 0xd0
    u8 padd4[0x4];
};

struct Unk0093e348 {
    u8 pad00[0xe];
    u8 flags; // 0xe
    u8 pad0f[0x5];
    f32 radius; // 0x14
    f32 f18;    // 0x18
    u8 pad1c[0x18];
    f32 height; // 0x34
    u8 pad38[0x4];
};

extern Unk0093e348 lij1_var_00910d28[10];

void FUN_00870d10(struct Unk0048b790Obj *);
typedef void (*FUN_00870d10_fn)(Unk0048d720Obj *o);

struct PART_s;

struct PART_s {
    u8 pad00[0x80];
    nuvec_s velocity; // 0x80
    u8 pad8c[0x50];
    f32 radius; // 0xdc
    u8 pade0[0x8];
    f32 gravity; // 0xe8
    u8 padec[0xc];
    f32 time_step; // 0xf8
    u8 padfc[0x42];
    u16 rotation_y; // 0x13e
    u8 pad140[0x10];
    nuhspecial_s special; // 0x150
    u8 pad15c[0xf4];
};

void PowerUp_ImpactPart(PART_s *part);
i32 FUN_00870e00(numtx_s *m);
void FUN_008be490(PART_s *part, f32 timestep);
extern f32 FRAMETIME;

void FUN_00870e60(void *a, void *b, f32 c, f32 d, i32 unused) {
    Unk48d2c0Add p;
    WORLDINFO_s *w = WorldInfo_CurrentlyActive();
    p = (*(Unk48d2c0Add *)&(*(ADDPART *)&g_unk00ed5a10));
    p.f14 = lij1_var_00910d28[9].radius * c;
    p.f18 = lij1_var_00910d28[9].height * c;
    p.gravity = AreaPickupGravity;
    p.matrix = a;
    p.velocity = b;
    p.f28 = 0xfd;
    p.special = &w->level_objects[253].special;
    p.f98 = d;
    p.f40 = (void *)PartCollide_2D;
    if (VehicleArea == 0) {
        p.f40 = (void *)((FUN_008fa8f0_fn)FUN_008fa8f0);
    }
    p.f4c = (u32)((FUN_00870d10_fn)FUN_00870d10);
    p.f3c = (void *)PowerUp_ImpactPart;
    p.flags = 0x256;
    p.f50 = (void *)((PartStop_Flickerer_fn)PartStop_Flickerer);
    p.f58 = (void *)FUN_00870e00;
    if (p.gravity == 0.0f) {
        p.f34 = (u32)FUN_008be490;
    }
    p.time_step = FRAMETIME;
    p.fd0 = c;
    PART_s *r = (PART_s *)((FUN_00a830b0_fn)FUN_00a830b0)((ADDPART *)&p);
    if (r != 0) {
        r->rotation_y = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
    }
}
