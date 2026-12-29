// from lb1 nu2api/nucore/nupad_gen.cpp

#include "../nu3d/shader_alloc_unk.h"

void VirtualStackAllocator::TakeFrom(VirtualStackAllocator &parent, u32 size) {
    int align = (i32)size < 0x10 ? size : 0x10;
    int start = ((int)parent.cursor + align - 1) & ~(align - 1);
    parent.cursor = (u8 *)(start + size);
    setExternalMemoryPool((void *)start, size);
}
