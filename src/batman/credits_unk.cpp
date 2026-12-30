// from lb1 batman/credits_unk.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/anim_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/playerprogress_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

struct V3 {
    int x, y, z;
};

#include "../gameapi/fadesys_unk.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include <string.h>

struct Unk4a64e0Entry {
    i16 id;
    u8 b2;
    u8 b3;
};

struct Unk4a6580Area {
    char dir[0x40];
    char file[0x78 - 0x40];
    i16 s78; // text id
    i16 s7a;

    union {
        u32 flags; // 0x7c

        struct {
            u32 : 2;
            u32 bonus_area : 1;
        };
    };

    u8 pad80[0x8e - 0x80];
    i8 b8e;
    u8 pad8f[0xa0 - 0x8f];
    i16 first_line; // 0xa0
    u8 line_count;  // 0xa2
    u8 pada3[0xac - 0xa3];
    Unk4a64e0Entry *hub_ids;
    void *player_item_types; // 0xb0
    u8 padb4[0xbc - 0xb4];
};

struct Unk4a84c0Cd2 {
    u8 pad0[0xa8];
    f32 fa8;
    f32 fac;
    u8 padb0[0x221 - 0xb0];
    i8 b221;
};

struct Unk4a6580Cdata {
    u32 f0;
    u32 flags;
    u32 f8;
    u32 fc;
    i32 f10;
    u8 pad14[0x24 - 0x14];
    Unk4a84c0Cd2 *p24;
    u8 pad28[0x34 - 0x28];
    f32 f34;
    u8 pad38[0x48 - 0x38];
};

struct Unk4a6580Gc {
    i32 f0;
    u8 pad4[0x140 - 4];
    i32 f140;
    u8 pad144[0x158 - 0x144];
    u32 f158;
    u8 pad15c[0x214 - 0x15c];
    i8 b214;
    u8 pad215[0x240 - 0x215];
};
struct AREADATA_s;

struct TitleFade {
    f32 x, y, z, t0, t1;
};
struct GRVLevelEnt;
struct GIZOBSTACLE_s;
struct Unk0050d450Area;
struct Unk601a40Obj;

struct Unk4a84c0Mp4 {
    u8 pad0[0x1a0];
    u8 f1a0;
};

struct Unk4a84c0Model {
    i16 id;
    u8 b2;
    u8 loaded;
    Unk4a84c0Mp4 *p4;
    i32 pad8;
    i32 *anims;
};

struct AREAFIXUP {
    char *name;
    void *area;
};
struct Unk009cac90Area;
struct CableWorldInner;
extern Unk4a6580Area *g_unk00aca564;
extern AREADATA_s *g_unk00aca568;
extern char *g_unkaca56c;
extern AREADATA_s *AREA_9ca8d0;
extern AREADATA_s *AREA_9ca8d4;
extern AREADATA_s *g_unk009ca8d8;
extern AREADATA_s *AREA_9ca8dc;
extern AREADATA_s *AREA_9ca8e0;
extern Unk009cac90Area *g_unk009ca8e4;
extern char *AREA_9ca8e8;
extern AREADATA_s *AREA_9ca8ec;
extern AREADATA_s *AREA_9ca8f0;
extern AREADATA_s *AREA_9ca8f4;
extern AREADATA_s *AREA_9ca8f8;
extern AREADATA_s *AREA_9ca8fc;
extern CableWorldInner *AREA_9ca900;
extern i32 g_unk009ca904;
extern AREADATA_s *AREA_9ca908;
extern AREADATA_s *AREA_9ca90c;
extern Unk009cac90Area *g_unk009ca910;
extern AREADATA_s *AREA_9ca914;
extern AREADATA_s *AREA_9ca918;
extern AREADATA_s *AREA_9ca91c;
extern AREADATA_s *AREA_9ca920;
extern AREADATA_s *AREA_9ca924;
extern char *AREA_9ca928;
extern AREADATA_s *AREA_9ca92c;
extern AREADATA_s *AREA_9ca930;
extern Unk009cac90Area *g_unk009ca934;
extern char *AREA_9ca938;
extern AREADATA_s *AREA_9ca93c;
extern AREADATA_s *AREA_9ca940;
extern AREADATA_s *AREA_9ca944;
extern AREADATA_s *AREA_9ca948;
extern AREADATA_s *AREA_9ca94c;

char g_unk00851578[56] = {-62, -89, 0, 0,  83, 110, 105, 112, 101, 114, 65, 114, 101, 97, 0, 0, 0,    0, 0,
                          0,   0,   0, 64, 63, 0,   0,   0,   0,   0,   0,  -24, 64,  0,  0, 0, 0,    0, 0,
                          0,   0,   0, 0,  0,  -96, -86, -86, 26,  64,  0,  0,   0,   0,  0, 0, -106, 66};
f32 g_unk0093fa14 = -0.85f;
f32 g_unk0093fa18 = -0.85f;
i32 g_unk0093fa1c = 6;
volatile i32 g_unk0093fa20 = 1;
f32 g_unk0093fa24 = 0.5f;
TitleFade g_unk0093fa28[2] = {
    {0.0f, 0.0f, 0.0f, 1.5f, 3.0f},
    {2.5f, 0.0f, 0.0f, 2.25f, 3.0f},
};
i32 g_unk0093fa50 = 15;
f32 g_unk0093fa54 = 0.075f;
f32 g_unk0093fa58 = 0.475f;
char *g_unk0093fa5c = "LoadScreen_Blip";
i32 g_unk0093fa60 = -1;
i32 g_unk0093fa64 = -1;
f32 g_unk0093fa8c = -0.35f;
f32 g_unk0093fa90 = -0.25f;
f32 g_unk0093fa94 = -0.3f;
i32 g_unk0093fa98 = 1;
f32 g_unk0093fa9c = 20.0f;
f32 g_unk0093faa0 = 30.0f;
f32 g_unk0093faa4 = 0.75f;
f32 g_unk0093fc68 = 2.5f;
f32 g_unk0093fc6c = 1.0f;
AREAFIXUP g_unk00940990[36] = {{"main_intro", &g_unk00aca568},
                               {"batcave", &g_unk00aca564},
                               {"gothamstreets", &AREA_9ca8d0},
                               {"factory", &AREA_9ca8d4},
                               {"streetschase", &g_unk009ca8d8},
                               {"botanicgardens", &AREA_9ca8dc},
                               {"fortblox", &AREA_9ca8e0},
                               {"rooftops", &g_unk009ca8e4},
                               {"theharbour", &AREA_9ca8e8},
                               {"sewers", &AREA_9ca8ec},
                               {"zoo", &AREA_9ca8f0},
                               {"arctic", &AREA_9ca8f4},
                               {"chemicalworks", &AREA_9ca8f8},
                               {"fairground", &AREA_9ca8fc},
                               {"rooftopflight", &AREA_9ca900},
                               {"slums", &g_unk009ca904},
                               {"cathedral", &AREA_9ca908},
                               {"evilstreets", &AREA_9ca90c},
                               {"evilicecream", &g_unk009ca910},
                               {"botanicvillain", &AREA_9ca914},
                               {"waynevillain", &AREA_9ca918},
                               {"fortbloxvillain", &AREA_9ca91c},
                               {"evil_docks", &AREA_9ca920},
                               {"roofbottoms", &AREA_9ca924},
                               {"evilharbour", &AREA_9ca928},
                               {"nastysewers", &AREA_9ca92c},
                               {"evilarctic", &AREA_9ca930},
                               {"fairgroundbad", &g_unk009ca934},
                               {"flight", &AREA_9ca938},
                               {"gallery", &AREA_9ca93c},
                               {"evilslums", &AREA_9ca940},
                               {"evilcathedral", &AREA_9ca944},
                               {"gameoutro", &g_unkaca56c},
                               {"WayneManor", &AREA_9ca948},
                               {"ArkhamAsylum", &AREA_9ca94c}};
