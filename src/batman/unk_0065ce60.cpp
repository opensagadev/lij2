// from lb1 batman/unk_0051e910.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"
#include "pcinput_unk.h"
// static in saga-pc too; also used by the PCSettingsManager code further down
extern InputRemapClass *g_inputRemap;

struct PC_INPUT_BINDING {
    u8 kind;
    u8 pad;
    i16 value;
};

struct PC_INPUT_DEVICE { // size 0x17c
    i32 kind;            // 0: no device
    u8 pad[0x14];
    i16 button_count;
    i8 axis_count;
    i8 pov_count;
    u8 deadzone;
    u8 alternate_deadzone;
    u8 pad2[0x6e - 0x1e];
    PC_INPUT_BINDING bindings[32];

    struct {
        i16 first;
        i16 second;
    } reset_pairs[32];

    u8 pad3[0x17c - 0x16e];
};

using pcfull::PC_INPUT_CONFIG;

struct PC_INPUT_RECORD { // size 0x6
    u8 state;
    i8 key_a;
    i8 key_b;
    u8 pad;
    u16 value;
};

struct PC_INPUT_RUNTIME {
    u8 pad0[0x4e1b];
    char blocked_keys[0x4e3c - 0x4e1b];
    PC_INPUT_DEVICE devices[14];
    u8 pad[0x6308 - 0x4e3c - 14 * 0x17c];
    f32 mouse_accumulated[3]; // 0x6308
    u8 pad3[0x6360 - 0x6314];
    PC_INPUT_BINDING auxiliary_bindings[4][32];
    u8 pad1[0x6610 - 0x6560];
    i32 captured_port; // 0x6610
    u8 pad4[0x67e8 - 0x6614];
    i8 keyboard_ui_override; // 0x67e8
    u8 pad5[3];
    i32 record_count;
    u8 pad2[4];
    i32 replay_length; // 0x67f4
    PC_INPUT_RECORD records[32];
    void SetBlockedKeys(const char *keys);
    void SetKeyboardUiOverride(i32 value);
    i32 KeyboardPortFor(i32 port, i32 index);
    i32 ConfigChecksumStep(i32 previous, i32 value);
    i32 GetReplayLength();
    void GetDeviceCounts(i32 port, i32 *buttons, i32 *axes, i32 *povs);
    i32 IsActionBound(i32 port, i32 action, i32 auxiliary, i32 bank);
    void ResetInputRecords();
    void AddInputRecord(i32 a, i32 b, i32 c, u16 d);
    void InitializeDefaultRecords();
    i32 HasBinding(i32 port, i32 kind, i32 value);
    void ClearResetPairs();
    i32 FindConfigRecord(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config);
    void PromotePrimaryConfig(PC_INPUT_CONFIG *config);
    i32 SelectConfigurationKey(i32 key, i32 port);
    PC_INPUT_CONFIG *FindPortConfig(u8 mask, i32 port);
    void ClearMouseAccumulation();
    void ExportPortConfig(i32 port, PC_INPUT_CONFIG *config);
    i32 HasConfig(i32 port, u8 mask);
};

class InputRemapClass;

// from lb1 batman/unk_0051e910.cpp
#include <xmmintrin.h>
#include <guiddef.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>

namespace pcfull {

    struct PC_INPUT_SAMPLELb1 {
        u8 analog[8];
        u32 buttons;
    };

    struct PC_INPUT_RAW_SAMPLELb1 {
        i16 axes[32];
        u8 buttons[132];
    };

    struct PC_INPUT_CAPTURELb1 {
        i8 kind[3];
        u8 unknown_03;
        i16 value[3];
    };

    struct PC_INPUT_MOUSE_RUNTIMELb1 {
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

    struct PC_INPUT_CONFIGLb1 {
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

    struct PC_INPUT_COMMANDLb1 {
        i8 active;
        i8 axis;
        i8 button;
        u8 unknown_03;
        u16 value;
    };

    struct PC_INPUT_BINDINGLb1 {
        u8 kind;
        u8 unknown_01;
        i16 value;
    };

