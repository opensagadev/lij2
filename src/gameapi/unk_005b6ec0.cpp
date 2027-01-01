// from lij1 legogame/unk_004af430.cpp

#include "../nu2api/nucore/common.h"
void UpdateDebrisRenderStackPriority(void);
void SortDebrisRenderStack(void);
extern i32 editor_active;
void DebrisDraw(i32 unused, i32 pass);

void DrawSortedDebris(i32 paused) {
    UpdateDebrisRenderStackPriority();
    SortDebrisRenderStack();
    DebrisDraw(paused ^ editor_active, 1);
    DebrisDraw(paused ^ editor_active, 0);
}