f32 g_unk00940ee0 = 0.5f;
u32 g_unk00940ee4 = 1;
ANIMPACKET_s g_unk009c9f78 = {0};
GameObject_s *g_unk009c9fd0[8] = {0};
nuinstanim_s *g_unk009c9ff0[4] = {0};
i32 FreePlayResidentCount = 0;
ANIMPACKET_s g_unk009ca0e0 = {0};
GIZOBSTACLE_s *g_fa0[8] = {0};
i32 g_unk009ca148[2] = {0};
f32 g_unk009ca150 = 0.0f; // length of the fade out
i32 g_unk009ca154 = 0;
i32 FreePlayBonusCount = 0;
i32 g_unk009ca15c = 0;
Unk0050d450Area *g_unk009ca160[8] = {0};
GIZMO_s *g_unk009ca180[12] = {0};
u32 g_unk009ca1b0[2] = {0};
f32 g_unk009ca1b8 = 0.0f; // seconds this loading screen has run
i32 g_unk009ca1bc[8] = {0};
i32 g_unk009ca1dc = 0;
i32 g_unk009ca1e0[16] = {0};
Unk601a40Obj *g_unk009ca220 = 0;
volatile i32 g_unk009ca224 = 0;
i32 g_unk009ca22c[4] = {0};
GIZMOBLOWUP_s *g_unk00f0f434[9] = {0};
f32 g_unk00f0ece0 = 0.0f;
GIZAIMESSAGE_s *g_unk009ca264[8] = {0};
i32 g_unk009ca284[4] = {0};
i32 g_unk009ca294 = 0;
f32 g_unk009ca298 = 0.0f; // what is left of it
i32 g_unk009ca29c[8] = {0};
i32 g_unk009ca2bc[8] = {0};
AILOCATOR_s *g_unk009ca2dc[8] = {0};
nuhspecial_s LevHSpecial[88] = {0};
__declspec(align(16)) numtx_s g_unk009ca720 = {0};
LEVELDATA_s *BatcaveLevels[6] = {0};
i32 g_unk009ca7bc = 0;
i32 g_unk009ca7c0 = 0;
LEVELDATA_s *g_unk009ca7c4 = 0;
LEVELDATA *g_unk009ca7c8 = 0;
LEVELDATA_s *g_unk009ca7cc = 0;
LEVELDATA *g_unk009ca7d0 = 0;
LEVELDATA *g_unk009ca7d4 = 0;
LEVELDATA *g_unk009ca7d8 = 0;
i32 g_unk009ca7dc = 0;
LEVELDATA *g_unk009ca7e0 = 0;
LEVELDATA *g_unk009ca7e4 = 0;
LEVELDATA *g_unk009ca7e8 = 0;
LEVELDATA *g_unk009ca7ec = 0;
void *g_unk009ca7f0 = 0;
void *g_unk009ca7f4 = 0;
char *g_unk009ca7f8 = 0;
LEVELDATA *g_unk009ca7fc = 0;
LEVELDATA *g_unk009ca800 = 0;
i32 g_unk009ca814 = 0;
LEVELDATA *g_unk009ca818 = 0;
char *g_unk009ca81c = 0;
LEVELDATA *g_unk009ca820 = 0;
LEVELDATA *g_unk009ca824 = 0;
char *g_unk009ca828 = 0;
LEVELDATA *g_unk009ca82c = 0;
LEVELDATA_s *g_unk009ca838 = 0;
LEVELDATA *g_unk009ca83c = 0;
char *g_unk009ca840 = 0;
LEVELDATA *g_unk009ca844 = 0;
LEVELDATA *g_unk009ca848 = 0;
LEVELDATA_s *g_unk009ca84c = 0;
LEVELDATA *g_unk009ca850 = 0;
i32 g_unk009ca854 = 0;
LEVELDATA *g_unk009ca858 = 0;
i32 g_unk009ca868 = 0;
LEVELDATA *g_unk009ca86c = 0;
void *g_unk009ca874 = 0;
LEVELDATA *g_unk009ca87c = 0;
char *g_unk009ca880 = 0;
LEVELDATA *g_unk009ca884 = 0;
LEVELDATA *g_unk009ca888 = 0;
char *g_unk009ca88c = 0;
void *g_unk009ca890 = 0;
i32 g_unk009ca894 = 0;
LEVELDATA *g_unk009ca898 = 0;
LEVELDATA *g_unk009ca89c = 0;
void *g_unk009ca8a0 = 0;
char *g_unk009ca8a4 = 0;
i32 g_unk009ca8a8 = 0; // the crane level's area
LEVELDATA *g_unk009ca8ac = 0;
LEVELDATA *g_unk009ca8b0 = 0;
LEVELDATA *g_unk009ca8b4 = 0;
i32 g_unk009ca8b8 = 0;
LEVELDATA *g_unk009ca8bc = 0;
u32 g_unk009ca8c0 = 0;
LEVELDATA_s *g_unk009ca8c4 = 0;
LEVELDATA *g_unk009ca8c8 = 0;
void *g_unk009ca8cc = 0;
AREADATA_s *AREA_9ca8d0 = 0;
AREADATA_s *AREA_9ca8d4 = 0;
AREADATA_s *g_unk009ca8d8 = 0;
AREADATA_s *AREA_9ca8dc = 0;
AREADATA_s *AREA_9ca8e0 = 0;
Unk009cac90Area *g_unk009ca8e4 = 0;
char *AREA_9ca8e8 = 0;
AREADATA_s *AREA_9ca8ec = 0;
AREADATA_s *AREA_9ca8f0 = 0;
AREADATA_s *AREA_9ca8f4 = 0;
AREADATA_s *AREA_9ca8f8 = 0;
AREADATA_s *AREA_9ca8fc = 0;
CableWorldInner *AREA_9ca900 = 0;
i32 g_unk009ca904 = 0;
AREADATA_s *AREA_9ca908 = 0;
AREADATA_s *AREA_9ca90c = 0;
Unk009cac90Area *g_unk009ca910 = 0;
AREADATA_s *AREA_9ca914 = 0;
AREADATA_s *AREA_9ca918 = 0;
AREADATA_s *AREA_9ca91c = 0;
AREADATA_s *AREA_9ca920 = 0;
AREADATA_s *AREA_9ca924 = 0;
char *AREA_9ca928 = 0;
AREADATA_s *AREA_9ca92c = 0;
AREADATA_s *AREA_9ca930 = 0;
Unk009cac90Area *g_unk009ca934 = 0;
char *AREA_9ca938 = 0;
AREADATA_s *AREA_9ca93c = 0;
AREADATA_s *AREA_9ca940 = 0;
AREADATA_s *AREA_9ca944 = 0;
AREADATA_s *AREA_9ca948 = 0;
AREADATA_s *AREA_9ca94c = 0;
i32 FreePlayModelCount = 0;
i32 Credits_SpecialCount = 0;
GRVLevelEnt *LevelProgressData = 0;
i32 g_unk009ca95c = 0;
i32 LevelChangesInArea = 0;
char *g_unk009ca964 = 0;
struct Unk4a84c0Model *g_unk009ca968 = 0;
static Unk4a6580Cdata *g_unk009ca96c = 0;
static Unk4a6580Gc *g_unk009ca970 = 0;
f32 g_unk009ca978 = 0.0f;
Unk4a84c0Model *g_unk009ca97c = 0;
Unk4a6580Cdata *g_unk009ca980 = 0;
Unk4a6580Gc *g_unk009ca984 = 0;
i32 g_unk009ca988 = 0;
f32 g_unk009ca98c = 0.0f;
i32 g_unk009ca990 = 0;
i32 g_unk009ca994 = 0;
i32 g_unk009ca998 = 0;
i32 g_unk009ca99c = 0;
char g_unk009ca9a0[8] = {0};
f32 g_unk009ca9a8 = 0.0f;
static f32 g_unk009cabb8 = 0.0f;
f32 g_unk009cabbc = 0.0f;