    struct PC_INPUT_DEVICELb1 {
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
        PC_INPUT_BINDINGLb1 bindings[32];

        struct {
            u16 first;
            u16 second;
        } reset_pairs[32];

        u8 unknown_16e[2];
        PC_INPUT_SAMPLELb1 sample;
    };

    struct PC_INPUT_RUNTIMELb1 {
        PC_INPUT_CONFIGLb1 primary[64];
        PC_INPUT_CONFIGLb1 secondary[64];
        i32 pending_binding;
        u32 read_mask;
        u32 action_mask;
        u32 completed_mask;
        u8 keyboard_polled;
        u8 mouse_polled;
        u8 suppress_key_1;
        char blocked_keys[33];
        PC_INPUT_DEVICELb1 devices[14];
        PC_INPUT_MOUSE_RUNTIMELb1 mouse;
        PC_INPUT_BINDINGLb1 auxiliary_bindings[4][32];
        i32 auxiliary_ports[4];
        i32 axis_threshold;
        i32 motion_threshold;
        f32 ramp_seconds;
        u8 capture_available;
        u8 unknown_6575;
        PC_INPUT_CAPTURELb1 staged_capture[14];
        u8 unknown_6602[2];
        i32 preferred_key;
        i32 captured_port;
        PC_INPUT_CAPTURELb1 captures[14];
        u8 unknown_6698[0x82];
        u8 first_mouse;
        u8 unknown_671b;
        PC_INPUT_RAW_SAMPLELb1 raw_sample;
        i8 keyboard_ui_override;
        u8 mouse_ui_override;
        u8 unknown_67e2[2];
        i32 shutdown_state;
        i32 replay_frame;
        i32 replay_length;
        PC_INPUT_COMMANDLb1 commands[32];
        u8 *keyboard_state;

        PC_INPUT_RUNTIMELb1();
        i32 UpdateMouse();
        i32 ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count);
        void FormatConfigText(char *destination, PC_INPUT_CONFIGLb1 *config);
        void InitKeyboardProfiles();
        void PromoteConfig(PC_INPUT_CONFIGLb1 *configs, i32 count, PC_INPUT_CONFIGLb1 *config);
        PC_INPUT_CONFIGLb1 *FindConfig(u8 mask, i32 port, i32 key);
        PC_INPUT_CONFIGLb1 *FindConfigByName(u8 mask, const char *name);
        void InstallConfig(PC_INPUT_CONFIGLb1 *config, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port);
        void ExportConfig(i32 port, PC_INPUT_CONFIGLb1 *config, i32 auxiliary, i32 bank, i32 key);
        void CaptureBinding(i32 port);
        void ApplyMouseAxis(PC_INPUT_SAMPLELb1 *sample);
        i32 ButtonName(i32 device, i32 button, char *destination, i32 custom, i32 custom_index, i32 use_callback, i32 alternate_labels,
                       char *delimiters);
        i32 ButtonNameDefault(i32 device, i32 button, char *destination, i32 custom, i32 custom_index);
        i32 TranslateBindings(i32 port, PC_INPUT_SAMPLELb1 *out, i32 valid, PC_INPUT_RAW_SAMPLELb1 *raw, PC_INPUT_MOUSE_RUNTIMELb1 *motion,
                              u8 **keys);
        i32 SampleDevice(i32 port, PC_INPUT_RAW_SAMPLELb1 *sample);
        u32 MergeKeyMouseButton(i32 port, u32 buttons, i32 key, i32 mouse_button, i32 axis, i32 direction, u32 bit);
    };

} // namespace pcfull

class InputRemapClass;
extern InputRemapClass *g_inputRemap;

struct PC_INPUT_BINDINGLb1 {
    u8 kind; // 0x0
    u8 pad01;
    i16 value; // 0x2
};

struct PC_INPUT_DEVICELb1 {
    // size 0x17c
    i32 kind;
    u8 pad04[0x18];
    u8 deadzone;           // 0x1c
    u8 alternate_deadzone; // 0x1d
    u8 pad1e[0x50];
    PC_INPUT_BINDINGLb1 bindings[32]; // 0x6e
    u8 padee[0x8e];
};

struct PC_INPUT_RUNTIMELb1 {
    u8 pad00[0x4e13];
    char blocked_keys[0x4e34 - 0x4e13]; // 0x4e13
    PC_INPUT_DEVICELb1 devices[14];     // 0x4e34
    u8 pad62fc[0x5c];
    PC_INPUT_BINDINGLb1 auxiliary_bindings[4][32]; // 0x6358
    u8 pad6558[0x358];
};

extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICELb1 *device = (PC_INPUT_DEVICELb1 *)((u8 *)g_inputRemap + 0x4e3c) + port;
    if ((u32)(port - 10) > 3) {
        device->deadzone = value;
    } else {
        device->deadzone = 0;
    }
}

