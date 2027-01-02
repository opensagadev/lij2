// from lb1 batman/gizactions_unk.cpp

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameanim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
extern TIMER_s g_unk00a96060;

struct GIZFORCE_s;

struct GIZFLOW_s;
struct FLOWBOX_s;

struct GIZFLOW_s {
    GIZMOSYS_s *gizmo_sys; // 0x00
};

extern i32 obstacle_gizmotype_id;

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
void GizObstacle_JumpToEnd(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE_s *obstacle);

extern nuvec_s v000;
extern WORLDINFO_s *WORLD;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
AISTATE *AIStateFind(char *name, AISCRIPT *script);
i32 CharIDFromName(char *name);

// from saga-pc legogame/gizactions.cpp
static void GizAction_SetAIState(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params, int count) {
    i32 index;
    i32 object_index;
    f32 range_squared = 0.0f;
    i32 type_count = 0;
    i32 matching_type = 0;
    nuvec_s origin = v000;
    GameObject_s *named_object = NULL;
    char *state_name = NULL;
    i32 types[10];
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "Character");
        if (value != NULL) {
            named_object = GetNamedGameObject(WORLD->aiSys2bf8, value + 10);
        }
        if ((value = NuStrIStr(params[index], "range")) != NULL) {
            value += NuStrLen("range") + 1;
            range_squared = NuAToF(value);
            range_squared *= range_squared;
        } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
            value += NuStrLen("type") + 1;
            i32 global_type = CharIDFromName(value);
            if (global_type != -1) {
                types[type_count++] = global_type;
            }
        } else if ((value = NuStrIStr(params[index], "State")) != NULL) {
            state_name = value + NuStrLen("State") + 1;
        }
    }

    if (state_name == NULL || (type_count <= 0 && !(range_squared > 0.0f))) {
        if (named_object != NULL) {
            ((AISCRIPTPROCESS_s *)named_object->process290)->next_state =
                AIStateFind(state_name, ((AISCRIPTPROCESS_s *)named_object->process290)->script);
        }
        return;
    }
    if (named_object != NULL) {
        origin = named_object->v80;
    }
    for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index) {
        nuvec_s difference;
        f32 distance_squared;
        i32 type_index;
        GameObject_s *object;
        if ((Obj[object_index].flags1fc & 1) == 0 || (Obj[object_index].flags1fc & 0x2000) == 0 ||
            (Obj[object_index].flags1f8 & 0x400) == 0) {
            continue;
        }
        object = &Obj[object_index];
        NuVecSub(&difference, &origin, &object->position);
        distance_squared = difference.x * difference.x + difference.y * difference.y + difference.z * difference.z;
        if (type_count != 0) {
            for (type_index = 0; type_index < type_count; ++type_index) {
                if (object->character_id == types[type_index]) {
                    matching_type = 1;
                }
            }
            if (matching_type != 0 && range_squared > distance_squared) {
                ((AISCRIPTPROCESS_s *)object->process290)->next_state = AIStateFind(state_name, ((AISCRIPTPROCESS_s *)object->p4)->script);
            }
        } else if (range_squared > distance_squared) {
            ((AISCRIPTPROCESS_s *)object->process290)->next_state =
                AIStateFind(state_name, ((AISCRIPTPROCESS_s *)object->process290)->script);
        }
    }
}

struct LEVELDATA_s483510 {
    u8 pad00[0xa8 - 0x0];
    i16 idx;
};

LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
void *NewCutScene(void *info, struct cutsys_s *system, char *name);
void GoToNewLevel(i32 idx);
void CompleteLevel(WORLDINFO_s *world);
extern i32 FreePlay;

static void GizActions_CompleteLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params, int count) {
    char *cutscene = 0;
    LEVELDATA_s483510 *level = 0;
    if (netclient != 0) {
        return;
    }
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "cutscene=");
        if (value != 0) {
            cutscene = value + NuStrLen("cutscene=");
        } else if ((value = NuStrIStr(params[index], "newlevel=")) != 0) {
            value += NuStrLen("newlevel=");
            level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
        }
    }
    if (FreePlay == 0 && cutscene != 0 && ((void *(*)(void *, void *, char *, i32))NewCutScene)(0, WORLD->cutscene_sys, cutscene, 1) != 0) {
        return;
    }
    if (FreePlay == 0 && level != 0) {
        GoToNewLevel(level->idx);
    } else {
        CompleteLevel(WORLD);
    }
}

static void GizActions_GoToNewLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params, int count) {
    LEVELDATA_s483510 *level = 0;
    LEVELDATA_s483510 *freeplay_level = 0;
    char *cutscene = 0;
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "freeplay_level=");
        if (value != 0) {
            value += NuStrLen("freeplay_level=");
            freeplay_level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
        } else if ((value = NuStrIStr(params[index], "level=")) != 0) {
            value += NuStrLen("level=");
            level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
        } else if ((value = NuStrIStr(params[index], "cutscene=")) != 0) {
            cutscene = value + NuStrLen("cutscene=");
        }
    }
    if (FreePlay == 0 && cutscene != 0 &&
        ((void *(*)(void *, void *, char *, i32))NewCutScene)(0, *(void **)((u8 *)WORLD + 0x338), cutscene, 0) != 0) {
        return;
    }
    if (netclient == 0) {
        if (FreePlay != 0 && freeplay_level != 0) {
            GoToNewLevel(freeplay_level->idx);
            return;
        }
        if (level != 0) {
            GoToNewLevel(level->idx);
        }
    }
}

struct DOOR_s;
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object, i32 mode);

struct DoorIndy {
    void GoThrough(WORLDINFO_s *world, i32 a, i32 b, i32 c, i32 d);
};

struct DoorSystemIndy {
    DoorIndy *FindByName(WORLDINFO_s *world, char *name);
};

extern DoorSystemIndy g_unk00ecbe30;

static void GizActions_GoThroughDoor(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params, int param_count) {
    i32 param_index;
    char *door_name = NULL;

    for (param_index = 0; param_index < param_count; ++param_index) {
        char *value = NuStrIStr(params[param_index], "Name");
        if (value != NULL) {
            door_name = value + NuStrLen("Name=");
        }
    }

    if (door_name != NULL) {
        DoorIndy *door = g_unk00ecbe30.FindByName(WORLD, door_name);
        if (door != NULL) {
            door->GoThrough(WORLD, 0, 1, 0, 0);
        }
    }
}

// from saga legoapi/gizmo/gizmos/gizactions.cpp
static void GizActions_PlayObstacle(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i32 forwards = 1;
    i32 snap = 0;
    i32 stay_open = 0;
    char *name = 0;
    i32 stay_shut = 0;
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "Name");
        if (value != 0) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[index], "BACKWARD") == 0) {
            forwards = 0;
        } else if (NuStrICmp(params[index], "FORWARD") == 0) {
            forwards = 1;
        } else if (NuStrICmp(params[index], "SNAP") == 0) {
            snap = 1;
        } else if (NuStrICmp(params[index], "STAYOPEN") == 0) {
            stay_open = 1;
        } else if (NuStrICmp(params[index], "STAYSHUT") == 0) {
            stay_shut = 1;
        }
    }
    if (name == 0) {
        return;
    }
    GIZMO_s *gizmo = GizmoFindByName(flow->gizmo_sys, obstacle_gizmotype_id, name);
    GIZOBSTACLE_s *obstacle = gizmo != 0 ? (GIZOBSTACLE_s *)gizmo->object : 0;
    if (obstacle == 0) {
        return;
    }
    if (forwards != 0) {
        if (snap != 0) {
            GizObstacle_JumpToEnd(obstacle);
        } else {
            GizObstacle_PlayForwards(obstacle);
        }
    } else if (snap != 0) {
        GizObstacle_JumpToStart(obstacle);
    } else {
        GizObstacle_PlayBackwards(obstacle);
    }
    obstacle->stay_open = stay_open;
    obstacle->stay_shut = stay_shut;
}

void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 looping);

static void GizActions_SetObstacleLooping(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i32 looping = 1;
    char *name = 0;
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "Name");
        if (value != 0) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[index], "TRUE") == 0) {
            looping = 0;
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            looping = 1;
        }
    }
    if (name != 0) {
        GIZMO_s *gizmo = GizmoFindByName(flow->gizmo_sys, obstacle_gizmotype_id, name);
        if (gizmo != 0 && gizmo->object != 0) {
            GizObstacle_StopLooping((GIZOBSTACLE_s *)gizmo->object, looping);
        }
    }
}

static void GizActions_PlayOverlay(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name");
        if (value != 0) {
            name = value + NuStrLen("name") + 1;
        }
    }
    if (name != 0) {
        i32 handle = music_man.GetTrackHandle(8, name);
        if (handle != -1) {
            music_man.SelectTrackByHandle(8, handle);
            music_man.PlayTrack(8);
        }
    }
}

void PlayRadio(char *special, char *blowup, i32 loop);

