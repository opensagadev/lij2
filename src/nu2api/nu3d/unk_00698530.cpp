// from lb1 nu2api/nu3d/unk_00698530.cpp

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "shader_builder_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct ShaderConditionNode {
    ShaderConditionNode *left;
    ShaderConditionNode *right;
    const char *token;
};

struct ShaderMacroDefinition {
    char *name;
    const char *value;
    u8 constant;
};

int NuAToI(const char *s);

bool ShaderCompilerDictionary::EvaluateCondition(ShaderConditionNode *node, i32 *result) {
    for (;;) {
        if (strcmp(node->token, "defined") == 0) {
            *result = FindDefinition(node->left->left->token) != NULL;
            return true;
        }
        if (strcmp(node->token, "\x80") != 0) {
            break;
        }
        node = node->left;
    }
    const char *token = node->token;
    if (strcmp(token, "!") == 0) {
        if (!EvaluateCondition(node->left, result)) {
            return false;
        }
        *result = *result == 0;
        return true;
    }
    i32 left;
    i32 right;
    if (strcmp(token, "&&") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left != 0 && right != 0;
        return true;
    }
    if (strcmp(token, "||") == 0) {
        if (EvaluateCondition(node->left, &left) && left != 0) {
            *result = left;
            return true;
        }
        if (!EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = right;
        return true;
    }
    if (strcmp(token, "==") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left == right;
        return true;
    }
    if (strcmp(token, "<=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left <= right;
        return true;
    }
    if (strcmp(token, ">=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left >= right;
        return true;
    }
    if (strcmp(token, "<") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left < right;
        return true;
    }
    if (strcmp(token, ">") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left > right;
        return true;
    }
    if (strcmp(token, "!=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left != right;
        return true;
    }
    ShaderMacroDefinition *definition = FindDefinition(token);
    const char *value;
    if (definition != NULL) {
        ShaderMacroDefinition *next;
        do {
            next = FindDefinition(definition->value);
            if (next != NULL) {
                definition = next;
            }
        } while (next != NULL);
        value = definition->value;
    } else {
        // This input is reloaded after the definition lookup.
        value = reinterpret_cast<const ShaderConditionNode *>(node)->token;
    }
    if (value == NULL || !IsNumericToken(value)) {
        return false;
    }
    *result = NuAToI(const_cast<char *>(value));
    return true;
}

#include <stdio.h>
#include <new>