namespace pcfull {

    struct PC_INPUT_SAMPLELb1_65f000 {
        u8 analog[8];
        u32 buttons;
    };

    struct PC_INPUT_RAW_SAMPLELb1_65f000 {
        i16 axes[32];
        u8 buttons[132];
    };

    struct PC_INPUT_CAPTURELb1_65f000 {
        i8 kind[3];
        u8 unknown_03;
        i16 value[3];
    };

    struct PC_INPUT_MOUSE_RUNTIMELb1_65f000 {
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

    struct PC_INPUT_CONFIGLb1_65f000 {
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

    struct PC_INPUT_COMMANDLb1_65f000 {
        i8 active;
        i8 axis;
        i8 button;
        u8 unknown_03;
        u16 value;
    };

    struct PC_INPUT_BINDINGLb1_65f000 {
        u8 kind;
        u8 unknown_01;
        i16 value;
    };

    struct PC_INPUT_DEVICELb1_65f000 {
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
        PC_INPUT_BINDINGLb1_65f000 bindings[32];

        struct {
            u16 first;
            u16 second;
        } reset_pairs[32];

        u8 unknown_16e[2];
        PC_INPUT_SAMPLELb1_65f000 sample;
    };

    struct PC_INPUT_RUNTIMELb1_65f000 {
        PC_INPUT_CONFIGLb1_65f000 primary[64];
        PC_INPUT_CONFIGLb1_65f000 secondary[64];
        i32 pending_binding;
        u32 read_mask;
        u32 action_mask;
        u32 completed_mask;
        u8 keyboard_polled;
        u8 mouse_polled;
        u8 suppress_key_1;
        char blocked_keys[33];
        PC_INPUT_DEVICELb1_65f000 devices[14];
        PC_INPUT_MOUSE_RUNTIMELb1_65f000 mouse;
        PC_INPUT_BINDINGLb1_65f000 auxiliary_bindings[4][32];
        i32 auxiliary_ports[4];
        i32 axis_threshold;
        i32 motion_threshold;
        f32 ramp_seconds;
        u8 capture_available;
        u8 unknown_6575;
        PC_INPUT_CAPTURELb1_65f000 staged_capture[14];
        u8 unknown_6602[2];
        i32 preferred_key;
        i32 captured_port;
        PC_INPUT_CAPTURELb1_65f000 captures[14];
        u8 unknown_6698[0x82];
        u8 first_mouse;
        u8 unknown_671b;
        PC_INPUT_RAW_SAMPLELb1_65f000 raw_sample;
        i8 keyboard_ui_override;
        u8 mouse_ui_override;
        u8 unknown_67e2[2];
        i32 shutdown_state;
        i32 replay_frame;
        i32 replay_length;
        PC_INPUT_COMMANDLb1_65f000 commands[32];
        u8 *keyboard_state;

