// from lij1 nu2api/nu3d/nutexanm_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutexanm_gen.cpp"
extern "C" void *NuAllocUntracked(int size, const char *file, int line);

struct NuTexAnm {
    int f0; // 0x0
    int f4; // 0x4
    u8 pad08[0x80];
    int f88; // 0x88
    u8 pad8c[0x40];
    int fcc;   // 0xcc
    int fd0;   // 0xd0
    int fd4;   // 0xd4
    int fd8;   // 0xd8
    int fdc;   // 0xdc
    int fe0;   // 0xe0
    int fe4;   // 0xe4
    int flags; // 0xe8
};

NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4) {
    NuTexAnm *anm;
    if (heap != NULL) {
        *heap = (*heap + 3) & ~3u;
        anm = (NuTexAnm *)*heap;
        *heap += sizeof(NuTexAnm);
    } else {
        anm = (NuTexAnm *)NuAllocUntracked(sizeof(NuTexAnm), ORIGINAL_FILE, 564);
    }
    if (anm != NULL) {
        anm->f0 = p4;
        anm->f4 = 0;
        anm->f88 = 0;
        anm->fcc = 0;
        anm->fd0 = 0;
        anm->fd4 = 0;
        anm->fd8 = 0;
        anm->fdc = p2;
        anm->fe0 = p3;
        anm->fe4 = 0;
        if (heap != NULL) {
            anm->flags &= ~1u;
        } else {
            anm->flags |= 1;
        }
    }
    return anm;
}
