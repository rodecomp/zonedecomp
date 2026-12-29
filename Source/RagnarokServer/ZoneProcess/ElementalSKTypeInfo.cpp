// ElementalSKTypeInfo.obj: the elemental skills' value tables, each read once through the skill's own information
// (LTCG folds `this` to the caller's static cpSK_X) (base build PDB).

#include "SkillTypeInfo2.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_EL_WATER_BARRIER.h"
#include "Skills/SK_EL_ZEPHYR.h"
#include "Skills/SK_EL_POWER_OF_GAIA.h"
#include "Skills/SK_EL_PYROTECHNIC.h"
#include "Skills/SK_EL_HEATER.h"
#include "Skills/SK_EL_TROPIC.h"
#include "Skills/SK_EL_AQUAPLAY.h"
#include "Skills/SK_EL_COOLER.h"
#include "Skills/SK_EL_CHILLY_AIR.h"
#include "Skills/SK_EL_GUST.h"
#include "Skills/SK_EL_BLAST.h"
#include "Skills/SK_EL_WILD_STORM.h"
#include "Skills/SK_EL_PETROLOGY.h"
#include "Skills/SK_EL_CURSED_SOIL.h"
#include "Skills/SK_EL_UPHEAVAL.h"
#include "Skills/SK_EL_CIRCLE_OF_FIRE.h"
#include "Skills/SK_EL_FIRE_CLOAK.h"
#include "Skills/SK_EL_WATER_SCREEN.h"
#include "Skills/SK_EL_WATER_DROP.h"
#include "Skills/SK_EL_WIND_STEP.h"
#include "Skills/SK_EL_WIND_CURTAIN.h"
#include "Skills/SK_EL_SOLID_SKIN.h"
#include "Skills/SK_EL_STONE_SHIELD.h"
#include "Skills/SK_EL_STONE_RAIN.h"
#include "Skills/SK_EL_ROCK_CRUSHER.h"
#include "Skills/SK_EL_STONE_HAMMER.h"
#include "Skills/SK_EL_TYPOON_MIS.h"
#include "Skills/SK_EL_HURRICANE.h"
#include "Skills/SK_EL_WIND_SLASH.h"
#include "Skills/SK_EL_TIDAL_WEAPON.h"
#include "Skills/SK_EL_WATER_SCREW.h"
#include "Skills/SK_EL_ICE_NEEDLE.h"
#include "Skills/SK_EL_FIRE_WAVE.h"
#include "Skills/SK_EL_FIRE_BOMB.h"
#include "Skills/SK_EL_FIRE_ARROW.h"
#include "Skills/SK_WM_SEVERE_RAINSTORM_MELEE.h"
#include "Skills/SK_WM_REVERBERATION_MAGIC.h"
#include "Skills/SK_WM_REVERBERATION_MELEE.h"
#include "Skills/SK_GN_SLINGITEM_RANGEMELEEATK.h"


// OFFSET: 0x005818B8
// FUNCTION: fn_08091
int SK_EL_WATER_BARRIER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_WATER_BARRIER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_03031
void SK_EL_WATER_BARRIER::Init()
{
	m_GNDRange = 1;
}

// OFFSET: 0x00581934
// FUNCTION: fn_08092
int SK_EL_ZEPHYR::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_ZEPHYR::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_03031
void SK_EL_ZEPHYR::Init()
{
	m_GNDRange = 1;
}

// OFFSET: 0x00581364
// FUNCTION: fn_08080
int SK_EL_POWER_OF_GAIA::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_POWER_OF_GAIA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00468B73
// FUNCTION: fn_03031
void SK_EL_POWER_OF_GAIA::Init()
{
	m_GNDRange = 1;
}

