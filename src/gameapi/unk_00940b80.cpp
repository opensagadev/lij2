// from lb1 gameapi/gizflock_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct nugscn_s;
i32 NuStrCpy(char *dst, const char *src);
int NuStrCmp(const char *a, const char *b);

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct LEVELDATA_s {
    u8 pad00[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x4];
    u32 flags; // 0x64
    u8 pad68[0xb4];
    i16 max_flock_creatures; // 0x11c
    u8 pad11e[0x32];
} LEVELDATA;

typedef struct nuvec_s NUVEC;
struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_s {
    struct nugscn_s *scene;      // 0x0
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x104];
    variptr_u buffer_ptr; // 0x104
    variptr_u buffer_end; // 0x108
    u8 pad10c[0x20];
    struct LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x46e8];
    struct sGizFlockSys *gizflock_sys; // 0x4818
    u8 pad481c[0xbac];
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

typedef struct GIZFLOCKCREATURE_s {
    u8 pad0[0x38];
} GIZFLOCKCREATURE;

typedef struct GIZFLOCKPOINT_s {
    nuvec_s pos; // 0x0
    nuvec_s v0c; // 0xc
    f32 f18;     // 0x18
    u8 type;     // 0x1c
    u8 flags;    // 0x1d
    u8 pad1e[0x2];
    u32 name[0x10]; // 0x20
    u8 pad60[0x40];
} GIZFLOCKPOINT;

typedef struct sGizFlock {
    char name[0x10];             // 0x0
    GIZFLOCKCREATURE *creatures; // 0x10
    u16 creature_count;          // 0x14
    u8 pad16[0x2];
    u32 flags_lo : 16;     // 0x18
    u32 extra_special : 1; // 0x18
    u32 char_special : 1;  // 0x18
    u32 flags_hi : 14;     // 0x18
    u8 pad1c[0x10];
    nuvec_s position; // 0x2c
    u8 pad38[0xc];
    f32 f34[4]; // 0x44
    f32 f44[4]; // 0x54
    u16 w54;    // 0x64
    u8 pad66[0x2];
    f32 f58[5]; // 0x68
    f32 f6c[5]; // 0x7c
    f32 f80;    // 0x90
    u8 pad94[0xc];
    f32 f90;               // 0xa0
    nuvec_s v94;           // 0xa4
    f32 fa0;               // 0xb0
    GIZFLOCKPOINT *points; // 0xb4
    u16 point_count;       // 0xb8
    u8 padba[0xa];
    void *pac; // 0xbc
    u8 padc0[0x4];
    f32 fb4; // 0xc4
    f32 fb8;
    nuhspecial_s special; // 0xcc
    f32 anim_speed;       // 0xd8
    u8 paddc[0x4];
    u16 char_id; // 0xe0
    u8 pade2[0xb6];
    f32 f188; // 0x1a0
    f32 f18c; // 0x1a4
    u8 b190;  // 0x1a8
    u8 b191;  // 0x1a9
    u8 pad1aa[0x2];
    nuvec_s v194; // 0x1ac
    f32 f1a0;     // 0x1b8
    nuvec_s v1a4; // 0x1bc
    u8 pad1c8[0x24];
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
    nugscn_s *scene; // 0x0
    f32 anim_speed;  // 0x4
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
    GIZFLOCK *flocks; // 0x0
    u16 count;        // 0x4
    u8 pad06[0x2];
    GIZFLOCKCREATURE *creatures; // 0x8
    u8 pad0c[0xc];
    GIZFLOCKPOINT *points; // 0x18
    u16 point_count;       // 0x1c
    u8 pad1e[0x2];
    GIZFLOCKPOINT *points_end; // 0x20
    u16 moved_count;           // 0x24
    u8 pad26[0x2];
    GIZFLOCKPOINT *points_top; // 0x28
    u8 pad2c[0x4];
    void *p30;                    // 0x30
    GIZFLOCKEXTRASCENE extras[5]; // 0x34
    u8 extra_count;               // 0x5c
    u8 pad5d[0x7];
};

