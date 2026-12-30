// from lb1 gameapi/unk_00638f70.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct nugscn_s;

struct GameObject_s {
    u8 pad00[0x15bc];
    i16 platform_id; // 0x15bc
    u8 pad15be[0x8a];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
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
    u8 pad108[0x7c];
    nugscn_s *current_gscn; // 0x184
    u8 pad188[0x2ac];
    struct CHARPLATFORMSYS_s *char_platform_sys; // 0x434
    u8 pad438[0x4f90];
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
i32 NuStrICmp(const char *a, const char *b);

typedef struct nufpar_s {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x70];
} NUFPAR;

struct CHARPLATFORM_s {
    nuhspecial_s special; // 0x0
    i16 object_id;        // 0xc
    i16 platform_id;      // 0xe
    u8 pad10[0x4];
    GameObject_s *object; // 0x14
};

struct CHARPLATFORMSYS_s {
    nugscn_s *scene;             // 0x0
    i32 platform_count;          // 0x4
    CHARPLATFORM_s platforms[1]; // 0x8
};

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 CharIDFromName(char *name);
void NuFParDestroy(NUFPAR *parser);

void CharPlatforms_Configure(WORLDINFO_s *world, char *config) {
    world->char_platform_sys = NULL;
    if (world->current_gscn == NULL) {
        return;
    }

    NUFPAR *parser = NuFParCreateMem("CharPlatforms", config, 0xffff);
    if (parser == NULL) {
        return;
    }

    world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
    CHARPLATFORMSYS_s *system = (CHARPLATFORMSYS_s *)world->buffer_ptr.void_ptr;
    world->char_platform_sys = system;
    system->scene = world->current_gscn;
    world->char_platform_sys->platform_count = 0;

    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0) {
            break;
        }
        if (NuStrICmp(parser->word_buf, "char_platform") != 0 || NuFParGetWord(parser) == 0) {
            continue;
        }

        system = world->char_platform_sys;
        CHARPLATFORM_s *platform = &system->platforms[system->platform_count];
        platform->object_id = CharIDFromName(parser->word_buf);
        if (platform->object_id == -1 || NuFParGetWord(parser) == 0) {
            continue;
        }
        if (NuSpecialFind(world->current_gscn, &platform->special, parser->word_buf, 1) == 0) {
            continue;
        }

        platform->platform_id = -1;
        platform->object = NULL;
        world->char_platform_sys->platform_count++;
    }

    NuFParDestroy(parser);
    if (world->char_platform_sys->platform_count > 0) {
        world->buffer_ptr.addr = (world->buffer_ptr.addr + sizeof(CHARPLATFORMSYS_s) +
                                  (world->char_platform_sys->platform_count - 1) * sizeof(CHARPLATFORM_s) + 3) &
                                 ~3;
    } else {
        world->char_platform_sys = NULL;
    }
}

struct Unk639100Obj {
    u8 pad00[0x1fc];
    u32 flags; // 0x1fc
    u8 pad200[0x1cd8];
    i16 plat; // 0x1ed8
    u8 pad1eda[0x3f6];
};

struct Unk639100Entry {
    u8 pad00[0xc];
    i16 id;   // 0xc
    i16 plat; // 0xe
    u8 pad10[0x4];
    GameObject_s *object; // 0x14
};

struct Unk639100Sys {
    u8 pad00[0x4];
    i32 count;                 // 0x4
    Unk639100Entry entries[1]; // 0x8
};

extern "C" i32 FindPlatInst(i32 instance);
extern i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);

GameObject_s *FindGameObject(i32 character_id, u32 required_flags, i32 alive_only, i32 vehicle_only, i32 non_level_only);

void FUN_008ebab0(Unk639100Sys *sys) {
    if (sys != 0) {
        Unk639100Obj *o = (Unk639100Obj *)Obj;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
            if ((o->flags & 1) != 0) {
                o->plat = -1;
            }
        }
        i32 i = 0;
        if (i < sys->count) {
            Unk639100Entry *e = sys->entries;
            do {
                NuSpecialSetVisibility(e, 0);
                e->plat = (i16)FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)e));
                e->object = 0;
                if (e->plat != -1) {
                    GameObject_s *g = FindGameObject(e->id, 0, 0, 0, 1);
                    if (g != 0) {
                        *(i16 *)((char *)g + 0x15bc) = e->plat;
                        e->object = g;
                    }
                }
                i++;
                e++;
            } while (i < sys->count);
        }
    }
}
