// from lb1 nu2api/nu3d/unk_00694a00.cpp

#include "../numath/nuinline_unk.h"
#include "shader_builder_unk.h"
#include <string.h>

void ShaderBuilderGen::SetIncludeDirectories(char const *dirs) {
    strcpy(include_directories, dirs);
}

void ShaderBuilderGen::SetSaveDirectory(char const *dir) {
    strcpy(save_dir, dir);
}
