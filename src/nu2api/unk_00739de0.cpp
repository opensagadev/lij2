// from saga-pc nu2api/socksysall.c

#include "../nu2api/nucore/common.h"
typedef struct nuhspecial_s nuhspecial_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nufpar_s;
struct nugspline_s;
typedef i32 NUFILE;
struct nufpcomjmp_s;
struct nufpcomjmpctx_s;

typedef struct nufpar_s {    // size 0x584
    char *file_buffer;       // 0x000
    NUFILE file_handle;      // 0x004
    char file_name[0x100];   // 0x008
    char line_buffer[0x202]; // 0x108
    char word_buffer[0x202]; // 0x30a
    char *line_buffer_ptr;   // 0x50c

    union { // size 0x4
        char *word_buffer_ptr;
        u16 *word_buffer_wide; // the word of a UTF-16 file
    }; // 0x510

    i32 line_buffer_size;   // 0x514
    i32 word_buffer_size;   // 0x518
    i32 line_number;        // 0x51c
    i32 line_position;      // 0x520
    i32 character_position; // 0x524
    i32 buffer_start;       // 0x528
    i32 buffer_end;         // 0x52c

    union { // size 0x20
        struct nufpcomjmp_s *command_stack[8];
        struct nufpcomjmpctx_s *command_stack_ctx[8];
    }; // 0x530

    union { // size 0x20
        struct nufpcomjmp_s *command_stack2[8];
        struct nufpcomjmpctx_s *command_stack2_ctx[8];
    }; // 0x550

    i32 command_position;   // 0x570
    i32 file_size;          // 0x574
    u8 is_utf16;            // 0x578
    u8 is_utf8;             // 0x579
    u8 unknown_057a[2];     // 0x57a
    char *separator_list;   // 0x57c
    char *separator_tokens; // 0x580
} NUFPAR;

typedef struct nufpcomjmp_s {         // size 0x8
    char *keyword;                    // 0x0
    void (*callback)(NUFPAR *parser); // 0x4
} NUFPCOMJMP;

typedef struct nufpcomjmpctx_s {                     // size 0x8
    char *keyword;                                   // 0x0
    void (*callback)(NUFPAR *parser, void *context); // 0x4
} NUFPCOMJMPCTX;

i32 NuFParGetWord(NUFPAR *parser);

typedef struct sockrot_s { // size 0x4
    u16 x;                 // 0x0
    u16 y;                 // 0x2
} SOCKROT;

typedef struct socksegment_s { // size 0x80
    NUVEC min;                 // 0x00
    NUVEC max;                 // 0x0c
    NUVEC planes[6];           // 0x18
    NUVEC midpoint;            // 0x60
    NUVEC next_midpoint;       // 0x6c
    f32 length;                // 0x78
    f32 distance_from_start;   // 0x7c
} SOCKSEGMENT;