extern i32 g_unk00940f40;

extern PcGlobalLightingState PCGlobalLightingState;
void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);

struct Unk4a84c0Vec {
    f32 x, y, z;
};

void NuRndrSetAmbientLightPS(NUVEC *colour);

static __declspec(noinline) i32 Unk_004a6440(Unk4a84c0Vec *colour) {
    (*(Unk4a84c0Vec *)&PCGlobalLightingState.ambient) = *colour;
    return ((i32(*)(nuvec_s *))NuRndrSetAmbientLightPS)((nuvec_s *)colour);
}

// Keeps Unk_004a6440 alive and static until its caller is in this file.
i32 Unk_InlineUser_004a6440(Unk4a84c0Vec *colour) {
    return Unk_004a6440(colour);
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Episode data entries indexed by WORLDINFO_s::i2974; bit 0 of +0x1b
// selects hero vs villain.
struct EDATA_s {
    u8 pad0[0x1b];
    u8 flags1b; // 0x1b
    u8 pad1[0x20 - 0x1c];
};

struct Unk_LastAData {
    u8 pad0[0x8e];
    char b8e; // 0x8e
};

extern EDATA_s *EDataList;
extern i32 EPISODECOUNT;
Unk_LastAData *LastAData;
extern f32 LevTime[16];

extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);
struct APICHARACTERMODELLIST;
extern APICHARACTERMODELLIST FreePlayModelList[];
extern i16 PlayerList[8];

union variptr_u;
extern variptr_u characterbuffer_base;
extern variptr_u characterbuffer_ptr;
extern variptr_u characterbuffer_end;
extern i32 CHARACTERBUFFERSIZE;

class InteractiveDisplay {
  public:
    static i32 m_bForceAllVisible;
};

i32 InteractiveDisplay::m_bForceAllVisible;

struct Unk4a6580Coll {
    u8 *list;
    u16 pad4;
    u16 count;
};
struct Unk4a6580Coll;
struct COLLECTION_s;
struct EXTRAMODEL_s;

extern i32 g_unk009c90a4;

struct HubArcadeEntry {
    i16 *text;
    i8 index;
    u8 count;
};

extern HubArcadeEntry HubArcadeEntries[5];

struct HubArcadeMode { // also in hub_unk.cpp, which defines the table
    i16 *text;
    u32 target;
    u32 flags;
};

extern HubArcadeMode HubArcadeModes[];
extern AREADATA_s *ADataList;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern u32 g_unk00acb834;
extern EXTRAMODEL_s *g_unk009363ac;
struct HubCollectionView;
extern HubCollectionView MiniKitCollection;
struct GameObject_s;
extern GameObject_s *Player[32];
extern i32 Collection_Got(i32 id);
i32 FUN_00640aa0(struct Unk640aa0List *list, u32 mask, u32 value, i16 *out, i32 *first, i32 *second, i32 unused);
i32 Ability_InModelList(APICHARACTERMODELLIST_s *list, u32 ability, i32 *index);
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count, EXTRAMODEL_s *extra, i16 *out, i32 max);
i32 FUN_006204d0(u32 mask, u8 *list, i32 flag);
COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);
void Unk_004a6260(i32 a, i32 b);
void Unk_004a6260(i32 a, i32 b);

static void Credits_Init_Game(WORLDINFO_s *world) {
    char name[64];

    if (world->scn148 != 0 && world->i2974 != -1) {
        Credits_SpecialCount = 0;
        for (i32 j = 0; j < 3; j++) {
            for (i32 i = 0; i < 6; i++) {
                if (EDataList[world->i2974].flags1b & 1) {
                    NuSPrintf(name, "hero_%i", i + 1);
                } else {
                    NuSPrintf(name, "villain_%i", i + 1);
                }
                if (NuSpecialFind(world->scn148, &LevHSpecial[20 + Credits_SpecialCount], name, 1) != 0) {
                    NuSpecialSetVisibility(&LevHSpecial[20 + Credits_SpecialCount], 0);
                }
                Credits_SpecialCount++;
            }
        }
    }
    LevTime[0] = LevTime[1] = 0.0f;
}

extern const i32 g_unk0085ad44;
void FUN_00434120(void);

static void Titles_GetName(char *name, char *name2) {
    switch (Text_Language) {
        case 5:
            NuStrCpy(name, "titles_french");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_french");
            }
            break;
        case 4:
            NuStrCpy(name, "titles_german");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_german");
            }
            break;
        case 7:
            NuStrCpy(name, "titles_italian");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_italian");
            }
            break;
        case 6:
            NuStrCpy(name, "titles_spanish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_spanish");
            }
            break;
        case 10:
            NuStrCpy(name, "titles_danish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_danish");
            }
            break;
        default:
            if (Text_Language == 3) {
                NuStrCpy(name, "titles_us");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_us");
                }
            } else {
                NuStrCpy(name, "titles_uk");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_uk");
                }
            }
            break;
    }
}

struct SCENESPECIALPROGRESS {
    u32 a;
    u32 b;
};

struct SCENEPROGRESS {
    SCENESPECIALPROGRESS specials[1];
};

int NuSpecialGetNumSpecials(nugscn_s *scene);
int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags);
void NuSpecialGetNext(nuhspecial_s *special);
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
struct GIZMOBLOWUP_s;
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 GetMenuID();
i32 NuSpecialExistsFn(nuhspecial_s *special);

extern i32 GAMEDEMO;
extern i16 id_DEFAULTCHARACTER[2];
extern f32 g_unk009cadec;
extern i32 g_unk009cacc4;
extern i32 g_unk009cae54;
void SetPlayerIDs(i32 id0, i32 id1);
void Door_Reset(void);
void BackDrop_ResetColours(void);

static void Titles_Init(WORLDINFO_s *world) {
    char names[2][0x40];
    i32 i;

    if (g_unk0085ad44 == 0) {
        FUN_00434120();
    }
    Titles_GetName(names[0], names[1]);
    NuStrCpy(names[0], "titles1");
    for (i = 0; i < 2; i++) {
        if (NuSpecialFind(world->scn140, &LevHSpecial[i], names[i], 1) == 0) {
            NuSpecialFind(world->scn148, &LevHSpecial[i], names[i], 1);
        }
    }
    g_unk00f0ece0 = (*(f32 *)&g_unk00f0f434[8]) = 1.0f;
    if (GAMEDEMO != 0) {
        GAMEDEMO = 1;
    } else {
        SetPlayerIDs(id_DEFAULTCHARACTER[0], id_DEFAULTCHARACTER[1]);
    }
    Door_Reset();
    g_unk009cadec = 1.0f;
    if (GAMEDEMO == 0) {
        PlayerProgress[1].active = 0;
        PlayerProgress[0].active = 0;
        g_unk009cacc4 = 0;
        g_unk009cae54 = 0;
    }
    BackDrop_ResetColours();
}

void Titles_Update(WORLDINFO_s *world) {
    if (NuSpecialExistsFn(&LevHSpecial[0]) != 0) {
        i32 menu = GetMenuID();
        f32 target = (menu == -1 || menu == 0 || menu == 1) ? 1.0f : 0.0f;
        (*(f32 *)&g_unk00f0f434[8]) = SeekLinearF((*(f32 *)&g_unk00f0f434[8]), target, FRAMETIME + FRAMETIME);
    }
    g_unk00f0ece0 = SeekLinearF(g_unk00f0ece0, 1.0f, FRAMETIME + FRAMETIME);
    LevTime[1] = (GetMenuID() == 0 && GameTimer.time_elapsed >= 4.0f) ? 1.0f : 0.0f;
    LevTime[0] = SeekLinearF(LevTime[0], LevTime[1], FRAMETIME + FRAMETIME);
}

struct nucamera_s;
extern nucamera_s *pNuCam;
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
void NuCameraSet(i32 a);

