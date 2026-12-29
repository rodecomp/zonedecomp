// PC1st_Magician.obj: the first job Magician's skills of the player (base build PDB).
#include "PC.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ZoneEnums.h"
#include <mmsystem.h>

// OFFSET: 0x004A41CB
// FUNCTION: fn_04456
void MG_THUNDERSTORM(CActor* in_cpCaster, int in_xPos, int in_yPos, int in_SKLevel, int in_SPCost)
{
	static CSkillTypeInfo* cpSK_MG_THUNDERSTORM = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MG_THUNDERSTORM);

	in_cpCaster->UpdateParameterValue(VAR_SP, -in_SPCost);
	int range = cpSK_MG_THUNDERSTORM->GetGNDRange(in_SKLevel);
	if (in_cpCaster->GetType() != PC_TYPE && in_SKLevel == 10)
		range = 3;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CCharacterMgr::GetObj()->CreateSkill2(groupID, in_xPos, in_yPos, in_cpCaster->GetMapRes(), 0x86,
		in_cpCaster->GetAccountID(), timeGetTime() + 200, (short)in_SKLevel, SKID_MG_THUNDERSTORM, 1, 0, 0, (char)range);
}