        PC_INPUT_RUNTIMELb1_65f000();
        i32 UpdateMouse();
        i32 ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count);
        void FormatConfigText(char *destination, PC_INPUT_CONFIGLb1_65f000 *config);
        void InitKeyboardProfiles();
        void PromoteConfig(PC_INPUT_CONFIGLb1_65f000 *configs, i32 count, PC_INPUT_CONFIGLb1_65f000 *config);
        PC_INPUT_CONFIGLb1_65f000 *FindConfig(u8 mask, i32 port, i32 key);
        PC_INPUT_CONFIGLb1_65f000 *FindConfigByName(u8 mask, const char *name);
        void InstallConfig(PC_INPUT_CONFIGLb1_65f000 *config, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port);
        void ExportConfig(i32 port, PC_INPUT_CONFIGLb1_65f000 *config, i32 auxiliary, i32 bank, i32 key);
        void CaptureBinding(i32 port);
        void ApplyMouseAxis(PC_INPUT_SAMPLELb1_65f000 *sample);
        i32 ButtonName(i32 device, i32 button, char *destination, i32 custom, i32 custom_index, i32 use_callback, i32 alternate_labels,
                       char *delimiters);
        i32 ButtonNameDefault(i32 device, i32 button, char *destination, i32 custom, i32 custom_index);
        i32 TranslateBindings(i32 port, PC_INPUT_SAMPLELb1_65f000 *out, i32 valid, PC_INPUT_RAW_SAMPLELb1_65f000 *raw,
                              PC_INPUT_MOUSE_RUNTIMELb1_65f000 *motion, u8 **keys);
        i32 SampleDevice(i32 port, PC_INPUT_RAW_SAMPLELb1_65f000 *sample);
        u32 MergeKeyMouseButton(i32 port, u32 buttons, i32 key, i32 mouse_button, i32 axis, i32 direction, u32 bit);
    };

} // namespace pcfull

class InputRemapClass;
extern InputRemapClass *g_inputRemap;

struct PC_INPUT_BINDINGLb1_65f000 {
    u8 kind; // 0x0
    u8 pad01;
    i16 value; // 0x2
};

struct PC_INPUT_DEVICELb1_65f000 {
    // size 0x17c
    i32 kind;
    u8 pad04[0x18];
    u8 deadzone;           // 0x1c
    u8 alternate_deadzone; // 0x1d
    u8 pad1e[0x50];
    PC_INPUT_BINDINGLb1_65f000 bindings[32]; // 0x6e
    u8 padee[0x8e];
};

struct PC_INPUT_RUNTIMELb1_65f000 {
    u8 pad00[0x4e13];
    char blocked_keys[0x4e34 - 0x4e13];    // 0x4e13
    PC_INPUT_DEVICELb1_65f000 devices[14]; // 0x4e34
    u8 pad62fc[0x5c];
    PC_INPUT_BINDINGLb1_65f000 auxiliary_bindings[4][32]; // 0x6358
    u8 pad6558[0x358];
};

extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICELb1_65f000 *device = (PC_INPUT_DEVICELb1_65f000 *)((u8 *)g_inputRemap + 0x4e3c) + port;
    if ((u32)(port - 10) <= 3) {
        device->alternate_deadzone = value;
    } else {
        device->alternate_deadzone = 0;
    }
}

// from lij1 nu2api/PCInput.cpp
#include <WbemIdl.h>
struct KNOWNJOYPADMAPPINGS;
#pragma pack(push, 4)
#pragma pack(pop)
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 player);
#pragma pack(push, 2)
#pragma pack(pop)

class InputRemapClassLb1 {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

extern class InputRemapClass *g_inputRemap;

extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot) {
    if (port < 10) {
        return port;
    }
    if (port >= 14) {
        return port;
    }
    if (slot != *(i32 *)((u8 *)(*(InputRemapClassLb1 **)&g_inputRemap) + 0x6610)) {
        port++;
    }
    if (slot >= 0) {
        port += slot * 2;
    }
    return port;
}

class InputRemapClassLb1;

extern "C" void PcInputInstallConfig(void *config, i32 port, i32 key, i32 auxiliary, i32 bank) {
    ((pcfull::PC_INPUT_RUNTIME *)g_inputRemap)->InstallConfig((PC_INPUT_CONFIG *)config, port, key, auxiliary, bank);
}

