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

extern i32 PcInputSelectedPort;
class InputRemapClass;
extern InputRemapClass *g_inputRemap;
extern i32 PcXInputDeviceCount;

struct PC_INPUT_BINDING {
    u8 kind;   // 0x0
    u8 pad;    // 0x1
    i16 value; // 0x2
};

struct PC_INPUT_DEVICE {
    // size 0x17c
    i32 kind;
    u8 pad[0x14]; // 0x4
    u8 pad18[0x164];
};

struct PC_INPUT_RUNTIME {
    u8 pad00[0x4e34];
    PC_INPUT_DEVICE devices[14];          // 0x4e34
    u8 pad[0x6308 - 0x4e34 - 14 * 0x17c]; // 0x62fc
    u8 pad6308[0x5a8];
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
    u8 pad00[0x1c];
    i32(__stdcall *acquire)(MouseDevice *); // 0x1c
    u8 pad20[0x14];
    i32(__stdcall *set_cooperative_level)(MouseDevice *, void *, u32); // 0x34
    u8 pad38[0x30];
};

struct MouseDevice {
    MouseDeviceVtbl *methods;
};

extern NuKeyboardOwner nu_keyboard_owner;

struct ShutComVt {
    u8 pad00[0x24];
};

struct ShutCom {
    ShutComVt *methods;
};

struct PcDiDevice;
void PcInput_EnableKeyboards(const i16 *keys, i32 count);

extern i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance, void *unused);

struct _DIDATAFORMAT;
i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance, void *unused);

struct PcDiDeviceCaps {
    u32 size;  // 0x0
    u32 flags; // 0x4
    u8 pad08[0x4];
    u32 axes;    // 0xc
    u32 buttons; // 0x10
    u8 pad14[0x18];
};

struct PcDiProperty {
    u32 size;        // 0x0
    u32 header_size; // 0x4
    u32 object;      // 0x8
    u32 how;         // 0xc
    u32 data;        // 0x10
};

struct PcDiDeviceVtbl {
    u8 pad00[0xc];
    i32(__stdcall *get_capabilities)(PcDiDevice *, PcDiDeviceCaps *); // 0xc
    u8 pad10[0x8];
    i32(__stdcall *set_property)(PcDiDevice *, const void *, const PcDiProperty *);
    i32(__stdcall *acquire)(PcDiDevice *); // 0x1c
    u8 pad20[0xc];
    i32(__stdcall *set_format)(PcDiDevice *, const void *); // 0x2c
    u8 pad30[0x4];
    i32(__stdcall *set_cooperative_level)(PcDiDevice *, void *, u32); // 0x34
};

struct PcDiDevice {
    PcDiDeviceVtbl *methods;
};

struct PcDiFactory;
typedef i32(__stdcall *PcDiEnumCallback)(const DiInstance *, void *);

struct PcDiFactory {
    virtual i32 __stdcall QueryInterface(const void *iid, void **out);
    virtual u32 __stdcall AddRef();
    virtual u32 __stdcall Release();
    virtual i32 __stdcall CreateDevice(const void *guid, PcDiDevice **device, void *outer);
    virtual i32 __stdcall EnumDevices(u32 device_class, PcDiEnumCallback callback, void *context, u32 flags);
};

struct PcKeyboardOwner {
    f32 rescan_interval; // 0x0
    i32 rescan_count;    // 0x4
    f32 rescan_timer;    // 0x8
    i32 device_count;    // 0xc
    u8 pad10[0x10];
    PcDiDevice *mouse; // 0x20
    void *keyboard;    // 0x24
    u8 pad28[0x8];
    PcDiFactory *factory; // 0x30
    i32 mouse_axes;       // 0x34
    i32 mouse_buttons;    // 0x38
};

extern "C" const GUID IID_IDirectInput8A;
extern "C" const GUID GUID_SysMouse;
extern "C" const struct _DIDATAFORMAT c_dfDIMouse2;

extern "C" i32 __stdcall DirectInput8Create(void *instance, u32 version, const void *iid, void **out, void *outer);

struct Unk00528e60Obj {
    void FUN_006b03b0(i32 a, i32 b);
};

void Unk00528e60Obj::FUN_006b03b0(i32 a, i32 b) {
    PcKeyboardOwner *owner = (PcKeyboardOwner *)this;
    void *window = (void *)a;
    void *instance = (void *)b;
    DirectInput8Create(instance, 0x800, &IID_IDirectInput8A, (void **)&owner->factory, NULL);
    owner->factory->CreateDevice(&GUID_SysMouse, &owner->mouse, NULL);
    {
        PcDiDeviceCaps capabilities;
        capabilities.size = sizeof(capabilities);
        owner->mouse->methods->get_capabilities(owner->mouse, &capabilities);
        if (capabilities.flags & 1) {
            owner->mouse_axes = capabilities.axes;
            owner->mouse_buttons = capabilities.buttons;
            owner->mouse->methods->set_cooperative_level(owner->mouse, window, 5);
            owner->mouse->methods->set_format(owner->mouse, &c_dfDIMouse2);
            PcDiProperty property;
            property.header_size = 16;
            property.size = sizeof(property);
            property.how = 0;
            property.object = 0;
            property.data = 0;
            owner->mouse->methods->set_property(owner->mouse, (const void *)2, &property);
            property.size = sizeof(property);
            property.header_size = 16;
            property.object = 0;
            property.how = 0;
            property.data = 16;
            owner->mouse->methods->set_property(owner->mouse, (const void *)1, &property);
            owner->mouse->methods->acquire(owner->mouse);
        } else {
            owner->mouse_axes = 0;
            owner->mouse_buttons = 0;
        }
    }
    g_inputRemap = (InputRemapClass *)new pcfull::PC_INPUT_RUNTIME;
    PcInput_EnableKeyboards(NULL, 0);
    PcDiFactory *f = owner->factory;
    PcXInputDeviceCount = 0;
    owner->device_count = 0;
    f->EnumDevices(3, DIEnumDevicesCallback, NULL, 1);
    owner->factory->EnumDevices(2, DIEnumDevicesCallback, NULL, 1);
    owner->factory->EnumDevices(4, DIEnumDevicesCallback, NULL, 1);
    nu_keyboard_owner.rescan_interval = 0.2f;
    nu_keyboard_owner.rescan_timer = 0.2f;
    PcInputSelectedPort = -1;
    nu_keyboard_owner.rescan_count = 1;
}