struct GAMEANIMSET_s;

struct GIZSPECIAL_s {
    u8 pad0[0x88];
    GAMEANIMSET_s *anim_set; // 0x20
};

extern i32 gizspecial_gizmotype_id;
i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *set);
i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);
i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);
i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);

// from saga-pc legogame/gizactions.cpp
static void GizActions_PlaySpecial(GIZFLOW_s *flow, FLOWBOX_s *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 forward = 1;
    i32 snap = 0;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "Name");
        if (value != NULL) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
            forward = 0;
        } else if (NuStrICmp(params[i], "FORWARD") == 0) {
            forward = 1;
        } else if (NuStrICmp(params[i], "SNAP") == 0) {
            snap = 1;
        }
    }
    if (name != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(flow->gizmo_sys, gizspecial_gizmotype_id, name);
        if (gizmo != NULL) {
            GIZSPECIAL_s *special = (GIZSPECIAL_s *)gizmo->object;
            if (special != NULL) {
                if (forward != 0) {
                    if (snap != 0) {
                        GameAnimSet_JumpToEnd(special->anim_set);
                    } else {
                        GameAnimSet_Play(special->anim_set, 1.0f, 0);
                    }
                } else if (snap != 0) {
                    GameAnimSet_JumpToStart(special->anim_set);
                } else {
                    GameAnimSet_Play(special->anim_set, -1.0f, 0);
                }
            }
        }
    }
}

extern i32 force_gizmotype_id;
struct GIZFORCE_s;

struct GIZFORCEV {
    u8 pad0[0x28];
    GAMEANIMSET_s *anim_set;
    u8 pad2c[0xa0 - 0x2c];
    u32 runtime_flags;
};

__declspec(noinline) void GizForce_PlayForwards(GIZFORCE_s *force);
__declspec(noinline) void GizForce_PlayBackwards(GIZFORCE_s *force);

static void GizActions_PlayForce(GIZFLOW_s *flow, FLOWBOX_s *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 forward = 1;
    i32 snap = 0;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "Name");
        if (value != NULL) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
            forward = 0;
        } else if (NuStrICmp(params[i], "FORWARD") == 0) {
            forward = 1;
        } else if (NuStrICmp(params[i], "SNAP") == 0) {
            snap = 1;
        }
    }
    if (name != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(flow->gizmo_sys, force_gizmotype_id, name);
        if (gizmo != NULL) {
            GIZFORCEV *force;
            force = (GIZFORCEV *)gizmo->object;
            if (force != NULL) {
                if (forward != 0) {
                    if (snap != 0) {
                        force->runtime_flags |= 0x8000;
                        GameAnimSet_JumpToEnd(force->anim_set);
                    } else {
                        GizForce_PlayForwards((GIZFORCE_s *)force);
                    }
                } else if (snap != 0) {
                    GameAnimSet_JumpToStart(force->anim_set);
                } else {
                    GizForce_PlayBackwards((GIZFORCE_s *)force);
                }
            }
        }
    }
}

static void GizActions_PlayRadio(GIZFLOW_s *flow, FLOWBOX_s *box, char **args, int argc) {
    i32 loop = 1;
    char *special = 0;
    char *blowup = 0;
    char *s;
    i32 i;
    for (i = 0; i < argc; i++) {
        if ((s = NuStrIStr(args[i], "BlowUp="))) {
            blowup = s + NuStrLen("BlowUp=");
        } else if ((s = NuStrIStr(args[i], "Special="))) {
            special = s + NuStrLen("Special=");
        } else if (!NuStrICmp(args[i], "FALSE")) {
            loop = 0;
        }
    }
    if (special || blowup) {
        PlayRadio(special, blowup, loop);
    }
}

struct GIZACTIONDEFN_s {
    char *name;
    void *action;
    void *load;
};

void SetGizActionDefs(GIZACTIONDEFN_s *defs);
extern GIZACTIONDEFN_s g_gizActionDefs[];

struct Unk00487280Player;
extern GameObject_s *Player[32];

struct Unk483f20ItemTable {
    char pad0[4];
    i32 count;
};
struct SuitRouteList;
extern SuitRouteList *g_itemTable;
char *FindPickupByName(struct PickupHolder_s *w, char *name);
i32 Unk_ItemMaskTest(char *item);
char *Unk_NextItem(char *obj);

static void GizActions_GetNextSignalSuit(void *flow, void *box, char **params, i32 count) {
    char *name = 0;
    for (i32 i = 0; i < count; i++) {
        char *s = NuStrIStr(params[i], "name=");
        if (s != 0) {
            name = s + NuStrLen("name=");
        }
    }
    char *obj = FindPickupByName((struct PickupHolder_s *)WORLD, name);
    if (obj != 0) {
        char *pp[2];
        pp[0] = ((Unk00487280Player *)Player[0]) ? *(char **)((char *)((Unk00487280Player *)Player[0]) + 0x174c) : 0;
        pp[1] = ((Unk00487280Player *)Player[1]) ? *(char **)((char *)((Unk00487280Player *)Player[1]) + 0x174c) : 0;
        *(char **)(obj + 0xf8) = Unk_NextItem(*(char **)(obj + 0xf8));
        i32 n = ((Unk483f20ItemTable *)g_itemTable)->count;
        for (i32 k = 1; k < n; k++) {
            i32 mask = Unk_ItemMaskTest(*(char **)(obj + 0xf8));
            char *item = *(char **)(obj + 0xf8);
            i32 isp = item && (item == pp[0] || item == pp[1]);
            u16 w = *(u16 *)(obj + 0x11a);
            if ((w == *(u16 *)(item + 0x4c) || w == *(u16 *)(item + 0x4e)) && mask && !isp) {
                break;
            }
            *(char **)(obj + 0xf8) = Unk_NextItem(item);
        }
    }
}

struct HUBEPISODEINFO_s;
struct Hub4988f0Obj;
HUBEPISODEINFO_s *HubEpisodeInfo_FindFromEpisodeIndex(i32 index);
void Unk_004988f0(Hub4988f0Obj *obj);

static void GizActions_ActivateEpisodeLevelSelect(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    i32 episode = -1;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "episodeId=");
        if (value != 0) {
            value += NuStrLen("episodeId=");
            episode = NuAToI(value);
        }
    }
    Unk_004988f0((Hub4988f0Obj *)HubEpisodeInfo_FindFromEpisodeIndex(episode));
}

enum HubSwitchMode {};

void Hub_SignalSwitchHeroVillain(HubSwitchMode mode);

static void GizActions_HubSwitchHeroVillain(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "dest=");
        if (value != 0) {
            value += NuStrLen("dest=");
            if (NuStrICmp(value, "hero") == 0) {
                Hub_SignalSwitchHeroVillain((HubSwitchMode)1);
            } else if (NuStrICmp(value, "villain") == 0) {
                Hub_SignalSwitchHeroVillain((HubSwitchMode)2);
            }
        }
    }
}

static void GizActions_PlayCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != 0) {
            name = value + NuStrLen("name=");
        }
    }
    ((void *(*)(void *, void *, char *, i32))NewCutScene)(0, *(void **)((u8 *)WORLD + 0x338), name, 0);
}

typedef struct cutsys_s CUTSYS;
struct CUTINFO_s;
struct CutsceneHolder_unk;
CUTINFO_s *CutScene_Find(CUTSYS *system, char *name);
void FUN_0061b540(CutsceneHolder_unk *h);

static void GizActions_StopCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != 0) {
            name = value + NuStrLen("name=");
        }
    }
    if (name != 0) {
        CUTINFO_s *cutscene = CutScene_Find((CUTSYS *)WORLD->cutscene_sys, name);
        if (cutscene != 0) {
            FUN_0061b540((CutsceneHolder_unk *)cutscene);
        }
    }
}

struct GIZTURRET_s;
struct GIZMOBLOWUP_s;

extern i32 turret_gizmotype_id;
extern i32 blowup_gizmotype_id;

i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position, i32 player, i32 damage);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
f32 NuAToF(char *string);

extern i32 teleport_gizmotype_id;
struct SUPERCOUNTER;
struct SUPERCOUNTERSAVE;
extern SUPERCOUNTER *g_unk00ab096c;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, char *base, char *mask, i32 count);

