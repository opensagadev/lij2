// from lb1 batman/unk_0051e910.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <guiddef.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
struct KNOWNJOYPADMAPPINGS;

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    void FUN_00687ea0();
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
        u8 pad_9c[0x8];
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

using pcfull::PC_INPUT_CONFIG;
class InputRemapClass;
extern InputRemapClass *g_inputRemap;
extern i8 PcInputActionOrder[20];

struct PC_INPUT_BINDING {
    u8 kind; // 0x0
    u8 pad01;
    i16 value; // 0x2
};

struct PC_INPUT_DEVICE {
    // size 0x17c
    i32 kind;
    u8 pad04[0xea];

    struct {
        i16 first;
        i16 second;
    } reset_pairs[32];

    u8 pad16e[0xe];
};

struct PC_INPUT_RUNTIME {
    u8 pad00[0x4e34];
    PC_INPUT_DEVICE devices[14]; // 0x4e34
    u8 pad62fc[0x5b4];
};

extern "C" void SetPadDescriptor(i32 product_id, const u16 *descriptor);

extern "C" void InitPadDescriptors(const u16 *first, const u16 *second, const u16 *third, const u16 *fourth, const i8 *order) {
    SetPadDescriptor(3, first);
    SetPadDescriptor(1, second);
    SetPadDescriptor(4, third);
    SetPadDescriptor(2, fourth);
    PcInputActionOrder[0] = -1;
    if (order != NULL) {
        i32 index = 0;
        i32 value;
        do {
            value = *order++;
            PcInputActionOrder[index++] = value;
        } while (value >= 0);
    }
}

extern "C" void NuPadMapPlayerToPort(int player, int port);
void NuPadSetConnected(int pad, char connected);
int NuPadGetPlayer(int pad);

extern "C" void PcInputLoadPlayerConfigs(i32 player) {
    pcfull::PC_INPUT_RUNTIME *runtime = (pcfull::PC_INPUT_RUNTIME *)g_inputRemap;
    PC_INPUT_CONFIG config;
    for (i32 port = 0; port < 14; ++port) {
        i32 owner = NuPadGetPlayer(port);
        if (runtime->devices[port].kind != 0 && (owner == -1 || owner == player)) {
            PC_INPUT_CONFIG *found = runtime->FindConfig(3, port, player);
            if (found == NULL) {
                found = runtime->FindConfig(3, port, -1);
                if (found == NULL) {
                    continue;
                }
                runtime->InstallConfig(found, port, player, 1, player);
                runtime->ExportConfig(port, &config, 1, player, player);
                runtime->PromoteConfig(runtime->primary, 64, &config);
                ((InputRemapClass *)runtime)->FUN_00687ea0();
                runtime->InstallConfig(&config, port, player, 0, -1);
            }
            NuPadMapPlayerToPort(player, port);
            NuPadSetConnected(port, 1);
            return;
        }
    }
}
