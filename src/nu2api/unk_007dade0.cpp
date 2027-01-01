// from lij1 nu2api/PCInput.cpp

#include "../nu2api/nucore/common.h"
#include <WbemIdl.h>
#include <wchar.h>
struct PC_DI_CAPS;
struct PC_DI_DATA_FORMAT;
struct PC_DI_PROPERTY_HEADER;
typedef struct nufile_device_s NUFILE_DEVICE;

struct nufile_device_s {
    u8 pad00[0x34];
    char name[0x10]; // 0x34
    u8 pad44[0x1f0];
};

struct VirtualStackAllocator { // size 0x10
    u8 owns_memory;            // 0x0
    u8 *cursor;                // 0x4
    u8 *end;                   // 0x8
    u8 *base;                  // 0xc
    VirtualStackAllocator();
    VirtualStackAllocator(i32);
    VirtualStackAllocator(void *, u32);
    VirtualStackAllocator(VirtualStackAllocator &, u32);
    ~VirtualStackAllocator();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocator &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(u32 size) {
        u8 *memory = cursor;
        cursor += size;
        return memory;
    }

    void Reset() {
        cursor = base;
    }
};

inline void *operator new(u32 size, VirtualStackAllocator &allocator) {
    return allocator.Alloc(size);
}

typedef i32 (*NURDPGETVARFN)(char *name, f32 *value, i32 *found);
typedef struct NuKeyboardDevice NuKeyboardDevice;
typedef struct PC_DI_FACTORY PC_DI_FACTORY;

typedef struct NuKeyboardOwner { // size 0x44
    f32 rescan_interval;         // 0x00
    i32 rescan_count;            // 0x04
    f32 rescan_timer;            // 0x08
    i32 device_count;            // 0x0c
    u8 device_present[0x10];     // 0x10
    NuKeyboardDevice *mouse;     // 0x20
    NuKeyboardDevice *device;    // 0x24
    i32 poll_status;             // 0x28
    i32 key_count;               // 0x2c
    PC_DI_FACTORY *factory;      // 0x30
    i32 mouse_axes;              // 0x34
    i32 mouse_buttons;           // 0x38
    i32 mouse_cooperative;       // 0x3c
    u8 mouse_enabled;            // 0x40
    u8 unknown_41[3];            // 0x41
    NuKeyboardOwner();
    ~NuKeyboardOwner();
    void SetMouseEnabled(u8 enabled);
    const struct PC_DI_MOUSE_STATE *PollMouse();
    i32 SetMouseCooperative(i32 value);
    void RescanDevices();
    void Setup(HWND window, HINSTANCE instance);
    void fun_006d5940();
    void ScheduleRescan(f32 interval, i32 repetitions);
    void Shutdown();
    i32 GetMouseCaps(i32 *axes, i32 *buttons);
    i32 HasMouse();
    i32 HasDevice();
    u8 *PollKeyboard();

    PC_DI_FACTORY *GetFactory() {
        return factory;
    }
} NuKeyboardOwner;

#pragma pack(push, 4)
#pragma pack(pop)
extern "C" NUFILE_DEVICE devices[16];
extern "C" NuKeyboardOwner nu_keyboard_owner;

struct PC_DI_INSTANCE {
    // size 0x244
    DWORD size;
    GUID instance; // 0x4
    u8 pad14[0x230];
};

