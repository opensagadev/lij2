#include "../nu2api/nucore/common.h"

struct nufpar_s;

void FUN_00696080(nufpar_s *parser);
void FUN_006960a0(nufpar_s *parser);
void FUN_006960c0(nufpar_s *parser);
void FUN_006960e0(nufpar_s *parser);
void FUN_00696100(nufpar_s *parser);
void FUN_00696120(nufpar_s *parser);
void FUN_00696140(nufpar_s *parser);
void FUN_00696160(nufpar_s *parser);
void FUN_00696180(nufpar_s *parser);
void FUN_006961a0(nufpar_s *parser);
void FUN_006961e0(nufpar_s *parser);
void FUN_00696200(nufpar_s *parser);
void FUN_0067bce0(nufpar_s *parser);

char *g_unk00e6be34[8] = {
    "IDLE_PENDING", "IDLE", "PAUSED_PENDING", "PAUSED", "SEEKING_PENDING", "SEEKING", "PLAYPENDING", "PLAYING",
};

struct Entry00e6bf28 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00e6bf28 g_unk00e6bf28[13] = {
    {"GamePlay", (void *)FUN_00696080},      {"OneShot", (void *)FUN_006960a0},    {"Looping", (void *)FUN_006960c0},
    {"VolumeAdjust", (void *)FUN_006960e0},  {"OnlyLog", (void *)FUN_00696100},    {"Loading", (void *)FUN_00696120},
    {"OutOfMem", (void *)FUN_00696140},      {"MissingSFX", (void *)FUN_00696160}, {"Cleanup", (void *)FUN_00696180},
    {"UnknownSample", (void *)FUN_006961a0}, {"Buffers", (void *)FUN_006961e0},    {"NuMusic", (void *)FUN_00696200},
    {"OnlyPlay", (void *)FUN_0067bce0},
};
