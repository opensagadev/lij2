// from lij1 gameapi/edtools/unk_0076ee00.cpp

#include "../../nu2api/nucore/common.h"
#include <string.h>
struct VuMtx;

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nuhspecial_s NUHSPECIAL;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct ChainNodeB;
struct nuvec_s;

struct ChainOwnerB {
    void Release(ChainNodeB *node, i32 size, char keep);
    u8 pad00[0x484];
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

class SpecialObject : public Placeable { // size 0x24
  public:
    nuhspecial_s special; // 0x18
    i32 GetCollision() const;
    void SetCollision(i32 enabled);
    void *GetMtl(i32 index);
    i32 Exists();
    i32 GetNumMtls();
    i32 GetVisibility();
    void SetVisibility(i32 visible);
    virtual const char *GetName() const;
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
};

struct EdVec4 {
    f32 x, y, z, w;
};

static inline void EdCopyVec4(EdVec4 &dst, const EdVec4 &src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.w = src.w;
}

class SceneInstance : public SpecialObject { // size 0xd0
  public:
    u32 unknown_24[7];                               // 0x24
    __declspec(align(16)) f32 initial_transform[16]; // 0x40

    union {
        f32 m[16]; // 0x80

        struct {
            f32 pad[12];
            EdVec4 translation; // 0xb0: the translation row
        };
    } current_transform;

    i32 visibility; // 0xc0

    i32 GetVisibility() const;
    void SetVisibility(i32 visible);
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void SetInitialTransform(const struct VuMtx *matrix);
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void SetCurrentTransform(const struct VuMtx *matrix);
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual void GetCurrentPosition(struct VuVec *out) const;
    virtual void SetCurrentPosition(const struct VuVec *position);
    virtual void Render(const struct VuMtx *matrix) const;
    void Unk_0076fb50(i32, i32);
    void Unk_0076fb60(i32, i32);
};

void SceneInstance::SetInitialPosition(const VuVec *position) {
    EdCopyVec4(current_transform.translation, *(const EdVec4 *)position);
    current_transform.translation.w = 1.0f;
}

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

inline EdString::~EdString() {
    if (data != NULL) {
        g_chain_owner->Release((ChainNodeB *)data, *(u8 *)data, 0);
    }
}

struct ChainNodeB {
    ChainNodeB *next;
};
