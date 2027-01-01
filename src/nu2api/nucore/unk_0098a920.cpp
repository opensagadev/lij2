// from lij1 nu2api/nucore/unk_006a9af0.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>

void NuFileEndianSwap32(void *value) {
    unsigned char *value_ptr;
    unsigned int swapped;
    unsigned char *swap_ptr;

    value_ptr = (unsigned char *)value;
    swap_ptr = (unsigned char *)&swapped;
    swap_ptr[0] = value_ptr[3];
    swap_ptr[1] = value_ptr[2];
    swap_ptr[2] = value_ptr[1];
    swap_ptr[3] = value_ptr[0];
    *((unsigned int *)value) = swapped;
}
