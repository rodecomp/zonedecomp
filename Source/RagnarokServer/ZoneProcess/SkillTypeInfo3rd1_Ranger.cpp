// SkillTypeInfo3rd1_Ranger.obj: the Ranger's skills' cast conditions, value tables (read once from the skill script,
// tokens 10009...), the Research Trap's stat message and the warg rider's skill list (base build PDB). The cpSK_RA_X
// this unit: the skills' Init and the other OnMsg (SkillTypeBaseInfo, other units).

#include "AegisChanges.h"
#include "GameNames.h"
#include <algorithm>
#include <vector>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "Character.h"
#include "CInstantVar.h"
#include "ZoneEnums.h"
#include "Skills/SK_RA_ARROWSTORM.h"
#include "Skills/SK_RA_CAMOUFLAGE.h"
#include "Skills/SK_RA_CLUSTERBOMB.h"
#include "Skills/SK_RA_COBALTTRAP.h"
#include "Skills/SK_RA_ELECTRICSHOCKER.h"
#include "Skills/SK_RA_FEARBREEZE.h"
#include "Skills/SK_RA_FIRINGTRAP.h"
#include "Skills/SK_RA_ICEBOUNDTRAP.h"
#include "Skills/SK_RA_MAGENTATRAP.h"
#include "Skills/SK_RA_MAIZETRAP.h"
#include "Skills/SK_RA_RESEARCHTRAP.h"
#include "Skills/SK_RA_SENSITIVEKEEN.h"
#include "Skills/SK_RA_VERDURETRAP.h"
#include "Skills/SK_RA_WUGMASTERY.h"
#include "Skills/SK_RA_WUGRIDER.h"
#include "Skills/SK_RA_WUGSTRIKE.h"


void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

// OFFSET: 0x0066A464
// FUNCTION: fn_15345
int SK_RA_ARROWSTORM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow();
		if (!arrow || arrow->GetCount() < 10)
			return 0;
	}
	if (ch->GetType() == PC_TYPE && 11 != ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedWeaponType())
	{
		result = 6;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066A626
// FUNCTION: fn_15350
int SK_RA_FEARBREEZE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->GetAttackDistance() < 4.0)
	{
		result = 6;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00669F05
// FUNCTION: fn_15336
int SK_RA_FEARBREEZE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A4EE
// FUNCTION: fn_15347
int SK_RA_CLUSTERBOMB::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (((CPC*)ch)->m_pcSkill.GetLimitedSkillNum(SKID_RA_CLUSTERBOMB) >= 3)
		{
			result = 19;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(7940, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WL_COMET, 7940, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066A89A
// FUNCTION: fn_15357
int SK_RA_WUGMASTERY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (ch->GetEffective(EFST_GROOMY, 0))
		{
			((CPC*)ch)->SendZCMsg(MSI_NOTUSE_GROOMY);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6124, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_NC_ACCELERATION, 6124, 1);
			result = 70;
			return 0;
		}
		if ((ch->GetEffectState() & EFFECTSTATE_WUGRIDER) || (ch->GetEffectState() & EFFECTSTATE_BIRD))
		{
			result = 23;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066A800
// FUNCTION: fn_15355
int SK_RA_SENSITIVEKEEN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (!(ch->GetEffectState() & EFFECTSTATE_WUG))
	{
		result = 23;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066A0F5
// FUNCTION: fn_15340
int SK_RA_SENSITIVEKEEN::GetRA_WUGBITEInvokePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RA_WUGBITEInvokePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RA_WUGBITEInvokePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00669E0D
// FUNCTION: fn_15334
int SK_RA_SENSITIVEKEEN::GetDetectRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DetectRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DetectRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A560
// FUNCTION: fn_15348
int SK_RA_COBALTTRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::RA_COBALTTRAP_INSTALL_CNT) >= 1)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6361, 1, true))
		{
			result = 3;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(7940, 1, true))
		{
			result = 3;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066A71E
// FUNCTION: fn_15353
int SK_RA_MAGENTATRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::RA_MAGENTATRAP_INSTALL_CNT) >= 1)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6360, 1, true))
		{
			result = 3;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(7940, 1, true))
		{
			result = 3;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066A78F
// FUNCTION: fn_15354
int SK_RA_MAIZETRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::RA_MAIZETRAP_INSTALL_CNT) >= 1)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6363, 1, true))
		{
			result = 3;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(7940, 1, true))
		{
			result = 3;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066A829
// FUNCTION: fn_15356
int SK_RA_VERDURETRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::RA_VERDURETRAP_INSTALL_CNT) >= 1)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6362, 1, true))
		{
			result = 3;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(7940, 1, true))
		{
			result = 3;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066A668
// FUNCTION: fn_15351
int SK_RA_FIRINGTRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::RA_FIRINGTRAP_INSTALL_CNT) >= 2)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(7940, 1, true))
	{
		result = 3;
		return 0;
	}
	return 1;
}

int SK_RA_FIRINGTRAP::GetApplyEFSTPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyEFSTPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyEFSTPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A6C3
// FUNCTION: fn_15352
int SK_RA_ICEBOUNDTRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::RA_ICEBOUNDTRAP_INSTALL_CNT) >= 2)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(7940, 1, true))
	{
		result = 3;
		return 0;
	}
	return 1;
}

int SK_RA_ICEBOUNDTRAP::GetApplyEFSTPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyEFSTPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyEFSTPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A93B
// FUNCTION: fn_15358
int SK_RA_WUGRIDER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (!(ch->GetEffectState() & (EFFECTSTATE_WUG | EFFECTSTATE_WUGRIDER)))
	{
		result = 23;
		return 0;
	}
	return 1;
}

