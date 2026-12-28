// from lb1 gameapi/unk_0065e670.cpp

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"

struct IndexEntryView {
    char *name;
    i32 *idx;
};

char *g_unk00967964 = "EDSPLINE v. ";
i32 g_unk00967968 = -2;
i32 g_unk0096796c = -1;
static IndexEntryView *g_unk00ad1fc8 = 0;
i32 g_unk00ad1fcc = 0;
i32 dat_00ad1fd0 = g_unk0096796c;
i32 g_unk00ad1fd4 = g_unk0096796c;
// Spline type ids, unset until edSpline_RegisterSplineTypes runs.
i32 g_unk00ad1fd8 = g_unk0096796c;
i32 g_unk00ad1fdc = g_unk0096796c;
i32 g_unk00ad1fe0 = g_unk0096796c;
i32 g_unk00ad1fe4 = 0;
i32 g_unk00ad1fe8 = 0;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct WORLDINFO_s;

struct WORLDINFO_s;

struct VtxSet008ee1f0 {
    i16 count;
    i16 stride;
    char *name;
    char *verts;
};

struct SpecialObj008ee1f0 {
    VtxSet008ee1f0 *src;
    VtxSet008ee1f0 *dst;
    char special[12];
    i16 index;
    i16 pad16;
};

int NuSpecialExistsFn(struct nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *sp);

static void edSpline_UpdateFromOffset(SpecialObj008ee1f0 *o) {
    if (o) {
        if (NuSpecialExistsFn((struct nuhspecial_s *)o->special)) {
            void *m = (void *)NuSpecialGetDrawMtx((struct nuhspecial_s *)o->special);
            for (int i = 0; i < o->src->count; i++) {
                NuVecMtxTransform((nuvec_s *)(o->src->verts + i * 12), (nuvec_s *)(o->dst->verts + i * 12), (numtx_s *)m);
            }
        }
    }
}

union variptr_u;
struct nugscn_s;
struct nuhspecial_s;

