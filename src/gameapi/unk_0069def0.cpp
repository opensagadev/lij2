// from lb1 batman/unk_0051e910.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <guiddef.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
struct DiInstance;
struct KNOWNJOYPADMAPPINGS;

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    void FUN_00522d00();
    i32 FUN_00523c30(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

namespace pcfull {

    struct PC_INPUT_SAMPLE {
        u8 analog[8];
        u32 buttons;
    };

    struct PC_INPUT_RAW_SAMPLE {
        i16 axes[32];
        u8 buttons[132];
    };

    struct PC_INPUT_CAPTURE {
        i8 kind[3];
        u8 unknown_03;
        i16 value[3];
    };

    struct PC_INPUT_MOUSE_RUNTIME {
        i16 current[3];
        i16 previous[3];
        f32 accumulated[3];
        f32 delta[3];
        f32 smoothed[3];
        f32 position[2];
        u8 buttons[16];
        u8 clear_end;
        u8 port_activity[14];
        u8 unknown_57;
        i32 custom_bindings_active;
    };

#pragma pack(push, 2)

    struct PC_INPUT_CONFIG {
        char name[64];
        u32 product_id;

        union {
            u8 unknown_44[0x1a];

            struct {
                u32 guid_data2;
                u32 guid_data3;
                u8 guid_data4[8];
                i16 button_count;
                i16 pov_count;
                i16 axis_count;
                i16 deadzone;
                i16 alternate_deadzone;
            };
        };

        i16 key;
        u8 unknown_60[4];
        // Capture indexes both as one run of eight rows through axes.
        u8 axes[4][3];
        u8 axis_bindings[4][3];
        u8 buttons[16][2];
    };

#pragma pack(pop)

    struct PC_INPUT_COMMAND {
        i8 active;
        i8 axis;
        i8 button;
        u8 unknown_03;
        u16 value;
    };

    struct PC_INPUT_BINDING {
        u8 kind;
        u8 unknown_01;
        i16 value;
    };

    struct PC_INPUT_DEVICE {
        i32 kind;
        void *device;
        GUID product;
        i16 button_count;
        i8 axis_count;
        i8 pov_count;
        u8 deadzone;
        u8 alternate_deadzone;
        u8 unknown_1e[2];
        i32 left_trigger;
        i32 right_trigger;
        u8 action_keys_active;
        u8 back_pressed;
        u8 config_dirty;
        u8 config_installed;
        u8 config_present;
        u8 capabilities_valid;
        char name[64];
        PC_INPUT_BINDING bindings[32];

        struct {
            u16 first;
            u16 second;
        } reset_pairs[32];

        u8 unknown_16e[2];
        PC_INPUT_SAMPLE sample;
    };

    struct PC_INPUT_RUNTIME {
        PC_INPUT_CONFIG primary[64];
        PC_INPUT_CONFIG secondary[64];
        i32 pending_binding;
        u32 read_mask;
        u32 action_mask;
        u32 completed_mask;
        u8 keyboard_polled;
        u8 mouse_polled;
        u8 suppress_key_1;
        char blocked_keys[33];
        PC_INPUT_DEVICE devices[14];
        PC_INPUT_MOUSE_RUNTIME mouse;
        PC_INPUT_BINDING auxiliary_bindings[4][32];
        i32 auxiliary_ports[4];
        i32 axis_threshold;
        i32 motion_threshold;
        f32 ramp_seconds;
        u8 capture_available;
        u8 unknown_6575;
        PC_INPUT_CAPTURE staged_capture[14];
        u8 unknown_6602[2];
        i32 preferred_key;
        i32 captured_port;
        PC_INPUT_CAPTURE captures[14];
        u8 unknown_6698[0x82];
        u8 first_mouse;
        u8 unknown_671b;
        PC_INPUT_RAW_SAMPLE raw_sample;
        i8 keyboard_ui_override;
        u8 mouse_ui_override;
        u8 unknown_67e2[2];
        i32 shutdown_state;
        i32 replay_frame;
        i32 replay_length;
        PC_INPUT_COMMAND commands[32];
        u8 *keyboard_state;

        PC_INPUT_RUNTIME();
        i32 UpdateMouse();
        i32 ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count);
        void FormatConfigText(char *destination, PC_INPUT_CONFIG *config);
        void InitKeyboardProfiles();
        void PromoteConfig(PC_INPUT_CONFIG *configs, i32 count, PC_INPUT_CONFIG *config);
        PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
        PC_INPUT_CONFIG *FindConfigByName(u8 mask, const char *name);
        void InstallConfig(PC_INPUT_CONFIG *config, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port);
        void ExportConfig(i32 port, PC_INPUT_CONFIG *config, i32 auxiliary, i32 bank, i32 key);
        void CaptureBinding(i32 port);
        void ApplyMouseAxis(PC_INPUT_SAMPLE *sample);
        i32 ButtonName(i32 device, i32 button, char *destination, i32 custom, i32 custom_index, i32 use_callback, i32 alternate_labels,
                       char *delimiters);
        i32 ButtonNameDefault(i32 device, i32 button, char *destination, i32 custom, i32 custom_index);
        i32 TranslateBindings(i32 port, PC_INPUT_SAMPLE *out, i32 valid, PC_INPUT_RAW_SAMPLE *raw, PC_INPUT_MOUSE_RUNTIME *motion,
                              u8 **keys);
        i32 SampleDevice(i32 port, PC_INPUT_RAW_SAMPLE *sample);
        u32 MergeKeyMouseButton(i32 port, u32 buttons, i32 key, i32 mouse_button, i32 axis, i32 direction, u32 bit);
    };

} // namespace pcfull

