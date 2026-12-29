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
extern struct AREADATA_s ADataList[];
typedef struct area_supercounter_s AREA_SUPERCOUNTER;
extern "C" void SuperCounters_Reset(i32 area_index);

struct area_supercounter_s {
    u8 pad00[0x8fe];
    u16 collected_count; // 0x8fe
    u8 pad900[0x8];
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct area_supercounter_s;

typedef struct area_data_s {
    u8 pad00[0x80];
    u8 index; // 0x80
    u8 pad81[0x4a];
    u8 super_counter_count;                     // 0xcb
    struct area_supercounter_s *super_counters; // 0xcc
    u8 padd0[0x3];
    i8 area_index; // 0xd3
    u8 padd4[0x754];
} AREA_DATA;

void SuperCounters_Reset(i32 area_index) {
    if (area_index != -1) {
        i32 index;

        if ((*(struct area_data_s **)&ADataList)[area_index].super_counters != NULL) {
            for (index = 0; index < (*(struct area_data_s **)&ADataList)[area_index].super_counter_count; ++index) {
                (*(struct area_data_s **)&ADataList)[area_index].super_counters[index].collected_count = 0;
            }
        }
    }
}
