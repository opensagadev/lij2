// gameapi/, file unknown: being afraid (the context Phobia). Harry Potter had
// it too, Indy 2 uses it for the snakes.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

extern i32 g_unk00ec6ef0; // the context Phobia
extern i32 g_unk00ec6730;
extern GameObject_s *player;
extern GameObject_s *player2;
void FUN_007a90f0(i32 sfx);

i32 FUN_008c7270(void) {
    i32 afraid = 0;
    if (g_unk00ec6ef0 != -1) {
        if (player != NULL && OBJ(player)->context == g_unk00ec6ef0) {
            afraid = 1;
        }
        if (player2 != NULL && OBJ(player2)->context == g_unk00ec6ef0) {
            afraid = 1;
        }
        if (afraid == 1) {
            FUN_007a90f0(g_unk00ec6730);
        }
    }
    return afraid;
}