static void GizActions_SetSuperCounter(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i32 char_id = -1;
    i32 teleport_index = -1;
    char *char_name = 0;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMOBLOWUP_s *blowup = 0;
    char *obstacle = 0;
    char *teleport = 0;
    char *out = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "char_name=");
        if (value != 0) {
            char_name = value + NuStrLen("char_name") + 1;
        } else if ((value = NuStrIStr(params[i], "blowup=")) != 0) {
            value += NuStrLen("blowup") + 1;
            blowup = GizmoBlowUp_FindByName(world, value);
        } else if ((value = NuStrIStr(params[i], "obstacle=")) != 0) {
            value += NuStrLen("obstacle") + 1;
            GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c, obstacle_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                obstacle = (char *)gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "teleport0=")) != 0) {
            value += NuStrLen("teleport0") + 1;
            GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c, teleport_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                teleport_index = 1;
                teleport = (char *)gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "teleport1=")) != 0) {
            value += NuStrLen("teleport1") + 1;
            GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c, teleport_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                teleport_index = 3;
                teleport = (char *)gizmo->object;
            }
        }
    }
    if (char_name != 0) {
        char_id = CharIDFromName(char_name);
    }
    if (blowup != 0) {
        out = (char *)blowup + 0x58;
    } else if (obstacle != 0) {
        out = obstacle + 0x10;
    } else if (teleport != 0 && teleport_index != -1) {
        out = teleport + 0x40 + teleport_index * 12;
    }
    if (char_id != -1 && out != 0) {
        SuperCounter_CharCheck(char_id, (nuvec_s *)out, WORLD->level_idx, (char *)g_unk00ab096c, (char *)((char *)Game_ + 0x7e10), 1);
    }
}

// from saga legoapi/gizmo/gizmos/gizactions.cpp
static void GizActions_HitBlowup(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i8 gizmo_type = 0;
    i32 damage = 0;
    char *name = 0;
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "name=");
        if (value != 0) {
            name = value + NuStrLen("name=");
        } else if (NuStrICmp(params[index], "BLOWUP") == 0) {
            gizmo_type = 0;
        } else if (NuStrICmp(params[index], "TURRET") == 0) {
            gizmo_type = 1;
        } else if ((value = NuStrIStr(params[index], "damage=")) != 0) {
            value += NuStrLen("damage=");
            damage = (i32)NuAToF(value);
        }
    }
    if (name == 0 || damage == 0) {
        return;
    }
    switch (gizmo_type) {
        case 0: {
            GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, name);
            if (gizmo != 0 && gizmo->object != 0) {
                GizmoBlowupBlowup((GIZMOBLOWUP_s *)gizmo->object, 1, -1, damage, 0, 1);
            }
            break;
        }
        case 1: {
            GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, turret_gizmotype_id, name);
            if (gizmo != 0 && gizmo->object != 0) {
                GizTurrets_Hit(WORLD, (GIZTURRET_s *)gizmo->object, 0, -1, damage);
            }
            break;
        }
    }
}

static void GizActions_ActivateBelt(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i8 active = 1;
    for (i32 index = 0; index < count; ++index) {
        if (NuStrICmp(params[index], "FALSE") == 0) {
            active = 0;
        } else if (NuStrICmp(params[index], "TRUE") == 0) {
            active = 1;
        }
    }
    *(i32 *)((u8 *)WORLD + 0x3e04) = active;
}

SOCK_s *FindSock(SOCKSYS_s *sys, char *name);
void SockOn(SOCKSYS_s *sys, i32 index);
void SockOff(SOCKSYS_s *sys, i32 index);

static void GizActions_EnableSock(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params, i32 count) {
    i32 i;
    i32 enabled = 1;
    i32 index = -1;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "ix=");
        if (value != 0) {
            index = (i32)NuAToF(value + 3);
        } else {
            value = NuStrIStr(params[i], "name=");
            if (value != 0) {
                SOCK_s *sock = FindSock(WORLD->sock_sys, value + 5);
                if (sock != 0) {
                    index = sock - WORLD->sock_sys->socks;
                }
            } else if (NuStrIStr(params[i], "FALSE") != 0) {
                enabled = 0;
            }
        }
    }
    if (enabled != 0) {
        SockOn(WORLD->sock_sys, index);
    } else {
        SockOff(WORLD->sock_sys, index);
    }
}

struct GRABBERSYS_s {
    u8 pad00[0x1ac2 - 0x0];
    u8 active;
    // 0x692
    u8 visible; // 0x693
};

static void GizActions_ActivateGrabber(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    if (WORLD->grabber_sys != 0) {
        for (i32 index = 0; index < count; ++index) {
            if (NuStrICmp(params[index], "TRUE") == 0) {
                WORLD->grabber_sys->active = 1;
            }
            if (NuStrICmp(params[index], "FALSE") == 0) {
                WORLD->grabber_sys->active = 0;
            }
            if (NuStrICmp(params[index], "GrabberVisible") == 0) {
                WORLD->grabber_sys->visible = 1;
            }
            if (NuStrICmp(params[index], "GrabberInvisible") == 0) {
                WORLD->grabber_sys->visible = 1;
            }
        }
    }
}

extern i32 g_unk01056e8c;

static void GizActions_CanReleaseTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    for (i32 index = 0; index < count; ++index) {
        if (NuStrICmp(params[index], "TRUE") == 0) {
            g_unk01056e8c = 0;
        }
        if (NuStrICmp(params[index], "FALSE") == 0) {
            g_unk01056e8c = 1;
        }
    }
}

void ReleaseTakeOver(GameObject_s *obj, i32 a, i32 b);

static void GizActions_CanTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i32 can_take_over = 1;
    i32 disable = 0;
    GameObject_s *obj = 0;
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "name");
        if (value != 0) {
            obj = GetNamedGameObject(WORLD->aiSys2bf8, value + 5);
        }
        if (NuStrICmp(params[index], "TRUE") == 0) {
            can_take_over = 1;
        }
        if (NuStrICmp(params[index], "FALSE") == 0) {
            can_take_over = 0;
        }
        if (NuStrICmp(params[index], "Disable") == 0) {
            disable = 1;
        }
    }
    if (obj != 0) {
        if (disable != 0 && *(i32 *)((char *)obj + 0x1768) != 0) {
            ReleaseTakeOver(obj, 0, 0);
        }
        if (can_take_over == 0) {
            if (WORLD->grabber_sys != 0) {
                WORLD->grabber_sys->active = 0;
            }
        } else {
            if (WORLD->grabber_sys != 0) {
                WORLD->grabber_sys->active = 1;
            }
        }
    }
}

int NuSpecialExistsFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void Rail_SetRailSpecial(struct EntryList00632630 *list, i32 index, u32 *pos);
void Rail_SetJump(struct List006326a0 *list, i32 index, i32 on);

static void GizActions_SetRailSpecial(void *flow, void *box, char **params, i32 count) {
    char *name = 0;
    i32 player_id = -1;
    char *world = (char *)WorldInfo_CurrentlyActive();
    char jump = 0;
    nuhspecial_s special;
    for (i32 i = 0; i < count; i++) {
        char *s = NuStrIStr(params[i], "playerid");
        if (s != 0) {
            s += NuStrLen("playerid") + 1;
            player_id = NuAToI(s);
        } else if ((s = NuStrIStr(params[i], "special")) != 0) {
            i32 len = NuStrLen("special");
            name = s + len + 1;
            void *scene = *(void **)(world + 0x140);
            NuSpecialFind((nugscn_s *)scene, &special, name, 0);
        } else if (NuStrICmp(params[i], "jump") == 0) {
            jump = 1;
        }
    }
    if (player_id != -1) {
        if (name != 0) {
            if (NuSpecialExistsFn(&special)) {
                *(f32 *)((char *)NuSpecialGetInstAnim(&special) + 0x4c) = 1.0f;
                Rail_SetRailSpecial((struct EntryList00632630 *)(*(void **)(world + 0x3de4)), player_id, (u32 *)&special);
            } else {
                Rail_SetRailSpecial((struct EntryList00632630 *)(*(void **)(world + 0x528c)), player_id, 0);
            }
        }
        Rail_SetJump((struct List006326a0 *)(*(void **)(world + 0x528c)), player_id, jump);
    }
}

static void GizActions_PlaySfxInit(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    char *world = (char *)WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name");
        if (value != 0) {
            name = value + NuStrLen("name") + 1;
        }
    }
    if (name != 0) {
        i32 id = g_unk01096610->GetSfxId(name);
        if (id != -1) {
            ((u16 *)(world + 0x2b20))[id / 16] |= 1 << (id % 16);
        }
    }
}

static void GizActions_PlaySfx(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name");
        if (value != 0) {
            name = value + NuStrLen("name") + 1;
        }
    }
    if (name != 0) {
        i32 id = g_unk01096610->GetSfxId(name);
        if (id != -1) {
            GameAudio_PlaySfxById(id, 0, 0, 0);
        }
    }
}

char *RtlFindEntryByUserId(u32 user_id);
void FUN_0083c050(struct Unk_0063fc80Owner *o, struct Unk_0063fc80Src *s, i32 id);
void Unk_0083bff0(struct Unk_0063fc20Obj *o, struct Unk_0063fc20Vec *v);
void Light_SetBit0(struct LightView_0083bfd0 *l, i32 on);

