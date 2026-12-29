// from lij1 legoapi/areas.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
struct area_data_s;
extern "C" i32 AreaFromMiniKitID(i32);
extern struct AREADATA_s ADataList[];
extern i32 AREACOUNT;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct area_data_s {
    u8 pad00[0x60];
    i16 levels[12]; // 0x60
    u8 pad78[0x4];
    u16 flags; // 0x7c
    u8 pad7e[0x2];
    u8 index;       // 0x80
    u8 level_count; // 0x81
    u8 pad82[0x9];
    i8 area_index; // 0x8b
    u8 pad8c[0x48];
    i16 minikit_id; // 0xd4
    u8 padd6[0x1e];
} AREA_DATA;

i32 AreaFromMiniKitID(i32 id) {
    i32 index;
    for (index = 0; index < AREACOUNT; ++index) {
        if ((*(struct area_data_s **)&ADataList)[index].minikit_id == id) {
            return index;
        }
    }
    return -1;
}
