// from lb1 batman/levels_unk.cpp

struct AIPATH_s;
#include "../nu2api/numusic/sfx_id.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/menuinfo_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
struct nuvec_s;
extern f32 FRAMETIME;
extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
// The original pushes a sixth argument (0xff) that the definition never reads.
typedef void (*Unk00449a10Fn)(AISYS_s *, nuvec_s *, void *, nuvec_s *, AIPATH_s *, i32);

extern f32 FRAMETIME;
typedef void (*LEVELFIXUPFN)(void);

typedef struct LEVELOBJECT {
    u8 kind;
    u8 pad_01;
    u16 reflection;
    char *name;
} LEVELOBJECT;

extern i32 LEVELOBJECTCOUNT;
static i32 LEVELOBJECTMAX;

extern char *ExtraLevelObject_NameTable;
extern i32 ExtraLevelObject_NameTableIndex;
extern i32 ExtraLevelObject_NameTableSize;
extern LEVELOBJECT *ObjTabList;
extern i32 EXTRALEVELOBJECTCOUNT;

struct LEVELSPLINE {
    struct nugscn_s **scene;
    const char *name;
    u16 min_points;
    u16 max_points;
    i16 level;
    i16 area;
};

LEVELSPLINE *LevSplList;

extern i32 LEVELSPLINECOUNT;
extern i32 levspl_i_start;
extern i32 levspl_i_startcam;
extern i32 LEVOBJREF_FIRSTOBJ;
extern i32 LEVOBJREF_LASTOBJ;
extern i32 LEVOBJREF_FIRSTREFOBJ;

// from lij1 nu2api/PCInput.cpp
#include <WbemIdl.h>
#include <stdio.h>
#include <wchar.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <d3d9types.h>
struct KNOWNJOYPADMAPPINGS;
struct PC_DI_CAPS;
struct PC_DI_DATA_FORMAT;
struct PC_DI_PROPERTY_HEADER;
typedef struct nufile_device_s NUFILE_DEVICE;

struct nufile_device_s {
    u8 pad00[0x34];
    char name[0x10]; // 0x34
    u8 pad44[0x1f0];
};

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

struct PC_INPUT_MOUSE_RUNTIME {
    u8 pad00[0x6];
    i16 previous[3]; // 0x6
    u8 pad0c[0x2c];
    u8 buttons[16]; // 0x38
    u8 pad48[0x20];
};

#pragma pack(push, 2)

struct PC_INPUT_CONFIG {
    // size 0x9c
    char name[64];
    u8 pad40[0x1c];
    i16 alternate_deadzone; // 0x5c
    i16 key;                // 0x5e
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
    u8 pad08[0x15];
    u8 alternate_deadzone; // 0x1d
    u8 pad1e[0xf];
    char name[64]; // 0x2d
    u8 pad6d[0x103];
    PC_INPUT_SAMPLE sample; // 0x170
};

struct PC_XINPUT_CAPABILITIES {
    u8 pad00[0x14];
};

struct PC_INPUT_RUNTIME {          // size 0x67a0
    PC_INPUT_CONFIG primary[64];   // 0x0000
    PC_INPUT_CONFIG secondary[64]; // 0x2700

    i32 pending_binding; // 0x4e00
    u32 read_mask;       // 0x4e04
    u8 keyboard_polled;  // 0x4e08
    u8 mouse_polled;     // 0x4e09
    u8 suppress_key_1;   // 0x4e0a

    char blocked_keys[33]; // 0x4e0b

    PC_INPUT_DEVICE devices[14]; // 0x4e2c

    PC_INPUT_MOUSE_RUNTIME mouse; // 0x62f4

    PC_INPUT_BINDING auxiliary_bindings[4][32]; // 0x635c
    i32 auxiliary_ports[4];                     // 0x655c

    i32 axis_threshold;   // 0x656c
    i32 motion_threshold; // 0x6570
    f32 ramp_seconds;     // 0x6574

    i32 preferred_key; // 0x6578

    i32 captured_port;              // 0x657c
    i32 unknown_6580;               // 0x6580
    u8 unknown_6584[0x82];          // 0x6584
    u8 first_mouse;                 // 0x6606
    u8 unknown_6607;                // 0x6607
    PC_INPUT_RAW_SAMPLE raw_sample; // 0x6608
    i8 keyboard_ui_override;        // 0x66cc
    u8 mouse_ui_override;           // 0x66cd
    u8 unknown_66ce[2];             // 0x66ce

