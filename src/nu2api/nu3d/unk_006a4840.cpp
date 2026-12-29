// from lij1 nu2api/nu3d/nuinstsurfgeom_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct GeomStrip;
struct RelHolder;

struct NuInstSurfGeom {
    static i32 Destroy();
    u8 pad00;
};

#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nuinstsurfgeom_gen.cpp"
extern "C" void NuFree(void *ptr, const char *file, int line);
extern i32 g_unk00fd64cc;
extern i32 g_unk00fd64e0;
extern void *g_unk00fd64e4;
extern struct PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk00fd64ec;
extern void *g_unk00fd64f0;
i32 FUN_00694280(void);

struct InstSurfEntry44 {
    void *key; // 0x0
    u8 pad04[0x4];
    i32 x8;    // 0x8
    void *xc;  // 0xc
    void *x10; // 0x10
    void *x14; // 0x14
    u8 pad18[0xc];
    i32 x24; // 0x24
    u8 pad28[0x44];
    i32 x4; // 0x6c
    u8 pad70[0x4];
};

extern i32 g_unk00fd64d4;
extern InstSurfEntry44 *g_unk00fd64d8;
struct RelHolder;
i32 FUN_005e8d90(RelHolder *h);
extern "C" void *NuAllocUntracked(int size, const char *file, int line);

struct IsgMesh {
    u8 pad00[0x4];
    u32 element_count; // 0x4
    u8 pad08[0x70];
};

struct IsgSurf {
    u8 pad00[0x4];
    i32 record_count; // 0x4
    u8 pad08[0x14];
};

struct IsgKey {
    u32 kind;           // 0x0
    u32 record_count;   // 0x4
    u32 skin_ref_count; // 0x8
    IsgMesh *records;   // 0xc
    IsgSurf *skin_refs; // 0x10
};

struct GeomStrip;
i32 PcGeometryBackendAvailable(void);
i32 FUN_00676c80(GeomStrip *g, i32 count);
extern i32 g_unk00fd64dc;
extern i32 g_unk00fd64e8;

i32 NuInstSurfGeom_Add(IsgKey *format) {
    if (!PcGeometryBackendAvailable()) {
        return 0;
    }
    if (format == NULL) {
        return 0;
    }
    if (format->kind != 2) {
        return 0;
    }
    if (format->record_count == 0) {
        return 0;
    }
    g_unk00fd64cc = FUN_00694280();
    if (g_unk00fd64cc == 0) {
        return 0;
    }
    u32 total = 0;
    for (u32 i = 0; i < format->record_count; i++) {
        total += format->records[i].element_count;
    }
    i32 count = total;
    if (count == 0) {
        return 0;
    }

    InstSurfEntry44 *old = g_unk00fd64d8;
    g_unk00fd64d8 = (InstSurfEntry44 *)NuAllocUntracked((g_unk00fd64d4 + 1) * sizeof(InstSurfEntry44), ORIGINAL_FILE, 0xbc);
    for (i32 i = 0; i < g_unk00fd64d4; i++) {
        g_unk00fd64d8[i] = old[i];
    }
    if (old != NULL) {
        NuFree(old, ORIGINAL_FILE, 0xc1);
    }
    g_unk00fd64d4++;
    InstSurfEntry44 *record = &g_unk00fd64d8[g_unk00fd64d4 - 1];
    record->key = format;
    record->x4 = count;
    record->x24 = 0;
    record->x8 = 0;
    record->x14 = 0;
    record->xc = 0;
    record->x10 = 0;
    if (!FUN_00676c80((GeomStrip *)record, count)) {
        return 0;
    }
    void *items = NuAllocUntracked(count * 12 + 0x10, ORIGINAL_FILE, 0xd3);
    record->x10 = items;
    record->xc = (char *)items - (i32)items % 16 + 16;
    for (i32 i = 0; i < count; i++) {
        *(i32 *)((char *)record->xc + i * 12) = i;
    }

    i32 maximum = 0;
    for (u32 i = 0; i < format->skin_ref_count; i++) {
        if (format->skin_refs[i].record_count > maximum) {
            maximum = format->skin_refs[i].record_count;
        }
    }
    if (g_unk00fd64dc < maximum || g_unk00fd64e0 == 0) {
        g_unk00fd64dc = maximum;
        g_unk00fd64e4 = NuAllocUntracked((maximum + 2) * 64, ORIGINAL_FILE, 0xe0);
        g_unk00fd64e0 = ((i32)g_unk00fd64e4 + 0x7f) & 0xffffff00;
        if (g_unk00fd64e0 == 0) {
            g_unk00fd64dc = -1;
        }
    }
    if (g_unk00fd64e8 <= count || (*(i32 *)&g_nuInstSurfGeomUnk00fd64ec) == 0) {
        if (g_unk00fd64f0 != NULL) {
            NuFree(g_unk00fd64f0, ORIGINAL_FILE, 0xed);
        }
        g_unk00fd64e8 = count;
        g_unk00fd64f0 = NuAllocUntracked(count * 0x50 + 0x80, ORIGINAL_FILE, 0xf1);
        (*(i32 *)&g_nuInstSurfGeomUnk00fd64ec) = ((i32)g_unk00fd64f0 + 0x7f) & 0xffffff00;
        if ((*(i32 *)&g_nuInstSurfGeomUnk00fd64ec) == 0) {
            g_unk00fd64e8 = -1;
        }
    }
    return 1;
}

i32 FUN_006a4a80(void *key) {
    for (i32 i = 0; i < g_unk00fd64d4; i++) {
        if (key == g_unk00fd64d8[i].key) {
            FUN_005e8d90((RelHolder *)&g_unk00fd64d8[i]);
            if (g_unk00fd64d4 == 1) {
                NuFree(g_unk00fd64d8, ORIGINAL_FILE, 0x10b);
                g_unk00fd64d8 = NULL;
                g_unk00fd64d4 = 0;
            } else {
                InstSurfEntry44 *old = g_unk00fd64d8;
                g_unk00fd64d8 = (InstSurfEntry44 *)NuAllocUntracked((g_unk00fd64d4 - 1) * sizeof(InstSurfEntry44), ORIGINAL_FILE, 0x113);
                i32 n = 0;
                for (i32 j = 0; j < g_unk00fd64d4; j++) {
                    if (key != old[j].key) {
                        g_unk00fd64d8[n++] = old[j];
                    }
                }
                if (old != NULL) {
                    if (old->x10 != NULL) {
                        NuFree(old->x10, ORIGINAL_FILE, 0x124);
                    }
                    if (old->x14 != NULL) {
                        NuFree(old->x14, ORIGINAL_FILE, 0x126);
                    }
                    NuFree(old, ORIGINAL_FILE, 0x128);
                }
                g_unk00fd64d4--;
                return 1;
            }
        }
    }
    if (g_unk00fd64d4 == 0) {
        NuInstSurfGeom::Destroy();
    }
    return 0;
}