struct NuKeyboardDevice {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                     // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                                   // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                                  // 0x08
    virtual HRESULT STDMETHODCALLTYPE GetCapabilities(PC_DI_CAPS *) = 0;                            // 0x0c
    virtual HRESULT STDMETHODCALLTYPE EnumObjects(void *, void *, DWORD) = 0;                       // 0x10
    virtual HRESULT STDMETHODCALLTYPE GetProperty(REFGUID, PC_DI_PROPERTY_HEADER *) = 0;            // 0x14
    virtual HRESULT STDMETHODCALLTYPE SetProperty(REFGUID, const PC_DI_PROPERTY_HEADER *) = 0;      // 0x18
    virtual HRESULT STDMETHODCALLTYPE Acquire() = 0;                                                // 0x1c
    virtual HRESULT STDMETHODCALLTYPE Unacquire() = 0;                                              // 0x20
    virtual HRESULT STDMETHODCALLTYPE GetDeviceState(DWORD, void *) = 0;                            // 0x24
    virtual HRESULT STDMETHODCALLTYPE GetDeviceData(DWORD, void *, DWORD *, DWORD) = 0;             // 0x28
    virtual HRESULT STDMETHODCALLTYPE SetDataFormat(const PC_DI_DATA_FORMAT *) = 0;                 // 0x2c
    virtual HRESULT STDMETHODCALLTYPE SetEventNotification(HANDLE) = 0;                             // 0x30
    virtual HRESULT STDMETHODCALLTYPE SetCooperativeLevel(HWND, DWORD) = 0;                         // 0x34
    virtual HRESULT STDMETHODCALLTYPE GetObjectInfo(void *, DWORD, DWORD) = 0;                      // 0x38
    virtual HRESULT STDMETHODCALLTYPE GetDeviceInfo(PC_DI_INSTANCE *) = 0;                          // 0x3c
    virtual HRESULT STDMETHODCALLTYPE RunControlPanel(HWND, DWORD) = 0;                             // 0x40
    virtual HRESULT STDMETHODCALLTYPE Initialize(HINSTANCE, DWORD, REFGUID) = 0;                    // 0x44
    virtual HRESULT STDMETHODCALLTYPE CreateEffect(REFGUID, const void *, void **, IUnknown *) = 0; // 0x48
    virtual HRESULT STDMETHODCALLTYPE EnumEffects(void *, void *, DWORD) = 0;                       // 0x4c
    virtual HRESULT STDMETHODCALLTYPE GetEffectInfo(void *, REFGUID) = 0;                           // 0x50
    virtual HRESULT STDMETHODCALLTYPE GetForceFeedbackState(DWORD *) = 0;                           // 0x54
    virtual HRESULT STDMETHODCALLTYPE SendForceFeedbackCommand(DWORD) = 0;                          // 0x58
    virtual HRESULT STDMETHODCALLTYPE EnumCreatedEffectObjects(void *, void *, DWORD) = 0;          // 0x5c
    virtual HRESULT STDMETHODCALLTYPE Escape(void *) = 0;                                           // 0x60
    virtual HRESULT STDMETHODCALLTYPE Poll() = 0;                                                   // 0x64
};

struct PC_DI_FACTORY {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                                                 // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                                                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                                                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE CreateDevice(REFGUID, NuKeyboardDevice **, IUnknown *) = 0;                               // 0x0c
    virtual HRESULT STDMETHODCALLTYPE EnumDevices(DWORD, BOOL(__stdcall *)(const PC_DI_INSTANCE *, void *), void *, DWORD) = 0; // 0x10
};

struct PC_INPUT_SAMPLE {
    u8 pad00[0x8];
    u32 buttons; // 0x8
};

struct PC_INPUT_RAW_SAMPLE {
    // size 0xc4
    i16 axes[32];
    u8 buttons[132]; // 0x40
};

struct PC_DI_MOUSE_STATE {
    // size 0x14
    i32 axes[3];
    u8 buttons[8]; // 0xc
};

struct PC_INPUT_CAPTURE {
    // size 0xa
    i8 kind[3];
    u8 pad03;
    i16 value[3]; // 0x4
};

struct PC_INPUT_MOUSE_RUNTIME {
    u8 pad00[0x6];
    i16 previous[3]; // 0x6
    u8 pad0c[0x2c];
    u8 buttons[16]; // 0x38
    u8 pad48[0x14];
};

#pragma pack(push, 2)

struct PC_INPUT_CONFIG {
    // size 0x9c
    char name[64];
    u8 pad40[0x1e];
    i16 key; // 0x5e
    u8 pad60[0x4];

    union { // size 0x18

        struct {                    // size 0x18
            u8 axes[4][3];          // 0x64
            u8 axis_bindings[4][3]; // 0x70
        };

        u8 all_axes[8][3];
    }; // 0x64

    u8 buttons[16][2]; // 0x7c
};

#pragma pack(pop)

struct PC_INPUT_COMMAND {
    // size 0x6
    i8 active;
    i8 axis;   // 0x1
    i8 button; // 0x2
    u8 pad03;
    u16 value; // 0x4
};

struct PC_INPUT_BINDING {
    // size 0x4
    u8 kind;
    u8 pad01;
    i16 value; // 0x2
};

