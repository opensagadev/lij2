// from lij1 nu2api/nucore/nupad_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>

static void NuFileError(...) {
}

int NuIsAlNum(char c);
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);

typedef struct rdpictxt_s {
    int cur_tok;               // 0x0
    int cur_val;               // 0x4
    char *buf;                 // 0x8
    int pos;                   // 0xc
    nurdpgetvarfn *get_var_fn; // 0x10
} RDPICTXT;

static int ishexnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return 1;
        default:
            return 0;
    }
}

static int hexcodetoint(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return c - 0x30;
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return c - 0x57;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return c - 0x37;
        default:
            return 0;
    }
}

static int isnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return 1;
        default:
            return 0;
    }
}

void get_tok_rdpi(RDPICTXT *ctx) {
    char variable[256];
    int length;
    nurdpgetvarfn *get_variable;

    for (;;) {
        if (ctx->buf[ctx->pos] == '\0') {
            ctx->cur_tok = 7;
            return;
        }
        if (ctx->buf[ctx->pos] != ' ' && ctx->buf[ctx->pos] != '\t') {
            break;
        }
        // The original increments the whitespace byte, not the position.
        ctx->buf[ctx->pos]++;
    }

    switch (ctx->buf[ctx->pos]) {
        case ';':
            ctx->cur_tok = 7;
            return;
        case '+':
            ctx->cur_tok = 0;
            ctx->pos++;
            return;
        case '-':
            ctx->cur_tok = 1;
            ctx->pos++;
            return;
        case '*':
            ctx->cur_tok = 2;
            ctx->pos++;
            return;
        case '/':
            ctx->cur_tok = 3;
            ctx->pos++;
            return;
        case '%':
            ctx->cur_tok = 4;
            ctx->pos++;
            return;
        case '(':
            ctx->cur_tok = 5;
            ctx->pos++;
            return;
        case ')':
            ctx->cur_tok = 6;
            ctx->pos++;
            return;
        case '|':
            ctx->cur_tok = 9;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '|') {
                ctx->cur_tok = 13;
                ctx->pos++;
            }
            return;
        case '&':
            ctx->cur_tok = 10;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '&') {
                ctx->cur_tok = 14;
                ctx->pos++;
            }
            return;
        case '=':
            ctx->cur_tok = 16;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
            }
            return;
        case '>':
            ctx->cur_tok = 19;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
                ctx->cur_tok = 21;
            }
            return;
        case '<':
            ctx->cur_tok = 18;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
                ctx->cur_tok = 20;
            }
            return;
        case '^':
            ctx->cur_tok = 12;
            ctx->pos++;
            return;
        case '!':
            ctx->cur_tok = 15;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->cur_tok = 17;
                ctx->pos++;
            }
            return;
        case '~':
            ctx->cur_tok = 11;
            ctx->pos++;
            return;
        case '$':
            ctx->pos++;
            ctx->cur_tok = 8;
            ctx->cur_val = 0;
            while (ishexnum(ctx->buf[ctx->pos])) {
                ctx->cur_val *= 16;
                ctx->cur_val += hexcodetoint(ctx->buf[ctx->pos]);
                ctx->pos++;
            }
            return;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            ctx->cur_tok = 8;
            ctx->cur_val = 0;
            while (isnum(ctx->buf[ctx->pos])) {
                ctx->cur_val *= 10;
                ctx->cur_val += ctx->buf[ctx->pos] - '0';
                ctx->pos++;
            }
            return;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'h':
        case 'i':
        case 'j':
        case 'k':
        case 'l':
        case 'm':
        case 'n':
        case 'o':
        case 'p':
        case 'q':
        case 'r':
        case 's':
        case 't':
        case 'u':
        case 'v':
        case 'w':
        case 'x':
        case 'y':
        case 'z':
            length = 0;
            while (NuIsAlNum(ctx->buf[ctx->pos])) {
                variable[length++] = ctx->buf[ctx->pos++];
            }
            variable[length] = '\0';
            get_variable = ctx->get_var_fn;
            if (get_variable == 0) {
                NuFileError(variable);
            }
            ctx->cur_val = 0;
            ctx->cur_tok = 8;
            get_variable(variable, 0, &ctx->cur_val);
            return;
        default:
            return;
    }
}
