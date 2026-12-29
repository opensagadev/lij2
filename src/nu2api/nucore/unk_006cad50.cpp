// from lb1 nu2api/nucore/numem_unk.cpp

#include "../numath/nuinline_unk.h"
void *NuFilePakLoadKeyPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len, i32 pre_pad);

void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0, 0);
}

void *NuFilePakLoadKey(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, unsigned char *key, u32 key_len) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, key, key_len, 0);
}

void *NuFilePakLoadPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment, i32 pre_pad) {
    return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0, pre_pad);
}