static void GizActions_SetRTL(void *flow, void *box, char **params, i32 count) {
    nuvec_s color;
    i32 id = -1;
    i32 on = 0;
    i32 have_color = 0;
    char *s;
    for (i32 i = 0; i < count; i++) {
        s = NuStrIStr(params[i], "rtl_id");
        if (s != 0) {
            s += NuStrLen("rtl_id") + 1;
            id = NuAToI(s);
        } else if ((s = NuStrIStr(params[i], "r=")) != 0) {
            s += NuStrLen("r") + 1;
            color.x = NuAToF(s);
            have_color = 1;
        } else if ((s = NuStrIStr(params[i], "g=")) != 0) {
            s += NuStrLen("g") + 1;
            color.y = NuAToF(s);
            have_color = 1;
        } else if ((s = NuStrIStr(params[i], "b=")) != 0) {
            s += NuStrLen("b") + 1;
            color.z = NuAToF(s);
            have_color = 1;
        } else if (NuStrIStr(params[i], "TRUE") != 0) {
            on = 0;
        } else if (NuStrIStr(params[i], "FALSE") != 0) {
            on = 1;
        }
    }
    if (id != -1) {
        char *e = RtlFindEntryByUserId(id);
        if (e != 0) {
            FUN_0083c050((struct Unk_0063fc80Owner *)WORLD, (struct Unk_0063fc80Src *)e, id);
            if (have_color) {
                Unk_0083bff0((struct Unk_0063fc20Obj *)e, (struct Unk_0063fc20Vec *)&color);
            }
            Light_SetBit0((struct LightView_0083bfd0 *)e, on);
        }
    }
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GameAnimObjectData {
    u16 flags;       // 0x00
    i16 platform_id; // 0x02
    u32 glow_flags;  // 0x04
};

struct GIZFORCE_s {
    char name[0x10];            // 0x00
    nuvec_s v10;                // 0x10
    nuvec_s position;           // 0x1c
    GAMEANIMSET_s *anim_set;    // 0x28
    u32 special2c[3];           // 0x2c, nuhspecial_s
    GameObject_s *using_object; // 0x38
    i32 reset_word;             // 0x3c
    struct GfGroup *group;      // 0x40
    f32 f44;                    // 0x44
    f32 f48;                    // 0x48
    f32 f4c;                    // 0x4c
    f32 f50;                    // 0x50
    f32 f54;                    // 0x54
    f32 animation_speed;        // 0x58
    f32 start_frame;            // 0x5c
    f32 end_frame;              // 0x60
    f32 f64;                    // 0x64
    f32 f68;                    // 0x68
    f32 f6c;                    // 0x6c
    f32 f70;                    // 0x70
    u32 flags74;                // 0x74
    u8 pad78[0x7c - 0x78];
    u8 b7c; // 0x7c
    u8 b7d; // 0x7d
    u8 b7e; // 0x7e
    u8 pad7f;
    i16 room_id;      // 0x80
    i16 sfx_process;  // 0x82
    i16 sfx_complete; // 0x84
    i16 sfx_return;   // 0x86
    i16 s88;          // 0x88, resolved in PostLoad when flags bit 10 is set
    u16 score;        // 0x8a
    u16 s8c;          // 0x8c
    u16 s8e;          // 0x8e
    nuvec_s v90;      // 0x90
    f32 f9c;          // 0x9c

    union {
        u32 flags; // 0xa0

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
            u32 flags_lo : 2;
            u32 bit4 : 1;
            u32 in_stack : 1;
            u32 bit6 : 1;
            u32 on_screen : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 bit13 : 1;
            u32 bit14 : 1;
            u32 bit15 : 1;
            u32 bit16 : 1;
            u32 flags_17 : 4;
            u32 being_used : 1; // bit 21
        };
    };
};

struct GfForce;

struct GfGroup {
    GfForce *forces[8]; // 0x00
    f32 height;         // 0x20
    u16 flags24;        // 0x24
    u8 count;           // 0x26
    u8 configured;      // 0x27
};

struct GIZFORCESYS_s {
    GIZFORCE_s *forces; // 0x00
    GIZFORCE_s **p4;    // 0x04
    GIZMO_s **p8;       // 0x08
    u16 max;            // 0x0c
    u16 count;          // 0x0e
    u16 count_visible;  // 0x10
    u16 count_hit_test; // 0x12
    void *pool;         // 0x14
    GfGroup groups[8];  // 0x18
};

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

extern i32 GizForceSFX_load_version;
extern WORLDINFO_s *GizForceSFX_worldinfo;
extern GIZFORCE_s *GizForceSFX_force;
extern NUFPCOMJMP GizForceSFX_ConfigKeywords[];

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(nufpar_s *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

char *NuSpecialGetName(nuhspecial_s *sp);

struct Unk486120View {
    char pad0[0xb8c];
    void *buf;
};

static GIZFORCE_s *GizForceFindByNameUnk00486150(WORLDINFO_s *world, char *name) {
    GIZFORCESYS_s *system = world->giz_force_sys;
    if (system != 0) {
        GIZFORCE_s *force = system->forces;
        for (i32 i = 0; i < system->count; i++, force++) {
            if (force->anim_set != 0) {
                for (GAMEANIMOBJ_s *object = force->anim_set->objects; object != 0; object = object->next) {
                    char *special_name = NuSpecialGetName(&object->special);
                    if (special_name != 0 && NuStrICmp(name, special_name) == 0) {
                        return force;
                    }
                }
            }
        }
    }
    return 0;
}

static void GizForceSFX_forcename(NUFPAR *parser) {
    GizForceSFX_force = 0;
    if (NuFParGetWord(parser)) {
        GizForceSFX_force = GizForceFindByNameUnk00486150(GizForceSFX_worldinfo, parser->word_buf);
    }
}

static void GizForceSFX_processsfx(NUFPAR *parser) {
    if (GizForceSFX_force != 0 && NuFParGetWord(parser) && GizForceSFX_force->sfx_process == -1) {
        GizForceSFX_force->sfx_process = g_unk01096610->GetSfxId(parser->word_buf);
    }
}

static void GizForceSFX_completesfx(NUFPAR *parser) {
    if (GizForceSFX_force != 0 && NuFParGetWord(parser) && GizForceSFX_force->sfx_complete == -1) {
        GizForceSFX_force->sfx_complete = g_unk01096610->GetSfxId(parser->word_buf);
    }
}

static void GizForceSFX_returnsfx(NUFPAR *parser) {
    if (GizForceSFX_force != 0 && NuFParGetWord(parser) && GizForceSFX_force->sfx_return == -1) {
        GizForceSFX_force->sfx_return = g_unk01096610->GetSfxId(parser->word_buf);
    }
}

// The gizmo callbacks (Mac GizForces_* / GizmoForce_*), named by their
// RegisterGizmo 0x48a620 slot.

typedef struct GIZFORCEPROGRESS_s {
    u32 a0[4];    // 0x00
    u32 a10[4];   // 0x10
    u32 a20[4];   // 0x20
    u32 a30[4];   // 0x30
    u32 a40[4];   // 0x40
    u32 a50[4];   // 0x50
    u32 a60[4];   // 0x60
    u8 a70[0x40]; // 0x70
} GIZFORCEPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void GameAnimSet_SetVisibility(GAMEANIMSET *set, i32 visibility);
struct GAMEANIMOBJPOOL_s;
union variptr_u;
GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);
i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 GizmoFileReadGameAnimSet(GAMEANIMSET *set, char *world, void (*read_data)(GAMEANIMOBJ *, u8), u8 version, char *prefix, char *suffix);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);

// No Mac symbol; strncpy order (dst, src, size) is the one whose caller
// matches (src before dst loads the argument registers the other way round).
static char *GizForceUnk004864a0(char *dst, char *src, i32 size) {
    i32 i = 0;
    char *ret = dst;
    if (dst == NULL || src == NULL) {
        return NULL;
    }
    do {
        if (i++ >= size - 1) {
            break;
        }
        char c = *src;
        *dst++ = c;
        src++;
        if (c == '_') {
            break;
        }
    } while (*src != 0);
    return ret;
}

static void GizForceUnk004864f0(GIZFORCE_s *force) {
    char name[0x40];
    if (force == NULL) {
        return;
    }
    memset(force->special2c, 0, sizeof(force->special2c));
    if (!(force->flags74 & 0x40)) {
        return;
    }
    for (GAMEANIMOBJ_s *obj = force->anim_set->objects; obj != NULL; obj = obj->next) {
        char *special_name = NuSpecialGetName(&obj->special);
        if (special_name != NULL) {
            memset(name, 0, sizeof(name));
            if (GizForceUnk004864a0(name, special_name, sizeof(name))) {
                NuStrCat(name, "b");
                if (NuSpecialFind((nugscn_s *)(*(void **)&obj->special), (nuhspecial_s *)force->special2c, name, 1)) {
                    return;
                }
            }
        }
    }
}

