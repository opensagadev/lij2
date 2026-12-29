// from lij1 gameapi/unk_00581890.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <float.h>
struct nulsthdr_s;
struct nulnkhdr_s;
extern struct nulsthdr_s *rtl_dynamic_pool;

struct nulstnode_s *NuLstGetByIdx(struct nulst_s *, int);
typedef struct nulnkhdr_s *(*NuLstGetByIdx_fn)(struct nulsthdr_s *list, int index);

int rtlDynamicAlloc(void);

typedef struct RTL_LIGHT {
    u8 pad00[0x68];
    u16 user_id; // 0x68
    u8 pad6a[0x22];
    u8 pad_8c[0x44];
} RTL_LIGHT;

struct RtlDirectionEntry;
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id);

i32 rtlDynamicAllocTemplate(char *set, i32 user_id) {
    i32 template_id;
    i32 id;
    RTL_LIGHT *light;
    template_id = rtlFindByUserId((RtlDirectionEntry *)set, user_id);
    if (template_id >= 0) {
        id = rtlDynamicAlloc();
        if (id >= 0) {
            light = (RTL_LIGHT *)((NuLstGetByIdx_fn)NuLstGetByIdx)(rtl_dynamic_pool, id);
            *light = ((RTL_LIGHT *)(set + 4))[template_id];
            return id;
        }
    }
    return -1;
}

typedef struct nulnkhdr_s {
    u8 pad00[0xc];
    u16 id; // 0xc
    u8 pad0e[0x2];
} NULNKHDR;

struct nulsthdr_s {
    u8 pad00[0x20];
};

typedef struct nulsthdr_s NULSTHDR;

struct RtlDirectionEntry {
    u8 pad00[0x6c];
    u16 user_id; // 0x6c
    u8 pad6e[0x1e];
};
