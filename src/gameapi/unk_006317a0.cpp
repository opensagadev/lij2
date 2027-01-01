// from lij1 legogame/unk_00518bf0.cpp

#include "../nu2api/nucore/common.h"
#include <wchar.h>

typedef struct PC_WINDOW_OPTIONS {  // size 0x480
    i32 file_version;               // 0x000
    char file_name[1024];           // 0x004
    u8 unknown_404[4];              // 0x404
    u8 unknown_408;                 // 0x408
    u8 unknown_409[3];              // 0x409
    i32 device_width;               // 0x40c
    i32 device_height;              // 0x410
    i32 client_width;               // 0x414
    i32 client_height;              // 0x418
    i32 window_x;                   // 0x41c
    i32 window_y;                   // 0x420
    i32 refresh_rate;               // 0x424
    u8 verticalsync;                // 0x428
    u8 unknown_429[3];              // 0x429
    i32 multisample;                // 0x42c
    i32 aspect_mode;                // 0x430
    i32 texturequality;             // 0x434
    u8 forcemultithreadedd3d;       // 0x438
    u8 ignorevendorpresets;         // 0x439
    u8 unknown_43a[2];              // 0x43a
    i32 sfxvolume;                  // 0x43c
    i32 musicvolume;                // 0x440
    i32 mastervolume;               // 0x444
    u8 musicenabled;                // 0x448
    u8 unknown_449[3];              // 0x449
    i32 mousesensitivity;           // 0x44c
    u8 inverty;                     // 0x450
    u8 vibration;                   // 0x451
    u8 unknown_452;                 // 0x452
    u8 bloomenabled;                // 0x453
    u8 unknown_454;                 // 0x454
    u8 unknown_455;                 // 0x455
    u8 dofenabled;                  // 0x456
    u8 unknown_457;                 // 0x457
    i32 shadowmethod;               // 0x458
    i32 desiredshadowmethod;        // 0x45c
    u8 shadowsenabled;              // 0x460
    u8 unknown_461[3];              // 0x461
    i32 dynamiclightquality;        // 0x464
    i32 desireddynamiclightquality; // 0x468
    u8 unknown_46c[2];              // 0x46c
    u8 speedblurenabled;            // 0x46e
    u8 unknown_46f;                 // 0x46f
    u8 processcolourenabled;        // 0x470
    u8 unknown_471;                 // 0x471
    u8 edgeaaenabled;               // 0x472
    u8 unknown_473;                 // 0x473
    u8 allowvendorextensions;       // 0x474
    u8 usehires;                    // 0x475
    u8 usehirespending;             // 0x476
    u8 unknown_477[5];              // 0x477
    i32 forceshadermodel;           // 0x47c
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
    void SetClientWidth(i32 value);
    void SetClientHeight(i32 value);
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
    u8 GetUnknown455();
    void SetDofEnabled(u8 value);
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

extern i32 g_unk0103f1a0;
extern i32 g_unk0103f1a4;
extern i32 g_unk0103f1a8;

void PC_WINDOW_OPTIONS::Validate() {
    if (device_width <= 0) {
        device_width = g_unk0103f1a0;
    }
    if (device_height <= 0) {
        device_height = g_unk0103f1a4;
    }
    if (client_width <= 0) {
        client_width = device_width;
    }
    if (client_height <= 0) {
        client_height = device_height;
    }
    if (refresh_rate < 0) {
        refresh_rate = g_unk0103f1a8;
    }
    if (multisample < 0 || multisample >= 5) {
        multisample = 0;
    }
    if (aspect_mode < 0 || aspect_mode > 3) {
        aspect_mode = 3;
    }
    if (texturequality < 0 || texturequality >= 2) {
        texturequality = 1;
    }
    if (sfxvolume < 0 || sfxvolume > 10) {
        sfxvolume = 10;
    }
    if (musicvolume < 0 || musicvolume > 10) {
        musicvolume = 10;
    }
    if (mastervolume < 0 || mastervolume > 10) {
        mastervolume = 10;
    }
    if (shadowmethod < 0 || shadowmethod >= 3) {
        shadowmethod = 2;
    }
    if (desiredshadowmethod < 0 || desiredshadowmethod >= 3) {
        desiredshadowmethod = 2;
    }
    if (dynamiclightquality < 0 || dynamiclightquality >= 3) {
        dynamiclightquality = 2;
    }
    if (desireddynamiclightquality < 0 || desireddynamiclightquality >= 3) {
        desireddynamiclightquality = 2;
    }
    if (forceshadermodel < 0 || forceshadermodel > 3) {
        forceshadermodel = 0;
    }
}