static void Titles_Draw(void *world) {
    NUMTX saved;
    f32 savedFov;
    f32 alpha = g_unk009cadec * g_unk00f0ece0 * (1.0f - NuSinApprox(0x4000 - (i32)((*(f32 *)&g_unk00f0f434[8]) * -16384.0)));

    if (alpha <= 0.0f) {
        return;
    }
    savedFov = pNuCam->fov;
    saved = pNuCam->mtx;
    pNuCam->mtx = numtx_identity;
    pNuCam->fov = 0.75f;
    NuCameraSet((i32)pNuCam);
    for (i32 i = 0; i < 2; i++) {
        if (NuSpecialExistsFn(&LevHSpecial[i]) != 0) {
            NUVEC pos;
            pos.x = 0.0f;
            pos.y = 0.5f;
            pos.z = 1.0f;
            f32 a;
            if (GameTimer.time_elapsed < g_unk0093fa28[i].t1) {
                f32 f;
                if (GameTimer.time_elapsed < g_unk0093fa28[i].t0) {
                    f = 1.0f;
                } else if (GameTimer.time_elapsed < g_unk0093fa28[i].t1) {
                    f = 1.0f - NuSinApprox((i32)((GameTimer.time_elapsed - g_unk0093fa28[i].t0) /
                                                 (g_unk0093fa28[0].t1 - g_unk0093fa28[i].t0) * 16384.0));
                } else {
                    f = 0.0f;
                }
                pos.x = g_unk0093fa28[i].x * f + 0.0;
                pos.y = g_unk0093fa28[i].y * f + 0.5;
                pos.z = g_unk0093fa28[i].z * f + 1.0f;
                a = 1.0f - f;
            } else {
                a = 1.0f;
            }
            DrawPanel3DObject(pos.x, pos.y, pos.z, 0.6f, 0.6f, 0.6f, 0, 0, 0, &LevHSpecial[i], 0, a * alpha);
        }
    }
    pNuCam->mtx = saved;
    pNuCam->fov = savedFov;
    NuCameraSet((i32)pNuCam);
}

struct UnkBitWorld {
    u8 pad00[0x4e0 - 0x0];
    u32 bits[4]; // 0x4e0
};

i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear) {
    if (world != 0 && index < 0x80) {
        if (clear != 0) {
            world->bits[index >> 5] &= ~(1 << (index & 0x1f));
        } else {
            world->bits[index >> 5] |= 1 << (index & 0x1f);
        }
        return 1;
    }
    return 0;
}

void Particles_SetDebrisAlwaysOn(char *name, i32 on);
extern char g_credits_flags[0x80];

void Credits_FillFlags(char *p) {
    if (p != NULL) {
        for (int i = 0; i < 0x80; i++) {
            g_credits_flags[i] = (((u32 *)(p + 0x4e0))[(u32)i >> 5] & (1u << (i & 0x1f))) == 0;
        }
    } else {
        memset(g_credits_flags, 1, 0x80);
    }
}

struct Unk4a7630Progress {
    u8 pad00[0x420 - 0x0];
    char disabled_effect_names[12][16]; // 0x420
};

i32 FUN_00566880(Unk4a7630Progress *progress, char *name, i32 visible) {
    i32 i;

    if (progress != NULL && name != NULL && NuStrLen(name) < 16) {
        for (i = 0; i < 12; ++i) {
            if (NuStrICmp(progress->disabled_effect_names[i], name) == 0) {
                break;
            }
        }
        if (i < 12) {
            if (visible != 0) {
                progress->disabled_effect_names[i][0] = '\0';
                return 2;
            }
            return 3;
        }
        if (visible == 0) {
            for (i = 0; i < 12; ++i) {
                if (progress->disabled_effect_names[i][0] == '\0') {
                    break;
                }
            }
            if (i < 12) {
                NuStrCpy(progress->disabled_effect_names[i], name);
            }
            return 1;
        }
    }
    return 0;
}

void CreditsClearDebris(char *obj) {
    if (obj) {
        char *p = obj + 0x420;
        for (int i = 0; i < 12; i++) {
            if (*p) {
                Particles_SetDebrisAlwaysOn(p, 0);
            }
            p += 0x10;
        }
    }
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern f32 g_unk00963450;
extern f32 g_unk0096345c;

// 0xdc-byte entries of WORLDINFO_s::processors.
struct LEVELSCRIPTPROCESS_s {
    char name[0x10]; // 0x00

    struct {
        u8 pad0[0x14];
        f32 params[4]; // 0x24
        u8 pad24[0xcc - 0x24];
    } processor; // 0x10, AISCRIPTPROCESS
};

struct LEVEL_PROGRESS_SCRIPT {
    char name[0x10];
    f32 params[4];
};

struct LEVEL_PROGRESS {
    u8 pad0[0x2828];
    LEVEL_PROGRESS_SCRIPT scripts[32]; // 0x2828
};

void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ClearProgress(i32 index);

extern i32 g_unk009629c4;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern i32 g_unk00aca418;
extern i32 g_unk00aca420;
extern i32 g_unk00aca424;
extern i32 g_unk00aca42c;
extern i32 g_unk00aca430;
extern i32 g_unk00aca434;
extern i32 g_unk00aca43c;
extern i32 Arcade_PlayerKills[2];
extern i32 g_unk00aca448[2];
extern i32 g_unk00aca454;
extern i32 g_unk00aca458;
extern u32 g_itemMask;
extern i32 g_unk00ab0854;
extern i32 g_unk00ab086c;
extern i32 Door_UseCutCam;

extern i32 LevSafePlatID[2];
struct GameObject_s;
struct nuinstanim_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct GIZAIMESSAGE_s;
struct AILOCATOR_s;
extern u8 LevLock[16];
extern i32 g_unk0105b528[4];
struct AIANTINODE;
extern AIANTINODE dynamic_antinodes[64];

struct Unk4a7e70Dialog {
    char pad0[0xa0];
    i16 first_line;
    u8 line_count;
};

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                 u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha, i32 limit,
                                 char a18);
int TextTrueCharLength(void *src);
i32 FUN_0073c990(f32 v);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
void PlaySfx(char *name, nuvec_s *position);
float NuFmod(float a, float b);
extern char **TTab;

extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;
extern i32 g_unk009629c4;
extern i32 g_unk00aca34c;
extern nugscn_s *vehicle_scene;
extern nugscn_s *area_scene;
extern nugscn_s *big_icon_scene;
void FreeTorpedoPacket(struct TORPEDOPACKET **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);
i32 Customiser_GetUnk00acacf4(void);
void CustomiserFlushMaterials(i32 a);
void FUN_00612c20(struct CustOwner00612c20 *owner);
void APIDumpCharacterModels(i32 mode);
void IconScenes_Dump();
void CharScenes_AreaDump();
void NuGScnRemove(nugscn_s *scene);
void Particles_DumpAreaPage();

struct Obj4a9b20 {
    char pad0[0x1f8];
    u32 f1f8;
    u8 f1fc;
    char pad1[0x114c - 0x1fd];
    void *f114c;
    char pad2[0x1648 - 0x1150];
};

extern GameObject_s *Obj;

struct Unk4a8340Level {
    char pad0[0x62];
    i16 index; // 0x62
    u32 f64;
    char pad68[0xab - 0x68];
    i8 area; // 0xab
    char padac[0x150 - 0xac];
};

struct Unk4a8340Entry {
    char pad0[0x7c];
    u32 flags;
    char pad80[0x94 - 0x80];
    i16 s94;
    char pad96[0xbc - 0x96];
};
struct AREADATA_s;
extern i32 FreePlay;
struct LEVELDATA_s;
extern LEVELDATA_s *LastLData;
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;

struct Unk4a84c0Model;