    i32 shutdown_state;            // 0x66d0
    i32 replay_frame;              // 0x66d4
    i32 replay_length;             // 0x66d8
    PC_INPUT_COMMAND commands[32]; // 0x66dc
    u8 *keyboard_state;            // 0x679c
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
        read_mask = 0;
        keyboard_polled = 0;
        mouse_polled = 0;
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

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

extern struct LEVELDATA_s *levelconfig_ldata;

extern "C" void FUN_0080d530(i32 value) {
    if (value < 1) {
        value = 1;
    } else if (value > 10) {
        value = 10;
    }
    ((PC_INPUT_RUNTIME *)(*(InputRemapClass **)&levelconfig_ldata))->devices[10].alternate_deadzone = value;
}

class InputRemapClass;

void LevelSplines_InitForGame(LEVELSPLINE *splines) {
    LevSplList = splines;
    LEVELSPLINECOUNT = 0;

    if (splines == 0) {
        return;
    }

    for (LEVELSPLINE *spline = splines; spline->name != 0; ++spline) {
        if (levspl_i_start == -1 && NuStrICmp(spline->name, "start") == 0) {
            levspl_i_start = LEVELSPLINECOUNT;
        } else if (levspl_i_startcam == -1 && NuStrICmp(spline->name, "start_cam") == 0) {
            levspl_i_startcam = LEVELSPLINECOUNT;
        }
        ++LEVELSPLINECOUNT;
    }
}

// from lij1 legogame/unk_005f1520.cpp
#include <xmmintrin.h>
struct numtx_s;

typedef struct LEVELOBJECTLij1 {
    u8 kind; // 0x0
    u8 pad01;
    u16 reflection; // 0x2
    u8 pad04[0x4];
} LEVELOBJECTLij1;

extern i32 LEVOBJREF_LASTREFOBJ;
void lij1_fn_005efcc0(i32 size);

void LevelObjects_InitForGame(LEVELOBJECTLij1 *tab, VARIPTR *buf, VARIPTR *buf_end, i32 max, i32 name_table_size) {
    LEVOBJREF_FIRSTOBJ = -1;
    LEVOBJREF_LASTOBJ = -1;
    LEVOBJREF_FIRSTREFOBJ = -1;
    LEVOBJREF_LASTREFOBJ = -1;
    LEVELOBJECTMAX = max;
    (*(LEVELOBJECTLij1 **)&ObjTabList) = tab;
    LEVELOBJECTCOUNT = 0;

    for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
        if (tab->reflection == 1) {
            LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
            if (LEVOBJREF_FIRSTOBJ == -1) {
                LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
            }
        }
        if (tab->reflection == 2) {
            LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
            if (LEVOBJREF_FIRSTREFOBJ == -1) {
                LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
            }
        }
    }

    const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
    const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
    if (reflection_range < object_range) {
        LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
    } else if (reflection_range > object_range) {
        LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
    }

    if (name_table_size > 0) {
        u8 *table = buf->u8_ptr;
        ExtraLevelObject_NameTable = (char *)table;
        table += name_table_size;
        buf->u8_ptr = table;
        if (table < buf_end->u8_ptr) {
            ExtraLevelObject_NameTableSize = name_table_size;
            return;
        }
        ExtraLevelObject_NameTableSize = name_table_size;
        lij1_fn_005efcc0(name_table_size);
    }
}

i32 LevelObject_AddExtra(char *name, i32 kind) {
    if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX) {
        return 0;
    }
    if (ExtraLevelObject_NameTable == 0) {
        return 0;
    }
    i32 nameLen = NuStrLen(name);
    i32 index = ExtraLevelObject_NameTableIndex;
    if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize) {
        return 0;
    }
    ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
    char *nameDest = ExtraLevelObject_NameTable + index;
    ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
    LEVELOBJECTCOUNT++;
    EXTRALEVELOBJECTCOUNT++;
    NuStrCpy(nameDest, name);
    ExtraLevelObject_NameTableIndex += nameLen + 1;
    return 1;
}

