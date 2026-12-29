// SkillTypeInfo1st_Merchant.obj: the Merchant's cart decoration skill (base build PDB). The cart types' number arrays
// come from the skill script (token 10009), four bytes per type.

#include "PC.h"
#include "SkillTypeInfo2.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "Character.h"
#include "ZoneEnums.h"
#include "Skills/SK_MC_CARTDECORATE.h"

// OFFSET: 0x00659393
// FUNCTION: fn_14567
int SK_MC_CARTDECORATE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	int value = 0;
	ch->GetParameterValue(VAR_ISCARTON, value);
	if (value == 0)
	{
		result = 57;
		return 0;
	}
	if (((CPC*)ch)->m_pcSkill.GetSkillLevel(SKID_MC_PUSHCART, 1) < 1)
	{
		result = 16;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0065924C
// FUNCTION: fn_14566
std::vector<unsigned char> SK_MC_CARTDECORATE::GetSelectCartArray(int in_Type) const
{
	static STRUCT_SK_INTVALUE* TypeArrayTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	std::vector<unsigned char> array;
	if (in_Type >= 1 && in_Type <= 10)
	{
		unsigned int value = (TypeArrayTbl)->value.GetValue(in_Type - 1);
		unsigned char first = (unsigned char)(value >> 24);
		unsigned char second = (unsigned char)(value >> 16);
		unsigned char third = (unsigned char)(value >> 8);
		unsigned char fourth = (unsigned char)value;
		if (first)
			array.push_back(first);
		if (second)
			array.push_back(second);
		if (third)
			array.push_back(third);
		if (fourth)
			array.push_back(fourth);
		return std::move(array);
	}
	return std::move(array);
}

// FOLDED: fn_03157
int SK_MC_CARTDECORATE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}
