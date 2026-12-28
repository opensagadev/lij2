// from lb1 batman/job_occlusion.cpp
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/vuvec_unk.h"

i32 Unk_0058fdb0(const char *name, i32 value);
u32 HashStringFNV(const char *s);
struct JobOccJob;
void JobOccRun(JobOccJob *job);

// The job's registration and its name hash (optimised, unlike the rest).
i32 g_unk029f82a4 = Unk_0058fdb0("job_occlusion", (i32)JobOccRun);
i32 g_unk029f557c = HashStringFNV("job_occlusion");

void JobOccVec4Mul(float *d, const float *a, const float *b) {
    d[0] = a[0] * b[0];
    d[1] = a[1] * b[1];
    d[2] = a[2] * b[2];
    d[3] = a[3] * b[3];
}

void JobOccVec4Copy(float *d, const float *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

void JobOccVec3Add(float *d, const float *a, const float *b) {
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

// Transform a 3-vector by a 4x4 matrix (16 floats, m[col*4+row]) into a
// 4-vector. FUNCTION: LEGOBATMAN 0x007174e0
void JobOccVec3TransformMtx(float *d, const float *v, const float *m) {
    d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
    d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
    d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
    d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

void JobOccVec3Transform(float *d, const float *v, const float *m) {
    d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
    d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
    d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
    d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

void JobOccVec3Scale(float *d, const float *a, float s) {
    d[0] = a[0] * s;
    d[1] = a[1] * s;
    d[2] = a[2] * s;
}

void JobOccVec3Sub(float *d, const float *a, const float *b) {
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

bool JobOccGetBit(unsigned int index, const unsigned char *bits) {
    unsigned int byteIndex = index >> 3;
    unsigned int bitIndex = index - (byteIndex << 3);
    bool result = (bits[byteIndex] >> bitIndex) & 1;
    return result;
}

int JobOccGet2Bits(const unsigned char *bits, unsigned int index);

struct nuvec_s;
void NuVecMax(nuvec_s *, nuvec_s *, nuvec_s *);
struct nuvec_s;
void NuVecMin(nuvec_s *, nuvec_s *, nuvec_s *);
void JobOccVec3TransformMtx(float *d, const float *v, const float *m);

// `mask` must be block-scoped: /Od places inner-block locals below the
// function-scope ones.
void JobOccSet2Bits(unsigned char *bits, unsigned int index, unsigned char value) {
    unsigned int byteIndex = index >> 2;
    unsigned int shift = (index & 3) << 1;
    {
        unsigned char mask = 3 << shift;
        bits[byteIndex] |= mask;
        bits[byteIndex] ^= mask;
    }
    bits[byteIndex] |= value << shift;
}

int JobOccGet2Bits(const unsigned char *bits, unsigned int index) {
    return (bits[index >> 2] >> ((index & 3) << 1)) & 3;
}

// True when the box [min, max] (xy in clip space, z >= 0) is not fully inside.
bool JobOccBoxOutsideClip(const float *max, const float *min) {
    bool result;
    if (!(min[0] < -1.0) && !(min[1] < -1.0) && !(min[2] < 0.0) && !(max[0] > 1.0) && !(max[1] > 1.0)) {
        result = false;
    } else {
        result = true;
    }
    return result;
}

bool JobOccUnk00717c60(const float *a, const float *b, const float *c, const float *d) {
    bool result;
    if (a[2] > d[2] && a[0] > c[0] && a[1] > c[0] && b[0] < d[0] && b[1] < d[1]) {
        result = true;
    } else {
        result = false;
    }
    return result;
}

struct __declspec(align(16)) NUVEC4 {
    float x, y, z, w;
    void SetXYZW(float nx, float ny, float nz, float nw);
    NUVEC4 operator-(const NUVEC4 &o) const;
};

void JobOccAlignedVec4Mul(JobOccVec *vec, const float *m);

struct JobOccVecHolder {
    float v[4];
    JobOccVec Mul(const float *other);
};

void JobOccProject(JobOccVec *vec, const float *m) {
    JobOccVec t;
    JobOccVec3TransformMtx(t.v, vec->v, m);
    vec->Set(t.v);
    *vec *= 1.0f / vec->v[3];
}

struct JobOccVecSet {
    float v[4];
};

// Unreferenced axis vectors and identity matrix from a header's statics.
Unk00404420 g_unk0104ed50(1.0f, 0.0f, 0.0f, 1.0f);
Unk00404420 g_unk02a119f0(0.0f, 1.0f, 0.0f, 1.0f);
Unk00404420 g_unk0104ecd0(0.0f, 0.0f, 1.0f, 1.0f);
Unk00404420 g_unk02a11a90(0.0f, 1.0f, 0.0f, 1.0f);
Unk00404420 g_unk0104ecf0(0.0f, -1.0f, 0.0f, 1.0f);
Unk00404420 g_unk0104ece0(0.0f, 0.0f, 0.0f, 1.0f);
Unk00404450 g_unk0104ed00(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

extern int g_jobOccCubeInitialised;
JobOccVec g_jobOccCube[8];
void JobOccInitCube();

// Same 16-byte aligned layout, no constructor (no ctor call in the original).
struct __declspec(align(16)) JobOccVecB {
    float v[4];
};

// Counts edges of a 4-vertex polygon crossed by the horizontal ray from p;
// 0 as soon as two are hit.
unsigned char JobOccPointInQuad(const float *p, JobOccVecB *quad) {
    unsigned int count = 0;
    unsigned int i;
    for (i = 0; i < 4; i++) {
        JobOccVecB *a = &quad[i];
        JobOccVecB *b = &quad[(i + 1) % 4];
        NUVEC4 d = *(NUVEC4 *)b - *(NUVEC4 *)a;
        float t = (p[1] - a->v[1]) / d.y;
        float x = t * d.x + a->v[0];
        if (t > 0.0 && t < 1.0 && x > p[0]) {
            count++;
        }
        if (count == 2) {
            return 0;
        }
    }
    return (unsigned char)count;
}

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

struct JobOccSrc {
    const JobOccVec *verts; // 0x0, 4 clip-space points per item
    int unk4;
    unsigned int *countPtr; // 0x8
};

struct VecMinView {
    float v[4];
    void Min(VecMinView *o);
    void Max(VecMinView *o);
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

unsigned char JobOccUnk00717860(const float *item, const float *m, void *buf, unsigned int count);

struct JobOccHeader {
    unsigned int unk0;
    unsigned char pad[4];
    unsigned int *countPtr;
};

struct JobOccList {
    unsigned char *items;
    unsigned int bits;
    int count;
};

struct JobOccJob {
    JobOccHeader *header;
    unsigned int *flags;
    JobOccList *list;
    int unk0c;
};

struct JobOccItem {
    unsigned char b[0x20];
};

void JobOccRun(JobOccJob *job);

void JobOccUnk007173d0(float *a, float *b, float *c) {
    NuVecMin((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

void JobOccUnk007173f0(float *a, float *b, float *c) {
    NuVecMax((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

void JobOccInitCube() {
    if (g_jobOccCubeInitialised == 0) {
        ((NUVEC4 *)&g_jobOccCube[0])->SetXYZW(1.0f, 1.0f, 1.0f, 1.0f);
        ((NUVEC4 *)&g_jobOccCube[1])->SetXYZW(1.0f, 1.0f, -1.0f, 1.0f);
        ((NUVEC4 *)&g_jobOccCube[2])->SetXYZW(-1.0f, 1.0f, -1.0f, 1.0f);
        ((NUVEC4 *)&g_jobOccCube[3])->SetXYZW(-1.0f, 1.0f, 1.0f, 1.0f);
        ((NUVEC4 *)&g_jobOccCube[4])->SetXYZW(-1.0f, -1.0f, 1.0f, 1.0f);
        ((NUVEC4 *)&g_jobOccCube[5])->SetXYZW(-1.0f, -1.0f, -1.0f, 1.0f);
        ((NUVEC4 *)&g_jobOccCube[6])->SetXYZW(1.0f, -1.0f, -1.0f, 1.0f);
        ((NUVEC4 *)&g_jobOccCube[7])->SetXYZW(1.0f, -1.0f, 1.0f, 1.0f);
        g_jobOccCubeInitialised = 1;
    }
}

// Tests the 8 corners of a box (item origin + cube corners * item extent)
// projected with m against the clip box and the per-entry rectangles in buf
// (0x60 each).
unsigned char JobOccUnk00717860(const float *item, const float *m, void *buf, unsigned int count) {
    const float *a = item;
    const float *b = item + 4;
    JobOccVec vecs[8];
    Unk00404420 lo(2.0f, 2.0f, 2.0f, 1.0f);
    Unk00404420 hi(-2.0f, -2.0f, -2.0f, 1.0f);
    for (unsigned int i = 0; i < 8; i++) {
        vecs[i].Set(((JobOccVecHolder *)&g_jobOccCube[i])->Mul(b).v);
        vecs[i].Add(a);
        vecs[i].v[3] = 1.0f;
        JobOccProject(&vecs[i], m);
        ((VecMinView *)&lo)->Min((VecMinView *)&vecs[i]);
        ((VecMinView *)&hi)->Max((VecMinView *)&vecs[i]);
    }
    if (JobOccBoxOutsideClip(&lo.f0, &hi.f0)) {
        return 1;
    }
    for (unsigned int j = 0; j < count; j++) {
        JobOccVecB *box = (JobOccVecB *)buf + j * 6;
        const float *r0 = (const float *)box + 0x10;
        const float *r1 = (const float *)box + 0x14;
        if (!JobOccUnk00717c60(&lo.f0, &hi.f0, r0, r1)) {
            continue;
        }
        int all = 1;
        for (unsigned int k = 0; k < 8; k++) {
            if (!JobOccPointInQuad(vecs[k].v, box)) {
                all = 0;
                break;
            }
        }
        if (all == 0) {
            continue;
        }
        return 1;
    }
    return 0;
}

JobOccVec JobOccVecHolder::Mul(const float *other) {
    JobOccVec result;
    JobOccVec4Mul(result.v, v, other);
    return result;
}

// Empty functions at the end of the TU's address neighbourhood.

extern int g_jobOccCubeInitialised;

int g_jobOccCubeInitialised = 0;