i32 LevelObject_FindIndexFromName(char *name) {
    if (ObjTabList == 0) {
        return -1;
    }
    for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
        if (NuStrICmp(ObjTabList[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// from lij1 legoapi/levels.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <stdio.h>
struct bolt_s;
struct cutsys_s;
typedef struct nuvec_sLij1 NUVECLij1;
struct WORLDINFO_sLij1;
struct gameobject_s;
struct gizmosys_s;
struct level_data_s;
extern i32 LEVELOBJECTCOUNT;

typedef struct PLAYERPACKET {
    u8 pad00[0xa08];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x6e];
    u8 dead; // 0x6e
    u8 pad6f[0x670];
    PLAYERPACKET player; // 0x6df
    u8 pad10e7[0x2e1];
} GAMEOBJECT;

typedef struct LEVEL_OBJECT_RUNTIME {
    u8 pad00[0xc];
    i16 platform_id; // 0xc
    u8 pad0e[0x6];
} LEVEL_OBJECT_RUNTIME;

typedef struct level_data_s {
    u8 pad00[0xd8];
    i8 area_level_index; // 0xd8
    u8 padd9[0x6f];
} LEVELDATALij1;

struct LEVEL_OBJECT_RUNTIME;

typedef struct WORLDINFO_sLij1 {
    u8 pad00[0x12c];
    struct level_data_s *current_level; // 0x12c
    u8 pad130[0x21c];
    struct LEVEL_OBJECT_RUNTIME *level_objects; // 0x34c
    u8 pad350[0x4];
    struct gizmosys_s *gizmo_sys; // 0x354
    u8 pad358[0x2768];
    struct cutsys_s *cutscene_sys; // 0x2ac0
    u8 pad2ac4[0xe8];
} WORLDINFO;

extern "C" GAMEOBJECT *player;
typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVECLij1 *points, i32 mode, f32 radius,
                                 NUVECLij1 *minimum, NUVECLij1 *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

typedef struct gizmosys_s {
    u8 pad00[0xc];
} GIZMOSYS;

struct PLAYERPACKET;

extern "C" void *LevObj_FindByPlatID(WORLDINFO *world, i32 platform_id) {
    LEVEL_OBJECT_RUNTIME *object = world->level_objects;
    i32 i;
    for (i = 0; i < LEVELOBJECTCOUNT; ++i, ++object) {
        if (object->platform_id == platform_id) {
            return object;
        }
    }
    return NULL;
}

// from saga-pc legoapi/levels.cpp
char *LevelObject_FindNameFromIndex(i32 index) {
    char *name = "";
    if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
        return name;
    }
    name = ObjTabList[index].name;
    return name;
}

// from saga-pc legoapi/levels.cpp
i32 LevelObject_GetReflection(i32 index) {
    if (index != -1 && index >= LEVOBJREF_FIRSTOBJ && index <= LEVOBJREF_LASTOBJ) {
        return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
    }
    return index;
}

// from saga-pc legoapi/levels.cpp
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
    i32 end;
    i32 i;
    if (ObjTabList == NULL) {
        return -1;
    }
    if (LEVOBJREF_FIRSTOBJ == -1) {
        return -1;
    }
    end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
    for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
        if (NuStrICmp(ObjTabList[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void CompleteLevel(WORLDINFO_s *world);

extern WORLDINFO_s *WORLD;
struct Unk5dfbd0;
Unk5dfbd0 *FUN_005dfbd0(i32 id);

extern i32 g_unk0105b528[4];
extern f32 LevTime[16];
extern f32 FRAMETIME;
extern WORLDINFO_s *WORLD;
typedef void (*LoadLevelFn0060f2c0)(LEVELDATA *, i32, i32, i32);

// from lij1 legoapi/levels.cpp
#include <d3d9types.h>
struct cutsys_s;
struct WORLDINFO_sLb1_80e750;
struct gizmosys_sLb1_80e750;
struct area_data_s;
struct level_data_sLb1_80e750;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct mission_data_s;

typedef struct mission_sys_s {
    u8 pad00[0x1e];

    union { // size 0x1
        u8 flags;

        struct {                  // size 0x1
            u8 pickups : 1;       // 0x1e:0
            u8 unknown_flags : 7; // 0x1e:1
        };
    }; // 0x1e

    u8 pad1f[0x11];
} MISSIONSYS;

extern "C" i32 SuperStoryEpisode;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct area_data_s {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x2c];
} AREA_DATA;

typedef struct level_data_sLb1_80e750 {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0x70];
    i8 area_level_index; // 0xd8
    u8 padd9[0x6f];
} LEVELDATALb1_80e750;

extern struct LEVELDATA_s *NewLData;

typedef struct WORLDINFO_sLb1_80e750 {
    u8 pad00[0x130];
    struct level_data_sLb1_80e750 *current_level; // 0x130
    struct area_data_s *area;                     // 0x134
    u8 pad138[0x200];
    struct cutsys_s *cutscene_sys; // 0x338
    u8 pad33c[0x18];
    struct gizmosys_sLb1_80e750 *gizmo_sys; // 0x354
    u8 pad358[0x4fd8];
} WORLDINFOLb1_80e750;

extern struct WORLDINFO_s *WORLD;
extern "C" i32 hub_from_superstory;
struct mission_sys_s;

struct mission_data_s {
    u8 pad00[0x18];
};

typedef struct mission_data_s MISSIONDATA;
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *);
typedef MISSIONDATA *(*Mission_Active_fn)(struct mission_sys_s *);

typedef struct gizmosys_sLb1_80e750 {
    u8 pad00[0x8];
    u16 flags; // 0x8
    u8 pad0a[0x2];
} GIZMOSYSLb1_80e750;

extern "C" void (*g_unk010597dc)(void);
extern "C" i32 lij1_var_g_unk00aae264;

struct StreamState00ab39d0Lb1_80e750 {
    i32 abort; // 0x0
    u8 pad04[0xc];
};

extern "C" StreamState00ab39d0Lb1_80e750 g_unk01059df0;
extern "C" void Door_Reset();
extern "C++" i32 g_unk00f106ac;
extern "C" i32 g_unk00ec852c;
extern "C" i32 g_unk0105b5e4;
extern i32 SuperStory;

struct Unk60f100MissionLb1_80e750 {
    u8 pad00[0x12];
    i8 v; // 0x12
};

extern "C" i32 g_unk00ecbf98;

// from lsw2 legogame/gizforce.cpp
struct GameObject_sLsw2;

typedef struct player_force_los_slot_s {
    float times[384];
} FORCELOSSLOT;

typedef struct PLAYERPACKETLsw2 {
    u8 pad00[0x6c];
    struct player_force_los_slot_s *gizforce_los_info; /* 0x06c */                       // 0x6c
    int *gizforce_blocked; /* 0x070, a bit for each force object that is out of sight */ // 0x70
    u8 pad74[0x638];
} PLAYERPACKETLsw2;

typedef struct GameObject_sLsw2 {
    u8 pad00[0xc4];
    PLAYERPACKETLsw2 player; /* 0x6dc */ // 0xc4
    u8 pad770[0x1e0];
} GAMEOBJECTLsw2;

struct PLAYERPACKETLsw2;

extern "C" void ResetForceLineOfSight(GAMEOBJECTLsw2 *object) {
    if (object->player.gizforce_los_info != NULL) {
        memset(object->player.gizforce_los_info, 0, 0x600);
    }
    if (object->player.gizforce_blocked != NULL) {
        memset(object->player.gizforce_blocked, -1, 0x30);
    }
}

void FUN_0060f100(struct LEVELDATA_s *cur_, i32 b, i32 c, i32 d) {
    LEVELDATALb1_80e750 *cur = (LEVELDATALb1_80e750 *)cur_;
    if (g_unk010597dc != NULL) {
        g_unk010597dc();
    }
    if (lij1_var_g_unk00aae264 == 0) {
        g_unk01059df0.abort = 1;
        lij1_var_g_unk00aae264 = 1;
    }
    Door_Reset();
    (*(LEVELDATALb1_80e750 **)&NewLData) = cur;
    g_unk00f106ac = 1;
    g_unk00ec852c = b;
    g_unk0105b5e4 = c;
    if ((*(WORLDINFOLb1_80e750 **)&WORLD)->area == NULL || !((*(WORLDINFOLb1_80e750 **)&WORLD)->area->flags & 0x40)) {
        if (SuperStory != 0) {
            hub_from_superstory = SuperStoryEpisode;
        } else {
            Unk60f100MissionLb1_80e750 *m = (Unk60f100MissionLb1_80e750 *)((Mission_Active_fn)Mission_Active)(NULL);
            if (m != NULL && (*(LEVELDATALb1_80e750 **)&NewLData) != NULL &&
                (*(u32 *)((u8 *)(*(LEVELDATALb1_80e750 **)&NewLData) + 0x64) & 0x1000000)) {
                g_unk00ecbf98 = m->v;
            }
        }
    }
}

static i32 FUN_0080e9c0(i32 id, f32 t, i32 idx) {
    switch (((u8 *)g_unk0105b528)[idx]) {
        case 1: {
            f32 ft = FRAMETIME;
            LevTime[0] = LevTime[0] + ft;
            if (LevTime[0] >= t) {
                goto done;
            }
            return 0;
        }
        case 0:
            if (FUN_005dfbd0(id) != 0) {
                if (t <= 0.0f) {
                done:
                    ((u8 *)g_unk0105b528)[idx] = 2;
                    return 1;
                }
                ((u8 *)g_unk0105b528)[idx] = 1;
            }
            break;
    }
    return 0;
}

void FUN_0080ea30(i32 id, i32 idx, f32 t) {
    if (FUN_0080e9c0(id, t, idx)) {
        CompleteLevel(WORLD);
    }
}

struct WORLDINFO_s;
i32 levspl_i_start = -1;

i32 levspl_i_startcam = -1;

i32 LEVOBJREF_FIRSTOBJ = -1;

i32 LEVOBJREF_LASTOBJ = -1;

i32 LEVOBJREF_FIRSTREFOBJ = -1;

i32 NuSpecialExistsFn(nuhspecial_s *special);

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

extern "C" i32 FindPlatInst(i32 instance);

void *edSpline_SplineFind(WORLDINFO_s *world, char *name);

extern i32 LEVELCOUNT;

extern LEVELDATA *LDataList;

i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParInterpretWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

LEVELDATA *Level_FindByName(char *name, i32 *idx_out);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);

i32 NuFParPushCom2(nufpar_s *parser, void *a, void *b);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParInterpretWord(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

extern LEVELDATA *levelconfig_ldata;

extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[];

// Batman's table carries ten callbacks (saga has seven), copied to
// LEVELDATA +0x68..+0x8c.
typedef struct LEVELFIXUP {
    char *name;
    LEVELDATA **level;
    LEVELFIXUPFN fns[10]; // 0x08
} LEVELFIXUP;

// from saga legoapi/world/level.cpp
void Levels_FixUp(LEVELFIXUP *fixup) {
    if (fixup == NULL) {
        return;
    }
    for (; fixup->name != NULL; fixup++) {
        if (fixup->level == NULL || *fixup->level != NULL) {
            continue;
        }
        LEVELDATA *level = Level_FindByName(fixup->name, NULL);
        *fixup->level = level;
        if (level == NULL) {
            continue;
        }
        if (fixup->fns[0] != NULL) {
            level->fns[0] = fixup->fns[0];
        }
        if (fixup->fns[1] != NULL) {
            level->fns[1] = fixup->fns[1];
        }
        if (fixup->fns[2] != NULL) {
            level->fns[2] = fixup->fns[2];
        }
        if (fixup->fns[3] != NULL) {
            level->fns[3] = fixup->fns[3];
        }
        if (fixup->fns[4] != NULL) {
            level->fns[4] = fixup->fns[4];
        }
        if (fixup->fns[5] != NULL) {
            level->fns[5] = fixup->fns[5];
        }
        if (fixup->fns[6] != NULL) {
            level->fns[6] = fixup->fns[6];
        }
        if (fixup->fns[7] != NULL) {
            level->fns[7] = fixup->fns[7];
        }
        if (fixup->fns[8] != NULL) {
            level->fns[8] = fixup->fns[8];
        }
        if (fixup->fns[9] != NULL) {
            level->fns[9] = fixup->fns[9];
        }
    }
}

f32 NuFParGetFloat(NUFPAR *parser);

extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[];

void *edSpline_SplineFind(WORLDINFO_s *world, char *name);

struct AREADATA_s;

extern AREADATA_s *ADataList;

extern i32 RenderHubFromCutscenePlayer;

struct Unk60f100Mission;

struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *ms);

nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

extern char ConfigBuffer[];

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

i32 Text_StripComments(char *in, char *out, i32 flag);

extern "C" int NuSpecialExistsFn(void *sp);

extern "C" i32 FindPlatInst(i32 instance);

i32 NuFParGetInt(NUFPAR *parser);

void LC_BL_mipmapmode(NUFPAR *parser) {
    levelconfig_ldata->mipmapmode = NuFParGetInt(parser);
}

void LC_BL_fix_strobing_anims(NUFPAR *parser) {
    *(u64 *)&levelconfig_ldata->flags |= 0x100;
}

void LC_BL_max_ter_groups(NUFPAR *parser) {
    levelconfig_ldata->max_ter_groups = NuFParGetInt(parser);
}

void LC_BL_max_ter_platforms(NUFPAR *parser) {
    levelconfig_ldata->max_ter_platforms = NuFParGetInt(parser);
}

void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords) {
    NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);
    if (parser == 0) {
        return;
    }

    levelconfig_ldata = level;
    NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            NuFParInterpretWord(parser);
        }
    }
    NuFParDestroy(parser);
}