// The first 0x280 bytes of a GameObject_s (saga APIOBJECT).
struct Unk4a84c0Api {
    i32 pad0[0x14];
    Unk4a84c0Model *model;          // 0x50
    Unk4a6580Cdata *character_data; // 0x54
    i32 pad58[0x8a];
};
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct Set41e6f0;
struct Unk42a990Obj;
struct Unk42a990Mtx;
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 flag);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet);
void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
i32 FUN_0059b990(void *model, void *character_data, void *animation, void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints, i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void FUN_00425ed0(i32 slot, CHARACTERMODEL_s *model, ANIMPACKET_s *packet, i32 anim, u16 angle, nuvec_s *pos, u32 layers, GameObject_s *obj,
                  nuhspecial_s *special, f32 extra_scale);
void FUN_0041e6f0(i32 *out, i32 *count, i32 a, i32 b, Set41e6f0 *set);
void FUN_0042aaf0(Unk42a990Obj *obj, i32 a2, i32 locator, numtx_s *a4, i32 a5, numtx_s *mtx, i32 a7, i32 a8);
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 qrand(void);
void DrawObjectOnCharacter(WORLDINFO_s *, GameObject_s *, i32, nuhspecial_s *, i32, i32, numtx_s *, i32, u32, numtx_s *, nuvec_s *, f32,
                           f32, i32, numtx_s *);
extern i16 id_PENGUIN;
extern i16 id_UMBRELLA;
extern i16 ClimbDefault;
extern i16 g_unk009618ac;
extern i16 id_POISONBATTRAP;
extern i16 id_TWOFACE;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
extern nuvec_s g_unk0095fd38;
extern i32 MakeLayerList;
extern WORLDINFO_s *WORLD;
extern i32 Paused;
extern nugscn_s *things_scene;

struct Unk426270Sc {
    u8 type;
    char pad1[3];
    char *name;
};

extern Unk426270Sc g_unk00938378[];
extern CHEAT_s g_unk00dfb180[74];
struct numtl_s;
extern numtl_s *g_unk00a97cf0;

extern APICHARACTERMODELLIST_s Hub_ModelList[16];
extern APICHARACTERMODELLIST_s Area_MissionModelList[];
extern APICHARACTERMODELLIST_s Area_StoryModelList[];
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

struct bgprocinfo_s;

struct Unk4a9310DisplayList {
    u8 pad0[0x74];
    u32 flags; // 0x74
};

struct Unk4a9310CharEntry {
    i16 id;
    i16 pad2;
    void *ptr; // 0x04
    u8 pad8[0x6c - 8];
};

struct Unk4a9310CharSys {
    u8 pad0[0x10];
    i32 count; // 0x10
    u8 pad14[4];
    Unk4a9310CharEntry *entries; // 0x18
    i16 *remap;                  // 0x1c
};
struct PLAYERITEMTYPESYS_s;
extern i32 g_unk009629c4;
extern i32 g_unk00aca8c4;
extern i32 g_unk00aca34c;
extern WORLDINFO_s WorldInfo[2];
extern char g_unk00963c98[];
extern APICHARACTERMODELLIST_s Area_PlayerModelList[9];
extern i32 Area_PlayerModelCount;

extern struct apicharactermodellist_s *CurrentCList;
extern struct apicharactermodellist_s *CurrentStoryCList;
extern i32 g_unk00a94750;
extern i32 g_unk00963fc4;
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
extern i32 g_unk00acb83c;

i32 FUN_005fa160(i32 area);
i32 FUN_006115a0();
extern "C" void NuWin32SetDFS(i32 index);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end);
struct ICONLISTENT_s;
void IconScenes_Load(ICONLISTENT_s *list, i32 unused, VARIPTR *buf_a, VARIPTR *buf_end);
void Customiser_ClearFlags_00610c80(i32 keep);
void *CutScenePlayer_Active(void);
void APIResetCharacterRemap(void);
void GameLoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buf, VARIPTR *buf_end, i32 area_models, i32 area, void *a,
                             void *b);
void NuHGobjDestroy(void *p);
void CharScenes_AreaLoad(u8 *list, VARIPTR *buf, VARIPTR buf_end);
void FUN_006125f0(i32 list, void *buf, u32 buf_end, i32 mode);
void SetupWorldBuffers(i32 size, i32 mode);
void FUN_005c9860(i32 a);

static inline void Unk_MarkSceneBuild(nugscn_s *scene) {
    if (scene != NULL && scene->display_list != NULL) {
        ((Unk4a9310DisplayList *)scene->display_list)->flags |= 0x10;
    }
}

// The characters that the player can make.
char *g_unk00e07d38[18] = {"Indy_Customisable_01", "Indy_Customisable_02", "Indy_Customisable_03", "Indy_Customisable_04",
                           "Indy_Customisable_05", "Indy_Customisable_06", "Indy_Customisable_07", "Indy_Customisable_08",
                           "Indy_Customisable_09", "Indy_Customisable_10", "Indy_Customisable_11", "Indy_Customisable_12",
                           "Indy_Customisable_13", "Indy_Customisable_14", "Indy_Customisable_15", "Indy_Customisable_16",
                           "Indy_Customisable_17", "Indy_Customisable_18"};

struct CustomiserEntry {
    i16 character;
    u8 used;
    u8 pad3;
};

extern CustomiserEntry g_unk00f0ec90[];
extern u8 g_unk00f0f58f;
extern i32 g_unk00f0f598;
extern u32 g_unk00f0f59c;
extern u32 g_unk00f0f5a0;
extern u32 g_unk00f0f5a4;
i32 CharIDFromName(char *name);

void FUN_00566f60(u32 *buffer) {
    if (!g_unk00f0f58f) {
        for (i32 i = 0; i < 18; i++) {
            i32 character = CharIDFromName(g_unk00e07d38[i]);
            if (character != -1) {
                g_unk00f0ec90[g_unk00f0f598].character = character;
                g_unk00f0ec90[g_unk00f0f598].used = 0;
                g_unk00f0f598++;
            }
        }
        g_unk00f0ec90[g_unk00f0f598].character = -1;
        g_unk00f0f58f = 1;
    }
    g_unk00f0f5a0 = *buffer;
    *buffer += 0x600000;
    g_unk00f0f59c = g_unk00f0f5a0;
    g_unk00f0f5a4 = *buffer;
}

void FUN_00567440(f32 a) {
    u8 alpha = (u8)(i32)(a * 64.0);
    SmartTextEx(g_unk00851578, 0.0f, g_unk00963450, 1.0f, g_unk0093faa4, g_unk0093faa4, g_unk0093faa4, 0, 0xff, 0xdf, 0, g_unk0096345c, 1,
                0, 0, alpha);
}

struct SPROG_ENTRY {
    u32 frame : 11;
    u32 visible : 1;
    u32 playing : 1;
    u32 waiting : 1;
    u32 repeating : 1;
    u32 unused : 17;
    f32 tfactor;
};

struct SPROG {
    SPROG_ENTRY specials[0x500];
};

struct SPROG_SCN {
    char pad0[0x54];
    void **anim_data;
};

struct SPROG_ANIM {
    char pad0[0x40];
    f32 tfactor;
    char pad44[8];
    f32 ltime;
    u32 flags;
    f32 fparam1;
    char pad58[4];
    u16 animation_index;
};

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

struct RS_M {
    f32 m[16];
};

struct RS_ANIM {
    RS_M matrix;
    f32 tfactor;
    char pad44[8];
    f32 ltime;
    u32 flags;
    char pad54[4];
    f32 prev_eval_time;
    u16 animation_index;
    char pad5e[2];
};

struct RS_SCN {
    char pad0[0x4c];
    RS_ANIM *instance_animations;
    RS_M *instance_animation_matrices;
    void **instance_animation_data;
};

struct RS_PROG {
    SPROG_ENTRY specials[0x500];
};

void NuAnimData2CalcMatrix(i32 a, i32 b, f32 c, i32 d);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *m);
void NuSpecialUpdate(nuhspecial_s *sp);

extern nuvec_s v000;

// Views of the portal fields of nugscn_s and its display list.
struct Unk4aa1b0Vec4 {
    f32 x, y, z, w;
};

