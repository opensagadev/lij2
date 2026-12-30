// from lb1 batman/unk_0051e910.cpp

#include "../nu2api/nucore/common.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <guiddef.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>

i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);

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

struct PCSettingsManager {
    i32 file_version; // 0x0
    char path[0x400]; // 0x4
    u8 pad404[0x4];
    u8 f408; // 0x408
    u8 pad409[0x33];
    i32 f43c; // 0x43c
    u8 pad440[0x16];
    bool f456; // 0x456
    u8 pad457;
    bool f458; // 0x458
    u8 f459;   // 0x459
    u8 pad45a[0x16];
    u8 f470; // 0x470
    u8 f471; // 0x471
    u8 pad472;
    u8 f473; // 0x473
    u8 pad474[0x9];
    u8 f47d; // 0x47d
    PCSettingsManager();
    void FUN_00524140();
    u8 pad47e[0x6];
};

extern "C" PCSettingsManager PcWindowOptions;

struct PC_INPUT_BINDING {
    u8 pad00[0x4];
};

struct PC_INPUT_DEVICE {
    u8 pad00[0x17c];
};

struct PC_INPUT_RUNTIME {
    u8 pad00[0x6610];
    i32 captured_port; // 0x6610
    i32 KeyboardPortFor(i32 port, i32 index);
    u8 pad6614[0x29c];
};

struct Unk0051ccb0 {
    void FUN_0065cbe0(void *dest, const char *path);
    void FUN_0051ccb0();
};

extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix, int a, const char *mode);

void Unk0051ccb0::FUN_0065cbe0(void *dest, const char *path) {
    char name[0x400];
    int magic;
    int version = 0;
    if (PcWindowOptions.f408 == 0) {
        NuStrCpy(name, path);
        NuStrCat(name, "Mappings.dat");
        memset(dest, 0, 0x2700);
        FILE *f = (FILE *)PcOpenPlatformFile(name, "", 0, "rb");
        if (f != NULL) {
            int size;
            fseek(f, 0, 2);
            size = ftell(f);
            fseek(f, 0, 0);
            fread(&magic, 4, 1, f);
            if (magic == 0x4d415056) {
                fread(&version, 4, 1, f);
                size -= 8;
            } else {
                fseek(f, 0, 0);
            }
            if (version == 0x14) {
                fread(dest, size, 1, f);
            }
            fclose(f);
        }
    }
}

i32 PC_INPUT_RUNTIME::KeyboardPortFor(i32 port, i32 index) {
    if (port >= 10 && port <= 13) {
        if (index != captured_port) {
            ++port;
        }
        if (index >= 0) {
            port += index * 2;
        }
    }
    return port;
}

extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix, i32 use_user_folder, const char *mode);

inline PCSettingsManager::PCSettingsManager() {
    file_version = -1;
    f43c = 1;
    f456 = 1;
    f458 = 1;
    f459 = 1;
    f470 = 1;
    f471 = 1;
    f473 = 1;
    f47d = 1;
    FUN_00524140();
}
