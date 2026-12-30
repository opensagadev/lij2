// from lb1 batman/unk_0067a810.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

struct numtl_s;

class DynamicMaterialManager {
  public:
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static u32 StringToHash(char const *str);
    static i32 IsDynamicMaterial(numtl_s *mtl);
    numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

    static DynamicMaterialManager m_oSingleton;

    numtl_s *mtls[0x20]; // 0x000
    u32 b[0x40];         // 0x080
    u32 c[0x40];         // 0x180
};

typedef struct numtlattrib_s {
    union {
        struct {
            u32 alpha_mode : 4; // bit 0
            u32 filter_mode : 2;
            u32 mip_mode : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2; // bit 14
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 13;
        };

        u32 word;
    };

    u8 pad04[0x4];
} NUMTLATTRIB;

typedef struct numtl_s {
    // size 0x2c4
    union {
        u16 flags;

        struct {
            i16 in_use : 1;
            i16 flag_02 : 1;
            i16 flag_04 : 1;
            i16 flag_08 : 1;
            i16 sort_layer : 8; // major display sort key
        };
    }; // 0x000

    u8 pad02[0x3e];
    NUMTLATTRIB attribs; // 0x40
    u8 pad48[0x460];
    f32 diffuse_r; // 0x4a8
    f32 diffuse_g; // 0x4ac
    f32 diffuse_b; // 0x4b0
    u8 pad4b4[0x14];
    i16 tex_id; // 0x4c8
    u8 pad4ca[0x24e];
} NUMTL;

numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);

numtl_s *DynamicMaterialManager::GetMaterial(char const *a, char const *b, i32 plane) {
    u32 hash_b = 1;
    u32 hash_a = 1;
    if (a != 0 && b != 0) {
        hash_b = StringToHash(b);
        hash_a = StringToHash(a);
    }
    i32 free_slot = 0x20;
    for (i32 i = 0; i < 0x20; i++) {
        numtl_s *m = mtls[i];
        if (m == 0) {
            if (free_slot == 0x20) {
                free_slot = i;
            }
        } else if (m->sort_layer == plane) {
            for (i32 j = 0; j < 2; j++) {
                if (c[i * 2 + j] == hash_b && this->b[i * 2 + j] == hash_a) {
                    return mtls[i];
                }
            }
            if (c[i * 2] != 1 && hash_b != 1 && c[i * 2] != hash_b && c[i * 2 + 1] <= 0) {
                c[i * 2 + 1] = hash_b;
                this->b[i * 2 + 1] = hash_a;
                return mtls[i];
            }
        }
    }
    if (free_slot >= 0x20) {
        return 0;
    }
    numtl_s *m = NuMtlCreateEx3D(1, plane);
    mtls[free_slot] = m;
    mtls[free_slot]->diffuse_r = 0.0f;
    mtls[free_slot]->diffuse_g = 0.0f;
    mtls[free_slot]->diffuse_b = 0.0f;
    mtls[free_slot]->attribs.word &= 0xffff3fff;
    mtls[free_slot]->attribs.word = (mtls[free_slot]->attribs.word & 0xfffffff1) | 1;
    mtls[free_slot]->attribs.word = (mtls[free_slot]->attribs.word & 0xffffffef) | 0x20;
    mtls[free_slot]->tex_id = 0;
    NuMtlUpdate(mtls[free_slot]);
    c[free_slot * 2] = hash_b;
    this->b[free_slot * 2] = hash_a;
    return mtls[free_slot];
}