struct PC_INPUT_AVAILBIND {
    u8 kind;
    u8 pad1;
    i16 value;
};

struct PC_INPUT_RUNTIME_AVAILVIEW {
    char pad0[0x4e1b];
    char blocked_keys[0x6360 - 0x4e1b];
    PC_INPUT_AVAILBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    i32 BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
};

void PC_INPUT_RUNTIME::ExportPortConfig(i32 port, PC_INPUT_CONFIG *config) {
    ((pcfull::PC_INPUT_RUNTIME *)this)->ExportConfig(port, config, 0, 0, 0);
}

PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindPortConfig(u8 mask, i32 port) {
    return ((pcfull::PC_INPUT_RUNTIME *)this)->FindConfig(mask, port, 0);
}

namespace pcfull {
#define PC_BINDING_NONE 0

#define PC_BINDING_JOYSTICK_BUTTON 1

#define PC_BINDING_JOYSTICK_AXIS 2

#define PC_BINDING_JOYSTICK_AXIS_REVERSED 3

#define PC_BINDING_MOUSE_BUTTON 4

#define PC_BINDING_MOUSE_AXIS 5

#define PC_BINDING_MOUSE_AXIS_REVERSED 6

#define PC_BINDING_KEY 7

#define PC_INPUT_DEVICE_KEYBOARD_MOUSE1 1

#define PC_INPUT_DEVICE_KEYBOARD_MOUSE2 2

#define PC_INPUT_DEVICE_KEYBOARD1 3

#define PC_INPUT_DEVICE_KEYBOARD2 4

#define PC_INPUT_DEVICE_XINPUT 6

    struct PC_XINPUT_GAMEPAD {
        u16 buttons;
        u8 left_trigger;
        u8 right_trigger;
        i16 thumb_lx;
        i16 thumb_ly;
        i16 thumb_rx;
        i16 thumb_ry;
    };

    struct PC_XINPUT_STATE {
        u32 packet_number;
        PC_XINPUT_GAMEPAD gamepad;
    };

    struct PC_XINPUT_CAPABILITIES {
        u8 type;
        u8 subtype;
        u16 flags;
        PC_XINPUT_GAMEPAD gamepad;
        u16 motor_left;
        u16 motor_right;
    };

    struct PC_DI_JOYSTICK_STATE {
        i32 axes[8];
        i32 pov[4];
        u8 buttons[128];
        i32 extended_axes[24];
    };
} // namespace pcfull

struct DiInstance;

i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
    return ((PC_INPUT_RUNTIME_AVAILVIEW *)g_inputRemap)->BindingAvailable(bank, bank_count, kind, value);
}

struct DiInstance {
    u32 size;
    GUID instance;
    GUID product;
    u32 device_type;
    char instance_name[260];
    char product_name[260];
};

#undef SET_TEXT_INPUT_TABLES

struct DiInstance;
typedef i32(__stdcall *PcDiEnumCallback)(const DiInstance *, void *);

struct PC_DI_MOUSE_STATE {
    i32 axes[3];
    u8 buttons[8];
};

extern i8 PcInputActionOrder[20];

extern u8 g_nuKeyboardPages[0x200];

extern i8 g_nuKeyboardPageIndex;

extern i32 g_unk00fd7c70;
#define PcInputCommandFilter ((i32(*)(i32, i32))g_unk00fd7c70)

struct PC_INPUT_CMD {
    i8 active;
    i8 axis;
    i8 button;
    i8 pad3;
    u16 value;
};

struct PC_INPUT_RUNTIME_CMDVIEW {
    char pad0[0x67ec];
    i32 record_count; // 0x67ec
    char pad1[0x8];
    PC_INPUT_CMD commands[32]; // 0x6800
    i32 FindButtonCommand(i32 button);
    i32 FindAxisCommand(i32 axis, i32 active);
    i32 GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value);
    i32 FindCommand(i32 active, i32 code);
    void InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04);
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
    void FUN_0062fce0();
};

