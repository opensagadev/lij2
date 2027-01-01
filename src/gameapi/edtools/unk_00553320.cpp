// from lij1 gameapi/edtools/unk_0076ee00.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>

static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct ChainNodeB;
struct nuvec_s;

struct ChainOwnerB {
    i32 count; // 0x0
    u8 pad04[0x8];
    i32 bucket_count[0x8b]; // 0xc
    u8 pad238[0x20];
    ChainNodeB *bucket[0x8b]; // 0x258
    void Unlink(char *arg, i32 unused);
    void Release(ChainNodeB *node, i32 size, char keep);
};

struct VuMtx;
struct VuVec;

struct EdString { // size 0x4
    char *data;   // 0x0

    EdString() : data(NULL) {
    }

    void Set(const char *value);
    ~EdString();
    i32 RoundedCapacity(i32 size);
    char *GetText();
};

extern u8 Placeable_CurrentLedFile;

class Placeable { // size 0x18
  public:
    i16 scene_id;    // 0x04
    u8 led_file;     // 0x06
    i32 attributes;  // 0x08
    EdString name;   // 0x0c
    EdString params; // 0x10
    u32 reserved_14; // 0x14

    Placeable() : scene_id(0), led_file(Placeable_CurrentLedFile), attributes(0), reserved_14(0) {
    }

    virtual ~Placeable();

    virtual Placeable *Clone(i32) const;
    virtual void Reset();
    virtual const char *GetName() const;
    virtual void SetName(const char *value);
    virtual f32 GetRadius() const;
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void SetInitialTransform(const struct VuMtx *matrix);
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void SetCurrentTransform(const struct VuMtx *matrix);
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual void GetCurrentPosition(struct VuVec *out) const;
    virtual void SetCurrentPosition(const struct VuVec *position);
    virtual void Render(const struct VuMtx *matrix) const;

    i32 GetSceneId();
    i32 GetAttributes();
    void SetAttributes(i32 value);
    char *GetParams();
    void SetParams(const char *value);
};

struct __declspec(align(16)) VuVec { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc

    VuVec() {
    }

    VuVec &operator=(const VuVec &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;
    f32 Dot(const VuVec &other) const;
    VuVec operator+(const VuVec &other) const;
    VuVec operator-(const VuVec &other) const;
    VuVec operator*(f32 scale) const;
};

extern ChainOwnerB *g_chain_owner;

struct EdPlaceableLink {
    EdPlaceableLink *next;
    EdPlaceableLink *previous;

    EdPlaceableLink() {
        EdPlaceableLink *link = this;
        if (link != NULL) {
            link->next = NULL;
            link->previous = NULL;
        }
    }
};

inline EdString::~EdString() {
    if (data != NULL) {
        g_chain_owner->Release((ChainNodeB *)data, *(u8 *)data, 0);
    }
}

struct SplinePointBlock {
    virtual ~SplinePointBlock();
    SplinePointBlock *previous; // 0x4
    SplinePointBlock *next;     // 0x8
};

struct SplinePointList {
    SplinePointBlock *last;  // 0x0
    SplinePointBlock *first; // 0x4
    i32 count;               // 0x8
    ~SplinePointList();
};

struct ChainNodeB {
    ChainNodeB *next;
};

static inline void EdPoolPush(ChainNodeB **head, ChainNodeB *node) {
    node->next = *head;
    *head = node;
}

static inline void EdPoolDelete(ChainOwnerB *pool, void *memory) {
    if (memory == NULL) {
        return;
    }
    pool->Unlink((char *)memory, 0x60);
    EdPoolPush(&pool->bucket[2], (ChainNodeB *)memory);
    pool->count++;
    pool->bucket_count[2]++;
}

struct SplineKnot {
    SplineKnot *next;     // 0x0
    SplineKnot *previous; // 0x4

    static void operator delete(void *memory) {
        EdPoolDelete(g_chain_owner, memory);
    }
};

struct SplineKnotList {
    SplineKnot *first; // 0x0
    SplineKnot *last;  // 0x4
    i32 count;         // 0x8

    void Remove(SplineKnot *entry) {
        if (entry->next != NULL) {
            entry->next->previous = entry->previous;
        } else {
            last = entry->previous;
        }
        if (entry->previous != NULL) {
            entry->previous->next = entry->next;
        } else {
            first = entry->next;
        }
        entry->next = NULL;
        entry->previous = NULL;
        count--;
    }

    ~SplineKnotList();
};

class SplineObject : public Placeable, public EdPlaceableLink { // size 0x60
  public:
    SplineObject();
    void FUN_00553320(struct VuMtx *out) const;
    virtual ~SplineObject();
    virtual Placeable *Clone(i32) const;
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void GetCurrentPosition(struct VuVec *out) const;

    static void operator delete(void *memory) {
        EdPoolDelete(g_chain_owner, memory);
    }

    SplineKnotList knots;   // 0x20
    SplinePointList points; // 0x2c
    u32 unknown_38[2];      // 0x38
    f32 centre[4];          // 0x40
    u32 unknown_50[4];      // 0x50
};

void SplineObject::FUN_00553320(VuMtx *out) const {
    __declspec(align(16)) f32 m[16];
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = centre[0];
    m[13] = centre[1];
    m[14] = centre[2];
    m[15] = 1.0f;
    NuMtxCopyInline((f32 *)out, m);
}