static void edgizforce_ReadAnimSetData(GAMEANIMOBJ_s *object, u8 version) {
    if (object == NULL) {
        return;
    }
    u32 fallback[2];
    u16 *data = (u16 *)object->object_data;
    if (data == NULL) {
        data = (u16 *)fallback;
    }
    if (version > 8) {
        data[0] = EdFileReadShort();
    }
}

static i32 GizForces_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    nuvec_s tmp;
    char sfx_name[64];
    char blowup_name[32];
    u8 version = EdFileReadChar();
    GizForceSFX_load_version = version;
    sys->count = EdFileReadShort();
    if (sys->count == 0) {
        return 1;
    }
    GIZFORCE_s *force = sys->forces;
    for (i32 i = 0; i < sys->count; i++, force++) {
        EdFileRead(force->name, 0x10);
        EdFileReadNuVec(&force->v10);
        if (version == 1) {
            EdFileReadNuVec(&tmp);
        }
        force->f44 = EdFileReadFloat();
        if (version >= 8) {
            force->f4c = EdFileReadFloat();
        }
        force->f54 = EdFileReadFloat();
        if (version == 1) {
            EdFileReadNuVec(&tmp);
            EdFileReadShort();
        }
        force->flags74 = EdFileReadInt();
        if (version <= 12) {
            force->flags74 |= 0x800;
        }
        force->b7c = EdFileReadChar();
        if (version >= 11) {
            force->b7d = EdFileReadChar();
            if (version == 11 && force->b7d) {
                force->b7d = 1 << (force->b7d - 1);
            }
        }
        force->b7e = EdFileReadChar();
        if (version == 1) {
            EdFileReadChar();
        }
        GizmoFileReadGameAnimSet(force->anim_set, (char *)world, edgizforce_ReadAnimSetData, version, "GizForce", force->name);
        force->start_frame = EdFileReadFloat();
        force->end_frame = EdFileReadFloat();
        if (version >= 6) {
            force->f64 = EdFileReadFloat();
        }
        if (version >= 7) {
            force->f70 = EdFileReadFloat();
        } else {
            force->f70 = 1.0f;
        }
        if (version >= 3) {
            force->f6c = EdFileReadFloat();
        }
        force->s88 = -1;
        if (version >= 4) {
            if (version >= 5) {
                i32 len = EdFileReadChar();
                if (len != 0) {
                    EdFileRead(blowup_name, len);
                    force->s88 = GizmoBlowupGetNameTableId(blowup_name);
                    if (force->s88 != -1) {
                        force->flags |= 0x400;
                    }
                }
            } else {
                force->s88 = EdFileReadShort();
            }
            force->score = EdFileReadShort();
            force->s8c = EdFileReadShort();
            force->s8e = EdFileReadShort();
            EdFileReadNuVec(&force->v90);
        }
        if (version >= 10) {
            force->f9c = EdFileReadFloat();
        } else if (world->area != NULL && (world->area->flags & 1)) {
            force->f9c = 12.0f;
        } else {
            force->f9c = 1.75f;
        }
        force->sfx_process = -1;
        force->sfx_complete = -1;
        force->sfx_return = -1;
        if (version >= 14) {
            if (GizmoFileReadName(sfx_name)) {
                force->sfx_process = g_unk01096610->GetSfxId(sfx_name);
            }
            if (GizmoFileReadName(sfx_name)) {
                force->sfx_complete = g_unk01096610->GetSfxId(sfx_name);
            }
            if (GizmoFileReadName(sfx_name)) {
                force->sfx_return = g_unk01096610->GetSfxId(sfx_name);
            }
        }
        if (version <= 14) {
            force->sfx_process = -1;
            force->sfx_complete = -1;
            force->sfx_return = -1;
        }
        if (force->flags74 & 0x40) {
            GizForceUnk004864f0(force);
        }
    }
    return 1;
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

static void GizForces_AddLevelSfx(void *, void *data, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    GIZFORCESYS_s *force_sys = static_cast<GIZFORCESYS_s *>(data);
    if (force_sys == NULL) {
        return;
    }
    GIZFORCE_s *force = force_sys->forces;
    for (i32 index = 0; index < force_sys->count; ++index, ++force) {
        if (force->sfx_process != -1) {
            AddLevelSfxFromId(force->sfx_process, sfx_ids, sfx_count, max_sfx);
        }
        if (force->sfx_complete != -1) {
            AddLevelSfxFromId(force->sfx_complete, sfx_ids, sfx_count, max_sfx);
        }
        if (force->sfx_return != -1) {
            AddLevelSfxFromId(force->sfx_return, sfx_ids, sfx_count, max_sfx);
        }
    }
}

struct UnkIdData {
    u8 pad0[2];
    u16 id; // 0x02
};

struct UnkIdNode {
    UnkIdNode *next; // 0x00
    u8 pad4[0x24 - 4];
    UnkIdData *data; // 0x24
};

struct UnkIdOwner {
    u8 pad0[0x24];
    UnkIdNode *head; // 0x24
};

struct UnkIdObj {
    u8 pad0[0x28];
    UnkIdOwner *owner; // 0x28
    u8 pad2c[0xa0 - 0x2c];
    u32 flags; // 0xa0
};

struct UnkIdSrc {
    u8 pad0[0x15b8];
    u16 id; // 0x15b8
};

struct Unk00487280Cam {
    char pad0[0x7c];
    u8 flags;
};

struct Unk00487280World {
    char pad0[0x130];
    Unk00487280Cam *cam;
};

struct Unk00487280Player {
    char pad0[0x1fc];
    u8 flags;
    char pad1fd[0xb64 - 0x1fd];
    i32 b64;
    char padb68[4];
    f32 b6c;
    char padb70[0xb82 - 0xb70];
    u8 b82;
};

struct Unk004870b0Node {
    Unk004870b0Node *next;
    char special[4];
};

struct Unk004870b0Inner {
    char pad0[0x24];
    Unk004870b0Node *list;
};

struct Unk004870b0Obj {
    char pad0[0x28];
    Unk004870b0Inner *inner;
};

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET *set, nuvec_s *centre, f32 *radius, f32 *radius_xz, i32 frame_selection,
                                   i32 include_animated, i32 include_static);

static void FUN_00486d20(GIZFORCE_s *force, i32 frames) {
    force->position = force->v10;
    force->f68 = 1.0f;
    GameAnimSet_GetCentreAndRadius(force->anim_set, &force->position, &force->f68, 0, frames, 1, 1);
}

struct GizForceAnimData {
    u8 flags; // 0x00
    u8 pad1;
    i16 platform_id; // 0x02
};

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);
struct NUGSCN_s;
struct nuvec_s;
i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);
void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);
void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);
int NuSpecialExistsFn(nuhspecial_s *sp);

static void ForceResetSingle(WORLDINFO_s *world, GIZFORCE_s *force) {
    force->flags = (force->flags & 0xffe2049f) | 3;
    force->animation_speed = 1.0f;
    force->f48 = 0.0f;
    force->f50 = 0.0f;
    force->reset_word = 0;
    if (force->anim_set == NULL) {
        return;
    }
    for (GAMEANIMOBJ_s *object = force->anim_set->objects; object != NULL; object = object->next) {
        GizForceAnimData *data = (GizForceAnimData *)object->object_data;
        data->platform_id = -1;
        if (world->terrain != NULL && (data->flags & 1) == 0 && NuSpecialExistsFn(&object->special) != 0) {
            data->platform_id = (i16)FindPlatInst(NuSpecialGetInstanceix(&object->special));
            if (data->platform_id != -1) {
                force->flags |= 0x100;
            }
        }
    }
    force->room_id = world->scn140 != NULL ? NuPortalWhichRoom((NUGSCN_s *)world->scn140, &force->v10) : -1;
    GameAnimSet_SetOffset(force->anim_set, &v000);
    FUN_00486d20(force, 2);
    GameAnimSet_EvaluateState(force->anim_set);
}

u64 Cheats_CheckFlags(u64 flags);
f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 g_unk0093e24c;

void GizForce_PlayForwards(GIZFORCE_s *force);

void GizForce_PlayBackwards(GIZFORCE_s *force);

static f32 GizForce_GetHeight(Unk004870b0Obj *o) {
    if (o != 0 && o->inner != 0) {
        f32 lo = 1e9f;
        f32 hi = -1e9f;
        for (Unk004870b0Node *n = o->inner->list; n != 0; n = n->next) {
            nuvec_s mn;
            nuvec_s mx;
            NuSpecialGetBounds(n->special, &mn, &mx);
            if (mn.y < lo) {
                lo = mn.y;
            }
            if (mx.y > hi) {
                hi = mx.y;
            }
        }
        return hi - lo;
    }
    return 0.0f;
}

struct GfForce {
    u8 pad0[0x28];
    GAMEANIMSET_s *anim_set; // 0x28
    u8 pad2c[0x40 - 0x2c];
    GfGroup *group; // 0x40
    u8 pad44[0xa0 - 0x44];
    u32 flags; // 0xa0
};