i32 NuPadGetPort(i32 player);

struct MouseDevice;

struct MouseDeviceVtbl {
    char pad00[8];
    void(__stdcall *release)(MouseDevice *);
    char pad0[0x1c - 0xc];
    i32(__stdcall *acquire)(MouseDevice *);
    i32(__stdcall *unacquire)(MouseDevice *);
    i32(__stdcall *get_state)(MouseDevice *, u32, void *);
    char pad1[0x34 - 0x28];
    i32(__stdcall *set_cooperative_level)(MouseDevice *, void *, u32);
    char pad2[0x64 - 0x38];
    i32(__stdcall *poll)(MouseDevice *);
};

struct MouseDevice {
    MouseDeviceVtbl *methods;
};

struct PC_INPUT_BANKBIND {
    u8 kind;
    u8 pad1;
    u16 value;
};

struct PC_INPUT_RUNTIME_BANKVIEW {
    char pad0[0x6360];
    PC_INPUT_BANKBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    void ClearOtherBankConflicts(i32 bank, i32 bank_count);
};

int NuPadGetPort(int i);

void PC_INPUT_RUNTIME_BANKVIEW::ClearOtherBankConflicts(i32 bank, i32 bank_count) {
    PC_INPUT_BANKBIND *source;
    PC_INPUT_BANKBIND *target;
    i32 port;
    i32 other;
    i32 action;

    port = auxiliary_ports[bank];
    if (port < 10 || port > 13) {
        return;
    }
    source = auxiliary_bindings[bank];
    for (other = 0; other < bank_count; ++other) {
        if (other != bank) {
            port = auxiliary_ports[other];
            if (port >= 10 && port <= 13) {
                target = auxiliary_bindings[other];
                for (action = 0; action < 32; ++action) {
                    if (source[action].value == target[action].value && source[action].kind == target[action].kind) {
                        target[action].value = 0;
                        target[action].kind = 0;
                    }
                }
            }
        }
    }
}

struct ShutCom;

struct ShutComVt {
    char p0[8];
    void(__stdcall *release)(ShutCom *);
    char p1[0x20 - 0xc];
    void(__stdcall *unacquire)(ShutCom *);
};

struct ShutCom {
    ShutComVt *methods;
};

struct ShutDevice {
    i32 kind;
    ShutCom *device;
    char p[0x2d - 8];
    u8 capabilities_valid;
    char p2[0x17c - 0x2e];
};

struct ShutRuntime {
    char p0[0x4e3c];
    ShutDevice devices[14];
    char p1[0x67ec - 0x4e3c - 14 * 0x17c];
    i32 shutdown_state;
};

// from saga-pc nu2api/PCInput.cpp
u32 pcfull::PC_INPUT_RUNTIME::MergeKeyMouseButton(i32 port, u32 buttons, i32 key, i32 mouse_button, i32 axis, i32 direction, u32 bit) {
    if (key >= 0 && g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + key]) {
        buttons |= bit;
    }
    if (mouse_button >= 0 && mouse.buttons[mouse_button]) {
        buttons |= bit;
    }
    if (axis >= 0) {
        if ((direction > 0 && mouse.delta[axis] > 0.0f) || (direction < 0 && mouse.delta[axis] < 0.0f)) {
            buttons |= bit;
        }
    }
    return buttons;
}

// saga-pc PC_INPUT_RUNTIME (nu2api/PCInput.h) view: only what AssignBinding
// touches.
struct AssignBindingBinding {
    u8 kind;
    u8 unknown_01;
    i16 value;
};

struct AssignBindingCommand {
    i8 active;
    i8 axis;
    i8 button;
    u8 unknown_03;
    u16 value;
};

struct AssignBindingDevice {
    char pad0[0x6e];
    AssignBindingBinding bindings[32];
    char pad0ee[0x17c - 0x6e - 0x80];
};