struct WORLDINFO_s {
    u8 pad00[0x184 - 0x0];
    nugscn_s *scene; // 0x184
    u8 pad188[0x2060 - 0x188];
    SpecialObj008ee1f0 *splines; // 0x2060
    i32 spline_count;            // 0x2064
};

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileClose(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
extern "C" void *memset(void *dst, int c, unsigned int n);

i32 edSpline_SplineFindType(WORLDINFO_s *world, i32 type, VtxSet008ee1f0 **out, i32 max) {
    i32 count = 0;
    if (world->splines != 0) {
        for (i32 i = 0; i < world->spline_count; i++) {
            if (world->splines[i].index == type) {
                out[count++] = world->splines[i].src;
                if (max == count) {
                    break;
                }
            }
        }
    }
    return count;
}

struct nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

struct Unk0065ecb0Item {
    char pad0[4];
    char *name;
};

struct Unk0065ecb0Slot {
    Unk0065ecb0Item *item;
    char pad4[0x14];
};

struct Unk0065ecb0Owner {
    u8 pad00[0x184 - 0x0];
    void *scene; // 0x184
    u8 pad188[0x2060 - 0x188];
    Unk0065ecb0Slot *slots; // 0x2060
    i32 slot_count;         // 0x2064
};

void *edSpline_SplineFind(WORLDINFO_s *owner_, char *name) {
    Unk0065ecb0Owner *owner = (Unk0065ecb0Owner *)owner_;
    void *scene = owner->scene;
    i32 i;
    if (owner->slots != 0) {
        for (i = 0; i < owner->slot_count; i++) {
            if (NuStrICmp(owner->slots[i].item->name, name) == 0) {
                return owner->slots[i].item;
            }
        }
    }
    if (scene != 0) {
        return (void *)NuSplineFind((nugscn_s *)scene, name);
    }
    return 0;
}

void FUN_008ee800(char *obj) {
    char *e = *(char **)(obj + 0x2060);
    if (e != 0) {
        for (int i = 0; i < *(int *)(obj + 0x2064); i++) {
            if (NuSpecialExistsFn((nuhspecial_s *)(e + 8))) {
                char *anim = (char *)NuSpecialGetInstAnim((nuhspecial_s *)(e + 8));
                if ((*(u8 *)(e + 0x16) & 1) || (anim != 0 && (*(u8 *)(anim + 0x50) & 1))) {
                    edSpline_UpdateFromOffset((SpecialObj008ee1f0 *)e);
                }
            }
            e += 0x18;
        }
    }
}

struct nugscn_s {
    u8 pad00[0x34 - 0x0];
    i32 spline_count;        // 0x34
    VtxSet008ee1f0 *splines; // 0x38
};

// Stand-in for 0x0065e660 (lives in unk_0065d8a0.cpp): an empty callee that
// gives FUN_0065edb0 its register use.
static void Unk_0065e660(...) {
}

int NuStrNICmp(const char *a, const char *b, int n);

i32 FUN_008ee880(WORLDINFO_s *world, char *prefix, VtxSet008ee1f0 **out, i32 max) {
    nugscn_s *scene = world->scene;
    i32 count = 0;
    i32 i;
    VtxSet008ee1f0 *spline;
    if (max <= 0) {
        return 0;
    }
    if (world->splines != 0) {
        for (i = 0; i < world->spline_count; i++) {
            spline = world->splines[i].src;
            if (NuStrNICmp(prefix, spline->name, -1) == 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    if (scene != 0) {
        spline = scene->splines;
        for (i = 0; i < scene->spline_count; i++, spline++) {
            if (NuStrNICmp(prefix, spline->name, -1) == 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    return count;
}

i32 FUN_008ee960(WORLDINFO_s *world, char *substring, VtxSet008ee1f0 **out, i32 max) {
    nugscn_s *scene = world->scene;
    i32 count = 0;
    i32 i;
    VtxSet008ee1f0 *spline;
    if (max <= 0) {
        return 0;
    }
    if (world->splines != 0) {
        for (i = 0; i < world->spline_count; i++) {
            spline = world->splines[i].src;
            if (NuStrIStr(spline->name, substring) != 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    if (scene != 0) {
        spline = scene->splines;
        for (i = 0; i < scene->spline_count; i++, spline++) {
            if (NuStrIStr(spline->name, substring) != 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    return count;
}

struct Unk65efe0Vtx {
    u32 x, y, z;
    u32 pad0c[3];
    u32 color;
    u32 pad1c[2];
};

struct Unk65efe0Entry {
    short count;
    short off;
    i32 pad4;
    char *data;
};

struct Unk65efe0Obj {
    char pad0[0x34];
    i32 count;
    Unk65efe0Entry *entries;
};

i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);

void FUN_008eea40(Unk65efe0Obj *obj) {
    Unk65efe0Vtx v[2];
    if (obj != 0) {
        i32 n = obj->count;
        g_unk00ad1fe4--;
        if (n != 0) {
            do {
                n--;
                Unk65efe0Entry *e = &obj->entries[n];
                char *p = e->data;
                v[0].x = ((u32 *)p)[0];
                v[0].y = ((u32 *)p)[1];
                v[0].z = ((u32 *)p)[2];
                v[0].color = 0xffff0000;
                for (i32 i = 1; i < e->count; i++) {
                    p += e->off;
                    v[1].x = ((u32 *)p)[0];
                    v[1].y = ((u32 *)p)[1];
                    v[1].z = ((u32 *)p)[2];
                    v[1].color = 0xffffffff;
                    NuRndrLine3d((struct RndrVtx3d_s *)v, 0, 0);
                    v[0] = v[1];
                }
            } while (n != 0);
        }
    }
}

extern i32 g_unk009cac60;

struct Unk65f0d0Hdr {
    short count;
    short off;
    i32 pad4;
    char *data;
};

struct Unk65f0d0Elem {
    Unk65f0d0Hdr *hdr;
    u8 pad4[0x14];
};

void FUN_008eeb30(char *obj) {
    Unk65efe0Vtx v[2];
    g_unk00ad1fe8--;
    char *base = *(char **)(obj + 0x184);
    if (*(char **)(obj + 0x2060) != 0) {
        for (i32 j = 0; j < *(i32 *)(obj + 0x2064); j++) {
            Unk65f0d0Hdr *h = (*(Unk65f0d0Elem **)(obj + 0x2060))[j].hdr;
            char *p = h->data;
            v[0].x = ((u32 *)p)[0];
            v[0].y = ((u32 *)p)[1];
            v[0].z = ((u32 *)p)[2];
            v[0].color = 0xffff0000;
            for (i32 i = 1; i < h->count; i++) {
                p += h->off;
                v[1].x = ((u32 *)p)[0];
                v[1].y = ((u32 *)p)[1];
                v[1].z = ((u32 *)p)[2];
                v[1].color = 0xffffffff;
                NuRndrLine3d((struct RndrVtx3d_s *)v, 0, 0);
                v[0] = v[1];
            }
        }
    }
    if (g_unk009cac60 != 0) {
        FUN_008eea40((Unk65efe0Obj *)base);
        Unk65efe0Obj *o = *(Unk65efe0Obj **)(obj + 0x188);
        if (o != 0) {
            FUN_008eea40(o);
        }
    }
}

struct nuvec_s;

// Nearest point on a polyline path: returns the squared distance, writes the
// closest point, the two bracketing node indices and the path fractions.
__forceinline f32 FUN_008eec60(void *surf, nuvec_s *pos, nuvec_s *out, i32 *outA, i32 *outB, f32 *frac, f32 *frac2, f32 *total) {
    short *path = (short *)surf;
    if (path == 0) {
        return 1000000000.0f;
    }
    nuvec_s closest;
    nuvec_s prev;
    nuvec_s cur;
    nuvec_s c;
    nuvec_s segA0;
    nuvec_s segA1;
    f32 bestSeg;
    f32 bestAcc;
    i32 index = -1;
    closest.z = closest.y = closest.x = 1000000000.0f;
    char *data = *(char **)(path + 4);
    prev = *(nuvec_s *)data;
    f32 seg = 0.0f;
    f32 acc = 0.0f;
    f32 best = 1000000000.0f;
    i32 i = 1;
    if (1 < *path) {
        do {
            data += path[1];
            cur = *(nuvec_s *)data;
            f32 d = NuLineSegToPointDistSqrEx((nuvec_s *)&prev, (nuvec_s *)&cur, pos, (nuvec_s *)&c);
            if (frac2 != 0 || frac != 0 || total != 0) {
                seg = NuVecDist((nuvec_s *)&prev, (nuvec_s *)&cur, 0);
            }
            if (d < best) {
                best = d;
                closest = c;
                bestSeg = seg;
                bestAcc = acc;
                index = i - 1;
                segA0 = prev;
                segA1 = cur;
            }
            acc += seg;
            prev = cur;
            i++;
        } while (i < *path);
    }
    if (out != 0) {
        *(nuvec_s *)out = closest;
    }
    if (total != 0) {
        *total = acc;
    }
    if (index != -1) {
        if (NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA0, 0) < NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA1, 0)) {
            if (outA != 0) {
                *outA = index;
            }
            if (outB != 0) {
                *outB = index + 1;
            }
            if (frac2 != 0 || frac != 0) {
                f32 d = NuVecDist((nuvec_s *)&segA0, (nuvec_s *)&closest, 0);
                if (frac != 0) {
                    *frac = d / bestSeg;
                }
                if (frac2 != 0) {
                    *frac2 = (d + bestAcc) / acc;
                }
            }
        } else {
            if (outA != 0) {
                *outA = index + 1;
            }
            if (outB != 0) {
                *outB = index;
            }
            if (frac2 != 0 || frac != 0) {
                f32 d = bestSeg - NuVecDist((nuvec_s *)&segA1, (nuvec_s *)&closest, 0);
                if (frac != 0) {
                    *frac = d / bestSeg;
                }
                if (frac2 != 0) {
                    *frac2 = (d + bestAcc) / acc;
                }
            }
        }
    }
    return best;
}

struct Unk65f4b0Path {
    i16 count;
    i16 stride;
    i32 pad4;
    char *data;
};

struct Unk65f4b0Entry {
    void *path;
    u8 pad4[0x14 - 4];
    i16 id;
    u8 pad16[2];
};