struct Unk4aa1b0Bounds {
    Unk4aa1b0Vec4 center;
    Unk4aa1b0Vec4 extent;
};

struct Unk4aa1b0DisplayList {
    u8 pad0[0x74];
    u32 : 5;
    u32 material_layer_mask : 8;
    u32 : 1;
    u32 center_extent_bounds : 1; // 0x74 bit 14
};

struct Unk4aa1b0Gscn {
    u8 pad00[0xfc - 0x0];
    i32 portal_instance_count; // 0xfc
    u8 pad100[0x104 - 0x100];
    Unk4aa1b0Bounds *portal_boxes; // 0x104
    u8 pad108[0x118 - 0x108];
    Unk4aa1b0DisplayList *display_list; // 0x118
};

#define GSCN(world) ((Unk4aa1b0Gscn *)(world)->scn140)

void FUN_00567880(WORLDINFO_s *world) {
    nuvec_s minimum = v000;
    nuvec_s maximum = v000;
    i32 index;

    if (world == NULL || GSCN(world) == NULL) {
        return;
    }
    for (index = 0; index < GSCN(world)->portal_instance_count * 2; index += 2) {
        nuvec_s box_minimum;
        nuvec_s box_maximum;

        if (GSCN(world)->display_list != NULL && GSCN(world)->display_list->center_extent_bounds > 0) {
            box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x - (&GSCN(world)->portal_boxes->center)[index + 1].x;
            box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y - (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z - (&GSCN(world)->portal_boxes->center)[index + 1].z;
            box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x + (&GSCN(world)->portal_boxes->center)[index].x;
            box_maximum.y = (&GSCN(world)->portal_boxes->center)[index].y + (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_maximum.z = (&GSCN(world)->portal_boxes->center)[index].z + (&GSCN(world)->portal_boxes->center)[index + 1].z;
        } else {
            box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x;
            box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y;
            box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z;
            box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x;
            box_maximum.y = (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_maximum.z = (&GSCN(world)->portal_boxes->center)[index + 1].z;
        }
        if (box_minimum.x < minimum.x) {
            minimum.x = box_minimum.x;
        }
        if (box_maximum.x > maximum.x) {
            maximum.x = box_maximum.x;
        }
        if (box_minimum.y < minimum.y) {
            minimum.y = box_minimum.y;
        }
        if (box_maximum.y > maximum.y) {
            maximum.y = box_maximum.y;
        }
        if (box_minimum.z < minimum.z) {
            minimum.z = box_minimum.z;
        }
        if (box_maximum.z > maximum.z) {
            maximum.z = box_maximum.z;
        }
    }
    *(nuvec_s *)((u8 *)world + 0x19c) = maximum; // level_max
    *(nuvec_s *)((u8 *)world + 0x190) = minimum; // level_min
}

struct LEVELFIXUP;
void Levels_FixUp(LEVELFIXUP *fixup);
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
extern LEVELFIXUP LevelFixupTable[];
extern LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *STATUS_LDATA;
extern LEVELDATA_s *CREDITS_LDATA;
extern LEVELDATA_s *BatcaveLevelE;
extern LEVELDATA_s *BatcaveLevelA;
extern LEVELDATA_s *Chapter1IntroALevel;
extern LEVELDATA_s *GothamStreetsIntroLevel;
extern LEVELDATA_s *LDataList;
extern i32 LEVELCOUNT;
extern i32 TitleSeqTracks[6];
static void Titles_Init(WORLDINFO_s *);
static void Titles_Draw(void *world);
void UpdateStatusScreen(void);
void DrawStatusScreen(void);
void Credits_Load(WORLDINFO_s *, variptr_u *, variptr_u *);
static void Credits_Draw_Game(WORLDINFO_s *);
void Credits_DrawPanel(void);
void FUN_00495d20(WORLDINFO_s *wi, i32 unused);
void Hub_Init(WORLDINFO_s *wi);
void Hub_Reset(WORLDINFO_s *wi);
void Hub_Update(WORLDINFO_s *world);
void Hub_Draw3D(WORLDINFO_s *world);
void Hub_DrawPanel(WORLDINFO_s *world);
void Unk_00497e90(WORLDINFO_s *wi);
void Unk_00497e30(WORLDINFO_s *wi);
static void Level_StatusUpdate2(WORLDINFO_s *world);

char *Text_GetLanguagePath(i32 language);

static void DemoLevelPath(char *dst) {
    i32 flag = 0;
    if (g_unk010585c8 == flag) {
        flag = 1;
    }
    NuStrCpy(dst, "demo_");
    if (flag) {
        if (Text_Language == 5) {
            NuStrCat(dst, "usfrench");
        } else if (Text_Language == 6) {
            NuStrCat(dst, "usspanish");
        } else {
            NuStrCat(dst, "us");
        }
    } else {
        NuStrCat(dst, Text_GetLanguagePath(Text_Language));
    }
}

void Credits_Init(void);

extern char *(*g_unk00a95d88)(void);
extern i32 g_unk009686d4;

void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 FRAMETIME;

static void Credits_Update_Game(void) {
    i32 flag;

    Credits_GetInfo(0, &flag, 0);
    LevTime[1] = (flag == 0) ? 1.0f : 0.0f;
    LevTime[0] = SeekLinearF(LevTime[0], LevTime[1], FRAMETIME * 2.0f);
}

extern f32 CreditsTime;
extern i32 CreditsFlag;
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

static void Credits_Draw_Game(WORLDINFO_s *world) {
    if (Credits_SpecialCount > 0 && LevTime[0] > 0.0f && CreditsFlag == 0) {
        f32 time = CreditsTime;
        f32 duration;
        f32 alpha;
        Credits_GetInfo(&duration, NULL, &alpha);
        alpha = g_unk0093fa24 * LevTime[0] * alpha;
        duration -= 1.0f;
        f32 interval = (f32)(((f64)duration - 1.0) / Credits_SpecialCount);
        f32 picture_duration = interval + 1.0f;
        for (i32 i = 0; i < Credits_SpecialCount; ++i) {
            f64 hold_duration = (f64)picture_duration - 1.0;
            f32 start = interval * i + 1.0;
            f32 hold_end = start + hold_duration;
            f32 end = start + picture_duration;
            if (time > start) {
                f32 fade;
                f32 fade_in_end = start + 1.0f;
                if (time < fade_in_end) {
                    fade = time - start;
                } else if (time < hold_end) {
                    fade = 1.0f;
                } else if (time < end) {
                    fade = 1.0f - (time - hold_end);
                } else {
                    fade = 0.0f;
                }
                fade *= alpha;
                if (fade > 0.0f && NuSpecialExistsFn(&LevHSpecial[20 + i]) != 0) {
                    f32 progress = (f32)(((f64)time - start) / ((f64)end - start));
                    NUMTX matrix = g_unk009ca720;
                    NUVEC scale;
                    scale.x = scale.y = scale.z = progress * 0.2f + 1.1f;
                    NuMtxPreScale(&matrix, &scale);
                    NuMtxPreRotateZ(&matrix, (i32)(progress * 1092.0 - 546.0));
                    matrix.m31 = progress * 0.15f - 0.075f;
                    NuSpecialDrawAtAlpha(&LevHSpecial[20 + i], &matrix, fade);
                }
            }
        }
    }
}

static void Level_StatusUpdate2(WORLDINFO_s *world) {
    char name[64];
    memset(&LevHSpecial[0], 0, sizeof(LevHSpecial[0]));
    if (world->scn148 != 0) {
        DemoLevelPath(name);
        NuSpecialFind(world->scn148, LevHSpecial, name, 1);
    }
    if (GAMEDEMO != 0) {
        LevTime[0] = 0.0f;
    }
}

extern f32 FRAMETIME;
extern LEVELDATA *NewLData;
i32 FUN_0073c990(f32 v);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

void FixUpLevels(void);

struct AREAFIXUP;
void Areas_FixUp(AREAFIXUP *fixup);
struct Unk4a6580Area;

void GizSpinners_InitTerrain(WORLDINFO_s *world);
void Signals_InitTerrain(struct PickupHolder_s *w);
void Attractos_InitTerrain(WORLDINFO_s *world);
void Unk_00629eb0(struct Unk629eb0Obj *obj);
void Levers_InitTerrain(WORLDINFO_s *world);
void FUN_0048f030(struct Unk0048f030World *w);
void ZipUps_InitTerrain(WORLDINFO_s *world);
void Whippers_RestartSfxUnk006058c0(WORLDINFO_s *world);
void Techno_InitPickups(struct PickupWorld *world);
void FUN_005dcfe0(WORLDINFO_s *world);
void FUN_005e4b30(struct Unk5e4b30World *w);
void FUN_0060c770(struct Unk60c770World *opaque, void *progress);

class InteractiveDisplayManager {
  public:
    static void InitializeLevel(WORLDINFO_s *world);
    void UpdateInternal(f32 dt);
    static void Render(i32 scene);
    static InteractiveDisplayManager m_oSingleton;

    // unk_006000c0.cpp has the members by name.
    u8 pad00[0x5c];
    i32 level_load_render; // 0x5c
    i32 i60;               // 0x60
};

InteractiveDisplayManager InteractiveDisplayManager::m_oSingleton;

struct CreditsObj_s {
    char pad0[0x134];
    void *p134;
};

void FUN_00644650(CreditsObj_s *obj);
void FUN_004abc30(CreditsObj_s *edi_, char *esi, i32 flag);
void FUN_005edce0(CreditsObj_s *obj);

void FUN_0041e450(char *out);
void Unk00601f70(char *a, char *b);
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index);
void GameAnimSys_StoreProgress(GAMEANIMSYS_s *system, i32 index);
void FUN_00655110(char *src, unsigned int *dst);

struct LP2e90 {
    char pad[0x2814];
    f32 f2814;
    char pad2[0xc];
    i32 f2824;
    char pad3[0x2e90 - 0x2828];
};

extern LP2e90 *g_lp;
extern char *g_unk009c59e0;
void FUN_005edc80(void);

struct Unk12 {
    i32 a, b, c;
};

void FUN_004abc30(CreditsObj_s *edi_, char *esi, i32 flag);

extern i32 LSW1;
extern i32 g_unk009c5a0c;
extern f32 g_unk00960bc4;
extern i32 Arcade;
extern i32 g_unk00960674;
extern i32 g_unk00960678;

struct Unk14 {
    u8 b;
    u8 p1;
    u16 p2;
    u32 p4, p8, pc, p10;
};

extern TIMER g_unk00a96040;
extern TIMER g_unk00a95fd0;
extern f32 g_unk009cb090;
extern i32 g_unk00ab0870;
extern i32 g_unk00ab0840;
extern i32 g_unk00ab0844;
extern i32 g_unk00ab0878[1];
extern i32 g_unk00ab087c;
struct DOOR_s;
extern DOOR_s *g_unk00acaff8;
extern f32 g_unk00ac9fe8;
extern i32 g_unk00ac9fec;
extern void *BombGenerator_PlayerBomb[2];
extern i32 g_unk00aca8c8;
i32 Cheat_IsOn(CHEAT_s *cheat);
void SuperCounters_Reset(i32 area);
struct TIMER_s;
void ResetTimer(TIMER_s *timer, f32 reset_time);
void NewAreaMusicChanges(void);
void ClearTakeOverObjectSys(void);
void Door_Reset(void);

struct PC_DEVICE_BACKEND {
    f32 GetActiveAspect();
};

struct Unk00ad2a50 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28(i32 a);
};
struct Unk5a08a0Obj;
struct Unk5a0960Flag;
struct OPTIONSSAVE_s;
struct AreaExtraModel;
struct IconDrawName;
struct BGPROCREQ;
extern i32 g_unk00aca580;
extern i32 g_unk00aca584;
extern i32 g_unk00aca588;
extern i32 g_unk00aca58c;
extern i32 g_unk00aca590;
extern i32 VehicleArea;
extern i32 g_unk00aca57c;
extern i32 g_unk00aca41c;
extern i32 g_unk009cae34;
extern i32 g_unk009cb34c;
extern i32 SuperStory;
extern volatile i32 g_unk009608a8;
extern i32 g_unk009cac38;
extern f32 g_unk00a95fe4;
extern i32 g_unk00a28b4c;
extern i32 NOMUSIC;
extern NuMusic music_man;
Unk4a6580Area *g_unk00aca564;
struct HubCharInfo;

extern f32 g_unk00963454;
extern f32 g_unk00963458;
extern f32 MainRenderTime;
extern f32 g_unk00a97d4c;
extern f32 g_unk009cd0d8;
extern char *(*g_unk00a95d8c)(void);
extern "C" NUCAMERA global_camera;
extern i32 readpads_always;
extern f32 g_unk00944140;
extern f32 g_unk0094413c;
extern TIMER g_unk00a95ff0;
extern i32 g_unk00acb6c0;
extern OPTIONSSAVE_s *Game_OptionsSave;
struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;
extern i32 g_unk00acb844;
extern i32 PlayerID[2];
extern unsigned short *g_txt_GEN_PCPRESSSTART;
extern f32 g_unk0105b81c;
extern f32 g_unk0105b820;
extern f32 g_unk0105b824;
extern f32 g_unk0105b828;
extern f32 g_unk0105b82c;
extern f32 g_unk00eca538;
class SfxThingManager;
extern SfxThingManager *g_sfxThingManager;
int Ret6_004f6840();
extern i32 (*g_unk009441a0)(void);

void Area_Configure(i32 area, i32 param, AreaExtraModel *models, i16 *s);
i32 WorldInfo_OtherLevel(WORLDINFO_s *world);
BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
struct nulstnode_s *bgGetProcActive(void);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void NuSound3Update();
void __fastcall NuMusic_Process_005380f0(NuMusic *music, f32 delta);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void SetQFont2D();
void LevelStreaming_DrawDebugText(int idx, float time);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void ClearSpecialSlots(void);
i32 FUN_004f4680(u32 *p, i32 a);
void FindSpecialSlots(void);
void FUN_004f4720(f32 t, f32 p);
void FUN_004f4e40(void);
void Unk_005a0e30(void);
void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);
i32 NuProcessSystemEvents(void);
extern "C" void NuIsRenderingPossible();
void ReadPads(void);
bool FUN_00535bf0(void);
i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind, i32 *value, i32 skip_active);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void UpdateTimer(TIMER_s *timer);
void legoSetMusicVolume(float v);
void BackDrop_Update(f32 dt);
void BackDrop_UpdateColours(i32 instant);
void loadsaveCallEachFrame(void);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 alpha);
void BackDrop_Draw(f32 alpha, i32 flag);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special);
void TextCrawl_Draw(f32 dt, i32 paragraphs, f32 alpha, char *text);
void NeedScreenGrab(i32 needed);
void FUN_005a57d0(void);
void MusicClearAll(void);
void FUN_0055acd0(void);

