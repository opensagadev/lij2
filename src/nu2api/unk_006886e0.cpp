// from saga-pc nu2api/pc_options.cpp

#include "../nu2api/nucore/common.h"
struct nufpar_s;

typedef struct nufpar_s {
    u8 pad00[0x8];
    char file_name[0x100]; // 0x8
    u8 pad108[0x47c];
} NUFPAR;

i32 NuFParGetIntRDP(NUFPAR *parser);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct PC_WINDOW_OPTIONS { // size 0x460
    i32 context;                   // 0x000
    char file_name[1024];          // 0x004
    i32 device_width;              // 0x404
    i32 device_height;             // 0x408
    i32 client_width;              // 0x40c
    i32 client_height;             // 0x410
    i32 window_x;                  // 0x414
    i32 window_y;                  // 0x418
    i32 refresh_rate;              // 0x41c
    i32 multisample;               // 0x420
    i32 aspect_mode;               // 0x424
    i32 sfxvolume;                 // 0x428
    i32 musicvolume;               // 0x42c
    i32 mastervolume;              // 0x430
    u8 musicenabled;               // 0x434
    u8 unknown_435[3];             // 0x435
    i32 mousesensitivity;          // 0x438
    u8 inverty;                    // 0x43c
    u8 vibration;                  // 0x43d
    u8 unknown_43e[2];             // 0x43e
    i32 bloommethod;               // 0x440
    i32 desiredbloommethod;        // 0x444
    u8 bloomenabled;               // 0x448
    u8 unknown_449[3];             // 0x449
    i32 shadowmethod;              // 0x44c
    i32 desiredshadowmethod;       // 0x450
    u8 shadowsenabled;             // 0x454
    u8 speedblursupported;         // 0x455
    u8 speedblurenabled;           // 0x456
    u8 usehires;                   // 0x457
    u8 usehirespending;            // 0x458
    u8 option459;                  // 0x459
    u8 unknown_45a[2];             // 0x45a
    i32 forceshadermodel;          // 0x45c
    PC_WINDOW_OPTIONS();
    void SetWidth(i32 value);
    void SetHeight(i32 value);
    void SetDeviceWidth(i32 value);
    void SetDeviceHeight(i32 value);
    void SetRefresh(i32 value);
    void SetMultisample(i32 value);
    void SetSfxVolume(i32 value);
    void SetMusicVolume(i32 value);
    void SetMasterVolume(i32 value);

    i32 GetSfxVolume() {
        return sfxvolume;
    }

    i32 GetMusicVolume() {
        return musicvolume;
    }

    i32 GetMasterVolume() {
        return mastervolume;
    }

    i32 GetAspectMode() {
        return aspect_mode;
    }

    void SetMusicEnabled(u8 value);
    void SetBloomMethod(i32 value);
    void SetShadowMethod(i32 value);

    i32 GetShadowMethod() {
        return shadowmethod;
    }

    i32 GetForceShaderModel() {
        return forceshadermodel;
    }

    void SetSpeedBlurSupported(u8 value);
    void Save();
    void Defaults();
    void Validate();
    void InitializePath();
    void Load();
    void SetDesiredBloomMethod(i32 value);
    void SetDesiredShadowMethod(i32 value);
    void SetSpeedBlurEnabled(u8 value);
    void SetUseHires(u8 value);
    void SetOption459(u8 value);
    void SetWindowX(i32 value);
    void SetWindowY(i32 value);
    i32 GetDeviceWidth();
    i32 GetDeviceHeight();
    i32 GetRefresh();
    i32 GetMultisample();
    i32 GetBloomMethod();
    i32 GetDesiredBloomMethod();
    i32 GetDesiredShadowMethod();
    u8 GetSpeedBlurSupported();
    i32 GetClientWidth();
    i32 GetClientHeight();
    i32 GetWindowX();
    i32 GetWindowY();
    void SetMouseSensitivity(i32 value);
    void SetInvertY(u8 value);
    void SetVibration(u8 value);
    void SetForceShaderModel(i32 value);

    void SetAspectMode(i32);
    void SetShadowsEnabled(u8);
    void SetBloomEnabled(u8);
    void SetUseHiresPending(u8);
    u8 IsBloomEnabled();
    u8 AreShadowsEnabled();
    u8 IsSpeedBlurEnabled();
    u8 IsHiresEnabled();
    u8 IsHiresPending();
    u8 fun_00509080();
} PC_WINDOW_OPTIONS;

