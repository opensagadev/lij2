// from lij1 nu2api/nuwin32/d3dCalls_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <d3d9.h>

extern "C" void FUN_00430ff0(IDirect3DBaseTexture9 **texture) {
    if (*texture != NULL) {
        (*texture)->Release();
        *texture = NULL;
    }
}