#define LEV(p) ((Unk4a8340Level *)(p))
#define AREA_HAS(bits) (g_unk009629c4 != -1 && (((Unk4a6580Area *)ADataList)[g_unk009629c4].flags & (bits)) != 0)

#undef AREA_HAS
#undef LEV

union AntVari_s;
struct BDWORLD_s;
struct BTWorld_s;
typedef struct CSWORLD_s CSWORLD;
struct CS_WORLDINFO_s;
struct CUTSYS;
struct FUN_00632110_ctx;
struct GIZFLOW;
struct GIZFLOW_s;
struct HubMkWorld;
struct IdListInit;
struct MiniKitCollection00647430;
struct MiniKitWorld;
struct Owner004316f0;
struct RtlDirectionEntry;
struct SockSysBlock;
struct Sys004316f0;
struct TWorldView;
struct Unk005a4620Obj;
struct Unk5e20e0Buf;
struct World0060ea60;
struct APIOBJECTSYS_s;
struct nufpcomjmp_s;
struct GAMEANIMSYS_s;
typedef struct WORLDINFO_s WORLDINFO;

struct MINIKIT {
    nugscn_s *gscn; // 0x00
    u8 pad4[0x18 - 4];
};

class LightningManager {
  public:
    static void Lightning_Configure(WORLDINFO_s *world, char *buffer);
};