struct PC_INPUT_DEVICE {
    // size 0x17c
    i32 kind;
    NuKeyboardDevice *device; // 0x4
    u8 pad08[0x26];
    char name[64]; // 0x2e
    u8 pad6e[0x102];
    PC_INPUT_SAMPLE sample; // 0x170
};

struct PC_XINPUT_CAPABILITIES {
    u8 pad00[0x2];
    u16 flags; // 0x2
    u8 pad04[0x10];
};

struct PC_INPUT_RUNTIME {          // size 0x68b4
    PC_INPUT_CONFIG primary[64];   // 0x0000
    PC_INPUT_CONFIG secondary[64]; // 0x2700

    i32 pending_binding; // 0x4e00
    u32 read_mask;       // 0x4e04
    u32 action_mask;     // 0x4e08
    u32 completed_mask;  // 0x4e0c
    u8 keyboard_polled;  // 0x4e10
    u8 mouse_polled;     // 0x4e11
    u8 suppress_key_1;   // 0x4e12

    char blocked_keys[33]; // 0x4e13

    PC_INPUT_DEVICE devices[14]; // 0x4e34

    PC_INPUT_MOUSE_RUNTIME mouse; // 0x62fc

    PC_INPUT_BINDING auxiliary_bindings[4][32]; // 0x6358
    i32 auxiliary_ports[4];                     // 0x6558

    i32 axis_threshold;                  // 0x6568
    i32 motion_threshold;                // 0x656c
    f32 ramp_seconds;                    // 0x6570
    u8 capture_available;                // 0x6574
    u8 unknown_6575;                     // 0x6575
    PC_INPUT_CAPTURE staged_capture[14]; // 0x6576
    u8 unknown_6602[2];                  // 0x6602

    i32 preferred_key; // 0x6604

    i32 captured_port;              // 0x6608
    PC_INPUT_CAPTURE captures[14];  // 0x660c
    u8 unknown_6698[0x82];          // 0x6698
    u8 first_mouse;                 // 0x671a
    u8 unknown_671b;                // 0x671b
    PC_INPUT_RAW_SAMPLE raw_sample; // 0x671c
    i8 keyboard_ui_override;        // 0x67e0
    u8 mouse_ui_override;           // 0x67e1
    u8 unknown_67e2[2];             // 0x67e2

    i32 shutdown_state;            // 0x67e4
    i32 replay_frame;              // 0x67e8
    i32 replay_length;             // 0x67ec
    PC_INPUT_COMMAND commands[32]; // 0x67f0
    u8 *keyboard_state;            // 0x68b0
    PC_INPUT_RUNTIME();
    ~PC_INPUT_RUNTIME();
    i32 ButtonName(i32 device, i32 button, char *destination, i32 custom, i32 custom_index, i32 use_callback, i32 alternate_labels,
                   char *delimiters);
    i32 ButtonNameDefault(i32 device, i32 button, char *destination, i32 custom, i32 custom_index);

    i32 PollKeyboard() {
        if (!keyboard_polled) {
            keyboard_polled = 1;
            keyboard_state = nu_keyboard_owner.PollKeyboard();
        }
        return 1;
    }

