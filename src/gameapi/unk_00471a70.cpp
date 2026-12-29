// from lij1 legogame/unk_00428b70.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct GameObject_s;
struct GameObject_s;

struct CharSysSpawnView {
    u8 pad00[0x24];
};

extern struct WORLDINFO_s *WORLD;
GameObject_s *AddGameObject();
void InitCreature(GameObject_s *obj, u32 idx, void *arg);

struct CharSys_428e90 {
    u8 pad00[0x1c];
    i16 *model_ids; // 0x1c
};

GameObject_s *AddCreature(i32 id, void *parameter) {
    GameObject_s *object;
    if ((u32)id > 0x1f3 || ((CharSys_428e90 *)(*(CharSysSpawnView **)&WORLD))->model_ids[id] == -1) {
        return 0;
    }
    object = AddGameObject();
    if (object == 0) {
        return 0;
    }
    InitCreature(object, id, parameter);
    return object;
}
