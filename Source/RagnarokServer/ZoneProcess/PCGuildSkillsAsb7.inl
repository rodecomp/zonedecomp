#include "PCGuildSkills.h"

// OFFSET: 0x0049BDB4
// FUNCTION: fn_04225
void CPC::OPSkillToGuild2(int SKID, int target, int par, MSGpar::CVar)
{
	if (m_mapRes == NULL)
		return;
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
	if (info == NULL)
	{
		SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL);
		return;
	}
	CCharacter* targetActor = CCharacterMgr::GetObj()->FastFindCharacter(target);
	const MSG_TYPE_SKILLDATA& data = *(MSG_TYPE_SKILLDATA*)par;
	const std::pair<bool, int> condition = info->IsSpellConditionGratify2nd(this, targetActor,
		data.skLevel, data.spCost);
	if (!condition.first)
	{
		SkillUseAck((unsigned short)data.SKID, 0, false, condition.second);
		return;
	}
	switch (SKID)
	{
	case SKID_GD_CHARGESHOUT_FLAG:
		GD_CHARGESHOUT_FLAG(this, data);
		break;
	case SKID_GD_CHARGESHOUT_BEATING:
		GD_CHARGESHOUT_BEATING(this, data);
		break;
	case SKID_GD_EMERGENCY_MOVE:
		GD_EMERGENCY_MOVE(this, data);
		break;
	}
}
