// from lij1 gameapi/edtools/unk_00773c10.cpp

#include "../../nu2api/nucore/common.h"
#include <d3d9.h>

void PCVertexElementFill(D3DVERTEXELEMENT9 *element, u16 stream, u16 offset, u8 type, u8 method, u8 usage, u8 usage_index) {
    element->Stream = stream;
    element->Offset = offset;
    element->Type = type;
    element->Method = method;
    element->Usage = usage;
    element->UsageIndex = usage_index;
}
