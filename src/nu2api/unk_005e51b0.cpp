// from lb1 nu2api/nuvp_unk.cpp

#include "nu2api_types.h"
#include <stddef.h>

struct NUWIND {
    i32 texture_ids[8];  // 0x00
    i32 texture_ids2[8]; // 0x20
    u8 unk40[0x48 - 0x40];
    i32 current; // 0x48
    f32 unk4c;   // 0x4c
    f32 unk50;   // 0x50
    u8 unk54[0x58 - 0x54];
    f32 unk58; // 0x58
    u8 unk5c[0x64 - 0x5c];
    f32 unk64; // 0x64
    f32 unk68; // 0x68
    f32 unk6c; // 0x6c
    f32 unk70; // 0x70
    f32 unk74; // 0x74
};

struct Unk71f0e0 {
    i32 a[8];
    i32 b[8];
    i32 f40;
    i32 f44;
    i32 f48;
    f32 f4c;
    f32 f50;
    f32 f54, f58, f5c, f60;
    f32 f64;
    f32 f68;
    f32 f6c;
    f32 f70;
    f32 f74;
};

void FUN_005e51b0(Unk71f0e0 *p) {
    if (p) {
        for (i32 i = 0; i < 8; i++) {
            p->a[i] = -1;
            p->b[i] = -1;
        }
        p->f4c = 1.0f;
        p->f40 = 0;
        p->f50 = 10.0f;
        p->f44 = 0;
        p->f48 = -1;
        p->f54 = 0.0f;
        p->f58 = 0.0f;
        p->f5c = 0.0f;
        p->f60 = 0.0f;
        p->f64 = 7.5f;
        p->f68 = 5.0f;
        p->f6c = 0.5f;
        p->f70 = 0.2f;
        p->f74 = 0.5f;
    }
}

// from lij1 nu2api/nuvp_unk.cpp

struct NUWINDLb1 {
    i32 texture_ids[8]; // 0x0
    u8 pad20[0x28];
    i32 current; // 0x48
    u8 pad4c[0x2c];
};

extern NUWINDLb1 *g_unk01049870;

extern "C" void NuWindSetCurrent(NUWINDLb1 *wind, u32 index) {
    if (wind == NULL || index >= 8) {
        g_unk01049870 = NULL;
    } else if (wind->texture_ids[index] >= 0) {
        wind->current = index;
        g_unk01049870 = wind;
    }
}

void FUN_005e5270(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 1.0f) {
            wind->unk4c = value;
        } else {
            wind->unk4c = 1.0f;
        }
    }
}

void FUN_005e52a0(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 0.0f) {
            wind->unk50 = value;
        } else {
            wind->unk50 = 0.0f;
        }
    }
}

void FUN_005e52d0(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 0.0f) {
            wind->unk58 = value;
        } else {
            wind->unk58 = 0.0f;
        }
    }
}

void FUN_005e5300(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 0.0f) {
            wind->unk64 = value;
        } else {
            wind->unk64 = 0.0f;
        }
    }
}

void FUN_005e5330(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value > 1.0f) {
            wind->unk68 = value;
        } else {
            wind->unk68 = 1.0f;
        }
    }
}

void FUN_005e5360(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 0.0f && value < 1.0f) {
            wind->unk6c = value;
        } else {
            wind->unk6c = 1.0f;
        }
    }
}

void FUN_005e5390(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 0.0f && value < 1.0f) {
            wind->unk70 = value;
        } else {
            wind->unk70 = 1.0f;
        }
    }
}

void FUN_005e53c0(NUWIND *wind, f32 value) {
    if (wind != NULL) {
        if (value >= 0.0f && value < 1.0f) {
            wind->unk74 = value;
        } else {
            wind->unk74 = 1.0f;
        }
    }
}

i32 FUN_005e53f0(NUWIND *wind) {
    if (wind != NULL && wind->current >= 0) {
        return wind->texture_ids[wind->current];
    }
    return -1;
}

i32 FUN_005e5410(NUWIND *wind) {
    if (wind != NULL && wind->current >= 0) {
        return wind->texture_ids2[wind->current];
    }
    return -1;
}