void LC_AL_backr(NUFPAR *parser) {
    levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backr_top = levelconfig_ldata->backr_bottom;
}

void LC_AL_backg(NUFPAR *parser) {
    levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backg_top = levelconfig_ldata->backg_bottom;
}

void LC_AL_backb(NUFPAR *parser) {
    levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
    levelconfig_ldata->backb_top = levelconfig_ldata->backb_bottom;
}

void LC_AL_backr_top(NUFPAR *parser) {
    levelconfig_ldata->backr_top = NuFParGetInt(parser);
}

void LC_AL_backg_top(NUFPAR *parser) {
    levelconfig_ldata->backg_top = NuFParGetInt(parser);
}

void LC_AL_backb_top(NUFPAR *parser) {
    levelconfig_ldata->backb_top = NuFParGetInt(parser);
}

void LC_AL_backr_bottom(NUFPAR *parser) {
    levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
}

void LC_AL_backg_bottom(NUFPAR *parser) {
    levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
}

void LC_AL_backb_bottom(NUFPAR *parser) {
    levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
}

void LC_AL_farclip_hack(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.1f) {
        v = 0.1f;
    } else if (v > 50.0f) {
        v = 50.0f;
    }
    levelconfig_ldata->farclip_hack = v;
}

void LC_AL_farclip(NUFPAR *parser) {
    i32 v = NuFParGetInt(parser);
    if (v < 10) {
        v = 10;
    } else if (v > 20000) {
        v = 20000;
    }
    levelconfig_ldata->farclip = v;
}

