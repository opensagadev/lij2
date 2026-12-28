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
typedef void (*CHECK_ANTINODE_FN)(APIOBJECT_s *, AIANTINODE *, NUVEC *, f32);

i32 Action_FollowPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed);

i32 Action_MoveAwayFromPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                              i32 first_time, f32 elapsed);

i32 Action_MoveAwayFromPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed);

extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS *processor, char *param);

struct AISYS_s;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
struct nuvec_s;
extern "C" {
    i32 EdFileReadInt(void);
    char EdFileReadChar(void);
    u8 EdFileReadUnsignedChar(void);
    i16 EdFileReadShort(void);
    f32 EdFileReadFloat(void);
    void EdFileRead(void *buffer, i32 length);
    void EdFileMovePointer(i32 length);
}

i32 RowMoveWander(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);

i32 RowMoveTowards(AIGROUP_s *group, AIROW_s *row, AIROW_s *previous, APIOBJECT_s *leader);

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

struct nuvec_s;
struct nuvec_s;
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
#undef BE0L

#undef BE0N

#undef BE0HEAD

#undef BEND

#undef BEEO

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
struct AISYS_s;
extern "C" {
    void NuListAppend(NULISTHDR *list, NULISTLNK *node);
}

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileMovePointer(i32 length);
static __forceinline void AIMoveInstructionFull(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info,
                                                i32 mode, f32 movement_parameter);

void AIFormationFollow(AIPACKET_s *packet);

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

// 0x1698/0x169c: sys->player_1/player_2
#define PLAYER(sys, n) (((APIOBJECT_s **)((u8 *)(sys) + 0x1698))[n])

// A player's `ai` is read as its packet here.
#define PLAYER_AI(sys, n) ((AIPACKET_s *)PLAYER(sys, n)->ai)

i32 Action_MoveAwayFromPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                              i32 first_time, f32 elapsed) {
    i32 i;

    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[i], "face") == 0) {
                processor->action_data_1 = 1;
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
    }
    if (PLAYER(sys, 0) != NULL) {
        AIMoveInstructionInline(packet, &PLAYER_AI(sys, 0)->last_path_position, PLAYER_AI(sys, 0)->mover_height,
                                (AIPATHINFO *)&PLAYER_AI(sys, 0)->path_info.path, 2, packet->movement_instruction_parameter);
        if (processor->action_data_1 != 0) {
            packet->movement_look_target = &PLAYER(sys, 0)->position;
        }
    }
    return 0;
}

i32 Action_MoveAwayFromPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                               i32 first_time, f32 elapsed) {
    i32 i;

    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (i = 0; i < param_count; i++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[i], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(params[i], "face") == 0) {
                processor->action_data_1 = 1;
            } else {
                packet->movement_instruction_parameter = AIParamToFloatEx(packet, processor, params[i]);
            }
        }
    }
    if (PLAYER(sys, 1) != NULL) {
        AIMoveInstructionInline(packet, &PLAYER_AI(sys, 1)->last_path_position, PLAYER_AI(sys, 1)->mover_height,
                                (AIPATHINFO *)&PLAYER_AI(sys, 1)->path_info.path, 2, packet->movement_instruction_parameter);
        if (processor->action_data_1 != 0) {
            packet->movement_look_target = &PLAYER(sys, 1)->position;
        }
    }
    return 0;
}

// Batman's path cursor is a dword longer, so the timer sits at +0xa0.
#define GTO_TIMER(p) (*(f32 *)((u8 *)(p) + 0xa0))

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

i32 Action_FollowPath(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 elapsed) {
    f32 completion_time = 0.0f;
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    i32 index;
    char *value;
    f64 first_term;
    f32 random;

    if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
        return 1;
    }
    if (packet->path_info.path == NULL || packet->path_info.connection == NULL) {
        return 0;
    }
    if (first_time != 0) {
        *(void **)((u8 *)packet + 0x18c) = NULL;
        for (index = 0; index < param_count; ++index) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                continue;
            }
            value = NuStrIStr(params[index], "mintime");
            if (value != NULL) {
                min_time = AIParamToFloatEx(packet, processor, value + 8);
                continue;
            }
            value = NuStrIStr(params[index], "maxtime");
            if (value != NULL) {
                max_time = AIParamToFloatEx(packet, processor, value + 8);
                continue;
            }
            GTO_TIMER(processor) = AIParamToFloatEx(packet, processor, params[index]);
        }
        if (max_time > min_time) {
            first_term = (1.0 - NuRandFloat()) * min_time;
            random = NuRandFloat();
            GTO_TIMER(processor) = (f32)(random * max_time + first_term);
        }
    }
    AIMoveInstructionFull(packet, NULL, 0.0f, NULL, 4, packet->movement_instruction_parameter);
    if (GTO_TIMER(processor) > completion_time) {
        GTO_TIMER(processor) -= elapsed;
        return GTO_TIMER(processor) <= completion_time;
    }
    return 0;
}