namespace
{
// OFFSET: 0x0066A208
// FUNCTION: fn_15343
std::vector<int> GetUseableSKListWhenWUGRIDER()
{
	std::vector<int> list;
	list.push_back(2241);
	list.push_back(2242);
	list.push_back(2243);
	list.push_back(2237);
	list.push_back(2239);
	list.push_back(115);
	list.push_back(116);
	list.push_back(119);
	list.push_back(121);
	list.push_back(117);
	list.push_back(120);
	list.push_back(118);
	list.push_back(122);
	list.push_back(123);
	list.push_back(125);
	list.push_back(2253);
	list.push_back(2254);
	list.push_back(2249);
	list.push_back(2250);
	list.push_back(2251);
	list.push_back(2252);
	list.push_back(2238);
	list.push_back(1013);
	return list;
}
}

// OFFSET: 0x0066A3D7
// FUNCTION: fn_15344
bool SK_RA_WUGRIDER::IsSkillUseable(int in_SKID)
{
	static std::vector<int> UseableSKTbl = GetUseableSKListWhenWUGRIDER();
	return std::find(UseableSKTbl.begin(), UseableSKTbl.end(), in_SKID) != UseableSKTbl.end();
}

// OFFSET: 0x0066A9AF
// FUNCTION: fn_15360
int SK_RA_RESEARCHTRAP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID,
	int par3, MSGpar::CVar par4)
{
	if (sender->GetType() == PC_TYPE)
	{
		switch (MsgID)
		{
		case SM_USE_SKILL:
		{
			int plusATK = GetPlusATK(skLevel);
			int plusINT = GetPlusINT(skLevel);
			int plusMSP = GetPlusMSP(skLevel);
			int oldLevel = sender->GetInstantVar((CInstantVar::enumVAR)0);
			if (oldLevel > 0)
			{
				plusINT -= GetPlusINT(oldLevel);
				plusMSP -= GetPlusMSP(oldLevel);
			}
			sender->SetInstantVar((CInstantVar::enumVAR)0, skLevel);
			sender->SetInstantVar(CInstantVar::RA_RESEARCHTRAP_PLUSATK, plusATK);
			sender->UpdateParameterValue(VAR_INTAMOUNT, plusINT);
			sender->UpdateParameterValue(VAR_MAXSPAMOUNT, plusMSP);
			break;
		}
		case SM_RESET_SKILL:
		{
			int oldLevel = sender->GetInstantVar((CInstantVar::enumVAR)0);
			int plusINT = oldLevel > 0 ? GetPlusINT(oldLevel) : 0;
			int plusMSP = oldLevel > 0 ? GetPlusMSP(oldLevel) : 0;
			sender->SetInstantVar((CInstantVar::enumVAR)0, 0);
			sender->SetInstantVar(CInstantVar::RA_RESEARCHTRAP_PLUSATK, 0);
			sender->UpdateParameterValue(VAR_INTAMOUNT, -plusINT);
			sender->UpdateParameterValue(VAR_MAXSPAMOUNT, -plusMSP);
			break;
		}
		default:
			CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
			break;
		}
	}
	return 0;
}

// OFFSET: 0x00669F81
// FUNCTION: fn_15337
int SK_RA_RESEARCHTRAP::GetPlusATK(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusATKTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (PlusATKTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00669FFD
// FUNCTION: fn_15338
int SK_RA_RESEARCHTRAP::GetPlusINT(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusINTTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (PlusINTTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A079
// FUNCTION: fn_15339
int SK_RA_RESEARCHTRAP::GetPlusMSP(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusMSPTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (PlusMSPTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A1ED
// FUNCTION: fn_15342
int SK_RA_RESEARCHTRAP::GetTrapPlusRange(int in_SKLevel)
{
	static int TrapPlusRangeTbl[10] = { 1, 1, 2, 2, 3, 3, 4, 4, 5, 5 };  // 0x94e300
	if (in_SKLevel < 1 || in_SKLevel > 10)
		return 0;
	return TrapPlusRangeTbl[in_SKLevel - 1];
}

// OFFSET: 0x0066A5D1
// FUNCTION: fn_15349
int SK_RA_ELECTRICSHOCKER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level,
	int& result) const
{
	if (ch->GetInstantVar(CInstantVar::RA_ELECTRICSHOCKER_INSTALL_CNT) >= 3)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->GetItemCount(7940) < 1)
	{
		result = 3;
		return 0;
	}
	return 1;
}


// OFFSET: 0x00669E89
// FUNCTION: fn_15335
int SK_RA_ELECTRICSHOCKER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A171
// FUNCTION: fn_15341
int SK_RA_ELECTRICSHOCKER::GetReduceSPpercentPerSEC(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPpercentPerSECTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (ReduceSPpercentPerSECTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066A964
// FUNCTION: fn_15359
int SK_RA_WUGSTRIKE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (!(ch->GetEffectState() & EFFECTSTATE_WUG) && !(ch->GetEffectState() & EFFECTSTATE_WUGRIDER))
		return 0;
	if (!ch->IsDirectPath(target, 1))
		return 0;
	return 1;
}

// OFFSET: 0x0066A4C1
// FUNCTION: fn_15346
int SK_RA_CAMOUFLAGE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_BODYPAINT, 0))
	{
		result = 23;
		return 0;
	}
	return 1;
}
