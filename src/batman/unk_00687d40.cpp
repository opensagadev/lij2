// from lb1 batman/unk_0051e910.cpp

#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"
#include "pcinput_unk.h"
// static in saga-pc too; also used by the PCSettingsManager code further down
extern InputRemapClass *g_inputRemap;

extern char g_pcInputName[128];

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

i32 PC_INPUT_RUNTIME::HasConfig(i32 port, u8 mask) {
    return ((pcfull::PC_INPUT_RUNTIME *)this)->FindConfig(mask, port, 0) != 0;
}

struct DiInstance {
    u32 size;
    GUID instance;
    GUID product;
    u32 device_type;
    char instance_name[260];
    char product_name[260];
};

// from saga-pc nu2api/PCInput.cpp
i32 pcfull::PC_INPUT_RUNTIME::ButtonNameDefault(i32 device, i32 button, char *destination, i32 custom, i32 custom_index) {
    return ButtonName(device, button, destination, custom, custom_index, 1, 1, "()");
}

extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4) {
    ((pcfull::PC_INPUT_RUNTIME *)g_inputRemap)->ButtonName(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
    return g_pcInputName;
}

#undef SET_TEXT_INPUT_TABLES

struct DiInstance;
typedef i32(__stdcall *PcDiEnumCallback)(const DiInstance *, void *);

void PC_INPUT_RUNTIME::InitializeDefaultRecords() {
    ResetInputRecords();
    AddInputRecord(1, 0, -1, 0);
    AddInputRecord(2, 0, -1, 0);
    AddInputRecord(1, 1, -1, 0);
    AddInputRecord(2, 1, -1, 0);
    AddInputRecord(1, 2, -1, 0);
    AddInputRecord(2, 2, -1, 0);
    AddInputRecord(1, 3, -1, 0);
    AddInputRecord(2, 3, -1, 0);
    AddInputRecord(3, -1, 12, 0);
    AddInputRecord(3, -1, 13, 0);
    AddInputRecord(3, -1, 14, 0);
    AddInputRecord(3, -1, 15, 0);
    AddInputRecord(3, -1, 4, 0);
    AddInputRecord(3, -1, 5, 0);
    AddInputRecord(3, -1, 6, 0);
    AddInputRecord(3, -1, 7, 0);
    AddInputRecord(2, 4, 2, 0);
    AddInputRecord(2, 5, 0, 0);
    AddInputRecord(2, 6, 3, 0);
    AddInputRecord(2, 7, 1, 0);
    AddInputRecord(3, -1, 9, 0);
    AddInputRecord(3, -1, 10, 0);
    AddInputRecord(3, -1, 8, 0);
    AddInputRecord(3, -1, 11, 0);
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
