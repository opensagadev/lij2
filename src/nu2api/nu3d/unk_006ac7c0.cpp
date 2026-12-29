// from lij1 nu2api/nu3d/nurndrstat_android_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct numtx_s;
extern "C" void *NuAllocUntracked(int size, const char *file, int line);
void NuRndrResetStreamBuffer(void);
extern VARIPTR g_stream_b1bf68;
extern VARIPTR lij1_var_29d214c;
extern i32 g_stream_29dcc54;
extern i32 g_stream_29dcc58;

void NuRndrStreamInit(i32 size, VARIPTR *buffer) {
    if (buffer == NULL) {
        g_stream_b1bf68.void_ptr = NuAllocUntracked(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nustream.cpp", 0x78);
        lij1_var_29d214c.void_ptr = NuAllocUntracked(size, "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\nustream.cpp", 0x79);
    } else {
        g_stream_b1bf68.addr = (buffer->addr + 31) & ~31u;
        buffer->addr = (g_stream_b1bf68.addr + size + 31) & ~31u;
        lij1_var_29d214c.addr = buffer->addr;
        buffer->addr += size;
    }
    g_stream_29dcc54 = size;
    g_stream_29dcc58 = 0;
    memset(g_stream_b1bf68.void_ptr, 0, size);
    memset(lij1_var_29d214c.void_ptr, 0, size);
    NuRndrResetStreamBuffer();
}
