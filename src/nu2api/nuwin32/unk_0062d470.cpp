// from lsw2 nu2api/nuwin32/nvcpl.cpp

#include "../../nu2api/nucore/common.h"
#include <windows.h>

struct PC_NV_DRIVER_INFO {
    int bus_mode; /* +0x00: 1 PCI, 4 AGP, 8 PCI Express */                                              // 0x0
    int bus_transfer_rate; /* +0x04 */                                                                  // 0x4
    int agp_memory_size; /* +0x08: bytes */                                                             // 0x8
    int video_memory_size; /* +0x0c: MBytes */                                                          // 0xc
    int aa_mode; /* +0x10: 0 off, 1 2X, 2 Quincunx, 3 4X, 4 4X 9T, 5 4X skewed, 6 6XS, 7 8XS, 8 16XS */ // 0x10
    int frames_buffered; /* +0x14 */                                                                    // 0x14
    LONG gpu_count; /* +0x18 */                                                                         // 0x18
    LONG sli_gpu_count; /* +0x1c */                                                                     // 0x1c
    unsigned int sli_flags;                                                                             // 0x20
};

extern "C" void NvCplQuery(HMODULE module, PC_NV_DRIVER_INFO *info);
typedef int(__cdecl *NVCPLGETDATAINT)(unsigned int index, int *value);
typedef int(__cdecl *NVCPLSETDATAINT)(unsigned int index, int value);

extern "C" void NvCplQuery(HMODULE module, PC_NV_DRIVER_INFO *info) {
    unsigned int j;
    int sliGpus;
    int gpus;
    int framesPtr;
    int aaMo;
    int videoMemory;
    int agpM;
    int busRate;
    int bus;
    NVCPLSETDATAINT set;
    int values;
    NVCPLGETDATAINT get;

    info->bus_mode = -1;

    get = (NVCPLGETDATAINT)GetProcAddress(module, "NvCplGetDataInt");

    set = (NVCPLSETDATAINT)GetProcAddress(module, "NvCplSetDataInt");
    if (get == NULL || set == NULL) {
        info->bus_mode = -1;
        return;
    }
    if (get(1, &values)) {
        info->bus_mode = values;
        bus = values;
    } else {
        info->bus_mode = -1;
        bus = -1;
    }
    if (get(3, &values)) {
        info->bus_transfer_rate = values;
        busRate = values;
    } else {
        info->bus_transfer_rate = -1;
        busRate = -1;
    }
    if (get(5, &values)) {
        info->agp_memory_size = values;
        agpM = values;
    } else {
        info->agp_memory_size = -1;
        agpM = -1;
    }
    if (get(2, &values)) {
        info->video_memory_size = values;
        videoMemory = values;
    } else {
        info->video_memory_size = -1;
        videoMemory = -1;
    }
    if (get(4, &values)) {
        info->aa_mode = values;
        aaMo = values;
    } else {
        info->aa_mode = -1;
        aaMo = -1;
    }
    if (get(6, &values)) {
        info->frames_buffered = values;
        framesPtr = values;
    } else {
        info->frames_buffered = -1;
        framesPtr = -1;
    }
    if (get(7, &values)) {
        info->gpu_count = values;
        gpus = values;
    } else {
        info->gpu_count = 0;
        gpus = 0;
    }
    if (get(8, &values)) {
        info->sli_gpu_count = values;
        sliGpus = values;
    } else {
        info->sli_gpu_count = 0;
        sliGpus = 0;
    }
    if (get(9, &values)) {
        info->sli_flags = values;
        j = values;
    } else {
        info->sli_flags = 0;
        j = 0;
    }
}