static void GizForce_AddToStack(GfForce *force) {
    if ((force->flags & 0x20) == 0 && force->group != 0 && force->group->count < 8) {
        if (force->group->count != 0) {
            GfForce *previous = force->group->forces[force->group->count - 1];
            force->group->height += GizForce_GetHeight((Unk004870b0Obj *)previous);
        }
        force->group->forces[force->group->count] = force;
        ++force->group->count;
        force->flags |= 0x20;
    }
}

// from saga-pc legogame/gizforce.cpp; the slot_words view of the group
// aliases the forces array (slot 8 is combined_height).
void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);

void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32);
void GameAnimSet_DrawReflection(GAMEANIMSET_s *set, i32 axis, f32 offset, struct numtx_s *matrix);
struct numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, struct numtx_s *mtx);
i32 MatrixReflection(struct numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, struct numtx_s *result);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

struct Unk487630View {
    char pad0[0x9db];
    char f9db;
    char pad9dc[0x1618 - 0x9dc];
    void *f1618;
};

struct Sub004875b0 {
    char pad0[0x18];
    i32 state;
};

struct Giz004875b0 {
    char pad0[0x28];
    Sub004875b0 *sub;
    char pad1[0x4c - 0x2c];
    f32 f4c;
    char pad2[0x74 - 0x50];
    u32 f74;
    char pad3[0xa0 - 0x78];
    u32 fa0;
};

i32 GizForce_Complete(GIZFORCE_s *force);

struct PART_s;

__declspec(align(8)) struct GizForceAddPart {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity;   // 0x08
    GameObject_s *owner; // 0x0c
    u32 pad10;
    f32 f14;     // 0x14
    f32 f18;     // 0x18
    f32 gravity; // 0x1c
    u32 pad20;
    nuhspecial_s *special; // 0x24
    u32 pad28;
    u32 flags; // 0x2c
    u32 pad30[4];
    void (*collide)(PART_s *part);          // 0x40
    void (*kill)(PART_s *part, i32 reason); // 0x44
    u32 pad48[(0x9c - 0x48) / 4];
    f32 time_step; // 0x9c
    i32 group;     // 0xa0
    u32 pada4[(0xd8 - 0xa4) / 4];
};

struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;

numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel, f32 spd, f32 grav);
void PartCollide_3D(PART_s *part);
void PartKill_ForceThrow(PART_s *part, i32 reason);
struct AddPartParams;
PART_s *AddPart(AddPartParams *params);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void PlaySfx(char *name, nuvec_s *position);

static i32 GizmoForce_GetOutput(GIZMO_s *gizmo, i32 output, i32 force_read) {
    GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
    if (((!(force->flags & 2) && force->s88 == -1) || !(force->flags & 1)) && force_read == 0) {
        return 0;
    }
    switch (output) {
        case 0:
            if (force->anim_set != NULL && force->anim_set->state == 2) {
                return 1;
            }
            break;
        case 1:
            if (force->anim_set != NULL && force->anim_set->state != 0) {
                return 1;
            }
            break;
        case 2:
            if (force->anim_set != NULL && force->anim_set->state == 0) {
                return 1;
            }
            break;
        case 3:
            if (force->group != NULL && (force->group->flags24 & 2)) {
                return 1;
            }
            break;
        case 4:
            if (force->group != NULL && (force->group->flags24 & 4)) {
                return 1;
            }
            break;
        case 5:
            if (force->flags & 0x10000) {
                return 1;
            }
            break;
        case 6:
            return GizForce_Complete((GIZFORCE_s *)force);
        case 7:
            if (force->flags & 0x200000) {
                return 1;
            }
            break;
    }
    return 0;
}

static void GizForces_ClearProgress(void *world, void *progress_ptr) {
    GIZFORCEPROGRESS *progress = (GIZFORCEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->a0, 0xff, sizeof(progress->a0));
        memset(progress->a10, 0xff, sizeof(progress->a10));
        memset(progress->a20, 0, sizeof(progress->a20));
        memset(progress->a30, 0, sizeof(progress->a30));
        memset(progress->a40, 0, sizeof(progress->a40));
        memset(progress->a50, 0, sizeof(progress->a50));
        memset(progress->a60, 0, sizeof(progress->a60));
        memset(progress->a70, -1, sizeof(progress->a70));
    }
}

static void GizForces_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
    GIZFORCEPROGRESS *progress = (GIZFORCEPROGRESS *)progress_ptr;
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    GIZFORCE_s *record;
    GfGroup *group;
    i32 index;
    i32 g;
    i32 slot;
    i32 word;
    u32 bit;
    GizForces_ClearProgress(world, progress);
    if (progress == NULL) {
        return;
    }
    record = sys->forces;
    for (index = 0; index < sys->count; ++index, ++record) {
        if (index >= 128) {
            break;
        }
        word = index / 32;
        bit = 1u << (index & 31);
        if (!record->visible) {
            progress->a10[word] &= ~bit;
        }
        if (!record->active) {
            progress->a0[word] &= ~bit;
        }
        if (record->bit9) {
            progress->a20[word] |= bit;
        }
        if (record->bit11) {
            progress->a30[word] |= bit;
        }
        if (record->bit14) {
            progress->a40[word] |= bit;
        }
        if (record->bit15) {
            progress->a50[word] |= bit;
        }
        if (record->bit16) {
            progress->a60[word] |= bit;
        }
    }
    for (g = 0; g < 8; ++g) {
        group = &sys->groups[g];
        for (slot = 0; slot < 8; ++slot) {
            if (slot < group->count) {
                progress->a70[g * 8 + slot] = (u8)((GIZFORCE_s *)group->forces[slot] - sys->forces);
            } else {
                progress->a70[g * 8 + slot] = 0xff;
            }
        }
    }
}

extern i32 force_gizmotype_id;

struct Unk487ca0Pad {
    nupad_s *pad;
};

struct Unk487ca0Player {
    char pad0[0x1fc];
    u8 flags;
    char pad1fd[0x112c - 0x1fd];
    Unk487ca0Pad *pads;
};

void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

struct GizForceBoltOwner {
    u8 pad0[0x24c];
    i8 player_index; // 0x24c
};

struct GizForceBolt {
    u8 pad0[4];
    GizForceBoltOwner *owner; // 0x04
    u8 pad8[0x88 - 8];
    nuvec_s position; // 0x88
    u8 pad94[0xac - 0x94];
    nuvec_s direction; // 0xac
    u8 padb8[0x100 - 0xb8];
    u16 hit_platform; // 0x100
    u8 pad102;
    u8 type_id; // 0x103
};

struct GizForceHitSys {
    u8 pad0[8];
    GIZMO_s **gizmos; // 0x08
    u8 padc[0x12 - 0xc];
    u16 count; // 0x12
};

struct GizForceBoltSys {
    u8 pad0[0xc];
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points,
                           i32 a); // 0x0c
};

extern GizForceBoltSys *BoltSys;
struct BoltTypeKw_s;
struct BTWorld_s;
struct BOLT_s;
typedef nuvec_s NUVEC;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt);
i32 SphereSphereOverlap(NUVEC *a, f32 radius_a, NUVEC *b, f32 radius_b);
void GameCam_HitJudder(void);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct bolt_s;
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *hit_flags);

struct GizForceBoltType {
    u8 pad0[0x58];
    u64 flags; // 0x58
    u8 pad60[4];
    f32 near_dist2; // 0x64
    f32 mid_dist2;  // 0x68
    u16 near_angle; // 0x6c
    u16 mid_angle;  // 0x6e
    u16 far_angle;  // 0x70
};

struct GizForceSetRef {
    u8 pad0[0x10];
    GizForceHitSys *sys; // 0x10
};

extern nuvec_s v001;

f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);

static void GizForces_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    GIZFORCEPROGRESS *progress = (GIZFORCEPROGRESS *)progress_ptr;
    memset(sys->groups, 0, sizeof(sys->groups));
    GIZFORCE_s *force = sys->forces;
    i32 index;
    nuvec_s offset;
    for (index = 0; index < sys->count; ++index, ++force) {
        ForceResetSingle(world, force);
        if (progress != NULL && index < 128) {
            i32 word = index / 32;
            u32 bit = 1 << (index & 31);
            force->visible = (progress->a10[word] & bit) != 0;
            force->active = (progress->a0[word] & bit) != 0;
            force->bit9 = (progress->a20[word] & bit) != 0;
            force->bit11 = (progress->a30[word] & bit) != 0;
            force->bit14 = (progress->a40[word] & bit) != 0;
            force->bit15 = (progress->a50[word] & bit) != 0;
            force->bit16 = (progress->a60[word] & bit) != 0;
        }
        if ((i8)force->b7c >= 0 && (i8)force->b7c < 8) {
            force->group = &sys->groups[(i8)force->b7c];
            ++force->group->configured;
        } else {
            force->group = NULL;
        }
    }
    if (progress != NULL) {
        for (i32 group_index = 0; group_index < 8; ++group_index) {
            for (i32 member = 0; member < 8; ++member) {
                u8 force_index = progress->a70[group_index * 8 + member];
                if (force_index >= sys->count) {
                    continue;
                }
                force = sys->forces + force_index;
                GizForce_AddToStack((GfForce *)force);
                if (force->flags & 0x20) {
                    offset.x = 0.0f;
                    offset.y = GameAnimSet_GetCompletionRatio(force->anim_set) * force->group->height;
                    offset.z = 0.0f;
                    GameAnimSet_SetOffset(force->anim_set, &offset);
                    FUN_00486d20(force, 2);
                }
            }
        }
    }
}

