// from lij1 gameapi/gizdig_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
struct BOLT_s;

typedef struct GAMEANIMOBJ_s {
    u8 pad00[0x24];
    void *object_data; // 0x24
} GAMEANIMOBJ;

typedef void (*GIZMOUPDATEFN)(void *world, void *data, f32 delta_time);
typedef i32 (*GIZMOBOLTHITPLATFN)(void *world, void *data, struct BOLT_s *bolt, u8 *hit_flags);
typedef void (*GIZMOPROGRESSFN)(void *world, void *data, void *progress);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);
extern "C" i16 EdFileReadShort(void);

void edgizdig_ReadAnimSetData(GAMEANIMOBJ_s *object, u8 version) {
    if (object == NULL) {
        return;
    }
    u32 fallback[0x33];
    u16 *data = (u16 *)object->object_data;
    if (data == NULL) {
        data = (u16 *)fallback;
    }
    data[0] = EdFileReadShort();
}