typedef struct sock_s {          // size 0x13c
    struct nugspline_s *cam;     // 0x000
    struct nugspline_s *a;       // 0x004
    struct nugspline_s *b;       // 0x008
    struct nugspline_s *c;       // 0x00c
    struct nugspline_s *d;       // 0x010
    struct nugspline_s *mid;     // 0x014
    struct nugspline_s *left;    // 0x018
    struct nugspline_s *right;   // 0x01c
    struct nugspline_s *look;    // 0x020
    struct nugspline_s *lateral; // 0x024
    struct nugspline_s *trackin; // 0x028
    struct nugspline_s *limit;   // 0x02c
    u16 length;                  // 0x030
    u8 valid;                    // 0x032

    union { // size 0x1
        u8 looped;
        u8 looping;
    }; // 0x033
    struct socksegment_s *segments;  // 0x034
    struct sockrot_s *cam_rotations; // 0x038
    struct sockrot_s *mid_rotations; // 0x03c
    NUVEC min;                       // 0x040
    NUVEC max;                       // 0x04c
    NUVEC center;                    // 0x058
    f32 extent;                      // 0x064
    u16 flags;                       // 0x068
    u8 unknown_6a;                   // 0x06a
    u8 unknown_6b;                   // 0x06b
    u8 unknown_6c;                   // 0x06c
    u8 look_ahead_segments;          // 0x06d
    u16 input_yaw;                   // 0x06e

    union { // size 0x4

        struct {           // size 0x4
            u8 unknown_70; // 0x070
            u8 unknown_71; // 0x071
            u8 unknown_72; // 0x072
            u8 unknown_73; // 0x073
        };

        f32 current_speed;
    }; // 0x070

    union { // size 0x4

        struct {           // size 0x4
            u8 unknown_74; // 0x074
            u8 unknown_75; // 0x075
            u8 unknown_76; // 0x076
            u8 unknown_77; // 0x077
        };

        f32 mid_force_inner_radius;
    }; // 0x074

    union { // size 0x4

        struct {           // size 0x4
            u8 unknown_78; // 0x078
            u8 unknown_79; // 0x079
            u8 unknown_7a; // 0x07a
            u8 unknown_7b; // 0x07b
        };

        f32 mid_force_outer_radius;
    }; // 0x078

    union { // size 0x4
        f32 look_scale;
        f32 vertical_scale;
    }; // 0x07c

    f32 look_width;                 // 0x080
    f32 look_height;                // 0x084
    f32 look_ratio_xz;              // 0x088
    f32 look_ratio_y;               // 0x08c
    f32 camera_position_seek;       // 0x090
    f32 camera_angle_seek;          // 0x094
    f32 loop_length;                // 0x098
    f32 camera_local_x_ratio;       // 0x09c
    f32 camera_vertical_ratio;      // 0x0a0
    f32 camera_lateral_ratio;       // 0x0a4
    NUVEC camera_arena_offset;      // 0x0a8
    f32 camera_rail_offset;         // 0x0b4
    NUVEC camera_arena_blend;       // 0x0b8
    f32 camera_distance_to_target;  // 0x0c4
    f32 camera_pullback_ratio;      // 0x0c8
    f32 single_player_pullback;     // 0x0cc
    f32 two_player_pullback;        // 0x0d0
    f32 camera_height_above_ground; // 0x0d4
    f32 camera_shake;               // 0x0d8
    u32 overlap_exclusion_mask[2];  // 0x0dc
    char name[16];                  // 0x0e4
    f32 overlap_blend_ratio;        // 0x0f4
    struct nuhspecial_s *objects;   // 0x0f8
    u16 object_count;               // 0x0fc
    u8 unknown_fe;                  // 0x0fe
    u8 unknown_ff;                  // 0x0ff

    struct {            // size 0x2
        u8 value;       // 0x100
        i8 edge;        // 0x101
    } blend_entries[8]; // 0x100

    union { // size 0x4
        u32 unknown_110;
        u32 blend_count;
    }; // 0x110

    union { // size 0x28
        u8 unknown_114[40];

        struct {                             // size 0x28
            f32 camera_character_close_lift; // 0x114
            f32 camera_min_distance;         // 0x118
            f32 camera_range_of_effect;      // 0x11c
            f32 camera_tilt_angle_change;    // 0x120
            f32 camera_tilt_angle_rate;      // 0x124
            f32 camera_tilt_distance;        // 0x128
            f32 camera_tilt_height;          // 0x12c
            f32 manual_camera_max_x;         // 0x130
            f32 manual_camera_max_y;         // 0x134
            i32 terrain_camera_inactive;     // 0x138
        };
    }; // 0x114
} SOCK;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

int NuStrNCpy(char *, char const *, int);
typedef i32 (*NuStrNCpy_fn)(const char *text);

i32 NuStrCpy(char *dst, const char *src);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

extern "C" void SockParName(NUFPAR *parser, void *context);
extern struct SOCK_s *sockpar_sock;

extern "C" void SockParName(NUFPAR *parser, void *context) {
    if (NuFParGetWord(parser) != 0 && ((NuStrNCpy_fn)NuStrNCpy)(parser->word_buffer_ptr) < 16) {
        NuStrCpy((*(SOCK **)&sockpar_sock)->name, parser->word_buffer_ptr);
    }
}