extern char ConfigBuffer[65536];
extern nufpcomjmp_s *g_unk00aca8cc;
extern char *g_unk0093a4d0[];
extern i32 CHARCOUNT;
extern i16 id_BATMAN;
extern i16 id_BATGIRL;
extern i16 id_VILLAINSUPERKIT;
extern i16 id_HEROSUPERKIT;
extern i32 g_unk00ad12b4;
extern i32 g_unk009cced4;
extern f32 g_unk00ec82dc;
f32 g_unk0105b4bc = g_unk00ec82dc * 3.0;
extern NULISTHDR global_aiscripts;

void Level_LoadConfigFile(WORLDINFO_s *world);
void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords);
void Status_SceneName(WORLDINFO_s *world, char *out);
void SaveSceneObjectAnimTFactors(nugscn_s *scene);
GAMEANIMSYS_s *GameAnimSys_Create(variptr_u *buf, variptr_u *buf_end);
void Particles_Load(WORLDINFO_s *world, char **debris_name, i32 count, i32 flags);
void LoadPartFile(WORLDINFO_s *world);
void BoltTypes_Configure(BTWorld_s *world, char *config);
void *GameAntnode_CreateSys(void *world, AntVari_s *buffer, AntVari_s *end, i32 count);
GIZMOSYS_s *CreateGizmoSys(void *world, variptr_u *buf, variptr_u *buf_end);
char *FUN_005f27d0(variptr_u *buf, variptr_u *buf_end, i32 count);
i32 LoadEditorSplines(WORLDINFO_s *world, char *path, variptr_u *buf, variptr_u *buf_end);
void LevelObjects_InitForLevel(World0060ea60 *world);
void InitPredefinedBlowupTypes(WORLDINFO_s *world);
void GizFlock_ConfigureExtras(WORLDINFO_s *world, char const *config, u32 flags);
void GizmoBlowupResetNameTable();
void LoadGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, char *config_file);
void Unk_00495d30(HubMkWorld *w, variptr_u *buf, variptr_u *end);
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *buf_end, i32 unused);
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *buf_end);
void CutScenes_LoadLevelCharacters(WORLDINFO_s *w, char *buffer, i32 *abort);
struct cutsys_s;
struct nugscn_s;
union variptr_u;
cutsys_s *CutScenes_Load(char *config, nugscn_s *gscn1, nugscn_s *gscn2, i32 param1, variptr_u *buf, variptr_u *buf_end, i32 param2,
                         i32 param3, CS_WORLDINFO_s *world);
void CharScenes_LevelLoad(CSWORLD *world);
SockSysBlock *SockSysInit(u8 **cursor, u8 *end, void *scene);
void LevelSplines_InitForLevel(WORLDINFO_s *world);
void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer, nufpcomjmp_s *keywords);
void EquivalentObjects_Configure(WORLDINFO_s *world, char *config);
void Doors_Configure(WORLDINFO_s *world, char *config);
void Faders_Configure(WORLDINFO_s *world, char *config);
void CharPlatforms_Configure(WORLDINFO_s *world, char *config);
void Grabber_Configure(WORLDINFO *world, char *config);
void Pulses_Configure(WORLDINFO_s *info, char *config);
void TrafficAnimSys_Configure(TWorldView *world, char *config);
void BackdropSys_Configure(BDWORLD_s *world, char *config);
void SpecialMiniKits_Configure(MiniKitWorld *world, char *config);
void Unk_LoadSpecials(Unk005a4620Obj *obj, i32 arg);
void GizForceSFX_Configure(WORLDINFO_s *world, char *config);
extern "C" void SockSys_Configure(SOCKSYS *sock_sys, char *config, i32 unused, VARIPTR *buf, VARIPTR *buf_end, nugscn_s *gscn);
void SockSys_GenerateData(SOCKSYS *sock_sys, VARIPTR *buf, VARIPTR buf_end);
void CharacterMiniKits_Load(MiniKitCollection00647430 *collection, char *world, variptr_u *buf, variptr_u *buf_end);
struct vufnt_s;
vufnt_s *NuQFntLoadPtr(char *name, char *tex_name, i32 unused, i32 unused2, variptr_u *cursor, variptr_u *limit);
void LoadTerrainFile(WORLDINFO *world);
void LoadGrassFile(WORLDINFO *world);
void *AISysLoad(void *buffer, void *buffer_end, int storage_size, void *scene, char *directory, char *name, char *parameter);
void *AIPathCnxControlSysCreate(VARIPTR *buffer, VARIPTR *end, i32 count);
Unk5e20e0Buf *FUN_005e20e0(void *cursor, void *end, i32 n);
void *FUN_0040a820(void *a, void *b);
void GameAIScriptAddLevelSfx(i32 a, NULISTHDR *list);
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count);
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
void LoadLights(WORLDINFO_s *world, char *path);
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id);
extern "C" i32 rtlGetDirection(RtlDirectionEntry *entries, u32 index, void **out);
void RippleEffects_Configure(WORLDINFO_s *world, char *config);
void PortalDoors_Configure(WORLDINFO_s *world, char *config);
void Surfaces_ConfigureOverrides(char *world, char *buffer);
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow, WORLDINFO_s *world);
GIZFLOW *LoadGizFlow(void *world, void *gizmo_sys, char *path, VARIPTR *buffer, VARIPTR *end);
int Unk_InitIdList(IdListInit *o);
void LoadSpecialSfxFile(WORLDINFO *world);
void WorldInfo_Dump(WORLDINFO *world);
i32 FUN_005c9620(WORLDINFO *world, i32 level_index);
void FUN_00632110(FUN_00632110_ctx *w);
Sys004316f0 *Unk004316f0(Owner004316f0 *o, variptr_u *buf, variptr_u *buf_end, u32 count);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

#define WF(off, T) (*(T *)((char *)world + (off)))
#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))
#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

#undef WF
#undef LEVF
#undef AREAF

static void FUN_00567040(i32 area, Unk4a64e0Entry **list, Unk4a64e0Entry **story) {
    if (area != -1 && (((Unk4a6580Area *)ADataList)[area].flags & 0x40)) {
        *list = ((Unk4a64e0Entry *)Hub_ModelList);
    } else if (FreePlay != 0) {
        *list = ((Unk4a64e0Entry *)FreePlayModelList);
    } else if (Mission_Active(NULL) != NULL) {
        *list = ((Unk4a64e0Entry *)Area_MissionModelList);
    } else {
        *list = ((Unk4a64e0Entry *)Area_StoryModelList);
    }
    if (area != -1 && (((Unk4a6580Area *)ADataList)[area].flags & 0x40)) {
        *story = ((Unk4a64e0Entry *)Hub_ModelList);
    } else if (Mission_Active(NULL) != NULL) {
        *story = ((Unk4a64e0Entry *)Area_MissionModelList);
    } else {
        *story = ((Unk4a64e0Entry *)Area_StoryModelList);
    }
}

struct LESSON_s { // size 0x34
    char name[0x30];
    i8 ability; // 0x30
    u8 pad31[3];
};

extern LESSON_s g_unk00e077f8[18];

// The lessons of Harry Potter, by name.
i32 FUN_00565260(char *name) {
    if (name == NULL) {
        return -1;
    }
    for (i32 i = 0; i < 18; i++) {
        if (NuStrCmp(name, g_unk00e077f8[i].name) == 0) {
            return i;
        }
    }
    return -1;
}