// OFFSET: 0x005813E0
// FUNCTION: fn_08081
int SK_EL_PYROTECHNIC::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005809B4
// FUNCTION: fn_08060
int SK_EL_PYROTECHNIC::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_PYROTECHNIC::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0058126C
// FUNCTION: fn_08078
int SK_EL_HEATER::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005808BC
// FUNCTION: fn_08058
int SK_EL_HEATER::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_HEATER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00581554
// FUNCTION: fn_08084
int SK_EL_TROPIC::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580B28
// FUNCTION: fn_08063
int SK_EL_TROPIC::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_TROPIC::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00580E8C
// FUNCTION: fn_08070
int SK_EL_AQUAPLAY::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005804DC
// FUNCTION: fn_08050
int SK_EL_AQUAPLAY::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_AQUAPLAY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0058107C
// FUNCTION: fn_08074
int SK_EL_COOLER::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005806CC
// FUNCTION: fn_08054
int SK_EL_COOLER::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_COOLER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00580F84
// FUNCTION: fn_08072
int SK_EL_CHILLY_AIR::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005805D4
// FUNCTION: fn_08052
int SK_EL_CHILLY_AIR::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_CHILLY_AIR::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x005811F0
// FUNCTION: fn_08077
int SK_EL_GUST::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580840
// FUNCTION: fn_08057
int SK_EL_GUST::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_GUST::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00580F08
// FUNCTION: fn_08071
int SK_EL_BLAST::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580558
// FUNCTION: fn_08051
int SK_EL_BLAST::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_BLAST::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00581744
// FUNCTION: fn_08088
int SK_EL_WILD_STORM::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580D18
// FUNCTION: fn_08067
int SK_EL_WILD_STORM::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_WILD_STORM::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x005812E8
// FUNCTION: fn_08079
int SK_EL_PETROLOGY::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580938
// FUNCTION: fn_08059
int SK_EL_PETROLOGY::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_PETROLOGY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x005810F8
// FUNCTION: fn_08075
int SK_EL_CURSED_SOIL::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580748
// FUNCTION: fn_08055
int SK_EL_CURSED_SOIL::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_CURSED_SOIL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x005815D0
// FUNCTION: fn_08085
int SK_EL_UPHEAVAL::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580BA4
// FUNCTION: fn_08064
int SK_EL_UPHEAVAL::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_UPHEAVAL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00581000
// FUNCTION: fn_08073
int SK_EL_CIRCLE_OF_FIRE::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580650
// FUNCTION: fn_08053
int SK_EL_CIRCLE_OF_FIRE::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_CIRCLE_OF_FIRE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00581174
// FUNCTION: fn_08076
int SK_EL_FIRE_CLOAK::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005807C4
// FUNCTION: fn_08056
int SK_EL_FIRE_CLOAK::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_FIRE_CLOAK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x005816C8
// FUNCTION: fn_08087
int SK_EL_WATER_SCREEN::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580C9C
// FUNCTION: fn_08066
int SK_EL_WATER_SCREEN::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_WATER_SCREEN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0058164C
// FUNCTION: fn_08086
int SK_EL_WATER_DROP::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580C20
// FUNCTION: fn_08065
int SK_EL_WATER_DROP::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_WATER_DROP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0058183C
// FUNCTION: fn_08090
int SK_EL_WIND_STEP::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580E10
// FUNCTION: fn_08069
int SK_EL_WIND_STEP::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_WIND_STEP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x005817C0
// FUNCTION: fn_08089
int SK_EL_WIND_CURTAIN::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580D94
// FUNCTION: fn_08068
int SK_EL_WIND_CURTAIN::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_WIND_CURTAIN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0058145C
// FUNCTION: fn_08082
int SK_EL_SOLID_SKIN::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580A30
// FUNCTION: fn_08061
int SK_EL_SOLID_SKIN::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_SOLID_SKIN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x005814D8
// FUNCTION: fn_08083
int SK_EL_STONE_SHIELD::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00580AAC
// FUNCTION: fn_08062
int SK_EL_STONE_SHIELD::GetCostSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CostSPAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (CostSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_EL_STONE_SHIELD::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_08093
int SK_EL_STONE_RAIN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// ICF twins of SK_EL_STONE_RAIN::OnMsg (one body at 0x50a743 in the base build; npcevent69)
// FOLDED: fn_08093
int SK_EL_ROCK_CRUSHER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_STONE_HAMMER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_TYPOON_MIS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_HURRICANE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_WIND_SLASH::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_TIDAL_WEAPON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_WATER_SCREW::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_ICE_NEEDLE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_FIRE_WAVE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_EL_FIRE_BOMB::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x005819B0
// FUNCTION: fn_08093
int SK_EL_FIRE_ARROW::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_WM_SEVERE_RAINSTORM_MELEE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_WM_REVERBERATION_MAGIC::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_WM_REVERBERATION_MELEE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_08093
int SK_GN_SLINGITEM_RANGEMELEEATK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}
