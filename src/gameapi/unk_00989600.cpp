// from lsw2 legoapi/text.cpp

#include "../nu2api/nucore/common.h"

typedef struct nugscn_s NUGSCN;

struct nugscn_s {
    u8 pad00[0x21c];
};

typedef void NUQFNT;
extern int create_qfont3dz;

void *NuHeapCreate(struct Unk58b050Varip *, void *, unsigned int, char const *);
typedef NUQFNT *(*NuHeapCreate_fn)(char *path, char *texture_path, VARIPTR *buff, VARIPTR *buffend, int plane);

typedef struct AISYS_s {
    u8 pad00[0x138c];
} AISYS;

typedef void GAMEAILOAD(struct AISYS_s *aisys, int version, NUGSCN *scene, VARIPTR *buff, VARIPTR *endbuff);
struct nugscn_s;
extern "C" void LoadFont(char *path, VARIPTR *buffer, VARIPTR *end);
extern NUQFNT *g_unk01076be8;

extern "C" void LoadFont(char *path, VARIPTR *buffer, VARIPTR *end) {
    create_qfont3dz = 1;
    g_unk01076be8 = ((NuHeapCreate_fn)NuHeapCreate)(path, path, buffer, end, 1);
}
