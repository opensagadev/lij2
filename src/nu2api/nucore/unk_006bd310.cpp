// from lb1 nu2api/nucore/nucore_includes.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern unsigned char *len;
int NuFileRead(int file, void *buf, int size);

typedef struct nufpar_s {
    char *file_buf;  // 0x0
    int file_handle; // 0x4
    u8 pad08[0x91c];
    int char_pos;  // 0x924
    int buf_start; // 0x928
    int buf_end;   // 0x92c
    u8 pad930[0x44];
    int size; // 0x974
    u8 pad978[0xc];
} NUFPAR;

typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

char NuGetChar(NUFPAR *parser) {
    char c;
    int len;
    int read_to = parser->buf_end >= 0 ? parser->buf_end : 0;

    if (parser->char_pos > parser->buf_end) {
        if (parser->buf_end + 1 < parser->size) {
            len = NuFileRead(parser->file_handle, parser->file_buf, parser->size - read_to <= 0x1000 ? parser->size - read_to : 0x1000);
            parser->buf_start = parser->buf_end + 1;
            parser->buf_end += len;
        } else {
            return '\0';
        }
        if (len == 0) {
            return '\0';
        }
    }
    c = parser->file_buf[parser->char_pos - parser->buf_start];
    parser->char_pos++;
    return c;
}