i32 edSpline_GetNumSplines(WORLDINFO_s *p_);
i32 edSpline_GetSplineType(WORLDINFO_s *p_, i32 i);
i32 edSpline_GetSplinePtr(WORLDINFO_s *p_, i32 i);
extern i32 dat_00ad1fd0;
void GizFlock_CalcSplineLengths(WORLDINFO_s *p_);
void GizFlockSpline_SetLengthPtr(WORLDINFO_s *p_, i32 *q);
extern "C" i32 EdFileReadInt(void);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void GizFlock_CalcSplineLengths(WORLDINFO_s *world);
extern i32 (*g_unk010964dc)(i32 id);
extern char *(*g_unk010964e8)(i32 id);

static i32 GizFlock_AssignCreatures(WORLDINFO_s *world) {
    sGizFlockSys *sys;
    GIZFLOCKCREATURE *creature;
    i16 remaining;
    i32 i;

    if (world == NULL || (sys = world->gizflock_sys) == NULL) {
        return 0;
    }
    remaining = world->current_level->max_flock_creatures;
    creature = sys->creatures;
    for (i = 0; i < sys->count; i++) {
        if (remaining <= 0) {
            sys->flocks[i].creatures = NULL;
            sys->flocks[i].creature_count = 0;
        } else {
            GIZFLOCK *flocks = sys->flocks;

            flocks[i].creatures = creature;
            if (sys->flocks[i].creature_count > remaining) {
                sys->flocks[i].creature_count = remaining;
            }
            creature += sys->flocks[i].creature_count;
            remaining -= sys->flocks[i].creature_count;
        }
    }
    return 1;
}

static void GizFlock_SortPoints(sGizFlockSys *sys) {
    GIZFLOCKPOINT tmp;
    GIZFLOCKPOINT *last;
    i32 i;
    i32 j;
    i32 k;

    sys->points_end = sys->points_top = &sys->points[sys->point_count];
    last = sys->points_end - 1;
    sys->moved_count = 0;
    for (i = 0; i < sys->point_count; i++) {
        if (sys->points[i].flags & 1) {
            tmp = sys->points[i];
            sys->point_count--;
            for (j = i; j < sys->point_count + sys->moved_count; j++) {
                sys->points[j] = sys->points[j + 1];
            }
            *last = tmp;
            sys->points_end--;
            sys->moved_count++;
            for (k = 0; k < sys->count; k++) {
                if (sys->flocks[k].points > &sys->points[i]) {
                    sys->flocks[k].points--;
                }
            }
            i--;
        }
    }
}

static i32 GizFlock_FindExtraSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name, f32 *anim_speed) {
    sGizFlockSys *sys;
    i32 i;

    if (world == NULL || (sys = world->gizflock_sys) == NULL || special == NULL) {
        return 0;
    }
    for (i = 0; i < sys->extra_count; i++) {
        nugscn_s *scene = sys->extras[i].scene;
        if (NuSpecialFind(scene, special, name, 1)) {
            *anim_speed = sys->extras[i].anim_speed;
            return 1;
        }
    }
    return 0;
}

