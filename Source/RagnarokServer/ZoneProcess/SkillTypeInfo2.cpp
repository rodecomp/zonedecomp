// CSkillTypeInfo2: the skills whose data comes from the skill script (SkillSpecial.sc), by token type; Odin's power,
// the map move skills and the third job skills' messages. From the base build (SkillTypeInfo2.obj), in its order.
#include "SkillTypeInfo2.h"
#include "STRUCT_SK_INTVALUE.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "NCriticalErrorLog.h"
#include "Skills/SK_ALL_MAPMOVE.h"
#include "Skills/SK_ALL_ODINS_RECALL.h"
#include "Skills/SK_ALL_ODINS_POWER.h"
#include "Skills/CSkillTypeInfo_ThirdJob_Attack.h"
#include "Skills/CSkillTypeInfo_ThirdJob_Ground.h"
#include "Skills/CSkillTypeInfo_ThirdJob_Operate.h"

#include "StlWipe.h"
#include "SkillTypeInfo2Asb7.inl"

// OFFSET: 0x0071C442
// FUNCTION: fn_19989
int CSkillTypeInfo2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		switch (m_type)
		{
		case SKILLTYPE_TOCHARACTER:
		case SKILLTYPE_TOME:
		case SKILLTYPE_TOALL:
		{
			MSG_TYPE4_FIVEDWORD data;
			data.data1 = 100;
			data.data2 = 100;
			data.data3 = 1;
			data.data4 = par3;
			data.data5 = skLevel;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data,
				MSGpar::CVar());
			break;
		}
		case SKILLTYPE_TOGROUND:
		{
			MSG_TYPE5_SIXDWORD data;
			data.data1 = ((__int64*)par3)[0];
			data.data2 = ((__int64*)par3)[1];
			data.data3 = 1;
			data.data4 = 0;
			data.data5 = targetID;
			data.data6 = skLevel;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data,
				MSGpar::CVar());
			break;
		}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00652C98
// FUNCTION: fn_14381
int SK_ALL_MAPMOVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_14381
int SK_ALL_ODINS_RECALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID,
	int par3, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_12387
int SK_ALL_ODINS_POWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID,
	int par3, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00665FC0
// FUNCTION: fn_15211
int CSkillTypeInfo_ThirdJob_Attack::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0046C826
// FUNCTION: fn_03159
int CSkillTypeInfo_ThirdJob_Ground::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0046C756
// FUNCTION: fn_03157
int CSkillTypeInfo_ThirdJob_Operate::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
