// from lb1 gameapi/edtools/unk_007994c0.cpp

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "baseeditor_unk.h"
#include "edref_unk.h"
#include <string.h>
#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../gameapi_types.h"
#include "edtools_types.h"
#include <stddef.h>

class SpecialObject : public Placeable { // size 0x24
  public:
    u8 pad18[0x24 - 0x18];
    nuhspecial_s special; // 0x24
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
    virtual nuhspecial_s *GetSpecial();
    virtual i32 Exists();
    virtual i32 GetNumMtls();
    virtual void *GetMtl(i32 index);
    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);
    virtual i32 GetCollision() const;
    virtual void SetCollision(i32 enabled);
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

// TCS layout, from saga-pc editor/edlevelall.cpp; the vtable here shows LB1's
// GetInitialTransform/GetCurrentTransform copy into the caller's buffer
// instead of returning a pointer.
class SceneInstance : public SpecialObject { // size 0xd0
  public:
    u32 unknown_30[4];                               // 0x30
    __declspec(align(16)) f32 initial_transform[16]; // 0x40

    union {
        f32 m[16]; // 0x80

        struct {
            f32 pad[12];
            EdVec4 translation; // 0xb0: the translation row
        };
    } current_transform;

    i32 visibility; // 0xc0

    virtual i32 GetVisibility() const;
    virtual void SetVisibility(i32 visible);
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void SetInitialTransform(const struct VuMtx *matrix);
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void SetCurrentTransform(const struct VuMtx *matrix);
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual void GetCurrentPosition(struct VuVec *out) const;
    virtual void SetCurrentPosition(const struct VuVec *position);
    virtual void Render(const struct VuMtx *matrix) const;
    void Unk_0079a210(i32, i32);
    void Unk_00994f90(i32, i32);
};

void SceneInstance::GetInitialPosition(VuVec *out) const {
    __declspec(align(16)) EdVec4 position;
    EdCopyVec4(position, *(const EdVec4 *)&initial_transform[12]);
    EdCopyVec4(*(EdVec4 *)out, position);
}
