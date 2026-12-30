// from lb1 gameapi/terrain_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;
struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct nuvec_s NUVEC;

typedef struct SOCKPOSITION_s {
    u8 pad00[0x38];
} SOCKPOSITION;

typedef struct nugscn_s {
    u8 pad00[0x20c];
} NUGSCN;

struct nugscn_s;

struct WorldScene_s {
    u8 pad00[0x7c];
};

typedef struct WORLDINFO_s {
    u8 pad00[0x80];
    char config_file[0x80]; // 0x80
    u8 pad100[0x84];
    struct WorldScene_s *current_gscn; // 0x184
    u8 pad188[0x19c];
    i32 page_pp; // 0x324
    u8 pad328[0x4];
    i32 page_anim; // 0x32c
    u8 pad330[0x5098];
} WORLDINFO;

i32 NuFileExists(char *name);
i32 edanimLoadPage(char *path, struct nugscn_s *scene, void *terrain);

void WorldInfo_LoadObjectAnimFile(WORLDINFO *world) {
    if (world->page_anim == -1) {
        char path[256];
        sprintf(path, "%s.anm", world->config_file);
        if (NuFileExists(path)) {
            world->page_anim = ((i32(*)(char *, void *, i32))edanimLoadPage)(path, world->current_gscn, world->page_pp);
        }
    }
}

struct Line005c8350 {
    f32 x0, y0, z0, x1, y1, z1;
};

struct Wall005c8350 {
    u8 pad00[0x8];
    Line005c8350 *line; // 0x8
};

struct World005c8350 {
    u8 pad00[0x2b08];
    Wall005c8350 **walls; // 0x2b08
};

extern i32 g_unk00ec833c;
i32 InsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1);

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

i32 FUN_007f5e10(World005c8350 *world, i32 *out, nuvec_s *in_pos, i32 a, i32 b) {
    Wall005c8350 *wall;
    nuvec_s pos;
    if (g_unk00ec833c != -1 && (wall = world->walls[g_unk00ec833c]) != NULL) {
        if (in_pos != NULL) {
            pos = *in_pos;
        } else if (!Players_AveragePos(&pos, NULL)) {
            return 0;
        }
        Line005c8350 *l = wall->line;
        if (InsideLineXZ(pos.x, pos.z, l->x0, l->z0, l->x1, l->z1)) {
            *out = a;
        } else {
            *out = b;
        }
        return 1;
    }
    return 0;
}
