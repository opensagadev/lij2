// from lb1 gameapi/ai/aisys/AIBugPit.cpp

#include "AIBugPit.h"
#include "../../../nu2api/nu3d/nu3d_types.h"
#include "../../../nu2api/nu3d/nuspecial.h"
#include "../../../nu2api/nucore/common.h"
#include "../../../nu2api/nucore/nufile.h"
#include "../../../nu2api/nucore/nulist.h"
#include "../../../nu2api/nucore/numem.h"
#include "../../../nu2api/nucore/nustring.h"
#include "../../../nu2api/nucore/nuthread.h"
#include "../../../nu2api/nufile/nufpar.h"
#include "../../../nu2api/numath/nufloat.h"
#include "../../../nu2api/numath/nuinline_unk.h"
#include "../../../nu2api/numath/numtx_inline_unk.h"
#include "../../../nu2api/numath/nuplane.h"
#include "../../../nu2api/numath/nurand.h"
#include "../../../nu2api/numath/nutrig.h"
#include "../../../nu2api/numath/nutrig_unk.h"
#include "../../emptystring_unk.h"
#include "../../gameapi_types.h"
#include "../ai_types.h"
#include "../aisys_alloc.h"
#include "../aisys_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct AIACTIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    u8 pad8;       // 0x8
    u8 registered; // 0x9
    u16 id;        // 0xa
} AIACTIONENTRY;

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(struct nufpar_s *parser);
} NUFPCOMJMP;

typedef struct AICONDITIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    void *init_fn; // 0x8
} AICONDITIONENTRY;

struct AISCRIPTCONST_s {
    char name[0x20]; // 0x00
    f32 default_val; // 0x20
};

// from saga gameapi/ai/aisys/aisys.cpp

struct AIUnk6a3a20Inner {
    char pad0[0x7c];
    i32 base;
};

struct AIUnk6a3a20Mid {
    char pad0[8];
    AIUnk6a3a20Inner *inner;
};

struct AIUnk6a3a20Sys {
    u8 pad00[0x224 - 0x0];
    AIUnk6a3a20Mid *mid; // 0x224
};

struct AIUnk6a3a20Obj {
    char pad0[0x124];
    i16 index;
};

struct Unk6a3880Pos {
    char pad0[0x14];
    nuvec_s pos; // 0x14
};

struct Unk6a3880Sys {
    char pad0[0x1720];
    Unk6a3880Pos *p1698; // 0x1720
    Unk6a3880Pos *p169c; // 0x1724
};

struct Unk6a3880Obj {
    char pad0[0xd0];
    Unk6a3880Pos *owner;
};

struct AIUnk6a4260Obj {
    char pad0[0x10];
    nuvec_s pos;
};

struct AIUnk6a4260Creature {
    char pad0[0x14];
    nuvec_s pos; // 0x14
};

struct AIUnk6a4260Sys {
    u8 pad00[0x1720 - 0x0];
    AIUnk6a4260Creature *creature; // 0x1720
};

struct AIUnk6a4260Packet {
    char pad0[0xa8];
    AIUnk6a4260Obj *target;
};

struct AIUnk6a3ad0Player {
    char pad0[0xc];
    AIUnk6a3a20Obj *obj; // 0x0c
};

struct AIUnk6a3ad0Sys {
    u8 pad00[0x224 - 0x0];
    AIUnk6a3a20Mid *mid; // 0x224
    u8 pad228[0x1720 - 0x228];
    AIUnk6a3ad0Player *player0; // 0x1720
    AIUnk6a3ad0Player *player1; // 0x1724
};

struct AiSlotOwner {
    char pad0[0x244];
    char *base;
};

struct AiSlot {
    char pad0[0x38];
    AiSlotOwner *owner;
};

struct AiMaskHolder {
    char pad0[0x278];
    __int64 mask;
};

struct AiMaskCtx {
    char pad0[0x1698];
    AiMaskHolder *h1;
    AiMaskHolder *h2;
};

struct AiSlotSrc {
    char pad0[0xa4];
    AiSlot *slot;
};

struct Unk6a42c0Pos {
    char pad0[0x14];
    nuvec_s pos; // 0x14
};

struct Unk6a42c0Target {
    char pad0[0x10];
    nuvec_s pos;
};

struct Unk6a42c0Sys {
    u8 pad00[0x1720 - 0x0];
    Unk6a42c0Pos *p1698; // 0x1720
    Unk6a42c0Pos *p169c; // 0x1724
};

struct Unk6a42c0Packet {
    char pad0[0xa8];
    Unk6a42c0Target *target;
};

struct AIPATHCNXTYPE_s {
    u32 connection_flag;   // 0x00
    void *context;         // 0x04
    char name[0x40];       // 0x08
    char short_name[0x20]; // 0x48
    u32 flags;             // 0x68
};

typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

struct Unk6addf0Ent {
    char pad0[4];
    nuvec_s pos;
    char pad1[0x14 - 0x10];
    f32 radius;
    char pad2[0x5c - 0x18];
};

struct Unk6addf0Sel {
    char pad0[0x10];
    u8 a;
    u8 b;
};

struct Unk6addf0Set {
    char pad0[0x7c];
    Unk6addf0Ent *ents;
};

struct Unk6addf0Obj {
    u8 pad00[0x104 - 0x0];
    nuvec_s v104; // 0x104
    f32 f110;     // 0x110
    u8 pad114[0x158 - 0x114];
    Unk6addf0Set *set; // 0x158
    Unk6addf0Sel *cur; // 0x15c
    u8 pad160[0x1c4 - 0x160];
    nuvec_s v1b8; // 0x1c4
    u8 pad1d0[0x1d4 - 0x1d0];
    f32 f1c4; // 0x1d4
    u8 pad1d8[0x1e4 - 0x1d8];
    Unk6addf0Sel *sel; // 0x1e4
};

struct Unk6af250Inner {
    char pad0[0xa8];
    int time;
};

struct Unk6af250Ret {
    int pad0;
    Unk6af250Inner *inner;
};

i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
void xState(NUFPAR *parser);
void xParam(NUFPAR *parser);
void xConst(NUFPAR *parser);
void xConditionMacro(struct nufpar_s *parser);
void xActionMacro(struct nufpar_s *parser);
void xRefScript(struct nufpar_s *parser);
void xDeriveFromScript(NUFPAR *parser);
void xInclude(struct nufpar_s *parser);
void xActions(struct nufpar_s *parser);
void xConditions(struct nufpar_s *parser);
void xEndState(NUFPAR *parser);
f32 AIUnk_DistToObjPos(Unk6a3880Sys *sys, void *unused, Unk6a3880Obj *obj);
f32 AIUnk_DistToTarget(AIUnk6a4260Sys *sys, AIUnk6a4260Packet *packet, i32 enabled, void *unused, AIUnk6a4260Obj *target);
f32 AIUnk_DistToTargets(Unk6a42c0Sys *sys, Unk6a42c0Packet *packet, i32 enabled, void *unused, Unk6a42c0Target *target);
f32 AIUnk_DistXZToObjPos(Unk6a3880Sys *sys, void *unused, Unk6a3880Obj *obj);
f32 AIUnk_IsIndexCurrent(AIUnk6a3a20Sys *sys, void *unused, AIUnk6a3a20Obj *obj, void *unused2, i32 value);
f32 AIUnk_IsIndexCurrentEither(AIUnk6a3ad0Sys *sys, void *unused, void *unused1, void *unused2, i32 value);
f32 AIUnk_IsIndexCurrentPlayer(AIUnk6a3ad0Sys *sys, void *unused, void *unused1, void *unused2, i32 value);
f32 Condition_AlwaysTrue(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_AlwaysTrueInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_BaddyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_BaddyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_CurrentLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_CurrentLocatorIsInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_EitherPlayerInTriggerArea(AiMaskCtx *ctx, AiSlotSrc *src, int a2, int a3, AiSlot *slot);
f32 Condition_GoodyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_GoodyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_GotLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_GotLocatorSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_GotOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_GotTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_IAm(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_IAmInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
void *Condition_InLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_InTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_InterruptID(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_LevelNodeRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_LocatorRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_LocatorRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_LocatorRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_NearestOpponentRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_NodeRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OpponentBelow(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OpponentInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_OpponentInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_OpponentOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OpponentOnSamePath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OpponentRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OpponentToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_OpponentToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_OpponentToLocatorXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OpponentToLocatorY(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OpponentToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OriginRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_OriginRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_Param(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_PathBlocked(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_Player1InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_Player2InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_Player2Range(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_PlayerInLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
void *Condition_PlayerInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_PlayerOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_PlayerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
void *Condition_PlayerToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
f32 Condition_PlayerToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_Random(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_StuckTime(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_TimeOffPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_Timer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 Condition_YawToOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
f32 FUN_00976c80(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);
i32 Action_BlockPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                     f32 elapsed);
i32 Action_CanSeeBehind(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_CheckWallSplines(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_Circle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                  f32 elapsed);
i32 Action_CircleOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);
i32 Action_CirclePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed);
i32 Action_ClearInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                          f32 dt);
i32 Action_DontPush(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_DontUseShadowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                       f32 elapsed);
i32 Action_FaceOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed);
i32 Action_FacePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);
i32 Action_FlatTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_FollowOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);
i32 Action_FollowPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);
i32 Action_FollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed);
i32 Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                       f32 elapsed);
i32 Action_GoToNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed);
i32 Action_GoToNodeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);
i32 Action_GoToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);
i32 Action_Idle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                f32 elapsed);
i32 Action_If(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_IgnoreWallSplines(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_MoveAwayFromNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                            f32 elapsed);
i32 Action_MoveAwayFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                i32 first_time, f32 elapsed);
i32 Action_MoveAwayFromPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                              i32 first_time, f32 elapsed);
i32 Action_MoveAwayFromPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed);
i32 Action_NoLosCheck(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_NoShadows(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_NoTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_NotifyStateChange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_OverrideAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_PathConnectionMaxLength(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                   i32 first_time, f32 elapsed);
i32 Action_PathConnectionObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                  i32 first_time, f32 elapsed);
i32 Action_RequiresLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_ResetTimer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                      f32 time);
i32 Action_ResetToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_RetreatFromNearestOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                      i32 first_time, f32 elapsed);
i32 Action_RetreatFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed);
i32 Action_ReturnToState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetCircleDirection(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                              f32 time);
i32 Action_SetFullPathSearch(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetHearDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetIgnoreAntinodes(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                        f32 dt);
i32 Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);
i32 Action_SetMaxViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetMinViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetMoveRadius(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetParam(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed);
i32 Action_SetRespawnLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 elapsed);
i32 Action_SetReturnToState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_SetViewDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
i32 Action_ShadowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
void AISysCheckAntinode_Circle(APIOBJECT_s *object, AIANTINODE *antinode, NUVEC *difference, f32 radius);
void FUN_00979370(APIOBJECT_s *object, AIANTINODE *antinode, NUVEC *difference, f32 radius);
void FUN_009797b0(APIOBJECT_s *object, AIANTINODE *antinode, NUVEC *difference, f32 radius);

i32 g_unk00ad99dcb4 = 1;
NUFPCOMJMP g_unk0099dcb8[5] = {
    {"CONDITIONS", xConditions}, {"ACTIONS", xActions}, {"REFERENCESCRIPT", xRefScript}, {"}", xEndState}, {0, 0},
};
NUFPCOMJMP g_unk00ed2628[9] = {
    {"STATE", (void (*)(NUFPAR *))xState},
    {"PARAM", (void (*)(NUFPAR *))xParam},
    {"CONST", (void (*)(NUFPAR *))xConst},
    {"CONDITIONMACRO", (void (*)(NUFPAR *))xConditionMacro},
    {"ACTIONMACRO", (void (*)(NUFPAR *))xActionMacro},
    {"REFERENCESCRIPT", (void (*)(NUFPAR *))xRefScript},
    {"DERIVEFROMSCRIPT", (void (*)(NUFPAR *))xDeriveFromScript},
    {"INCLUDE", (void (*)(NUFPAR *))xInclude},
    {0, 0},
};
AICONDITIONENTRY ai_builtin_conditions[52] = {
    {"PreviousResult", 0, 0},
    {"AlwaysTrue", (void *)Condition_AlwaysTrue, (void *)Condition_AlwaysTrueInit},
    {"LocatorRange", (void *)Condition_LocatorRange, (void *)Condition_LocatorRangeInit},
    {"LocatorRangeXZ", (void *)Condition_LocatorRangeXZ, (void *)Condition_LocatorRangeInit},
    {"LocatorRangeY", (void *)Condition_LocatorRangeY, (void *)Condition_LocatorRangeInit},
    {"Timer", (void *)Condition_Timer, 0},
    {"Random", (void *)Condition_Random, 0},
    {"GotLocator", (void *)Condition_GotLocator, 0},
    {"GotLocatorSet", (void *)Condition_GotLocatorSet, 0},
    {"CurrentLocatorIs", (void *)Condition_CurrentLocatorIs, (void *)Condition_CurrentLocatorIsInit},
    {"InTriggerArea", (void *)Condition_InTriggerArea, (void *)Condition_InTriggerAreaInit},
    {"PlayerRange", (void *)Condition_PlayerRange, 0},
    {"Player2Range", (void *)Condition_Player2Range, 0},
    {"NearestPlayerRange", (void *)AIUnk_DistToObjPos, 0},
    {"NearestPlayerXZRange", (void *)AIUnk_DistXZToObjPos, 0},
    {"InLevelNode", (void *)AIUnk_IsIndexCurrent, (void *)Condition_InLevelNodeInit},
    {"PlayerInLevelNode", (void *)AIUnk_IsIndexCurrentPlayer, (void *)Condition_PlayerInLevelNodeInit},
    {"EitherPlayerInLevelNode", (void *)AIUnk_IsIndexCurrentEither, (void *)Condition_PlayerInLevelNodeInit},
    {"NodeRange", (void *)Condition_NodeRange, (void *)Condition_LevelNodeRangeInit},
    {"GotTriggerArea", (void *)Condition_GotTriggerArea, 0},
    {"PlayerInTriggerArea", (void *)Condition_Player1InTriggerArea, (void *)Condition_PlayerInTriggerAreaInit},
    {"Player2InTriggerArea", (void *)Condition_Player2InTriggerArea, (void *)Condition_PlayerInTriggerAreaInit},
    {"EitherPlayerInTriggerArea", (void *)Condition_EitherPlayerInTriggerArea, (void *)Condition_PlayerInTriggerAreaInit},
    {"BaddyInTriggerArea", (void *)Condition_BaddyInTriggerArea, (void *)Condition_BaddyInTriggerAreaInit},
    {"GoodyInTriggerArea", (void *)Condition_GoodyInTriggerArea, (void *)Condition_GoodyInTriggerAreaInit},
    {"OpponentInTriggerArea", (void *)Condition_OpponentInTriggerArea, (void *)Condition_OpponentInTriggerAreaInit},
    {"GotOpponent", (void *)Condition_GotOpponent, 0},
    {"OpponentIsAThreat", (void *)FUN_00976c80, 0},
    {"OpponentOnSamePath", (void *)Condition_OpponentOnSamePath, 0},
    {"OpponentRange", (void *)Condition_OpponentRange, 0},
    {"NearestOpponentRange", (void *)Condition_NearestOpponentRange, 0},
    {"YawToOpponent", (void *)Condition_YawToOpponent, 0},
    {"OpponentBelow", (void *)Condition_OpponentBelow, 0},
    {"OriginRange", (void *)Condition_OriginRange, 0},
    {"OriginRangeXZ", (void *)Condition_OriginRangeXZ, 0},
    {"OpponentToOrigin", (void *)Condition_OpponentToOrigin, 0},
    {"PlayerToOrigin", (void *)Condition_PlayerToOrigin, 0},
    {"OpponentToLocator", (void *)Condition_OpponentToLocator, (void *)Condition_OpponentToLocatorInit},
    {"OpponentToLocatorXZ", (void *)Condition_OpponentToLocatorXZ, (void *)Condition_OpponentToLocatorInit},
    {"OpponentToLocatorY", (void *)Condition_OpponentToLocatorY, (void *)Condition_OpponentToLocatorInit},
    {"PlayerToLocator", (void *)AIUnk_DistToTarget, (void *)Condition_PlayerToLocatorInit},
    {"NearestPlayerToLocator", (void *)AIUnk_DistToTargets, (void *)Condition_PlayerToLocatorInit},
    {"OnPath", (void *)Condition_OnPath, 0},
    {"PlayerOnPath", (void *)Condition_PlayerOnPath, 0},
    {"OpponentOnPath", (void *)Condition_OpponentOnPath, 0},
    {"TimeOffPath", (void *)Condition_TimeOffPath, 0},
    {"PathBlocked", (void *)Condition_PathBlocked, 0},
    {"InterruptID", (void *)Condition_InterruptID, 0},
    {"IAm", (void *)Condition_IAm, (void *)Condition_IAmInit},
    {"StuckTime", (void *)Condition_StuckTime, 0},
    {"Param", (void *)Condition_Param, 0},
    {0, 0, 0},
};
extern AIACTIONENTRY ai_builtin_actions[61];
i32 Unk_99e278 = 1;
f32 default_path_heighttol = 0.2f;
u8 AiLoadActivationDifficulty = 1;
i32 ai_usepackfile = 1;
f32 ai_moveradius = 0.1f;
char *AiLevelPathName = "";
f32 g_unk0099e29c = 1.0f;
f32 Unk_99e2a0 = 1.0f;
CHECK_ANTINODE_FN checkantinodefns[3] = {AISysCheckAntinode_Circle, FUN_00979370, FUN_009797b0};
f32 AIPathConnectionMargin = 0.05f;
f32 AIMovementInstructionPositiveThreshold = 0.5f;
f32 AIMovementInstructionNegativeThreshold = -0.5f;
i32 new_retreat = 1;
i32 g_aiSysNextGen = 1;
i32 g_unk0099e2c4 = 5;
f32 g_bugPitFarDist = 225.0f;
i32 AIPathDefaultChecks = 1;
f32 g_ad4348 = 0.0f;
f32 g_ad434c = 0.0f;
f32 g_ad4350 = 0.0f;
f32 g_ad4354 = 0.0f;
f32 g_ad4358 = 0.0f;
// Per-creature defaults (0xa8 bytes), indexed by AIPACKET_s::origin_index.

NULISTHDR global_aiscripts = {0};
i32 g_ad4364 = 0;
f32 g_ad4368 = 0.0f;
NULISTHDR global_aiscripts2 = {0};
f32 g_ad4374 = 0.0f;
f32 g_ad4378 = 0.0f;
i32 g_ad437c = 0;
i32 g_ad4380 = 0;
f32 g_ad4384 = 0.0f;
GMemPool *g_memPool = 0;
f32 g_ad438c = 0.0f;
f32 g_ad4390 = 0.0f;
Unk6addf0Obj *g_ad4394[8] = {0};
f32 g_ad43b4 = 0.0f;
f32 g_ad43b8 = 0.0f;
f32 g_ad43bc = 0.0f;
AISCRIPTCONST_s aiscript_const[8] = {0};
f32 g_ad44e0 = 0.0f;
f32 g_ad44e4 = 0.0f;
f32 g_ad44e8 = 0.0f;
f32 g_ad44ec = 0.0f;
AISCRIPT *load_aiscript = 0;
AISTATE *g_unk00ad44fc = 0;
AICONDITIONENTRY *ai_script_conditions = 0;
AIACTIONENTRY *g_unk010940e4 = 0;
NULISTHDR *g_unk010940e8 = 0;
NULISTHDR *load_conditionshdr = 0;
NULISTHDR *load_actionshdr = 0;
i32 condition_has_no_goto = 0;
char *load_path = 0;
void *load_pakfile = 0;
i32 aiscript_const_curr = 0;
i32 g_unk00ad4524 = 0;
i32 g_unk01094108 = 0;
i32 g_unk0109410c = 0;
i32 g_unk01094110 = 0;
f32 g_unk00ad4538 = 0.0f;
AIPACKET_s *AiEvalExpressionPacket = 0;
AISCRIPTPROCESS *AiEvalExpressionProcessor = 0;
i32 g_ad4544 = 0;
AIPATHCNXTYPE_s aipathcnxtypes[32] = {0};
i32 naipathcnxtypes = 0;
u8 AiLoadMinimumRespawnCount = 0;
u8 AiLoadMaximumRespawnCount = 0;
u8 g_bugPitParseSkip = 0;
AIANTINODE dynamic_antinodes[64] = {0};
f32 AiLoadMinimumRespawnTime = 0.0f;
f32 AiLoadMaximumRespawnTime = 0.0f;
f32 AiLoadStartStagger = 0.0f;
i32 ai_onlyusepackfile = 0;
struct AISCRIPTPROCESS_s *g_unk010964c0 = 0;
i32 active_goody_count = 0;
i32 active_baddy_count = 0;
u8 (*g_unk010964cc)(char *name) = 0;
u8 (*SpecialRouteCharacterTypeIDFn)(char *name) = 0;
static void *g_ad68f4 = 0;
static void *g_ad68f8 = 0;
i32 (*g_unk010964dc)(i32 id) = 0;
i32 (*g_unk00ad6900)(char *name) = 0;
char *(*g_unk00ad6904)(i32 id) = 0;
i32 g_unk00ad6908 = 0;
static void *g_ad690c = 0;
static void *g_ad6910 = 0;
void (*ScriptProcessFirstTimeActionFn)(AISYS_s *, AIPACKET_s *, AISCRIPTPROCESS_s *) = 0;
i32 (*AIActionParseSpeedFn)(char *str, u8 *out) = 0;
i32 (*AIRespawnOnPathFn)(APIOBJECT_s *) = 0;
i32 (*AIBigJumpToDestinationFn)(APIOBJECT_s *, nuvec_s *) = 0;
void (*GameAILoadFn)(AISYS_s *system, i32 version, nugscn_s *scene, VARIPTR *buffer, VARIPTR *buffer_end) = 0;
i32 g_unk01096510 = 0; // game param lookup callback (set by Unk_00978870)
f32 (*g_ad692c)(APIOBJECT_s *) = 0;
f32 (*GetViewRangeFn)(i32 model_id) = 0;
f32 (*GetHearDistanceFn)(i32 model_id) = 0;
f32 (*GetMaxViewHeightFn)(i32 model_id) = 0;
f32 (*GetMinViewHeightFn)(i32 model_id) = 0;
static i32 (*g_ad6940)(struct AISYS_s *, nuhspecial_s *) = 0;
Unk6af250Ret *(*g_unk00ad6944)(int) = 0;
void *g_unk00ad6948 = 0;
i32 (*g_unk00ad694c)(i32 type, char *name) = 0;
i32 g_unk00ad6954 = 0;
i32 g_unk00ad6958 = 0;
AIGETNAMEDAPIOBJECT *GetNamedAPIObjectFn = 0;
nuvec_s *(*GetAICreatureOriginFn)(AISYS_s *sys, AIPACKET_s *packet) = 0;
i32 geom = 0;
u8 dme_b = 0;
u8 dme_r = 0;
u8 dme_g = 0;

struct AIPATH_s;
struct AIPATHNODE_s;
struct nuhspecial_s;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static i32 NuAngSubInline(i32 a, i32 b);
static f32 NuFsign(f32 f);
static i16 NuASin(f32 sin);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

static void NuVecZeroInline(f32 *v);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static void NuVec4NormInline(f32 *out, f32 *v);
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
static f32 NuVecDotInline(f32 *a, f32 *b);
static f32 NuVecMagSqrInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuVecMagInline(f32 *v);
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

static i32 NuVecInBoxInline(f32 *p, f32 *min, f32 *max) {
    if (p[0] > min[0] && p[0] < max[0] && p[1] > min[1] && p[1] < max[1] && p[2] > min[2] && p[2] < max[2]) {
        return 1;
    }
    return 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

struct __declspec(align(16)) AiVecXZ {
    f32 x, y, z;
};

struct ChainPool : ChainOwnerB {
    // Release() with a constant size, as inlined into the class deletes.
    __forceinline void Free(void *p, i32 size) {
        if (p != NULL) {
            Unlink((char *)p, size);
            i32 index = (size - 1) / 32;
            *(ChainNodeB **)p = bucket[index];
            bucket[index] = (ChainNodeB *)p;
            count++;
            bucket_count[index]++;
        }
    }
};
struct GMemPool;

// from lij1 gameapi/menu_unk.cpp
#include <xmmintrin.h>

struct PC_DISPLAY_MODE {
    u8 unk_00[0x10];
};

struct PC_DEVICE_BACKEND {
    u8 unk_00[0x61c];
    PC_DISPLAY_MODE *display_modes; // 0x61c
    u8 unk_620[0x1c];
    u8 multisample_enabled;     // 0x63c
    u8 pad63d[3];               // 0x63d
    i32 multisample_quality[5]; // 0x640

    bool SupportsMultisample(i32 type) {
        return multisample_enabled && multisample_quality[type] != -1;
    }

    PC_DISPLAY_MODE *GetDisplayMode(i32 index);
    u8 SupportsAnyMultisample();
};

u8 PC_DEVICE_BACKEND::SupportsAnyMultisample() {
    for (i32 index = 0; index != 5; index++) {
        if (index != 0 && SupportsMultisample(index)) {
            return 1;
        }
    }
    return 0;
}

void Unk_00974270(void) {
}

extern "C" void SetScriptErrorLevel(u32 level) {
    if (level <= 2u) {
        g_unk00ad4524 = level;
    }
}

// Lone `ret`s in the shipped build (debug reports compiled out; bodies in
// unk_0069e110.cpp). Static and empty: calls vanish until one passes a pointer
// (xConst), then stay.
static void AIDebugUnk006a10a0(...) {
}

static void AIDebugUnk006a10b0(...) {
}

static void AIDebugUnk006a10c0(...) {
}

// from saga-pc gameapi/aisysall.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct AICONDITIONDEFTcs_974b50;

typedef struct AICONDITIONDEFTcs_974b50 {
    // size 0xc
    const char *nameTcs_974b50;
    u8 pad04[0x8];
} AICONDITIONDEFTcs_974b50;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
i32 NuStrICmp(const char *a, const char *b);
extern AICONDITIONDEFTcs_974b50 api_aiconditiondefs[];

AICONDITIONDEFTcs_974b50 *AIConditionFind(char *nameTcs_974b50) {
    AICONDITIONDEFTcs_974b50 *definition;

    if ((*(AICONDITIONDEFTcs_974b50 **)&(*(struct AICONDITIONENTRY_s **)&ai_script_conditions)) != NULL) {
        definition = (*(AICONDITIONDEFTcs_974b50 **)&(*(struct AICONDITIONENTRY_s **)&ai_script_conditions));
        // MATCH-EXCEPTION: guarded do-while instead of the for loop used by AIActionFind; the original tests
        // the first name in memory before loading it for the compare, which only this loop shape gives.
        if (definition->nameTcs_974b50 != NULL) {
            do {
                if (NuStrICmp(nameTcs_974b50, definition->nameTcs_974b50) == 0) {
                    return definition;
                }
                definition++;
            } while (definition->nameTcs_974b50 != NULL);
        }
    }

    for (definition = api_aiconditiondefs; definition->nameTcs_974b50 != NULL; definition++) {
        if (NuStrICmp(nameTcs_974b50, definition->nameTcs_974b50) == 0) {
            return definition;
        }
    }

    return NULL;
}

extern AICONDITIONDEFTcs_974b50 api_aiconditiondefs[50];

// from saga-pc gameapi/aisysall.cpp
struct AIACTIONDEFTcs_974bb0;

typedef struct AIACTIONDEFTcs_974bb0 {
    // size 0xc
    const char *nameTcs_974bb0;
    u8 pad04[0x8];
} AIACTIONDEFTcs_974bb0;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

AIACTIONDEFTcs_974bb0 *AIActionFind(char *nameTcs_974bb0) {
    AIACTIONDEFTcs_974bb0 *definition;

    if ((*(AIACTIONDEFTcs_974bb0 **)&g_unk010940e4) != NULL) {
        for (definition = (*(AIACTIONDEFTcs_974bb0 **)&g_unk010940e4); definition->nameTcs_974bb0 != NULL; definition++) {
            if (NuStrICmp(nameTcs_974bb0, definition->nameTcs_974bb0) == 0) {
                return definition;
            }
        }
    }

    for (definition = ((AIACTIONDEFTcs_974bb0 *)&ai_builtin_actions); definition->nameTcs_974bb0 != NULL; definition++) {
        if (NuStrICmp(nameTcs_974bb0, definition->nameTcs_974bb0) == 0) {
            return definition;
        }
    }

    return NULL;
}

void RegisterAIScriptActions(AIACTIONENTRY *actions) {
    i32 i;
    AIACTIONENTRY *a;

    i = 0;
    g_unk010940e4 = actions;
    for (a = actions; a->name != NULL; a++, i++) {
        a->registered = 1;
        a->id = (u16)i;
    }
    i = 0;
    for (a = ai_builtin_actions; a->name != NULL; a++, i++) {
        a->registered = 0;
        a->id = (u16)i;
    }
}

void FUN_00974c60(AICONDITIONENTRY *conditions) {
    ai_script_conditions = conditions;
}

AISTATE *AIStateFind(char *name, AISCRIPT *script) {
    AISTATE *state;

    state = (AISTATE *)NuListGetHead(&script->states);

    if (name != NULL) {
        while (state != NULL) {
            if (NuStrICmp(name, state->name) == 0) {
                return state;
            }

            state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
        }
    }

    return NULL;
}

struct AICREATURE_s;

struct AICHARMODEL_s {
    i16 model_id;
};

AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 check_level_scripts, i32 check_global_scripts) {
    AISCRIPT *script;

    if (name != NULL) {
        if (check_level_scripts && sys != NULL) {
            script = (AISCRIPT *)NuListGetHead(&sys->scripts);

            while (script != NULL) {
                if (NuStrICmp(name, script->name) == 0) {
                    return script;
                }

                script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
            }
        }

        if (check_global_scripts) {
            script = (AISCRIPT *)NuListGetHead(&global_aiscripts);

            while (script != NULL) {
                if (NuStrICmp(name, script->name) == 0) {
                    return script;
                }

                script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
            }
        }
    }

    if (can_use_default) {
        script = (AISCRIPT *)NuListGetHead(&global_aiscripts);

        while (script != NULL) {
            if (NuStrICmp("default", script->name) == 0) {
                return script;
            }

            script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
        }
    }

    return NULL;
}

typedef struct AICONDITION_s {
    NULISTLNK list_node;      // 0x00
    f32 param_value;          // 0x08
    i8 comparison;            // 0x0c
    i8 param_index;           // 0x0d
    u16 flags;                // 0x0e
    char *complex_expression; // 0x10

    union {
        char *arg; // 0x14
        i32 argument;
    };

    i32 initialized_argument;                  // 0x18
    void *definition;                          // 0x1c
    char *next_state_name;                     // 0x20
    struct AISTATE_s *next_state;              // 0x24
    struct AICONDITION_s *parameter_condition; // 0x28
} AICONDITION;

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

static void *AIScriptBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
    void *ret = 0;
    if (buf != 0 && buf_end != 0) {
        if (buf->addr + size < buf_end->addr) {
            ret = (void *)((buf->addr + 15) & ~15);
            buf->addr = ((buf->addr + 15) & ~15) + size;
            memset(ret, 0, size);
        }
    }
    return ret;
}

static char *AIScriptCopyString(char *str, VARIPTR *buf, VARIPTR *buf_end) {
    char *dst = 0;
    if (str != 0) {
        u32 len = NuStrLen(str);
        if (len != 0) {
            dst = (char *)AIScriptBufferAlloc(buf, buf_end, len + 1);
            NuStrCpy(dst, str);
        }
    }
    return dst;
}

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

i32 NuFParGetInt(NUFPAR *parser);

VARIPTR *load_buff = 0;
VARIPTR *load_endbuff = 0;

typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);
f32 NuRDPFVar(char *input, nurdpgetvarfn *get_var_fn);
typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);

char *AIScriptNameFromIx(AISYS_s *sys, i32 index) {
    i32 current = 0;
    AISCRIPT *script;
    if (sys != NULL) {
        script = (AISCRIPT *)NuListGetHead(&sys->scripts);
        while (script != NULL) {
            if (current == index) {
                return script->name;
            }
            ++current;
            script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
        }
    }
    script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
    while (script != NULL) {
        AISCRIPT *local = NULL;
        if (sys != NULL) {
            local = (AISCRIPT *)NuListGetHead(&sys->scripts);
            while (local != NULL) {
                if (NuStrICmp(script->name, local->name) == 0) {
                    break;
                }
                local = (AISCRIPT *)NuListGetNext(&sys->scripts, &local->list_node);
            }
        }
        if (local == NULL) {
            if (current == index) {
                return script->name;
            }
            ++current;
        }
        script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
    }
    return NULL;
}

static i32 AiParseExpressionNameLoopup(char *name, f32 *float_out, i32 *int_out) {
    f32 value;

    g_unk01094108 = 1;
    value = 0.0f;
    g_unk0109410c = 1;
    if (g_unk01096510 != 0) {
        if (((AiGameParamToFloatFn *)g_unk01096510)(NULL, NULL, name, &value) != 0) {
            g_unk0109410c = 0;
        }
    }
    if (float_out != NULL) {
        *float_out = value;
    }
    if (int_out != NULL) {
        *int_out = (i32)value;
    }
    return 0;
}

f32 AiParseExpression(char *expr) {
    f32 result;
    g_unk01094108 = 0;
    g_unk0109410c = 0;
    g_unk01094110 = 0;
    result = NuRDPFVar(expr, AiParseExpressionNameLoopup);
    if (g_unk0109410c != 0) {
        g_unk01094110 = 1;
    }
    return result;
}

struct Unk6a1c90Parser {
    u8 pad0[0x90c];
    i32 f90c;
    char *word_buf;
};

struct Unk6a1c90Cond {
    char pad0[0xe];
    u16 flags;
    char pad10[0x10];
    char *arg;
};

struct Unk6a1c90Script {
    char pad0[8];
    i32 f8;
};

void Unk_006a10a0(...);
void Unk_006a10b0(...);

struct AIParseCondition {
    NULISTLNK list_node;
    f32 value;                    // 0x08
    u8 comparison;                // 0x0c
    i8 param_index;               // 0x0d
    u16 flags;                    // 0x0e
    char *expression;             // 0x10
    char *argument;               // 0x14
    i32 initialized_argument;     // 0x18
    AICONDITIONENTRY *definition; // 0x1c
    u8 pad20[8];
    void *parameter_condition; // 0x28
};

i32 NuFilePakGetItem(void *pak, char *name);
i32 NuFilePakGetItemInfo(void *pak, i32 item, void **addr, i32 *size);
i32 NuMemFileOpen(void *buf, i32 size, i32 mode);
NUFPAR *NuFParOpen(i32 file);
NUFPAR *NuFParCreate(char *filename);

void NuFParPopCom(NUFPAR *parser);

// from saga-pc gameapi/aisysall.cpp; keyword "}" in table 0x0099dcb8
void xEndState(NUFPAR *parser) {
    NuFParPopCom(parser);
}

i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParInterpretWord(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
extern "C" void NuListInsert(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

void xState(NUFPAR *parser);

void xParam(NUFPAR *parser);

void xConst(NUFPAR *parser);

i32 NuFParGetLine(NUFPAR *parser);

static void AIScriptLoadBody(VARIPTR *buff, NUFPAR *parser, VARIPTR *endbuff, AISCRIPT *script) {
    char *cur;
    if (script == NULL) {
        return;
    }
    load_buff = buff;
    load_endbuff = endbuff;
    load_aiscript = script;
    aiscript_const_curr = 0;
    NuFParPushCom(parser, g_unk00ed2628);
    if (NuFParGetLine(parser) != 0) {
        cur = (char *)script + 0x44;
        do {
            NuFParGetWord(parser);
            g_unk010940e8 = (NULISTHDR *)cur;
            NuFParInterpretWord(parser);
        } while (NuFParGetLine(parser) != 0);
    }
    load_buff = NULL;
    load_endbuff = NULL;
    load_aiscript = NULL;
    g_unk010940e8 = NULL;
}

// from saga-pc gameapi/aisysall.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
extern "C" i32 AIActionDiagnosticMode;
struct nufpar_sTcs;
typedef i32 NUFILE;
NUFILE NuMemFileOpen(void *buffer, i32 buffer_size, i32 modeTcs);

typedef struct nufpar_sTcs {
    u8 pad00[0x584];
} NUFPARTcs;

extern "C" NUFPARTcs *NuFParOpenTcs(NUFILE file_handle);
struct nufpar_s *NuFParCreate(char *);
typedef NUFPARTcs *(*NuFParCreate_fn)(char *file_name);
struct nuvec_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

struct nufpar_s *NuFParOpen(int);
typedef void (*NuFParOpen_fn_975410)(...);
extern "C" void AIScriptMissingStateDiagnosticAlternate(...);
extern "C" void AIScriptMissingConditionDiagnostic(...);
#pragma pack(push, 1)
#pragma pack(pop)

char *NuStrIStr(char *text, char *substring);
i32 NuStrCpy(char *dst, const char *src);
i32 NuFilePakGetItem(void *pak, char *nameTcs);
i32 NuFilePakGetItemInfo(void *pak, i32 index, void **dataTcs, i32 *size);
extern i32 ai_onlyusepackfile;
void AIScriptMissingStateDiagnosticAlternate(...);
void AIScriptMissingConditionDiagnostic(...);
extern i32 AIActionDiagnosticMode;

NUFPARTcs *AIScriptOpenParser(void *pak, char *filename, char *path, VARIPTR *buffer, VARIPTR *end) {
    char script_name[64];
    char filepath[128];
    char *extension;
    i32 item;
    i32 size;
    void *dataTcs;
    NUFILE file = 0;
    NUFPARTcs *parser = NULL;
    NuStrCpy(script_name, filename);
    extension = NuStrIStr(script_name, ".scp");
    if (extension != NULL) {
        *extension = '\0';
        sprintf(filepath, "%s\\%s", path, filename);
        if (pak != NULL) {
            item = NuFilePakGetItem(pak, filename);
            if (item != 0) {
                NuFilePakGetItemInfo(pak, item, &dataTcs, &size);
                file = NuMemFileOpen(dataTcs, size, 0);
                if (file == 0) {
                    AIScriptMissingConditionDiagnostic(filename);
                }
            } else if (AIActionDiagnosticMode == 1) {
                AIScriptMissingConditionDiagnostic(filename);
            } else {
                ((NuFParOpen_fn_975410)NuFParOpen)(filename);
            }
            if (file == 0 && ai_onlyusepackfile != 0) {
                if (AIActionDiagnosticMode == 1) {
                    AIScriptMissingStateDiagnosticAlternate(filename);
                } else {
                    ((NuFParOpen_fn_975410)NuFParOpen)(filename);
                }
            }
        }
        if (file != 0) {
            parser = NuFParOpenTcs(file);
        } else {
            parser = ((NuFParCreate_fn)NuFParCreate)(filepath);
        }
    }
    return parser;
}

// from saga-pc gameapi/aisysall.cpp
typedef struct nulistlnk_sTcs_975710 {
    u8 pad00[0x8];
} NULISTLNKTcs_975710;

typedef struct nulisthdr_sTcs_975710 {
    u8 pad00[0x8];
} NULISTHDRTcs_975710;

typedef struct AISCRIPTTcs_975710 AISCRIPTTcs_975710;

typedef struct AISCRIPTPARAM {
    u8 pad00[0x1f7c];
    // size 0x8
    char *name;
} AISCRIPTPARAM;

struct AISCRIPTTcs_975710 {
    // size 0x58
    NULISTLNKTcs_975710 link;
    char *name; // 0x8
    u8 pad0c[0xc];
    AISCRIPTPARAM params[4]; // 0x18
    u8 pad38[0x8];
    NULISTHDRTcs_975710 reference_scripts; // 0x40
    u8 pad48[0x10];
};

struct AISCRIPTTcs_975710;
extern "C" NULISTHDRTcs_975710 *aiscript_load_refs;
extern struct AISCRIPT_s *load_aiscript;
struct nufpar_sTcs_975710;
struct nufpcomjmp_sTcs_975710;

typedef struct nufpar_sTcs_975710 {
    u8 pad00[0x584];
} NUFPARTcs_975710;

typedef struct nufpcomjmp_sTcs_975710 {
    u8 pad00[0x8];
} NUFPCOMJMPTcs_975710;

int NuFParGetLine(struct nufpar_s *);
typedef i32 (*NuFParGetLine_fn_975710)(NUFPARTcs_975710 *parser);
int NuFParGetWord(struct nufpar_s *);
typedef i32 (*NuFParGetWord_fn_975710)(NUFPARTcs_975710 *parser);
int NuFParPushCom(struct nufpar_s *, void *);
typedef i32 (*NuFParPushCom_fn)(NUFPARTcs_975710 *parser, NUFPCOMJMPTcs_975710 *commands);
int NuFParInterpretWord(struct nufpar_s *);
typedef i32 (*NuFParInterpretWord_fn)(NUFPARTcs_975710 *parser);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern VARIPTR *load_buff;
extern VARIPTR *load_endbuff;
extern NULISTHDRTcs_975710 *aiscript_load_refs;
extern i32 AIScriptConstCursor;
extern NUFPCOMJMPTcs_975710 AIScriptCommands[9];

void AIScriptParseCommands(NUFPARTcs_975710 *parser, VARIPTR *buffer, VARIPTR *end, AISCRIPTTcs_975710 *script) {
    if (script == NULL) {
        return;
    }
    load_buff = buffer;
    load_endbuff = end;
    (*(struct AISCRIPTTcs_975710 **)&load_aiscript) = script;
    AIScriptConstCursor = 0;
    ((NuFParPushCom_fn)NuFParPushCom)(parser, AIScriptCommands);
    while (((NuFParGetLine_fn_975710)NuFParGetLine)(parser) != 0) {
        ((NuFParGetWord_fn_975710)NuFParGetWord)(parser);
        aiscript_load_refs = &script->reference_scripts;
        ((NuFParInterpretWord_fn)NuFParInterpretWord)(parser);
    }
    load_buff = NULL;
    load_endbuff = NULL;
    (*(struct AISCRIPTTcs_975710 **)&load_aiscript) = NULL;
    aiscript_load_refs = NULL;
}

// keyword "DERIVEFROMSCRIPT" in table 0x00ed2628
void xDeriveFromScript(NUFPAR *parser) {
    i32 is_done;
    if (load_aiscript == NULL || *(char **)((u8 *)load_aiscript + 0x10) != NULL) {
        return;
    }
    load_aiscript->is_derived_from_level_script = 0;
    is_done = 0;
    while (!is_done && NuFParGetLine(parser) != 0) {
        while (!is_done && NuFParGetWord(parser) != 0) {
            char *cursor;
            if (NuStrICmp(parser->word_buf, "}") != 0) {
                if ((cursor = NuStrIStr(parser->word_buf, "Script")) != NULL) {
                    cursor += 7;
                    *(char **)((u8 *)load_aiscript + 0x10) = AIScriptCopyString(cursor, load_buff, load_endbuff);
                } else if (NuStrIStr(parser->word_buf, "Source") != NULL) {
                    if (NuStrIStr(parser->word_buf, "Global") != NULL) {
                        load_aiscript->is_derived_from_level_script = 0;
                    } else if (NuStrIStr(parser->word_buf, "Level") != NULL) {
                        load_aiscript->is_derived_from_level_script = 1;
                    }
                }
            } else {
                is_done = 1;
            }
        }
    }
    if (*(char **)((u8 *)load_aiscript + 0x10) != NULL) {
        load_aiscript->is_derived = 1;
    }
}

static void AIScriptCopyConditions(NULISTHDR *src, NULISTHDR *dst, VARIPTR *buf, VARIPTR *buf_end);

struct AIScriptBDView {
    NULISTLNK list_node;
    char *name; // 0x08
    u8 pad0c[4];
    char *derived_from; // 0x10
    NULISTHDR states;   // 0x14

    struct {
        char *name;
        f32 default_value;
    } params[4]; // 0x1c

    u8 pad3c[4];
    u32 flags; // 0x40
};

struct AIStateBDView {
    NULISTLNK list_node;
    NULISTHDR conditions; // 0x08
    u8 pad10[8];
    char *name; // 0x18
};

struct AICondBDView {
    NULISTLNK list_node;
    u8 pad8[0x18];
    char *next_state_name; // 0x20
    void *next_state;      // 0x24
};

AISTATE *AIStateFind(char *name, AISCRIPT *script);

struct AIActionCopyView {
    NULISTLNK list_node;
    char **params;    // 0x08
    i32 param_count;  // 0x0c
    void *definition; // 0x10
};

static void FUN_00975a90(NULISTHDR *src, NULISTHDR *dst, VARIPTR *buf, VARIPTR *buf_end) {
    AIActionCopyView *src_action;
    i32 i;

    src_action = (AIActionCopyView *)NuListGetHead(src);
    while (src_action != NULL) {
        AIActionCopyView *dst_action;

        dst_action = (AIActionCopyView *)AIScriptBufferAlloc(buf, buf_end, sizeof(AIActionCopyView));
        if (dst_action != NULL) {
            dst_action->params = (char **)AIScriptBufferAlloc(buf, buf_end, src_action->param_count * sizeof(char *));
            dst_action->param_count = src_action->param_count;

            for (i = 0; i < dst_action->param_count; i++) {
                dst_action->params[i] = AIScriptCopyString(src_action->params[i], buf, buf_end);
            }

            dst_action->definition = src_action->definition;

            NuListAppend(dst, &dst_action->list_node);
        }

        src_action = (AIActionCopyView *)NuListGetNext(src, &src_action->list_node);
    }
}

void FUN_006a10a0(char *a, char *b);
void Unk_006a10b0(...);

i32 AIScriptBuildDerivedScript(AISCRIPT *script_, VARIPTR *buffer, VARIPTR *end_buffer, AISYS_s *sys);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);

struct AIInitCondition;

struct AIInitConditionDef {
    u8 pad0[8];
    void *(*init_fn)(AISYS_s *sys, void *argument, AISCRIPT *script);
};

struct AIInitCondition {
    NULISTLNK list_node;
    u8 pad8[0xc];
    void *argument;                 // 0x14
    void *initialized_argument;     // 0x18
    AIInitConditionDef *definition; // 0x1c
    u8 pad20[8];
    AIInitCondition *parameter_condition; // 0x28
};

static void AIScriptFindRefScripts(AISYS_s *sys, AISCRIPT *script) {
    AIREFSCRIPT *ref;
    AIREFSCRIPT *next;
    AIInitCondition *condition;
    AISTATE *state;

    if (sys == NULL || !script) {
        return;
    }

    for (ref = (AIREFSCRIPT *)NuListGetHead(&script->ref_scripts); ref != NULL; ref = next) {
        next = (AIREFSCRIPT *)NuListGetNext(&script->ref_scripts, &ref->list_node);

        if (!(*((u8 *)sys + 0x1692) & 4) || ref->script == NULL) {
            ref->script = AIScriptFind(sys, ref->name, 1, ref->check_level_scripts, ref->check_global_scripts);
        }

        if (ref->script != NULL && ref->script != script) {
            ref->return_state = (AISTATE *)AIStateFind(ref->return_state_name, (AISCRIPT_s *)script);
            if (ref->return_state == NULL && ref->return_state_name != NULL) {
                if (g_unk00ad4524 == 1) {
                    AIDebugUnk006a10b0(ref->return_state_name, script->name);
                } else {
                    AIDebugUnk006a10a0(ref->return_state_name, script->name);
                }
            }

            condition = (AIInitCondition *)NuListGetHead(&ref->conditions);
            while (condition != NULL) {
                if (condition->definition->init_fn != NULL) {
                    condition->initialized_argument = (*condition->definition->init_fn)(sys, condition->argument, script);
                }
                condition = (AIInitCondition *)NuListGetNext(&ref->conditions, &condition->list_node);
            }
        } else {
            NuListRemove(&script->ref_scripts, &ref->list_node);
        }
    }

    state = (AISTATE *)NuListGetHead(&script->states);
    while (state != NULL) {
        ref = (AIREFSCRIPT *)NuListGetHead(&state->ref_scripts);
        while (ref != NULL) {
            next = (AIREFSCRIPT *)NuListGetNext(&state->ref_scripts, &ref->list_node);

            if (!(*((u8 *)sys + 0x1692) & 4) || ref->script == NULL) {
                ref->script = AIScriptFind(sys, ref->name, 1, ref->check_level_scripts, ref->check_global_scripts);
            }

            if (ref->script == NULL || ref->script == script) {
                NuListRemove(&script->ref_scripts, &ref->list_node);
            }

            ref->return_state = (AISTATE *)AIStateFind(ref->return_state_name, (AISCRIPT_s *)script);
            if (ref->return_state == NULL && ref->return_state_name != NULL) {
                if (g_unk00ad4524 == 1) {
                    AIDebugUnk006a10b0(ref->return_state_name, script->name, state->name);
                } else {
                    AIDebugUnk006a10a0(ref->return_state_name, script->name, state->name);
                }
            }

            condition = (AIInitCondition *)NuListGetHead(&ref->conditions);
            while (condition != NULL) {
                if (condition->definition->init_fn != NULL) {
                    condition->initialized_argument = (*condition->definition->init_fn)(sys, condition->argument, script);
                }
                condition = (AIInitCondition *)NuListGetNext(&ref->conditions, &condition->list_node);
            }

            ref = next;
        }

        state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
    }
}

// from saga-pc gameapi/aisysall.cpp
typedef struct nulistlnk_sTcs {
    u8 pad00[0x8];
} NULISTLNKTcs;

typedef struct nulisthdr_sTcs {
    u8 pad00[0x8];
} NULISTHDRTcs;

typedef void (*NuListAppend_fn_975a90)(NULISTHDRTcs *list, NULISTLNKTcs *node);
typedef NULISTLNKTcs *(*NuListGetHead_fn_975a90)(NULISTHDRTcs *list);
typedef NULISTLNKTcs *(*NuListGetNext_fn_975a90)(NULISTHDRTcs *list, NULISTLNKTcs *node);
struct AIACTIONDEFTcs;
typedef struct AIACTIONTcs AIACTIONTcs;

struct AIACTIONTcs {
    // size 0x14
    NULISTLNKTcs link;
    char **params;                     // 0x8
    i32 param_count;                   // 0xc
    struct AIACTIONDEFTcs *definition; // 0x10
};

typedef struct AIACTIONDEFTcs {
    // size 0xc
    const char *name;
    u8 pad04[0x8];
} AIACTIONDEFTcs;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void AIScriptCopyActions(NULISTHDRTcs *, NULISTHDRTcs *, VARIPTR *, VARIPTR *);
extern "C" void AIScriptMissingStateDiagnostic(...);
#pragma pack(push, 1)
#pragma pack(pop)
typedef i32 (*NuStrLen_fn_975a90)(const char *text);
i32 NuStrCpy(char *dst, const char *src);
void AIScriptMissingStateDiagnostic(...);
static char *AIScriptCopyStringTcs(char *text, VARIPTR *buffer, VARIPTR *end);
static void *AIScriptBufferAllocTcs(VARIPTR *buf, VARIPTR *buf_end, u32 size);

static void *AIScriptBufferAllocTcs(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
    void *ret = NULL;
    u32 address;

    if (buf != NULL && buf_end != NULL) {
        address = buf->addr;
        if (address + size < buf_end->addr) {
            ret = (void *)((address + 15) & ~15u);
            buf->addr = ((address + 15) & ~15u) + size;
            memset(ret, 0, size);
        } else {
            AIScriptMissingStateDiagnostic();
        }
    } else {
        AIScriptMissingStateDiagnostic();
    }
    return ret;
}

static char *AIScriptCopyStringTcs(char *text, VARIPTR *buffer, VARIPTR *end) {
    char *copy = NULL;
    u32 length;
    if (text != NULL) {
        length = ((NuStrLen_fn_975a90)NuStrLen)(text);
        if (length != 0) {
            copy = (char *)AIScriptBufferAllocTcs(buffer, end, length + 1);
            /* Copies even after a failed allocation; the NULL destination hazard is kept. */
            NuStrCpy(copy, text);
        }
    }
    return copy;
}

// from saga-pc gameapi/aisysall.cpp
struct AICONDITIONDEF;

typedef struct nulistlnk_sTcs_975900 {
    u8 pad00[0x8];
} NULISTLNKTcs_975900;

typedef struct nulisthdr_sTcs_975900 {
    u8 pad00[0x8];
} NULISTHDRTcs_975900;

typedef void (*NuListGetNext_fn_975900)(NULISTHDRTcs_975900 *list, NULISTLNKTcs_975900 *node);
typedef NULISTLNKTcs_975900 *(*NuListGetHead_fn_975900)(NULISTHDRTcs_975900 *list);
extern "C" NULISTLNKTcs_975900 *NuLinkedListGetNext(NULISTHDRTcs_975900 *list, NULISTLNKTcs_975900 *node);
typedef struct AICONDITIONTcs_975900 AICONDITIONTcs_975900;

struct AICONDITIONTcs_975900 {
    // size 0x2c
    NULISTLNKTcs_975900 link;
    u8 pad08[0xc];
    char *argument; // 0x14
    u8 pad18[0x4];
    struct AICONDITIONDEF *definition; // 0x1c
    char *next_state_name;             // 0x20
    u8 pad24[0x8];
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void AIScriptCopyConditions(NULISTHDRTcs_975900 *, NULISTHDRTcs_975900 *, VARIPTR *, VARIPTR *);
extern "C" void AIScriptMissingStateDiagnostic(...);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void saga_fn_PCByteCopy(void *destination, const void *source, u32 count);
typedef i32 (*NuStrLen_fn_975900)(const char *text);
i32 NuStrCpy(char *dst, const char *src);
void AIScriptMissingStateDiagnostic(...);
static char *AIScriptCopyStringTcs_975900(char *text, VARIPTR *buffer, VARIPTR *end);
static void *AIScriptBufferAllocTcs_975900(VARIPTR *buf, VARIPTR *buf_end, u32 size);

static void *AIScriptBufferAllocTcs_975900(VARIPTR *buf, VARIPTR *buf_end, u32 size) {
    void *ret = NULL;
    u32 address;

    if (buf != NULL && buf_end != NULL) {
        address = buf->addr;
        if (address + size < buf_end->addr) {
            ret = (void *)((address + 15) & ~15u);
            buf->addr = ((address + 15) & ~15u) + size;
            memset(ret, 0, size);
        } else {
            AIScriptMissingStateDiagnostic();
        }
    } else {
        AIScriptMissingStateDiagnostic();
    }
    return ret;
}

static char *AIScriptCopyStringTcs_975900(char *text, VARIPTR *buffer, VARIPTR *end) {
    char *copy = NULL;
    u32 length;
    if (text != NULL) {
        length = ((NuStrLen_fn_975900)NuStrLen)(text);
        if (length != 0) {
            copy = (char *)AIScriptBufferAllocTcs_975900(buffer, end, length + 1);
            /* Copies even after a failed allocation; the NULL destination hazard is kept. */
            NuStrCpy(copy, text);
        }
    }
    return copy;
}

void AIScriptCopyConditions(NULISTHDRTcs_975900 *src, NULISTHDRTcs_975900 *dst, VARIPTR *buf, VARIPTR *buf_end) {
    AICONDITIONTcs_975900 *src_cond;

    src_cond = (AICONDITIONTcs_975900 *)((NuListGetHead_fn_975900)NuListGetHead)(src);
    while (src_cond != NULL) {
        AICONDITIONTcs_975900 *dst_cond;

        dst_cond = (AICONDITIONTcs_975900 *)AIScriptBufferAllocTcs_975900(buf, buf_end, sizeof(AICONDITIONTcs_975900));
        if (dst_cond != NULL) {
            memset(dst_cond, 0, sizeof(AICONDITIONTcs_975900));
            saga_fn_PCByteCopy(dst_cond, src_cond, sizeof(AICONDITIONTcs_975900));

            memset(&dst_cond->link, 0, sizeof(dst_cond->link));

            dst_cond->argument = AIScriptCopyStringTcs_975900(src_cond->argument, buf, buf_end);
            dst_cond->next_state_name = AIScriptCopyStringTcs_975900(src_cond->next_state_name, buf, buf_end);

            ((NuListGetNext_fn_975900)NuListGetNext)(dst, &dst_cond->link);
        }

        src_cond = (AICONDITIONTcs_975900 *)NuLinkedListGetNext(src, &src_cond->link);
    }
}

void AIScriptCopyActions(NULISTHDRTcs *src, NULISTHDRTcs *dst, VARIPTR *buf, VARIPTR *buf_end) {
    AIACTIONTcs *src_action;

    src_action = (AIACTIONTcs *)((NuListGetHead_fn_975a90)NuListGetHead)(src);
    while (src_action != NULL) {
        AIACTIONTcs *dst_action;
        i32 i;

        dst_action = (AIACTIONTcs *)AIScriptBufferAllocTcs(buf, buf_end, sizeof(AIACTIONTcs));
        if (dst_action != NULL) {
            dst_action->params = (char **)AIScriptBufferAllocTcs(buf, buf_end, src_action->param_count * sizeof(char *));
            dst_action->param_count = src_action->param_count;

            for (i = 0; i < dst_action->param_count; i++) {
                dst_action->params[i] = AIScriptCopyStringTcs(src_action->params[i], buf, buf_end);
            }

            dst_action->definition = src_action->definition;

            ((NuListAppend_fn_975a90)NuListAppend)(dst, &dst_action->link);
        }

        src_action = (AIACTIONTcs *)((NuListGetNext_fn_975a90)NuListGetNext)(src, &src_action->link);
    }
}

void AIScriptInitConditions(AISYS_s *sys) {
    AISCRIPT *script;
    AISTATE *state;
    AIInitCondition *condition;
    AIInitCondition *parameter_condition;

    NuListGetHead(&global_aiscripts);

    if (sys != NULL) {
        script = (AISCRIPT *)NuListGetHead(&sys->scripts);

        while (script != NULL) {
            state = (AISTATE *)NuListGetHead(&script->states);

            while (state != NULL) {
                condition = (AIInitCondition *)NuListGetHead(&state->conditions);

                while (condition != NULL) {
                    if (condition->definition->init_fn != NULL) {
                        condition->initialized_argument = (*condition->definition->init_fn)(sys, condition->argument, script);
                    }

                    parameter_condition = condition->parameter_condition;
                    if (parameter_condition != NULL && parameter_condition->definition != NULL &&
                        parameter_condition->definition->init_fn != NULL) {
                        condition->parameter_condition->initialized_argument =
                            (*parameter_condition->definition->init_fn)(sys, parameter_condition->argument, script);
                    }

                    condition = (AIInitCondition *)NuListGetNext(&state->conditions, &condition->list_node);
                }

                state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
            }

            script->base_state = (AISTATE *)AIStateFind("Base", (AISCRIPT_s *)script);

            AIScriptFindRefScripts(sys, script);

            script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
        }
    }

    script = (AISCRIPT *)NuListGetHead(&global_aiscripts);

    while (script != NULL) {
        state = (AISTATE *)NuListGetHead(&script->states);

        while (state != NULL) {
            condition = (AIInitCondition *)NuListGetHead(&state->conditions);

            while (condition != NULL) {
                if (condition->definition->init_fn != NULL) {
                    if (sys == NULL || !(*((u8 *)sys + 0x171a) & 4) || condition->initialized_argument == NULL) {
                        condition->initialized_argument = (*condition->definition->init_fn)(sys, condition->argument, script);
                    }
                }

                condition = (AIInitCondition *)NuListGetNext(&state->conditions, &condition->list_node);
            }

            state = (AISTATE *)NuListGetNext(&script->states, &state->list_node);
        }

        script->base_state = (AISTATE *)AIStateFind("Base", (AISCRIPT_s *)script);

        AIScriptFindRefScripts(sys, script);

        script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
    }
}

void AIScriptForceParamReEval(AISCRIPTPROCESS *processor) {
    i32 index;
    if (processor != NULL) {
        for (index = 0; index < 2; ++index) {
            processor->param_stack[index].is_first_time_state = 1;
        }
    }
}

void AIScriptRelinkGlobal(AISCRIPT **ref) {
    AISCRIPT *script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
    while (script != NULL) {
        if (NuStrICmp((*ref)->name, script->name) == 0) {
            *ref = script;
            return;
        }
        script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
    }
}

f32 AIParamToFloat(AISCRIPTPROCESS *processor, char *param) {
    char *cursor;
    u32 i;

    if (param != NULL) {
        if (processor != NULL) {
            cursor = NuStrIStr(param, "param");

            if (cursor != NULL) {
                i = NuAToI(cursor);

                if (i <= 3) {
                    return processor->params[i];
                }
            } else if (processor->script != NULL) {
                for (int i = 0; i < 4; i++) {
                    if (processor->script->params[i].name != NULL && NuStrICmp(processor->script->params[i].name, param) == 0) {
                        return processor->params[i];
                    }
                }
            }
        }

        return NuAToF(param);
    }

    return 0.0f;
}

typedef i32 nurdpgetvarfn(char *expr, f32 *float_out, i32 *int_out);

i32 AiEvalExpressionNameLoopup(char *expr, f32 *float_out, i32 *int_out);
f32 NuRDPFVar(char *input, nurdpgetvarfn *get_var_fn);

i32 AiEvalExpressionNameLoopup(char *expr, f32 *float_out, i32 *int_out) {
    f32 value;
    i32 got_value;

    got_value = 0;
    value = 0.0f;
    if (NuStrICmp(expr, "Rand") == 0) {
        got_value = 1;
        value = NuRandFloat();
    } else if (NuStrICmp(expr, "false") == 0) {
        got_value = 1;
        value = 0.0f;
    } else if (NuStrICmp(expr, "true") == 0) {
        got_value = 1;
        value = 1.0f;
    } else if (NuStrICmp(expr, "max") == 0) {
        got_value = 1;
        value = FLT_MAX;
    }
    if (got_value == 0) {
        if (g_unk01096510 != 0) {
            got_value = ((AiGameParamToFloatFn *)g_unk01096510)(AiEvalExpressionPacket, AiEvalExpressionProcessor, expr, &value);
        }
        if (got_value == 0) {
            value = AIParamToFloat(AiEvalExpressionProcessor, expr);
        }
    }
    if (float_out != NULL) {
        *float_out = value;
    }
    if (int_out != NULL) {
        *int_out = (i32)value;
    }
    return 0;
}

f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS *processor, char *param) {
    char *cursor;
    f32 result;
    i32 is_number;

    is_number = 1;
    cursor = param;

    do {
        if (*cursor == '\0') {
            break;
        }

        // The original accepts signed character values from -45 through '9',
        // except '/'; this is its numeric fast path, not a digit-only test.
        if (*cursor < -45 || *cursor > '9' || *cursor == '/') {
            is_number = 0;
            break;
        }

        cursor++;
    } while (true);

    if (is_number) {
        return NuAToF(param);
    }

    AiEvalExpressionProcessor = processor;
    AiEvalExpressionPacket = packet;

    result = NuRDPFVar(param, AiEvalExpressionNameLoopup);

    AiEvalExpressionProcessor = 0;

    return result;
}

struct APICHARSYS_s {
    u8 pad0[8];
    u16 model_id_capacity; // 0x08
};

extern APICHARSYS_s *apicharsys;

struct OverrideAnimPacket_s {
    u8 pad0[0x126];
    i16 animation_override_from; // 0x126
    i16 animation_override_to;   // 0x128
};

struct OverrideAnimOwner_s {
    u8 pad0[0x54];
    void *character_data; // 0x54
};

i16 FindAnimIX(struct CHARACTERDATA *character, char *name);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

static i32 AiAngDiff(i32 a, i32 b) {
    i32 difference = (a - b) & 0xffff;
    if (difference >= 0x8000) {
        difference -= 0x10000;
    }
    return difference;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// Generic AI script conditions (saga aisys.cpp), reached through the
// condition keyword table.

f32 Condition_Timer(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    return process->script_timer;
}

f32 Condition_Random(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    return NuRandFloat();
}

void *Condition_AlwaysTrueInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    f32 value = 1.0f;
    if (arg != NULL && NuStrLen(arg) != 0) {
        value = NuAToF(arg);
    }
    return *(void **)&value;
}

f32 Condition_AlwaysTrue(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    f32 value;
    *(void **)&value = argument;
    return value;
}

f32 Condition_LocatorRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL) {
        u8 *locator = (u8 *)argument;
        if (locator == NULL) {
            locator = (u8 *)process->locator;
        }
        // 0x10: the locator position.
        if (locator != NULL) {
            nuvec_s d;
            return NuVecDist(&packet->terrain_origin, (nuvec_s *)(locator + 0x10), &d);
        }
    }
    return FLT_MAX;
}

f32 Condition_LocatorRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL) {
        u8 *locator = (u8 *)argument;
        if (locator == NULL) {
            locator = (u8 *)process->locator;
        }
        if (locator != NULL) {
            nuvec_s d;
            return NuVecXZDist(&packet->terrain_origin, (nuvec_s *)(locator + 0x10), &d);
        }
    }
    return FLT_MAX;
}

f32 Condition_LocatorRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL) {
        u8 *locator = (u8 *)argument;
        if (locator == NULL) {
            locator = (u8 *)process->locator;
        }
        // 0x14: the locator position's y.
        if (locator != NULL) {
            return packet->owner->position.y - *(f32 *)(locator + 0x14);
        }
    }
    return 0.0f;
}

f32 Condition_GotLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0xa8: the process's current locator.
    if (process->locator != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_GotLocatorSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0xac: the process's current locator set.
    if (process->locator_set != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_PlayerOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_OpponentOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_TimeOffPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_CurrentLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (argument != NULL && process->locator == argument) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_PlayerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL && sys != NULL) {
        // 0x1720: player 1.
        APIOBJECT_s *player = *(APIOBJECT_s **)((u8 *)sys + 0x1720);
        if (player != NULL) {
            nuvec_s d;
            return NuVecDist(&player->position, &packet->owner->position, &d);
        }
    }
    return FLT_MAX;
}

f32 Condition_Player2Range(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL && sys != NULL) {
        // 0x1724: player 2.
        APIOBJECT_s *player = *(APIOBJECT_s **)((u8 *)sys + 0x1724);
        if (player != NULL) {
            nuvec_s d;
            return NuVecDist(&player->position, &packet->owner->position, &d);
        }
    }
    return FLT_MAX;
}

f32 AIUnk_DistToObjPos(Unk6a3880Sys *sys, void *unused, Unk6a3880Obj *obj) {
    f32 best = FLT_MAX;
    nuvec_s diff;
    if (obj != NULL && obj->owner != NULL) {
        if (sys != NULL) {
            if (sys->p1698) {
                best = NuVecDistSqr(&sys->p1698->pos, &obj->owner->pos, &diff);
            }
            if (sys->p169c) {
                f32 d = NuVecDistSqr(&sys->p169c->pos, &obj->owner->pos, &diff);
                if (d < best) {
                    best = d;
                }
            }
            if (best != FLT_MAX) {
                best = NuFsqrt(best);
            }
        }
    }
    return best;
}

f32 AIUnk_DistXZToObjPos(Unk6a3880Sys *sys, void *unused, Unk6a3880Obj *obj) {
    f32 best = FLT_MAX;
    nuvec_s diff;
    if (obj != NULL && obj->owner != NULL && sys != NULL) {
        if (sys->p1698 != NULL) {
            best = NuVecXZDistSqr(&sys->p1698->pos, &obj->owner->pos, &diff);
        }
        if (sys->p169c != NULL) {
            f32 second = NuVecXZDistSqr(&sys->p169c->pos, &obj->owner->pos, &diff);
            best = second < best ? second : best;
        }
        if (best != FLT_MAX) {
            best = NuFsqrt(best);
        }
    }
    return best;
}

f32 AIUnk_IsIndexCurrent(AIUnk6a3a20Sys *sys, void *unused, AIUnk6a3a20Obj *obj, void *unused2, i32 value) {
    if (obj && value && sys) {
        if (obj->index == (value - sys->mid->inner->base) / 92) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 AIUnk_IsIndexCurrentPlayer(AIUnk6a3ad0Sys *sys, void *unused, void *unused1, void *unused2, i32 value) {
    if (sys && sys->player0 && value) {
        if (sys->player0->obj->index == (value - sys->mid->inner->base) / 92) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 AIUnk_IsIndexCurrentEither(AIUnk6a3ad0Sys *sys, void *unused, void *unused1, void *unused2, i32 value) {
    if (sys && value) {
        if (sys->player0) {
            if (sys->player0->obj->index == (value - sys->mid->inner->base) / 92) {
                return 1.0f;
            }
        }
        if (sys->player1) {
            if (sys->player1->obj->index == (value - sys->mid->inner->base) / 92) {
                return 1.0f;
            }
        }
    }
    return 0.0f;
}

f32 Condition_NodeRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL && argument != NULL) {
        nuvec_s d;
        // 0x4: the node's position.
        return NuVecDist((nuvec_s *)((u8 *)argument + 4), &packet->owner->position, &d);
    }
    return FLT_MAX;
}

f32 Condition_GotTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0xa4: the process's current trigger area.
    if (process->unknown_a0 != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_Player1InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_Player2InTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_EitherPlayerInTriggerArea(AiMaskCtx *ctx, AiSlotSrc *src, int a2, int a3, AiSlot *slot);

f32 Condition_BaddyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    u8 *area = (u8 *)argument;
    if (area == NULL) {
        area = (u8 *)process->unknown_a0;
    }
    // 0x2a: area runtime flags.
    if (area != NULL && (area[0x2a] & 4)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_GoodyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    u8 *area = (u8 *)argument;
    if (area == NULL) {
        area = (u8 *)process->unknown_a0;
    }
    if (area != NULL && (area[0x2a] & 2)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OpponentInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_GotOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        return 1.0f;
    }
    return 0.0f;
}

f32 FUN_00976c80(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL && packet->opponent_is_a_threat) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OpponentOnSamePath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_OpponentRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        return *(f32 *)((char *)packet + 0xe8);
    }
    return FLT_MAX;
}

f32 Condition_NearestOpponentRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->nearest_opponent != NULL) {
        return *(f32 *)((char *)packet + 0xd8);
    }
    return FLT_MAX;
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

f32 NuAtan2(f32 y, f32 x);

f32 Condition_YawToOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        nuvec_s difference;
        difference.x = packet->opponent->position.x - packet->owner->position.x;
        difference.z = packet->opponent->position.z - packet->owner->position.z;
        // difference.y is left unwritten before this in-place rotation.
        NuVecRotateY(&difference, &difference, -*(u16 *)((char *)packet->owner + 0x64));
        return (f64)(i32)(NuAtan2(difference.x, difference.z) * 10430.3779296875) * (360.0 / 65536.0);
    }
    return -180.0f;
}

f32 Condition_OpponentBelow(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL && (f64)packet->opponent->position.y < (f64)packet->owner->position.y - (f64)0.1f) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OriginRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_OriginRangeXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_OpponentToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_PlayerToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument);

f32 Condition_OpponentToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        u8 *locator = (u8 *)argument;
        if (locator == NULL) {
            locator = (u8 *)process->locator;
        }
        // 0x10: the locator position.
        if (locator != NULL) {
            nuvec_s d;
            return NuVecDist(&packet->opponent->position, (nuvec_s *)(locator + 0x10), &d);
        }
    }
    return FLT_MAX;
}

f32 Condition_OpponentToLocatorXZ(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        u8 *locator = (u8 *)argument;
        if (locator == NULL) {
            locator = (u8 *)process->locator;
        }
        if (locator != NULL) {
            nuvec_s d;
            return NuVecXZDist(&packet->opponent->position, (nuvec_s *)(locator + 0x10), &d);
        }
    }
    return FLT_MAX;
}

f32 Condition_OpponentToLocatorY(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        u8 *locator = (u8 *)argument;
        if (locator == NULL) {
            locator = (u8 *)process->locator;
        }
        if (locator != NULL) {
            return packet->opponent->position.y - *(f32 *)(locator + 0x14);
        }
    }
    return FLT_MAX;
}

f32 AIUnk_DistToTarget(AIUnk6a4260Sys *sys, AIUnk6a4260Packet *packet, i32 enabled, void *unused, AIUnk6a4260Obj *target) {
    if (enabled && sys && sys->creature) {
        if (target == NULL) {
            target = packet->target;
            if (target == NULL) {
                return FLT_MAX;
            }
        }
        nuvec_s d;
        return NuVecDist(&sys->creature->pos, &target->pos, &d);
    }
    return FLT_MAX;
}

f32 AIUnk_DistToTargets(Unk6a42c0Sys *sys, Unk6a42c0Packet *packet, i32 enabled, void *unused, Unk6a42c0Target *target) {
    f32 best = FLT_MAX;
    nuvec_s diff;
    if (enabled) {
        if (sys) {
            if (target == NULL) {
                target = packet->target;
                if (target == NULL) {
                    goto done;
                }
            }
            if (sys->p1698) {
                best = NuVecDistSqr(&sys->p1698->pos, &target->pos, &diff);
            }
            if (sys->p169c) {
                f32 d = NuVecDistSqr(&sys->p169c->pos, &target->pos, &diff);
                if (d < best) {
                    best = d;
                }
            }
        done:
            if (best != FLT_MAX) {
                best = NuFsqrt(best);
            }
        }
    }
    return best;
}

f32 Condition_PathBlocked(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x204 bit 22: path blocked.
    if (packet != NULL && (*(u32 *)((u8 *)packet + 0x204) & 0x400000)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_InterruptID(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0xb9: interrupt id.
    if (process != NULL) {
        return ((u8 *)process)[0xb9];
    }
    return -1.0f;
}

void *Condition_IAmInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
    return arg != NULL && GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(sys, arg) : NULL;
}

f32 Condition_IAm(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL) {
        if (packet->owner == argument) {
            return 1.0f;
        }
        Unk_GameObject54 *character = packet->owner->character;
        if (character != NULL && NuStrICmp((char *)character, str) == 0) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_StuckTime(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->owner != NULL) {
        return *(f32 *)((u8 *)packet->owner + 0x44);
    }
    return 0.0f;
}

f32 Condition_Param(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    return AIParamToFloatEx(packet, process, str);
}

i32 Action_SetState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

// from saga-pc gameapi/aisysall.c
i32 Action_ResetTimer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                      f32 time) {
    f32 minimum = 0.0f;
    f32 maximum = 0.0f;
    f32 exact = 0.0f;
    f64 first_term;
    f32 random;
    char *value;
    i32 i;
    if (is_first_time == 0) {
        return 1;
    }
    for (i = 0; i < param_count; i++) {
        value = NuStrIStr(params[i], "mintime");
        if (value != NULL) {
            minimum = AIParamToFloatEx(packet, processor, value + 8);
        } else if ((value = NuStrIStr(params[i], "maxtime")) != NULL) {
            maximum = AIParamToFloatEx(packet, processor, value + 8);
        } else if ((value = NuStrIStr(params[i], "time")) != NULL) {
            exact = AIParamToFloatEx(packet, processor, value + 5);
        }
    }
    if (minimum != 0.0f || maximum != 0.0f) {
        first_term = (1.0 - NuRandFloat()) * minimum;
        random = NuRandFloat();
        processor->script_timer = (f32)(random * maximum + first_term);
        return 1;
    }
    processor->script_timer = exact;
    return 1;
}

i32 Action_Idle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                f32 elapsed) {
    f32 minimum;
    f32 maximum;
    i32 frames;
    i32 i;
    char *value;
    maximum = minimum = 0.0f;
    frames = 0;
    if (is_first_time != 0) {
        for (i = 0; i < param_count; i++) {
            value = NuStrIStr(params[i], "mintime");
            if (value != NULL) {
                value += NuStrLen("mintime") + 1;
                minimum = AIParamToFloatEx(packet, processor, value);
            } else if ((value = NuStrIStr(params[i], "maxtime")) != NULL) {
                value += NuStrLen("maxtime") + 1;
                maximum = AIParamToFloatEx(packet, processor, value);
            } else if ((value = NuStrIStr(params[i], "frames")) != NULL) {
                value += NuStrLen("frames") + 1;
                frames = (i32)AIParamToFloatEx(packet, processor, value);
            } else {
                processor->action_timer = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
        if (frames != 0) {
            processor->action_data_1 = (u8)(frames < 0 ? 0 : (frames > 255 ? 255 : frames));
        } else if (processor->action_timer == 0.0f && maximum > minimum) {
            processor->action_timer = NuRandFloat() * (maximum - minimum) + minimum;
        }
    } else if (processor->action_data_1 != 0) {
        processor->action_data_1--;
        if (processor->action_data_1 == 0) {
            return 1;
        }
    } else if (processor->action_timer > 0.0f) {
        processor->action_timer -= elapsed;
        if (processor->action_timer <= 0.0f) {
            processor->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

i32 Action_SetCircleDirection(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                              f32 time);

i32 Action_FacePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed) {
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 index = 0; index < param_count; ++index) {
            char *value = NuStrIStr(params[index], "mintime");
            if (value != NULL) {
                min_time = AIParamToFloatEx(packet, processor, value + 8);
            } else if ((value = NuStrIStr(params[index], "maxtime")) != NULL) {
                max_time = AIParamToFloatEx(packet, processor, value + 8);
            } else {
                processor->action_timer = AIParamToFloatEx(packet, processor, params[index]);
            }
        }
        if (processor->action_timer == 0.0f && max_time > min_time) {
            processor->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
        }
    }
    APIOBJECT_s *player = *(APIOBJECT_s **)((u8 *)sys + 0x1720);
    if (player != NULL) {
        packet->movement_look_target = &player->position;
    }
    if (processor->action_timer > 0.0f) {
        f32 remaining_time = processor->action_timer - elapsed;
        processor->action_timer = remaining_time;
        if (remaining_time <= 0.0f) {
            processor->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

extern "C" void NuVecNorm(nuvec_s *dst, nuvec_s *src);

// from saga-pc gameapi/aisysall.cpp
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
struct nuvec_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
float NuAtan2(float, float);
typedef NUANG (*NuAtan2_fn)(f32 dx, f32 dy);

i32 AIPointWithinFacingAngle(NUVEC *target, NUVEC *origin, i32 facing, i32 degrees) {
    NUVEC direction;
    i32 half_angle = (degrees << 15) / 360;
    i32 difference;
    NuVecSub(&direction, target, origin);
    difference = AiAngDiff(((NuAtan2_fn)NuAtan2)(direction.x, direction.z), facing);
    return abs(difference) < half_angle;
}

i32 Action_FaceOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed) {
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i32 index = 0; index < param_count; ++index) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                continue;
            }
            char *value = NuStrIStr(params[index], "mintime");
            if (value != NULL) {
                min_time = AIParamToFloatEx(packet, processor, value + 8);
            } else if ((value = NuStrIStr(params[index], "maxtime")) != NULL) {
                max_time = AIParamToFloatEx(packet, processor, value + 8);
            } else if ((value = NuStrIStr(params[index], "faceoffset")) != NULL) {
                processor->action_data_4 = AIParamToFloatEx(packet, processor, value + 11);
            } else if (NuStrICmp(params[index], "nearest_opponent") == 0) {
                processor->action_data_1 = 1;
            } else {
                processor->action_timer = AIParamToFloatEx(packet, processor, params[index]);
            }
        }
        if (processor->action_timer == 0.0f && max_time > min_time) {
            processor->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
        }
    }
    APIOBJECT_s *opponent = processor->action_data_1 != 0 ? packet->nearest_opponent : packet->opponent;
    if (opponent != NULL && opponent->ai != NULL) {
        if (processor->action_data_4 == 0.0f) {
            packet->movement_look_target = &opponent->position;
        } else {
            nuvec_s direction;
            direction.x = opponent->position.z - packet->owner->position.z;
            direction.z = packet->owner->position.x - opponent->position.x;
            direction.y = 0.0f;
            NuVecNorm(&direction, &direction);
            processor->action_pos.x = opponent->position.x + direction.x * processor->action_data_4;
            processor->action_pos.y = opponent->position.y;
            processor->action_pos.z = opponent->position.z + direction.z * processor->action_data_4;
            packet->movement_look_target = (nuvec_s *)&processor->action_pos;
        }
    }
    if (processor->action_timer > 0.0f) {
        f32 remaining_time = processor->action_timer - elapsed;
        processor->action_timer = remaining_time;
        if (remaining_time <= 0.0f) {
            processor->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

i32 Action_IgnoreWallSplines(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet + 0x204) |= 0x80;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet + 0x204) &= ~0x80;
        }
    }
    return 1;
}

i32 Action_CheckWallSplines(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet + 0x204) |= 0x100;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet + 0x204) &= ~0x100;
        }
    }
    if (*(u32 *)((u8 *)packet + 0x204) & 0x100) {
        *(u32 *)((u8 *)packet + 0x204) |= 0x80;
    }
    return 1;
}

i32 Action_NoTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x20;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x20;
        }
    }
    return 1;
}

i32 Action_NoLosCheck(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x800;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x800;
        }
    }
    return 1;
}

i32 Action_FlatTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x10;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x10;
        }
    }
    return 1;
}

i32 Action_ShadowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x8;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x8;
        }
    }
    return 1;
}

i32 Action_DontUseShadowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x80;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x80;
        }
    }
    return 1;
}

i32 Action_DontPush(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x2;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x2;
        }
    }
    return 1;
}

i32 Action_CanSeeBehind(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x1000;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x1000;
        }
    }
    return 1;
}

i32 Action_RequiresLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet + 0x204) |= 0x20000;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet + 0x204) &= ~0x20000;
        }
    }
    return 1;
}

i32 Action_SetFullPathSearch(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x4c) &= ~0x100000;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x4c) |= 0x100000;
        }
    }
    return 1;
}

i32 Action_SetViewDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetMinViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetMaxViewHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetHearDistance(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_SetMoveRadius(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    // 0x120: mover height; owner +0x10: collision radius.
    if (packet == NULL || packet->owner == NULL || flags == 0) {
        return 1;
    }
    *(f32 *)((u8 *)packet + 0x120) = *(f32 *)((u8 *)packet->owner + 0x10) * 2.0f;
    if (argc != 0 && NuStrICmp(args[0], "default") != 0) {
        *(f32 *)((u8 *)packet + 0x120) = AIParamToFloatEx(packet, process, args[0]);
    }
    return 1;
}

i32 Action_OverrideAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ResetToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

// 0x4c bit 18 of the packet object.
struct AIObjFlags1fc_s {
    u32 pad : 18;
    u32 ignore_antinodes : 1;
};

// from saga-pc gameapi/aisysall.c
i32 Action_SetIgnoreAntinodes(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    APIOBJECT_s *object = NULL;
    i32 i;
    i32 ignore = 1;
    char *value;

    if (flags != 0) {
        if (packet != NULL && packet->owner != NULL) {
            object = packet->owner;
        }
        for (i = 0; i < argc; i++) {
            value = NuStrIStr(args[i], "character");
            if (value != NULL) {
                if (GetNamedAPIObjectFn != NULL) {
                    object = GetNamedAPIObjectFn(sys, value + 10);
                }
            } else if (NuStrICmp("FALSE", args[0]) == 0) {
                // The original tests the first parameter, even on later iterations.
                ignore = 0;
            }
        }
        if (object != NULL) {
            ((AIObjFlags1fc_s *)((u8 *)object + 0x4c))->ignore_antinodes = ignore;
        }
    }
    return 1;
}

i32 Action_NoShadows(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == NULL || flags == 0 || packet->owner == NULL) {
        return 1;
    }
    *(u32 *)((u8 *)packet->owner + 0x48) |= 0x2000;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "false") == 0) {
            *(u32 *)((u8 *)packet->owner + 0x48) &= ~0x2000;
        }
    }
    return 1;
}

i32 Action_SetParam(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed);

i32 Action_SetReturnToState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ReturnToState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    // 0xc4: the state to return to.
    AISTATE **return_to_state = &process->return_to_state;
    if (process != NULL && *return_to_state != NULL) {
        process->next_state = *return_to_state;
        *return_to_state = NULL;
        return 0;
    }
    return 1;
}

// 0xb5 bits 0-1: if/else state of the process.
struct AIIfState_s {
    u8 state : 2;
};

i32 Action_Else(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    AIIfState_s *if_state = (AIIfState_s *)((u8 *)process + 0xb5);
    if (if_state->state != 0 && if_state->state != 2) {
        if_state->state = 0;
        return 1;
    }
    if_state->state = 2;
    return 1;
}

i32 Action_EndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    ((AIIfState_s *)((u8 *)process + 0xb5))->state = 0;
    return 1;
}

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);

i32 FUN_006a5c40(AISYS_s *sys, char *name);

void FUN_009783b0(void) {
    AISCRIPT *other = (AISCRIPT *)NuListGetHead(&global_aiscripts2);
    while (other != NULL) {
        AISCRIPT *script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
        while (script != NULL) {
            if (NuStrICmp(script->name, other->name) == 0) {
                *(u16 *)((u8 *)other + 0xc) = 0;
                NuListRemove(&global_aiscripts2, &other->list_node);
                NuListAppend(&global_aiscripts, &other->list_node);
                NuListRemove(&global_aiscripts, &script->list_node);
                break;
            }
            script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
        }
        other = (AISCRIPT *)NuListGetHead(&global_aiscripts2);
    }
}

int NuFileOpen(char *path, int mode);
void NuFParClose(NUFPAR *parser);
void NuFileClose(int file);
void Unk_006a10a0(...); // empty; called here with the message buffer

struct Unk006a5e30Sys {
    char pad0[0x1c];
    char *names[1]; // 0x1c, NULL-terminated
};

void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag, void *context, u32 flags);

struct Unk6addf0Obj;

// from lij1 gameapi/ai/aisys/AIBugPit.cpp
struct AISYS_s;
struct Unk_AIPacketObj;
i32 NuStrLen(const char *str);
i32 NuStrCpy(char *dst, const char *src);
int NuStrCmp(const char *a, const char *b);

typedef struct nufpar_sLij1 {
    u8 pad00[0x910];
    char *word_buf; // 0x910
    u8 pad914[0x18];
    int buf_end; // 0x92c
    u8 pad930[0x44];
    int size; // 0x974
    u8 pad978[0xc];
} NUFPARLij1;

typedef Unk_AIPacketObj *AIGETNAMEDAPIOBJECTLij1(AISYS_s *sysLij1, char *name);
int NuFParGetWord(struct nufpar_s *);
typedef i32 (*NuFParGetWord_fn)(NUFPARLij1 *parser);
struct nufpar_s *NuFParOpen(int);
typedef NUFPARLij1 *(*NuFParOpen_fn)(i32 file);
int NuFParGetLine(struct nufpar_s *);
typedef i32 (*NuFParGetLine_fn)(NUFPARLij1 *parser);
int NuFileOpen(char *path, int mode);
extern "C" void NuFParClose(NUFPARLij1 *parser);
void NuFileClose(int file);
void lij1_fn_006785c0(...);

struct Unk0067d340Sys {
    u8 pad00[0x24 - 0x0];
    char *names[1]; // 0x1c
};

i32 FUN_00978450(Unk0067d340Sys *sysLij1, char *dir, char **names, i32 *count) {
    char buffers[128][24];
    char path[0x80];
    i32 total = 0;
    *count = 0;
    for (i32 i = 0; sysLij1->names[i] != NULL; i++) {
        NuStrCpy(buffers[total], sysLij1->names[i]);
        names[total] = buffers[total];
        total++;
    }
    sprintf(path, "%s\\new_scripts.txt", dir);
    i32 file = NuFileOpen(path, 0);
    if (file != 0) {
        *count = total;
        NUFPARLij1 *parser = ((NuFParOpen_fn)NuFParOpen)(file);
        if (parser != NULL) {
            while (((NuFParGetLine_fn)NuFParGetLine)(parser) != 0) {
                ((NuFParGetWord_fn)NuFParGetWord)(parser);
                if ((u32)NuStrLen(parser->word_buf) > 15) {
                    i32 message[0x2a];
                    ((void (*)(i32 *))lij1_fn_006785c0)(message + 4); // past a 16-byte header
                }
                i32 j;
                for (j = 0; j < *count; j++) {
                    if (NuStrCmp(parser->word_buf, buffers[j]) == 0) {
                        goto next_line;
                    }
                }
                NuStrCpy(buffers[total], parser->word_buf);
                names[total] = buffers[total];
                total++;
            next_line:;
            }
            NuFParClose(parser);
        }
        NuFileClose(file);
    }
    return total;
}

struct __declspec(align(16)) BugPitFrPLij1 {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrPLij1 &operator=(const BugPitFrPLij1 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrPLij1 operator*(const BugPitFrPLij1 &a, f32 s) {
    BugPitFrPLij1 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

void Unk_009786b0(i32 value) {
    Unk_99e278 = value;
}

i32 Unk_009786c0(void) {
    return Unk_99e278;
}

void Unk_009786d0(void) {
    g_ad4380 = 0;
    g_ad4394[0] = 0;
    g_ad4394[1] = 0;
    g_ad4394[2] = 0;
    g_ad4394[3] = 0;
    g_ad4394[4] = 0;
    g_ad4394[5] = 0;
    g_ad4394[6] = 0;
    g_ad4394[7] = 0;
}

void Unk_00978700(i32 value) {
    ai_usepackfile = value;
}

void Unk_00978710(i32 value) {
    ai_onlyusepackfile = value;
}

void Unk_00978720(i32 value) {
    g_unk010964c0 = (struct AISCRIPTPROCESS_s *)value;
}

void FUN_00978730(u8 (*v)(char *name)) {
    g_unk010964cc = v;
    SpecialRouteCharacterTypeIDFn = v;
}

void FUN_00978740(void *v) {
    SpecialRouteCharacterTypeIDFn = (u8(*)(char *))v;
}

void FUN_00978750(void *v) {
    g_ad68f4 = v;
    g_ad68f8 = v;
}

static void *g_unk01096538 = 0;

void FUN_009787c0(void *v) {
    g_unk01096538 = v;
}

static void *g_unk010964ec = 0;

void FUN_009787d0(void *v) {
    g_unk010964ec = v;
}

void FUN_009787e0(void *v) {
    g_unk00ad6900 = (i32(*)(char *))v;
}

void FUN_009787f0(void *v) {
    g_unk00ad6904 = (char *(*)(i32))v;
}

void Unk_00978800(i32 value) {
    g_unk00ad6908 = value;
}

void FUN_00978810(void *v) {
    g_ad690c = v;
}

void FUN_00978820(void *v) {
    g_ad6910 = v;
}

void FUN_00978830(void *v) {
    g_ad692c = (f32(*)(APIOBJECT_s *))v;
}

void FUN_00978840(void *v) {
    g_ad6940 = (i32(*)(struct AISYS_s *, nuhspecial_s *))v;
}

struct Unk6af250Ret;

void FUN_00978850(void *v) {
    g_unk01096510 = (i32)v;
}

struct nugscn_s;

void FUN_00978860(void *v) {
    GameAILoadFn = (void (*)(AISYS_s *, i32, nugscn_s *, VARIPTR *, VARIPTR *))v;
}

void Unk_00978870(i32 value) {
    AIActionParseSpeedFn = (i32(*)(char *, u8 *))value;
}

struct AISYS_s;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;

void FUN_00978880(void *v) {
    ScriptProcessFirstTimeActionFn = (void (*)(AISYS_s *, AIPACKET_s *, AISCRIPTPROCESS_s *))v;
}

void FUN_00978890(void *v) {
    g_unk00ad6944 = (Unk6af250Ret * (*)(int)) v;
}

void FUN_009788a0(void *v) {
    AIRespawnOnPathFn = (i32(*)(APIOBJECT_s *))v;
}

struct nuvec_s;

void FUN_009788b0(void *v) {
    AIBigJumpToDestinationFn = (i32(*)(APIOBJECT_s *, nuvec_s *))v;
}

void FUN_009788c0(void *v) {
    GetViewRangeFn = (f32(*)(i32))v;
}

void FUN_009788d0(void *v) {
    GetHearDistanceFn = (f32(*)(i32))v;
}

void FUN_009788e0(void *v) {
    GetMaxViewHeightFn = (f32(*)(i32))v;
}

void FUN_009788f0(void *v) {
    GetMinViewHeightFn = (f32(*)(i32))v;
}

void Unk_00978900(f32 value) {
    default_path_heighttol = value;
}

i32 AIScriptSetInterrupt(AISCRIPTPROCESS *processor, u8 priority, u8 id, char *state_name, f32 time) {
    AISTATE *state;

    if (priority >= processor->interrupt_priority) {
        state = (AISTATE *)AIStateFind(state_name, (AISCRIPT_s *)processor->script);

        if (state != NULL) {
            processor->interrupt_priority = priority;
            processor->interrupt_id = id;
            processor->interrupt_state = state;
            processor->interrupt_timer = time;

            return 1;
        }
    }

    return 0;
}

// LB1 packet: saga-pc's AIPACKET with every AIPATHINFO 4 bytes larger, so the
// fields after 0x158 sit +4 and after 0x1cc +8.
#define AIPACKET_NO_ROUTE 0xff
#define AIPACKET_RIGHT_DIVERSION 0x20
#define AIPACKET_LEFT_DIVERSION 0x40

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, float s);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

struct Unk6a63a0List {
    u8 count;
    char **names;
    char *current;
};

struct Unk6a63a0Obj {
    u8 pad00[0x224 - 0x0];
    Unk6a63a0List *list; // 0x224
};

void AIScriptClearInterrupt(AISCRIPTPROCESS *processor, char *state_name) {
    if (processor->interrupt_state != NULL) {
        if (NuStrCmp(state_name, processor->interrupt_state->name) == 0) {
            processor->interrupt_timer = 0.0f;
            processor->interrupt_priority = 0;
            processor->interrupt_id = 0;
            processor->interrupt_state = NULL;
        }
    }
}

i32 AISysSetLevelPath(AISYS_s *sys, const char *name) {
    Unk6a63a0Obj *obj = (Unk6a63a0Obj *)sys;
    char *found;
    i32 i;
    if (obj != NULL && obj->list != NULL) {
        if (name != NULL) {
            for (i = 0; i < obj->list->count; i++) {
                if (NuStrICmp(obj->list->names[i], name) == 0) {
                    found = obj->list->names[i];
                    goto check;
                }
            }
            return 0;
        }
        found = obj->list->names[0];
    check:
        if (found != NULL && found != obj->list->current) {
            obj->list->current = found;
            return 1;
        }
    }
    return 0;
}

// from saga-pc gameapi/aisysall.c
void AIPathCalcExtents(AIPATH_s *path) {
    NUVEC delta;
    NUVEC corner;
    i32 index;
    path->bounds_min.x = FLT_MAX;
    path->bounds_min.y = FLT_MAX;
    path->bounds_min.z = FLT_MAX;
    path->bounds_max.x = -FLT_MAX;
    path->bounds_max.y = -FLT_MAX;
    path->bounds_max.z = -FLT_MAX;
    for (index = 0; index < path->node_count; ++index) {
        AIPATHNODE_s *node = &path->nodes[index];
        corner.x = node->position.x - node->radius;
        corner.y = node->min_height;
        corner.z = node->position.z - node->radius;
        if (corner.x < path->bounds_min.x) {
            path->bounds_min.x = corner.x;
        }
        if (corner.y < path->bounds_min.y) {
            path->bounds_min.y = corner.y;
        }
        if (corner.z < path->bounds_min.z) {
            path->bounds_min.z = corner.z;
        }
        corner.x = node->radius + node->position.x;
        corner.y = node->max_height;
        corner.z = node->radius + node->position.z;
        if (corner.x > path->bounds_max.x) {
            path->bounds_max.x = corner.x;
        }
        if (corner.y > path->bounds_max.y) {
            path->bounds_max.y = corner.y;
        }
        if (corner.z > path->bounds_max.z) {
            path->bounds_max.z = corner.z;
        }
    }
    NuVecSub(&delta, &path->bounds_max, &path->bounds_min);
    NuVecScale(&delta, &delta, 0.1f);
    NuVecSub(&path->bounds_min, &path->bounds_min, &delta);
    NuVecAdd(&path->bounds_max, &path->bounds_max, &delta);
}

// from saga-pc gameapi/aisysall.c
i32 AIPathCheckExtents(AIPATH_s *path, NUVEC *position) {
    if (position->x < path->bounds_min.x || position->y < path->bounds_min.y || position->z < path->bounds_min.z ||
        position->x > path->bounds_max.x || position->y > path->bounds_max.y || position->z > path->bounds_max.z) {
        return 0;
    }
    return 1;
}

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

struct nugscn_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

struct Slot00978c80 {
    char pad0[8];
    u8 type;
    char pad1[0x50 - 9];
    u32 flags;
    char pad2[0x138 - 0x54];
    f32 a;
    f32 b;
    f32 c;
};

Slot00978c80 *FUN_00978c80(char *obj, i32 type, f32 a, f32 b, f32 c) {
    if (obj != 0 && type != 0) {
        Slot00978c80 *s = (Slot00978c80 *)(obj + 0x2d0);
        for (i32 i = 0; i < 16; i++) {
            if ((s->flags & 1) == 0) {
                *(u32 *)(obj + 0x320 + i * 0x144) |= 1;
                s->flags &= ~8;
                s->a = a;
                s->type = (u8)type;
                s->b = b;
                s->c = c;
                return s;
            }
            s = (Slot00978c80 *)((char *)s + 0x144);
        }
    }
    return 0;
}

void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object) {
    i32 row_count;
    if (group == NULL || object == NULL || group->member_count >= 16) {
        return;
    }
    row_count = (i32)(NuFdiv((f32)(group->member_count + 1), (f32)group->count_across));
    if ((group->member_count + 1) % group->count_across != 0) {
        ++row_count;
    }
    if (row_count > 4) {
        return;
    }
    if (group->member_count == 0) {
        group->leader = object;
        if (group->x_spacing > 0.0f) {
            group->radius = ((f32)group->count_across - 1.0) * group->x_spacing * 0.5;
            group->rotation_speed = (i32)(10430.378350470453f * NuFdiv(group->max_speed, (f32)(group->radius * 60.0)));
        } else {
            group->radius = 0.0f;
            group->rotation_speed = 100;
        }
    }
    group->row_count = (u8)(row_count);
    object->ai->group = group;
    object->ai->group_member_index = group->member_count;
    object->ai->group_row = (i32)(NuFdiv((f32)((i32)(group->member_count)), (f32)((i32)(group->count_across))));
    object->ai->group_column = group->member_count % group->count_across;
    group->members[group->member_count] = object;
    ++group->member_count;
}

void AiClear144(void *p) {
    if (p) {
        memset(p, 0, 0x144);
    }
}

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
f32 NuAtan2(f32 x, f32 y);
extern "C" void NuVecNorm(nuvec_s *out, nuvec_s *v);
i32 NuAngAdd(i32 a, i32 b);

void Unk_00978eb0(i32 value) {
    AiLevelPathName = (char *)value;
}

struct Unk_006a77b0Item {
    u8 pad00[0x24];
    f32 value; // 0x24
};

struct Unk_006a77b0Set {
    u8 pad00[0x12];
    u16 count; // 0x12
    u8 pad14[0x80 - 0x14];
    Unk_006a77b0Item *items; // 0x80
};

struct Unk_006a77e0List {
    u8 count;               // 0x00
    Unk_006a77b0Set **sets; // 0x04
};

struct Unk_006a77e0Obj {
    u8 pad00[0x224 - 0x0];
    Unk_006a77e0List *list; // 0x224
};

void Unk_00978ec0(Unk_006a77b0Set *set) {
    for (i32 i = 0; i < set->count; ++i) {
        set->items[i].value = 0.0f;
    }
}

void Unk_00978ef0(Unk_006a77e0Obj *obj) {
    for (i32 i = 0; i < obj->list->count; ++i) {
        for (i32 k = 0; k < obj->list->sets[i]->count; ++k) {
            obj->list->sets[i]->items[k].value = 0.0f;
        }
    }
}

struct Unk006a7850Obj {
    u8 pad00[0x15c - 0x0];
    Unk_006a77b0Item *cur; // 0x15c
    u8 pad160[0x170 - 0x160];
    Unk_006a77b0Item *last; // 0x170
    u8 pad174[0x2c8 - 0x174];
    i32 weight; // 0x2c8
};

void Unk_00978f60(Unk006a7850Obj *obj) {
    if (obj->last != obj->cur) {
        obj->cur->value += obj->weight;
        if (obj->last) {
            obj->last->value -= obj->weight;
        }
        obj->last = obj->cur;
    }
}

AIANTINODE *AIAntinodeCreate(NUVEC *position, f32 radius) {
    i32 index;
    for (index = 0; index < 64; ++index) {
        AIANTINODE *antinode = &dynamic_antinodes[index];
        if (antinode->enabled == 0) {
            memset(antinode, 0, sizeof(*antinode));
            antinode->enabled = 1;
            antinode->game_flags |= 1;
            antinode->position = *position;
            antinode->radius = radius;
            antinode->min_y = antinode->position.y - default_path_heighttol;
            antinode->max_y = antinode->position.y + default_path_heighttol;
            return antinode;
        }
    }
    return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
AIANTINODE *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius) {
    i32 index;
    for (index = 0; index < 64; ++index) {
        AIANTINODE *antinode = &dynamic_antinodes[index];
        if (antinode->enabled == 0) {
            memset(antinode, 0, sizeof(*antinode));
            antinode->enabled = 1;
            antinode->game_flags |= 5;
            antinode->position = *position;
            antinode->radius = radius;
            antinode->min_y = antinode->position.y - default_path_heighttol;
            antinode->max_y = antinode->position.y + default_path_heighttol;
            return antinode;
        }
    }
    return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
void AIAntinodeDestroy(AIANTINODE *antinode) {
    if ((antinode->game_flags & 1) != 0) {
        memset(antinode, 0, sizeof(*antinode));
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
void AIAntinodeCullSingleFrame(void) {
    i32 index;
    for (index = 0; index < 64; ++index) {
        AIANTINODE *antinode = &dynamic_antinodes[index];
        if (antinode->enabled != 0 && (antinode->game_flags & 4) != 0) {
            memset(antinode, 0, sizeof(*antinode));
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/aisysall.c
void AIAntinodeMove(AIANTINODE *antinode, NUVEC *position, f32 radius, f32 below, f32 above) {
    if (antinode != NULL) {
        antinode->position = *position;
        antinode->radius = radius;
        antinode->min_y = antinode->position.y - below;
        antinode->max_y = antinode->position.y + above;
    }
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngSub(i32 a, i32 b);

// from saga-pc gameapi/aisysall.c
void AISysCheckAntinode_Circle(APIOBJECT_s *object, AIANTINODE *antinode, NUVEC *difference, f32 radius) {
    i32 angle;
    i32 turn;
    f32 turn_fraction;
    i32 max_turn;
    f32 squared_distance;
    squared_distance = difference->x * difference->x + difference->z * difference->z;
    if (squared_distance < radius * radius) {
        object->flags |= 0x40000;
        if ((antinode->game_flags & 8) == 0) {
            difference->x = object->position.x - antinode->position.x;
            difference->z = object->position.z - antinode->position.z;
            angle = NuAtan2D(difference->x, difference->z);
            difference->x = object->ai->movement_destination.x - antinode->position.x;
            difference->z = object->ai->movement_destination.z - antinode->position.z;
            turn = NuAtan2D(difference->x, difference->z);
            turn = NuAngSub(turn, angle);
            if (object->ai->antinode_timer > 0.0f) {
                if (((!object->ai->path_info.on_path && object->ai->path_info.was_on_path) || object->respawn_timer > 1.0f) &&
                    object->ai->antinode_timer < g_unk0099e29c) {
                    object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
                    object->ai->antinode_timer = g_unk0099e29c + Unk_99e2a0;
                }
                if (object->ai->antinode_clockwise) {
                    if (turn < 0) {
                        turn += 0x10000;
                    }
                } else if (turn > 0) {
                    turn -= 0x10000;
                }
            } else {
                if (turn > 0) {
                    object->ai->antinode_clockwise = 1;
                } else {
                    object->ai->antinode_clockwise = 0;
                }
            }
            if ((antinode->game_flags & 2) == 0 && object->ai->antinode_timer < g_unk0099e29c) {
                object->ai->antinode_timer = g_unk0099e29c;
            }
            turn_fraction = ai_moveradius / radius;
            max_turn = (i32)(turn_fraction * (f64)10430.378f);
            if (turn > max_turn) {
                turn = max_turn;
            } else if (turn < -max_turn) {
                turn = -max_turn;
            }
            angle = NuAngAdd(angle, turn);
            difference->x = 0.0f;
            difference->y = 0.0f;
            difference->z = radius;
            NuVecRotateY(difference, difference, angle);
            object->ai->movement_position.x = difference->x + antinode->position.x;
            object->ai->movement_position.y = object->ai->movement_destination.y;
            object->ai->movement_position.z = difference->z + antinode->position.z;
        }
    }
}

extern "C" int __cdecl abs(int n);

static f32 SafeDivide6a7c50(f32 numerator, f32 denominator) {
    if (numerator == 0.0f || denominator == 0.0f) {
        return 0.0f;
    }
    return numerator / denominator;
}

void FUN_00979370(APIOBJECT_s *object, AIANTINODE *antinode, NUVEC *difference, f32 radius) {
    f32 distance_squared;
    f32 aspect;
    NUVEC local_position;
    NUVEC boundary;
    i32 angle;
    NUVEC local_object;
    NUVEC object_boundary;
    NUVEC local_destination;
    i32 object_angle;
    i32 turn;
    NUVEC gradient;
    i32 absolute_turn;
    f32 scale;
    f32 outer_distance;
    distance_squared = (difference->x * difference->x) + (difference->z * difference->z);
    if (distance_squared < radius * radius) {
        aspect = SafeDivide6a7c50(antinode->base_height, antinode->base_radius);
        difference->y = 0.0f;
        NuVecRotateY(&local_position, difference, -antinode->rotation);
        angle = NuAtan2D(aspect * local_position.x, local_position.z);
        boundary.x = NuSinApprox(angle) * antinode->base_radius;
        boundary.y = 0.0f;
        boundary.z = NuCosApprox(angle) * antinode->base_height;
        NuVecNorm(difference, &boundary);
        NuVecScale(difference, difference, object->ai->mover_height);
        NuVecAdd(&boundary, &boundary, difference);
        outer_distance = boundary.x * boundary.x + boundary.z * boundary.z;
        if (distance_squared < outer_distance) {
            object->flags |= 0x40000;
            if ((antinode->game_flags & 8) == 0) {
                difference->x = object->position.x - antinode->position.x;
                difference->y = 0.0f;
                difference->z = object->position.z - antinode->position.z;
                NuVecRotateY(&local_object, difference, -antinode->rotation);
                object_angle = NuAtan2D(aspect * local_object.x, local_object.z);
                object_boundary.x = NuSinApprox(object_angle) * antinode->base_radius;
                object_boundary.y = 0.0f;
                object_boundary.z = NuCosApprox(object_angle) * antinode->base_height;
                NuVecNorm(difference, &object_boundary);
                NuVecScale(difference, difference, object->ai->mover_height);
                NuVecAdd(&object_boundary, &object_boundary, difference);
                difference->x = object->ai->movement_destination.x - antinode->position.x;
                difference->y = 0.0f;
                difference->z = object->ai->movement_destination.z - antinode->position.z;
                NuVecRotateY(&local_destination, difference, -antinode->rotation);
                turn = NuAtan2D(aspect * local_destination.x, local_destination.z);
                turn = NuAngSub(turn, object_angle);
                if (object->ai->antinode_timer > 0.0f) {
                    if (((!object->ai->path_info.on_path && object->ai->path_info.was_on_path) || object->respawn_timer > 1.0f) &&
                        object->ai->antinode_timer < g_unk0099e29c) {
                        object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
                        object->ai->antinode_timer = g_unk0099e29c + Unk_99e2a0;
                    }
                    if (object->ai->antinode_clockwise) {
                        if (turn < 0) {
                            turn += 0x10000;
                        }
                    } else if (turn > 0) {
                        turn -= 0x10000;
                    }
                } else if (turn > 0) {
                    object->ai->antinode_clockwise = 1;
                } else {
                    object->ai->antinode_clockwise = 0;
                }
                if ((antinode->game_flags & 2) == 0 && object->ai->antinode_timer < g_unk0099e29c) {
                    object->ai->antinode_timer = g_unk0099e29c;
                }
                gradient.x = NuCosApprox(object_angle) * antinode->base_radius;
                gradient.z = -NuSinApprox(object_angle) * antinode->base_height;
                if (turn < 0) {
                    gradient.x = -gradient.x;
                    gradient.z = -gradient.z;
                }
                absolute_turn = abs(turn);
                if (absolute_turn < 1820) {
                    scale = absolute_turn / 1820.0;
                    gradient.x *= scale;
                    gradient.z *= scale;
                }
                object->ai->movement_position.x = object_boundary.x + gradient.x;
                object->ai->movement_position.y = 0.0f;
                object->ai->movement_position.z = object_boundary.z + gradient.z;
                NuVecRotateY(&object->ai->movement_position, &object->ai->movement_position, antinode->rotation);
                NuVecAdd(&object->ai->movement_position, &object->ai->movement_position, &antinode->position);
            }
        }
    }
}

void FUN_009797b0(APIOBJECT_s *object, AIANTINODE *antinode, NUVEC *difference, f32 radius) {
    i32 corner_angle;
    NUVEC local_object;
    f32 scale;
    i32 object_angle;
    i32 angle;
    i32 turn;
    i32 turn_offset = 0;
    NUVEC gradient;
    i32 absolute_turn;
    f32 distance_x;
    f32 base_radius;
    difference->x = object->ai->movement_position.x - antinode->position.x;
    if (difference->x > radius || difference->x < -radius) {
        return;
    }
    difference->z = object->ai->movement_position.z - antinode->position.z;
    if (difference->z > radius || difference->z < -radius || object->collision_min.y > antinode->max_y ||
        antinode->min_y > object->collision_max.y) {
        return;
    }
    NuVecRotateY(difference, difference, -antinode->rotation);
    distance_x = NuFabs(difference->x);
    base_radius = antinode->base_radius;
    if (distance_x < base_radius + object->ai->mover_height && NuFabs(difference->z) < antinode->base_height + object->ai->mover_height) {
        NUVEC local_destination;
        f32 antinode_z;
        u8 game_flags;
        object->flags |= 0x40000;
        if ((antinode->game_flags & 8) == 0) {
            difference->x = object->position.x - antinode->position.x;
            difference->y = 0.0f;
            difference->z = object->position.z - antinode->position.z;
            NuVecRotateY(&local_object, difference, -antinode->rotation);
            object_angle = NuAtan2D(local_object.x, local_object.z);
            difference->x = object->ai->movement_destination.x - antinode->position.x;
            difference->y = 0.0f;
            antinode_z = antinode->position.z;
            difference->z = object->ai->movement_destination.z - antinode_z;
            NuVecRotateY(&local_destination, difference, -antinode->rotation);
            turn = NuAtan2D(local_destination.x, local_destination.z);
            turn = NuAngSub(turn, object_angle);
            if (object->ai->antinode_timer > 0.0f) {
                if (((!object->ai->path_info.on_path && object->ai->path_info.was_on_path) || object->respawn_timer > 1.0f) &&
                    object->ai->antinode_timer < g_unk0099e29c) {
                    object->ai->antinode_clockwise = !object->ai->antinode_clockwise;
                    object->ai->antinode_timer = g_unk0099e29c + Unk_99e2a0;
                }
                if (object->ai->antinode_clockwise) {
                    if (turn < 0) {
                        turn_offset = 0x10000;
                    }
                } else if (turn > 0) {
                    turn_offset = -0x10000;
                }
            } else if (turn > 0) {
                object->ai->antinode_clockwise = 1;
            } else {
                object->ai->antinode_clockwise = 0;
            }
            game_flags = antinode->game_flags;
            if ((game_flags & 2) == 0 && object->ai->antinode_timer < g_unk0099e29c) {
                object->ai->antinode_timer = g_unk0099e29c;
            }
            corner_angle = NuAtan2D(antinode->base_radius, antinode->base_height);
            angle = NuAngAdd(object_angle, 0);

            if (angle > 0x8000 - corner_angle) {
                gradient.x = -1.0f;
                gradient.z = 0.0f;
                object->ai->movement_position.x = (object->ai->mover_height + antinode->base_radius) * NuSinApprox(angle);
                object->ai->movement_position.z = -(object->ai->mover_height + antinode->base_height);
            } else if (angle > corner_angle) {
                gradient.x = 0.0f;
                gradient.z = -1.0f;
                object->ai->movement_position.x = object->ai->mover_height + antinode->base_radius;
                object->ai->movement_position.z = NuCosApprox(angle) * (object->ai->mover_height + antinode->base_height);
            } else if (angle > -corner_angle) {
                gradient.x = 1.0f;
                gradient.z = 0.0f;
                object->ai->movement_position.x = (object->ai->mover_height + antinode->base_radius) * NuSinApprox(angle);
                object->ai->movement_position.z = object->ai->mover_height + antinode->base_height;
            } else if (angle > corner_angle - 0x8000) {
                gradient.x = 0.0f;
                gradient.z = 1.0f;
                object->ai->movement_position.x = -(object->ai->mover_height + antinode->base_radius);
                object->ai->movement_position.z = NuCosApprox(angle) * (object->ai->mover_height + antinode->base_height);
            } else {
                gradient.x = -1.0f;
                gradient.z = 0.0f;
                object->ai->movement_position.x = (object->ai->mover_height + antinode->base_radius) * NuSinApprox(angle);
                object->ai->movement_position.z = -(object->ai->mover_height + antinode->base_height);
            }
            if (turn + turn_offset < 0) {
                gradient.x = -gradient.x;
                gradient.z = -gradient.z;
            }
            absolute_turn = abs(turn);
            if (absolute_turn < 1820) {
                scale = absolute_turn / 1820.0;
                gradient.x *= scale;
                gradient.z *= scale;
            }
            object->ai->movement_position.x += gradient.x;
            object->ai->movement_position.y = 0.0f;
            object->ai->movement_position.z += gradient.z;
            NuVecRotateY(&object->ai->movement_position, &object->ai->movement_position, antinode->rotation);
            NuVecAdd(&object->ai->movement_position, &object->ai->movement_position, &antinode->position);
        }
    }
}

struct UnkMtx6a8570 {
    f32 m[16];
};

struct UnkPosRot6a8570 {
    f32 x, y, z;
    char pad[0x38 - 0xc];
    i32 rot;
};

void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NuMtxPreRotateY(numtx_s *m, i32 a);

void Unk_00979c40(void) {
}

void UnkBuildPosRotMtx(UnkPosRot6a8570 *o) {
    UnkMtx6a8570 mtx;
    NuMtxSetTranslation((numtx_s *)&mtx, (nuvec_s *)o);
    NuMtxPreRotateY((numtx_s *)&mtx, o->rot);
}

int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lij1 gameapi/ai/aisys/AIBugPit.cpp
struct AIGROUP;
struct AILOCATOR;
struct AIPATH;
struct AIPATHCNX;
struct AIPATHNODE;
struct BugPitV3;
struct nuvec_s;

struct AIPathInfoW {
    struct AIPATH *path;          // 0x0
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0x5];

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        struct {
            u8 flags; // 0x0e
            u8 pad0f;
        };
    };

    f32 distance; // 0x10
    f32 width;    // 0x14
    u8 pad18[0x4];
};

struct AIPACKET {
    u8 pad00[0x4];
    void *script; // 0x4
    u8 pad08[0xa0];
    AILOCATOR *locator; // 0xa8
    u8 padac[0x24];
    struct APIOBJECT *owner; // 0xd0
    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    NUVEC movement_position;        // 0x114
    f32 mover_height;               // 0x120
    u8 pad124[0x18];
    u8 current_route; // 0x13c
    u8 pad13d[0x7];
    struct AIGROUP *group; // 0x144
    u8 pad148[0x3];
    u8 movement_target_direction; // 0x14b
    NUVEC terrain_origin;         // 0x14c
    AIPathInfoW path_info;        // 0x158
    u8 pad174[0xc];
    AIPATHNODE *goal_path_node; // 0x180
    u8 pad184[0x8];
    AIPATHCNX *movement_target; // 0x18c
    u8 pad190[0xc];
    f32 antinode_timer; // 0x19c
    u8 pad1a0[0x8];
    NUVEC right_diversion; // 0x1a8
    NUVEC left_diversion;  // 0x1b4
    u8 pad1c0[0x4];
    NUVEC fallback_destination;     // 0x1c4
    f32 fallback_stopping_distance; // 0x1d0
    u8 pad1d4[0x8];
    AIPathInfoW fallback_path_info; // 0x1dc
    u8 pad1f8[0x4];

    union {
        u32 flags; // 0x1f0

        struct {
            u32 : 15;
            u32 antinode_clockwise : 1; // 0x8000
        };
    };

    u8 pad200[0x20];
    f32 turn_x;      // 0x220
    f32 turn_z;      // 0x224
    i32 route_count; // 0x228
    u8 pad22c[0x7c];
};

struct APIOBJECT {
    void *owner; // 0x0
    u8 pad04[0x8];
    AIPACKET *ai; // 0xc
    u8 pad10[0x54];
    NUVEC position; // 0x64
    u8 pad70[0x44];
    f32 collision_radius; // 0xb4
    u8 padb8[0xcc];
    f32 collision_min_y; // 0x184
    u8 pad188[0x8];
    f32 collision_max_y; // 0x190
    u8 pad194[0x6c];
    u32 motion_flags; // 0x200

    union {
        u32 flags_low; // 0x1fc

        struct {
            u32 : 7;
            u32 player_controlled : 1; // 0x80
        };
    };

    u8 pad208[0x59];
    u8 object_id; // 0x261
    u8 pad262[0xa];
    struct APIOBJECT *collision_link; // 0x26c
};

struct AISYSV {
    u8 pad00[0x16a0];
};

extern f32 g_unk00ed2c14;
void FUN_00979c80(struct AISYS_s *, int, struct Unk_AIPacketObj **, int *);
typedef void (*FUN_00979c80_fn)(AISYSV *system, i32 object_count, APIOBJECT **objects, i32 *unused);

void FUN_00979ed0(AISYSV *system, i32 object_count, APIOBJECT **objects, i32 *immovable, f32 delta_time) {
    i32 index;
    i32 first_index;
    i32 second_index;
    i32 first_fixed;
    i32 second_fixed;
    APIOBJECT *first;
    APIOBJECT *second;
    NUVEC difference;
    f32 radius;
    f32 distance;
    f32 overlap;

    for (index = 0; index < object_count; ++index) {
        first = objects[index];
        first->ai->antinode_timer -= delta_time;
        if (first->ai->antinode_timer < 0.0f) {
            first->ai->antinode_timer = 0.0f;
        }
    }
    for (first_index = 0; first_index < object_count - 1; ++first_index) {
        first = objects[first_index];
        for (second_index = first_index + 1; second_index < object_count; ++second_index) {
            second = objects[second_index];
            radius = first->ai->mover_height + second->ai->mover_height;
            if (first->collision_link == second || second->collision_link == first) {
                second_fixed = first_fixed = 1;
            } else {
                first_fixed = immovable[first_index];
                second_fixed = immovable[second_index];
            }
            if (first->flags_low & 0x80) {
                first_fixed = 1;
            }
            if (second->flags_low & 0x80) {
                second_fixed = 1;
            }
            if (first_fixed && second_fixed) {
                continue;
            }
            difference.x = first->ai->movement_position.x - second->ai->movement_position.x;
            if (difference.x > radius || difference.x < -radius) {
                continue;
            }
            difference.z = first->ai->movement_position.z - second->ai->movement_position.z;
            if (difference.z > radius || difference.z < -radius) {
                continue;
            }
            if (first->collision_min_y > second->collision_max_y || second->collision_min_y > first->collision_max_y) {
                continue;
            }
            distance = NuFsqrt(difference.x * difference.x + difference.z * difference.z);
            if (!(distance < radius)) {
                continue;
            }
            difference.y = 0.0f;
            overlap = radius - distance;
            if (first_fixed) {
                NuVecScale(&difference, &difference, overlap / distance);
                NuVecSub(&second->ai->movement_position, &second->ai->movement_position, &difference);
            } else if (second_fixed) {
                NuVecScale(&difference, &difference, overlap / distance);
                NuVecAdd(&first->ai->movement_position, &first->ai->movement_position, &difference);
            } else {
                NuVecScale(&difference, &difference, overlap / distance);
                NuVecSub(&second->ai->movement_position, &second->ai->movement_position, &difference);
            }
            if (first->ai->antinode_timer > g_unk00ed2c14 && second->ai->antinode_timer > g_unk00ed2c14) {
                if (first->ai->antinode_timer > second->ai->antinode_timer) {
                    second->ai->antinode_timer = first->ai->antinode_timer;
                    second->ai->antinode_clockwise = first->ai->antinode_clockwise;
                } else {
                    first->ai->antinode_timer = second->ai->antinode_timer;
                    first->ai->antinode_clockwise = second->ai->antinode_clockwise;
                }
            } else if (second->ai->antinode_timer > g_unk00ed2c14) {
                first->ai->antinode_timer = second->ai->antinode_timer;
                first->ai->antinode_clockwise = second->ai->antinode_clockwise;
            } else if (first->ai->antinode_timer > 0.0f) {
                second->ai->antinode_timer = first->ai->antinode_timer;
                second->ai->antinode_clockwise = first->ai->antinode_clockwise;
            }
            if ((first->motion_flags ^ second->motion_flags) & 1) {
                first->ai->flags |= 0x4000;
                second->ai->flags |= 0x4000;
            }
        }
    }
    ((FUN_00979c80_fn)FUN_00979c80)(system, object_count, objects, immovable);
}

struct __declspec(align(16)) BugPitFrPLij1_979ed0 {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrPLij1_979ed0 &operator=(const BugPitFrPLij1_979ed0 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrPLij1_979ed0 operator*(const BugPitFrPLij1_979ed0 &a, f32 s) {
    BugPitFrPLij1_979ed0 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static void AISysResetPathSearchConnectionChecks(AIPATH_s *path) {
    if (path == NULL || path->nodes == NULL || path->node_count == 0) {
        return;
    }
    path->search_checksum++;
    if (path->search_checksum == 0) {
        path->search_checksum = 1;
    }
    path->search_reset_node++;
    if (path->search_reset_node >= path->node_count) {
        path->search_reset_node = 0;
    }
    AIPATHNODE_s *node = &path->nodes[path->search_reset_node];
    for (i32 i = 0; i < node->connection_count; i++) {
        node->connections[i]->last_search_checksum = 0;
    }
}

void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path) {
    i32 route;

    if (packet->path_info.path == path) {
        return;
    }
    memset(&packet->path_info, 0, sizeof(packet->path_info));
    packet->path_info.path = path;
    packet->path_info.path_index = 0xff;
    packet->available_routes = 0;
    packet->inside_path_node = -1;
    packet->current_route = AIPACKET_NO_ROUTE;
    packet->next_route = 0;
    packet->goal_path_node = NULL;
    if (path != NULL) {
        for (route = 0; route < path->route_count; route++) {
            if ((*(u64 *)&path->routes[route].character_mask[0] & *(u64 *)&packet->route_mask_low) != 0) {
                packet->available_routes |= (u16)((u64)1 << route);
            }
        }
    }
}

f32 AIPathNodeDistanceToPathNode(AIPATH_s *path, i32 start_node, i32 destination_node, i32 route_index, u32 excluded_route_mask) {
    AIPATHNODE_s *nodes;
    AIPATHNODE_s *node;
    AIPATHNODE_s *start;
    AIPATHNODE_s *destination;
    AIPATHCNX_s *connection;
    AIPATHCNX_s *previous_connection = NULL;
    AIPATHROUTE_s *route = NULL;
    f32 *cached_distance = NULL;
    f32 distance = 0.0f;
    i32 node_index;

    if (path->route_matrix == NULL) {
        return FLT_MAX;
    }
    if (start_node == destination_node) {
        return distance;
    }
    start = &path->nodes[start_node];
    destination = &path->nodes[destination_node];
    if (excluded_route_mask == 0 && route_index == AIPACKET_NO_ROUTE) {
        if (start->distance_cache_nodes[0] == destination_node) {
            return start->distance_cache[0];
        }
        if (start->distance_cache_nodes[1] == destination_node) {
            return start->distance_cache[1];
        }
        start->distance_cache_nodes[1] = start->distance_cache_nodes[0];
        start->distance_cache[1] = start->distance_cache[0];
        start->distance_cache_nodes[0] = (u8)destination_node;
        cached_distance = &start->distance_cache[0];
        *cached_distance = distance;
    }
    nodes = path->nodes;
    node_index = start - nodes;
    node = start;
    if (route_index != AIPACKET_NO_ROUTE) {
        route = &path->routes[route_index];
        if (((u64)start->route_membership_mask & ((u64)1 << route_index)) == 0) {
            return FLT_MAX;
        }
    }

    while (node != destination) {
        i32 connection_index = 0xff;
        if (route != NULL) {
            if (((u64)destination->route_membership_mask & ((u64)1 << route_index)) != 0) {
                if (route->node_routes[node_index] < route->route_count && route->node_routes[destination_node] < route->route_count) {
                    connection_index = route->route_nodes[route->node_routes[node_index]][route->node_routes[destination_node]];
                } else {
                    Unk_006a10b0(route->name, node_index, destination_node);
                }
            } else {
                f32 nearest = FLT_MAX;
                i32 index;
                for (index = 0; index < route->exit_node_count; ++index) {
                    f32 first = route->exit_nodes[index] == start_node
                                    ? 0.0f
                                    : AIPathNodeDistanceToPathNode(path, start_node, route->exit_nodes[index], route_index, 0);
                    f32 second = route->exit_nodes[index] == destination_node
                                     ? 0.0f
                                     : AIPathNodeDistanceToPathNode(path, route->exit_nodes[index], destination_node, AIPACKET_NO_ROUTE,
                                                                    (u32)((u64)1 << route_index));
                    f32 candidate;
                    if (first != FLT_MAX && second != FLT_MAX) {
                        candidate = second + first;
                    } else {
                        candidate = FLT_MAX;
                    }
                    if (candidate < nearest) {
                        nearest = candidate;
                    }
                }
                if (nearest != FLT_MAX) {
                    distance += nearest;
                    break;
                }
                if (cached_distance != NULL) {
                    *cached_distance = FLT_MAX;
                }
                return FLT_MAX;
            }
        } else {
            connection_index = path->route_matrix[node_index][destination_node];
        }
        if (connection_index == 0xff) {
            if (cached_distance != NULL) {
                *cached_distance = FLT_MAX;
            }
            return FLT_MAX;
        }
        connection = node->connections[connection_index];
        if (connection == NULL) {
            return FLT_MAX;
        }
        if ((connection->route_mask & excluded_route_mask) != 0) {
            if (cached_distance != NULL) {
                *cached_distance = FLT_MAX;
            }
            return FLT_MAX;
        }
        if (previous_connection == connection) {
            break;
        }
        previous_connection = connection;
        // The casts keep the C++ conditional from being a u8 lvalue (C has none).
        node_index = node_index == connection->node_indices[0] ? (i32)connection->node_indices[1] : (i32)connection->node_indices[0];
        distance += connection->distance;
        node = &nodes[node_index];
    }
    if (cached_distance != NULL) {
        *cached_distance = distance;
    }
    return distance;
}

AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

AIPATH_s *AISysFindPath(AISYS_s *sys, char *name) {
    if (sys != NULL && sys->path_sys != NULL) {
        for (i32 i = 0; i < sys->path_sys->path_count; ++i) {
            if (NuStrICmp(sys->path_sys->paths[i]->name, name) == 0) {
                return sys->path_sys->paths[i];
            }
        }
    }
    return NULL;
}

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name) {
    if (path != NULL || (system != NULL && system->path_sys != NULL && system->path_sys->path_count != 0 &&
                         (path = system->path_sys->active_path) != NULL)) {
        for (i32 index = 0; index < path->node_count; ++index) {
            if (path->nodes[index].name != NULL && NuStrICmp(path->nodes[index].name, name) == 0) {
                return &path->nodes[index];
            }
        }
    }
    return NULL;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_aistate_unk(f32 *v, f32 a, i32 i) {
    v[2] = NuFabs(a);
    v[3] = NuFdiv(a, v[4]);
    v[5] = NuFsign(a);
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Copy(v + 4, v);
    NuVec4Set(v, a, a, a, a);
    NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_aistate_unk(f32 *v, f32 a, i32 i) {
    NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_aistate_unk(f32 *v, f32 a, i32 i) {
    v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_4_aistate_unk(f32 *v, f32 a, i32 i) {
    NuVecZeroInline(v + 80);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006a13c0(f32 *v) {
    NuVecAddInline(v, v + 4, v + 8);
    NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006a1450(f32 *v) {
    v[12] = NuVecDotInline(v, v + 4);
    v[13] = NuVecMagSqrInline(v);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006a1420(f32 *v) {
    NuVec4NormInline(v, v + 4);
    NuVecCrossInline(v, v + 4, v + 8);
    NuVecMinInline(v, v + 4, v + 8);
    NuVecMaxInline(v, v + 4, v + 8);
    NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006a1130(f32 *v, i32 i) {
    v[1] = (f32)NuAngSubInline(i, (i32)v[0]);
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuLineLineIntersect(NUVEC *pnt0, NUVEC *v0, NUVEC *pnt1, NUVEC *v1, f32 *s, f32 *t);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);
#define PCPathArcSine(x) ((i16)NuASin(x))

struct AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path, char *from_name, char *to_name, i32 *direction) {
    AIPATHNODE_s *from;
    AIPATHNODE_s *to;
    i32 to_index;
    i32 index;
    if (path == NULL) {
        if (system == NULL || system->path_sys == NULL || system->path_sys->path_count == 0) {
            return NULL;
        }
        path = system->path_sys->active_path;
    }
    if (path != NULL) {
        from = AIPathFindNode(system, path, from_name);
        to = AIPathFindNode(system, path, to_name);
        if (from == NULL || to == NULL || from == to) {
            return NULL;
        }
        to_index = to - path->nodes;
        for (index = 0; index < from->connection_count; ++index) {
            if (from->connections[index]->node_indices[0] == to_index) {
                *direction = 1;
                return (struct AIPATHCNXOBS_s *)from->connections[index];
            }
            if (from->connections[index]->node_indices[1] == to_index) {
                *direction = 0;
                return (struct AIPATHCNXOBS_s *)from->connections[index];
            }
        }
    }
    return NULL;
}

// from saga-pc gameapi/aisysall.c
AIPATHCNX_s *AIPathFindPathCnxFromIX(AISYS_s *system, AIPATH_s *path, u8 from_index, u8 to_index) {
    AIPATHNODE_s *node;
    i32 index;
    if (path == NULL) {
        if (system == NULL || system->path_sys == NULL || system->path_sys->path_count == 0) {
            return NULL;
        }
        path = system->path_sys->active_path;
    }
    if (path != NULL && from_index < path->node_count) {
        node = &path->nodes[from_index];
        if (from_index != to_index) {
            for (index = 0; index < node->connection_count; ++index) {
                if (node->connections[index]->node_indices[0] == to_index || node->connections[index]->node_indices[1] == to_index) {
                    return node->connections[index];
                }
            }
        }
    }
    return NULL;
}

struct AIRoutePathView {
    char pad0[0x14];
    u8 route_count;
};

struct AIRoutePacketView {
    char pad0[0x13a];
    u16 available_routes;
    u8 current_route;
    u8 next_route;
    char pad13e[0x158 - 0x13e];

    struct {
        AIRoutePathView *path;
        AIPATHCNX_s *connection;
    } path_info;
};

struct AINodeAnimView {
    char pad0[0x40];
    f32 tfactor; // 0x40
    char pad44[0xc];
    u8 flags; // 0x50
};

f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

void AIPathNodeBeenMoved(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node) {
    i32 node_index;
    i32 index;
    AIPATHCNX_s *connection;
    AIPATHNODE_s *other;
    NUVEC delta;

    node_index = node - path->nodes;
    node->min_height = node->min_height_offset + node->position.y;
    node->max_height = node->max_height_offset + node->position.y;
    for (index = 0; index < node->connection_count; ++index) {
        connection = node->connections[index];
        if (connection->node_indices[0] == node_index) {
            other = &path->nodes[connection->node_indices[1]];
            connection->horizontal_distance = NuVecXZDist(&other->position, &node->position, &delta);
            connection->rotation = (i16)(i32)(NuAtan2(delta.x, delta.z) * 10430.378f);
        } else {
            other = &path->nodes[connection->node_indices[0]];
            connection->horizontal_distance = NuVecXZDist(&node->position, &other->position, &delta);
            connection->rotation = (i16)(i32)(NuAtan2(delta.x, delta.z) * 10430.378f);
        }
        if (connection->max_horizontal_distance != 0.0f) {
            if (connection->horizontal_distance > node->radius + connection->max_horizontal_distance + other->radius) {
                connection->traversal_flags[0] |= 0x8000000;
                connection->traversal_flags[1] |= 0x8000000;
            } else {
                connection->traversal_flags[0] &= ~0x8000000;
                connection->traversal_flags[1] &= ~0x8000000;
            }
        }
    }
    node->runtime_flags &= ~0x02;
}

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

void AIPathNodeUpdatePos(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node) {
    i32 node_index;
    i32 connection_index;
    AIPATHCNX_s *connection;
    AIPATHNODE_s *other;
    NUVEC previous_position;
    AINodeAnimView *animation;

    if (node->has_special == 0) {
        return;
    }
    node_index = node - path->nodes;
    if ((path->updated_node_bits[node_index / 8] & (1 << (node_index % 8))) != 0) {
        return;
    }
    path->updated_node_bits[node_index / 8] |= 1 << (node_index % 8);

    if ((node->runtime_flags & 0x04) != 0) {
        if (NuSpecialGetVisibilityFn(&node->special_handle) == 0) {
            return;
        }
        node->runtime_flags &= (u8)~0x04;
        for (connection_index = 0; connection_index < node->connection_count; ++connection_index) {
            connection = node->connections[connection_index];
            if (connection->node_indices[0] == node_index) {
                other = &path->nodes[connection->node_indices[1]];
            } else {
                other = &path->nodes[connection->node_indices[0]];
            }
            if ((other->runtime_flags & 0x04) == 0) {
                connection->traversal_flags[0] &= ~0x10000000;
                connection->traversal_flags[1] &= ~0x10000000;
            }
        }
    } else if (NuSpecialGetVisibilityFn(&node->special_handle) == 0) {
        if (g_ad6940 == NULL || g_ad6940((AISYS_s *)context, &node->special_handle) == 0) {
            node->runtime_flags |= 0x04;
            for (connection_index = 0; connection_index < node->connection_count; ++connection_index) {
                connection = node->connections[connection_index];
                connection->traversal_flags[0] |= 0x10000000;
                connection->traversal_flags[1] |= 0x10000000;
            }
            return;
        }
    }

    previous_position = node->position;
    NuVecMtxTransform((nuvec_s *)&node->position, (nuvec_s *)&node->special_position, NuSpecialGetDrawMtx(&node->special_handle));
    AIPathNodeBeenMoved(context, path, node);

    if (node->position.x != previous_position.x || node->position.y != previous_position.y || node->position.z != previous_position.z ||
        ((animation = (AINodeAnimView *)NuSpecialGetInstAnim(&node->special_handle)) != NULL && (animation->flags & 1) != 0 &&
         animation->tfactor != 0.0f)) {
        node->runtime_flags |= 0x02;
    } else {
        node->runtime_flags &= (u8)~0x02;
    }
}

f32 NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *delta);

__declspec(noinline) i32 WithinConnection(void *context, NUVEC *position, AIPATH_s *path, AIPATHCNX_s *connection, i32 reserved_check,
                                          AIPATHCNX_s *previous_connection, i32 route_index, i32 reserved_ground, AIPATHINFO *path_info,
                                          f32 radius, i32 update_once) {
    AIPATHNODE_s *first;
    AIPATHNODE_s *second;
    f32 first_radius;
    f32 second_radius;
    i32 narrow;
    NUVEC delta;
    NUVEC local;
    f32 distance_squared;

    if (update_once != 0) {
        if (connection->last_search_checksum == path->search_checksum) {
            return 0;
        }
        connection->last_search_checksum = path->search_checksum;
    }

    if (route_index != AIPACKET_NO_ROUTE && previous_connection != NULL && (((i64)1 << route_index) & connection->route_mask) == 0) {
        AIPATHNODE_s *shared;

        shared = NULL;
        if (previous_connection->node_indices[0] == connection->node_indices[0]) {
            shared = &path->nodes[previous_connection->node_indices[0]];
        } else if (previous_connection->node_indices[0] == connection->node_indices[1]) {
            shared = &path->nodes[previous_connection->node_indices[0]];
        } else if (previous_connection->node_indices[1] == connection->node_indices[0]) {
            shared = &path->nodes[previous_connection->node_indices[1]];
        } else if (previous_connection->node_indices[1] == connection->node_indices[1]) {
            shared = &path->nodes[previous_connection->node_indices[1]];
        }
        if (shared == NULL || (((i64)1 << route_index) & shared->route_boundary_mask) == 0) {
            return 0;
        }
    }

    first = &path->nodes[connection->node_indices[0]];
    second = &path->nodes[connection->node_indices[1]];
    narrow = 0;
    if (first->radius > radius + AIPathConnectionMargin) {
        first_radius = first->radius - radius;
    } else {
        narrow = 1;
        first_radius = first->radius;
    }
    if (second->radius > radius + AIPathConnectionMargin) {
        second_radius = second->radius - radius;
    } else {
        narrow = 1;
        second_radius = second->radius;
    }

    if (first->has_special != 0 &&
        (path->updated_node_bits[connection->node_indices[0] / 8] & (1 << (connection->node_indices[0] % 8))) == 0) {
        AIPathNodeUpdatePos((AISYS_s *)context, path, first);
    }
    if (second->has_special != 0 &&
        (path->updated_node_bits[connection->node_indices[1] / 8] & (1 << (connection->node_indices[1] % 8))) == 0) {
        AIPathNodeUpdatePos((AISYS_s *)context, path, second);
    }

    delta.x = position->x - first->position.x;
    delta.z = position->z - first->position.z;
    NuVecRotateY(&local, &delta, -connection->rotation);

    if (connection->horizontal_distance < NuFabs(second_radius - first_radius)) {
        if (second_radius > first_radius) {
            first = second;
            first_radius = second_radius;
        }
        if (position->y < first->min_height || position->y > first->max_height) {
            return 0;
        }
        delta.x = position->x - first->position.x;
        delta.z = position->z - first->position.z;
        distance_squared = delta.x * delta.x + delta.z * delta.z;
        if (distance_squared <= first_radius * first_radius) {
            if (path_info != NULL) {
                path_info->narrow_path = narrow;
                path_info->on_path = 1;
                path_info->direction = 0;
                path_info->connection = connection;
                path_info->distance = local.z / connection->horizontal_distance;
                path_info->width = local.x;
            }
            return 1;
        }
        return 0;
    } else {
        i32 intersection_angle;
        NUVEC wall;
        NUVEC offset;

        if (local.x < 0.0f) {
            if (-local.x > first_radius && -local.x > second_radius) {
                return 0;
            }
        } else {
            if (local.x > first_radius && local.x > second_radius) {
                return 0;
            }
        }
        if (local.z < -first_radius) {
            return 0;
        }
        if (local.z > connection->horizontal_distance + second_radius) {
            return 0;
        }

        intersection_angle = PCPathArcSine((second_radius - first_radius) / connection->horizontal_distance);
        wall = local;
        if (wall.x < 0.0f) {
            wall.x = -wall.x;
        }
        NuVecRotateY(&wall, &wall, -intersection_angle);

        if (wall.z < 0.0f) {
            if (position->y < first->min_height || position->y > first->max_height) {
                return 0;
            }
            if (NuVecXZDistSqr(position, &first->position, &offset) <= first_radius * first_radius) {
                if (path_info != NULL) {
                    path_info->narrow_path = narrow;
                    path_info->on_path = 1;
                    path_info->direction = 0;
                    path_info->connection = connection;
                    path_info->distance = local.z / connection->horizontal_distance;
                    path_info->width = local.x;
                }
                return 1;
            }
            return 0;
        } else {
            f32 end_circle = NuCosApprox(intersection_angle) * connection->horizontal_distance;

            if (wall.z > end_circle) {
                if (position->y < second->min_height || position->y > second->max_height) {
                    return 0;
                }
                if (NuVecXZDistSqr(position, &second->position, &offset) <= second_radius * second_radius) {
                    if (path_info != NULL) {
                        path_info->narrow_path = narrow;
                        path_info->on_path = 1;
                        path_info->direction = 0;
                        path_info->connection = connection;
                        path_info->distance = local.z / connection->horizontal_distance;
                        path_info->width = local.x;
                    }
                    return 1;
                }
                return 0;
            } else {
                f32 minimum;
                f32 maximum;

                if (local.z < first_radius) {
                    minimum = first->min_height;
                    maximum = first->max_height;
                    if (local.z > connection->horizontal_distance - second_radius) {
                        if (second->min_height < minimum) {
                            minimum = second->min_height;
                        }
                        if (second->max_height > maximum) {
                            maximum = second->max_height;
                        }
                    }
                } else if (local.z > connection->horizontal_distance - second_radius) {
                    minimum = second->min_height;
                    maximum = second->max_height;
                } else {
                    f32 fraction = (local.z - first_radius) / (connection->horizontal_distance - (first_radius + second_radius));
                    minimum = second->min_height * fraction + first->min_height * (1.0f - fraction);
                    maximum = second->max_height * fraction + first->max_height * (1.0f - fraction);
                }
                if (position->y < minimum || position->y > maximum) {
                    return 0;
                }
                if (!(first_radius > wall.x)) {
                    return 0;
                }
            }
        }
    }

    if (path_info != NULL) {
        path_info->narrow_path = narrow;
        path_info->on_path = 1;
        path_info->direction = 0;
        path_info->connection = connection;
        path_info->distance = local.z / connection->horizontal_distance;
        path_info->width = local.x;
    }
    return 1;
}

void AISysFindRoute(AIRoutePacketView *packet) {
    u8 route_count;
    i32 start_route;
    i32 route;

    if (packet->path_info.path == NULL) {
        return;
    }
    route_count = packet->path_info.path->route_count;

    if (route_count == 0 || packet->path_info.connection == NULL) {
        return;
    }
    if ((u16)(packet->path_info.connection->route_mask & packet->available_routes) == 0) {
        return;
    }

    start_route = packet->next_route;
    if (start_route < 0 || start_route >= route_count) {
        start_route = 0;
    }
    route = start_route;
    do {
        if ((((u64)1 << route) & (u16)(packet->path_info.connection->route_mask & packet->available_routes)) != 0) {
            packet->current_route = (u8)route;
            packet->next_route = (u8)(route + 1);
            return;
        }
        ++route;
        if (route >= route_count) {
            route = 0;
        }
    } while (route != start_route);
}

void AISysCharacterSetPathCnx(AIPACKET_s *packet, NUVEC *position, AIPATHCNX_s *connection, i32 direction) {
    AIPACKET_s *path_packet = packet;
    AIPATH_s *path;
    u32 connection_flags;

    if (connection == NULL || path_packet->owner == NULL) {
        path_packet->path_info.connection = connection;
        path_packet->current_route = AIPACKET_NO_ROUTE;
        path_packet->next_route = 0;
        return;
    }

    if (path_packet->path_info.connection == connection && path_packet->path_info.direction == direction &&
        (!path_packet->path_info.on_path || path_packet->path_info.route_checked)) {
        return;
    }

    connection_flags = connection->traversal_flags[direction];
    if (connection_flags != 0) {
        if ((connection_flags & 0x98000000) != 0) {
            AISysFindRoute((AIRoutePacketView *)packet);
            return;
        }
        if ((path_packet->capabilities & connection_flags) == 0) {
            return;
        }
    }

    if (path_packet->path_info.connection != connection || path_packet->path_info.direction != direction) {
        AIPATHNODE_s *node;
        NUVEC delta;
        NUVEC rotated;

        path_packet->path_info.direction = (u8)direction;
        path_packet->path_info.connection = connection;
        path_packet->path_update_flag = 0;
        path = path_packet->path_info.path;
        node = &path->nodes[connection->node_indices[0]];
        delta.x = position->x - node->position.x;
        delta.z = position->z - node->position.z;
        NuVecRotateY(&rotated, &delta, -connection->rotation);
        path_packet->path_info.distance = rotated.z / connection->horizontal_distance;
        path_packet->path_info.width = rotated.x;
        path_packet->path_info.route_checked = 0;
    }

    if (path_packet->path_info.on_path && !path_packet->path_info.route_checked) {
        if (path_packet->current_route != AIPACKET_NO_ROUTE) {
            if ((path_packet->path_info.connection->route_mask & ((u64)1 << path_packet->current_route)) == 0) {
                path_packet->current_route = AIPACKET_NO_ROUTE;
            }
        }
        if (path_packet->current_route == AIPACKET_NO_ROUTE) {
            AISysFindRoute((AIRoutePacketView *)packet);
        }
        path_packet->path_info.route_checked = 1;
    }
}

f32 AIPathNodeDistanceToPathNode(AIPATH_s *path, i32 start_node, i32 destination_node, i32 route_index, u32 excluded_route_mask);

i32 WithinConnection(void *context, NUVEC *position, AIPATH_s *path, AIPATHCNX_s *connection, i32 reserved_check,
                     AIPATHCNX_s *previous_connection, i32 route_index, i32 reserved_ground, AIPATHINFO *path_info, f32 radius,
                     i32 update_once);

f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point, NUVEC *closest);

void AISysGetPathPosEx(AISYS_s *system, NUVEC *position, AIPATHINFO *info, AIPATH_s *path, i32 checks, i32 search_all_paths,
                       f32 *nearest_distance_squared) {
    AIPATHCNX_s *current;
    AIPATHNODE_s *node;
    i32 index;
    i32 remaining;
    info->flags_word &= 0xfffe;
    if (system == NULL || system->path_sys == NULL || system->path_sys->path_count == 0) {
        return;
    }
    if (search_all_paths != 0) {
        if (info->path == NULL) {
            info->path = (AIPATH_s *)system->path_sys->paths[0];
            info->connection = NULL;
            info->next_check = 0;
        }
        path = info->path;
    } else {
        if (path == NULL) {
            path = (AIPATH_s *)system->path_sys->active_path;
        }
        if (info->path != path) {
            info->path = path;
            info->connection = NULL;
            info->next_check = 0;
        }
    }
    AISysResetPathSearchConnectionChecks(info->path);
    current = info->connection;
    if (current != NULL) {
        if (WithinConnection(system, position, path, current, 1, NULL, AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
            return;
        }
        node = &info->path->nodes[current->node_indices[info->direction]];
        for (index = 0; index < node->connection_count; ++index) {
            AIPATHCNX_s *candidate = node->connections[index];
            if (candidate != current &&
                WithinConnection(system, position, path, candidate, 1, NULL, AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
                return;
            }
        }
        node = &info->path->nodes[current->node_indices[info->direction == 0]];
        for (index = 0; index < node->connection_count; ++index) {
            AIPATHCNX_s *candidate = node->connections[index];
            if (candidate != current &&
                WithinConnection(system, position, path, candidate, 1, NULL, AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
                return;
            }
        }
    }
    if (search_all_paths == 0) {
        remaining = checks;
        if (remaining > info->path->node_count) {
            remaining = info->path->node_count;
        }
        while (remaining != 0) {
            node = &info->path->nodes[info->next_check];
            for (index = 0; index < node->connection_count; ++index) {
                AIPATHCNX_s *candidate = node->connections[index];
                if (candidate != NULL &&
                    WithinConnection(system, position, path, candidate, 1, NULL, AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
                    return;
                }
            }
            info->next_check = (info->next_check + 1) % info->path->node_count;
            --remaining;
        }
    } else {
        AIPATH_s *saved_path = info->path;
        AIPATHCNX_s *saved_connection = info->connection;
        i32 saved_direction = info->direction;
        u8 start_path;
        u16 start_node;
        i32 inside_extents;
        if (info->path_index == -1 || info->path_index == 0xff) {
            info->path_index = saved_path->index;
        }
        if (info->path_index >= system->path_sys->path_count) {
            info->path_index = 0;
        }
        info->path = (AIPATH_s *)system->path_sys->paths[info->path_index];
        if (info->next_check >= info->path->node_count) {
            info->next_check = 0;
        }
        AISysResetPathSearchConnectionChecks(info->path);
        start_path = info->path_index;
        start_node = info->next_check;
        inside_extents = 0;
        remaining = checks;
        while (remaining != 0) {
            if (inside_extents == 0) {
                inside_extents = AIPathCheckExtents(info->path, position);
            }
            if (inside_extents != 0) {
                node = &info->path->nodes[info->next_check];
                for (index = 0; index < node->connection_count; ++index) {
                    AIPATHCNX_s *candidate = node->connections[index];
                    if (WithinConnection(system, position, info->path, candidate, 1, NULL, AIPACKET_NO_ROUTE, 0xff, info, 0.0f, 1)) {
                        return;
                    }
                    if (nearest_distance_squared != NULL) {
                        AIPATHCNX_s *connection = node->connections[index];
                        f32 distance = NuLineSegToPointDistSqrEx(&info->path->nodes[connection->node_indices[0]].position,
                                                                 &info->path->nodes[connection->node_indices[1]].position, position, NULL);
                        if (distance < *nearest_distance_squared) {
                            *nearest_distance_squared = distance;
                            saved_path = info->path;
                            saved_connection = candidate;
                        }
                    }
                }
            }
            ++info->next_check;
            if (info->next_check >= info->path->node_count || inside_extents == 0) {
                info->next_check = 0;
                ++info->path_index;
                if (info->path_index >= system->path_sys->path_count) {
                    info->path_index = 0;
                }
                info->path = (AIPATH_s *)system->path_sys->paths[info->path_index];
                info->connection = NULL;
                AISysResetPathSearchConnectionChecks(info->path);
                inside_extents = 0;
            }
            --remaining;
            if (info->path_index == start_path && info->next_check == start_node) {
                break;
            }
        }
        info->path = saved_path;
        info->connection = saved_connection;
        info->direction = saved_direction;
        if (info->next_check >= info->path->node_count) {
            info->next_check = info->path->node_count - 1;
        }
    }
}

static AIPATHCNX_s *GetNextConnection(const AIPACKET_s *packet, i32 *direction) {
    i32 node_index;
    AIPATHNODE_s *node;
    u32 destination;
    AIPATHCNX_s *connection = NULL;
    i32 connection_index;
    u8 route_index;
    AIPATHROUTE_s *route;
    i32 next_node = 0;
    f32 nearest;
    i32 index;
    f32 first;
    f32 second;
    f32 distance;

    if (packet->goal_path_node == NULL) {
        return NULL;
    }
    if (packet->path_info.connection == NULL) {
        return NULL;
    }
    node_index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
    node = &packet->path_info.path->nodes[node_index];
    destination = packet->goal_path_node - packet->path_info.path->nodes;
    if (destination > 0xff) {
        return NULL;
    }
    connection_index = packet->path_info.path->route_matrix[node_index][destination];
    if (connection_index < node->connection_count) {
        connection = node->connections[connection_index];
        *direction = connection->node_indices[0] != node_index;
    }
    route_index = packet->current_route;
    if (route_index != AIPACKET_NO_ROUTE) {
        if ((((u64)1 << route_index) & node->route_membership_mask) == 0) {
            return NULL;
        }
        if ((((u64)1 << route_index) & node->route_boundary_mask) == 0 ||
            (connection != NULL && (((u64)1 << route_index) & connection->route_mask) != 0)) {
            route = &packet->path_info.path->routes[packet->current_route];
            connection = NULL;
            if ((((u64)1 << packet->current_route) & packet->path_info.path->nodes[destination].route_membership_mask) != 0) {
                connection_index = route->route_nodes[route->node_routes[node_index]][route->node_routes[destination]];
            } else {
                nearest = FLT_MAX;
                for (index = 0; index < route->exit_node_count; ++index) {
                    first = AIPathNodeDistanceToPathNode(packet->path_info.path, node_index, route->exit_nodes[index],
                                                         packet->current_route, 0);
                    second = AIPathNodeDistanceToPathNode(packet->path_info.path, route->exit_nodes[index], destination, AIPACKET_NO_ROUTE,
                                                          (u32)((u64)(1) << packet->current_route));
                    if (first != FLT_MAX && second != FLT_MAX) {
                        distance = first + second;
                    } else {
                        distance = FLT_MAX;
                    }
                    if (distance < nearest) {
                        nearest = distance;
                        next_node = route->exit_nodes[index];
                    }
                }
                if (nearest != FLT_MAX) {
                    connection_index = route->route_nodes[route->node_routes[node_index]][route->node_routes[next_node]];
                } else {
                    return NULL;
                }
            }
            if (connection_index < node->connection_count) {
                connection = node->connections[connection_index];
                *direction = connection->node_indices[0] != node_index;
            }
        }
    }
    return connection;
}

static u32 CalculateRightIntersection(APIOBJECT_s *object, AIPATHCNX_s *first_connection, AIPATHCNX_s *second_connection, i32 first_angle,
                                      i32 second_angle, AIPATHNODE_s *before, AIPATHNODE_s *shared, AIPATHNODE_s *after, NUVEC *result) {
    f32 before_radius;
    f32 shared_radius;
    f32 after_radius;
    NUVEC first_start;
    NUVEC first_end;
    i32 angle;
    NUVEC second_start;
    NUVEC second_end;
    NUVEC first_origin;
    NUVEC first_direction;
    NUVEC second_origin;
    NUVEC second_direction;
    f32 first_parameter;
    f32 second_parameter;

    before_radius = before->radius - (object->collision_radius + AIPathConnectionMargin);
    if (before_radius < 0.0f) {
        before_radius = 0.0f;
    }
    shared_radius = shared->radius - (object->collision_radius + AIPathConnectionMargin);
    if (shared_radius < 0.0f) {
        shared_radius = 0.0f;
    }
    after_radius = after->radius - (object->collision_radius + AIPathConnectionMargin);
    if (after_radius < 0.0f) {
        after_radius = 0.0f;
    }
    first_start.x = before_radius;
    first_start.y = 0.0f;
    first_start.z = 0.0f;
    first_end.x = before_radius;
    first_end.y = 0.0f;
    first_end.z = first_connection->horizontal_distance;
    angle = PCPathArcSine((shared_radius - before_radius) / first_connection->horizontal_distance);
    angle = NuAngAdd(first_angle, angle);
    NuVecRotateY(&first_start, &first_start, angle);
    NuVecRotateY(&first_end, &first_end, angle);
    NuVecAdd(&first_start, &first_start, &before->position);
    NuVecAdd(&first_end, &first_end, &before->position);

    second_start.x = -after_radius;
    second_start.y = 0.0f;
    second_start.z = 0.0f;
    second_end.x = -after_radius;
    second_end.y = 0.0f;
    second_end.z = second_connection->horizontal_distance;
    angle = PCPathArcSine((shared_radius - after_radius) / second_connection->horizontal_distance);
    angle = NuAngSub(second_angle, angle);
    NuVecRotateY(&second_start, &second_start, angle);
    NuVecRotateY(&second_end, &second_end, angle);
    NuVecAdd(&second_start, &second_start, &after->position);
    NuVecAdd(&second_end, &second_end, &after->position);

    first_origin = first_start;

    NuVecSub(&first_direction, &first_end, &first_origin);
    second_origin = second_start;

    NuVecSub(&second_direction, &second_end, &second_origin);

    if (NuLineLineIntersect(&first_origin, &first_direction, &second_origin, &second_direction, &first_parameter, &second_parameter) != 0 &&
        first_parameter >= 0.0f && second_parameter >= 0.0f && first_parameter <= 1.0f && second_parameter <= 1.0f) {
        first_origin.y = shared->position.y * first_parameter + before->position.y * (1.0f - first_parameter);
        NuVecScale(&first_direction, &first_direction, first_parameter);
        NuVecAdd(result, &first_origin, &first_direction);
        return 1;
    }
    return 0;
}

u32 CalculateIntersection(void *system, AIPACKET_s *packet, APIOBJECT_s *object, AIPATHCNX_s *current_connection,
                          AIPATHCNX_s *target_connection) {
    AIPATH_s *path;
    AIPATHNODE_s *before;
    AIPATHNODE_s *shared;
    AIPATHNODE_s *after;
    i32 first_angle;
    i32 second_angle;
    u32 right;
    u32 left;

    if (current_connection == packet->intersection_connection && target_connection == packet->intersection_target_connection) {
        return ((packet->flags & AIPACKET_RIGHT_DIVERSION) != 0) | ((packet->flags & AIPACKET_LEFT_DIVERSION) != 0);
    }
    packet->flags &= ~(AIPACKET_RIGHT_DIVERSION | AIPACKET_LEFT_DIVERSION);
    packet->intersection_connection = current_connection;
    packet->intersection_target_connection = target_connection;

    path = packet->path_info.path;

    if (current_connection->node_indices[0] == target_connection->node_indices[0]) {
        before = &path->nodes[current_connection->node_indices[1]];
        shared = &path->nodes[current_connection->node_indices[0]];
        after = &path->nodes[target_connection->node_indices[1]];
        first_angle = NuAngAdd(current_connection->rotation, 0x8000);
        second_angle = NuAngAdd(target_connection->rotation, 0x8000);
    } else if (current_connection->node_indices[0] == target_connection->node_indices[1]) {
        before = &path->nodes[current_connection->node_indices[1]];
        shared = &path->nodes[current_connection->node_indices[0]];
        after = &path->nodes[target_connection->node_indices[0]];
        first_angle = NuAngAdd(current_connection->rotation, 0x8000);
        second_angle = target_connection->rotation;
    } else if (current_connection->node_indices[1] == target_connection->node_indices[0]) {
        before = &path->nodes[current_connection->node_indices[0]];
        shared = &path->nodes[current_connection->node_indices[1]];
        after = &path->nodes[target_connection->node_indices[1]];
        first_angle = current_connection->rotation;
        second_angle = NuAngAdd(target_connection->rotation, 0x8000);
    } else if (current_connection->node_indices[1] == target_connection->node_indices[1]) {
        before = &path->nodes[current_connection->node_indices[0]];
        shared = &path->nodes[current_connection->node_indices[1]];
        after = &path->nodes[target_connection->node_indices[0]];
        first_angle = current_connection->rotation;
        second_angle = target_connection->rotation;
    } else {
        return 0;
    }
    if (WithinConnection(system, &after->position, path, current_connection, 1, current_connection, packet->current_route,
                         object->object_id, NULL, 0.0f, 1) != 0) {
        return 0;
    }
    right = CalculateRightIntersection(object, current_connection, target_connection, first_angle, second_angle, before, shared, after,
                                       &packet->right_diversion);
    packet->flags = (packet->flags & ~AIPACKET_RIGHT_DIVERSION) | ((right & 1) << 5);
    left = CalculateRightIntersection(object, target_connection, current_connection, second_angle, first_angle, after, shared, before,
                                      &packet->left_diversion);
    packet->flags = (packet->flags & ~AIPACKET_LEFT_DIVERSION) | ((left & 1) << 6);
    return ((packet->flags & AIPACKET_RIGHT_DIVERSION) != 0) | ((packet->flags & AIPACKET_LEFT_DIVERSION) != 0);
}

f32 FUN_00691540(NUVEC *start, NUVEC *end, NUVEC *point);
u32 NuRandInt(void);

static void AisysallVecZero(NUVEC *v) {
    v->z = v->y = v->x = 0.0f;
}

i32 RowMoveWander(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader) {
    i32 i;
    NUVEC offset;
    NUVEC rotated;
    NUVEC centre;
    i32 node_index;
    i32 first;
    u8 route;
    i32 direction;
    i32 current_angle;
    i32 next_angle;
    f32 distance;
    i32 angle;
    i32 difference;
    i32 step;
    AIPATHNODE_s *node;
    AIPATHCNX_s *next;
    AIPATHNODE_s *other;
    AIPATHNODE_s *nodes;
    APIOBJECT_s *object;
    AIPATH_s *path;
    if (row->path_info.connection == NULL) {
        return 0;
    }
    node_index = row->path_info.connection->node_indices[row->path_info.direction == 0];
    node = &row->path_info.path->nodes[node_index];
    if (row->next_connection == NULL) {
        if (previous != NULL) {
            if (row->path_info.connection == previous->path_info.connection) {
                row->next_connection = previous->next_connection;
            } else {
                row->next_connection = previous->path_info.connection;
            }
        } else {
            first = NuRandInt() % node->connection_count;
            for (i = 0; i < node->connection_count; ++i) {
                row->next_connection = node->connections[(first + i) % node->connection_count];
                next = row->next_connection;
                if (next != row->path_info.connection) {
                    route = leader->ai->current_route;
                    if (route == AIPACKET_NO_ROUTE || (((u64)1 << route) & next->route_mask) != 0 ||
                        (((u64)1 << route) & node->route_boundary_mask) != 0) {
                        direction = next->node_indices[0] != node_index;
                        other = &row->path_info.path->nodes[next->node_indices[direction == 0]];
                        if (other->radius > group->radius && next->traversal_flags[direction] == 0) {
                            break;
                        }
                    }
                }
                row->next_connection = NULL;
            }
            if (row->next_connection == NULL) {
                row->next_connection = row->path_info.connection;
            }
        }
        next = row->next_connection;
        if (next != NULL) {
            direction = next->node_indices[0] != node_index;
        }
        if (next != NULL && next->traversal_flags[direction] == 0) {
            if (row->path_info.direction != 0) {
                current_angle = NuAngAdd(0x8000, row->path_info.connection->rotation);
            } else {
                current_angle = row->path_info.connection->rotation;
            }
            if (row->path_info.connection->node_indices[row->path_info.direction == 0] == row->next_connection->node_indices[0]) {
                row->next_direction = 0;
                next_angle = row->next_connection->rotation;
            } else {
                row->next_direction = 1;
                next_angle = NuAngAdd(0x8000, row->next_connection->rotation);
            }
            if (NuAngSub(next_angle, current_angle) < 0) {
                row->is_clockwise = 1;
            } else {
                row->is_clockwise = 0;
            }
        }
        if (row->next_connection == NULL) {
            return 0;
        }
    }
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.x = row->is_clockwise ? -group->radius : group->radius;
    NuVecRotateY(&rotated, &offset, row->rotation);
    NuVecAdd(&centre, &rotated, &row->position);
    if (!row->is_turning) {
        if (row->path_info.connection == row->next_connection) {
            path = row->path_info.path;
            node = &path->nodes[row->path_info.connection->node_indices[row->path_info.direction == 0]];
            distance = NuVecXZDistSqr(&row->position, &node->position, &rotated);
            if (distance < node->radius_squared) {
                for (i = 0; i < group->row_count; ++i) {
                    group->rows[i].next_connection = NULL;
                    group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
                    group->rows[i].path_info.direction = group->rows[i].path_info.direction == 0;
                }
                group->is_reversed = !group->is_reversed;
                group->leader = NULL;
                if (group->is_reversed) {
                    for (i = group->member_count - 1; i >= 0; --i) {
                        object = group->members[i];
                        if (object != NULL && (object->flags & 1) && (object->flags & 0x2000) && object->dead == 0) {
                            group->leader = group->members[i];
                            return 1;
                        }
                    }
                } else {
                    for (i = 0; i < group->member_count; ++i) {
                        object = group->members[i];
                        if (object->obj != NULL && (object->flags & 1) && (object->flags & 0x2000) && object->dead == 0) {
                            group->leader = group->members[i];
                            return 1;
                        }
                    }
                }
                return 1;
            }
        } else {
            next = row->next_connection;
            node = &row->path_info.path->nodes[next->node_indices[0]];
            other = &row->path_info.path->nodes[next->node_indices[1]];
            distance = FUN_00691540(&node->position, &other->position, &centre);
            if (distance <= group->radius * group->radius) {
                row->is_turning = 1;
            }
        }
    }
    if (row->is_turning) {
        angle = row->next_connection->rotation;
        if (row->next_direction != 0) {
            angle = NuAngAdd(angle, 0x8000);
        }
        difference = NuAngSub(angle, row->rotation);
        step = group->rotation_speed;
        if (difference > step) {
            difference = step;
        } else if (difference < -step) {
            difference = -step;
        } else {
            row->is_turning = 0;
            row->path_info.connection = row->next_connection;
            row->path_info.direction = row->next_direction;
            row->next_connection = NULL;
        }
        row->rotation = NuAngAdd(difference, row->rotation);
        NuVecRotateY(&rotated, &offset, row->rotation);
        NuVecSub(&row->position, &centre, &rotated);
        return 0;
    }
    if (!group->is_row_turning) {
        angle = row->path_info.connection->rotation;
        if (row->path_info.direction != 0) {
            angle = NuAngAdd(angle, 0x8000);
        }
        difference = NuAngSub(angle, row->rotation);
        step = group->rotation_speed;
        if (difference > step) {
            difference = step;
        } else if (difference < -step) {
            difference = -step;
        }
        row->rotation = NuAngAdd(difference, row->rotation);
        AisysallVecZero(&rotated);
        if (g_ad692c != NULL) {
            rotated.z = g_ad692c(leader);
        }
        NuVecRotateY(&rotated, &rotated, row->rotation);
        NuVecAdd(&row->position, &row->position, &rotated);
        row->position.y = leader->position.y;
    }
    return 0;
}

i32 RowMoveTowards(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader) {
    i32 i;
    i32 reverse;
    AIPATHCNX_s *next;
    i32 node_index;
    i32 direction_node;
    i32 connection_index;
    i32 angle;
    i32 difference;
    i32 speed;
    f32 distance;
    NUVEC offset;
    NUVEC rotated;
    NUVEC centre;
    AIPACKET_s *ai;
    AIPATHCNX_s *connection = row->path_info.connection;
    AIPATHNODE_s *nodes;
    AIPATHNODE_s *node;
    AIPATHNODE_s *node1;
    APIOBJECT_s *object;
    NUVEC *position;
    if (connection == NULL) {
        return 0;
    }
    node_index = connection->node_indices[row->path_info.direction == 0];
    direction_node = node_index;
    if (row->next_connection == NULL) {
        if (previous != NULL) {
            row->next_connection =
                row->path_info.connection == previous->path_info.connection ? previous->next_connection : previous->path_info.connection;
        } else if (group->leader != NULL) {
            ai = group->leader->ai;
            if (ai->process.path_info.path == row->path_info.path) {
                if (ai->process.path_info.distance > 0.5f) {
                    direction_node = ai->process.path_info.connection->node_indices[1];
                } else {
                    direction_node = ai->process.path_info.connection->node_indices[0];
                }
                connection_index = row->path_info.path->route_matrix[node_index][direction_node];
                if (connection_index != 0xff) {
                    row->next_connection = row->path_info.path->nodes[node_index].connections[connection_index];
                    next = row->next_connection;
                    reverse = next->node_indices[0] != node_index;
                    if (next->traversal_flags[reverse] != 0) {
                        row->next_connection = NULL;
                    }
                }
            }
        }
        next = row->next_connection;
        if (next != NULL) {
            reverse = next->node_indices[0] != direction_node;
        }
        if (next != NULL) {
            if (next->traversal_flags[reverse] == 0) {
                if (row->path_info.direction != 0) {
                    angle = NuAngAdd(0x8000, row->path_info.connection->rotation);
                } else {
                    angle = row->path_info.connection->rotation;
                }
                if (row->path_info.connection->node_indices[row->path_info.direction == 0] == row->next_connection->node_indices[0]) {
                    row->next_direction = 0;
                    difference = row->next_connection->rotation;
                } else {
                    row->next_direction = 1;
                    difference = NuAngAdd(0x8000, row->next_connection->rotation);
                }
                if (NuAngSub(difference, angle) < 0) {
                    row->flags |= 1;
                } else {
                    row->flags &= ~1;
                }
            }
        }
    }
    if (row->next_connection != NULL) {
        offset.z = offset.y = 0.0f;
        offset.x = (row->flags & 1) != 0 ? -group->radius : group->radius;
        NuVecRotateY(&rotated, &offset, row->rotation);
        position = &row->position;
        NuVecAdd(&centre, &rotated, position);
        if (!row->is_turning) {
            if (row->path_info.connection == row->next_connection) {
                node = &row->path_info.path->nodes[row->path_info.connection->node_indices[row->path_info.direction == 0]];
                distance = NuVecXZDistSqr(position, &node->position, &rotated);
                if (distance < node->radius_squared) {
                    for (i = 0; i < group->row_count; ++i) {
                        group->rows[i].next_connection = NULL;
                        group->rows[i].rotation = NuAngAdd(group->rows[i].rotation, 0x8000);
                        group->rows[i].path_info.direction = group->rows[i].path_info.direction == 0;
                    }
                    group->is_reversed = !group->is_reversed;
                    group->leader = NULL;
                    if (group->is_reversed) {
                        for (i = group->member_count - 1; i >= 0; --i) {
                            object = group->members[i];
                            if (object != NULL && (object->flags & 1) != 0 && (object->flags & 0x2000) != 0 && object->dead == 0) {
                                group->leader = group->members[i];
                                break;
                            }
                        }
                    } else {
                        for (i = 0; i < group->member_count; ++i) {
                            object = group->members[i];
                            if (object->obj != NULL && (object->flags & 1) != 0 && (object->flags & 0x2000) != 0 && object->dead == 0) {
                                group->leader = group->members[i];
                                break;
                            }
                        }
                    }
                    return 1;
                }
            } else {
                nodes = row->path_info.path->nodes;
                node = &nodes[row->next_connection->node_indices[0]];
                node1 = &nodes[row->next_connection->node_indices[1]];
                distance = FUN_00691540(&node->position, &node1->position, &centre);
                if (distance <= group->radius * group->radius) {
                    row->is_turning = 1;
                }
            }
        }
        if (row->is_turning) {
            angle = row->next_connection->rotation;
            if (row->next_direction != 0) {
                angle = NuAngAdd(angle, 0x8000);
            }
            difference = NuAngSub(angle, row->rotation);
            speed = group->rotation_speed;
            if (difference > speed) {
                difference = speed;
            } else if (difference < -speed) {
                difference = -speed;
            } else {
                row->is_turning = 0;
                row->path_info.connection = row->next_connection;
                row->path_info.direction = row->next_direction;
                row->next_connection = NULL;
            }
            row->rotation = NuAngAdd(difference, row->rotation);
            NuVecRotateY(&rotated, &offset, row->rotation);
            NuVecSub(position, &centre, &rotated);
            return 0;
        }
        if (!group->is_row_turning) {
            angle = row->path_info.connection->rotation;
            if (row->path_info.direction != 0) {
                angle = NuAngAdd(angle, 0x8000);
            }
            difference = NuAngSub(angle, row->rotation);
            speed = group->rotation_speed;
            if (difference > speed) {
                difference = speed;
            } else if (difference < -speed) {
                difference = -speed;
            }
            row->rotation = NuAngAdd(difference, row->rotation);
            rotated.x = 0.0f;
            rotated.y = 0.0f;
            rotated.z = 0.0f;
            if (g_ad692c != NULL) {
                rotated.z = g_ad692c(leader);
            }
            NuVecRotateY(&rotated, &rotated, row->rotation);
            NuVecAdd(position, position, &rotated);
            row->position.y = leader->position.y;
        }
    } else {
        if (row->path_info.direction != 0) {
            if (row->path_info.distance < 0.0f) {
                return 1;
            }
        } else if (row->path_info.distance > 1.0f) {
            return 1;
        }
        angle = row->path_info.connection->rotation;
        if (row->path_info.direction != 0) {
            angle = NuAngAdd(angle, 0x8000);
        }
        difference = NuAngSub(angle, row->rotation);
        speed = group->rotation_speed;
        if (difference > speed) {
            difference = speed;
        } else if (difference < -speed) {
            difference = -speed;
        }
        row->rotation = NuAngAdd(difference, row->rotation);
        rotated.x = 0.0f;
        rotated.y = 0.0f;
        rotated.z = 0.0f;
        if (g_ad692c != NULL) {
            rotated.z = g_ad692c(leader);
        }
        NuVecRotateY(&rotated, &rotated, row->rotation);
        NuVecAdd(&row->position, &row->position, &rotated);
        row->position.y = leader->position.y;
    }
    return 0;
}

typedef i32 (*AIROWMOVEFN)(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);
i32 RowMoveWander(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);
i32 RowMoveTowards(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);
void AIFormationFollow(AIPACKET_s *packet);

// Takes the group in esi: a static whose callers all live in this TU.
static void FormationMove(AIGROUP_s *group, AIROWMOVEFN move) {
    AIROW_s *previous = NULL;
    i32 turning = 0;
    if (move != NULL && group->is_in_formation) {
        if (group->is_reversed) {
            for (i32 i = group->row_count - 1; i >= 0; --i) {
                AIROW_s *row = &group->rows[i];
                if (row->is_alive) {
                    if (move(group, row, previous, group->leader) != 0) {
                        break;
                    }
                    if (row->is_turning) {
                        turning = 1;
                    }
                    previous = row;
                }
            }
        } else {
            for (i32 i = 0; i < group->row_count; ++i) {
                AIROW_s *row = &group->rows[i];
                if (row->is_alive) {
                    if (move(group, row, previous, group->leader) != 0) {
                        break;
                    }
                    if (row->is_turning) {
                        turning = 1;
                    }
                    previous = row;
                }
            }
        }
    }
    group->is_row_turning = turning;
}

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuSpecialClear(nuhspecial_s *special);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);
void AIPathNodeUpdatePos(AISYS_s *system, AIPATH_s *path, AIPATHNODE_s *node);
void AIScriptProcess(AISYS_s *system_, GameObject_s *object, AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor, f32 elapsed);
void AISysCharacterMovement(AISYS_s *a_, AIPACKET_s *self_, APIOBJECT_s *tgt_, f32 d);

void FUN_006b8970(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);
static void AIRetreatFromDestinationPath(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);
void AISysCharacterSetPathCnx(AIPACKET_s *packet, nuvec_s *position, AIPATHCNX_s *connection, i32 direction);
f32 AIPathNodeDistanceToPathNode(AIPATH_s *path, i32 from, i32 to, i32 route, u32 route_mask);
i32 WithinConnection(void *system, nuvec_s *position, AIPATH_s *path, AIPATHCNX_s *connection, i32 direction, AIPATHCNX_s *exclude,
                     i32 route, i32 object_id, AIPATHINFO *info, f32 margin, i32 flag);
u32 CalculateIntersection(void *system, AIPACKET_s *packet, APIOBJECT_s *object, AIPATHCNX_s *current_connection,
                          AIPATHCNX_s *target_connection);
u32 NuRandInt(void);

static f32 AIPathFabs(f32 f) {
    f32 rv;
    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

static f32 AIPathSafeDivide(f32 numerator, f32 denominator) {
    if (numerator == 0.0f || denominator == 0.0f) {
        return 0.0f;
    }
    return numerator / denominator;
}

struct nuvec_s;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct AIRouteLink_c1a0 {
    u8 node_index;
    u8 pad1[3];
};

struct AIRouteNode_c1a0 {
    u8 pad0[4];
    u8 position[0x5c - 4];
};

struct AIRoutePath_c1a0 {
    u8 pad0[0x7a];
    u8 special_route_count;
    u8 pad7b;
    AIRouteNode_c1a0 *nodes;
    u8 pad80[0x8c - 0x80];
    AIRouteLink_c1a0 *special_routes;
};

static i32 AIMoveFindNearestSpecialRouteNode(AIRoutePath_c1a0 *path, nuvec_s *destination, i32 *nearest_node, f32 *distance) {
    AIRouteLink_c1a0 *routes = path->special_routes;
    f32 nearest = FLT_MAX;
    i32 node = -1;
    i32 index;
    f32 candidate;

    for (index = 0; index < path->special_route_count; ++index) {
        candidate = NuVecDistSqr((nuvec_s *)&path->nodes[routes[index].node_index].position, destination, 0);
        if (candidate < nearest) {
            nearest = candidate;
            node = routes[index].node_index;
        }
    }
    if (node >= 0) {
        *nearest_node = node;
        *distance = nearest;
        return 1;
    }
    return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

struct Unk6ac930 {
    char pad0[0x24];
    f32 offset;
};

i32 AIBugSearchLinks(AISYS_s *system, AIPATH_s *path, AIPATH_s *target) {
    AIPATHNODELINK_s *links = path->special_routes;
    i32 index;
    i32 route_index;
    AIPATHSPECIALROUTE_s *route;
    for (index = 0; index < path->special_route_count; ++index) {
        route = &system->path_sys->special_routes[links[index].special_route_index];
        // The inner loop advances the outer index and recurses with unchanged
        // arguments, as in the original.
        for (route_index = 0; route_index < route->path_count; ++index) {
            if (route->paths[route_index] == target) {
                return 1;
            }
            if (AIBugSearchLinks(system, path, target)) {
                return 1;
            }
        }
    }
    return 0;
}

struct Unk6ac4a0Ptr {
    char pad0[0x10];
    u8 b10;
};

struct Unk6ac4a0Entry {
    char pad0[4];
    i32 i4, i8, ic;
    f32 f10;
    char pad14[0x28 - 0x14];
    u8 count;
    char pad29[0x34 - 0x29];
    Unk6ac4a0Ptr **ptrs;
    char pad38[0x5c - 0x38];
};

struct Unk6ac4a0Ctx {
    char pad0[0x7c];
    Unk6ac4a0Entry *entries;
};

struct Unk6ac4a0 {
    char pad0[0x143];
    u8 b143;
    char pad144[0x158 - 0x144];
    Unk6ac4a0Ctx *ctx;
    char pad15c[0x1b8 - 0x15c];
    i32 i1b8, i1bc, i1c0;
    f32 f1c4, f1c8;
    char pad1cc[4];
    i32 i1d0;
    Unk6ac4a0Ptr *p1d4;
    u8 b1d8;
    char pad1d9[3];
    i32 i1dc;
    f32 f1e0;
    i32 i1e4, i1e8;
    i32 Init();
};

struct nuvec_s;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk6ac2b0Node {
    char pad0[0x10];
    u8 b10;
    char pad11[0x7a - 0x11];
    u8 b7a;
    char pad7b;
    u8 *p7c;
    char pad80[0x8c - 0x80];
    u8 (*p8c)[4];
};

struct Unk6ac2b0Obj {
    char pad0[0x142];
    u8 b142;
    u8 b143;
    char pad144[0x1f4 - 0x144];
    u32 f1f4;
};

static void AIBugNearestNode(Unk6ac2b0Obj *o, Unk6ac2b0Node *n, nuvec_s *pos) {
    f32 best = 3.402823466e+38f;
    f32 d;
    i32 count = 4;
    if (n->b7a > 0 && (o->f1f4 & 4)) {
        u8(*links)[4] = n->p8c;
        if (o->b143 >= n->b10) {
            o->b143 = 0xff;
        }
        if (o->b142 >= n->b7a) {
            o->b142 = 0;
        }
        if (o->b143 < n->b10) {
            best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
        }
        i32 start = o->b142;
        do {
            if (o->b143 != o->b142) {
                d = NuVecDistSqr((nuvec_s *)(n->p7c + links[o->b142][0] * 0x5c + 4), pos, 0);
                if (d < best) {
                    best = d;
                    o->b143 = links[o->b142][0];
                }
            }
            o->b142++;
            if (o->b142 > n->b7a) {
                o->b142 = 0;
            }
            if (--count <= 0) {
                break;
            }
        } while (o->b142 != start);
    } else {
        if (o->b143 >= n->b10) {
            o->b143 = 0xff;
        }
        if (o->b142 >= n->b10) {
            o->b142 = 0;
        }
        if (o->b143 < n->b10) {
            best = NuVecDistSqr((nuvec_s *)(n->p7c + o->b143 * 0x5c + 4), pos, 0);
        }
        do {
            d = NuVecDistSqr((nuvec_s *)(n->p7c + o->b142 * 0x5c + 4), pos, 0);
            if (d < best) {
                best = d;
                o->b143 = o->b142;
            }
            o->b142++;
            if (o->b142 > n->b10) {
                o->b142 = 0;
            }
            count--;
        } while (count > 0);
    }
}

// from saga-pc gameapi/aisysall.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
struct AIGROUP;
struct AIPATHCNX;
struct AIPATHROUTE;
struct AIPATHSYS;
struct nuhspecial_s;
f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

typedef struct AIPATHINFOTcs {
    // size 0x18
    struct AIPATH *path;
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0x5];

    union { // size 0x2

        struct {        // size 0x2
            u8 flags;   // 0x0e
            u8 padding; // 0x0f
        };

        struct {                   // size 0x2
            u16 on_path : 1;       // 0x0e:0
            u16 was_on_path : 1;   // 0x0e:1
            u16 route_checked : 1; // 0x0e:2
            u16 narrow_path : 1;   // 0x0e:3
        };

        u16 flags_word;
    }; // 0x0e

    f32 distance; // 0x10
    u8 pad14[0x4];
} AIPATHINFOTcs;

struct AIPATH;
struct AIPACKETTcs;
struct AISYS;
struct gameobject_s;
typedef struct AIPATHNODE AIPATHNODE;

typedef struct AIPATHNODELINK {
    // size 0x4
    u8 node_index;
    u8 pad01;
    i16 special_route_index; // 0x2
} AIPATHNODELINK;

typedef struct AISYS AISYS;

struct AIPATHNODE {
    u8 pad00[0x4];
    NUVEC position;     // 0x4
    f32 radius;         // 0x10
    f32 radius_squared; // 0x14
    u8 pad18[0x10];
    u8 connection_count; // 0x28
    u8 flags;            // 0x29
    u8 pad2a[0x6];
    u8 special_route_index; // 0x30
    u8 pad31[0x3];
    AIPATHCNX **connections; // 0x34
    u8 pad38[0x20];
    u16 route_membership_mask; // 0x58
    u16 route_boundary_mask;   // 0x5a
};

typedef struct AIPATH {
    u8 pad00[0x10];
    u8 node_count;        // 0x10
    u8 flags;             // 0x11
    u16 connection_count; // 0x12
    u8 pad14;
    u8 index; // 0x15
    u8 pad16[0x64];
    u8 special_route_count; // 0x7a
    u8 pad7b;
    AIPATHNODE *nodes;      // 0x7c
    AIPATHCNX *connections; // 0x80
    u8 pad84[0x4];
    AIPATHROUTE *routes;            // 0x88
    AIPATHNODELINK *special_routes; // 0x8c
    u8 pad90[0x18];
} AIPATH;

struct AISYS {
    u8 pad00[0x10];
    AIPATHSYS *path_sys; // 0x10
    u8 pad14[0x1384];
};

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *systemTcs, struct nuhspecial_s *special);
struct nuvec_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct AIPATHNODE;
typedef struct AIPACKETTcs AIPACKETTcs;
#define AIPACKET_NAV_SPECIAL_ROUTES 0x4

struct AIPACKETTcs {
    u8 pad00[0xd0];
    struct gameobject_s *owner; // 0xd0
    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x28];
    u8 current_route; // 0x13c
    u8 pad13d[0x5];
    u8 divert_search_index; // 0x142
    u8 divert_node_index;   // 0x143
    struct AIGROUP *group;  // 0x144
    u8 pad148[0x3];
    u8 movement_target_direction; // 0x14b
    NUVEC terrain_origin;         // 0x14c
    AIPATHINFOTcs path_info;      // 0x158
    u8 pad170[0xc];

    union { // size 0x4
        void *current_path_node;
        struct AIPATHNODE *goal_path_node;
    }; // 0x17c

    u8 pad180[0x8];
    struct AIPATHCNX *movement_target; // 0x188
    u8 pad18c[0x4];
    struct AIPATHCNX *intersection_connection;        // 0x190
    struct AIPATHCNX *intersection_target_connection; // 0x194
    NUVEC right_diversion;                            // 0x198
    NUVEC left_diversion;                             // 0x1a4
    u8 pad1b0[0x4];
    NUVEC fallback_destination;     // 0x1b4
    f32 fallback_stopping_distance; // 0x1c0
    f32 movement_parameter;         // 0x1c4
    u8 pad1c8[0x4];
    AIPATHINFOTcs fallback_path_info; // 0x1cc
    u8 pad1e4[0x4];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u8 flags_low;       // 0x1e8
            u8 selection_flags; // 0x1e9
            u8 route_flags;     // 0x1ea
            u8 priority_flags;  // 0x1eb
        };

        struct {                        // size 0x4
            u32 : 9;                    // 0x1e8:0
            u32 circle_clockwise : 1;   // 0x1e8:9
            u32 : 5;                    // 0x1e8:10
            u32 antinode_clockwise : 1; // 0x1e8:15
            u32 : 16;                   // 0x1e8:16
        };
    }; // 0x1e8

    u32 navigation_flags; // 0x1ec
    u8 pad1f0[0x1c];
};

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x28];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad50[0x1f];
    /* slot index in the object systemTcs (APIObjectCreate) */
    u8 object_id;
    u8 pad70[0x1c84];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 pad1d00[0x31c];
    f32 collision_radius; // 0x201c
} GAMEOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

void AIMoveFindDivertNode(AISYS *systemTcs, AIPATH *path, AIPACKETTcs *packet, NUVEC *destination) {
    AIPATHNODELINK *links;
    f32 nearest = FLT_MAX;
    i32 count = 4;
    i32 initial_index;
    f32 distance;

    if (path->special_route_count > 0 && (packet->navigation_flags & AIPACKET_NAV_SPECIAL_ROUTES) != 0) {
        links = path->special_routes;
        if (packet->divert_node_index >= path->node_count) {
            packet->divert_node_index = 0xff;
        }
        if (packet->divert_search_index >= path->special_route_count) {
            packet->divert_search_index = 0;
        }
        if (packet->divert_node_index < path->node_count) {
            nearest = NuVecDistSqr(&path->nodes[packet->divert_node_index].position, destination, NULL);
        }
        initial_index = packet->divert_search_index;
        do {
            if (packet->divert_node_index != packet->divert_search_index) {
                distance = NuVecDistSqr(&path->nodes[links[packet->divert_search_index].node_index].position, destination, NULL);
                if (distance < nearest) {
                    nearest = distance;
                    packet->divert_node_index = links[packet->divert_search_index].node_index;
                }
            }
            ++packet->divert_search_index;
            if (packet->divert_search_index > path->special_route_count) {
                packet->divert_search_index = 0;
            }
        } while (--count > 0 && packet->divert_search_index != initial_index);
    } else {
        if (packet->divert_node_index >= path->node_count) {
            packet->divert_node_index = 0xff;
        }
        if (packet->divert_search_index >= path->node_count) {
            packet->divert_search_index = 0;
        }
        if (packet->divert_node_index < path->node_count) {
            nearest = NuVecDistSqr(&path->nodes[packet->divert_node_index].position, destination, NULL);
        }
        do {
            distance = NuVecDistSqr(&path->nodes[packet->divert_search_index].position, destination, NULL);
            if (distance < nearest) {
                nearest = distance;
                packet->divert_node_index = packet->divert_search_index;
            }
            ++packet->divert_search_index;
            if (packet->divert_search_index > path->node_count) {
                packet->divert_search_index = 0;
            }
        } while (--count > 0);
    }
}

i32 Unk6ac4a0::Init() {
    Unk6ac4a0Entry *e = &ctx->entries[b143];
    if (e->count != 0) {
        i1b8 = e->i4;
        i1bc = e->i8;
        i1c0 = e->ic;
        f1c4 = 0.0f;
        f1c8 = e->f10 - 1.0f > 1.0f ? e->f10 - 1.0f : 1.0f;
        memset(&i1d0, 0, 0x1c);
        i1d0 = (i32)ctx;
        p1d4 = e->ptrs[0];
        b1d8 = e->ptrs[0]->b10 == b143;
        f1e0 = e->ptrs[0]->b10 == b143 ? 0.0f : 1.0f;
        return 1;
    }
    return 0;
}

struct Unk6ac700Ctx {
    char pad0[0x10];
    u8 b10;
};

struct Unk6ac700 {
    char pad0[0x143];
    u8 b143;
    char pad144[0x158 - 0x144];
    Unk6ac700Ctx *ctx;
    char pad15c[0x1b8 - 0x15c];
    i32 i1b8;
    char pad1bc[0x1d0 - 0x1bc];
    Unk6ac700Ctx *i1d0;
    i32 i1d4;
    char pad1d8[0x1e8 - 0x1d8];
};

struct BugRouteNode6ac580 {
    char pad0[4];
    nuvec_s position;
    char pad10[4];
    f32 radius_squared;
    char pad18[0x30 - 0x18];
    u8 special_route_index;
    char pad31[0x5c - 0x31];
};

struct BugRouteLink6ac580 {
    u8 path_count;
    char pad1[3];
    i32 **paths;
};

struct BugRouteMap6ac580 {
    char pad0[0xc];
    BugRouteLink6ac580 *links;
};

struct BugRouteCtx6ac580 {
    char pad0[0x21c];
    BugRouteMap6ac580 *map;
};

struct BugRouteGraph6ac580 {
    char pad0[0x7a];
    u8 special_route_count;
    char pad7b[0x7c - 0x7b];
    BugRouteNode6ac580 *nodes;
    char pad80[0x8c - 0x80];

    struct {
        u8 node_index;
        u8 pad1;
        i16 special_route_index;
    } *special_routes;
};

struct BugRoutePair6ac580 {
    char pad0[0x10];
    u8 node_indices[2];
};

struct BugRouteObj6ac580 {
    char pad0[0xd0];

    struct {
        char pad0[0x5c];
        nuvec_s pos;
    } *inner;

    char padd4[0x158 - 0xd4];
    BugRouteGraph6ac580 *graph;
    BugRoutePair6ac580 *pair;
    char pad160[0x1b8 - 0x160];
    char b1b8[0x18];
    i32 *i1d0;
};

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);

static i32 FUN_0097dea0(Unk6ac700 *o) {
    if (o->ctx == o->i1d0 && o->i1d4 != 0) {
        return 0;
    }
    AIBugNearestNode((Unk6ac2b0Obj *)o, (Unk6ac2b0Node *)o->ctx, (nuvec_s *)&o->i1b8);
    if (o->b143 < o->ctx->b10 && ((Unk6ac4a0 *)o)->Init()) {
        return 1;
    }
    return -1;
}

struct Unk6ac760Node {
    char pad0[8];
    int f8 : 5;
    char pad1[0x0c];
    Unk6ac760Node *next;
    int f1c : 9;
};

struct Unk6ac760Item {
    char pad0[4];
    nuvec_s pos;
    f32 radius;
    char pad1[0x20];
    int *tab;
    char pad2[0x24];
};

struct Unk6ac760Mgr {
    char pad0[0x7c];
    Unk6ac760Item *items;
};

struct Unk6ac760Ent {
    char pad0[0x14c];
    nuvec_s pos;
    Unk6ac760Mgr *mgr;
    int a15c;
    char pad2[0xbc];
    int count;
    int a220[15];
    int a25c[15];
};

extern "C++" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// from saga-pc gameapi/aisysall.cpp
struct AIGROUP;
struct AIPATHROUTE;
struct AIPATHSYS;
struct nuhspecial_s;
extern "C" f32 saga_fn_97dea0(NUVEC *v0, NUVEC *v1, NUVEC *delta);

typedef struct AIPATHINFOTcs_97dea0 {
    // size 0x18
    struct AIPATH *path;
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0x5];

    union { // size 0x2

        struct {        // size 0x2
            u8 flags;   // 0x0e
            u8 padding; // 0x0f
        };

        struct {                   // size 0x2
            u16 on_path : 1;       // 0x0e:0
            u16 was_on_path : 1;   // 0x0e:1
            u16 route_checked : 1; // 0x0e:2
            u16 narrow_path : 1;   // 0x0e:3
        };

        u16 flags_word;
    }; // 0x0e

    f32 distance; // 0x10
    u8 pad14[0x4];
} AIPATHINFOTcs_97dea0;

struct AIPATH;
struct AIPACKETTcs_97dea0;
struct AISYS;
struct gameobject_s;

typedef struct AIPATHCNX {
    // size 0x24
    u32 traversal_flags[2];
    u8 pad08[0x8];
    u8 node_indices[2]; // 0x10
    i16 rotation;       // 0x12
    u16 route_mask;     // 0x14
    u8 pad16[0x2];
    f32 distance;            // 0x18
    f32 horizontal_distance; // 0x1c
    u8 pad20[0x4];
} AIPATHCNX;

typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_97dea0(AISYS *systemTcs_97dea0, struct nuhspecial_s *special);
struct nuvec_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct AIPATHCNX;
struct AIPATHNODE;
typedef struct AIPACKETTcs_97dea0 AIPACKETTcs_97dea0;

struct AIPACKETTcs_97dea0 {
    u8 pad00[0xd0];
    struct gameobject_s *owner; // 0xd0
    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x28];
    u8 current_route; // 0x13c
    u8 pad13d[0x5];
    u8 divert_search_index; // 0x142
    u8 divert_node_index;   // 0x143
    struct AIGROUP *group;  // 0x144
    u8 pad148[0x3];
    u8 movement_target_direction;   // 0x14b
    NUVEC terrain_origin;           // 0x14c
    AIPATHINFOTcs_97dea0 path_info; // 0x158
    u8 pad170[0xc];

    union { // size 0x4
        void *current_path_node;
        struct AIPATHNODE *goal_path_node;
    }; // 0x17c

    u8 pad180[0x8];
    struct AIPATHCNX *movement_target; // 0x188
    u8 pad18c[0x4];
    struct AIPATHCNX *intersection_connection;        // 0x190
    struct AIPATHCNX *intersection_target_connection; // 0x194
    NUVEC right_diversion;                            // 0x198
    NUVEC left_diversion;                             // 0x1a4
    u8 pad1b0[0x4];
    NUVEC fallback_destination;     // 0x1b4
    f32 fallback_stopping_distance; // 0x1c0
    f32 movement_parameter;         // 0x1c4
    u8 pad1c8[0x4];
    AIPATHINFOTcs_97dea0 fallback_path_info; // 0x1cc
    u8 pad1e4[0x4];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u8 flags_low;       // 0x1e8
            u8 selection_flags; // 0x1e9
            u8 route_flags;     // 0x1ea
            u8 priority_flags;  // 0x1eb
        };

        struct {                        // size 0x4
            u32 : 9;                    // 0x1e8:0
            u32 circle_clockwise : 1;   // 0x1e8:9
            u32 : 5;                    // 0x1e8:10
            u32 antinode_clockwise : 1; // 0x1e8:15
            u32 : 16;                   // 0x1e8:16
        };
    }; // 0x1e8

    u32 navigation_flags; // 0x1ec
    u8 pad1f0[0x1c];
};

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

static void saga_fn_AIMoveFindDivertNodeTcs_97dea0(AISYS *systemTcs_97dea0, AIPATH *path, AIPACKETTcs_97dea0 *packet, NUVEC *destination) {
    AIPATHNODELINK *links;
    f32 nearest = FLT_MAX;
    i32 count = 4;
    i32 initial_index;
    f32 distance;

    if (path->special_route_count > 0 && (packet->navigation_flags & AIPACKET_NAV_SPECIAL_ROUTES) != 0) {
        links = path->special_routes;
        if (packet->divert_node_index >= path->node_count) {
            packet->divert_node_index = 0xff;
        }
        if (packet->divert_search_index >= path->special_route_count) {
            packet->divert_search_index = 0;
        }
        if (packet->divert_node_index < path->node_count) {
            nearest = saga_fn_97dea0(&path->nodes[packet->divert_node_index].position, destination, NULL);
        }
        initial_index = packet->divert_search_index;
        do {
            if (packet->divert_node_index != packet->divert_search_index) {
                distance = saga_fn_97dea0(&path->nodes[links[packet->divert_search_index].node_index].position, destination, NULL);
                if (distance < nearest) {
                    nearest = distance;
                    packet->divert_node_index = links[packet->divert_search_index].node_index;
                }
            }
            ++packet->divert_search_index;
            if (packet->divert_search_index > path->special_route_count) {
                packet->divert_search_index = 0;
            }
        } while (--count > 0 && packet->divert_search_index != initial_index);
    } else {
        if (packet->divert_node_index >= path->node_count) {
            packet->divert_node_index = 0xff;
        }
        if (packet->divert_search_index >= path->node_count) {
            packet->divert_search_index = 0;
        }
        if (packet->divert_node_index < path->node_count) {
            nearest = saga_fn_97dea0(&path->nodes[packet->divert_node_index].position, destination, NULL);
        }
        do {
            distance = saga_fn_97dea0(&path->nodes[packet->divert_search_index].position, destination, NULL);
            if (distance < nearest) {
                nearest = distance;
                packet->divert_node_index = packet->divert_search_index;
            }
            ++packet->divert_search_index;
            if (packet->divert_search_index > path->node_count) {
                packet->divert_search_index = 0;
            }
        } while (--count > 0);
    }
}

static i32 saga_fn_AIMoveApplyDivertNode(AIPACKETTcs_97dea0 *packet) {
    AIPATHNODE *node;

    node = &packet->path_info.path->nodes[packet->divert_node_index];

    if (node->connection_count != 0) {
        packet->fallback_destination = node->position;
        packet->fallback_stopping_distance = 0.0f;
        packet->movement_parameter = node->radius - 1.0f > 1.0f ? node->radius - 1.0f : 1.0f;
        memset(&packet->fallback_path_info, 0, sizeof(packet->fallback_path_info));
        packet->fallback_path_info.path = packet->path_info.path;
        packet->fallback_path_info.connection = node->connections[0];
        packet->fallback_path_info.direction = node->connections[0]->node_indices[0] == packet->divert_node_index;
        packet->fallback_path_info.distance = node->connections[0]->node_indices[0] == packet->divert_node_index ? 0.0f : 1.0f;
        return 1;
    }
    return 0;
}

// from saga-pc gameapi/aisysall.cpp
struct AIGROUP;
struct nuhspecial_s;
typedef f32 (*NuVecDistSqr_fn_97dd20)(NUVEC *v0, NUVEC *v1, NUVEC *delta);

typedef struct AIPATHINFOTcs_97dd20 {
    // size 0x18
    struct AIPATH *path;
    struct AIPATHCNX *connection; // 0x4
    u8 direction;                 // 0x8
    u8 pad09[0x5];

    union { // size 0x2

        struct {        // size 0x2
            u8 flags;   // 0x0e
            u8 padding; // 0x0f
        };

        struct {                   // size 0x2
            u16 on_path : 1;       // 0x0e:0
            u16 was_on_path : 1;   // 0x0e:1
            u16 route_checked : 1; // 0x0e:2
            u16 narrow_path : 1;   // 0x0e:3
        };

        u16 flags_word;
    }; // 0x0e

    f32 distance; // 0x10
    u8 pad14[0x4];
} AIPATHINFOTcs_97dd20;

struct AIPATH;
struct AIPACKETTcs_97dd20;
struct AISYS;
struct gameobject_s;
typedef struct AIPATHROUTE AIPATHROUTE;

struct AIPATHROUTE {
    u8 pad00[0x28];
};

typedef struct AIPATHSPECIALROUTE {
    u8 pad00[0x1f7c];
    // size 0x8
    u8 path_count;
    u8 pad1f7d[0x3];
    AIPATH **paths; // 0x1f80
} AIPATHSPECIALROUTE;

typedef struct AIPATHSYS {
    // size 0x10
    u8 path_count;
    u8 pad01;
    u16 special_route_count; // 0x2
    AIPATH **paths;          // 0x4
    u8 pad08[0x4];
    AIPATHSPECIALROUTE *special_routes; // 0xc
} AIPATHSYS;

typedef void (*AISysCharacterSetPath_fn_97dd20)(struct AIPACKET_s *, struct AIPATH_s *);
typedef void (*AISysCharacterSetPath_fn)(struct AIPACKETTcs_97dd20 *, AIPATH *);
typedef i32 AIFINDALTERNATIVESPECIALOBJECTTcs_97dd20(AISYS *systemTcs_97dd20, struct nuhspecial_s *special);
struct nuvec_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct AIPATHCNX;
struct AIPATHNODE;
typedef struct AIPACKETTcs_97dd20 AIPACKETTcs_97dd20;

struct AIPACKETTcs_97dd20 {
    u8 pad00[0xd0];
    struct gameobject_s *owner; // 0xd0
    u8 padd4[0x30];
    NUVEC movement_destination;     // 0x104
    f32 movement_stopping_distance; // 0x110
    u8 pad114[0x28];
    u8 current_route; // 0x13c
    u8 pad13d[0x5];
    u8 divert_search_index; // 0x142
    u8 divert_node_index;   // 0x143
    struct AIGROUP *group;  // 0x144
    u8 pad148[0x3];
    u8 movement_target_direction;   // 0x14b
    NUVEC terrain_origin;           // 0x14c
    AIPATHINFOTcs_97dd20 path_info; // 0x158
    u8 pad170[0xc];

    union { // size 0x4
        void *current_path_node;
        struct AIPATHNODE *goal_path_node;
    }; // 0x17c

    u8 pad180[0x8];
    struct AIPATHCNX *movement_target; // 0x188
    u8 pad18c[0x4];
    struct AIPATHCNX *intersection_connection;        // 0x190
    struct AIPATHCNX *intersection_target_connection; // 0x194
    NUVEC right_diversion;                            // 0x198
    NUVEC left_diversion;                             // 0x1a4
    u8 pad1b0[0x4];
    NUVEC fallback_destination;     // 0x1b4
    f32 fallback_stopping_distance; // 0x1c0
    f32 movement_parameter;         // 0x1c4
    u8 pad1c8[0x4];
    AIPATHINFOTcs_97dd20 fallback_path_info; // 0x1cc
    u8 pad1e4[0x4];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u8 flags_low;       // 0x1e8
            u8 selection_flags; // 0x1e9
            u8 route_flags;     // 0x1ea
            u8 priority_flags;  // 0x1eb
        };

        struct {                        // size 0x4
            u32 : 9;                    // 0x1e8:0
            u32 circle_clockwise : 1;   // 0x1e8:9
            u32 : 5;                    // 0x1e8:10
            u32 antinode_clockwise : 1; // 0x1e8:15
            u32 : 16;                   // 0x1e8:16
        };
    }; // 0x1e8

    u32 navigation_flags; // 0x1ec
    u8 pad1f0[0x1c];
};

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

static i32 FUN_0097d920(AIPATH *path, NUVEC *destination, i32 *nearest_node, f32 *distance) {
    AIPATHNODELINK *routes = path->special_routes;
    f32 nearest = FLT_MAX;
    i32 node = -1;
    i32 index;
    f32 candidate;

    for (index = 0; index < path->special_route_count; ++index) {
        candidate = ((NuVecDistSqr_fn_97dd20)NuVecDistSqr)(&path->nodes[routes[index].node_index].position, destination, NULL);
        if (candidate < nearest) {
            nearest = candidate;
            node = routes[index].node_index;
        }
    }
    if (node >= 0) {
        *nearest_node = node;
        *distance = nearest;
        return 1;
    }
    return 0;
}

i32 AIMoveChooseExitNodePath(AISYS *systemTcs_97dd20, AIPACKETTcs_97dd20 *packet) {
    AIPATHNODE *first;
    AIPATHNODE *second;
    f32 first_distance;
    f32 second_distance;
    AIPATHNODE *node;
    AIPATHSPECIALROUTE *route;
    i32 index;
    f32 nearest;
    AIPATH *selected = NULL;
    i32 nearest_node;

    first = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[0]];
    second = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[1]];
    first_distance = ((NuVecDistSqr_fn_97dd20)NuVecDistSqr)(&packet->owner->position, &first->position, NULL) - first->radius_squared;
    second_distance = ((NuVecDistSqr_fn_97dd20)NuVecDistSqr)(&packet->owner->position, &second->position, NULL) - second->radius_squared;
    node = first_distance < second_distance ? first : second;

    if (node->special_route_index >= packet->path_info.path->special_route_count) {
        return 0;
    }
    route =
        &systemTcs_97dd20->path_sys->special_routes[packet->path_info.path->special_routes[node->special_route_index].special_route_index];
    for (index = 0; index < route->path_count; ++index) {
        if (route->paths[index] == packet->fallback_path_info.path) {
            ((AISysCharacterSetPath_fn)((AISysCharacterSetPath_fn_97dd20)AISysCharacterSetPath))(packet, packet->fallback_path_info.path);
            return 1;
        }
    }
    nearest = FLT_MAX;
    for (index = 0; index < route->path_count; ++index) {
        /* PC ignores success and reuses first_distance as the output: with no nearest node it keeps the
         * previous value (the first node distance, or the previous path's result). */
        FUN_0097d920(route->paths[index], &packet->fallback_destination, &nearest_node, &first_distance);
        if (first_distance < nearest) {
            nearest = first_distance;
            selected = route->paths[index];
        }
    }
    if (selected != NULL) {
        ((AISysCharacterSetPath_fn)((AISysCharacterSetPath_fn_97dd20)AISysCharacterSetPath))(packet, selected);
        return 1;
    }
    return 0;
}

i32 AIMoveAdjustDestinationPath(AISYS *systemTcs_97dea0, AIPACKETTcs_97dea0 *packet) {
    if (packet->path_info.path == packet->fallback_path_info.path && packet->fallback_path_info.connection != NULL) {
        return 0;
    }
    saga_fn_AIMoveFindDivertNodeTcs_97dea0(systemTcs_97dea0, packet->path_info.path, packet, &packet->fallback_destination);
    if (packet->divert_node_index < packet->path_info.path->node_count) {
        if (saga_fn_AIMoveApplyDivertNode(packet) != 0) {
            return 1;
        }
    }
    return -1;
}

f32 FUN_0097e140(Unk6ac930 *obj, nuvec_s *a, nuvec_s *b) {
    struct {
        f32 x, y, z;
    } d;

    return NuVecDist(a, b, (nuvec_s *)&d) + obj->offset;
}

struct Unk6ad660Vec {
    i32 x, y, z;
};

struct Unk6ad660Inner {
    char pad0[0x14];
    Unk6ad660Vec pos; // 0x14
};

struct Unk6ad660Src {
    u8 pad00[0xd0 - 0x0];
    Unk6ad660Inner *inner; // 0xd0
    u8 padd4[0x13a - 0xd4];
    u16 w13a; // 0x13a
    u8 pad13c[0x158 - 0x13c];
    char b158[0x1b8 - 0x158]; // 0x158
    u8 pad1b8[0x1c4 - 0x1b8];
    Unk6ad660Vec v1b8; // 0x1c4
    u8 pad1d0[0x1e4 - 0x1d0];
    i32 i1d4; // 0x1e4
    u8 pad1e8[0x210 - 0x1e8];
    i32 i1fc; // 0x210
};

struct Unk6ad660Dst {
    void *p0;
    i32 i4;
    Unk6ad660Vec v8;
    Unk6ad660Vec v14;
    u16 w20;
    i32 i24;
};

struct Unk6acb00Link {
    char pad0[8];
    int f : 5;
    char pad0c[0x18 - 0xc];
    Unk6acb00Link *next;
    int idx : 9;
};

struct Unk6acb00Entry {
    char pad0[0x28];
    unsigned char count;
    char pad29[0x34 - 0x29];
    int **ptrs;
    char pad38[0x5c - 0x38];
};

struct Unk6acb00Ctx {
    char pad0[0x7c];
    Unk6acb00Entry *entries;
};
struct Unk6acb00Hdr;

struct BPNode;

struct BPLink {
    char pad0[0x10];
    int idx : 17;
};

struct BPNode {
    u8 pad00[0x10];
    int idx : 17;
    BPLink *link; // 0x14
    u8 pad18[0x8];
};

struct BPEnt {
    char pad0[4];
    nuvec_s pos;
    f32 f10;
    char pad14[0x5c - 0x14];
};

struct BPCtx {
    char pad0[0x7c];
    BPEnt *ents;
};

struct BPSrc {
    u8 pad00[0x10];
    int idx : 17;
    BPNode *node; // 0x14
    u8 pad18[0x8];
};

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" void NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecMag(nuvec_s *v);

f32 FUN_0097e170(BPSrc *p, BPCtx *ctx) {
    if (p->node && p->node->link) {
        BPNode *a = p->node;
        BPLink *l = p->node->link;
        nuvec_s v1;
        nuvec_s v2;
        v1.x = ctx->ents[l->idx].pos.x - ctx->ents[a->idx].pos.x;
        v1.y = ctx->ents[l->idx].pos.y - ctx->ents[a->idx].pos.y;
        v1.z = ctx->ents[l->idx].pos.z - ctx->ents[a->idx].pos.z;
        v2.x = ctx->ents[p->idx].pos.x - ctx->ents[a->idx].pos.x;
        v2.y = ctx->ents[p->idx].pos.y - ctx->ents[a->idx].pos.y;
        v2.z = ctx->ents[p->idx].pos.z - ctx->ents[a->idx].pos.z;
        NuVecNorm(&v1, &v1);
        NuVecNorm(&v2, &v2);
        NuVecScale(&v1, &v1, ctx->ents[a->idx].f10);
        NuVecScale(&v2, &v2, ctx->ents[a->idx].f10);
        NuVecSub(&v1, &v1, &v2);
        return NuVecMag(&v1) - ctx->ents[a->idx].f10 * 2.0f;
    }
    return 0.0f;
}

struct Unk6acb00Hdr {
    i32 a;
    i32 b;
};

struct Unk6ad900Buf {
    u32 data[0x17e8 / 4];
};

struct BE0Node {
    u32 link0;
    u32 link1;
    int par : 5;
    f32 g;
    f32 h;

    union {
        u32 f14;

        struct {
            u32 open : 1;
            u32 closed : 1;
        };
    };

    BE0Node *prev;
    int idx : 9;
};

struct BE0Link {
    u32 m[2];
    u32 pad8[2];
    u8 b[2];
    u8 pad12[2];
    u16 w14;
};

struct BE0Req {
    u32 m[2];
    u32 pad8[2];
    u8 b[2];
    u8 pad12[0x24 - 0x12];
    f32 f24;
};

struct BE0Ent {
    u32 pad0;
    nuvec_s pos;
    u8 pad10[0x28 - 0x10];
    u8 count;
    u8 pad29[0x34 - 0x29];
    BE0Link **ptrs;
    u8 pad38[0x5c - 0x38];
};

struct BE0Graph {
    u8 pad0[0x7c];
    BE0Ent *ents;
};

struct BE0Pair {
    BE0Graph *graph;
    BE0Req *q;
};

struct BE0List {
    void *h;
    void *t;
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListInsert(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListInsertBefore(NULISTHDR *list, NULISTLNK *position, NULISTLNK *node);
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
#define BE0L(x) ((NULISTHDR *)&(x))
#define BE0N(p) ((NULISTLNK *)(p))
#define BE0HEAD(x) ((BE0Node *)NuListGetHead(BE0L(x)))
#define BEND (nodes[g->ents[cur->idx].ptrs[k]->b[sel]])
#define BEEO (g->ents[g->ents[cur->idx].ptrs[k]->b[sel]])

__int64 FUN_006acbe0(Unk6ad660Dst *dst, Unk6ad900Buf *buf);

#undef BE0L
#undef BE0N
#undef BE0HEAD
#undef BEND
#undef BEEO

void FUN_0097eed0(Unk6ad660Src *src, Unk6ad660Dst *dst) {
    dst->v8 = src->inner->pos;
    dst->i4 = src->i1d4;
    dst->v14 = src->v1b8;
    dst->p0 = src->b158;
    dst->w20 = src->w13a;
    dst->i24 = src->i1fc;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk6aecb0Self {
    u8 pad00[0x104 - 0x0];
    nuvec_s dest; // 0x104
    f32 destw;    // 0x110
    u8 pad114[0x1c4 - 0x114];
    nuvec_s pos; // 0x1c4
    u8 pad1d0[0x1d8 - 0x1d0];
    f32 range; // 0x1d8
};

struct Unk6aecb0Tgt {
    u8 pad0[0x14];
    nuvec_s pos; // 0x14
};

struct Unk6ae750Self {
    u8 pad0[0x104];
    nuvec_s dest;
    f32 destw;
    u8 pad114[0x1b8 - 0x114];
    nuvec_s pos;
    f32 f1c4;
    f32 f1c8;
    u8 pad1cc[0x1f0 - 0x1cc];
    u32 flags;
};

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

bool FUN_0097f0f0(Unk6ad660Src *src) {
    __int64 hdr;
    Unk6ad660Dst dst;
    Unk6ad900Buf buf;
    FUN_0097eed0(src, &dst);
    memset(&buf, 0, sizeof(buf));
    hdr = FUN_006acbe0(&dst, &buf);
    return NuListGetHead((NULISTHDR *)&hdr) != 0;
}

struct Unk6adc10Obj {
    char pad0[0xd0];
    Unk6ad660Inner *inner;
    char padd4[0x104 - 0xd4];
    Unk6ad660Vec v104;
    f32 f110;
    char pad114[0x21c - 0x114];
    i32 f21c;
};

void FUN_006adc10(i32 index);

void NuThreadSignalRecieve(i32 thread);

// NOLINTNEXTLINE(google-runtime-int)
unsigned long __stdcall FUN_0097f5c0(void *param) {
    while (1) {
        i32 count = g_ad4380;
        if (count > 0) {
            for (i32 i = 0; i < count; i++) {
                if (g_ad4394[i] != 0) {
                    FUN_006adc10(i);
                }
            }
            g_ad4380 -= count;
        } else {
            NuThreadSignalRecieve(g_ad437c);
        }
    }
}

void FUN_0097f610(Unk6addf0Obj *unused, Unk6addf0Obj *self, nuvec_s *p, i32 checks) {
    nuvec_s *pos = (nuvec_s *)((char *)p + 0x14);
    Unk6addf0Sel *sel = self->sel;
    Unk6addf0Set *set = self->set;
    nuvec_s tmp;
    if ((NuVecDistSqr(pos, &set->ents[sel->a].pos, &tmp) > set->ents[sel->a].radius &&
         NuVecDistSqr(pos, &set->ents[sel->b].pos, &tmp) > set->ents[sel->a].radius) ||
        (NuVecDistSqr(pos, &set->ents[sel->a].pos, &tmp) > set->ents[sel->b].radius &&
         NuVecDistSqr(pos, &set->ents[sel->b].pos, &tmp) > set->ents[sel->b].radius)) {
        if (self->cur != self->sel) {
            i32 i;
            i32 free = -1;
            for (i = 0; i < 8; i++) {
                Unk6addf0Obj *o = g_ad4394[i];
                if (o == 0 && free == -1) {
                    free = i;
                }
                if (o == self) {
                    goto done;
                }
            }
            if (free != -1) {
                g_ad4394[free] = self;
                g_ad4380++;
            } else {
                for (i = 0; i < 8; i++) {
                    if (g_ad4394[i] == 0) {
                        g_ad4394[i] = self;
                        g_ad4380++;
                        break;
                    }
                }
            }
        done:
            if (g_ad4380 > 0) {
                NuThreadSignalSend(g_ad437c);
            }
            return;
        }
    }
    if (self->sel) {
        self->cur = self->sel;
    }
    self->v104 = self->v1b8;
    self->f110 = self->f1c4;
}

static void AIRetreatFromDestinationPath(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

void FUN_009800b0(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks) {
    NUVEC difference;
    i32 node_index;
    i32 node_index_2;
    AIPATHNODE_s *node;
    i32 start;
    i32 index;
    AIPATHCNX_s *target;
    AIPATHNODE_s *node_2;
    f32 distance;
    i32 angle;
    i32 angle_2;
    i32 destination_angle;
    u8 route;

    if (packet->movement_target != 0) {
        node_index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
        if (packet->movement_target->node_indices[0] != node_index && packet->movement_target->node_indices[1] != node_index) {
            packet->movement_target = 0;
        }
    }
    if (packet->movement_target == 0) {
        node_index_2 = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
        node = &packet->path_info.path->nodes[node_index_2];
        start = NuRandInt() % node->connection_count;
        route = packet->current_route;
        for (index = 0; index < node->connection_count; ++index) {
            packet->movement_target = node->connections[(index + start) % node->connection_count];
            target = packet->movement_target;
            if (target != packet->path_info.connection) {
                if (route == 0xff || (((u64)1 << route) & (target->route_mask)) != 0 ||
                    (((u64)1 << route) & (node->route_boundary_mask)) != 0) {
                    if (target->node_indices[0] == node_index_2) {
                        packet->movement_target_direction = 0;
                    } else {
                        packet->movement_target_direction = 1;
                    }
                    if (packet->movement_target->traversal_flags[packet->movement_target_direction] == 0) {
                        break;
                    }
                }
            }
            packet->movement_target = 0;
        }
    }
    if (packet->movement_target != 0) {
        packet->flags |= 0x80000;
        if (WithinConnection(system, &packet->terrain_origin, packet->path_info.path, packet->movement_target, checks,
                             packet->path_info.connection, packet->current_route, object->object_id, 0, object->collision_radius, 0) != 0) {
            AISysCharacterSetPathCnx(packet, &object->position, packet->movement_target, packet->movement_target_direction);
            packet->goal_path_node =
                &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
            packet->movement_destination = packet->goal_path_node->position;
            packet->movement_target = 0;
            packet->movement_stopping_distance = 0.0f;
        } else {
            packet->movement_destination =
                packet->path_info.path->nodes[packet->movement_target->node_indices[packet->movement_target_direction == 0]].position;
            packet->movement_stopping_distance = 0.0f;
            if (CalculateIntersection(system, packet, object, packet->path_info.connection, packet->movement_target) != 0) {
                if ((packet->flags & 0x40) != 0) {
                    NuVecSub(&difference, &packet->left_diversion, &object->position);
                    angle = (i32)(NuAtan2(difference.x, difference.z) * 10430.3779296875);
                    NuVecSub(&difference, &packet->movement_destination, &object->position);
                    destination_angle = (i32)(NuAtan2(difference.x, difference.z) * 10430.3779296875);
                    if (NuAngSub(destination_angle, angle) < 0) {
                        packet->movement_destination = packet->left_diversion;
                        return;
                    }
                }
                if ((packet->flags & 0x20) != 0) {
                    NuVecSub(&difference, &packet->right_diversion, &object->position);
                    angle_2 = (i32)(NuAtan2(difference.x, difference.z) * 10430.3779296875);
                    NuVecSub(&difference, &packet->movement_destination, &object->position);
                    destination_angle = (i32)(NuAtan2(difference.x, difference.z) * 10430.3779296875);
                    if (NuAngSub(destination_angle, angle_2) > 0) {
                        packet->movement_destination = packet->right_diversion;
                    }
                }
            }
        }
    } else {
        node_2 = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        distance = NuVecXZDistSqr(&object->position, &node_2->position, &difference);
        if (distance < node_2->radius_squared) {
            AISysCharacterSetPathCnx(packet, &object->position, packet->path_info.connection, packet->path_info.direction == 0);
            node_2 = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
            packet->goal_path_node = node_2;
        }
        packet->movement_destination = node_2->position;
        packet->movement_stopping_distance = 0.0f;
    }
}

void FUN_00980530(void *unused, Unk6aecb0Self *self, Unk6aecb0Tgt *target) {
    nuvec_s diff;
    f32 d;
    if (self->range > 0.0f && (d = NuVecDistSqr(&self->pos, &target->pos, &diff), d < self->range * self->range)) {
        self->dest = target->pos;
        self->destw = 0.0f;
    } else {
        self->dest = self->pos;
        self->destw = 0.0f;
    }
}

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" void NuVecNorm(nuvec_s *out, nuvec_s *v);

struct AIReturnRoute {
    u8 pad00[0x23c - 0x0];
    i32 count;
    i32 ids[1];
};

struct Unk00980800 {
    int count;
    char *items;
    int list[4];
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

static AIPATHCNX_s *GetNextConnection(const AIPACKET_s *packet, i32 *direction);

// from lij1 gameapi/ai/aisys/AIBugPit.cpp
struct BugPitV3;
struct nuvec_s;

struct Unk686060Self {
    u8 pad00[0x104];
    nuvec_s dest; // 0x104
    f32 destw;    // 0x110
    u8 pad114[0xa4];
    nuvec_s pos; // 0x1b8
    f32 padc4;   // 0x1c4
    f32 range;   // 0x1c8
};

struct Unk686060Tgt {
    u8 pad00[0x5c];
    nuvec_s pos; // 0x5c
};

void FUN_009805e0(Unk686060Self *self, Unk686060Tgt *target) {
    nuvec_s tmp;
    self->dest = target->pos;
    self->destw = 0.0f;
    switch (*(u32 *)((u8 *)self + 0x1f0) & 7) {
        case 1:
        case 6:
        case 7:
            self->dest = self->pos;
            self->destw = self->padc4;
            break;
        case 2:
            NuVecSub(&tmp, &target->pos, &self->pos);
            NuVecNorm(&tmp, &tmp);
            NuVecScale(&tmp, &tmp, self->range);
            NuVecAdd(&self->dest, &target->pos, &tmp);
            self->destw = self->padc4;
            break;
    }
    *(u32 *)((u8 *)self + 0x1f0) &= 0xfffffff8;
}

struct __declspec(align(16)) BugPitFrPLij1_9805e0 {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrPLij1_9805e0 &operator=(const BugPitFrPLij1_9805e0 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrPLij1_9805e0 operator*(const BugPitFrPLij1_9805e0 &a, f32 s) {
    BugPitFrPLij1_9805e0 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

i32 FUN_00980760(AIPACKET_s *packet, nuvec_s *position) {
    i32 direction;
    AIPATHCNX_s *connection;
    if (packet->path_info.connection != packet->fallback_path_info.connection) {
        connection = GetNextConnection(packet, &direction);
        if (connection != NULL) {
            if (position != NULL) {
                *position = packet->path_info.path->nodes[connection->node_indices[direction == 0]].position;
            }
            return 1;
        }
    }
    return 0;
}

void Unk_009807d0(void) {
}

void Unk_009807e0(void) {
}

void Unk_009807f0(void) {
}

void FUN_00980800(Unk00980800 *p) {
    if (p) {
        memset(&p->list[0], 0, 8);
        memset(&p->list[2], 0, 8);
        memset(p->items, 0, p->count * 0x30);
        for (int i = 0; i < p->count; i++) {
            NuListAppend((NULISTHDR *)p->list, (NULISTLNK *)(p->items + i * 0x30));
        }
    }
}

struct AIMessage_00980860 {
    NULISTLNK link;
    u8 pad8[0x2c - sizeof(NULISTLNK)];
    f32 value; // 0x2c
};

struct AIMessageSys_00980860 {
    u8 pad0[0x10];
    NULISTHDR list; // 0x10
};

void FUN_00980860(AIMessageSys_00980860 *sys) {
    NULISTLNK *node;
    if (sys == NULL) {
        return;
    }
    for (node = (NULISTLNK *)NuListGetHead(&sys->list); node != NULL; node = NuListGetNext(&sys->list, node)) {
        ((AIMessage_00980860 *)node)->value = 0.0f;
    }
}

NULISTLNK *FUN_00980930(AIMessageSys_00980860 *sys, NULISTLNK *message) {
    if (message == NULL) {
        return (NULISTLNK *)NuListGetHead(&sys->list);
    }
    return NuListGetNext(&sys->list, message);
}

int NuStrNICmp(const char *a, const char *b, int n);

void FUN_00980960(AIMessageSys_00980860 *sys, char *name, NULISTLNK *message) {
    if (sys != NULL) {
        if (message == NULL) {
            if (name == NULL) {
                return;
            }
            for (message = (NULISTLNK *)NuListGetHead(&sys->list); message != NULL; message = NuListGetNext(&sys->list, message)) {
                if (NuStrNICmp(name, (char *)message + 8, 32) == 0) {
                    break;
                }
            }
        }
        if (message != NULL) {
            NuListRemove(&sys->list, message);
            memset(message, 0, sizeof(AIMessage_00980860));
            NuListAppend((NULISTHDR *)((char *)sys + 8), message);
        }
    }
}

void Unk_009809f0(i32 value) {
    g_aiSysNextGen = value;
}

extern "C" i32 AiSysIsCurrentPlatform(char *name) {
    if (!g_aiSysNextGen && (NuStrICmp(name, "CURRGEN") == 0 || NuStrICmp(name, "CURRENTGEN") == 0)) {
        return 1;
    }
    if (g_aiSysNextGen && NuStrICmp(name, "NEXTGEN") == 0) {
        return 1;
    }
    if (!g_aiSysNextGen && NuStrICmp(name, "PC") == 0) {
        return 1;
    }
    if (g_aiSysNextGen && NuStrICmp(name, "PC_HIRES") == 0) {
        return 1;
    }
    return 0;
}

extern "C" i32 NewShadowOnPlatform(void);

struct Unk6af250Obj {
    char pad0[0x234];
    int time;
};

struct Unk6af250Arg {
    char pad0[0x10];
    signed char count;
    char pad11[3];
    unsigned char *a14;
    unsigned char *a18;
};

struct Unk6af2e0Inner {
    char pad0[0xa8];
    void *a8;
};

struct Unk6af2e0Ent {
    char pad0[4];
    Unk6af2e0Inner *inner;
    char pad8[0x251];
    unsigned char b259;
};

struct Unk6af2e0Obj {
    char pad0[0x234];
    char *arr;
};

extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
extern numtx_s numtx_identity;

extern "C++" unsigned int NuRandInt(void);

extern const u32 g_unk00871b64[5] = {0xffff0000, 0xff00ff00, 0xff00ffff, 0xffff00ff, 0xffffff00};

i32 FUN_00980a90(i32 index) {
    return g_unk00871b64[index];
}

i32 Unk_00980aa0(void) {
    return 5;
}

void SetUnk00ad6954(i32 v) {
    g_unk00ad6954 = v;
}

void SetUnk00ad6958(i32 v) {
    g_unk00ad6958 = v;
}

void SetUnk00ad695c(i32 v) {
    (*(i32 *)&GetNamedAPIObjectFn) = v;
}

void SetUnk00ad6960(i32 v) {
    (*(i32 *)&GetAICreatureOriginFn) = v;
}

struct BugPitPos {
    f32 x, y, z;
};

struct BugPitCyl {
    char pad0[4];
    f32 cx;
    char pad1[4];
    f32 cz;
    char pad2[4];
    f32 radius;
    f32 ymin;
    char pad3[4];
    f32 ymax;
};

i32 BugPitPosInCylinder(nuvec_s *pos_, BugPitCyl *cyl) {
    BugPitPos *pos = (BugPitPos *)pos_;
    if (!(pos->y > cyl->ymax) && !(pos->y < cyl->ymin)) {
        f32 dx = pos->x - cyl->cx;
        f32 dz = pos->z - cyl->cz;
        dz = dz * dz + dx * dx;
        if (dz < cyl->radius) {
            return 1;
        }
    }
    return 0;
}

extern "C" f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);

struct BugPitVec3 {
    f32 x, y, z;
};

struct BugPitPointList {
    char pad0[8];
    BugPitVec3 *points;
};

struct __declspec(align(16)) BugPitVec4 {
    BugPitVec3 v;
    f32 w;
};

struct BugPitUnused {
    BugPitVec4 tmp;
};

f32 FUN_00980e70(f32 lo, f32 hi) {
    f32 v = NuRandFloat() * (f32)(hi - lo + (f64)0.1f) + lo;
    v = v < lo ? lo : v;
    v = v > hi ? hi : v;
    return v;
}

struct BugPitLerpVec {
    f32 x, y, z;
};

struct BioVec4 {
    f32 x, y, z, w;
};

// Runtime form of a spline: bounds, centre, then the point, segment, normal and
// length arrays that follow it in the same block.
struct BioSpline {
    BioVec4 min;    // 0x00
    BioVec4 max;    // 0x10
    BioVec4 centre; // 0x20
    i32 size;       // 0x30
    i32 count;      // 0x34
    u32 loop : 1;   // 0x38
    char *source_name;
    char name[0x40];  // 0x40
    BioVec4 *points;  // 0x80
    BioVec4 *dirs;    // 0x84
    BioVec4 *normals; // 0x88
    f32 *length;      // 0x8c
    f32 *length_sq;   // 0x90
    i32 flags;        // 0x94
    char pad98[8];
};

static inline void BioVec3Sub(BioVec4 &d, const BioVec4 &a, const BioVec4 &b) {
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
}

static inline f32 BioVec3Dot(const BioVec4 &a, const BioVec4 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline f32 BioVec3LenSq(const BioVec4 &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

i32 FUN_00980ee0(i32 lo, i32 hi) {
    f32 r = NuRandFloat() * (hi - lo + 1);
    i32 v = (i32)r + lo;
    v = v < lo ? lo : v;
    v = v > hi ? hi : v;
    return v;
}

void Unk_00980f20(f32 *v, f32 target, f32 rate) {
    target -= *v;
    *v = target * rate + *v;
}

extern const f32 g_unk00851070;
extern const f32 g_unk008673a8;

f32 FUN_006afa10(BioSpline *s, AIVec *p, i32 a);

struct BugPitPoly4 {
    f32 x, y, z, w;
};

i32 FUN_006b00e0(BugPitPoly4 *v, i32 n, BugPitLerpVec *p);

struct BugPitProcBox {
    BugPitPoly4 lo; // 0x00
    BugPitPoly4 hi; // 0x10
    u8 pad20[0x38 - 0x20];
    i32 count; // 0x38
    u8 pad3c[0x84 - 0x3c];
    BugPitPoly4 *points; // 0x84
};

i32 FUN_00981a40(BugPitProcBox *box, BugPitLerpVec *p) {
    if (!NuVecInBoxInline(&p->x, &box->lo.x, &box->hi.x)) {
        return 0;
    }
    return FUN_006b00e0(box->points, box->count, p);
}

void BugPitVecLerp(BugPitLerpVec *out, BugPitLerpVec *a, BugPitLerpVec *b, f32 t) {
    __declspec(align(16)) BugPitLerpVec d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    d.x *= t;
    d.y *= t;
    d.z *= t;
    out->x = a->x + d.x;
    out->y = d.y + a->y;
    out->z = a->z + d.z;
}

struct BugPitSeq {
    u8 pad00[0x38 - 0x0];
    int count; // 0x38
    u8 pad3c[0x84 - 0x3c];
    int field80; // 0x84
};

void FUN_00981da0(BugPitLerpVec *out, BugPitLerpVec *arr, f32 t, int n, int c);

static inline void BugPitAdd3(BugPitPoly4 &d, const BugPitPoly4 &a, const BugPitPoly4 &b) {
    d.x = a.x + b.x;
    d.y = a.y + b.y;
    d.z = a.z + b.z;
}

static inline void BugPitScale3(BugPitPoly4 &d, f32 s) {
    f32 k = s;
    d.x *= k;
    d.y *= k;
    d.z *= k;
}

static inline void BugPitSub3(BugPitPoly4 &d, const BugPitPoly4 &a, const BugPitPoly4 &b) {
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
}

static inline void BugPitScaleTo3(BugPitPoly4 &d, const BugPitPoly4 &a, f32 s) {
    d.x = a.x * s;
    d.y = a.y * s;
    d.z = a.z * s;
}

static inline f32 BugPitSq(f32 t) {
    return t * t;
}

static inline f32 BugPitCube(f32 t) {
    return t * t * t;
}

// Scales d by an inline call s: x by the f32 result, y and z by a f64 copy.
#define BugPitMul3(d, s)                                                                                                                   \
    {                                                                                                                                      \
        d.x *= s;                                                                                                                          \
        f64 k = s;                                                                                                                         \
        d.y *= k;                                                                                                                          \
        d.z *= k;                                                                                                                          \
    }

// Catmull-Rom point between p[1] and p[2] (vectors are 0x10 apart); with c set
// it is a plain lerp.
void FUN_00981ae0(BugPitLerpVec *out, BugPitPoly4 *p, f32 t, int c) {
    __declspec(align(16)) BugPitPoly4 vv[4];
    BugPitPoly4 &v40 = vv[3];
    BugPitPoly4 &v30 = vv[2];
    BugPitPoly4 &v10 = vv[1];
    BugPitPoly4 &v20 = vv[0];
    f32 f;
    if (c) {
        BugPitVecLerp(out, (BugPitLerpVec *)&p[1], (BugPitLerpVec *)&p[2], t);
        return;
    }
    BugPitAdd3(v40, p[1], p[1]);
    BugPitSub3(v30, p[2], p[0]);
    BugPitScale3(v30, t);
    BugPitAdd3(v20, p[0], p[0]);
    BugPitScaleTo3(v10, p[1], 5.0);
    BugPitSub3(v20, v20, v10);
    BugPitScaleTo3(v10, p[2], 4.0);
    BugPitAdd3(v20, v20, v10);
    BugPitSub3(v20, v20, p[3]);
    BugPitMul3(v20, BugPitSq(t));
    BugPitSub3(v10, p[1], p[2]);
    BugPitScale3(v10, 3.0);
    BugPitSub3(v10, v10, p[0]);
    BugPitAdd3(v10, v10, p[3]);
    BugPitMul3(v10, BugPitCube(t));
    f = v30.x + v40.x;
    f += v20.x;
    f += v10.x;
    out->x = f * 0.5;
    f = v30.y + v40.y;
    f += v20.y;
    f += v10.y;
    out->y = f * 0.5;
    f = v30.z + v40.z;
    f += v20.z;
    f += v10.z;
    out->z = f * 0.5;
    ((BugPitPoly4 *)out)->w = 1.0f;
}

void FUN_00981da0(BugPitLerpVec *out, BugPitLerpVec *arr, f32 t, int n, int c) {
    int i = (int)t;
    f32 fi = (f32)i;
    t -= fi;
    if (i <= 0) {
        BugPitPoly4 *pts = (BugPitPoly4 *)arr;
        BugPitVecLerp(out, arr, (BugPitLerpVec *)(pts + 1), t + fi);
        return;
    }
    if (i >= n - 1) {
        BugPitPoly4 *pts = (BugPitPoly4 *)arr;
        BugPitVecLerp(out, (BugPitLerpVec *)&pts[n - 1], (BugPitLerpVec *)&pts[n], (f32)(i - n + 1) + t);
        return;
    }
    FUN_00981ae0(out, (BugPitPoly4 *)arr + i - 1, t, c);
}

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

struct BugPitFrame {
    nuvec_s tangent;
    f32 w;
    f32 up[4];
    nuvec_s side;
    f32 pad2c;
    BugPitLerpVec pos;
};

// Local view of one block of the pool object at 0x00ad4388.
struct ChainNodeB {
    ChainNodeB *next;
    u8 pad4[0x2c];
    i32 size;
};

int BugPitSeqFrame(BugPitSeq *p, f32 t, BugPitFrame *out, int c) {
    if (t < 0.0f) {
        t = 0.0f;
    }
    FUN_00981da0((BugPitLerpVec *)&out->pos, (BugPitLerpVec *)p->field80, t, p->count - 1, c);
    __declspec(align(16)) BugPitPoly4 a;
    BugPitPoly4 b;
    FUN_00981da0((BugPitLerpVec *)&a, (BugPitLerpVec *)p->field80, (f32)(t - (f64)0.1f), p->count - 1, c);
    FUN_00981da0((BugPitLerpVec *)&b, (BugPitLerpVec *)p->field80, (f32)(t + (f64)0.1f), p->count - 1, c);
    a.x = b.x - a.x;
    a.y = b.y - a.y;
    a.z = b.z - a.z;
    NuVecNorm(&out->tangent, (nuvec_s *)&a);
    out->w = 1.0f;
    BugPitPoly4 u;
    u.x = 0.0f;
    u.y = 1.0f;
    u.z = 0.0f;
    u.w = 1.0f;
    *(BugPitPoly4 *)out->up = u;
    NuVecCross(&out->side, &out->tangent, (nuvec_s *)out->up);
    return 1;
}

int FUN_00981fa0(BugPitSeq *p, AIVec *pos, BugPitFrame *out, int c) {
    return BugPitSeqFrame(p, FUN_006afa10((BioSpline *)p, pos, c), out, c);
}

int BugPitSeqEval(BugPitSeq *p, f32 t, int a, int c) {
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > (f32)(p->count - 1)) {
        t = (f32)(p->count - 1) - (f64)0.00001f;
    }
    FUN_00981da0((BugPitLerpVec *)a, (BugPitLerpVec *)p->field80, t, p->count - 1, c);
    return 1;
}

int FUN_00982050(BugPitSeq *p, AIVec *pos, int out, int c) {
    return BugPitSeqEval(p, FUN_006afa10((BioSpline *)p, pos, c), out, c);
}

static __forceinline void BugPitSetPoint(BugPitVec4 *out, const BugPitVec3 &v, f32 w) {
    BugPitVec4 t;
    t.v = v;
    t.w = w;
    out->v = t.v;
    out->w = t.w;
}

void GenSplineGetPoint(BugPitPointList *list, i32 unused, i32 index, BugPitVec4 *out, i32 count) {
    if (index >= 0 && index < count) {
        BugPitSetPoint(out, list->points[index], 0.0f);
    } else {
        out->v.x = 0.0f;
        out->v.y = 0.0f;
        out->v.z = 0.0f;
        out->w = 1.0f;
    }
}

struct nuvec4_s;
f32 NuPlnDist(nuvec4_s *p, nuvec4_s *v);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);

struct Unk6b10f0 {
    BugPitVec4 planes[5];
    i32 Clip(BugPitVec4 *point, nuvec_s *dir, f32 *tmin, f32 *tmax);
};

struct Unk6b08c0Set {
    i16 count;
    char pad2[6];
    nuvec_s *points;
};

static inline void BioVec4Copy(BioVec4 &d, const BioVec4 &s) {
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
    d.w = s.w;
}

static inline void BioVec3Add(BioVec4 &d, const BioVec4 &a, const BioVec4 &b) {
    d.x = a.x + b.x;
    d.y = a.y + b.y;
    d.z = a.z + b.z;
}

static inline void BioVec3Scale(BioVec4 &d, f32 s) {
    f32 k = s;
    d.x *= k;
    d.y *= k;
    d.z *= k;
}

f32 NuPowCached(f32 base, f32 exponent);

f32 FUN_006b0ce0(f32 period, f32 time);

// Frame-rate independent blend factors for a set of half-lives, from the
// clamped frame time.
void Unk_009821b0(f32 timeScale, f32 dt, f32 maxDt, f32 minDt) {
    f32 step = dt;
    if (minDt != 0.0f && minDt > step) {
        step = minDt;
    }
    if (timeScale < 1.0f && step > 0.1f) {
        step = 0.1f;
    }
    if (maxDt != 0.0f && step > maxDt) {
        step = maxDt;
    }
    g_ad4384 = 0.0f;
    g_ad434c = FUN_006b0ce0(0.03f, step);
    g_ad43b4 = FUN_006b0ce0(0.05f, step);
    g_ad44ec = FUN_006b0ce0(0.075f, step);
    g_ad43b8 = FUN_006b0ce0(0.1f, step);
    g_ad4378 = FUN_006b0ce0(0.1125f, step);
    g_ad438c = FUN_006b0ce0(0.125f, step);
    g_ad4354 = FUN_006b0ce0(0.2f, step);
    g_ad43bc = FUN_006b0ce0(0.25f, step);
    g_ad44e0 = FUN_006b0ce0(0.3f, step);
    g_ad4390 = FUN_006b0ce0(0.4f, step);
    g_ad4368 = FUN_006b0ce0(0.5f, step);
    g_ad44e4 = FUN_006b0ce0(0.75f, step);
    g_ad44e8 = FUN_006b0ce0(1.0f, step);
    g_ad4348 = FUN_006b0ce0(1.5f, step);
    g_ad4358 = FUN_006b0ce0(2.0f, step);
    g_ad4350 = FUN_006b0ce0(3.0f, step);
    g_ad4374 = FUN_006b0ce0(4.0f, step);
}

i32 Unk6b10f0::Clip(BugPitVec4 *point, nuvec_s *dir, f32 *tmin, f32 *tmax) {
    for (i32 i = 0; i < 5; i++) {
        f32 dist = NuPlnDist((nuvec4_s *)&planes[i], (nuvec4_s *)point);
        f32 denom = NuVecDot(dir, (nuvec_s *)&planes[i]);
        if (denom != 0.0f) {
            f32 t = -dist / denom;
            if (denom < 0.0f) {
                if (t > *tmin) {
                    *tmin = t;
                }
            } else {
                if (t < *tmax) {
                    *tmax = t;
                }
            }
        }
    }
    return *tmax >= *tmin;
}

struct Unk6b11a0 {
    u8 pad0[0x14];
    u32 start; // 0x14
    u32 end;   // 0x18
    u8 pad1c[0xaf4 - 0x1c];
    u8 used; // 0xaf4

    void InitBuffer(VARIPTR *buffer, VARIPTR unused, i32 size);
};

void Unk6b11a0::InitBuffer(VARIPTR *buffer, VARIPTR unused, i32 size) {
    start = buffer->addr;
    end = (buffer->addr + 15) & ~15u;
    buffer->addr = ((buffer->addr + 15) & ~15u) + size;
    end = buffer->addr;
    used = 0;
}

struct Unk6b11e0 {
    f32 x, y, z; // 0x00
    f32 nearest; // 0x0c
    f32 start_x; // 0x10
    f32 start_z; // 0x14
    u8 pad18[2]; // 0x18
    u16 flags;   // 0x1a
    Unk6b11e0(i32 unused, const nuvec_s *v);
};

Unk6b11e0::Unk6b11e0(i32 unused, const nuvec_s *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    flags = 0;
    start_x = x;
    start_z = z;
    nearest = FLT_MAX;
}

struct Unk6b15b0 {
    f32 f[12];
    int a;
    int b;
    unsigned int bit0 : 1;
    unsigned int bits1 : 15;
    unsigned int bits2 : 16;
    int c;
    char blob[0x40];
    int d[6];
    Unk6b15b0 &operator=(const Unk6b15b0 &o);
};

Unk6b15b0 &Unk6b15b0::operator=(const Unk6b15b0 &o) {
    f[0] = o.f[0];
    f[1] = o.f[1];
    f[2] = o.f[2];
    f[3] = o.f[3];
    f[4] = o.f[4];
    f[5] = o.f[5];
    f[6] = o.f[6];
    f[7] = o.f[7];
    f[8] = o.f[8];
    f[9] = o.f[9];
    f[10] = o.f[10];
    f[11] = o.f[11];
    a = o.a;
    b = o.b;
    bit0 = o.bit0;
    bits1 = o.bits1;
    bits2 = o.bits2;
    c = o.c;
    for (int i = 0; i < 0x40; i++) {
        blob[i] = o.blob[i];
    }
    d[0] = o.d[0];
    d[1] = o.d[1];
    d[2] = o.d[2];
    d[3] = o.d[3];
    d[4] = o.d[4];
    d[5] = o.d[5];
    return *this;
}

static __forceinline void BugPitCells(nuvec_s *lo, nuvec_s *hi, f32 s, i32 &nz, i32 &nx);

struct AIBugPitPropCell {
    unsigned char pad0[0x10];
    float threshold;
    AIBugPitPropCell *target;
    AIBugPitPropCell *n[4];
    int dist;
    unsigned char pad2c[4];
};

struct AIBugPitGridProp : AIBugPitGridBase {
    AIBugPitPropCell *cells;
    void Propagate(float limit);
};

struct __declspec(align(16)) AIBugPitInitCell {
    float x;
    float y;
    float z;
    float w;
    int pad10;
    int f14;
    AIBugPitInitCell *n[4];
};

struct AIBugPitOwnerView {
    char pad0[0xf8];
    float groundY;
};

struct AIBugPitGridInit : AIBugPitGridBase {
    AIBugPitInitCell *cells;
    char pad28[0x40 - 0x28];
    AIBugPitOwnerView *owner;
    void InitCells();
};

struct AIBugPitRangeObj {
    char pad0[0x20];
    float dx, dy, dz;
    char pad2c[4];
    float px, py, pz;
};

struct AIBugPitRangeView {
    char pad0[0xd0];
    float x, y, z;
    char padDC[0xf0 - 0xdc];
    int f0;
    int f4;
    char padF8[0x108 - 0xf8];
    float maxDistSq;
    float minDot;
    float maxDot;
    int active; // 0x114
    void CheckRange(AIBugPitRangeObj *o);
};

struct __declspec(align(16)) AIBugPitRangeVec {
    float x, y, z;
};

// from lij1 nu2api/nusound_music.cpp
#include <stdarg.h>
typedef struct nufpar_sLb1 NUFPARLb1;
struct nusound_filename_info_s;
union variptr_u;
struct numtx_sLb1;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_sLb1 { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXLb1;

struct nufpcomjmpctx_s;

typedef struct nufpcomjmpctx_s {
    u8 pad00[0x8];
} NUFPCOMJMPCTX;

class NuMusic { // size 0x1e4
  public:
    class Track {
      public:
        char *filenames[2];
        char *ident;
        i32 file_indexes[2];
        u32 clazz;
        f32 *entry_times;
        i32 entry_count;
        i32 entry_index;
        f32 start_offset;
        i32 pitch;
        f32 duck_volume;
        f32 duck_fade;
        f32 attenuation;
        u32 flags;
        void ManageEntryTime(void);
        void SetEntryTime(f32 time);
    };

/* NuMusic::Voice.status: the NuMusicVoiceStatusText names. */
#define NUMUSIC_VOICE_IDLE_PENDING 0
#define NUMUSIC_VOICE_IDLE 1
#define NUMUSIC_VOICE_PAUSED_PENDING 2
#define NUMUSIC_VOICE_PAUSED 3
#define NUMUSIC_VOICE_SEEKING_PENDING 4
#define NUMUSIC_VOICE_SEEKING 5
#define NUMUSIC_VOICE_PLAYPENDING 6
#define NUMUSIC_VOICE_PLAYING 7

    class Voice { // size 0x34
      public:
        i32 stream_index; // 0x130
        Track *tracks[2]; // 0x134
        i32 track_sub[2]; // 0x13c
        i32 track_index;  // 0x144
        i32 status;       // 0x148
        f32 gain;         // 0x14c
        f32 volume;       // 0x150
        f32 last_volume;  // 0x154
        f32 fade_rate;    // 0x158
        f32 play_time;    // 0x15c

        union { // size 0x4

            struct {                // size 0x4
                u8 flags;           // 0x160
                u8 unknown_0031[3]; // 0x161
            };

            u32 flags_word;
        }; // 0x160

        void SetStatusFn(i32 new_status, i32 tag);
        i32 Load(Track *track, i32 subtrack);
        i32 Cue(void);
        i32 Play(void);
        i32 Unload(void);
    };

    struct Album {
        char *name;
        Track *tracks_source;
        i32 tracks_count;
        Track *tracks[6];
        Track *GetTrack(u32 class_mask);
        i32 GetTracks(u32 class_mask, Track **out_tracks);
        void Initialise(void);
    };

    Album *albums;                            // 0x000
    i32 album_count;                          // 0x004
    Track *extra_tracks;                      // 0x008
    i32 extra_track_count;                    // 0x00c
    f32 *indexes;                             // 0x010
    i32 index_count;                          // 0x014
    i32 pitch_default;                        // 0x018
    Album *current_album;                     // 0x01c
    Track *current_track;                     // 0x020
    char current_path[256];                   // 0x024
    u8 strict_mode;                           // 0x124
    u8 unknown_125[3];                        // 0x125
    char *string_pool_start;                  // 0x128
    char *string_pool_end;                    // 0x12c
    Voice voices[2];                          // 0x130
    f32 master_volume;                        // 0x198
    f32 fader_current;                        // 0x19c
    f32 fader_target;                         // 0x1a0
    f32 fader_rate;                           // 0x1a4
    f32 duck_gain;                            // 0x1a8
    f32 duck_current;                         // 0x1ac
    f32 duck_rate;                            // 0x1b0
    f32 class_volumes[6];                     // 0x1b4
    f32 global_attenuation;                   // 0x1cc
    i32 track_index;                          // 0x1d0
    char *language;                           // 0x1d4
    Album *album;                             // 0x1d8
    struct nusound_filename_info_s *fileinfo; // 0x1dc
    i32 file_count;                           // 0x1e0

    void InitVoiceManager(void);
    char *RemovePath(char *);
    char *FindString(const char *);
    char *AllocString(const char *);
    void SubstituteString(char *src, char *dst, char *find, char *subst);
    i32 FindOrCreateSoundFile(struct nusound_filename_info_s *, i32 *, const char *, i32, i32);
    void BuildSoundTable(VARIPTR *, VARIPTR);
    void InitData(const char *, VARIPTR *, VARIPTR);
    i32 Initialise(const char *, char *, VARIPTR *, VARIPTR);
    void ParseTrack(u32, NUFPARLb1 *);
    void xAlbum(NUFPARLb1 *);
    static void xsAlbum(NUFPARLb1 *, void *);
    void xAction(NUFPARLb1 *);
    static void xsAction(NUFPARLb1 *, void *);
    void xQuiet(NUFPARLb1 *);
    static void xsQuiet(NUFPARLb1 *, void *);
    void xOverlay(NUFPARLb1 *);
    static void xsOverlay(NUFPARLb1 *, void *);
    void xSignature(NUFPARLb1 *);
    static void xsSignature(NUFPARLb1 *, void *);
    void xCutscene(NUFPARLb1 *);
    static void xsCutscene(NUFPARLb1 *, void *);
    void xNoMusicC(NUFPARLb1 *);
    static void xsNoMusicC(NUFPARLb1 *, void *);
    void xGlobalAttenuation(NUFPARLb1 *);
    static void xsGlobalAttenuation(NUFPARLb1 *, void *);
    void xPath(NUFPARLb1 *);
    static void xsPath(NUFPARLb1 *, void *);
    void xStrict(NUFPARLb1 *);
    static void xsStrict(NUFPARLb1 *, void *);
    void xIdent(NUFPARLb1 *);
    static void xsIdent(NUFPARLb1 *, void *);
    void xIndex(NUFPARLb1 *);
    static void xsIndex(NUFPARLb1 *, void *);
    void xNoMusic(NUFPARLb1 *);
    static void xsNoMusic(NUFPARLb1 *, void *);
    void xNoDuck(NUFPARLb1 *);
    static void xsNoDuck(NUFPARLb1 *, void *);
    void xDuck(NUFPARLb1 *);
    static void xsDuck(NUFPARLb1 *, void *);
    void xLooping(NUFPARLb1 *);
    static void xsLooping(NUFPARLb1 *, void *);
    void xNonLooping(NUFPARLb1 *);
    static void xsNonLooping(NUFPARLb1 *, void *);
    void xAttenuation(NUFPARLb1 *);
    static void xsAttenuation(NUFPARLb1 *, void *);
    static void GlobalParseErrorFn(NUFPARLb1 *);
    static void TrackParseErrorFn(NUFPARLb1 *);
    static NUFPCOMJMPCTX top_jmp_tab[11];
    static NUFPCOMJMPCTX track_jmp_tab[15];

    void SetFader(f32 target, f32 fade_seconds);
    void SetMasterVolume(f32 volume);
    i32 GetAlbumHandle(const char *name);
    i32 SetAlbum(i32 handle);
    i32 SetAlbum(const char *name);
    static i32 ClassToIX(u32 class_mask);
    const char *ClassToName(u32 class_mask);
    void SetClassVolume(u32 class_mask, f32 volume);
    void Debug(i32 unused, i32 y);
    void GetSoundFiles(struct nusound_filename_info_s **files, i32 *count);
    i32 PauseTrack(u32 class_mask);
    i32 ResumeTrack(u32 class_mask);
    i32 SelectTrackByHandle(u32 class_mask, i32 handle);
    i32 GetTrackHandle(u32 class_mask, const char *name);
    i32 GetStatus(u32 class_mask, i32 *per_class_status);
    i32 SelectTrack(u32 class_mask, const char *name);
    Voice *FindVoiceByTrack(Track *track);
    Voice *FindVoiceByClass(u32 class_mask);
    Voice *FindVoiceByClassAndStatus(u32 class_mask, u32 status);
    Voice *FindIdleVoice(void);
    i32 StopAll(i32 mode);
    i32 StopTrack(u32 class_mask, i32 fade);
    i32 SetTrackEntryTimeByClass(u32 class_mask, f32 time);
    i32 PlayTrack(u32 class_mask);
    i32 PlayTrack(u32 class_mask, u32 unused);
    i32 PlayTrackI(u32 class_mask, u32 prepare_only);
    i32 CueTrack(u32 class_mask);
    void Process(f32 delta);
    NuMusic();
    ~NuMusic();
    f32 GetDuck();
    static NuMusic *GetPlayer();
    void NoMusic(i32 no_music);
};

NuMusic::Voice *NuMusic::FindIdleVoice(void) {
    i32 index;

    for (index = 0; index < 2; index++) {
        if (voices[index].status == NUMUSIC_VOICE_IDLE) {
            return &voices[index];
        }
    }
    for (index = 0; index < 2; index++) {
        if (voices[index].status == NUMUSIC_VOICE_PAUSED) {
            return &voices[index];
        }
    }
    return NULL;
}

void AIBugPitRangeView::CheckRange(AIBugPitRangeObj *o) {
    f4 = 1;
    if (o == 0) {
        AIDebugUnk006a10a0();
    }
    if (maxDistSq != 0.0f) {
        AIBugPitRangeVec d;
        d.x = x - o->px;
        d.y = y - o->py;
        d.z = z - o->pz;
        float s = d.x * d.x + d.y * d.y + d.z * d.z;
        if (s > maxDistSq) {
            f4 = 0;
        }
    }
    if (minDot != -1000.0) {
        AIBugPitRangeVec d;
        d.x = x - o->px;
        d.y = y - o->py;
        d.z = z - o->pz;
        float s = o->dy * d.y + o->dx * d.x + o->dz * d.z;
        if (s < minDot) {
            f4 = 0;
        }
    }
    if (maxDot != -1000.0) {
        AIBugPitRangeVec d;
        d.x = x - o->px;
        d.y = y - o->py;
        d.z = z - o->pz;
        float s = o->dy * d.y + o->dx * d.x + o->dz * d.z;
        if (s > maxDot) {
            f4 = 0;
        }
    }
}

// The 0x20-byte bucket of the pool behind g_memPool.
struct BugPitPool32 {
    i32 total;
    u8 pad4[8];
    i32 count; // 0x0c
    u8 pad10[0x258 - 0x10];
    void *head; // 0x258

    __forceinline void Delete(void *p) {
        if (!p) {
            return;
        }
        ((ChainOwnerB *)this)->Unlink((char *)p, 0x20);
        void **list = &head;
        *(void **)p = *list;
        *list = p;
        total++;
        count++;
    }
};

struct Unk006b1b80 {
    void *next;
    void *Destroy(unsigned int flags);
};

void *Unk006b1b80::Destroy(unsigned int flags) {
    if (flags & 1) {
        ((BugPitPool32 *)g_memPool)->Delete(this);
    }
    return this;
}

void AIBugPitGridInit::InitCells() {
    AIVec v = *(AIVec *)this;
    v.z = originZ + cellSize * 0.5;
    v.y = owner->groundY;
    int h = height;
    int w = width;
    AIBugPitInitCell *c = cells;
    for (int j = 0; j < h; j++) {
        v.x = originX + cellSize * 0.5;
        for (int i = 0; i < w; i++) {
            c->x = v.x;
            c->y = v.y;
            c->z = v.z;
            c->w = v.w;
            c->f14 = 0;
            for (int k = 0; k < 4; k++) {
                c->n[k] = 0;
            }
            if (j > 0) {
                c->n[0] = &cells[(j - 1) * w + i];
            }
            if (i < w - 1) {
                c->n[1] = &cells[j * w + i + 1];
            }
            if (j < h - 1) {
                c->n[2] = &cells[(j + 1) * w + i];
            }
            if (i > 0) {
                c->n[3] = &cells[j * w + i - 1];
            }
            v.x += cellSize;
            c++;
        }
        v.z += cellSize;
    }
}

void AIBugPitGridProp::Propagate(float limit) {
    AIBugPitPropCell *c = cells;
    for (int z = 0; z < height; z++) {
        for (int x = 0; x < width; x++, c++) {
            if (c->threshold <= limit) {
                c->target = 0;
                c->dist = 0;
            } else {
                c->target = 0;
                c->dist = 10;
                for (int i = 0; i < 4; i++) {
                    if (c->n[i] != 0 && c->n[i]->dist < c->dist) {
                        c->dist = c->n[i]->dist;
                        c->target = c->n[i]->target ? c->n[i]->target : c->n[i];
                    }
                }
                c->dist += 1;
            }
        }
    }
}

void AIBugPitGrid48::WorldToCell(const AIVec *pos, int *ix, int *iz) {
    AIVec d;
    d.x = pos->x - originX;
    d.z = pos->z - originZ;
    float s = invCellSize;
    d.x *= s;
    d.z *= s;
    *ix = (int)d.x;
    *iz = (int)d.z;
}

struct BugPitGridAt48 : AIBugPitGrid48 {
    AIBugPitCell48 *At(int index);
};

AIBugPitCell48 *BugPitGridAt48::At(int index) {
    if (index >= 0 && index < cellCount) {
        return cells + index;
    }
    return 0;
}

// `inline`: FUN_006b8ed0 only matches if VC8 does not rely on the registers
// this one leaves alone.
inline int AIBugPitGrid48::IndexOf(int ix, int iz) {
    if (clamp) {
        int cx;
        int cz;
        if (ix < 0) {
            cx = 0;
        } else if (ix > width - 1) {
            cx = width - 1;
        } else {
            cx = ix;
        }
        if (iz < 0) {
            cz = 0;
        } else if (iz > height - 1) {
            cz = height - 1;
        } else {
            cz = iz;
        }
        return width * cz + cx;
    }
    if (ix >= 0 && ix < width && iz >= 0 && iz < height) {
        return width * iz + ix;
    }
    return cellCount - 1;
}

struct Unk006b2330Entry {
    u8 data[0x20];
};

struct Unk006b2330 {
    u8 pad00[0x14];
    Unk006b2330Entry *entries; // 0x14
    u8 pad18[0x1c];
    i32 count; // 0x34

    Unk006b2330Entry *Get(i32 index);
};

Unk006b2330Entry *Unk006b2330::Get(i32 index) {
    if (index >= 0 && index < count) {
        return &entries[index];
    }
    return 0;
}

int AIBugPitGrid32::IndexOf(int ix, int iz) {
    if (clamp) {
        int cx;
        int cz;
        if (ix < 0) {
            cx = 0;
        } else if (ix > width - 1) {
            cx = width - 1;
        } else {
            cx = ix;
        }
        if (iz < 0) {
            cz = 0;
        } else if (iz > height - 1) {
            cz = height - 1;
        } else {
            cz = iz;
        }
        return width * cz + cx;
    }
    if (ix >= 0 && ix < width && iz >= 0 && iz < height) {
        return width * iz + ix;
    }
    return cellCount - 1;
}

struct Unk_006b23d0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_006b23d0_s::Get() {
    return value;
}

struct Unk_006b23e0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_006b23e0_s();
};

Unk_006b23e0_s::Unk_006b23e0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_006b23f0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_006b23f0_s::Get() {
    return value;
}

struct Unk006b2400Node {
    Unk006b2400Node *next; // 0x0
    Unk006b2400Node *prev; // 0x4
};

struct Unk006b2400List {
    Unk006b2400Node *first; // 0x0
    Unk006b2400Node *last;  // 0x4
    i32 count;              // 0x8
    void InsertAfter(Unk006b2400Node *entry, Unk006b2400Node *position);
};

void Unk006b2400List::InsertAfter(Unk006b2400Node *entry, Unk006b2400Node *position) {
    if (position != NULL) {
        entry->prev = position;
        entry->next = position->next;
        if (position->next != NULL) {
            position->next->prev = entry;
        } else {
            last = entry;
        }
        position->next = entry;
        count++;
    } else {
        entry->next = NULL;
        entry->prev = last;
        if (last != NULL) {
            last->next = entry;
        }
        last = entry;
        if (first == NULL) {
            first = entry;
        }
        count++;
    }
}

struct Unk006b2460Node {
    Unk006b2460Node *prev; // 0x0
    Unk006b2460Node *next; // 0x4
};

struct Unk006b2460List {
    Unk006b2460Node *head; // 0x0
    Unk006b2460Node *tail; // 0x4
    i32 count;             // 0x8
    void Remove(Unk006b2460Node *node);
};

void Unk006b2460List::Remove(Unk006b2460Node *node) {
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        tail = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        head = node->prev;
    }
    node->prev = 0;
    node->next = 0;
    count--;
}

struct Unk006b24a0Grid : AIBugPitGridBase {
    void CellAt(f32 x, f32 z, int *ix, int *iz);
};

void Unk006b24a0Grid::CellAt(f32 x, f32 z, int *ix, int *iz) {
    *ix = (int)((x - originX) * invCellSize);
    *iz = (int)((z - originZ) * invCellSize);
}

void AIBugPitGridBase::CellOf(int index, int *ix, int *iz) {
    int q = index / width;
    *iz = q;
    *ix = index - q * width;
}

struct __declspec(align(16)) BugPitFrP {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrP &operator=(const BugPitFrP &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrP operator*(const BugPitFrP &a, f32 s) {
    BugPitFrP r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

// View frustum: five planes, then the near and far corner points.
struct BugPitFrustum {
    f32 planes[5][4];
    BugPitFrP near_pts[4];
    BugPitFrP far_pts[4];
};

struct BugPitCamData {
    f32 mtx[16];
    f32 fov;
    f32 pad44;
    f32 aspect;
    f32 pad4c;
    f32 far_dist;
};

void NuPlnEqn(nuplane_s *out, nuvec_s *pnt0, nuvec_s *pnt1, nuvec_s *pnt2);

struct BugPitViewCell {
    f32 x, y, z;
    u8 pad[0x0c];
    i32 flag;
    i32 pad1c;
};

struct BugPitCamState {
    u8 pad[0xec];
    f32 f_ec;
    f32 pad_f0;
    f32 pad_f4;
    f32 y;
};

// Grid of 0x20-byte cells (AIBugPitGrid32 layout) that marks which cells the
// camera frustum sees.
struct BugPitView : AIBugPitGrid32 {
    u8 pad2c[0x14];
    BugPitCamState *cam;
    i32 farFlag;

    void BuildFrustum(BugPitCamData *cam, BugPitFrP *lo, BugPitFrP *hi, BugPitFrustum *out, f32 angle);
    void MarkVisible(BugPitFrustum *frustum);
};

AIVec AIBugPitGrid48::CellCenter(int ix, int iz) {
    AIVec v;
    v.x = (float)((ix + 0.5) * cellSize + originX);
    v.y = 1.0f;
    v.z = (float)((iz + 0.5) * cellSize + originZ);
    return v;
}

// Constructor of a buffer laid out like AIBugPitBufferA.
struct Unk006b2540 {
    void *data;
    int size;
    unsigned char owned;
    Unk006b2540();
};

Unk006b2540::Unk006b2540() {
    data = 0;
    owned = 1;
}

struct Unk006b2550Grid : AIBugPitGridBase {
    void CellOf(int index, int *ix, int *iz);
};

void Unk006b2550Grid::CellOf(int index, int *ix, int *iz) {
    int q = index / width;
    *iz = q;
    *ix = index - q * width;
}

AIVec AIBugPitGrid32::CellCenter(int ix, int iz) {
    AIVec v;
    v.x = (float)((ix + 0.5) * cellSize + originX);
    v.y = 1.0f;
    v.z = (float)((iz + 0.5) * cellSize + originZ);
    return v;
}

// Constructor of a buffer laid out like AIBugPitBufferB.
struct Unk006b25c0 {
    void *data;
    int size;
    unsigned char owned;
    Unk006b25c0();
};

Unk006b25c0::Unk006b25c0() {
    data = 0;
    owned = 1;
}

struct Unk006b25d0 {
    void *data;
    int size;
    void Set(void *d, int count);
};

void Unk006b25d0::Set(void *d, int count) {
    data = d;
    size = count * 48;
}

void AIBugPitBufferA::Free() {
    g_memPool->Free(data, size, 0);
    data = 0;
}

struct Unk006b2610 {
    void *data;
    int size;
    void Set(void *d, int count);
};

void Unk006b2610::Set(void *d, int count) {
    data = d;
    size = count * 32;
}

void AIBugPitBufferB::Free() {
    g_memPool->Free(data, size, 0);
    data = 0;
}

struct AICONDITIONDEF {
    char pad0[4];
    f32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, i32,
                   i32); // 0x04
};

i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

struct AISYS_s;

i64 NuFileSize(char *filepath);
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment);
void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);

i32 NuFParGetWord(struct nufpar_s *parser);
void NuFParSuspend(struct nufpar_s *parser);
void NuFParResume(struct nufpar_s *parser);
struct AISCRIPT_s;
void AIScriptOpenPakFileParse(AISCRIPT_s **script, void *pak, char *name, char *path, VARIPTR *buf, VARIPTR *buf_end);

struct XCondNode {
    char pad0[8];
    char *name;
    char list[1];
};

struct XCondScript {
    char pad0[8];
    i32 f8;
    char pad0c[0x40];
    char macros[1];
};

i32 NuFParGetLine(struct nufpar_s *parser);
void AIScriptCopyConditions(nulisthdr_s *src, nulisthdr_s *dst, variptr_u *buf, variptr_u *buf_end);

struct Unk6b2800Rec {
    i32 f0;
    i32 f4;
    f32 value;
    u8 op;
    u8 idx;
    u16 flags;
    char *expr;
    char *tok;
    i32 f18;
    void *cond;
    i32 f20;
    i32 f24;
    i32 f28;
};

struct Unk6b2800Sub {
    char pad0[8];
    i32 f8;
    char pad0c[0x10];
    char *names[1][2];
};

struct Unk6b2800Src {
    char pad0[4];
    char *sub;
    char *tail;
};

i32 NuAToI(const char *s);
f32 AiParseExpression(char *expr);
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, AICONDITION *condition, i32 stack_index);

static __forceinline int Unk6b2800Op(const char *s, Unk6b2800Rec *r) {
    if (NuStrICmp(s, "=") == 0 || NuStrICmp(s, "==") == 0) {
        r->op = 0;
        return 1;
    }
    if (NuStrICmp(s, "<") == 0) {
        r->op = 1;
        return 1;
    }
    if (NuStrICmp(s, ">") == 0) {
        r->op = 2;
        return 1;
    }
    if (NuStrICmp(s, "<=") == 0) {
        r->op = 3;
        return 1;
    }
    if (NuStrICmp(s, ">=") == 0) {
        r->op = 4;
        return 1;
    }
    if (NuStrICmp(s, "!=") == 0) {
        r->op = 5;
        return 1;
    }
    return 0;
}

static __forceinline int Unk6b2800FirstOp(const char *s, Unk6b2800Rec *r) {
    if (NuStrICmp(s, "=") == 0) {
        r->op = 0;
        return 1;
    }
    if (NuStrICmp(s, "==") == 0) {
        r->op = 0;
        return 1;
    }
    if (NuStrICmp(s, "<") == 0) {
        r->op = 1;
        return 1;
    }
    if (NuStrICmp(s, ">") == 0) {
        r->op = 2;
        return 1;
    }
    if (NuStrICmp(s, "<=") == 0) {
        r->op = 3;
        return 1;
    }
    if (NuStrICmp(s, ">=") == 0) {
        r->op = 4;
        return 1;
    }
    if (NuStrICmp(s, "!=") == 0) {
        r->op = 5;
        return 1;
    }
    return 0;
}

void xConditions(struct nufpar_s *parser);

struct XActMacro {
    char pad0[8];
    char *name;
    char actions[1];
};

struct XActAction {
    char pad0[8];
    char **params;
    i32 param_count;
    void *definition;
};

void xActions(struct nufpar_s *parser);

void NuFParDestroy(struct nufpar_s *parser);

void AIScriptOpenPakFileParse(AISCRIPT_s **script_ref, void *pak, char *filename, char *path, VARIPTR *buffer, VARIPTR *end);

struct LAPNode {
    char pad0[0xc];
    i16 f0c;
    char pad0e[0x32];
    u32 flags;
};

struct LAPSys {
    char pad0[0x228];
    char scripts[1];
};

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
i32 NuMemFileOpen(void *buf, i32 size, i32 mode);
i32 NuFilePakGetItem(void *pak, char *name);
i32 NuFilePakGetItemInfo(void *pak, i32 item, void **addr, i32 *size);
static char *AIScriptLoadPakFile(void *pak, char *path, void *a1, void *a2, void *a3);
i32 AIScriptBuildDerivedScript(AISCRIPT_s *script, variptr_u *buffer, variptr_u *end, AISYS_s *sys);

struct XRefScript {
    char pad0[8];
    char *name;
    char pad0c[4];
    char *return_state_name;
    char pad14[4];
    u32 flags;
    char conditions[8];
};

struct XMacro {
    NULISTLNK list_node;
    char *name;
    NULISTHDR nodes; // conditions or actions
};

void xConditionMacro(struct nufpar_s *parser);

void xActionMacro(struct nufpar_s *parser);

void xInclude(struct nufpar_s *parser);

void xRefScript(struct nufpar_s *parser);

struct nufpar_s *NuFParCreate(char *filename);
i32 NuFParPushCom(struct nufpar_s *parser, void *commands);
i32 NuFParInterpretWord(struct nufpar_s *parser);

struct BPInner {
    char pad0[0x20];
    char *name;
    void *state;
};

static char *AIScriptLoadPakFile(void *pak, char *path, void *a1, void *a2, void *a3) {
    char *script = 0;
    load_path = path;
    load_pakfile = pak;
    AIScriptOpenPakFileParse((AISCRIPT_s **)&script, pak, (char *)a1, path, (VARIPTR *)a2, (VARIPTR *)a3);
    load_path = 0;
    load_pakfile = 0;
    if (script != 0) {
        NULISTLNK *outer = NuListGetHead((NULISTHDR *)(script + 0x14));
        while (outer != 0) {
            char *o = (char *)outer;
            BPInner *in = (BPInner *)NuListGetHead((NULISTHDR *)(o + 8));
            while (in != 0) {
                in->state = (AISTATE *)AIStateFind(in->name, (AISCRIPT_s *)script);
                if (in->name != 0 && in->state == 0) {
                    if (g_unk00ad4524 == 1) {
                        AIDebugUnk006a10b0(in->name, *(void **)(script + 8), *(void **)(o + 0x18));
                    } else {
                        AIDebugUnk006a10a0(in->name, *(void **)(script + 8), *(void **)(o + 0x18));
                    }
                }
                in = (BPInner *)NuListGetNext((NULISTHDR *)(o + 8), (NULISTLNK *)in);
            }
            NULISTLNK *other = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
            while (other != 0) {
                if (NuStrICmp(*(char **)(o + 0x18), *(char **)((char *)other + 0x18)) == 0) {
                    if (g_unk00ad4524 == 1) {
                        AIDebugUnk006a10b0(*(void **)(o + 0x18), *(void **)(script + 8));
                    } else {
                        AIDebugUnk006a10a0(*(void **)(o + 0x18), *(void **)(script + 8));
                    }
                }
                other = NuListGetNext((NULISTHDR *)(script + 0x14), other);
            }
            outer = NuListGetNext((NULISTHDR *)(script + 0x14), outer);
        }
    }
    return script;
}

void AIScriptLoadAllPakFile(void *pak, char *path, VARIPTR *buffer, VARIPTR *end_buffer, AISYS_s *sys_);

i32 AIScriptSetInterrupt(AISCRIPTPROCESS_s *processor, u8 priority, u8 id, char *state_name, f32 time);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
i32 NuRand(struct NURAND *rand);

struct BugPitScanNode {
    char pad0[8];
    f32 value;
    char pad1[2];
    u8 flags;
    i8 slot;
    char pad2[2];
    char *str;
    char pad3[0xc];
    i32 field_1c;
};

void FUN_006b3b20(void *list, void *packet, void *proc);

static void FUN_006b3b20(NULISTHDR *conditions, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICONDITION *condition, i32 stack_index) {
    AICONDITION *remaining;

    if (processor->param_stack[stack_index].force_complex_eval != 0) {
        if (processor->param_stack[stack_index].is_first_time_state != 0) {
            remaining = (AICONDITION *)NuListGetNext(conditions, (NULISTLNK *)condition);
            while (remaining != NULL) {
                if ((remaining->flags & 8) != 0) {
                    processor->param_stack[stack_index].complex_params[remaining->param_index] =
                        AIParamToFloatEx(packet, processor, remaining->complex_expression);
                }
                remaining = (AICONDITION *)NuListGetNext(conditions, &remaining->list_node);
            }
        }
        processor->param_stack[stack_index].force_complex_eval = 0;
    }
}

void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_CurrentLocatorIsInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_InTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

struct AIPathSysInit_s {
    u8 path_count; // 0x00
    u8 pad1[8 - 1];
    void *active_path; // 0x08
};

void *Condition_InLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_PlayerInLevelNodeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_LevelNodeRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_PlayerInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_BaddyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_GoodyInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_OpponentInTriggerAreaInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_OpponentToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

void *Condition_PlayerToLocatorInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);

i32 Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                       f32 elapsed);

struct GTLCharacterData_s {
    u8 pad0[0xc];
    char *name; // 0x0c
};

// Action_GoToLocator's view of the object behind packet->pd0 / pe4.
struct GTLOwner_s {
    void *objptr; // 0x00
    u8 pad4[0x54 - 4];
    GTLCharacterData_s *character_data; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x22c - 0x68];
    f32 horizontal_velocity_magnitude; // 0x22c
    u8 pad230[0x24c - 0x230];
    i8 locator_name_index; // 0x24c
    u8 grounded;           // 0x24d
};

i32 Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);

i32 Action_SetRespawnLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 elapsed);

// AISYS_s +0x21c
struct AIBLOCKPATHSYS_s {
    u8 path_count; // 0x00
    u8 pad1[8 - 1];
    void *active_path; // 0x08
};

void AIPathCnxSetTemporaryBlock(void *path, char *from, char *to, i32 blocked);

struct UnkCnxView {
    u32 traversal_flags[2];
    u8 pad[8];
    u8 node_indices[2];
};

struct UnkNodeView {
    u8 pad[0x28];
    u8 connection_count;
    u8 pad2[0xb];
    UnkCnxView **connections;
    u8 pad3[0x5c - 0x38];
};

struct UnkPathView {
    u8 pad[0x7c];
    UnkNodeView *nodes;
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

void AIPathCnxSetTemporaryBlock(void *p, char *from_name, char *to_name, i32 blocked);

i32 Action_BlockPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                     f32 elapsed);

struct AIPATHCNXOBS_s {
    u32 traversal_flags; // 0x00
    u8 pad4[0x16 - 4];
    u8 open; // 0x16
};

struct AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path, char *from_name, char *to_name, i32 *direction);

// AIPATHCNX_s: lengths
struct AIPATHCNXLEN_s {
    u32 traversal_flags[2]; // 0x00
    u8 pad8[0x1c - 8];
    f32 horizontal_distance;     // 0x1c
    f32 max_horizontal_distance; // 0x20
};

i32 Action_PathConnectionMaxLength(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                   i32 first_time, f32 elapsed);

i32 Action_PathConnectionObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                  i32 first_time, f32 elapsed);

i32 Action_SetInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                        f32 dt);

void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag, void *context, u32 flags);

i32 NuStrCmp(const char *a, const char *b);

i32 Action_ClearInterrupt(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                          f32 dt);

static void AiSysSetStateDebugee(AISCRIPTPROCESS_s *process);

i32 Action_NotifyStateChange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

// 0xb5 bits 0-1: if/else state of the process.
struct AIIfStateB_s {
    u8 state : 2;
};

i32 Action_If(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_OrIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_AndIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ElseIf(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// NOLINTNEXTLINE(google-runtime-int)
i32 NuThreadCreate(unsigned long(__stdcall *func)(void *), void *param, i32 priority);
// NOLINTNEXTLINE(google-runtime-int)
unsigned long __stdcall FUN_0097f5c0(void *param);

extern "C" void EdFileSetMedia(i32 media);
extern "C" void EdFileSetPakFile(void *pak);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" i32 EdFileClose(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);
void AIPathCalcExtents(AIPATH_s *path);
int NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *dest, char *name, int flags);

void AIMoveToDestination(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

void AIPathNodeUpdatePos(AISYS_s *, AIPATH_s *, AIPATHNODE_s *);

i32 AIPathCheckExtents(AIPATH_s *, nuvec_s *);

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter, i32 unk0, i32 unk1);

static __forceinline void AIMoveInstructionFull(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info,
                                                i32 mode, f32 movement_parameter);
void AIFormationFollow(AIPACKET_s *packet);

void AIMoveToDestination(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

struct Unk6b8c30Self {
    char pad0[0x104];
    i32 i104;
    i32 i108;
    i32 i10c;
    f32 f110;
    char pad114[0x158 - 0x114];
    void *p158;
    void *p15c;
    char pad160[0x1f0 - 0x160];
    u32 flags;
};

struct Unk6b8c30Tgt {
    char pad0[0x5c];
    i32 i5c;
    i32 i60;
    i32 i64;
};

void FUN_009800b0(AISYS_s *a, AIPACKET_s *self, APIOBJECT_s *tgt, i32 d);
void FUN_006b8b40(AISYS_s *a, AIPACKET_s *self, APIOBJECT_s *tgt, i32 d);

void FUN_006b8970(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

void FUN_006b8b40(AISYS_s *system, AIPACKET_s *packet, APIOBJECT_s *object, i32 checks);

void AISysCharacterMovement(AISYS_s *a_, AIPACKET_s *self_, APIOBJECT_s *tgt_, f32 d);

struct BugPitCallee : AIBugPitGrid48 {
    void FUN_006b8ed0(int a, float b, float c);
};

struct Unk_006b8eb0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_006b8eb0_s();
};

Unk_006b8eb0_s::Unk_006b8eb0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_006b8ec0_s {
    Unk_006b8ec0_s *Get();
};

Unk_006b8ec0_s *Unk_006b8ec0_s::Get() {
    return this;
}

static __forceinline float BugPitDistSqr(float x, float y, float z) {
    return x * x + y * y + z * z;
}

// Marks the cells of the splatter grid around a point.
void BugPitCallee::FUN_006b8ed0(int a, float b, float c) {
    float r2 = b * b;
    AIVec ctr = *(AIVec *)a;
    AIVec lo;
    lo.x = ctr.x - b;
    lo.z = ctr.z - b;
    AIVec hi;
    hi.x = ctr.x + b;
    hi.z = ctr.z + b;
    int x0;
    int z0;
    int x1;
    int z1;
    int ix;
    int iz;
    WorldToCell(&lo, &x0, &z0);
    WorldToCell(&hi, &x1, &z1);
    for (ix = x0; ix <= x1; ix++) {
        for (iz = z0; iz <= z1; iz++) {
            int idx = IndexOf(ix, iz);
            AIBugPitCell48 *cell = (idx >= 0 && idx < cellCount) ? cells + idx : 0;
            if (cell) {
                AIVec p;
                p.x = ((float *)cell)[0];
                p.z = ((float *)cell)[2];
                AIVec dd;
                dd.x = ctr.x - p.x;
                dd.z = ctr.z - p.z;
                if (BugPitDistSqr(dd.x, 0.0f, dd.z) < r2) {
                    ((float *)cell)[4] = c + 0.1f;
                }
            }
        }
    }
}

struct Unk006b9080 {
    unsigned char pad0[0xb4];
    BugPitCallee *grid;
    void FUN_006b9080(int a, float b, float c);
};

void Unk006b9080::FUN_006b9080(int a, float b, float c) {
    grid->FUN_006b8ed0(a, b, c);
}

struct nucamera_s;
nucamera_s *NuCameraGetAxes(void);

// Marks every cell as hidden, then clears the flag of the cells each grid row's
// ray (clipped against the frustum) crosses; with farFlag set, cells further
// than g_bugPitFarDist from the camera are re-marked with 0x20.
void BugPitView::MarkVisible(BugPitFrustum *frustum) {
    BugPitViewCell *prev = 0;
    BugPitFrP lo;
    BugPitFrP hi;
    f32 *axes = (f32 *)NuCameraGetAxes();
    lo.y = cam->y - 1.0f;
    hi.y = cam->y + 1.0f;
    BuildFrustum((BugPitCamData *)axes, &lo, &hi, frustum, 10.0f);
    BugPitViewCell *c = (BugPitViewCell *)cells;
    i32 v = cam->f_ec != 0.0f ? -1 : -2;
    for (i32 i = 0; i < width * height; i++) {
        c[i].flag = v;
    }
    f32 span = width * cellSize;
    BugPitViewCell *cur = (BugPitViewCell *)cells;
    i32 row = 0;
    BugPitVec4 pt;
    f32 tmin;
    f32 tmax;
    pt.v.y = cam->y;
    for (; row < height + 1; row++, prev = cur, cur += width) {
        BugPitVec4 dir;
        pt.v.x = originX;
        pt.v.z = originZ + row * cellSize;
        tmin = 0.0f;
        tmax = span;
        dir.v.x = 1.0f;
        dir.v.y = 0.0f;
        dir.v.z = 0.0f;
        dir.w = 1.0f;
        if (((Unk6b10f0 *)frustum)->Clip(&pt, (nuvec_s *)&dir, &tmin, &tmax)) {
            f32 t0 = tmin / cellSize;
            i32 i0 = (i32)t0;
            f32 t1 = tmax / cellSize;
            i32 i1 = (i32)t1 + 1;
            if (i1 > width) {
                i1 = width;
            }
            if (prev && i0 < i1) {
                for (i32 i = i0; i < i1; i++) {
                    prev[i].flag = 0;
                }
            }
            if (row < height && i0 < i1) {
                for (i32 i = i0; i < i1; i++) {
                    cur[i].flag = 0;
                }
            }
        }
    }
    if (farFlag) {
        BugPitFrP mtx[4]; // camera matrix; only the position row is copied
        mtx[3].x = axes[12];
        mtx[3].y = axes[13];
        mtx[3].z = axes[14];
        BugPitFrP &eye = mtx[3];
        BugPitViewCell *q = (BugPitViewCell *)cells;
        for (i32 i = 0; i < width * height; i++, q++) {
            if (q->flag == 0) {
                AIVec to;
                to.x = eye.x - q->x;
                to.y = eye.y - q->y;
                to.z = eye.z - q->z;
                f32 d = NuFsqrt(to.x * to.x + to.y * to.y + to.z * to.z);
                if (d > g_bugPitFarDist) {
                    q->flag = 0x20;
                }
            }
        }
    }
}

struct Unk006b93a0Grid : AIBugPitGrid48 {
    int IndexOfPos(const AIVec *pos);
};

struct Unk006b9400Grid : AIBugPitGrid48 {
    int IndexAt(f32 x, f32 z);
};

int Unk006b9400Grid::IndexAt(f32 x, f32 z) {
    return IndexOf((int)((x - originX) * invCellSize), (int)((z - originZ) * invCellSize));
}

struct Unk006b94c0Grid : AIBugPitGrid32 {
    int IndexOfPos(const AIVec *pos);
};

int NuStrNICmp(const char *a, const char *b, int n);

static __forceinline f32 BugPitFloor(f32 x) {
    i32 n = (i32)x;
    f32 t = (f32)n;
    if (t > x) {
        t -= 1.0;
    }
    return t;
}

static __forceinline void BugPitCells(nuvec_s *lo, nuvec_s *hi, f32 s, i32 &nz, i32 &nx) {
    AIVec v;
    AIVec w;
    NuVecScale((nuvec_s *)&v, lo, s);
    v.x = BugPitFloor(v.x);
    v.z = BugPitFloor(v.z);
    NuVecScale((nuvec_s *)&w, hi, s);
    nx = (i32)(w.x + 1.0f - v.x);
    nz = (i32)(w.z + 1.0f - v.z);
}

struct BugPitElem48 {
    u8 data[0x30];
};

struct BugPitElem48Buffer {
    BugPitElem48 *data;
    i32 size;

    void Alloc(BugPitElem48 *&out, i32 count);
};

void BugPitElem48Buffer::Alloc(BugPitElem48 *&out, i32 count) {
    i32 bytes = count * sizeof(BugPitElem48);
    data = (BugPitElem48 *)((ChainOwnerB *)g_memPool)->Alloc(bytes, 1, (i32)SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.h", 0x23);
    size = bytes;
    out = data;
}

void AIBugPitBufferA::Release() {
    if (owned) {
        g_memPool->Free(data, size, 0);
        data = 0;
    }
}

struct BugDensityZone {
    u8 data[0x20];
};

// BattleAllocObj<bugThing::BUGDENSITYZONE> in the Mac build.
struct BugDensityZoneBuffer {
    BugDensityZone *data;
    i32 size;

    void Alloc(BugDensityZone *&out, i32 count);
};

void BugDensityZoneBuffer::Alloc(BugDensityZone *&out, i32 count) {
    i32 bytes = count * sizeof(BugDensityZone);
    data = (BugDensityZone *)((ChainOwnerB *)g_memPool)->Alloc(bytes, 1, (i32)SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.h", 0x23);
    size = bytes;
    out = data;
}

void AIBugPitBufferB::Release() {
    if (owned) {
        g_memPool->Free(data, size, 0);
        data = 0;
    }
}

void FollowAPIObject(APIOBJECT_s *api, void *target, u8 flags, f32 param);

struct FaiRoute {
    u8 pad[0x84];
    u8 **route_matrix;
};

struct FaiCnx {
    u8 pad[0x10];
    u8 node_indices[2];
};
struct FaiAI;

struct FaiPathInfo {
    FaiRoute *path;
    FaiCnx *connection;
    u8 pad8[6];
    u8 flags;
};

struct FaiAI {
    u8 pad0[0x120];
    f32 mover_height;
    u8 pad124[0x14c - 0x124];
    nuvec_s terrain_origin;
    u8 pad158[0];
};

struct FaiObj {
    u8 pad0[4];
    u8 *ai;
};

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter, i32 unk0, i32 unk1);

struct BugPitScriptOwner {
    u8 pad0[8];
    char *list_owner;
    NULISTLNK *cur;
    u32 f10;
    u8 pad14[0x38 - 0x14];
    u8 f38;
    u8 pad39[0x50 - 0x39];
    u32 flags50;
    u8 pad54[0xb5 - 0x54];
    u8 flagsb5;
    u16 fb6;
};

struct BugPitScriptEntry {
    u8 pad0[4];
    void *fn;
};

struct BugPitScriptLink {
    u8 pad0[0x10];
    BugPitScriptEntry *entry;
};

static __forceinline NULISTLNK *BugPitSkipToElse(BugPitScriptOwner *self, NULISTLNK *node) {
    if ((self->flagsb5 & 3) != 0) {
        do {
            void *fn = ((BugPitScriptLink *)node)->entry->fn;
            if (fn == (void *)Action_Else || fn == (void *)Action_ElseIf || fn == (void *)Action_OrIf || fn == (void *)Action_AndIf ||
                fn == (void *)Action_EndIf) {
                return node;
            }
            node = NuListGetNext((NULISTHDR *)(self->list_owner + 0x10), node);
        } while (node != 0);
    }
    return node;
}

void FUN_006b9720(BugPitScriptOwner *self, char *owner);

AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 check_level_scripts, i32 check_global_scripts);
void AIScriptRelinkGlobal(AISCRIPT **ref);

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);

struct AIACTIONDEF {
    char pad0[4];
    i32 (*eval_fn)(AISYS_s *, AISCRIPTPROCESS_s *, AIPACKET_s *, char **, i32, i32, f32); // 0x04
};

struct AIACTION {
    NULISTLNK link;          // 0x00
    char **params;           // 0x08
    i32 param_count;         // 0x0c
    AIACTIONDEF *definition; // 0x10
};

static inline void BugPitVecClear(NUVEC *v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

void AIScriptProcess(AISYS_s *system_, GameObject_s *object, AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor, f32 elapsed);

void FollowAPIObject(APIOBJECT_s *api, void *target_, u8 flags, f32 movement_parameter);

i32 Action_FollowOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);

i32 Action_FollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed);

// Inlined into its callers in this file; Batman drops saga's formation case.
static __forceinline void AIMoveInstructionInline(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info,
                                                  i32 mode, f32 movement_parameter) {
    if (destination != NULL) {
        *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
    }
    if (path_info != NULL) {
        *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
    }
    *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
    packet->flags = (packet->flags & ~7) | (mode & 7);
    *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

i32 Action_Circle(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                  f32 elapsed);

i32 Action_CirclePlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed);

i32 Action_CircleOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);

i32 Action_MoveAwayFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                i32 first_time, f32 elapsed);

i32 Action_MoveAwayFromPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                              i32 first_time, f32 elapsed);

i32 Action_MoveAwayFromPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed);

i32 Action_RetreatFromOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed);

// the out-of-line copy (0x006b7110)
extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter, i32 unk0, i32 unk1);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct AIPATHNODE_s *AIPathFindNode(AISYS_s *system, struct AIPATH_s *path, char *name);

struct GTNPATHCNX_s {
    u8 pad0[0x10];
    u8 node_indices[2]; // 0x10
};

struct GTNPATHNODE_s {
    char *name;       // 0x00
    nuvec_s position; // 0x04
    u8 pad10[4];
    f32 radius_squared; // 0x14
    u8 pad18[0x28 - 0x18];
    u8 connection_count; // 0x28
    u8 pad29[0x34 - 0x29];
    GTNPATHCNX_s **connections; // 0x34
    u8 pad38[0x5c - 0x38];
};

struct GTNPATH_s {
    u8 pad0[0x7c];
    GTNPATHNODE_s *nodes; // 0x7c
};

// processor +0x84
struct GTNPATHINFO_s {
    GTNPATH_s *path;          // 0x00
    GTNPATHCNX_s *connection; // 0x04
    u8 direction;             // 0x08
    u8 pad9[0xe - 9];
    u16 flags; // 0x0e
    f32 dist;  // 0x10
    f32 width; // 0x14
};

i32 Action_RetreatFromNearestOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                      i32 first_time, f32 elapsed);

i32 Action_GoToNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                    f32 elapsed);

i32 Action_GoToNodeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 elapsed);

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// AISYS_s +0x224 entries
struct GTOCREATURE_s {
    u8 pad0[0x20];
    nuvec_s pos;          // 0x20
    i32 y_rot;            // 0x2c
    AIPATHINFO path_info; // 0x30
    u8 pad4c[0xa8 - 0x4c];
};

i32 Action_GoToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);

// The whole of AIMoveInstruction, formation case included; constant modes
// other than 1/4/5 fold the group test away.
static __forceinline void AIMoveInstructionFull(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info,
                                                i32 mode, f32 movement_parameter) {
    AIGROUP_s *group = packet->group;
    if (group != NULL && group->is_in_formation) {
        switch (mode) {
            case 1:
                if (group->leader == packet->owner) {
                    FormationMove(group, RowMoveTowards);
                }
                AIFormationFollow(packet);
                return;
            case 4:
                if (group->leader == packet->owner) {
                    FormationMove(group, RowMoveWander);
                }
                AIFormationFollow(packet);
                return;
            case 5:
                mode = 1;
                break;
        }
    }
    if (destination != NULL) {
        *(nuvec_s *)((u8 *)packet + 0x1b8) = *destination;
    }
    if (path_info != NULL) {
        *(AIPATHINFO *)((u8 *)packet + 0x1d0) = *path_info;
    }
    *(f32 *)((u8 *)packet + 0x1c4) = stopping_distance;
    packet->movement_mode = mode;
    *(f32 *)((u8 *)packet + 0x1c8) = movement_parameter;
}

void AISysGetPathPosEx(AISYS_s *system, NUVEC *position, AIPATHINFO *info, AIPATH_s *path, i32 checks, i32 search_all_paths,
                       f32 *nearest_distance_squared);

struct AIRoutePacketView;
void AISysFindRoute(AIRoutePacketView *packet);

i32 Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 is_first_time,
                       f32 elapsed);

i32 Action_FollowPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);

i32 Action_MoveAwayFromNode(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                            f32 elapsed);

struct BugPitGridX : AIBugPitGrid32 {
    unsigned char pad2c[0x40 - 0x2c];
    void *owner;
    int arg;
};

struct BugPitInitObj {
    unsigned char pad0[0xb0];
    BugPitGridX *grid;
    unsigned char padb4[0xf8 - 0xb4];
    float level;
    void FUN_006bd840(int arg);
};

struct BugPitGrid48X : AIBugPitGrid48 {
    unsigned char pad2c[0x40 - 0x2c];
    void *owner;
};

struct BugPitInitObj48 {
    unsigned char pad0[0xb4];
    BugPitGrid48X *grid;
    unsigned char pad1[0xf8 - 0xb8];
    float level;
    void FUN_006bd6c0(float h);
};

struct BugPitV3 {
    float x, y, z;
};

extern "C" int NewRayCast(BugPitV3 *position, BugPitV3 *movement, float radius, int scan_flags);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

__declspec(align(16)) struct BugPitDrawMtx {
    float m[16];
};

struct BugPitDrawPos {
    float x, y, z;
    char pad[0xc];
    i16 rot;
    void DrawAt(void *sp, struct BugPitDrawOwner *owner);
};

struct BugPitDrawOwner {
    char pad[0xb0];
    Unk006b94c0Grid *grid;
};

void NuMtxSetRotationY(numtx_s *m, i32 a);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

struct Unk6bd510Blk {
    i32 f0;
    i32 f1;
    i32 idx;
    i32 next;
    i32 a;
    i32 b;
    i32 c;
    i32 d;
};

i32 SetRndrBlock(struct Blk8 *src, i32 value);

struct BugPitFlowNode {
    char pad0[0x1c];
    BugPitFlowNode *next;
    void FUN_006bd510(void *owner, float x, void *sp, float g, float a4);
};

static __forceinline AIBugPitCell32 *BugPitCellAt(Unk006b94c0Grid *g, int i) {
    if (i >= 0 && i < g->cellCount) {
        return g->cells + i;
    }
    return 0;
}

static __forceinline AIBugPitCell32 *BugPitCellUnder(Unk006b94c0Grid *g, const AIVec *pos) {
    return BugPitCellAt(g, g->IndexOfPos(pos));
}

static __forceinline i32 BugPitCellFlags(AIBugPitCell32 *cell) {
    if (cell != 0) {
        return *(i32 *)((char *)cell + 0x18);
    }
    return 0;
}

struct BugPitProcNode {
    float x;
    float y;
    float z;
    float best;
    float tx;
    float tz;
    i16 yaw;
    i16 flag;
    BugPitProcNode *next;
    float *FUN_006bd010(void *owner);
    void FUN_006bca40(void *owner);
    void FUN_006bd2c0(void *owner, float f, void *sp);
};

struct BugPitProcCell {
    char pad0[0x14];
    float *pos;
    char pad18[0x18];
};

struct BugPitProcOwner {
    char pad0[0x10];
    BugPitPoly4 lo;
    BugPitPoly4 hi;
    char pad30[0x14];
    i32 f44;
    char pad48[0x48];
    BugPitPoly4 *f90;
    char pad94[0x1c];
    Unk006b94c0Grid *cell_grid;
    Unk006b93a0Grid *grid;
};

extern const f64 g_unk00867ec8;
f32 FUN_006afa10(BioSpline *s, AIVec *p, i32 a);

// FUN_00980e70 inlined.
static __forceinline f32 BugPitRandRange(f32 lo, f32 hi) {
    f32 v = NuRandFloat() * (f32)(hi - lo + (f64)0.1f) + lo;
    v = v < lo ? lo : v;
    v = v > hi ? hi : v;
    return v;
}

struct Unk4f6a50 {
    Unk4f6a50 *FUN_004f6a50();
};

// The Unk4f6a50 object at +0x1c, built by FUN_004f6a50.
struct Unk006bca10Member {
    u8 data[0x4ac - 0x1c];

    Unk006bca10Member() {
        ((Unk4f6a50 *)this)->FUN_004f6a50();
    }
};

struct Unk006bca10Pair {
    i32 a;
    i32 b;

    Unk006bca10Pair() : a(0), b(0) {
    }
};

struct Unk006bca10 {
    Unk006bca10Pair p0;
    Unk006bca10Pair p1;
    i32 f10;
    u8 pad14[8];
    Unk006bca10Member member;
    u8 f4ac;

    Unk006bca10();
};

Unk006bca10::Unk006bca10() : f10(100000000) {
    f4ac = 0;
}

static __forceinline void BugPitCopyVec(AIVec &d, const AIVec &s) {
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
    d.w = s.w;
}

void BugPitProcNode::FUN_006bca40(void *owner) {
    BugPitProcOwner *o = (BugPitProcOwner *)owner;
    Unk006b94c0Grid *g = o->cell_grid;
    i32 ix;
    i32 iz;
    g->WorldToCell((const AIVec *)this, &ix, &iz);
    AIBugPitCell32 *cells[9];
    i32 counts[9];
    i32 k = 0;
    i32 sum = 0;
    i32 mx = 0;
    i32 n = 0;
    for (i32 jx = ix - 1; jx <= ix + 1; jx++) {
        for (i32 jz = iz - 1; jz <= iz + 1; jz++, k++) {
            cells[k] = 0;
            counts[k] = 0;
            if (jx >= 0 && jx < g->width && jz >= 0 && jz < g->height) {
                AIBugPitCell32 *c = BugPitCellAt(g, g->IndexOf(jx, jz));
                cells[k] = c;
                if (c != 0) {
                    i32 v = c->cur;
                    n++;
                    sum += v;
                    counts[k] = v;
                    if (v > mx) {
                        mx = v;
                    }
                }
            }
        }
    }
    i32 tries = 3;
    i32 bad;
    AIVec p;
    do {
        i32 base = g_unk0099e2c4 + mx;
        i32 tot = base * n - sum;
        i32 t = FUN_00980ee0(0, tot);
        i32 pick = -1;
        for (k = 0; k < 9; k++) {
            if (cells[k] != 0) {
                t += counts[k] - base;
                if (t <= 0) {
                    pick = k;
                    break;
                }
            }
        }
        f32 half = o->cell_grid->cellSize * 0.5;
        f32 rz = FUN_00980e70(-half, half);
        f32 rx = FUN_00980e70(-half, half);
        if (pick == -1 && n != 0) {
            for (k = 0; k < 9; k++) {
                if (cells[k] != 0) {
                    pick = k;
                    break;
                }
            }
        }
        if (pick != -1) {
            f32 *c = (f32 *)cells[pick];
            AIVec tmp;
            tmp.x = c[0] + rx;
            tmp.y = c[1] + 0.0;
            tmp.z = c[2] + rz;
            BugPitCopyVec(p, tmp);
        } else {
            AIVec tmp;
            tmp.x = x + rx;
            tmp.y = y + 0.0;
            tmp.z = z + rz;
            BugPitCopyVec(p, tmp);
        }
        BugPitProcBox *box = (BugPitProcBox *)&o->lo;
        bad = box != 0 &&
              (!NuVecInBoxInline(&p.x, &box->lo.x, &box->hi.x) || FUN_006b00e0(box->points, box->count, (BugPitLerpVec *)&p) == 0);
        if (bad) {
            if (tries <= 1) {
                AIVec out;
                if (BugPitSeqEval((BugPitSeq *)box, FUN_006afa10((BioSpline *)box, &p, 1), (int)&out, 1)) {
                    BugPitCopyVec(p, out);
                }
            }
        }
        Unk006b93a0Grid *g2 = o->grid;
        i32 cx;
        i32 cz;
        g2->WorldToCell(&p, &cx, &cz);
        i32 gi = g2->IndexOf(cx, cz);
        if (gi >= 0 && gi < g2->cellCount) {
            BugPitProcCell *pc = &((BugPitProcCell *)g2->cells)[gi];
            if (pc != 0 && pc->pos != 0) {
                bad = 1;
            }
        }
        tries--;
    } while (tries > 0 && bad);
    tx = p.x;
    tz = p.z;
    flag = 0;
    best = FLT_MAX;
}

static __forceinline void BugPitAddVec(AIVec &d, const AIVec &a, const AIVec &b) {
    d.x = a.x + b.x;
    d.y = a.y + b.y;
    d.z = a.z + b.z;
}

static __forceinline i32 BugPitGetProcCell(Unk006b93a0Grid *g, int i, BugPitProcCell **out) {
    if (i < 0 || i >= g->cellCount) {
        return 0;
    }
    *out = &((BugPitProcCell *)g->cells)[i];
    return 1;
}

float *BugPitProcNode::FUN_006bd010(void *owner) {
    BugPitProcOwner *o = (BugPitProcOwner *)owner;
    Unk006b93a0Grid *g = o->grid;
    int i = g->IndexOfPos((const AIVec *)this);
    BugPitProcCell *cell;
    if (!BugPitGetProcCell(g, i, &cell)) {
        return 0;
    }
    if (cell == 0 || cell->pos == 0) {
        return (float *)cell;
    }
    i32 pick = flag == 0;
    if (!pick) {
        Unk006b93a0Grid *g1 = o->grid;
        int iz = g1->IndexOf((int)((tx - g1->originX) * g1->invCellSize), (int)((tz - g1->originZ) * g1->invCellSize));
        pick = 1;
        if (iz >= 0 && iz < g1->cellCount) {
            BugPitProcCell *c2 = &((BugPitProcCell *)g1->cells)[iz];
            if (c2 != 0 && c2->pos == 0) {
                pick = 0;
            }
        }
    }
    if (!pick) {
        return (float *)cell;
    }
    int tries = 3;
    f32 r = g->cellSize + g->cellSize;
    BugPitProcBox *box = (BugPitProcBox *)&o->lo;
    int bad;
    AIVec p;
    do {
        f32 hi = r;
        r = (f32)(r * 0.5);
        AIVec rnd;
        rnd.x = FUN_00980e70(-hi, hi);
        rnd.y = 0.0f;
        rnd.z = FUN_00980e70(-hi, hi);
        AIVec t;
        BugPitAddVec(t, *(const AIVec *)cell->pos, rnd);
        BugPitCopyVec(p, t);
        p.y = y;
        bad = box != 0 &&
              (!NuVecInBoxInline(&p.x, &box->lo.x, &box->hi.x) || FUN_006b00e0(box->points, box->count, (BugPitLerpVec *)&p) == 0);
        if (bad) {
            if (tries <= 1) {
                AIVec out;
                if (BugPitSeqEval((BugPitSeq *)box, FUN_006afa10((BioSpline *)box, &p, 1), (int)&out, 1)) {
                    BugPitCopyVec(p, out);
                }
            }
        }
        Unk006b93a0Grid *g2 = o->grid;
        AIVec d;
        d.x = p.x - g2->originX;
        d.z = p.z - g2->originZ;
        f32 s = g2->invCellSize;
        d.x *= s;
        d.z *= s;
        int k = g2->IndexOf((int)d.x, (int)d.z);
        if (k >= 0 && k < g2->cellCount) {
            BugPitProcCell *c3 = &((BugPitProcCell *)g2->cells)[k];
            if (c3 != 0 && c3->pos != 0) {
                bad = 1;
            }
        }
        tries--;
    } while (tries > 0 && bad);
    tx = p.x;
    flag = 1;
    tz = p.z;
    best = FLT_MAX;
    return (float *)cell;
}

struct BugPitFloat {
    float f;

    BugPitFloat(float a) : f(a) {
    }
};

static __forceinline void BugPitSetRow(float *row, const AIVec &v) {
    *(BugPitFloat *)&row[0] = BugPitFloat(v.x);
    *(BugPitFloat *)&row[1] = BugPitFloat(v.y);
    *(BugPitFloat *)&row[2] = BugPitFloat(v.z);
    *(BugPitFloat *)&row[3] = BugPitFloat(v.w);
}

static __forceinline void BugPitSeek(float &v, float target) {
    float d = target - v;
    v = d * g_ad43b8 + v;
}

void BugPitProcNode::FUN_006bd2c0(void *owner, float f, void *sp) {
    Unk006b94c0Grid *g = ((BugPitDrawOwner *)owner)->grid;
    int i = g->IndexOfPos((const AIVec *)this);
    AIBugPitCell32 *c = BugPitCellAt(g, i);
    if (c != 0) {
        c->next++;
    }
    float *h = FUN_006bd010(owner);
    AIVec d;
    d.x = tx - x;
    d.y = 0.0f;
    d.z = tz - z;
    float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (d2 >= best) {
        FUN_006bca40(owner);
        d.x = tx - x;
        d.z = tz - z;
    } else {
        best = d2;
    }
    u16 ang = NuAtan2D(d.x, d.z);
    i16 diff = (u16)(ang - yaw);
    float k;
    if (diff > 0x1555) {
        k = 65536.0f;
    } else if (diff < -0x1555) {
        k = -65536.0f;
    } else if (diff < 0) {
        k = -16384.0f;
    } else {
        k = 16384.0f;
    }
    yaw += (i16)(k * f);
    BugPitDrawMtx mtx;
    NuMtxSetRotationY((numtx_s *)&mtx, yaw + 0x8000);
    AIVec v;
    if (flag != 0) {
        d.x = f * mtx.m[8];
        d.y = mtx.m[9] * f;
        d.z = f * mtx.m[10];
        v.x = d.x * 3.0;
        v.y = d.y * 3.0;
        v.z = d.z * 3.0;
    } else {
        v.x = f * mtx.m[8];
        v.y = mtx.m[9] * f;
        v.z = f * mtx.m[10];
    }
    AIVec n;
    n.x = x - v.x;
    n.y = y - v.y;
    n.z = z - v.z;
    BugPitSetRow(&mtx.m[12], n);
    if (h != 0) {
        BugPitSeek(mtx.m[13], h[1]);
    }
    mtx.m[3] = 0.0f;
    mtx.m[7] = 0.0f;
    mtx.m[11] = 0.0f;
    mtx.m[15] = 1.0f;
    float w = best;
    BugPitCopyVec(*(AIVec *)this, *(AIVec *)&mtx.m[12]);
    best = w;
    if (h != 0) {
        BugPitSeek(y, h[1]);
    }
}

void BugPitFlowNode::FUN_006bd510(void *owner, float x, void *sp, float p5, float scale) {
    BugPitDrawPos *pos = (BugPitDrawPos *)this;
    AIBugPitCell32 *cell = BugPitCellUnder(((BugPitDrawOwner *)owner)->grid, (const AIVec *)pos);
    if (BugPitCellFlags(cell) == -2) {
        return;
    }
    if (scale > 0.0f) {
        Unk6bd510Blk blk;
        memset(&blk, 0, sizeof(blk));
        blk.idx = (i32)p5;
        i32 next = blk.idx + 1;
        *(f32 *)&blk.f0 = 1.0f - (p5 - p5);
        if (next >= 8) {
            next = 0;
        }
        blk.next = next;
        blk.d = 0x20;
        blk.c = 0;
        blk.b = 0;
        blk.a = 0;
        SetRndrBlock((struct Blk8 *)&blk, 1);
    }
    BugPitDrawMtx mtx;
    NuMtxSetRotationY((numtx_s *)&mtx, pos->rot + 0x8000);
    f32 k = (f32)0.75;
    mtx.m[0] = mtx.m[0] * k;
    mtx.m[1] = mtx.m[1] * k;
    mtx.m[2] = mtx.m[2] * k;
    mtx.m[4] = mtx.m[4] * k;
    mtx.m[5] = mtx.m[5] * k;
    mtx.m[6] = mtx.m[6] * k;
    mtx.m[8] = mtx.m[8] * k;
    mtx.m[9] = mtx.m[9] * k;
    mtx.m[10] = k * mtx.m[10];
    mtx.m[12] = pos->x;
    mtx.m[13] = pos->y;
    mtx.m[14] = pos->z;
    mtx.m[3] = 0.0f;
    mtx.m[7] = 0.0f;
    mtx.m[11] = 0.0f;
    mtx.m[15] = 1.0f;
    if (cell == 0) {
        NuSpecialDrawAt((nuhspecial_s *)sp, (numtx_s *)&mtx);
    } else if ((*(u32 *)((char *)cell + 0x18) & (u32)pos) == 0) {
        NuSpecialDrawAt((nuhspecial_s *)sp, (numtx_s *)&mtx);
    }
}

void BugPitInitObj48::FUN_006bd6c0(float h) {
    grid->owner = this;
    ((AIBugPitGridInit *)grid)->InitCells();
    int n = grid->height * grid->width;
    for (int i = 0; i < n; i++) {
        BugPitGrid48X *g = grid;
        AIBugPitCell48 *cell;
        if (i >= 0 && i < g->cellCount) {
            cell = g->cells + i;
        } else {
            cell = 0;
        }
        if (cell == 0) {
            continue;
        }
        AIVec *c = &g->CellCenterOf(cell);
        float *d = (float *)cell;
        d[0] = c->x;
        d[1] = c->y;
        d[2] = c->z;
        d[3] = c->w;
        ((int *)cell)[5] = 0;
        ((int *)cell)[10] = 0;
        float lv = level;
        d[1] = lv;
        if (h != -1000.0) {
            AIVec origin;
            origin.x = d[0] + 0.0f;
            origin.y = d[1] + 1.0;
            origin.z = 0.0f + d[2];
            AIVec dir;
            dir.x = 0.0f;
            dir.y = -1.0f;
            dir.z = 0.0f;
            BugPitV3 d2 = *(BugPitV3 *)&dir;
            BugPitV3 o2 = *(BugPitV3 *)&origin;
            BugPitV3 r;
            if (NewRayCast(&o2, &d2, 4.0f, 0)) {
                NuVecAdd((nuvec_s *)&r, (nuvec_s *)&o2, (nuvec_s *)&d2);
                d[1] = r.y + h;
            }
        }
    }
}

void BugPitInitObj::FUN_006bd840(int arg) {
    grid->arg = arg;
    grid->owner = this;
    int n = grid->height * grid->width;
    for (int i = 0; i < n; i++) {
        BugPitGridX *g = grid;
        AIBugPitCell32 *cell;
        if (i >= 0 && i < g->cellCount) {
            cell = g->cells + i;
        } else {
            cell = 0;
        }
        AIVec *c = &g->CellCenterOf(cell);
        AIVec *d = (AIVec *)cell;
        d->x = c->x;
        d->y = c->y;
        d->z = c->z;
        d->w = c->w;
        ((float *)cell)[1] = level;
        cell->cur = 0;
        cell->next = 0;
    }
}

struct BugPitNode {
    BugPitNode *next;
    char pad[0xb0];
    BugPitCallee *obj;
};

struct BugPitList {
    BugPitNode *head;
    void FUN_006bd8f0(int a, float b, float c);
};

void BugPitList::FUN_006bd8f0(int a, float b, float c) {
    for (BugPitNode *n = head; n; n = n->next) {
        n->obj->FUN_006b8ed0(a, b, c);
    }
}

void BugPitDrawPos::DrawAt(void *sp, BugPitDrawOwner *owner) {
    Unk006b94c0Grid *g = owner->grid;
    int i = g->IndexOfPos((const AIVec *)this);
    AIBugPitCell32 *cell = (i >= 0 && i < g->cellCount) ? g->cells + i : 0;
    if (!cell || !(*(unsigned *)((char *)cell + 0x18) & (unsigned)this)) {
        BugPitDrawMtx mtx;
        NuMtxSetRotationY((numtx_s *)&mtx, rot + 0x8000);
        mtx.m[12] = x;
        mtx.m[13] = y;
        mtx.m[14] = z;
        mtx.m[3] = 0.0f;
        mtx.m[7] = 0.0f;
        mtx.m[11] = 0.0f;
        mtx.m[15] = 1.0f;
        NuSpecialDrawAt((nuhspecial_s *)sp, (numtx_s *)&mtx);
    }
}

struct BugPitG0 : AIBugPitGrid32 {};

struct BugPitUpdater {
    char pad0[0xb0];
    BugPitG0 *g0;
    AIBugPitGridProp *g1;
    BugPitProcNode **lists;
    char padbc[0xc8 - 0xbc];
    int count;
    char *specials;
    char padd0[0xec - 0xd0];
    float timer;
    int f0;
    int f4;
    char padf8[0x114 - 0xf8];
    int active;
    void FUN_006bd9c0(int a0, BugPitUpdater **pp, int a2, float a3, float a4);
    void FUN_006be420(BugPitDrawOwner **owner);
};

int NuSpecialExistsFn(nuhspecial_s *sp);

void BugPitUpdater::FUN_006bd9c0(int a0, BugPitUpdater **pp, int a2, float a3, float a4) {
    *pp = this;
    if (active) {
        float t = timer - a4;
        timer = t;
        if (t < 0.0f) {
            timer = 0.0f;
        }
        g1->Propagate(a3);
        g0->AdvanceCells();
        ((BugPitView *)g0)->MarkVisible((BugPitFrustum *)a2);
    }
    for (int i = 0; i < count; i++) {
        if (!NuSpecialExistsFn((nuhspecial_s *)(specials + i * 12))) {
            return;
        }
        if (active) {
            for (BugPitProcNode *n = lists[i]; n; n = n->next) {
                n->FUN_006bd2c0(*pp, a4, specials + i * 12);
            }
        }
    }
    *pp = 0;
}

struct BugPitFlowOwner {
    char pad0[0xb8];
    BugPitFlowNode **lists;
    float g[3];
    int count;
    char *specials;
    char padd0[0xf0 - 0xd0];
    int f0;
    int f4;
    char padf8[0x114 - 0xf8];
    int active;
    void FUN_006bdac0(int a0, BugPitFlowOwner **pp, float a2, float a3, float a4);
};

void BugPitFlowOwner::FUN_006bdac0(int a0, BugPitFlowOwner **pp, float a2, float a3, float a4) {
    *pp = this;
    float x = a3 * 3.0;
    for (int i = 0; i < count; i++) {
        int k = 0;
        for (BugPitFlowNode *n = lists[i]; n; n = n->next) {
            n->FUN_006bd510(*pp, x, specials + i * 12, g[k], a4);
            k++;
            if (k > 2) {
                k = 0;
            }
        }
    }
    g[0] = g[0] + x * a4;
    if (g[0] >= 8.0f) {
        g[0] = 0.0f;
    }
    g[1] = g[1] + x * a4;
    if (g[1] >= 8.0f) {
        g[1] = 0.0f;
    }
    g[2] = g[2] + x * a4;
    if (g[2] >= 8.0f) {
        g[2] = 0.0f;
    }
}

// 1/v, 0 for 0.
static __forceinline f32 BugPitInverse(f32 v) {
    if (v != 0.0f) {
        return 1.0f / v;
    }
    return 0.0f;
}

static __forceinline AIVec BugPitScaleXZ(const AIVec *a, f32 s) {
    AIVec r;
    r.x = a->x * s;
    r.z = a->z * s;
    return r;
}

// The grid's owned cell buffer; the destructor gives the constructors their
// unwind frame.
struct BugPitGridBuffer : AIBugPitBufferA {
    BugPitGridBuffer() {
        data = 0;
        owned = 1;
    }

    ~BugPitGridBuffer() {
        Free();
    }

    void *Allocate(i32 bytes) {
        data = ((ChainOwnerB *)g_memPool)->Alloc(bytes, 1, (i32)SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.h", 0x23);
        size = bytes;
        return data;
    }
};

struct BugPitGrid48Init : AIBugPitGrid48 {
    BugPitGrid48Init(f32 cell, char clampFlag) {
        cellSize = cell;
        invCellSize = BugPitInverse(cell);
        clamp = clampFlag;
    }
};

struct BugPitGrid48Full : BugPitGrid48Init {
    BugPitGridBuffer buf;
    BugPitGrid48Full(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
    ~BugPitGrid48Full();
    u8 pad38[0x50 - 0x38];

    static void *operator new(unsigned int size) {
        return ((ChainOwnerB *)g_memPool)->Alloc(size, 1, (i32) "BugPitSplatterGrid", 0);
    }

    static void operator delete(void *) {
    }
};

struct Unk006bdc00 {
    u8 pad0[0x4b0];
    int f4b0;
    void Update(int a0, BugPitUpdater *u, float a3, float a4);
};

void Unk006bdc00::Update(int a0, BugPitUpdater *u, float a3, float a4) {
    if (u->f4 && u->f0 && a0) {
        u->FUN_006bd9c0(a0, (BugPitUpdater **)this, (int)&f4b0, a3, a4);
    }
    u->active = 0;
}

struct Unk006bdc50 {
    void Update(int a0, BugPitFlowOwner *u, float a2, float a3, float a4);
};

void Unk006bdc50::Update(int a0, BugPitFlowOwner *u, float a2, float a3, float a4) {
    if (u->f4 && u->f0 && a0) {
        u->FUN_006bdac0(a0, (BugPitFlowOwner **)this, a2, a3, a4);
    }
    u->active = 0;
}

BugPitGrid48Full::BugPitGrid48Full(f32 cell, const AIVec *a, const AIVec *b, char clampFlag) : BugPitGrid48Init(cell, clampFlag) {
    AIVec t = BugPitScaleXZ(a, invCellSize);
    f32 fx = BugPitFloor(t.x);
    f32 fz = BugPitFloor(t.z);
    f32 s = cellSize;
    originX = s * fx;
    originZ = s * fz;
    originY = 1.0f;
    t = BugPitScaleXZ(b, invCellSize);
    width = (int)(t.x + 1.0f - fx);
    height = (int)(t.z + 1.0f - fz);
    cellCount = height * width + (clamp == 0);
    cells = (AIBugPitCell48 *)buf.Allocate(cellCount * 0x30);
    memset(cells, 0, cellCount * 0x30);
}

void AIBugPitOwnerA::Release() {
    if (owned) {
        g_memPool->Free(data, size, 0);
        data = 0;
    }
}

struct BugPitGrid32Init : AIBugPitGrid32 {
    BugPitGrid32Init(f32 cell, char clampFlag) {
        cellSize = cell;
        invCellSize = BugPitInverse(cell);
        clamp = clampFlag;
    }
};

struct BugPitGrid32Full : BugPitGrid32Init {
    BugPitGridBuffer buf;
    BugPitGrid32Full(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
    ~BugPitGrid32Full();
    u8 pad38[0x50 - 0x38];

    static void *operator new(unsigned int size) {
        return ((ChainOwnerB *)g_memPool)->Alloc(size, 1, (i32) "BugPitDensityGrid", 0);
    }

    static void operator delete(void *) {
    }
};

BugPitGrid32Full::BugPitGrid32Full(f32 cell, const AIVec *a, const AIVec *b, char clampFlag) : BugPitGrid32Init(cell, clampFlag) {
    AIVec t = BugPitScaleXZ(a, invCellSize);
    f32 fx = BugPitFloor(t.x);
    f32 fz = BugPitFloor(t.z);
    f32 s = cellSize;
    originX = s * fx;
    originZ = s * fz;
    originY = 1.0f;
    t = BugPitScaleXZ(b, invCellSize);
    width = (int)(t.x + 1.0f - fx);
    height = (int)(t.z + 1.0f - fz);
    cellCount = height * width + (clamp == 0);
    cells = (AIBugPitCell32 *)buf.Allocate(cellCount << 5);
    memset(cells, 0, cellCount << 5);
}

void AIBugPitOwnerB::Release() {
    if (owned) {
        g_memPool->Free(data, size, 0);
        data = 0;
    }
}

// Script condition inits (saga aisys.cpp), reached through the condition
// keyword table.

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
struct AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path, char *name);

static void AiSysSetStateDebugee(AISCRIPTPROCESS_s *process) {
    g_unk010964c0 = process;
}

i32 FUN_006a5c40(AISYS_s *sys, char *name);

struct Unk6b4d00Sys {
    char pad0[0x10];
    VARIPTR buffer;
    VARIPTR end;
    VARIPTR start;
    char *script_names[0x83];
    NULISTHDR scripts;
};

struct Unk006be150 {
    char pad0[4];
    BugPitList inner;
    void FUN_006be150(i32 a, f32 b, f32 c);
};

struct BugPitData {
    BugPitData *next;
    BugPitData *prev;
    u8 pad8[0x10 - 8];
    Unk6b15b0 spline;
    u8 pad_a0[0xb0 - 0x10 - sizeof(Unk6b15b0)];
    BugPitGrid32Full *density;
    BugPitGrid48Full *splatter;
    void **cells;
    f32 f_bc;
    f32 f_c0;
    f32 f_c4;
    i32 cellCount;
    void *aux;
    f32 v[4];
    i32 failed;
    i32 placed;
    i32 rejected;
    f32 tolerance;
    i32 ready;
    u8 padf4[0xf8 - 0xf4];
    f32 level;
    i32 f_fc;
    f32 f_100;
    f32 f_104;
    f32 f_108;
    f32 f_10c;
    f32 f_110;
    i32 f_114;

    void Init(struct biospline_s *spline, f32 densityCell, f32 splatterCell, char *names, i32 a18, f32 a1c, f32 a20, f32 level, f32 a28,
              f32 a2c, f32 a30, i32 noLevel, struct nugscn_s **scenes, i32 a3c, i32 a40);
    void InitCreepyCrawlies(struct biospline_s *spline, char *names, struct nugscn_s **scenes, i32 count);
};

struct BugPitDensityGrid : BugPitGrid32Full {
    BugPitDensityGrid(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
};

struct BugPitSplatterGrid : BugPitGrid48Full {
    BugPitSplatterGrid(f32 cell, const AIVec *a, const AIVec *b, char clampFlag);
};

BugPitSplatterGrid::BugPitSplatterGrid(f32 cell, const AIVec *a, const AIVec *b, char clampFlag) : BugPitGrid48Full(cell, a, b, clampFlag) {
}

BugPitDensityGrid::BugPitDensityGrid(f32 cell, const AIVec *a, const AIVec *b, char clampFlag) : BugPitGrid32Full(cell, a, b, clampFlag) {
}

struct BugPitCrawly {
    f32 x;
    f32 y;
    f32 z;
    f32 range;
    f32 px;
    f32 pz;
    u8 pad18[2];
    u16 w1a;
    BugPitCrawly *next;
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

static __forceinline i32 BugPitBoxHas(Unk6b15b0 *box, AIVec *p) {
    if (p->x > box->f[0] && p->x < box->f[4] && p->y > box->f[1] && p->y < box->f[5] && p->z > box->f[2] && p->z < box->f[6]) {
        return FUN_006b00e0((BugPitPoly4 *)box->d[0], box->b, (BugPitLerpVec *)p);
    }
    return 0;
}

void BugPitData::InitCreepyCrawlies(struct biospline_s *sp, char *name, struct nugscn_s **scenes, i32 count) {
    cellCount = count;
    aux = ((ChainOwnerB *)g_memPool)->Alloc(count * 12, 1, (i32)SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.cpp", 0x1da);
    for (i32 i = 0; i < cellCount; i++) {
        NuSpecialFind(scenes[i], (struct nuhspecial_s *)((char *)aux + i * 12), name, 0);
    }
    i32 idx = 0;
    failed = 0;
    placed = 0;
    rejected = 0;
    cells = 0;
    Unk6b15b0 *box = &spline;
    if (box) {
        cells = (void **)((ChainOwnerB *)g_memPool)->Alloc(cellCount * 4, 1, (i32)SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.cpp", 0x1f2);
        for (i32 j = 0; j < density->height; j++) {
            AIVec mn;
            AIVec mx;
            mn.z = j * density->cellSize + density->originZ;
            mx.z = (j + 1) * density->cellSize + density->originZ;
            for (i32 k = 0; k < density->width; k++) {
                mn.x = k * density->cellSize + density->originX;
                mx.x = (k + 1) * density->cellSize + density->originX;
                for (i32 m = 0; m < f_fc; m++) {
                    f32 pz = NuRandFloat() * (f32)((mx.z - mn.z) + (f64)0.1f) + mn.z;
                    if (pz < mn.z) {
                        pz = mn.z;
                    }
                    if (pz > mx.z) {
                        pz = mx.z;
                    }
                    f32 px = NuRandFloat() * (f32)((mx.x - mn.x) + (f64)0.1f) + mn.x;
                    if (px < mn.x) {
                        px = mn.x;
                    }
                    if (px > mx.x) {
                        px = mx.x;
                    }
                    AIVec p;
                    p.w = 1.0f;
                    p.x = px;
                    p.y = level;
                    p.z = pz;
                    if (BugPitBoxHas(box, &p)) {
                        BugPitCrawly *c = (BugPitCrawly *)((ChainOwnerB *)g_memPool)->Alloc(0x20, 1, (i32) "CreepyCrawly", 0);
                        if (c) {
                            c->w1a = 0;
                            c->x = px;
                            idx++;
                            c->y = p.y;
                            c->z = pz;
                            c->px = px;
                            c->pz = pz;
                            c->range = 3.4028234e38f;
                            c->next = (BugPitCrawly *)cells[idx - 1];
                            cells[idx - 1] = c;
                            placed++;
                            if (idx >= cellCount) {
                                idx = 0;
                            }
                        } else {
                            failed++;
                        }
                    } else {
                        rejected++;
                    }
                }
            }
        }
        if (failed != 0) {
            AIDebugUnk006a10b0();
        }
    }
}

// Builds the view frustum for a camera: corner points at 1.5 and at the clipped
// far distance, clamped to the two height limits, then the five planes.
void BugPitView::BuildFrustum(BugPitCamData *cam, BugPitFrP *lo, BugPitFrP *hi, BugPitFrustum *out, f32 angle) {
    f32 f = cam->fov * 0.75;
    i32 a = (i32)(f * -10430.3779296875);
    i32 b = (i32)(angle * 182.04444885253906);
    i32 d = b - a;
    f64 s = NuSinApprox(d) * 1.5;
    f32 t = s / NuCosApprox(d);
    f32 x = t / cam->aspect;
    f32 fd = cam->far_dist > 500.0 ? 500.0f : cam->far_dist;
    f32 far_d = fd / 1.5;
    out->near_pts[0].Set(-x, -t, 1.5f);
    out->near_pts[1].Set(-x, t, 1.5f);
    out->near_pts[2].Set(x, t, 1.5f);
    out->near_pts[3].Set(x, -t, 1.5f);
    out->far_pts[0] = out->near_pts[0] * far_d;
    out->far_pts[1] = out->near_pts[1] * far_d;
    BugPitFrP *far_pt = &out->far_pts[2];
    *far_pt = out->near_pts[2] * far_d;
    out->far_pts[3] = out->near_pts[3] * far_d;
    numtx_s m = *(numtx_s *)cam;
    BugPitFrP *pts = out->near_pts;
    for (i32 i = 0; i < 8; i++) {
        NuVecMtxTransform((nuvec_s *)&pts[i], (nuvec_s *)&pts[i], &m);
        BugPitFrP *lim;
        if (i == 1 || i == 2 || i == 5 || i == 6) {
            lim = hi;
            pts[i].y = lim->y > pts[i].y ? lim->y : pts[i].y;
        } else {
            lim = lo;
            pts[i].y = lim->y < pts[i].y ? lim->y : pts[i].y;
        }
    }
    NuPlnEqn((nuplane_s *)&out->planes[0], (nuvec_s *)&out->near_pts[0], (nuvec_s *)&out->far_pts[1], (nuvec_s *)&out->near_pts[1]);
    NuPlnEqn((nuplane_s *)&out->planes[1], (nuvec_s *)&out->near_pts[1], (nuvec_s *)&out->far_pts[2], (nuvec_s *)&out->near_pts[2]);
    NuPlnEqn((nuplane_s *)&out->planes[2], (nuvec_s *)&out->near_pts[2], (nuvec_s *)&out->far_pts[3], (nuvec_s *)&out->near_pts[3]);
    NuPlnEqn((nuplane_s *)&out->planes[3], (nuvec_s *)&out->near_pts[3], (nuvec_s *)&out->far_pts[0], (nuvec_s *)&out->near_pts[0]);
    NuPlnEqn((nuplane_s *)&out->planes[4], (nuvec_s *)&out->near_pts[0], (nuvec_s *)&out->near_pts[1], (nuvec_s *)&out->near_pts[2]);
}

struct Unk006be0e0Proc {
    void *base_script;
    void *script;
    char pad8[0x64 - 8];
    i32 active_ref_count;
};

void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature, char *script_name,
                           char *start_state_name, i32 can_use_default, AISCRIPT *script, AISTATE *start_state);
void FUN_006b9720(BugPitScriptOwner *self, char *owner);

void Unk006be150::FUN_006be150(i32 a, f32 b, f32 c) {
    inner.FUN_006bd8f0(a, b, c);
}

void BugPitData::Init(struct biospline_s *sp, f32 densityCell, f32 splatterCell, char *names, i32 a18, f32 a1c, f32 a20, f32 lvl, f32 a28,
                      f32 a2c, f32 a30, i32 noLevel, struct nugscn_s **scenes, i32 a3c, i32 a40) {
    ready = 0;
    if (sp == 0) {
        return;
    }
    f32 *s = (f32 *)sp;
    level = s[9];
    if (lvl != -1000.0) {
        AIVec origin;
        origin.x = s[8] + 0.0f;
        origin.y = s[9] + 1.0;
        origin.z = 0.0f + s[10];
        AIVec dir;
        dir.x = 0.0f;
        dir.y = -1.0f;
        dir.z = 0.0f;
        BugPitV3 d2 = *(BugPitV3 *)&dir;
        BugPitV3 o2 = *(BugPitV3 *)&origin;
        BugPitV3 r;
        if (NewRayCast(&o2, &d2, 4.0f, 0)) {
            NuVecAdd((nuvec_s *)&r, (nuvec_s *)&o2, (nuvec_s *)&d2);
            level = r.y + lvl;
        }
    }
    v[0] = s[8];
    v[1] = s[9];
    v[2] = s[10];
    v[3] = s[11];
    v[1] = level;
    tolerance = 2.0f;
    spline = *(Unk6b15b0 *)sp;
    f_108 = a28 * a28;
    f_fc = a18;
    f_10c = a2c;
    f_110 = a30;
    f_100 = a1c;
    f_104 = a20;
    density = new BugPitDensityGrid(densityCell, (AIVec *)sp, (AIVec *)(s + 4), 1);
    if (density == 0) {
        return;
    }
    ((BugPitInitObj *)this)->FUN_006bd840(a40);
    splatter = new BugPitSplatterGrid(splatterCell, (AIVec *)sp, (AIVec *)(s + 4), 1);
    if (splatter == 0) {
        return;
    }
    f32 h;
    if (noLevel) {
        h = -1000.0f;
    } else {
        h = lvl;
    }
    ((BugPitInitObj48 *)this)->FUN_006bd6c0(h);
    InitCreepyCrawlies(sp, names, scenes, a3c);
    f_114 = 0;
    ready = 1;
}

int NuStrNICmp(const char *a, const char *b, int n);

// List of BugPitData nodes (head/tail/count at 4/8/0xc) with the node pool
// embedded at 0x1c.
struct BugPitDataList {
    u8 pad0[4];
    BugPitData *head;
    BugPitData *tail;
    i32 count;
    u8 pad10[0x1c - 0x10];

    void SpecialParse(struct biospline_s *spline, void *unused, i32 argc, char **argv, void *&out, void *mtx, struct nugscn_s **scenes,
                      i32 a8);
    void DestroyNode(struct BugPitRawBlock *&blk, BugPitData *&node);
    void SpecialParseOne(struct biospline_s *spline, void *unused, i32 argc, char **argv, void *&out, void *mtx, struct nugscn_s *scene);
};

void BugPitUpdater::FUN_006be420(BugPitDrawOwner **owner) {
    for (int i = 0; i < count; i++) {
        if (NuSpecialExistsFn((nuhspecial_s *)(specials + i * 12))) {
            for (BugPitProcNode *n = lists[i]; n; n = n->next) {
                ((BugPitDrawPos *)n)->DrawAt(specials + i * 12, *owner);
            }
        }
    }
}

void BugPitDataList::SpecialParse(struct biospline_s *spline, void *unused, i32 argc, char **argv, void *&out, void *mtx,
                                  struct nugscn_s **scenes, i32 a8) {
    BugPitData *node =
        (BugPitData *)((ChainOwnerB *)((char *)this + 0x1c))->Alloc(0x120, 1, (i32)SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.cpp", 0x38a);
    out = node;
    node->f_bc = 0.0f;
    node->f_c0 = 1.0f;
    node->next = 0;
    node->f_c4 = 2.0f;
    node->prev = tail;
    if (tail) {
        tail->next = node;
    }
    BugPitData *oldHead = head;
    tail = node;
    if (oldHead == 0) {
        head = node;
    }
    count++;
    node->ready = 0;
    if (g_bugPitParseSkip) {
        return;
    }
    f32 spread = 0.1f;
    f32 scale = 0.75f;
    i32 density = 25;
    char *name = "Roach";
    f32 terrainOffset = -1000.0f;
    i32 flat = 0;
    i32 clip = 0;
    f32 activeDist = 0.0f;
    f32 zMin = -1000.0f;
    f32 zMax = -1000.0f;
    for (i32 i = 0; i < argc; i++) {
        if (NuStrNICmp("Bug=", argv[i], -1) == 0) {
            name = argv[i] + 4;
        } else if (NuStrNICmp("Density=", argv[i], -1) == 0) {
            density = NuAToI(argv[i] + 8);
        } else if (NuStrNICmp("Scale=", argv[i], -1) == 0) {
            scale = NuAToF(argv[i] + 6);
        } else if (NuStrNICmp("SpreadScale=", argv[i], -1) == 0) {
            spread = NuAToF(argv[i] + 12);
        } else if (NuStrNICmp("TerrainOffset=", argv[i], -1) == 0) {
            terrainOffset = NuAToF(argv[i] + 14);
        } else if (NuStrNICmp("TerrainFlat", argv[i], -1) == 0) {
            flat = 1;
        } else if (NuStrNICmp("DistanceClipping", argv[i], -1) == 0) {
            clip = 1;
        } else if (NuStrNICmp("ActiveDist=", argv[i], -1) == 0) {
            activeDist = NuAToF(argv[i] + 11);
        } else if (NuStrNICmp("ActiveZMin=", argv[i], -1) == 0) {
            zMin = NuAToF(argv[i] + 11);
        } else if (NuStrNICmp("ActiveZMax=", argv[i], -1) == 0) {
            zMax = NuAToF(argv[i] + 11);
        }
    }
    node->Init(spline, 1.0f, 0.5f, name, density, scale, spread, terrainOffset, activeDist, zMin, zMax, flat, scenes, a8, clip);
}

struct AIBugPitOwnerC {
    unsigned char pad[0x2c];
    void *data;
    int size;
    unsigned char owned;
    void Release();
};

void AIBugPitOwnerC::Release() {
    if (owned) {
        g_memPool->Free(data, size, 0);
        data = 0;
    }
}

struct AIBugPitOwnerD {
    unsigned char pad[0x2c];
    void *data;
    int size;
    unsigned char owned;
    void Release();
};

void AIBugPitOwnerD::Release() {
    if (owned) {
        g_memPool->Free(data, size, 0);
        data = 0;
    }
}

void BugPitDataList::SpecialParseOne(struct biospline_s *spline, void *unused, i32 argc, char **argv, void *&out, void *mtx,
                                     struct nugscn_s *scene) {
    struct nugscn_s *scenes[1] = {scene};
    SpecialParse(spline, unused, argc, argv, out, mtx, scenes, 1);
}

// Size-bucketed free-list pool (0x20-byte buckets) behind g_memPool.
struct BugPitFreePool {
    i32 total;
    i32 maxSize;
    u8 pad8[4];
    i32 counts[0x93];
    void *lists[0x8b];

    // Free() of one 0x120-byte BugPitData: bucket 8.
    __forceinline void DeleteData(void *p) {
        if (!p) {
            return;
        }
        ((ChainOwnerB *)this)->Unlink((char *)p, 0x120);
        void **head = &lists[8];
        *(void **)p = *head;
        *head = p;
        total++;
        counts[8]++;
    }

    __forceinline void Free(void *p, i32 n) {
        if (!p) {
            return;
        }
        i32 rounded = ((((n - 1) > 0 ? n - 1 : 0) / 32) + 1) * 32;
        i32 bucket = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
        ((ChainOwnerB *)this)->Unlink((char *)p, rounded);
        if (bucket < 0x8b) {
            *(void **)p = lists[bucket];
            lists[bucket] = p;
            total++;
            counts[bucket]++;
        } else {
            i32 r = ((ChainOwnerB *)this)->Fn590ca0((ChainNodeB *)p, rounded);
            if (r > maxSize) {
                maxSize = r;
            }
        }
    }

    // Free() of one 0x60-byte node: bucket 2.
    __forceinline void DeleteNode(void *p) {
        if (!p) {
            return;
        }
        ((ChainOwnerB *)this)->Unlink((char *)p, 0x60);
        void **head = &lists[2];
        *(void **)p = *head;
        *head = p;
        total++;
        counts[2]++;
    }
};

struct Unk006be820Buf {
    void *data;
    int size;
    unsigned char owned;

    __forceinline void Release() {
        if (owned) {
            g_memPool->Free(data, size, 0);
            data = 0;
        }
    }
};

struct Unk006be820 {
    void *next;
    char pad4[0x28];
    Unk006be820Buf buf;
    __declspec(noinline) void *Destroy(unsigned int flags);
};

void *Unk006be820::Destroy(unsigned int flags) {
    buf.Release();
    if (flags & 1) {
        ((BugPitFreePool *)g_memPool)->DeleteNode(this);
    }
    return this;
}

struct Unk006be880 {
    void *next;
    char pad4[0x28];
    Unk006be820Buf buf;
    __declspec(noinline) void *Destroy(unsigned int flags);
};

struct BugPitRawBlock {
    u8 pad0[0x30];
    i32 size;
};

void *Unk006be880::Destroy(unsigned int flags) {
    buf.Release();
    if (flags & 1) {
        ((BugPitFreePool *)g_memPool)->DeleteNode(this);
    }
    return this;
}

void BugPitDataList::DestroyNode(BugPitRawBlock *&blk, BugPitData *&node) {
    GMemPool *saved = g_memPool;
    BugPitFreePool *pool = (BugPitFreePool *)((char *)this + 0x1c);
    g_memPool = (GMemPool *)pool;
    BugPitData *n = node;
    if (node) {
        if (n->next) {
            n->next->prev = n->prev;
        } else {
            tail = n->prev;
        }
        if (n->prev) {
            n->prev->next = n->next;
        } else {
            head = n->next;
        }
        n->next = 0;
        n->prev = 0;
        count--;
        if (n->splatter) {
            ((Unk006be820 *)n->splatter)->Destroy(1);
        }
        if (n->density) {
            ((Unk006be880 *)n->density)->Destroy(1);
        }
        for (i32 i = 0; i < n->cellCount; i++) {
            char *c = (char *)n->cells[i];
            if (c) {
                do {
                    char *nxt = *(char **)(c + 0x1c);
                    ((BugPitFreePool *)g_memPool)->Free(c, 0x20);
                    c = nxt;
                } while (c);
            }
            n->cells[i] = 0;
        }
        i32 cnt = n->cellCount;
        pool->Free(n->cells, cnt * 4);
        pool->Free(n->aux, cnt * 12);
        pool->DeleteData(node);
        node = 0;
    }
    if (blk) {
        pool->Free(blk, blk->size);
        blk = 0;
        ((ChainOwnerB *)pool)->Fn591f90(0);
    }
    g_memPool = saved;
}

extern i32 g_unk01094104;

f32 Unk_VecDist_00969a70(f32 *a, f32 *b) {
    AiVecXZ d;
    NuVecSubInline(&d.x, a, b);
    f32 squared = NuVecMagSqrInline(&d.x);
    return NuFsqrt(squared);
}

// keyword "STATE" in table 0x00ed2628
void xState(NUFPAR *parser) {
    VARIPTR *buf;
    VARIPTR *buf_end;
    AISTATE *state;
    char *name;

    if (load_aiscript == NULL || NuFParGetWord(parser) == 0) {
        return;
    }

    buf_end = load_endbuff;
    buf = load_buff;
    state = (AISTATE *)AIScriptBufferAlloc(buf, buf_end, sizeof(AISTATE));
    g_unk00ad44fc = state;
    g_unk010940e8 = (NULISTHDR *)&state->ref_scripts;
    if (state == NULL) {
        return;
    }
    memset(state, 0, sizeof(AISTATE));
    name = AIScriptCopyString(parser->word_buf, buf, buf_end);
    g_unk00ad44fc->name = name;
    if (NuStrICmp(name, "Base") == 0) {
        NuListInsert(&load_aiscript->states, &g_unk00ad44fc->list_node);
    } else {
        NuListAppend(&load_aiscript->states, &g_unk00ad44fc->list_node);
    }

    NuFParPushCom(parser, g_unk0099dcb8);
    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        load_conditionshdr = &g_unk00ad44fc->conditions;
        load_actionshdr = &g_unk00ad44fc->actions;
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    g_unk010940e8 = NULL;
    g_unk00ad44fc = NULL;
    load_conditionshdr = NULL;
    load_actionshdr = NULL;
}

// keyword "PARAM" in table 0x00ed2628
void xParam(NUFPAR *parser) {
    if (load_aiscript == NULL) {
        return;
    }
    u32 param_idx = NuFParGetInt(parser);
    if (param_idx > 3) {
        return;
    }
    if (NuFParGetWord(parser) == 0) {
        return;
    }
    load_aiscript->params[param_idx].name = AIScriptCopyString(parser->word_buf, load_buff, load_endbuff);
    load_aiscript->params[param_idx].default_val = NuFParGetFloat(parser);
}

// keyword "CONST" in table 0x00ed2628
void xConst(NUFPAR *parser) {
    if (NuStrLen(parser->word_buf) >= 31) {
        AIDebugUnk006a10a0(parser->word_buf);
    }
    NuFParGetWord(parser);
    NuStrNCpy(aiscript_const[aiscript_const_curr].name, parser->word_buf, 0x20);
    aiscript_const[aiscript_const_curr].default_val = NuFParGetFloat(parser);
    aiscript_const_curr++;
}

f32 Condition_OnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x166 bit 0: on path.
    if (packet != NULL) {
        if (((u8 *)sys)[4] == 0) {
            return 1.0f;
        }
        if (((u8 *)packet)[0x166] & 1) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_PlayerOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    // 0x1698: player 1; its +4 is its AI packet.
    if (((u8 *)sys)[4] == 0 && packet != NULL && *(u8 **)((u8 *)sys + 0x1720) != NULL) {
        return 1.0f;
    }
    u8 *player_1 = *(u8 **)((u8 *)sys + 0x1720);
    if (player_1 != NULL && ((*(u8 **)(player_1 + 0xc))[0x166] & 1)) {
        return 1.0f;
    }
    return 0.0f;
}

f32 Condition_OpponentOnPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL && packet->opponent != NULL) {
        u8 *ai = (u8 *)packet->opponent->ai;
        if (ai != NULL && (ai[0x166] & 1)) {
            return 1.0f;
        }
    }
    return 0.0f;
}

f32 Condition_TimeOffPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet != NULL) {
        return *(f32 *)((u8 *)packet + 0x228);
    }
    return 0.0f;
}

f32 Condition_OpponentOnSamePath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str, void *argument) {
    if (packet == NULL || packet->opponent == NULL || packet->path_info.path == NULL) {
        return 0.0f;
    }
    APIOBJECT_s *opponent = packet->opponent;
    if (opponent->ai != NULL && packet->path_info.path == ((AIPACKET_s *)opponent->ai)->path_info.path) {
        return 1.0f;
    }
    return 0.0f;
}

i32 Action_SetState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0 && argc != 0) {
        process->next_state = (AISTATE *)AIStateFind(args[0], (AISCRIPT_s *)process->script);
        process->unknown_flag_4 = 0;
        for (i32 i = 1; i < argc; i++) {
            if (NuStrICmp(args[i], "KeepBlockedMessages") == 0) {
                process->unknown_flag_4 = 1;
            }
        }
        if (process->next_state == NULL) {
            if (g_unk01094104 == 1) {
                AIDebugUnk006a10b0(args[0], process->script->name, process->state->name);
            } else {
                AIDebugUnk006a10a0(args[0], process->script->name, process->state->name);
            }
        }
    }
    return 0;
}

i32 Action_SetCircleDirection(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                              f32 time) {
    if (packet == NULL || packet->owner == NULL) {
        return 1;
    }
    if (first_time != 0 && param_count != 0) {
        for (i32 i = 0; i < param_count; i++) {
            if (NuStrICmp(params[i], "Clockwise") == 0) {
                packet->circle_clockwise = 1;
            } else if (NuStrICmp(params[i], "AntiClockwise") == 0) {
                packet->circle_clockwise = 0;
            } else if (NuStrICmp(params[i], "Reverse") == 0) {
                packet->circle_clockwise = !packet->circle_clockwise;
            } else if (NuStrICmp(params[i], "Random") == 0) {
                if (NuRandFloat() > 0.5f) {
                    packet->circle_clockwise = 1;
                } else {
                    packet->circle_clockwise = 0;
                }
            }
        }
    }
    return 1;
}

i32 Action_SetReturnToState(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    AISTATE *state = NULL;
    if (flags == 0 || process == NULL) {
        return 1;
    }
    if (process->state != NULL) {
        state = process->state;
    }
    for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "state");
        if (value != NULL) {
            state = (AISTATE *)AIStateFind(value + 6, (AISCRIPT_s *)process->script);
            if (state == NULL) {
                if (g_unk01094104 == 0) {
                    AIDebugUnk006a10a0(args[0], process->script->name, process->state->name);
                } else {
                    AIDebugUnk006a10b0(args[0], process->script->name, process->state->name);
                }
            }
        }
    }
    process->return_to_state = state;
    return 1;
}

i32 FUN_00978270(AISYS_s *sys, char *name) {
    char buf[0x40];
    AISCRIPT *script;
    AISCRIPT *other;
    char *p;

    if (name != NULL) {
        NuStrCpy(buf, name);
        p = NuStrIStr(buf, ".scp");
        if (p != NULL) {
            *p = 0;
        }
        if (sys != NULL) {
            script = (AISCRIPT *)NuListGetHead(&sys->scripts);
            while (script != NULL) {
                if (NuStrICmp(buf, script->name) == 0) {
                    NuListRemove(&sys->scripts, &script->list_node);
                    return 1;
                }
                script = (AISCRIPT *)NuListGetNext(&sys->scripts, &script->list_node);
            }
        }
        script = (AISCRIPT *)NuListGetHead(&global_aiscripts);
        while (script != NULL) {
            if (NuStrICmp(buf, script->name) == 0) {
                *(u16 *)((u8 *)script + 0xc) = 1;
                NuListRemove(&global_aiscripts, &script->list_node);
                other = (AISCRIPT *)NuListGetHead(&global_aiscripts2);
                while (other != NULL) {
                    if (NuStrICmp(other->name, buf) == 0) {
                        return 0;
                    }
                    other = (AISCRIPT *)NuListGetNext(&global_aiscripts2, &other->list_node);
                }
                NuListAppend(&global_aiscripts2, &script->list_node);
                return 0;
            }
            script = (AISCRIPT *)NuListGetNext(&global_aiscripts, &script->list_node);
        }
    }
    return 1;
}

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

void FUN_00979c80(AISYS_s *system, i32 object_count, APIOBJECT_s **objects, i32 *unused) {
    AIANTINODE *active[192];
    i32 count;
    i32 index;
    i32 obstacle;
    AIANTINODE *antinode;
    APIOBJECT_s *object;
    NUVEC difference;
    f32 radius;
    if (system != NULL) {
        count = 0;
        antinode = system->antinodes;
        for (index = 0; index < system->antinode_count && count < 192; ++index, ++antinode) {
            if (antinode->enabled && (!antinode->has_special || NuSpecialGetVisibilityFn(&antinode->special_handle))) {
                active[count++] = antinode;
            }
        }
        antinode = dynamic_antinodes;
        for (index = 0; index < 64 && count < 192; ++index, ++antinode) {
            if (antinode->enabled && (!antinode->has_special || NuSpecialGetVisibilityFn(&antinode->special_handle))) {
                active[count++] = antinode;
            }
        }
        if (count != 0) {
            for (index = 0; index < object_count; ++index) {
                object = objects[index];
                {
                    u32 flags = object->flags;
                    if (flags & 0x20000) {
                        continue;
                    }
                    if (flags & 0x80) {
                        continue;
                    }
                }
                for (obstacle = 0; obstacle < count; ++obstacle) {
                    antinode = active[obstacle];
                    if (NuSpecialExistsFn(&object->collision_special) &&
                        NuSpecialCompare(&object->collision_special, &antinode->special_handle)) {
                        continue;
                    }
                    if (((u64)1 << object->object_id) & antinode->object_mask) {
                        continue;
                    }
                    radius = object->ai->mover_height + antinode->radius;
                    difference.x = object->ai->movement_position.x - antinode->position.x;
                    if (difference.x > radius || difference.x < -radius) {
                        continue;
                    }
                    difference.z = object->ai->movement_position.z - antinode->position.z;
                    if (difference.z > radius || difference.z < -radius || object->collision_min.y > antinode->max_y) {
                        continue;
                    }
                    if (!(antinode->min_y > object->collision_max.y)) {
                        checkantinodefns[antinode->type](object, antinode, &difference, radius);
                    }
                }
            }
        }
    }
    AIAntinodeCullSingleFrame();
}

void FUN_0097a3b0(AISYS_s *system, i32 object_count, APIOBJECT_s **objects, i32 *immovable, f32 delta_time) {
    i32 index;
    i32 first_index;
    i32 second_index;
    i32 first_fixed;
    i32 second_fixed;
    APIOBJECT_s *first;
    APIOBJECT_s *second;
    NUVEC difference;
    f32 radius;
    f32 distance;
    f32 overlap;

    for (index = 0; index < object_count; ++index) {
        first = objects[index];
        first->ai->antinode_timer -= delta_time;
        if (first->ai->antinode_timer < 0.0f) {
            first->ai->antinode_timer = 0.0f;
        }
    }
    for (first_index = 0; first_index < object_count - 1; ++first_index) {
        first = objects[first_index];
        for (second_index = first_index + 1; second_index < object_count; ++second_index) {
            second = objects[second_index];
            radius = first->ai->mover_height + second->ai->mover_height;
            difference.x = first->ai->movement_position.x - second->ai->movement_position.x;
            if (difference.x > radius || difference.x < -radius) {
                continue;
            }
            difference.z = first->ai->movement_position.z - second->ai->movement_position.z;
            if (difference.z > radius || difference.z < -radius) {
                continue;
            }
            if (first->collision_min.y > second->collision_max.y || second->collision_min.y > first->collision_max.y) {
                continue;
            }
            if (first->collision_link == second || second->collision_link == first) {
                continue;
            }
            if (immovable != NULL) {
                first_fixed = immovable[first_index];
                second_fixed = immovable[second_index];
            } else {
                first_fixed = 0;
                second_fixed = 0;
            }
            if (first->ai->dont_avoid_character == second) {
                first_fixed = 1;
            }
            if (second->ai->dont_avoid_character == first) {
                second_fixed = 1;
            }
            if (first->flags & 0x80) {
                first_fixed = 1;
            }
            if (second->flags & 0x80) {
                second_fixed = 1;
            }
            if (second->collision_priority < first->collision_priority) {
                first_fixed = 1;
            } else if (second->collision_priority > first->collision_priority) {
                second_fixed = 1;
            } else {
                continue;
            }
            if (first_fixed && second_fixed) {
                continue;
            }
            distance = NuFsqrt(difference.x * difference.x + difference.z * difference.z);
            if (!(distance < radius)) {
                continue;
            }
            difference.y = 0.0f;
            overlap = radius - distance;
            if (first_fixed) {
                if (first->collision_priority > second->resolved_collision_priority) {
                    NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
                    NuVecSub(&second->ai->movement_position, &second->ai->movement_position, &difference);
                    second->resolved_collision_priority = first->collision_priority;
                }
            } else if (second_fixed) {
                if (second->collision_priority > first->resolved_collision_priority) {
                    NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
                    NuVecAdd(&first->ai->movement_position, &first->ai->movement_position, &difference);
                    first->resolved_collision_priority = second->collision_priority;
                }
            } else {
                AIDebugUnk006a10a0();
                NuVecScale(&difference, &difference, NuFdiv(overlap, distance));
                NuVecSub(&second->ai->movement_position, &second->ai->movement_position, &difference);
            }
            if (first->ai->antinode_timer > g_unk0099e29c && second->ai->antinode_timer > g_unk0099e29c) {
                if (first->ai->antinode_timer > second->ai->antinode_timer) {
                    second->ai->antinode_timer = first->ai->antinode_timer;
                    second->ai->antinode_clockwise = first->ai->antinode_clockwise;
                } else {
                    first->ai->antinode_timer = second->ai->antinode_timer;
                    first->ai->antinode_clockwise = second->ai->antinode_clockwise;
                }
            } else if (second->ai->antinode_timer > g_unk0099e29c) {
                first->ai->antinode_timer = second->ai->antinode_timer;
                first->ai->antinode_clockwise = second->ai->antinode_clockwise;
            } else if (first->ai->antinode_timer > 0.0f) {
                second->ai->antinode_timer = first->ai->antinode_timer;
                second->ai->antinode_clockwise = first->ai->antinode_clockwise;
            }
            if ((first->motion_flags ^ second->motion_flags) & 1) {
                first->ai->flags |= 0x4000;
                second->ai->flags |= 0x4000;
            }
        }
    }
    FUN_00979c80(system, object_count, objects, immovable);
}

int FUN_006ac760(void *list, Unk6ac760Ent *ent);

i32 FUN_006acb00(Unk6acb00Hdr *list, int *target, Unk6acb00Ctx *ctx);

void FUN_006ad700(AIPACKET_s *packet, APIOBJECT_s *object, i32 node_index, char force);

void AISysReturnRoute(AIReturnRoute *route, char *name) {
    char buffer[0x80];
    i32 i;

    if (name == 0) {
        name = "Creature";
    }
    if (route->count != 0) {
        sprintf(buffer, "Route (%s) - %i", name, route->ids[0]);
    } else {
        sprintf(buffer, "No Path (%s)", name);
    }
    for (i = 1; i < route->count; i++) {
        sprintf(buffer, "%s, %i", buffer, route->ids[i]);
    }
}

// Closest-segment search on a spline: returns segment index + parameter along
// the segment, or -10000 when no segment qualifies.
f32 FUN_00980f40(BioSpline *s, AIVec *p, i32 a) {
    f32 t[100];
    f32 u[100];
    __declspec(align(16)) BioVec4 d;
    f32 best_t = 0.0f;
    i32 n = s->count - 1;
    if (n > 100) {
        AIDebugUnk006a10a0(s->name);
    }
    for (i32 i = 0; i < n; i++) {
        BioVec3Sub(d, *(BioVec4 *)p, s->points[i]);
        f32 dot = BioVec3Dot(s->dirs[i], d);
        t[i] = (dot / s->length_sq[i]);
        f32 c = -s->dirs[i].x * d.z + s->dirs[i].z * d.x;
        c = NuFabs(c);
        f32 len = s->length[i];
        u[i] = c;
        u[i] /= len;
    }
    f32 best = 100.0f;
    i32 idx = -1;
    for (i32 i = 0; i < n; i++) {
        if (u[i] < best && t[i] >= 0.0f && t[i] <= 1.0f) {
            best = u[i];
            idx = i;
            best_t = t[i];
        }
    }
    // Past the end of one segment and before the start of the next: the corner
    // between them is the closest point.
    i32 prev = n - 1;
    for (i32 i = 0; i < n; prev = i++) {
        if (t[prev] > 1.0f && t[i] < 0.0f) {
            BioVec3Sub(d, *(BioVec4 *)p, s->points[i]);
            // Exact, but this spelling is a guess: x as a double orders the loads
            // here and one address in the first loop.
            f64 x = d.x;
            f32 y = d.y;
            f32 z = d.z;
            f32 len = NuFsqrt(x * x + y * y + z * z);

            if (len < best) {
                best = len;
                idx = i;
                best_t = 0.0f;
            }
        }
    }
    if (idx != -1) {
        f32 r = idx + best_t;
        return r;
    }
    return -10000.0f;
}

i32 FUN_009815c0(BugPitPoly4 *v, i32 n, BugPitLerpVec *p) {
    f32 px = p->x;
    f32 pz = p->z;
    i32 c = 0;
    i32 cnt = n - 1;
    if (cnt > 0) {
        i32 i = cnt;
        do {
            if ((v[0].x < px && v[1].x >= px) || (v[0].x > px && v[1].x <= px)) {
                if (v[0].z >= pz && v[1].z >= pz) {
                    c++;
                } else if (v[0].z >= pz || v[1].z >= pz) {
                    f32 a = px - v[0].x;
                    f32 b = v[1].x - v[0].x;
                    f32 t;
                    if (a != 0.0f && b != 0.0f) {
                        t = a / b;
                    } else {
                        t = 0.0f;
                    }
                    f32 z = (v[1].z - v[0].z) * t + v[0].z;
                    if (z >= pz) {
                        c++;
                    }
                }
            }
            v++;
        } while (--i != 0);
    }
    return c & 1;
}

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

__declspec(align(16)) struct BugPitDrawMtx;

f32 FUN_00980f40(BioSpline *s, AIVec *p, i32 a);

i32 FUN_00978270(AISYS_s *sys, char *name);

extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

unsigned int FUN_006af1a0(const char *s);

extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

NULISTLNK *FUN_009808a0(char *self, const char *name, int unused) {
    NULISTLNK *result = 0;
    if (self != 0) {
        result = (NULISTLNK *)unused;
        if (result == 0) {
            if (name != 0) {
                unsigned int hash = FUN_006af1a0(name);
                NULISTLNK *n = NuListGetHead((NULISTHDR *)(self + 0x10));
                while (n != 0) {
                    if (hash == *(unsigned int *)((char *)n + 0x28)) {
                        return n;
                    }
                    n = NuListGetNext((NULISTHDR *)(self + 0x10), n);
                }
            }
            NULISTLNK *node = NuListGetHead((NULISTHDR *)(self + 8));
            if (node != 0) {
                NuListRemove((NULISTHDR *)(self + 8), node);
                NuListAppend((NULISTHDR *)(self + 0x10), node);
                NuStrNCpy((char *)node + 8, name, 0x20);
                *(unsigned int *)((char *)node + 0x28) = FUN_006af1a0(name);
            }
            return node;
        }
    }
    return result;
}

struct Unklb1x005890d0 {
    i32 FUN_00966570(i32 count);
};

i32 Unklb1x005890d0::FUN_00966570(i32 count) {
    return (count - 1 > 0 ? count - 1 : 0) / 4;
}