void LC_AL_nearclip(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.001f) {
        v = 0.001f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    levelconfig_ldata->nearclip = v;
}

void LC_AL_hover_height(NUFPAR *parser) {
    levelconfig_ldata->hover_height = NuFParGetFloat(parser);
}

void LC_AL_blobshadow_alpha(NUFPAR *parser) {
    levelconfig_ldata->blobshadow_alpha = NuFParGetInt(parser);
}

void LC_AL_blobshadow_fadenear(NUFPAR *parser) {
    levelconfig_ldata->blob_shadow_fade_near = NuFParGetInt(parser);
}

void LC_AL_blobshadow_fadefar(NUFPAR *parser) {
    levelconfig_ldata->blob_shadow_fade_far = NuFParGetInt(parser);
}

void LC_AL_reflect_range(NUFPAR *parser) {
    levelconfig_ldata->reflect_range = NuFParGetInt(parser);
}

void LC_AL_reflect_y(NUFPAR *parser) {
    levelconfig_ldata->reflect_y = NuFParGetFloat(parser);
}

void LC_AL_metal(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x1000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x1000;
    }
}

void LC_AL_in_space(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x40000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x40000;
    }
}

void LC_AL_override_nopickupgravity(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x400000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x400000;
    }
}

void LC_AL_hidden_icons(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            levelconfig_ldata->flags &= ~0x800000;
            return;
        }
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            levelconfig_ldata->flags |= 0x800000;
        }
    }
}

void LC_AL_underwater_hidden_icons(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            levelconfig_ldata->flags |= 0x10000000;
            return;
        }
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            levelconfig_ldata->flags &= ~0x10000000;
        }
    }
}

void LC_AL_pickups_to_panel(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x80000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x80000;
    }
}

void LC_AL_forget_takeovers(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x100000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x100000;
    }
}

void LC_AL_narrow_socks(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x200000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x200000;
    }
}

void LC_AL_camera_rain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x4000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x4000;
    }
}

void LC_AL_terrain_rain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x8000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x8000;
    }
}

void LC_AL_double_score(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x800;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x800;
    }
}

void LC_AL_flat_terrain(NUFPAR *parser) {
    levelconfig_ldata->flags |= 0x10;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        levelconfig_ldata->flags &= ~0x10;
    }
}

void LC_AL_cam_tilt(NUFPAR *parser) {
    levelconfig_ldata->cam_tilt = NuFParGetFloat(parser);
}

