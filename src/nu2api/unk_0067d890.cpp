// from saga-pc nu2api/nucore_includes.c

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
struct nufpar_s;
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
i32 NuFParGetIntRDP(NUFPAR *parser);
i32 NuFParInterpretWordCTX(NUFPAR *parser, void *context);
#pragma pack(push, 4)
#pragma pack(pop)

void NuUnicodeToAscii(char *, u16 const *);
typedef void (*NuUnicodeToAscii_fn)(char *out, u16 *text);

i32 NuStrICmp(const char *a, const char *b);

int i_expr(struct rdpictxt_s *);
typedef i32 (*i_expr_fn)(char *dst, const char *src);

extern "C" void (*fnInterpreterError)(struct nufpar_s *parser);
i32 NuRDPI(char *input);
extern "C" void (*fnInterpreterError)(NUFPAR *parser);

i32 NuFParInterpretWordCTX(NUFPAR *parser, void *context) {
    char buffer[64];
    i32 index;
    NUFPCOMJMPCTX *commands;

    if (parser->is_utf16 != 0) {
        ((NuUnicodeToAscii_fn)NuUnicodeToAscii)(buffer, parser->word_buffer_wide);
    } else {
        ((i_expr_fn)i_expr)(buffer, parser->word_buffer_ptr);
    }
    if (buffer[0] == '\0') {
        return 0;
    }
    if (buffer[0] == ';') {
        return 0;
    }

    if (parser->command_position >= 0) {
        commands = parser->command_stack_ctx[parser->command_position];
        for (index = 0; commands[index].keyword != NULL; index++) {
            if (NuStrICmp(commands[index].keyword, buffer) == 0) {
                commands[index].callback(parser, context);
                return 1;
            }
        }
        if (parser->command_stack2_ctx[parser->command_position] != NULL) {
            commands = parser->command_stack2_ctx[parser->command_position];
            for (index = 0; commands[index].keyword != NULL; index++) {
                if (NuStrICmp(commands[index].keyword, buffer) == 0) {
                    commands[index].callback(parser, context);
                    return 1;
                }
            }
        }
    }

    if (fnInterpreterError != NULL) {
        fnInterpreterError(parser);
    }
    return 0;
}

i32 NuFParGetIntRDP(NUFPAR *parser) {
    char buffer[64];

    NuFParGetWord(parser);
    if (parser->is_utf16 != 0) {
        ((NuUnicodeToAscii_fn)NuUnicodeToAscii)(buffer, parser->word_buffer_wide);
    } else {
        ((i_expr_fn)i_expr)(buffer, parser->word_buffer_ptr);
    }
    return buffer[0] != '\0' ? NuRDPI(buffer) : 0;
}