struct GizForceDebrisSys {
    u8 pad0[8];

    struct {
        i32 effect; // 0x00
        u8 pad4[0x14 - 4];
    } *entries; // 0x08
};

extern nuvec_s v010;

i32 qrand(void);
i32 NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);
i32 IsSfxLooping(i32 id);
void AddShoveObject(nuhspecial_s *special, i16 platform_id);
i32 ReleaseHearts(void);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
void FUN_00623f10(nuvec_s *out, nuvec_s *v, numtx_s *m);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);

static i32 GizForces_Load(void *world, void *sys);
static void GizForces_AddLevelSfx(void *world, void *sys, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
static i32 GizmoForce_GetOutput(GIZMO_s *gizmo, i32 output, i32 b);
static void GizForces_StoreProgress(void *world, void *sys, void *progress);
static void GizForces_Reset(void *world, void *sys, void *progress);

struct Unk489c60Target {
    GIZFORCE_s *force;        // 0x00
    GAMEANIMOBJ_s *animation; // 0x04
    f32 distance;             // 0x08
    i32 index;                // 0x0c
};

struct Unk489c60Los {
    u32 clear_bits[12]; // 0x00
    u32 queried_at[1];  // 0x30
};

struct Unk489c60CharData {
    u8 pad0[4];
    u8 flags; // 0x04
};

struct Unk489c60Object {
    u8 pad0[0x54];
    Unk489c60CharData *character_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0xb8c - 0x1fd];
    Unk489c60Los *los; // 0xb8c
    u8 padb90[0x1618 - 0xb90];
    GIZFORCE_s *gizforce_target; // 0x1618
    u8 pad161c[0x1624 - 0x161c];
    GAMEANIMOBJ_s *gizforce_target_object; // 0x1624
};

struct Unk489c60Pool {
    u8 pad0[8];
    GAMEANIMOBJ_s *objects; // 0x08
};

extern Unk489c60Target g_unk009c71c0[461];
extern CHEAT_s g_unk00dfb180[74];

i32 SuperWeirdo(GameObject_s *object);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 y_scale, i32 terrain_mask, i32 flags);
extern "C" i32 TerrainPlatId(void);

extern NUFPCOMJMP GizForceSFX_ConfigKeywords[5];

struct List00482180;
struct Flow00482300;
void GizAction_SetVisibility(void *a, void *b, char **args, i32 count);
void GizAction_SetGizmoVisibility(void **sys, void *b, char **args, i32 count);
void GizAction_SetPickupVisibility(void *flow, void *box, char **params, i32 count);
void GizAction_ActivateGizmo(void **sys, void *b, char **args, i32 count);
void GizAction_ActivateChar(void **flow, void *b, char **params, i32 count);
void GizAction_TurnOnFlowBox(List00482180 *list, void *b, char **args, i32 count);
void GizAction_ActivateEffect(void *flow, void *box, char **params, i32 count);
void GizAction_ActivatePartEffect(void *flow, void *box, char **params, i32 count);
void GizAction_ChangeTechnoTgt(void *flow, void *box, char **params, i32 count);
void GizAction_SetAIMessage(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count);
void GizActions_ChangeObstTriggerType(void **flow, void *box, char **params, i32 count);
void GizAction_ForceBoxReProcess(Flow00482300 *flow, void *box, char **params, i32 count);
extern GIZACTIONDEFN_s g_gizActionDefs[38];

extern i32 force_gizmotype_id;
extern i32 GizForceSFX_load_version;
extern NUFPCOMJMP GizForceSFX_ConfigKeywords[5];
extern f32 g_unk0093e24c;
extern GIZFORCE_s *GizForceSFX_force;
extern WORLDINFO_s *GizForceSFX_worldinfo;
extern Unk489c60Target g_unk009c71c0[461];
extern f32 g_unk009c8f24[2];

GIZACTIONDEFN_s g_gizActionDefs[38] = {{"SetVisibility", (void *)GizAction_SetVisibility, 0},
                                       {"SetGizmoVisibility", (void *)GizAction_SetGizmoVisibility, 0},
                                       {"SetPickupVisibility", (void *)GizAction_SetPickupVisibility, 0},
                                       {"ActivateGizmo", (void *)GizAction_ActivateGizmo, 0},
                                       {"ActivateChar", (void *)GizAction_ActivateChar, 0},
                                       {"TurnOnFlowBox", (void *)GizAction_TurnOnFlowBox, 0},
                                       {"ActivateEffect", (void *)GizAction_ActivateEffect, 0},
                                       {"ActivatePartEffect", (void *)GizAction_ActivatePartEffect, 0},
                                       {"ChangeTechnoTarget", (void *)GizAction_ChangeTechnoTgt, 0},
                                       {"SetAIMessage", (void *)GizAction_SetAIMessage, 0},
                                       {"SetAIState", (void *)GizAction_SetAIState, 0},
                                       {"CompleteLevel", (void *)GizActions_CompleteLevel, 0},
                                       {"GoToNewLevel", (void *)GizActions_GoToNewLevel, 0},
                                       {"GoThroughDoor", (void *)GizActions_GoThroughDoor, 0},
                                       {"PlayObstacle", (void *)GizActions_PlayObstacle, 0},
                                       {"PlaySpecial", (void *)GizActions_PlaySpecial, 0},
                                       {"PlayForce", (void *)GizActions_PlayForce, 0},
                                       {"ChangeObstTriggerType", (void *)GizActions_ChangeObstTriggerType, 0},
                                       {"PlayRadio", (void *)GizActions_PlayRadio, 0},
                                       {"PlayCutscene", (void *)GizActions_PlayCutscene, 0},
                                       {"StopCutscene", (void *)GizActions_StopCutscene, 0},
                                       {"HitBlowup", (void *)GizActions_HitBlowup, 0},
                                       {"ActivateBelt", (void *)GizActions_ActivateBelt, 0},
                                       {"EnableSock", (void *)GizActions_EnableSock, 0},
                                       {"ActivateGrabber", (void *)GizActions_ActivateGrabber, 0},
                                       {"canTakeOver", (void *)GizActions_CanTakeOver, 0},
                                       {"canReleaseTakeOver", (void *)GizActions_CanReleaseTakeOver, 0},
                                       {"SetRailSpecial", (void *)GizActions_SetRailSpecial, 0},
                                       {"PlaySfx", (void *)GizActions_PlaySfx, (void *)GizActions_PlaySfxInit},
                                       {"SetObstacleLooping", (void *)GizActions_SetObstacleLooping, 0},
                                       {"PlayOverlay", (void *)GizActions_PlayOverlay, 0},
                                       {"SetSuperCounter", (void *)GizActions_SetSuperCounter, 0},
                                       {"GetNextSignalSuit", (void *)GizActions_GetNextSignalSuit, 0},
                                       {"ActivateEpisodeLevelSelect", (void *)GizActions_ActivateEpisodeLevelSelect, 0},
                                       {"HubSwitchHeroVillain", (void *)GizActions_HubSwitchHeroVillain, 0},
                                       {"SetRTL", (void *)GizActions_SetRTL, 0},
                                       {"ForceBoxReProcess", (void *)GizAction_ForceBoxReProcess, 0}};
i32 force_gizmotype_id = -1;
i32 GizForceSFX_load_version = 99999;
NUFPCOMJMP GizForceSFX_ConfigKeywords[5] = {{"forcename", GizForceSFX_forcename},
                                            {"processsfx", GizForceSFX_processsfx},
                                            {"completesfx", GizForceSFX_completesfx},
                                            {"returnsfx", GizForceSFX_returnsfx}};
f32 g_unk0093e24c = 5.0f;
GIZFORCE_s *GizForceSFX_force = 0;
WORLDINFO_s *GizForceSFX_worldinfo = 0;
Unk489c60Target g_unk009c71c0[461] = {0};
f32 g_unk009c8f24[2] = {0};

void FUN_007c8f50(GameObject_s *p_) {
    Unk486120View *p = (Unk486120View *)p_;
    if (p->buf != 0) {
        memset(p->buf, 0, 0x630);
    }
}

