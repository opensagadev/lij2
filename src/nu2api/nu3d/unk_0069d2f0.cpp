// from lb1 nu2api/nu3d/unk_0069d2f0.cpp

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "shader_alloc_unk.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <string>

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
i32 ShaderConditionPrecedence(const char *token) {
    if (strcmp(token, "&&") == 0) {
        return 1;
    }
    if (strcmp(token, "||") == 0) {
        return 1;
    }
    if (strcmp(token, "==") == 0) {
        return 2;
    }
    if (strcmp(token, "<=") == 0) {
        return 2;
    }
    if (strcmp(token, ">=") == 0) {
        return 2;
    }
    if (strcmp(token, "<") == 0) {
        return 2;
    }
    if (strcmp(token, ">") == 0) {
        return 2;
    }
    if (strcmp(token, "!=") == 0) {
        return 2;
    }
    if (strcmp(token, "!") == 0) {
        return 3;
    }
    if (strcmp(token, "defined") == 0) {
        return 4;
    }
    if (strcmp(token, "\x80") == 0) {
        return 10;
    }
    return 1000;
}