i32 GizFlock_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    sGizFlockSys *sys = (sGizFlockSys *)sys_ptr;
    char name[0x100];
    GIZFLOCK *flock;
    i32 version;
    u32 count;
    u32 total;
    u32 i;
    i32 j;
    i32 n;
    GIZFLOCKPOINT *point;

    if (sys->count == 0) {
        count = edSpline_GetNumSplines((WORLDINFO_s *)world);
        total = 0;
        for (i = 0; i < count; i++) {
            if (edSpline_GetSplineType((WORLDINFO_s *)world, i) == dat_00ad1fd0) {
                total += *(i16 *)edSpline_GetSplinePtr((WORLDINFO_s *)world, i);
            }
        }
        if (total > 0) {
            sys->p30 = GameBufferAlloc(&world->buffer_ptr, &world->buffer_end, total * 4);
            GizFlock_CalcSplineLengths(world);
        }
        version = EdFileReadInt();
        sys->count = EdFileReadShort();
        point = sys->points;
        flock = sys->flocks;
        for (i = 0; i < sys->count; i++, flock++) {
            n = EdFileReadChar();
            if (n != 0) {
                EdFileRead(flock->name, n);
                flock->name[n] = 0;
            }
            n = EdFileReadChar();
            memset(&flock->special, 0, sizeof(flock->special));
            if (n != 0) {
                EdFileRead(name, n);
                name[n] = 0;
            } else {
                NuStrCpy(name, "Bat_Special");
            }
            if (GizFlock_FindExtraSpecial(world, &flock->special, name, &flock->anim_speed)) {
                flock->char_special = 0;
                flock->extra_special = 1;
            } else if (g_unk010964dc != NULL && g_unk010964e8 != NULL) {
                i32 id;
                for (j = 0; (id = g_unk010964dc(j)) != -1; j++) {
                    if (NuStrCmp(name, g_unk010964e8(id)) == 0) {
                        flock->char_id = id;
                        flock->extra_special = 0;
                        flock->char_special = 1;
                        break;
                    }
                }
            }
            flock->creature_count = EdFileReadShort();
            *(u32 *)((u8 *)flock + 0x18) = EdFileReadUnsignedInt();
            EdFileReadNuVec(&flock->position);
            flock->f34[0] = EdFileReadFloat();
            flock->f34[1] = EdFileReadFloat();
            flock->f34[2] = EdFileReadFloat();
            flock->f34[3] = EdFileReadFloat();
            if (version > 1) {
                flock->f44[0] = EdFileReadFloat();
                flock->f44[1] = EdFileReadFloat();
                flock->f44[2] = EdFileReadFloat();
                flock->f44[3] = EdFileReadFloat();
            }
            flock->w54 = EdFileReadShort();
            flock->f58[0] = EdFileReadFloat();
            flock->f58[1] = EdFileReadFloat();
            flock->f58[2] = EdFileReadFloat();
            flock->f58[3] = EdFileReadFloat();
            flock->f58[4] = EdFileReadFloat();
            if (version > 1) {
                flock->f80 = EdFileReadFloat();
            }
            flock->f6c[0] = EdFileReadFloat();
            flock->f6c[1] = EdFileReadFloat();
            flock->f6c[2] = EdFileReadFloat();
            flock->f6c[3] = EdFileReadFloat();
            flock->f6c[4] = EdFileReadFloat();
            flock->f90 = EdFileReadFloat();
            EdFileReadNuVec(&flock->v94);
            flock->fa0 = EdFileReadFloat();
            n = EdFileReadChar();
            if (n != 0) {
                EdFileRead(name, n);
                name[n] = 0;
                flock->pac = edSpline_SplineFind(world, name);
                if (flock->pac != NULL) {
                    GizFlockSpline_SetLengthPtr(world, (i32 *)&flock->pac);
                }
            }
            flock->fb4 = EdFileReadFloat();
            flock->fb8 = EdFileReadFloat();
            flock->f188 = EdFileReadFloat();
            flock->f18c = EdFileReadFloat();
            flock->point_count = EdFileReadShort();
            if (flock->point_count != 0) {
                flock->points = point;
                for (j = 0; j < flock->point_count; point++, j++) {
                    flock->points[j].type = EdFileReadUnsignedChar();
                    flock->points[j].flags = EdFileReadUnsignedChar();
                    n = EdFileReadChar();
                    if (n != 0) {
                        EdFileRead(flock->points[j].name, n);
                        flock->points[j].name[n] = 0;
                    }
                    EdFileReadNuVec(&flock->points[j].pos);
                    if (flock->points[j].type == 0) {
                        flock->points[j].f18 = EdFileReadFloat();
                    } else if (flock->points[j].type == 1) {
                        EdFileReadNuVec(&flock->points[j].v0c);
                    }
                    sys->point_count++;
                }
            }
            flock->b190 = EdFileReadUnsignedChar();
            flock->b191 = EdFileReadUnsignedChar();
            EdFileReadNuVec(&flock->v194);
            if (flock->b190 == 2 || flock->b190 == 3) {
                flock->f1a0 = EdFileReadFloat();
            } else if (flock->b190 == 4 || flock->b190 == 5) {
                EdFileReadNuVec(&flock->v1a4);
            }
        }
        GizFlock_AssignCreatures(world);
        GizFlock_SortPoints(sys);
        return 1;
    }
    return 0;
}