struct Fwd521f40View {
    char pad0[0x4e3c];
    AssignBindingDevice devices[14];
    char pad62fc[0x6360 - 0x6304];
    AssignBindingBinding auxiliary_bindings[4][32];
    char pad6558[0x67f8 - 0x6560];
    AssignBindingCommand commands[32];
    void AssignBinding(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded);
};

void PC_INPUT_RUNTIME::AddInputRecord(i32 a, i32 b, i32 c, u16 d) {
    if (record_count < 32) {
        ((PC_INPUT_RUNTIME_CMDVIEW *)this)->InsertInputRecord(record_count, a, b, c, d);
        record_count++;
    }
}

void NuKeyboardOwner::Shutdown() {
    if ((ShutRuntime *)g_inputRemap == NULL) {
        return;
    }
    ShutDevice *devices = ((ShutRuntime *)g_inputRemap)->devices;
    if (keyboard != NULL) {
        keyboard->methods->unacquire(keyboard);
        if (keyboard != NULL) {
            keyboard->methods->release(keyboard);
            keyboard = NULL;
        }
    }
    for (u16 index = 10; index < 14; ++index) {
        devices[index].device = NULL;
    }
    for (i32 index = 4; index < 14; ++index) {
        if (devices[index].device != NULL) {
            devices[index].device->methods->unacquire(devices[index].device);
            if (devices[index].device != NULL) {
                devices[index].device->methods->release(devices[index].device);
                devices[index].device = NULL;
            }
        }
        devices[index].kind = 0;
        devices[index].capabilities_valid = 0;
    }
    if (mouse != NULL) {
        mouse->methods->unacquire(mouse);
        mouse->methods->release(mouse);
        mouse = NULL;
    }
    if (factory != NULL) {
        factory->methods->release(factory);
        factory = NULL;
    }
    ShutRuntime *released = (ShutRuntime *)g_inputRemap;
    if (released != NULL) {
        released->shutdown_state = 0;
        ::operator delete(released);
    }
}

// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputAssignButtonBinding(i32 button, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_button;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, NULL, NULL, &command_button, NULL);
        if (command_button == button) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputAssignAxisBinding(i32 axis, i32 active, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank,
                                         u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_active;
    i32 command_axis;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, &command_active, &command_axis, NULL, NULL);
        if (command_axis == axis && command_active == active) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

struct NuKbRecView {
    u8 active;
    char pad[0x17b];
};

struct NuKeyboardActionState {
    char pad0[0x4e64];
    NuKbRecView records[14];
    char pad1[0x6610 - 0x4e64 - 14 * 0x17c];
    i32 fallback_action;
};

void PcInput_EnableKeyboards(const i16 *keys, i32 count) {
    NuKeyboardActionState *state;
    i32 i;
    i32 recognized;

    state = (NuKeyboardActionState *)g_inputRemap;
    recognized = 0;
    for (i = 0; i < count; ++i) {
        i32 key;
        key = keys[i];
        if ((u32)(key - 10) <= 3) {
            recognized = 1;
            state->records[key].active = 1;
        }
    }
    if (!recognized) {
        i32 key = 10;
        if (state->fallback_action != 0) {
            key = 11;
        }
        state->records[key].active = 1;
    }
}

