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

using pcfull::PC_INPUT_CONFIG;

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

extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown,
                                i32 *flags) {
    if (g_inputRemap != 0) {
        return g_inputRemap->FUN_00523c30(port, lx, ly, rx, ry, l1, l2, r1, r2, buttons, unknown, flags);
    }
    return 0;
}
