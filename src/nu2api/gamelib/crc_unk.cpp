// from lb1 nu2api/gamelib/crc_unk.cpp

#include "crc_unk.h"
#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"
#include <string.h>
// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);

static void NuMtxRotateXInline(f32 *m, i32 a);

static void NuMtxRotateYInline(f32 *m, i32 a);

static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);

static f32 NuFdiv(f32 a, f32 b);

static f32 NuFsign(f32 f);

static f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle);

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "../nucore/numem.h"
extern "C" {

    i32 g_crc_initialised;
    u32 *g_crc_table;

    //@KEEP
    u32 CRC_Process(const void *data, u32 size) {
        u32 crc = 0;
        u32 i;

        for (i = 0; i < size; i++) {
            crc = (crc << 8) ^ g_crc_table[((const u8 *)data)[i] ^ (crc >> 24)];
        }
        return crc;
    }

    //@KEEP
    // from saga-pc gameapi/gameliball.cpp
    u32 CRC_ProcessString(const char *str) {
        u32 reg = 0;
        u32 top;

        while (*str != '\0') {
            top = (reg >> 24) ^ *str++;
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    //@KEEP
    // from saga-pc gameapi/gameliball.cpp
    u32 CRC_ProcessStringN(const char *str, u32 size) {
        u32 reg = 0;
        u32 i;
        u32 top;

        i = 0;
        while (str[i] != '\0' && i < size) {
            top = (reg >> 24) ^ str[i++];
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    //@KEEP
    // from saga-pc gameapi/gameliball.cpp (SfxNameHash there)
    u32 CRC_ProcessStringIgnoreCase(const char *str) {
        u32 reg = 0;
        u32 i = 0;
        u32 top;
        char c;

        while (str[i] != '\0') {
            top = reg >> 24;
            c = str[i++];
            if (c >= 'a' && c <= 'z') {
                c -= 'a' - 'A';
            }
            top ^= c;
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    //@KEEP
    // from saga-pc gameapi/gameliball.cpp (SfxNameHashN there)
    u32 CRC_ProcessStringNIgnoreCase(const char *str, u32 size) {
        u32 reg = 0;
        u32 i = 0;
        u32 top;
        char c;

        while (str[i] != '\0' && i < size) {
            top = reg >> 24;
            c = str[i++];
            if (c >= 'a' && c <= 'z') {
                c -= 'a' - 'A';
            }
            top ^= c;
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    // Keeps the header-static copies above alive until their real callers are
    // matched.
    void Unk_InlineUser_crc_unk(f32 *v, f32 a, i32 i) {
        v[0] = NuSinApprox(i);
        v[1] = NuCosApprox(i);
        v[2] = NuFabs(a);
        v[3] = NuFdiv(a, v[4]);
        v[5] = NuFsign(a);
        NuVec4Set(v, a, a, a, a);
    }

    // Keeps the header-static copies above alive until their real callers are
    // matched.
    void Unk_InlineUser_2_crc_unk(f32 *v, f32 a, i32 i) {
        NuMtxCopyInline(v + 32, v + 16);
        NuMtxRotateYInline(v + 16, i);
    }

    // Keeps the header-static copies above alive.
    void Unk_InlineUser_Hs_00558020(f32 *v, i32 i) {
        NuMtxRotateXInline(v + 16, i);
        NuMtxRotateZInline(v + 16, i);
    }

#include "../nucore/common.h"

    // TCS layout, from saga-pc legoapi/render/core/gameliball.h
    typedef struct SFX_GROUP { // size 0x8
        i16 first_sample;      // 0x0
        i16 sample_count;      // 0x2
        i16 cursor;            // 0x4
        i16 unknown_0006;      // 0x6
    } SFX_GROUP;

    extern u32 nusound_seed;

    extern i16 NuSound3GroupSampleIds[1200];

    extern SFX_GROUP NuSound3Groups[240];

    extern "C" u16 SfxBits[100];

    typedef struct SOUNDINFO_00558580 {
        char pad0[4];
        i32 sfx_id : 15;
        char pad1[0x38];
    } SOUNDINFO_00558580;

    struct NUSOUNDINFO;
    extern "C" NUSOUNDINFO *g_soundInfo;

    extern "C" u16 g_globalSfxBits[100];

    i32 g_numGroups;
    i32 g_lenGroupBuffer;

    typedef struct SOUNDINFO_00558c20 {
        char pad0[0x14];
        i16 group;
        char pad1[0x2a];
    } SOUNDINFO_00558c20;

} // extern "C"

// GenDebIndexImprovedRadial (0x0055c540, among the debris emitters of
// numusic/sfx_unk.cpp) calls this TU's NuASin and NuSinApprox.
#include "../numath/nuvec.h"

#include "../numusic/debris_types.h"