void LC_AL_raycaststep(NUFPAR *parser) {
    levelconfig_ldata->raycaststep = NuFParGetInt(parser);
}

void LC_AL_plat_scan_dist(NUFPAR *parser) {
    levelconfig_ldata->plat_scan_dist = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_r(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_r = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_g(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_g = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_b(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_b = NuFParGetInt(parser);
}

void LC_AL_waterripple_startcol_a(NUFPAR *parser) {
    levelconfig_ldata->waterripple_startcol_a = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_r(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_r = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_g(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_g = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_b(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_b = NuFParGetInt(parser);
}

void LC_AL_waterripple_endcol_a(NUFPAR *parser) {
    levelconfig_ldata->waterripple_endcol_a = NuFParGetInt(parser);
}

void LC_AL_waterripple_life(NUFPAR *parser) {
    levelconfig_ldata->waterripple_life = NuFParGetFloat(parser);
}

void LC_AL_cam_pullback_dist(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.0f) {
        v = 0.0f;
    }
    levelconfig_ldata->cam_pullback_dist = v;
}

void LC_AL_cam_lateral_dist(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    if (v < 0.0f) {
        v = 0.0f;
    }
    levelconfig_ldata->cam_lateral_dist = v;
}

void LC_AL_cam_look_rot_mul(NUFPAR *parser) {
    f32 v = NuFParGetFloat(parser);
    levelconfig_ldata->cam_look_rot_mul_y = v;
    levelconfig_ldata->cam_look_rot_mul_x = v;
}

void LC_AL_cam_look_rot_mul_x(NUFPAR *parser) {
    levelconfig_ldata->cam_look_rot_mul_x = NuFParGetFloat(parser);
}

void LC_AL_cam_look_rot_mul_y(NUFPAR *parser) {
    levelconfig_ldata->cam_look_rot_mul_y = NuFParGetFloat(parser);
}

void LC_AL_campos_seek(NUFPAR *parser) {
    levelconfig_ldata->campos_seek = NuFParGetInt(parser);
}

void LC_AL_camang_seek(NUFPAR *parser) {
    levelconfig_ldata->camang_seek = NuFParGetInt(parser);
}

void LC_AL_shadowtype(NUFPAR *parser) {
    levelconfig_ldata->shadowtype = NuFParGetInt(parser);
}

// from lij1 legogame/credits_unk.cpp
i32 NuStrICmp(const char *a, const char *b);
i32 NuStrLen(const char *str);
i32 NuStrCpy(char *dst, const char *src);

struct WORLDINFO_sLij1_80ed00 {
    u8 pad00[0x53c8];
};

struct LEVELSCRIPTPROCESS_s {
    char name[0x10]; // 0x0

    struct {
        u8 pad0[0x14];
        f32 params[4]; // 0x24
        u8 pad24[0xcc - 0x24];
    } processor; // 0x10, AISCRIPTPROCESS
};

struct LEVEL_PROGRESS_SCRIPT {
    char name[0x10]; // 0x0
    f32 params[4];   // 0x10
};

struct LEVEL_PROGRESS {
    u8 pad00[0x20];
    LEVEL_PROGRESS_SCRIPT scripts[32]; // 0x20
};

#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x138))

struct numtx_s;

typedef struct LEVELDATA_sLb1 {
    u8 pad00[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x4];
    u32 flags; // 0x64
    u8 pad68[0x43];
    i8 area_index; // 0xab
    u8 padac[0x464];
} LEVELDATALb1;

struct Trailer004b01d0 {
    char *name; // 0x0
    u8 pad04[0x4];
};

extern LEVELDATALb1 *g_unk0105b57c;
struct LEVELDATA_sLb1;
extern "C" LEVELDATA_sLb1 *HUB_LDATA;
extern struct LEVELDATA_s *NewLData;
extern char *PrevLevelData;
extern LEVELDATA_sLb1 *Chapter1IntroALevel;
extern LEVELDATA_sLb1 *GothamStreetsIntroLevel;
extern i32 g_unk00ec8324;
extern Trailer004b01d0 lb1_var_00936e80[];
void FUN_0080b720(const char *name, char *bik, char *sub);
i32 NuFileExists(char *name);

void FUN_0080ec50() {
    char buf[128];
    i32 v = (i32)Chapter1IntroALevel;
    if (v == 0) {
        v = (i32)HUB_LDATA;
    }
    (*(LEVELDATALb1 **)&NewLData) = g_unk0105b57c;
    if (v != 0 && lb1_var_00936e80[2].name != 0) {
        FUN_0080b720(lb1_var_00936e80[2].name, buf, 0);
        if (NuFileExists(buf) != 0) {
            (*(LEVELDATALb1 **)&NewLData) = (LEVELDATALb1 *)v;
            g_unk00ec8324 = 2;
            (*(i32 *)&(*(LEVELDATALb1 **)&PrevLevelData)) = (i32)GothamStreetsIntroLevel;
        }
    }
}

void FUN_0080ed00(WORLDINFO_sLij1_80ed00 *world, LEVELSCRIPTPROCESS_s *processor, LEVEL_PROGRESS *progress) {
    i32 index;
    i32 parameter;

    if (progress == NULL || processor == NULL || NuStrLen(processor->name) == 0) {
        return;
    }
    for (index = 0; index < 32; ++index) {
        if (NuStrLen(progress->scripts[index].name) == 0) {
            NuStrCpy(WORLD_PROGRESS(world)->scripts[index].name, processor->name);
            for (parameter = 0; parameter < 4; ++parameter) {
                progress->scripts[index].params[parameter] = processor->processor.params[parameter];
            }
            break;
        } else if (NuStrICmp(progress->scripts[index].name, processor->name) == 0) {
            for (parameter = 0; parameter < 4; ++parameter) {
                progress->scripts[index].params[parameter] = processor->processor.params[parameter];
            }
            break;
        }
    }
}

void LevelScriptReStoreProgress(WORLDINFO_sLij1_80ed00 *world, LEVELSCRIPTPROCESS_s *process) {
    i32 index;
    i32 parameter;
    if (WORLD_PROGRESS(world) == NULL || process == NULL || NuStrLen(process->name) == 0) {
        return;
    }
    for (index = 0; index < 32; ++index) {
        if (NuStrLen(WORLD_PROGRESS(world)->scripts[index].name) == 0) {
            break;
        }
        if (NuStrICmp(WORLD_PROGRESS(world)->scripts[index].name, process->name) == 0) {
            for (parameter = 0; parameter < 4; ++parameter) {
                process->processor.params[parameter] = WORLD_PROGRESS(world)->scripts[index].params[parameter];
            }
            break;
        }
    }
}

typedef struct WORLDINFO_sLij1_80ed00 WORLDINFOLij1_80ed00;
i32 NuStrCpy(char *dst, const char *src);
#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x138))
i32 NuStrICmp(const char *a, const char *b);

void LC_AL_music(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->music_tracks[0][0] = music_man.GetTrackHandle(1, parser->word_buf);
        levelconfig_ldata->music_tracks[1][0] = music_man.GetTrackHandle(2, parser->word_buf);
        levelconfig_ldata->music_tracks[2][0] = music_man.GetTrackHandle(0x20, parser->word_buf);
    }
}

void LC_AL_music_other(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->music_tracks[0][1] = music_man.GetTrackHandle(1, parser->word_buf);
        levelconfig_ldata->music_tracks[1][1] = music_man.GetTrackHandle(2, parser->word_buf);
        levelconfig_ldata->music_tracks[2][1] = music_man.GetTrackHandle(0x20, parser->word_buf);
    }
}

void LC_AL_sfx_ambient(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        levelconfig_ldata->sfx_ambient = g_unk01096610->GetSfxId(parser->word_buf);
    }
}

void LC_AL_conveyor(NUFPAR *fp) {
    while (NuFParGetWord(fp) != 0) {
        if (NuStrICmp(fp->word_buf, "xspeed") == 0) {
            levelconfig_ldata->conveyor_x_speed = NuFParGetFloat(fp);
        } else if (NuStrICmp(fp->word_buf, "zspeed") == 0) {
            levelconfig_ldata->conveyor_z_speed = NuFParGetFloat(fp);
        }
    }
}

void LC_AL_char_clip_dist(NUFPAR *parser) {
    levelconfig_ldata->char_clip_dist = NuFParGetFloat(parser);
}

void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords) {
    NUFPAR *parser = NuFParCreateMem("levelafterload", buffer, 0xffff);
    if (parser == 0) {
        return;
    }

    levelconfig_ldata = level;
    NuFParPushCom2(parser, LevelConfig_AfterLoad_GenericKeywords, keywords);
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            NuFParInterpretWord(parser);
        }
    }
    NuFParDestroy(parser);

    if (level->blob_shadow_fade_near > level->blob_shadow_fade_far) {
        level->blob_shadow_fade_near = level->blob_shadow_fade_far;
    }
    level->flags |= 1;
}