// No Mac symbol; strncpy order (dst, src, size) is the one whose caller
// matches (src before dst loads the argument registers the other way round).
static char *GizForceUnk007c9180(char *dst, char *src, i32 size) {
    i32 i = 0;
    char *ret = dst;
    if (dst == NULL || src == NULL) {
        return NULL;
    }
    do {
        if (i++ >= size - 1) {
            break;
        }
        char c = *src;
        *dst++ = c;
        src++;
        if (c == '_') {
            break;
        }
    } while (*src != 0);
    return ret;
}

static f32 ForceUpdateSpeed(GIZFORCE_s *force, GameObject_s *object) {
    f32 target = 1.0f;
    if (force != NULL) {
        target = 1.0f;
        if (object != NULL && (Cheats_CheckFlags(0x400000) != 0 || *(f32 *)((u8 *)object + 0x1278) > 0.0f)) {
            target = 3.0f;
        }
    }
    return SeekValF(force->animation_speed, target, g_unk0093e24c);
}

static void GizForce_PlayForwardsFn(GIZFORCE_s *force) {
    f32 speed;
    if (force != NULL) {
        GameAnimSet_SetRepeating(force->anim_set, 0);
        if (force->animation_speed < 0.0f) {
            speed = force->end_frame * force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        } else {
            speed = force->start_frame * force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        }
    }
}

static void GizForce_PlayBackwardsFn(GIZFORCE_s *force) {
    f32 speed;
    if (force != NULL) {
        GameAnimSet_SetRepeating(force->anim_set, 0);
        if (force->animation_speed < 0.0f) {
            speed = force->start_frame * -force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        } else {
            speed = force->end_frame * -force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        }
    }
}

// The real 0x487050 is saga's GizForce_PlayForwards, but it cannot be named
// that here: GizActions_PlayForce (0x483c90, matched, same TU) calls
// GizForce_PlayForwards, and a same-TU definition under that name gets inlined
// into the caller (see brain/fn/00487050.md). Kept as GizForce_PlayForwards so
// the call stays an external reference; the bytes still match 0x487050 exactly.
void GizForce_PlayForwards(GIZFORCE_s *force) {
    if (force != 0) {
        if (force->flags & 0x40) {
            GizForce_PlayBackwardsFn(force);
        } else {
            GizForce_PlayForwardsFn(force);
        }
    }
}

// Saga's GizForce_PlayBackwards; named FUN_ for the same reason as 0x487050.
void GizForce_PlayBackwards(GIZFORCE_s *force) {
    if (force != 0) {
        if (force->flags & 0x40) {
            GizForce_PlayForwardsFn(force);
        } else {
            GizForce_PlayBackwardsFn(force);
        }
    }
}

i32 Unk_HasMatchingListId(UnkIdObj *obj, UnkIdSrc *src) {
    if ((obj->flags & 0x100) != 0) {
        u16 id = src->id;
        if ((i16)id != -1) {
            UnkIdNode *node = obj->owner->head;
            while (node != NULL) {
                if (node->data->id == id) {
                    return 1;
                }
                node = node->next;
            }
        }
    }
    return 0;
}

GIZFORCE_s *GizForces_FindForce(WORLDINFO_s *world, char *name) {
    GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c, force_gizmotype_id, name);
    if (gizmo != NULL) {
        return (GIZFORCE_s *)gizmo->object;
    }
    return NULL;
}

void FUN_004f7140(void);
extern "C" void GizActions_SetGizmoVisibility(void);
extern "C" void GizActions_SetPickupVisibility(void);
extern "C" void GizActions_ActivateGizmo(void);
void FUN_004f7c10(void);
void FUN_004f79d0(void);
extern "C" void FUN_004f4a80(void);
void FUN_004f5be0(void);
void FUN_004f5a80(void);
void FUN_004f5b30(void);
void FUN_004f6c90(void);
void FUN_004f6d80(void);
void FUN_004f6460(void);
void FUN_004f4260(void);
void FUN_004f43a0(void);
void FUN_004f4470(void);
void FUN_004f4580(void);
void FUN_004f76d0(void);
void FUN_004f8a50(void);
void FUN_004f6e70(void);
void FUN_004f8e70(void);
void FUN_004f6ee0(void);
void FUN_004f8fb0(void);
void FUN_004f7340(void);
void FUN_004f73f0(void);

struct Entry00e04e80 { // size 0xc
    char *name;        // 0x0
    void *fn04;        // 0x4
    void *fn08;        // 0x8
};

Entry00e04e80 g_unk00e04e80[55] = {
    {"SetVisibility", (void *)FUN_004f7140, NULL},
    {"SetGizmoVisibility", (void *)GizActions_SetGizmoVisibility, NULL},
    {"SetPickupVisibility", (void *)GizActions_SetPickupVisibility, NULL},
    {"ActivateGizmo", (void *)GizActions_ActivateGizmo, NULL},
    {"ActivateChar", (void *)FUN_004f7c10, NULL},
    {"TurnOnFlowBox", (void *)FUN_004f79d0, NULL},
    {"ActivateEffect", (void *)GizAction_ActivateEffect, NULL},
    {"ActivatePartEffect", (void *)GizAction_ActivatePartEffect, NULL},
    {"ChangeTechnoTarget", (void *)FUN_004f4a80, NULL},
    {"SetAIMessage", (void *)GizAction_SetAIMessage, NULL},
    {"SetAIState", (void *)GizAction_SetAIState, NULL},
    {"CompleteLevel", (void *)GizActions_CompleteLevel, NULL},
    {"GoToNewLevel", (void *)GizActions_GoToNewLevel, NULL},
    {"GoThroughDoor", (void *)GizActions_GoThroughDoor, NULL},
    {"PlayObstacle", (void *)GizActions_PlayObstacle, NULL},
    {"SetObstacleSpeed", (void *)FUN_004f5be0, NULL},
    {"StopObstacle", (void *)FUN_004f5a80, NULL},
    {"ResetObstacle", (void *)FUN_004f5b30, NULL},
    {"PlaySpecial", (void *)GizActions_PlaySpecial, NULL},
    {"PlayForce", (void *)GizActions_PlayForce, NULL},
    {"ChangeObstTriggerType", (void *)GizActions_ChangeObstTriggerType, NULL},
    {"PlayCutscene", (void *)GizActions_PlayCutscene, NULL},
    {"StopCutscene", (void *)GizActions_StopCutscene, NULL},
    {"HitBlowup", (void *)GizActions_HitBlowup, NULL},
    {"ActivateBelt", (void *)GizActions_ActivateBelt, NULL},
    {"EnableSock", (void *)GizActions_EnableSock, NULL},
    {"ActivateGrabber", (void *)GizActions_ActivateGrabber, NULL},
    {"canTakeOver", (void *)GizActions_CanTakeOver, NULL},
    {"canReleaseTakeOver", (void *)GizActions_CanReleaseTakeOver, NULL},
    {"SetRailSpecial", (void *)GizActions_SetRailSpecial, NULL},
    {"PlaySfx", (void *)GizActions_PlaySfx, (void *)GizActions_PlaySfxInit},
    {"SetObstacleLooping", (void *)GizActions_SetObstacleLooping, NULL},
    {"PlayOverlay", (void *)GizActions_PlayOverlay, NULL},
    {"SetSuperCounter", (void *)GizActions_SetSuperCounter, NULL},
    {"GetNextSignalSuit", (void *)GizActions_GetNextSignalSuit, NULL},
    {"ActivateEpisodeLevelSelect", (void *)GizActions_ActivateEpisodeLevelSelect, NULL},
    {"SetRTL", (void *)GizActions_SetRTL, NULL},
    {"ForceBoxReProcess", (void *)GizAction_ForceBoxReProcess, NULL},
    {"SetArcadeSpawnArea", (void *)FUN_004f6c90, NULL},
    {"SetArcadeFlagArea", (void *)FUN_004f6d80, NULL},
    {"GizCutSetNextClip", (void *)FUN_004f6460, NULL},
    {"SetGizmoDynamic", (void *)FUN_004f4260, NULL},
    {"SetLEDObjectVisible", (void *)FUN_004f43a0, NULL},
    {"PlayLEDAnimation", (void *)FUN_004f4470, NULL},
    {"PlayUVTexAnimation", (void *)FUN_004f4580, NULL},
    {"GiveItem", (void *)FUN_004f76d0, NULL},
    {"PaintingShootBolt", (void *)FUN_004f8a50, NULL},
    {"PaintingShootBolt", (void *)FUN_004f8a50, NULL},
    {"CharModNoTimeLimit", (void *)FUN_004f6e70, NULL},
    {"BlockEdgeGroup", (void *)FUN_004f8e70, NULL},
    {"TriggerAutoSave", (void *)FUN_004f6ee0, NULL},
    {"SetAreaAchievement", (void *)FUN_004f8fb0, NULL},
    {"ResetGizmoTimer", (void *)FUN_004f7340, NULL},
    {"SetGizHintComplete", (void *)FUN_004f73f0, NULL},
    {NULL, NULL, NULL},
};
