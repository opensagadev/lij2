// from lb1 nu2api/nu3d/unk_0069d2f0.cpp

#include "../numath/nuinline_unk.h"
#include <string>

struct ShaderConditionNode {
    ShaderConditionNode *left;  // 0x0
    ShaderConditionNode *right; // 0x4
    const char *token;          // 0x8

    ShaderConditionNode(const char *token, ShaderConditionNode *left, ShaderConditionNode *right);
    ShaderConditionNode *AppendOperand(ShaderConditionNode *operand);
};

inline ShaderConditionNode *ShaderConditionNode::AppendOperand(ShaderConditionNode *operand) {
    if (left != NULL) {
        if (right != NULL) {
            return NULL;
        }
        right = operand;
    } else {
        left = operand;
    }
    return operand;
}