void LevObj_FixUpPlatIDs(WORLDINFO_s *scene) {
    i32 i;
    if (ObjTabList != 0) {
        for (i = 0; i < LEVELOBJECTCOUNT; i++) {
            scene->lev_objs[i].platform_id = -1;
            if (scene->terrain != 0 && NuSpecialExistsFn(&scene->lev_objs[i].special) != 0 && ObjTabList[i].kind == 2) {
                scene->lev_objs[i].platform_id = FindPlatInst(NuSpecialGetInstanceix(&scene->lev_objs[i].special));
            }
        }
    }
}

void Level_LoadConfigFile(WORLDINFO_s *world) {
    char name[128];

    ConfigBuffer[0] = '\0';
    NuSPrintf(name, "%s.txt", world->config_file);

    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    i32 bytesRead = NuFileLoadBuffer(name, world->buf104.void_ptr, 0x10000);
    world->config_count = bytesRead;
    if (bytesRead > 0) {
        ((char *)world->buf104.void_ptr)[bytesRead] = '\0';
        bytesRead = Text_StripComments((char *)world->buf104.void_ptr, ConfigBuffer, 1);
        world->config_count = bytesRead;
    }
}

extern f32 DoubleScoreTime;

extern i32 g_unk00aca418;

void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

u64 Cheats_CheckFlags(u64 flags);

struct Unk0060ef10Vt {
    u8 pad00[0x80 - 0x0];
    void (*callback)(void *);
};

