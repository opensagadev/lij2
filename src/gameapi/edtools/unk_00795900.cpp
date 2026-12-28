// from lb1 gameapi/edtools/unk_00795900.cpp

#include "../../nu2api/nu3d/nucamera.h"
#include "../../nu2api/nu3d/numtl.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numath/nuvec4.h"
#include "../basething_unk.h"
#include "../emptystring_unk.h"
#include "baseeditor_unk.h"
#include "edclass_unk.h"
#include "edtools_types.h"
#include "knothelper_unk.h"
#include <stddef.h>
#include <string.h>
i32 NuFileWriteInt(i32 file, i32 value);

__int64 NuFilePos(i32 file);

extern i32 g_unk010937a8[8]; // saga BaseEditor::blockStart
extern i32 g_unk01094018;    // saga BaseEditor::blockDepth

// from saga-pc editor/edlevelall.cpp
void BaseEditor::WriteBeginBlock(i32 file, i32 type) {
    g_unk010937a8[g_unk01094018++] = (i32)NuFilePos(file);
    NuFileWriteInt(file, type);
    NuFileWriteInt(file, 0);
    NuFileWriteInt(file, 0);
    NuFileWriteInt(file, 0);
}

int NuFileAlign(int file, int mask);

__int64 NuFileSeek(int file, __int64 offset, int whence);

// from saga-pc editor/edlevelall.cpp
void BaseEditor::WriteEndBlock(i32 file) {
    g_unk01094018--;
    NuFileAlign(file, 15);
    i32 end = (i32)NuFilePos(file);
    NuFileSeek(file, g_unk010937a8[g_unk01094018] + 4, 0);
    NuFileWriteInt(file, end - g_unk010937a8[g_unk01094018]);
    NuFileSeek(file, end, 0);
}

// from saga-pc editor/edlevelall.cpp
void BaseEditor::ReadBuffer(void **destination, void *source, i32 size) {
    if (id != 0) {
        memcpy(*destination, source, size);
    } else {
        *destination = source;
    }
}

void (MemoryBuffer::*Unk_SetUser())(VARIPTR *, VARIPTR *);

extern i32 g_unk010937a8[8];
extern i32 g_unk01094018;
i32 g_unk010937a8[8] = {0}; // saga BaseEditor::blockStart

i32 g_unk01094018 = 0; // saga BaseEditor::blockDepth