struct PC_DI_MOUSE_STATE {
    i32 axes[3];   // 0x0
    u8 buttons[8]; // 0xc
};

class InputRemapClass;
extern InputRemapClass *g_inputRemap;
extern i32 PcXInputDeviceCount;

struct PC_INPUT_BINDING {
    u8 kind; // 0x0
    u8 pad01;
    i16 value; // 0x2
};

struct PC_INPUT_DEVICE {
    // size 0x17c
    i32 kind;
    u8 pad04[0x178];
};

struct PC_INPUT_RUNTIME {
    u8 pad00[0x4e34];
    PC_INPUT_DEVICE devices[14]; // 0x4e34
    u8 pad62fc[0x5b4];
};

struct XICapsView {
    u8 pad00[0x4];
    u16 buttons; // 0x4
    u8 pad06[0xe];
};

struct XIRecordView {
    u8 pad00[0x28];
};

struct XIRuntimeView {
    void InitXInputCaps(const XICapsView *caps, XIRecordView *record);
    void FUN_0051da90(i16 *x, i16 *y);
};

struct PC_INPUT_RUNTIME_CAPVIEW {
    void AdvanceCaptureRecords();
    u8 pad00[0x6698];
};

struct MouseDevice;
struct ShutCom;

struct NuKeyboardOwner {
    f32 rescan_interval;
    i32 rescan_count;
    f32 rescan_timer;
    i32 device_count;
    u8 device_present[0x10]; // 0x10
    MouseDevice *mouse;
    ShutCom *keyboard;
    i32 poll_status;
    i32 key_count;
    ShutCom *factory;
    i32 mouse_axes;
    i32 mouse_buttons;
    i32 mouse_cooperative;
    u8 mouse_enabled;
    NuKeyboardOwner();

    void *GetFactory() {
        return factory;
    }

    i32 GetMouseCaps(i32 *axes, i32 *buttons);
    i32 SetMouseCooperative(i32 value);
    struct PC_DI_MOUSE_STATE *PollMouse();
    void Shutdown();
    i32 HasDevice();
    void FUN_0051eb40();
};

struct MouseDeviceVtbl {
    u8 pad00[0x8];
    void(__stdcall *release)(MouseDevice *); // 0x8
    u8 pad0c[0x14];
    i32(__stdcall *unacquire)(MouseDevice *); // 0x20
    u8 pad24[0x44];
};

struct MouseDevice {
    MouseDeviceVtbl *methods;
};

struct RsKeyboardVt {
    char p0[0x1c]; // 0x0
    u8 pad1c[0x4c];
};

struct RsKeyboard {
    RsKeyboardVt *methods;
};

struct Unk009d0888Obj {
    char p0[0x24];      // 0x0
    RsKeyboard *device; // 0x24
    i32 poll_status;    // 0x28
    i32 key_count;      // 0x2c
    u8 *Fn51eb90();
};

extern NuKeyboardOwner nu_keyboard_owner;

struct ShutComVt {
    char p0[8];                            // 0x0
    void(__stdcall *release)(ShutCom *);   // 0x8
    char p1[0x20 - 0xc];                   // 0xc
    void(__stdcall *unacquire)(ShutCom *); // 0x20
};

struct ShutCom {
    ShutComVt *methods;
};

extern "C" i32 __stdcall XInputGetCapabilities(u32 port, u32 flags, void *caps);

struct SvcCaptureView {
    u8 pad00[0x8];
    char p0[0x4e04];                  // 0x8
    u32 read_mask;                    // 0x4e0c
    u32 action_mask;                  // 0x4e10
    char p1[0x4e10 - 0x4e0c];         // 0x4e14
    u8 keyboard_polled;               // 0x4e18
    char p2[0x671c - 0x4e11];         // 0x4e19
    char raw_sample[0x68b0 - 0x671c]; // 0x6724
    i32 keyboard_state;               // 0x68b8
    void ServicePendingCapture();
};

