// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuvec_s;
struct AISYS_s;

struct AISYS_s {
    u8 pad00[0x248];
};

typedef struct AIPATH {
    u8 pad00[0xa8];
} AIPATH;

struct AIPathInfoW {
    struct AIPATH *path; // 0x0
    u8 pad04[0x18];
};

void FUN_00693840(AISYS_s *system, NUVEC *position, AIPathInfoW *info, AIPATH *path, i32 checks, i32 search_all_paths,
                  f32 *nearest_distance_squared);

struct __declspec(align(16)) BugPitFrP {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrP &operator=(const BugPitFrP &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrP operator*(const BugPitFrP &a, f32 s) {
    BugPitFrP r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

void FUN_006a1600(AISYS_s *system, NUVEC *position, AIPathInfoW *info, AIPATH *path, i32 checks) {
    FUN_00693840(system, position, info, path, checks, 0, 0);
}
