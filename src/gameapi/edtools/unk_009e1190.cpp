// from lb1 gameapi/edtools/unk_0079d510.cpp

#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "edref_unk.h"
#include "edtools_types.h"
#include <stddef.h>
#include <string.h>
typedef void (*EdTypeSerialiseFn)(EdStream &stream, void *data, i32 size, i32 count);

typedef void (*EdTypeConvertFn)(i32 type, void *data, i32 size, void *source, i32 source_size);

// TCS layout, from saga-pc editor/edlevelall.h
class EditorSettings { // size 0xc
  public:
    EditorSettings();
    virtual ~EditorSettings();
    void AddMenuItems(struct eduimenu_s *menu);
    void Serialise(EdStream &stream);
    u8 pad_cursor_radius[0x14];
    f32 cursor_radius; // 0x4
    i32 snap_terrain;  // 0x8
};

// from saga-pc editor/edlevelall.cpp
void EditorSettings::Serialise(EdStream &stream) {
    stream.SerialiseBuffer(&cursor_radius, sizeof(cursor_radius), 1);
    stream.SerialiseBuffer(&snap_terrain, sizeof(snap_terrain), 1);
}
