// from lij1 nu2api/shader_parser_util.cpp

#include "../nu2api/nucore/common.h"
#include <vector>

struct ShaderConditionNode {
    // size 0xc
    ShaderConditionNode *left;
    ShaderConditionNode *right; // 0x4
    ShaderConditionNode(const char *token, ShaderConditionNode *left, ShaderConditionNode *right);
    ShaderConditionNode *AppendOperand(ShaderConditionNode *operand);
    u8 pad08[0x4];
};

struct ShaderConditionNode;

ShaderConditionNode *ShaderConditionNode::AppendOperand(ShaderConditionNode *operand) {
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
