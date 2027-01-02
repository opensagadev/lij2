#include "../nu2api/nucore/common.h"
#include <stddef.h>

struct nufpar_s;

void pftaScriptMask(struct NuParse *);
void pftaTex(struct NuParse *);
void pftaTexR(struct NuParse *);
void pftaTexAdj(struct NuParse *);
void pftaTexAdjR(struct NuParse *);
void pftaWait(struct NuParse *);
void pftaRate(struct NuParse *);
void pftaOn(struct NuParse *);
void pftaOff(struct NuParse *);
void TextureAnimationLabelPrivate(struct nufpar_s *);
void TextureAnimationGotoPrivate(struct nufpar_s *);
void pftaBtex(struct NuParse *);
void TextureAnimationGosubPrivate(struct nufpar_s *);
void pftaRet(struct NuParse *);
void pftaRepeat(struct NuParse *);
void pftaRepend(struct NuParse *);
void pftaUntiltex(struct NuParse *);
void pftaEnd(struct NuParse *);
void pftaScriptname(struct NuParse *);
void pftaXDef(struct NuParse *);
void TextureAnimationExternalReferencePrivate(struct nufpar_s *);

struct Entry00e191a8 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00e191a8 g_unk00e191a8[22] = {
    {"scriptmask", (void *)pftaScriptMask},
    {"tex", (void *)pftaTex},
    {"texr", (void *)pftaTexR},
    {"texadj", (void *)pftaTexAdj},
    {"texadjr", (void *)pftaTexAdjR},
    {"wait", (void *)pftaWait},
    {"rate", (void *)pftaRate},
    {"on", (void *)pftaOn},
    {"off", (void *)pftaOff},
    {"label", (void *)TextureAnimationLabelPrivate},
    {"goto", (void *)TextureAnimationGotoPrivate},
    {"btex", (void *)pftaBtex},
    {"gosub", (void *)TextureAnimationGosubPrivate},
    {"ret", (void *)pftaRet},
    {"repeat", (void *)pftaRepeat},
    {"repend", (void *)pftaRepend},
    {"untiltex", (void *)pftaUntiltex},
    {"end", (void *)pftaEnd},
    {"scriptname", (void *)pftaScriptname},
    {"xdef", (void *)pftaXDef},
    {"xref", (void *)TextureAnimationExternalReferencePrivate},
    {NULL, NULL},
};

char *g_unk00e19320[33] = {
    "CPU",
    "GPU",
    "CPU / MT wait for RT",
    "CPU / Render Thread Sync",
    "CPU / RT wait for MT",
    "CPU / Render Thread",
    "CPU / Render Thread Callback",
    "CPU / Wait Draw",
    "CPU / FMV Decode",
    "CPU / Physics",
    "CPU / Debris",
    "CPU / Network",
    "CPU / Blend",
    "CPU / Char-Sys",
    "CPU / AI (Pathfinding)",
    "CPU / AI (Object Avoidance)",
    "CPU / AI (Misc.)",
    "CPU / BugPit",
    "CPU / BugPitGridUpdate",
    "CPU / BugPitRender",
    "CPU / BugChar",
    "CPU / BugCharSkinning",
    "CPU / BugCharRender",
    "GPU / Pre Pass",
    "GPU / Main 3D",
    "GPU / Motion Blur",
    "GPU / Debris",
    "GPU / Post Effects (Total)",
    "GPU / Forward Shadow Maps",
    "GPU / Deferred Filter",
    "GPU / Main Filter",
    "GPU / Ring Filter",
    "GPU / Antialias",
};
