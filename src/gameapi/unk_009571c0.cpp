// from lij1 legoapi/particles.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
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
typedef struct nuvec_s NUVEC;
struct bolt_s;
union variptr_u;
struct numtx_s;
struct WORLDINFO_s;
struct gameobject_s;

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

struct NUGSCN_s;
i32 NuFileExists(char *filepath);
struct APIDEBRISSYS;
void DebFreeAllCreatedEffects(void);
extern "C" i32 DEBPAGE_GENERAL;
extern "C" i32 DEBPAGE_CHARACTER;
extern "C" i32 DEBPAGE_AREA;
extern "C" void edanimStartPage(i32 page);
extern "C" void edanimStopPage(i32 page);
extern "C" void DebrisSetRenderGroup(i32 group);
extern "C" i32 edppLoadPage(char *, i8, struct NUGSCN_s *);
extern "C" void edppStartPage(i32);
extern "C" void edppStopPage(i8);

typedef struct nudisplaylistitem_s {
    u8 pad00[0x10];
} NUDISPLAYLISTITEM;

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCN;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct APIDEBRISSYS {
    // size 0xc
    i32 named_count;
    u8 pad04[0x8];
} APIDEBRISSYS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x15b0];
} GAMEOBJECT;

struct APIDEBRISSYS_s *InitGameDebris(union variptr_u *, union variptr_u, int, int, char **, int);
typedef APIDEBRISSYS *(*InitGameDebris_fn)(VARIPTR *, VARIPTR *, i32, i32, char **, i32);

typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_s {
    u8 pad00[0x80];
    char config_file[0x80]; // 0x80
    u8 pad100[0x4];
    VARIPTR giz_buffer; // 0x104
    VARIPTR buffer_end; // 0x108
    u8 pad10c[0x70];
    struct APIDEBRISSYS *game_debris_sys; // 0x17c
    u8 pad180[0x4];
    struct NUGSCN_s *current_gscn; // 0x184
    u8 pad188[0x19c];
    i32 page_pp; // 0x324
    u8 pad328[0x4];
    i32 page_anim; // 0x32c
    u8 pad330[0x2878];
} WORLDINFO;

extern "C" void Particles_Load(WORLDINFO *, char **, i32, i32);
extern i32 DEBPAGE_GENERAL;
extern i32 DEBPAGE_CHARACTER;
extern i32 DEBPAGE_AREA;

void Particles_Stop(WORLDINFO *world) {
    if (world->page_anim != -1) {
        edanimStopPage(world->page_anim);
    }
    if (world->page_pp != -1) {
        edppStopPage((i8)(u8)world->page_pp);
    }
    if (DEBPAGE_CHARACTER != -1) {
        edppStopPage((i8)DEBPAGE_CHARACTER);
    }
    if (DEBPAGE_GENERAL != -1) {
        edppStopPage((i8)DEBPAGE_GENERAL);
    }
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)DEBPAGE_AREA);
    }
    DebFreeAllCreatedEffects();
}

void Particles_Start(WORLDINFO *world) {
    if (DEBPAGE_AREA != -1) {
        edppStartPage(DEBPAGE_AREA);
    }
    if (world->page_pp != -1) {
        edppStartPage((u8)world->page_pp);
    }
    DebrisSetRenderGroup(1);
    if (world->page_anim >= 0) {
        edanimStartPage(world->page_anim);
    }
}

void Particles_Load(WORLDINFO *world, char **names, i32 count, i32 named_count) {
    char path[256];
    world->page_pp = -1;
    sprintf(path, "%s.ptl", world->config_file);
    if (NuFileExists(path)) {
        world->page_pp = edppLoadPage(path, 1, world->current_gscn);
    }
    world->game_debris_sys =
        ((InitGameDebris_fn)InitGameDebris)(&world->giz_buffer, &world->buffer_end, count, named_count, names, world->page_pp);
}
