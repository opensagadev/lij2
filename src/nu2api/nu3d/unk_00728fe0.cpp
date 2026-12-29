// from lb1 nu2api/nu3d/unk_00728fe0.cpp

#include "nu3d_types.h"
struct UnkGraphicsRenderTexture;

struct Unk006fe540Shaders {
    void *vertex;
    void *pixel;
};

struct NuFramebuffer;
struct NuProxyAttachment;

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
  public:
    ~NuDataPort() {
        if (index >= 0) {
            unregister();
        }
    }

    NuDataPortEntry *unregister() {
        NuDataPortEntry *e = &manager->ports[index];
        e->refs += -1;
        return e;
    }

    void registerData(char const *name, T data, NuDataPortManager &mgr) {
        if (index >= 0) {
            unregister();
        }
        manager = &mgr;
        index = mgr.registerPort(name, data);
    }

    i32 index;                  // 0x00
    NuDataPortManager *manager; // 0x04
};

struct NuMotionFilterGen {
    virtual ~NuMotionFilterGen();
    virtual void initResources();
    virtual void destroyResources();

    u8 pad04[8 - 4];
    NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
    NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
    NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
    NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
    Unk006fe540Shaders *programs[1];                 // 0x28
    u8 pad2c[0xb0 - 0x2c];
    f32 scale;   // 0xb0
    f32 maximum; // 0xb4
    f32 falloff; // 0xb8
    virtual void render();
};

struct NuProxyAttachment {
    UnkGraphicsRenderTexture *texture; // 0x00
    i32 kind;                          // 0x04
    bool enabled;                      // 0x08
    bool resolved;                     // 0x09
};

void NuMotionFilterGen::destroyResources() {
    out_framebuffer.unregister();
    color_buffer.unregister();
    velocity_buffer.unregister();
    depth_buffer.unregister();
}
