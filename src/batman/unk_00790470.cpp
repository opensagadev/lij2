// from lb1 batman/text_unk.cpp

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamefog_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/nusound/nusound_types.h"
#include "batman_types.h"
#include "framecounters_unk.h"
#include "pcsettings_unk.h"
#include "windowoptions_unk.h"
#include <stdio.h>
#include <string.h>
typedef struct vufnt_s VUFNT;

extern char *Text_ErrString;
extern VUFNT *app_fnt;
extern char **TTab_Original;
extern char **TTab;
extern i32 Text_MaxStrings_Overall;
extern u32 *Text_StringBits;
union variptr_u;
extern i32 create_qfont3dz;
VUFNT *LoadGameFont(char *path, char *name, variptr_u *buf, variptr_u *buf_end, i32 render_plane);

VUFNT *LoadButtonFont(char *path, char *name, variptr_u *buf, variptr_u *buf_end, i32 render_plane);

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end) {
    create_qfont3dz = 1;
    app_fnt = LoadGameFont(path, path, buf, buf_end, 1);
    LoadButtonFont("stuff\\text\\buttons_PC", 0, buf, buf_end, 0);
}

void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *) {
    buf->addr = (buf->addr + 3) & ~3U;
    u32 table_size = (count + 1) * sizeof(char *);
    TTab_Original = (char **)buf->void_ptr;
    buf->addr = (buf->addr + table_size + 3) & ~3U;
    char **table = TTab_Original;
    memset(table, 0, table_size);
    table[0] = Text_ErrString;
    TTab = table + 1;
    Text_MaxStrings_Overall = count;
    Text_StringBits = (u32 *)buf->void_ptr;
    memset(Text_StringBits, 0, ((count + 31) / 32) * sizeof(u32));
    buf->addr += ((count + 31) / 32) * sizeof(u32);
}
