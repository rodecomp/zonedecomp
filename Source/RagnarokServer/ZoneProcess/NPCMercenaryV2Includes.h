// NPCMercenaryV2Includes.h: the includes of NPCMercenaryV2.cpp.
#pragma once
#include "PC.h"
#include "NPCMercenaryV2.h"
#include "MercenarySkillMgr.h"
#include "CharacterMgr.h"
#include "SkillID.h"
#include "../../common/packet.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneEnums.h"
#include "SKILLATTACK_MSG.h"
namespace SkillStuff
{
const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos,
	int in_Range);  // PC.cpp
}
