// from lb1 nu2api/nu3d/numtl_unk.cpp

#include "nu3d_types.h"
#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
    NUVEC4 translation;     // 0x00
    NUVEC4 rotation;        // 0x10
    NUVEC4 scale;           // 0x20
} ANI3_JOINT;

extern ANI3_BUFFER *globalbuffer;
extern i32 MaxAnimJoints;
void buildBitCountTable(void);

// from saga-pc nu2api/nu3d_includes.cpp
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
    ANI3_BUFFER *header;
    buildBitCountTable();
    MaxAnimJoints = max_joints;

    header = (ANI3_BUFFER *)((buffer->addr + 15u) & ~15u);
    buffer->addr = ((buffer->addr + 15u) & ~15u) + sizeof(ANI3_BUFFER);
    header->joints = (ANI3_JOINT *)((buffer->addr + 15u) & ~15u);
    buffer->addr = ((buffer->addr + 15u) & ~15u) + (u32)max_joints * sizeof(ANI3_JOINT);
    header->joint_flags = buffer->u8_ptr;
    buffer->addr += (u32)max_joints;
    header->max_joints = (i16)max_joints;
    header->joint_count = 0;
    globalbuffer = header;
}
