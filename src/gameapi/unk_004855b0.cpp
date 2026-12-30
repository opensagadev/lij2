// from lb1 batman/unk_004395a0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct CHARACTERMODEL_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct TERRSURFACE_s {
    u8 pad00[0x14];
    u32 flags; // 0x14
    u8 pad18[0x4];
};

int qrand(void);
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct TERRSURFACE_s;
extern TERRSURFACE_s LayerTypes[17];
extern f32 FRAMETIME;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

void FUN_004855b0(char *obj) {
    char *world = (char *)WorldInfo_CurrentlyActive();
    if (*(i8 *)(obj + 0x6e) != 0 || *(i16 *)(obj + 0x854) == 0x2b) {
        return;
    }
    i8 c = *(i8 *)(obj + 0x2185);
    if (c != -1 && (LayerTypes[c].flags & 1) != 0) {
        return;
    }
    if (*(f32 *)(obj + 0x215c) == 2000000.0 || c != 4 || !(*(f32 *)(obj + 0x24) < *(f32 *)(obj + 0x2160))) {
        return;
    }
    nuvec_s pos;
    f32 amount = *(f32 *)(obj + 0x50);
    f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50), 0xf6);
    f32 zero = 0.0f;
    if (speed <= zero) {
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) * 0.5;
    }
    f32 top = *(f32 *)(obj + 0x2160);
    if (*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c) == -1) {
        return;
    }
    if (!(speed <= zero)) {
        f32 scale = 1.0f;
        f32 rate = (amount / speed) * 50.0;
        if (rate < zero) {
            rate = zero;
        }
        rate *= scale;
        if (2000000.0 != top) {
            pos.x = *(f32 *)(obj + 0x14);
            pos.y = *(f32 *)(obj + 0x2160);
            pos.z = *(f32 *)(obj + 0x1c);
            AddVariableShotDebrisEffectTimed1(*(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x71c), (nuvec_s *)&pos,
                                              (i32)rate, FRAMETIME, 0, 0, 0);
            return;
        }
        nuvec_s a;
        nuvec_s b;
        a.x = *(f32 *)(obj + 0x14);
        a.y = *(f32 *)(obj + 0x215c);
        a.z = *(f32 *)(obj + 0x1c);
        if (*(f32 *)(obj + 0x2158) != 2000000.0) {
            b.x = *(f32 *)(obj + 0x1ffc);
            b.y = *(f32 *)(obj + 0x2158);
            b.z = *(f32 *)(obj + 0x2004);
        } else {
            b = a;
        }
        i32 n = ParticlesPerSecond(rate, FRAMETIME);
        if (n > 0) {
            f64 dx = a.x - b.x;
            f64 dz = a.z - b.z;
            do {
                f32 r = qrand() * (f64)(1.0f / 65535.0f);
                pos.x = dx * r + b.x;
                if (top == 2000000.0) {
                    pos.y = b.y + r * (a.y - b.y);
                } else {
                    pos.y = top;
                }
                pos.z = dz * r + b.z;
                AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c), (nuvec_s *)&pos, 1, 0, 0);
                n--;
            } while (n > 0);
        }
    }
}