void SvcCaptureView::ServicePendingCapture() {
    if (action_mask == 0) {
        return;
    }
    if (!keyboard_polled) {
        keyboard_polled = 1;
        keyboard_state = (i32)((Unk009d0888Obj *)&nu_keyboard_owner)->Fn51eb90();
    }
    ((pcfull::PC_INPUT_RUNTIME *)this)->UpdateMouse();
    for (i32 port = 0; port < 14; ++port) {
        if (!(action_mask & (1u << port))) {
            u32 mask = 1u << port;
            read_mask |= mask;
            action_mask &= ~mask;
            i32 valid = ((pcfull::PC_INPUT_RUNTIME *)this)->SampleDevice(port, (pcfull::PC_INPUT_RAW_SAMPLE *)raw_sample);
            if (valid || (u32)(port - 10) <= 3) {
                ((pcfull::PC_INPUT_RUNTIME *)this)->CaptureBinding(port);
            }
        }
    }
}

struct RsCom;

struct RsVt {
    char p0[8];                                                       // 0x0
    void(__stdcall *release)(RsCom *);                                // 0x8
    char p1[0x10 - 0xc];                                              // 0xc
    void(__stdcall *enum_devices)(RsCom *, u32, void *, void *, u32); // 0x10
    char p2[0x20 - 0x14];                                             // 0x14
    void(__stdcall *unacquire)(RsCom *);                              // 0x20
};

struct RsCom {
    RsVt *methods;
};

struct RsDevice {
    i32 kind;         // 0x0
    RsCom *device;    // 0x4
    char p[0x2a - 8]; // 0x8
    u8 config_dirty;  // 0x2a
    u8 pad2b[0x2];
    u8 capabilities_valid; // 0x2d
    char p2[0x17c - 0x2e]; // 0x2e
};

struct RsRuntime {
    char p0[0x4e34];      // 0x0
    RsDevice devices[14]; // 0x4e34
};

struct RsOwner {
    char p0[0xc];         // 0x0
    i32 device_count;     // 0xc
    char p1[0x30 - 0x10]; // 0x10
    RsCom *factory;       // 0x30
    void RescanDevices();
};

extern i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance, void *unused);

struct EndFrameView {
    char p0[0x4e04];
    i32 i4e04;
    char p1[0x4e10 - 0x4e08];
    u8 b4e10;
    u8 b4e11;
    char p2[0x6574 - 0x4e12];
    u8 b6574;

    void EndFrame() {
        ((SvcCaptureView *)this)->ServicePendingCapture();
        ((PC_INPUT_RUNTIME_CAPVIEW *)this)->AdvanceCaptureRecords();
        i4e04 = 0;
        b4e10 = 0;
        b4e11 = 0;
        b6574 = 0;
    }
};

extern "C" void PcInputEndFrame(void) {
    ((EndFrameView *)g_inputRemap)->EndFrame();
}

i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance, void *unused);

void RsOwner::RescanDevices() {
    RsDevice *devices = ((RsRuntime *)g_inputRemap)->devices;
    RsRuntime *runtime = (RsRuntime *)g_inputRemap;
    device_count = 0;
    PcXInputDeviceCount = 0;
    for (i32 port = 0; port < 4; ++port) {
        u32 caps[5];
        RsDevice *record = &devices[port];
        if (XInputGetCapabilities(port, 1, caps) == 0) {
            record->capabilities_valid = 1;
            ((XIRuntimeView *)runtime)->InitXInputCaps((XICapsView *)caps, (XIRecordView *)record);
            record->config_dirty = 1;
            ++device_count;
        } else {
            record->kind = 0;
            record->capabilities_valid = 0;
            record->device = NULL;
        }
    }
    for (i32 port = 4; port < 10; ++port) {
        RsDevice *record = &devices[port];
        if (record->device != NULL) {
            record->device->methods->unacquire(record->device);
            if (record->device != NULL) {
                record->device->methods->release(record->device);
                record->device = NULL;
            }
        }
        record->kind = 0;
        record->capabilities_valid = 0;
    }
    if (((RsCom *)nu_keyboard_owner.keyboard) != NULL) {
        ((RsCom *)nu_keyboard_owner.keyboard)->methods->unacquire(((RsCom *)nu_keyboard_owner.keyboard));
        if (((RsCom *)nu_keyboard_owner.keyboard) != NULL) {
            ((RsCom *)nu_keyboard_owner.keyboard)->methods->release(((RsCom *)nu_keyboard_owner.keyboard));
            nu_keyboard_owner.keyboard = NULL;
        }
        for (i32 port = 10; port < 14; ++port) {
            devices[port].device = NULL;
            devices[port].kind = 0;
            devices[port].capabilities_valid = 0;
        }
    }
    RsCom *f = factory;
    device_count = 0;
    PcXInputDeviceCount = 0;
    f->methods->enum_devices(f, 3, DIEnumDevicesCallback, NULL, 1);
    f = factory;
    f->methods->enum_devices(f, 2, DIEnumDevicesCallback, NULL, 1);
    f = factory;
    f->methods->enum_devices(f, 4, DIEnumDevicesCallback, NULL, 1);
}