extern "C" PC_WINDOW_OPTIONS PcWindowOptions;
extern PC_WINDOW_OPTIONS PcWindowOptions;

void PCOptionsReadFileVersion(NUFPAR *parser) {
    PcWindowOptions.context = NuFParGetIntRDP(parser);
}

void PCOptionsReadScreenWidth(NUFPAR *parser) {
    PcWindowOptions.device_width = NuFParGetIntRDP(parser);
}

void PCOptionsReadScreenHeight(NUFPAR *parser) {
    PcWindowOptions.device_height = NuFParGetIntRDP(parser);
}

void PCOptionsReadWindowWidth(NUFPAR *parser) {
    PcWindowOptions.client_width = NuFParGetIntRDP(parser);
}

void PCOptionsReadWindowHeight(NUFPAR *parser) {
    PcWindowOptions.client_height = NuFParGetIntRDP(parser);
}

void PCOptionsReadWindowLeft(NUFPAR *parser) {
    PcWindowOptions.window_x = NuFParGetIntRDP(parser);
}

void PCOptionsReadWindowTop(NUFPAR *parser) {
    PcWindowOptions.window_y = NuFParGetIntRDP(parser);
}

void PCOptionsReadScreenRefreshRate(NUFPAR *parser) {
    PcWindowOptions.refresh_rate = NuFParGetIntRDP(parser);
}

void PCOptionsReadFSAA(NUFPAR *parser) {
    PcWindowOptions.multisample = NuFParGetIntRDP(parser);
}

void PCOptionsReadWidescreen(NUFPAR *parser) {
    PcWindowOptions.aspect_mode = NuFParGetIntRDP(parser);
}

void PCOptionsReadSFXVolume(NUFPAR *parser) {
    PcWindowOptions.sfxvolume = NuFParGetIntRDP(parser);
}

void PCOptionsReadMusicVolume(NUFPAR *parser) {
    PcWindowOptions.musicvolume = NuFParGetIntRDP(parser);
}

void PCOptionsReadMasterVolume(NUFPAR *parser) {
    PcWindowOptions.mastervolume = NuFParGetIntRDP(parser);
}

void PCOptionsReadMouseSensitivity(NUFPAR *parser) {
    PcWindowOptions.mousesensitivity = NuFParGetIntRDP(parser);
}

void PCOptionsReadInvertY(NUFPAR *parser) {
    PcWindowOptions.inverty = NuFParGetIntRDP(parser) > 0;
}

void PCOptionsReadVibration(NUFPAR *parser) {
    PcWindowOptions.vibration = NuFParGetIntRDP(parser) > 0;
}

void PCOptionsReadBloomEnabled(NUFPAR *parser) {
    PcWindowOptions.bloomenabled = NuFParGetIntRDP(parser) > 0;
}

void PCOptionsReadDesiredShadowMethod(NUFPAR *parser) {
    PcWindowOptions.desiredshadowmethod = NuFParGetIntRDP(parser);
}

void PCOptionsReadShadowsEnabled(NUFPAR *parser) {
    PcWindowOptions.shadowsenabled = NuFParGetIntRDP(parser) > 0;
}

void PCOptionsReadSpeedBlurEnabled(NUFPAR *parser) {
    PcWindowOptions.speedblurenabled = NuFParGetIntRDP(parser) > 0;
}

void PCOptionsReadUseHires(NUFPAR *parser) {
    PcWindowOptions.usehires = NuFParGetIntRDP(parser) > 0;
}

void PCOptionsReadUseHiresPending(NUFPAR *parser) {
    PcWindowOptions.usehirespending = NuFParGetIntRDP(parser) > 0;
}

void PCOptionsReadForceShaderModel(NUFPAR *parser) {
    PcWindowOptions.forceshadermodel = NuFParGetIntRDP(parser);
}
