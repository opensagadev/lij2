// from lb1 nu2api/nucore/nucore_includes.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern "C" void *NuAllocUntracked(int size, const char *file, int line);
extern "C" void NuFree(void *ptr, const char *file, int line);
struct NuFileAddress;

struct NuFileAddress {
    u8 pad00[0x10];
};

extern int pos_count;
extern int ref_count;
extern int MAX_FILE_ADDRESS;
extern NuFileAddress *addr_ref;
extern NuFileAddress *addr_pos;

void NuFileInitAddress(int count) {
    if (count != MAX_FILE_ADDRESS) {
        if (addr_ref != NULL) {
            NuFree(addr_ref, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xc5e);
        }
        if (addr_pos != NULL) {
            NuFree(addr_pos, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xc5f);
        }
        MAX_FILE_ADDRESS = count;
        addr_ref = (NuFileAddress *)NuAllocUntracked(count * 16, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xc63);
        addr_pos = (NuFileAddress *)NuAllocUntracked(MAX_FILE_ADDRESS * 16, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xc64);
    }
    ref_count = 0;
    pos_count = 0;
}