    void InitConfiguration();
    void ReadConfiguration(PC_INPUT_CONFIG *, const char *);
    PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
    void InstallConfig(PC_INPUT_CONFIG *, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port);
    void BindPreferredConfig(i32 mask, i32 port);
    i32 ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count);
    i32 SelectConfiguration(i32 port, i32 key, i32 auxiliary_index);
    u8 InstallDropInConfiguration(i32 port, i32 player_index);
    void InitKeyboardProfiles();
    void AutoConfigurePads(i32 count);
    void ServicePendingCapture();
    void AdvanceCaptureRecords();

    void EndFrame() {
        ServicePendingCapture();
        AdvanceCaptureRecords();
        read_mask = 0;
        keyboard_polled = 0;
        mouse_polled = 0;
        capture_available = 0;
    }

    i32 ReadSample(i32 port, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u32 *, u8 *, i32 *);
    i32 SampleDevice(i32 port, PC_INPUT_RAW_SAMPLE *sample);
    i32 UpdateMouse();
    void CaptureBinding(i32 port);
    i32 TranslateBindings(i32 port, PC_INPUT_SAMPLE *, i32 valid, PC_INPUT_RAW_SAMPLE *, PC_INPUT_MOUSE_RUNTIME *, u8 **keys);
    void ApplyMouseAxis(PC_INPUT_SAMPLE *sample);
    u32 CombineUiButtons(i32 port, u32 buttons);
    void NormalizeAxisPair(i16 *x, i16 *y);
    void InitXInputCaps(const PC_XINPUT_CAPABILITIES *, PC_INPUT_DEVICE *);
    void CopyBindings(i32, i32, i32);
    i32 HashAuxiliaryBindings();
    i32 BindingAvailable(i32, i32, i32, i32);
    void ClearOtherBankConflicts(i32, i32);
    void AssignBinding(i32, i32, i32, i32, i32, i32, i32, u32);
    void ExportConfig(i32, PC_INPUT_CONFIG *, i32, i32, i32);
    void PromoteConfig(PC_INPUT_CONFIG *, i32, PC_INPUT_CONFIG *);
    void SanitizeConfigName(const char *, char *);
    void FormatConfigText(char *, PC_INPUT_CONFIG *);
    void WriteConfigText(const char *, PC_INPUT_CONFIG *);
    void WriteConfiguration(PC_INPUT_CONFIG *, i32, const char *);
    void SaveConfiguration();
    i32 FindPrimaryConfig(PC_INPUT_CONFIG *config);
    void PromotePrimaryConfig(PC_INPUT_CONFIG *config);
    void fun_006d3980(i32);
    void fun_006d3b10(i32);
    u32 fun_006d4a80(i32 port, u32 buttons);
    i32 FindButtonCommand(i32 button);
    i32 FindAxisCommand(i32 axis, i32 active);
    void SetKeyboardUiOverride(i32 value);
    i32 GetKeyboardUiOverride();
    void ClearMouseAccumulation();
    i32 GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value);
    i32 FindCommand(i32 active, i32 code);
    void SetBlockedKeys(const char *keys);
    i32 HasBinding(i32 port, i32 kind, i32 value);
    i32 KeyboardPortFor(i32 port, i32 index);
    void ExportPortConfig(i32 port, PC_INPUT_CONFIG *config);
    PC_INPUT_CONFIG *FindPortConfig(u8 mask, i32 port);
    void InstallConfigFor(u8 mask, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port, i32 fallback);
    i32 SelectConfigurationKey(i32 key, i32 port);
    i32 HasConfig(i32 port, u8 mask);
    u32 MergeKeyMouseButton(i32, u32 buttons, i32 key, i32 mouse_button, i32 axis, i32 direction, u32 bit);
    void SetSuppressKey(u8 value);
    void SetActionKeysActive(i32 port, u8 value);
    void SetCapturedPort(i32 port);
    i32 GetCapturedPort();
    void SetThresholds(f32 threshold, i32 motion, f32 ramp);
    void SetMouseAxisModes(u8 x_mode, u8 y_mode, u8 wheel_mode);
    void ClearResetPairs();
    void GetDeviceCounts(i32 port, i32 *buttons, i32 *axes, i32 *povs);
    i32 FindConfigRecord(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config);
    i32 ConfigChecksumStep(i32 previous, i32 value);
    PC_INPUT_CONFIG *FindConfigByName(u8 mask, const char *name);
    void SetPreferredKey(i32 key);
    i32 fun_006d4790(i32);
    i32 IsActionBound(i32 port, i32 action, i32 auxiliary, i32 bank);
    void BuildKeyboardLayoutNames(u32 layout_id);
    void ResetInputRecords();
    void SetCustomBindingsActive(i32 value);
    i32 GetInputRecordCount();
    i32 GetReplayFrame();
    i32 GetReplayLength();
    void InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04);
    void AddInputRecord(i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04);
    void InitializeDefaultRecords();
};

struct PC_INPUT_RUNTIME;
extern "C" i32 FUN_007dade0(i32 port, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u32 *, u8 *, i32 *);
extern "C" PC_INPUT_RUNTIME *nu_input_state;

extern "C" i32 FUN_007dade0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown,
                            i32 *flags) {
    if (nu_input_state != NULL) {
        return nu_input_state->ReadSample(port, lx, ly, rx, ry, l1, l2, r1, r2, buttons, unknown, flags);
    }
    return 0;
}
