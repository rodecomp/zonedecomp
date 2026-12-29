// The number of one hunt of a quest: the base build has an int, questID * 100000 + index; ASB7 has 64 bits, the quest
// ID in the low half and the hunt's place + 1 in the lowest byte of the high half (0x6be941). Macros, so the older
// builds' code stays as it was. Names ours.
#pragma once
#include "AegisBuilds.h"

#define QUEST_HUNT_IDENT __int64
#define QUEST_HUNT_IDENT_U __int64

__int64 MakeQuestHuntIdent(unsigned long questID, int index);  // 0x6be941 (PCQuestEvent.cpp)
