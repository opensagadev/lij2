// from lij1 nu2api/nu3d/unk_00702760.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
struct nuhspecial_s;

typedef struct ani3_animheader_s {
    unsigned int magic; // 0x0
    u8 pad04[0x6];
    unsigned short frame_count; // 0xa
    u8 pad0c[0x2];
    unsigned short first_frame; // 0xe
} ANI3_ANIMHEADER;

struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
    nugscn_s *scene;                   // 0x0
    nuspecial_s *special;              // 0x4
    NUDISPLAYSPECIAL *display_special; // 0x8
};

typedef struct nuhspecial_s NUHSPECIAL;

struct nuinstanim_s {
    u8 pad00[0x60];
};

struct nuinstance_s {
    u8 pad00[0x44];

    union {
        unsigned int flags; // 0x44, bit 0 = visible

        struct {
            unsigned int visible : 1;            // bit 0
            unsigned int on_screen : 1;          // bit 1
            unsigned int bit2 : 1;               // bit 2
            unsigned int no_visibility_test : 1; // bit 3
        };
    };

    nuinstanim_s *animation; // 0x48
    u8 pad4c[0x4];
};

struct nuspecial_s {
    u8 pad00[0x40];
    nuinstance_s *instance; // 0x40
    u8 pad44[0x4];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct NUDISPLAYSPECIAL {
    u8 pad00[0xb8];
    unsigned int flags; // 0xb8
    u8 padbc[0x8];
    nuinstanim_s *instance_animation; // 0xc4
    u8 padc8[0x8];
};

struct nugscn_s {
    u8 pad00[0x54];
    void **instance_animation_data; // 0x54
    u8 pad58[0xbc];
};

extern "C" float NuAnimEndFrameOld(void *animation_data);

struct GScnEndFrameEntry {
    u8 pad00[0x2];
    u16 end_frame; // 0x2
    u8 pad04[0x8];
};

struct GScnEndFrameView {
    u8 pad00[0x5c];
    void **instance_animation_data; // 0x5c
    u8 pad60[0x188];
    GScnEndFrameEntry *end_frame_lookup; // 0x1e8
};

struct InstAnimEndFrameView {
    u8 pad00[0x50];
    u32 flags; // 0x50
    u8 pad54[0x8];
    u16 animation_index; // 0x5c
    u8 pad5e[0x2];
};

struct SpecialEndInstance {
    u8 pad00[0x48];
    void *animation; // 0x48
};

struct SpecialEndLegacy {
    u8 pad00[0x40];
    SpecialEndInstance *instance; // 0x40
};

struct SpecialEndDisplay {
    u8 pad00[0xc4];
    void *instance_animation; // 0xc4
};

struct SpecialEndView {
    GScnEndFrameView *scene;            // 0x0
    SpecialEndLegacy *special;          // 0x4
    SpecialEndDisplay *display_special; // 0x8
};

f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special_) {
    SpecialEndView *special = (SpecialEndView *)special_;
    SpecialEndLegacy *legacy;
    SpecialEndDisplay *display;
    InstAnimEndFrameView *animation_instance;
    GScnEndFrameView *fallback_table;
    void *animation;
    void *animation_data;
    u32 animation_index;

    if (special == NULL || special->scene == NULL) {
        return 0.0f;
    }
    legacy = special->special;
    if (legacy != NULL) {
        animation = legacy->instance->animation;
    } else {
        display = special->display_special;
        if (display == NULL || display->instance_animation == (void *)-1 || display->instance_animation == NULL) {
            return 0.0f;
        }
        animation = display->instance_animation;
    }
    if (animation == NULL) {
        return 0.0f;
    }

    animation_instance = (InstAnimEndFrameView *)animation;
    animation_data = special->scene->instance_animation_data[animation_instance->animation_index];
    if (animation_data != NULL) {
        return NuAnimEndFrameOld(animation_data);
    }

    animation_index = animation_instance->flags >> 22;
    if (animation_index == 0) {
        return 0.0f;
    }
    fallback_table = special->scene;
    if (fallback_table->end_frame_lookup == NULL) {
        return 0.0f;
    }
    return (f32)fallback_table->end_frame_lookup[animation_index - 1].end_frame;
}

#pragma pack(push, 2)
#pragma pack(pop)
