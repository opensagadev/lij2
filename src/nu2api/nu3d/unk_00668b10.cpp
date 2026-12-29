// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

struct NuDataPortEntry {
    u8 pad00[0x8];
    i32 refs; // 0x8
};

class NuDataPortManager {
  public:
    i32 registerPort(char const *name, void *data);
    NuDataPortEntry ports[1]; // 0x0
};

struct NuFramebuffer;
struct NuProxyAttachment;

template <class T> class NuDataPort {
  public:
    NuDataPort() : index(-1), manager(0) {
    }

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
    NuMotionFilterGen();
    virtual ~NuMotionFilterGen();
    virtual void initResources();
    virtual void destroyResources();

    bool enabled;                                    // 0x04
    NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
    NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
    NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
    NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
    u8 pad28[0xb0 - 0x28];
    f32 fb0;
    f32 fb4;
    f32 fb8;
};

struct Obj70ac50 {
    void *vtbl; // 0x0
    u8 pad04[0x4];
    NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x8
    NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
    NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
    NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
    void Release();
};

extern void *g_unk00cfa2f4;

NuMotionFilterGen::NuMotionFilterGen() : enabled(false), fb0(0.0f), fb4(0.0f), fb8(1.0f) {
}

void Obj70ac50::Release() {
    depth_buffer.~NuDataPort();
    velocity_buffer.~NuDataPort();
    color_buffer.~NuDataPort();
    out_framebuffer.~NuDataPort();
    vtbl = &g_unk00cfa2f4;
}