namespace pcfull {
    // The axis half of ExportConfig: one binding written as the config's axis
    // entry.
    static __forceinline void ExportAxisBinding(PC_INPUT_CONFIG *config, i32 axis, i32 active, i32 kind, const PC_INPUT_BINDING *binding) {
        if (kind == 12 || kind == 13) {
            config->axes[axis][0] = (u8)kind;
            u8 value = (u8)binding->value;
            config->axes[axis][1] = value;
            config->axes[axis][2] = value;
            return;
        }
        if (kind == PC_BINDING_JOYSTICK_AXIS || kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
            config->axes[axis][1] = (u8)binding->value;
            config->axes[axis][2] = (u8)binding->value;
            if (active == 3) {
                config->axes[axis][0] = kind == PC_BINDING_JOYSTICK_AXIS ? 2 : 3;
            } else if ((active == 2 && kind == PC_BINDING_JOYSTICK_AXIS) || (active == 1 && kind == PC_BINDING_JOYSTICK_AXIS_REVERSED)) {
                config->axes[axis][0] = 2;
            } else {
                config->axes[axis][0] = 3;
            }
            return;
        }
        if (kind == PC_BINDING_MOUSE_AXIS || kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
            config->axes[axis][1] = (u8)binding->value;
            config->axes[axis][2] = (u8)binding->value;
            if (active == 3) {
                config->axes[axis][0] = kind == PC_BINDING_MOUSE_AXIS ? 5 : 6;
            } else if ((active == 2 && kind == PC_BINDING_MOUSE_AXIS) || (active == 1 && kind == PC_BINDING_MOUSE_AXIS_REVERSED)) {
                config->axes[axis][0] = 5;
            } else {
                config->axes[axis][0] = 6;
            }
            return;
        }
        if (kind == PC_BINDING_JOYSTICK_BUTTON) {
            config->axes[axis][0] = 11;
            if (active == 2 || active == 3) {
                config->axes[axis][2] = (u8)binding->value;
                return;
            }
            config->axes[axis][1] = (u8)binding->value;
            return;
        }
        if (kind == PC_BINDING_KEY) {
            config->axes[axis][0] = 10;
            if (active == 2 || active == 3) {
                config->axes[axis][2] = (u8)binding->value;
                return;
            }
            config->axes[axis][1] = (u8)binding->value;
        }
    }
} // namespace pcfull

static i32 PcInput_PortIsKeyboard(i32 port) {
    return port >= 10 && port <= 13;
}

i32 pcfull::PC_INPUT_RUNTIME::ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count) {
    i32 missing = 0;
    if (!PcInput_PortIsKeyboard(auxiliary_ports[auxiliary_index])) {
        return 0;
    }
    PC_INPUT_BINDING *bindings = auxiliary_bindings[auxiliary_index];
    for (i32 bank = 0; bank < bank_count; ++bank) {
        if (bank == auxiliary_index || !PcInput_PortIsKeyboard(auxiliary_ports[bank])) {
            continue;
        }
        PC_INPUT_BINDING *peer_bindings = auxiliary_bindings[bank];
        if (PcInputActionOrder[0] >= 0) {
            i8 *first_order = PcInputActionOrder;
            i32 first;
            while ((first = *first_order++) >= 0) {
                if (!bindings[first].kind) {
                    continue;
                }
                i8 *second_order = PcInputActionOrder;
                i32 second;
                while ((second = *second_order++) >= 0) {
                    if (bindings[second].kind && bindings[second].value != 255 && bindings[first].value == peer_bindings[second].value &&
                        bindings[first].kind == peer_bindings[second].kind) {
                        bindings[first].value = 0;
                        bindings[first].kind = PC_BINDING_NONE;
                    }
                }
            }
        } else {
            for (i32 first = 0; first < 32; ++first) {
                if (!bindings[first].kind) {
                    continue;
                }
                for (i32 second = 0; second < 32; ++second) {
                    if (bindings[second].kind && bindings[first].value == peer_bindings[second].value &&
                        bindings[first].kind == peer_bindings[second].kind) {
                        bindings[first].value = 0;
                        bindings[first].kind = PC_BINDING_NONE;
                    }
                }
            }
        }
    }
    i8 *order = PcInputActionOrder;
    i32 command;
    while ((command = *order++) >= 0) {
        i32 allowed = 1;
        if (PcInputCommandFilter != NULL) {
            allowed = PcInputCommandFilter(auxiliary_ports[auxiliary_index], command);
        }
        if (allowed && bindings[command].kind == PC_BINDING_NONE) {
            missing = 1;
            break;
        }
    }
    return missing;
}

int NuPadGetPort(int i);

void PcInput_EnableKeyboards(const i16 *keys, i32 count);

i32 NuPadGetPort(i32 player);

int NuPadGetPort(int i);
