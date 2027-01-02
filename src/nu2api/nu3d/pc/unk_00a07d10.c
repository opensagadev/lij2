// from lsw2 nu2api/nu3d/pc/nurndr.c

#include "../../../nu2api/nucore/common.h"
#include <string.h>
typedef struct numtx_s NUMTX;
void NuRndrResetStreams(void);
extern int nurndr_nstreams;

typedef struct nurndr_streamrec_s {
    int count;
    float unknown_04[8];

    struct {
        int slot;
        int value;
    } ent[10];

    int pad_74[2];
    float w[10][4];
    NUMTX *mtx[10];
} NURNDR_STREAMREC;

extern int nurndr_slot_tags[8];
extern NURNDR_STREAMREC *nurndr_slot_recs[8];

void NuRndrResetStreams(void) {
    int i;

    nurndr_nstreams = 0;
    for (i = 0; i < 8; i++) {
        nurndr_slot_recs[i] = NULL;
        nurndr_slot_tags[i] = 0;
    }
}