struct Unk0060ef10Obj {
    u8 pad00[0x130 - 0x0];
    Unk0060ef10Vt *vt;
};

void FUN_0080e3f0(Unk0060ef10Obj *obj) {
    void (*cb)(void *) = obj->vt->callback;
    if (cb != NULL) {
        cb(obj);
    }
    if (DoubleScoreTime > 0.0f) {
        i32 a = (i32)(GameTimer.time_elapsed * 2.0);
        i32 b = (i32)(GameTimer.last_time_elapsed * 2.0);
        if (a != b) {
            GameAudio_PlaySfxAndSetVolume(0x4a, 0, DoubleScoreTime);
        }
    }
    if (g_unk00aca418 == 0 && Cheats_CheckFlags(0x4000) != 0) {
        g_unk00aca418 = 1;
    }
}

extern i32 g_unk00ab39e0;

extern LEVELDATA *NewLData;

void *NewCutScene(void *info, struct cutsys_s *system, char *name);

Unk5dfbd0 *FUN_0084ea70(i32 id);

struct Unk60f100Mission {
    char pad0[0x12];
    i8 v;
};

void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);

i32 FUN_0080e820(void) {
    i32 n = 0;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (*(i8 *)((u8 *)&LDataList[i] + 0x107) == -1) {
            if (*(LEVELDATA **)((u8 *)WORLD + 0x130) == &LDataList[i]) {
                return n;
            }
            n++;
        }
    }
    return -1;
}

struct Unk0060f2c0Menu {
    u8 pad00[0x34];
    i32 index; // 0x34
    u8 pad38[0x64 - 0x38];
    i32 i64; // 0x64
    i32 i68; // 0x68
};

typedef void (*LoadLevelFn0080e870)(LEVELDATA *, i32, i32, i32);

void BackupMenu(void);

void FUN_0080e870(Unk0060f2c0Menu *menu) {
    if (menu->i64 != 0) {
        i32 n = 0;
        for (i32 i = 0; i < LEVELCOUNT; i++) {
            if (*(i8 *)((u8 *)&LDataList[i] + 0x107) == -1) {
                if (n == menu->index) {
                    ((LoadLevelFn0080e870)FUN_0060f100)(&LDataList[i], -1, -1, 1);
                    return;
                }
                n++;
            }
        }
    } else if (menu->i68 != 0) {
        BackupMenu();
    }
}

static i32 FUN_0060f420(i32 id, f32 t, i32 idx) {
    switch (((u8 *)g_unk0105b528)[idx]) {
        case 1: {
            f32 ft = FRAMETIME;
            LevTime[0] = LevTime[0] + ft;
            if (LevTime[0] >= t) {
                goto done;
            }
            return 0;
        }
        case 0:
            if (FUN_0084ea70(id) != 0) {
                if (t <= 0.0f) {
                done:
                    ((u8 *)g_unk0105b528)[idx] = 2;
                    return 1;
                }
                ((u8 *)g_unk0105b528)[idx] = 1;
            }
            break;
    }
    return 0;
}

void FUN_0080ea60(i32 id, i32 idx, f32 t, i32 level) {
    if (FUN_0060f420(id, t, idx)) {
        NewLData = &LDataList[level];
        if (g_unk00ab39d0.current != -1) {
            g_unk00ab39e0 = 1;
        }
    }
}

i32 FUN_0080eab0(i32 id, i32 idx, f32 t, char *name) {
    if (FUN_0060f420(id, t, idx)) {
        ((void *(*)(void *, void *, char *, i32))NewCutScene)(NULL, WORLD->cutscene_sys, name, 1);
        return 1;
    }
    return 0;
}

extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59];

extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5];

extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5];

extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59];

// from lij1 legogame/unk_005f1e30.cpp

typedef struct LEVELDATA_sLb1_80e8e0 {
    u8 pad00[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x4b0];
} LEVELDATALb1_80e8e0;

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0xca];
} MENU;

struct Unk005f1f90Menu {
    u8 pad00[0xa];
    i16 s0a; // 0xa
    u8 pad0c[0x2];
    i16 s0e; // 0xe
    u8 pad10[0x2];
    i16 s12; // 0x12
    u8 pad14[0x7c];
    f32 f90; // 0x90
    u8 pad94[0x4];
    f32 f98; // 0x98
    u8 pad9c[0x8];
    f32 fa4; // 0xa4
};

extern f32 g_unk00ecbdc8;
extern f32 MENUDY;
extern "C" f32 dme_sy;
extern "C" void GameDrawMenuEntry(struct menu_s *menu_, char *text);

void FUN_0080e8e0(Unk005f1f90Menu *menu) {
    char buf[0x100];
    menu->f90 = g_unk00ecbdc8;
    menu->fa4 = (f32)(menu->s12 - menu->s0e) * MENUDY * menu->f90 * 0.5;
    menu->f98 = (f32)(-menu->s0a) * MENUDY * menu->f90;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
        if (*(i8 *)((u8 *)&(*(LEVELDATALb1_80e8e0 **)&LDataList)[i] + 0x107) == -1) {
            dme_sy = menu->f90;
            NuStrCpy(buf, (*(LEVELDATALb1_80e8e0 **)&LDataList)[i].name);
            GameDrawMenuEntry((struct menu_s *)menu, buf);
        }
    }
}
