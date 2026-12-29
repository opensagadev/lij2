// from lij1 legogame/hub_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
extern i32 FreePlay;
extern struct LEVELDATA_s *LDataList;
extern struct AREADATA_s ADataList[];
extern struct EDATA_s *EDataList;
extern struct LEVELDATA_s *NewLData;
extern char *PrevLevelData;

void HubSelectLevelFromEvent(void) {
    if (FreePlay == 0 && (*(char **)&NewLData)[0x107] != -1 &&
        *((*(char **)&ADataList) + (*(char **)&NewLData)[0x107] * 0x828 + 0xd7) == 0 && (*(char **)&NewLData)[0x106] != -1 &&
        *(i32 *)((*(char **)&EDataList) + (*(char **)&NewLData)[0x106] * 0x20 + 0x68) != 0) {
        PrevLevelData = (*(char **)&NewLData);
        (*(char **)&NewLData) = (*(char **)&LDataList) +
                                *(i16 *)(*(char **)((*(char **)&EDataList) + (*(char **)&NewLData)[0x106] * 0x20 + 0x68) + 0x60) * 0x510;
    }
}
