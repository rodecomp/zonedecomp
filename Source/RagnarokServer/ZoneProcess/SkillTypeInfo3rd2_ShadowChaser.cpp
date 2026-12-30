// SkillTypeInfo3rd2_ShadowChaser.obj: the ShadowChaser's skills' value tables (read once from the skill script, tokens 10009...), cast
// conditions, OnMsg and Init (base build PDB). The cpSK_X globals, the stubs of the units without source and the
// (SkillTypeBaseInfo, other units).

#include "AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include <windows.h>
#include <algorithm>
#include <vector>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "ITP.h"
#include "CInstantVar.h"
#include "FactorVAR.h"
#include "PCSkill.h"
#include "Path.h"
#include "Skill.h"
#include "NCriticalErrorLog.h"
#include "NLuaMonsterAIMgr.h"
#include "PC_SKILL_INFO.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_SC_AUTOSHADOWSPELL.h"
#include "Skills/SK_SC_BLOODYLUST.h"
#include "Skills/SK_SC_BODYPAINT.h"
#include "Skills/SK_SC_CHAOSPANIC.h"
#include "Skills/SK_SC_DEADLYINFECT.h"
#include "Skills/SK_SC_DIMENSIONDOOR.h"
#include "Skills/SK_SC_ENERVATION.h"
#include "Skills/SK_SC_FATALMENACE.h"
#include "Skills/SK_SC_FEINTBOMB.h"
#include "Skills/SK_SC_GROOMY.h"
#include "Skills/SK_SC_IGNORANCE.h"
#include "Skills/SK_SC_INVISIBILITY.h"
#include "Skills/SK_SC_LAZINESS.h"
#include "Skills/SK_SC_MAELSTROM.h"
#include "Skills/SK_SC_MANHOLE.h"
#include "Skills/SK_SC_REPRODUCE.h"
#include "Skills/SK_SC_SHADOWFORM.h"
#include "Skills/SK_SC_STRIPACCESSARY.h"
#include "Skills/SK_SC_TRIANGLESHOT.h"
#include "Skills/SK_SC_UNLUCKY.h"
#include "Skills/SK_SC_WEAKNESS.h"
#include "Skills/SK_WM_GLOOMYDAY.h"
#include "Skills/SK_WM_POEMOFNETHERWORLD.h"
#include "Skills/SK_SR_CRESCENTELBOW_AUTOSPELL.h"
#include "Skills/SK_SO_EARTH_INSIGNIA.h"
#include "Skills/SK_SO_WIND_INSIGNIA.h"
#include "Skills/SK_SO_WATER_INSIGNIA.h"
#include "Skills/SK_SO_FIRE_INSIGNIA.h"
#include "Skills/SK_GN_HELLS_PLANT.h"
#include "Skills/SK_GN_THORNS_TRAP.h"
#include "Skills/SK_RA_ELECTRICSHOCKER.h"
#include "Skills/SK_RA_ICEBOUNDTRAP.h"
#include "Skills/SK_RA_FIRINGTRAP.h"
#include "Skills/SK_RA_VERDURETRAP.h"
#include "Skills/SK_RA_MAIZETRAP.h"
#include "Skills/SK_RA_MAGENTATRAP.h"
#include "Skills/SK_RA_COBALTTRAP.h"

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);


// OFFSET: 0x006715B5
// FUNCTION: fn_15580
int SK_SC_SHADOWFORM::GetReduceSPamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPamountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ReduceSPamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00671631
// FUNCTION: fn_15581
int SK_SC_SHADOWFORM::GetRelayDMGCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RelayDMGCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (RelayDMGCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670DBA
// FUNCTION: fn_15563
int SK_SC_SHADOWFORM::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670C46
// FUNCTION: fn_15560
int SK_SC_GROOMY::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066FF81
// FUNCTION: fn_15534
int SK_SC_GROOMY::GetASPDDecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ASPDDecPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ASPDDecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670794
// FUNCTION: fn_15551
int SK_SC_GROOMY::GetHITDecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* HITDecPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (HITDecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670B4E
// FUNCTION: fn_15558
int SK_SC_DEADLYINFECT::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00671821
// FUNCTION: fn_15585
int SK_SC_DEADLYINFECT::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670A56
// FUNCTION: fn_15556
int SK_SC_REPRODUCE::GetLifeSupportSpCost(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeSupportSpCostTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeSupportSpCostTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006710A2
// FUNCTION: fn_15569
int SK_SC_DIMENSIONDOOR::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067119A
// FUNCTION: fn_15571
int SK_SC_MANHOLE::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670BCA
// FUNCTION: fn_15559
int SK_SC_ENERVATION::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670171
// FUNCTION: fn_15538
int SK_SC_ENERVATION::GetAtkDecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AtkDecPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AtkDecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670CC2
// FUNCTION: fn_15561
int SK_SC_IGNORANCE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00671919
// FUNCTION: fn_15587
int SK_SC_IGNORANCE::GetTargetReduceSPValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* TargetReduceSPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (TargetReduceSPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006716AD
// FUNCTION: fn_15582
int SK_SC_IGNORANCE::GetSpellerRecoverySPValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SpellerRecoverySPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (SpellerRecoverySPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670D3E
// FUNCTION: fn_15562
int SK_SC_LAZINESS::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006708E2
// FUNCTION: fn_15553
int SK_SC_LAZINESS::GetIncPredelayPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncPredelayPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (IncPredelayPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067032D
// FUNCTION: fn_15542
int SK_SC_LAZINESS::GetAvoidanceDecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AvoidanceDecPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (AvoidanceDecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00671435
// FUNCTION: fn_15577
int SK_SC_LAZINESS::GetPlusReduceSPAmout(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusReduceSPAmoutTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (PlusReduceSPAmoutTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670EB2
// FUNCTION: fn_15565
int SK_SC_UNLUCKY::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006704DB
// FUNCTION: fn_15546
int SK_SC_UNLUCKY::GetCriticalDecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CriticalDecPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (CriticalDecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067133D
// FUNCTION: fn_15575
int SK_SC_UNLUCKY::GetPlusAvoidSucessValueDecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusAvoidSucessValueDecPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (PlusAvoidSucessValueDecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670557
// FUNCTION: fn_15547
int SK_SC_UNLUCKY::GetDecZenyAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DecZenyAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (DecZenyAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670F2E
// FUNCTION: fn_15566
int SK_SC_WEAKNESS::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00671216
// FUNCTION: fn_15572
int SK_SC_WEAKNESS::GetMAXHPdecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MAXHPdecPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (MAXHPdecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670454
// FUNCTION: fn_15545
int SK_SC_INVISIBILITY::GetCRIPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CRIPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (int)(float)(CRIPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670079
// FUNCTION: fn_15536
int SK_SC_INVISIBILITY::GetASPDdecApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ASPDdecApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ASPDdecApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067111E
// FUNCTION: fn_15570
int SK_SC_MAELSTROM::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006705D3
// FUNCTION: fn_15548
int SK_SC_BODYPAINT::GetDetectRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DetectRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DetectRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006703A9
// FUNCTION: fn_15543
int SK_SC_BODYPAINT::GetBLINDApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BLINDApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (BLINDApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066FFFD
// FUNCTION: fn_15535
int SK_SC_BODYPAINT::GetASPDdecApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ASPDdecApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ASPDdecApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006700F5
// FUNCTION: fn_15537
int SK_SC_BODYPAINT::GetASPDdecLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ASPDdecLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (ASPDdecLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00671026
// FUNCTION: fn_15568
int SK_SC_CHAOSPANIC::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006717A5
// FUNCTION: fn_15584
int SK_SC_CHAOSPANIC::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006709DA
// FUNCTION: fn_15555
int SK_SC_TRIANGLESHOT::GetKnockBackPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* KnockBackPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (KnockBackPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067095E
// FUNCTION: fn_15554
int SK_SC_TRIANGLESHOT::GetKnockBackDistance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* KnockBackDistanceTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (KnockBackDistanceTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670E36
// FUNCTION: fn_15564
int SK_SC_STRIPACCESSARY::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067189D
// FUNCTION: fn_15586
int SK_SC_STRIPACCESSARY::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00670FAA
// FUNCTION: fn_15567
int SK_SC_BLOODYLUST::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006720D7
// FUNCTION: fn_15604
int SK_SC_SHADOWFORM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_SHADOWFORM, 0))
	{
		result = 22;
		return 0;
	}
	if (target != NULL && target->GetType() == PC_TYPE)
		return 1;
	result = 11;
	return 0;
}

// OFFSET: 0x00671DDB
// FUNCTION: fn_15598
int SK_SC_GROOMY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL || !target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6121, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_GROOMY, 6121, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6120, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_GROOMY, 6120, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671C61
// FUNCTION: fn_15595
int SK_SC_ENERVATION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL || !target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6121, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_ENERVATION, 6121, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6120, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_ENERVATION, 6120, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671E6F
// FUNCTION: fn_15599
int SK_SC_IGNORANCE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL || !target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6121, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_IGNORANCE, 6121, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6120, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_IGNORANCE, 6120, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671F29
// FUNCTION: fn_15601
int SK_SC_LAZINESS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL || !target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6121, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_LAZINESS, 6121, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6120, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_LAZINESS, 6120, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00672186
// FUNCTION: fn_15606
int SK_SC_UNLUCKY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL || !target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6121, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_UNLUCKY, 6121, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6120, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_UNLUCKY, 6120, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x0067221A
// FUNCTION: fn_15607
int SK_SC_WEAKNESS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL || !target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6121, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_WEAKNESS, 6121, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6120, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_WEAKNESS, 6120, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671BC7
// FUNCTION: fn_15594
int SK_SC_DIMENSIONDOOR::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6122, 1, true))
		{
			result = 24;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6123, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_DIMENSIONDOOR, 6123, 1);
			result = 70;
			return 0;
		}
		if (ch->GetInstantVar((CInstantVar::enumVAR)14) >= 1)
		{
			result = 19;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// ASB6 0x5e9a3a: only checked when the skill costs SP
// OFFSET: 0x00671A11
// FUNCTION: fn_15590
std::pair<bool, int> SK_SC_MAELSTROM::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level,
	const int par) const
{
	if (0 == par)
		return std::make_pair(true, 0);
	int result = 10;
	if (!IsSpellConditionGratify(ch, target, level, result))
		return std::make_pair(false, result);
	return std::make_pair(true, 0);
}

// OFFSET: 0x00671FBD
// FUNCTION: fn_15602
int SK_SC_MAELSTROM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6122, 1, true))
		{
			result = 24;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6123, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_MAELSTROM, 6123, 2);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671B48
// FUNCTION: fn_15593
int SK_SC_CHAOSPANIC::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6122, 1, true))
		{
			result = 24;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6123, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_CHAOSPANIC, 6123, 2);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671F03
// FUNCTION: fn_15600
int SK_SC_INVISIBILITY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffectState() & EFFECTSTATE_HIDING)
	{
		result = 10;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00671AD2
// FUNCTION: fn_15592
int SK_SC_BODYPAINT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6121, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_BODYPAINT, 6121, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6120, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_BODYPAINT, 6120, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x0067203C
// FUNCTION: fn_15603
int SK_SC_MANHOLE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6122, 1, true))
		{
			result = 24;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6123, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_MANHOLE, 6123, 1);
			result = 70;
			return 0;
		}
		if (ch->GetInstantVar((CInstantVar::enumVAR)9) >= 3)
		{
			result = 19;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x0067211D
// FUNCTION: fn_15605
int SK_SC_TRIANGLESHOT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* weapon = ((CPC*)ch)->GetITPEquipedWeapon();
		if (weapon != NULL && weapon->GetClass() == WEAPONTYPE_BOW)
		{
			IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow();
			if (arrow != NULL && arrow->m_count >= 3)
				return 1;
			result = 3;
			return 0;
		}
		result = 6;
		return 0;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671A53
// FUNCTION: fn_15591
int SK_SC_BLOODYLUST::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6122, 1, true))
		{
			result = 24;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6123, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6123, 2);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00671D5D
// FUNCTION: fn_15597
int SK_SC_FEINTBOMB::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6122, 1, true))
		{
			result = 24;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6123, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6123, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x006723DE
// FUNCTION: fn_15609
int SK_SC_REPRODUCE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_RESET_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			CPCSkill& skills = ((CPC*)sender)->m_pcSkill;
			PC_SKILL_INFO* info = skills.GetSkill(SKID_SC_REPRODUCE, 0);
			if (info != NULL)
			{
				sender->ResetEffective(EFST_REPRODUCE, 0);
				union DATA
				{
					struct
					{
						short SKID;
						char level;
						char reserved;
					};
					int value;
				};
				DATA data;
				data.value = info->Data;
				PC_SKILL_INFO* copied = skills.GetSkill(data.SKID, 0);
				if (copied != NULL && copied->type == 4)
				{
					skills.DeleteSkill(data.SKID, 0);
					skills.NotifySkillInfoDelete(data.SKID);
					DATA empty = { 0, 0, 0 };
					info->Data = empty.value;
					Skill3rd::Update((CPC*)sender, static_cast<CSkill3rdUpdateADBWork::enumAferAction>(0), 0x8ed, info);
				}
			}
		}
		break;
	case SM_USE_SKILL:
		{
			MSG_TYPE_SKILLDATA skilldata;
			skilldata.SKID = SKID;
			skilldata.skLevel = skLevel;
			skilldata.spCost = spCost;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID, (int)&skilldata, MSGpar::CVar());
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15361
int SK_WM_GLOOMYDAY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		{
			MSG_TYPE_SKILLDATA skilldata;
			skilldata.SKID = SKID;
			skilldata.skLevel = skLevel;
			skilldata.spCost = spCost;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID, (int)&skilldata, par4);
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}
// OFFSET: 0x00671995
// FUNCTION: fn_15588
void SK_SC_BLOODYLUST::Init()
{
	m_GNDRange = 3;
}
// FOLDED: fn_03031
void SK_WM_POEMOFNETHERWORLD::Init()
{
	m_GNDRange = 1;
}

// OFFSET: 0x00670AD2
// FUNCTION: fn_15557
int SK_SC_AUTOSHADOWSPELL::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x006702B1
// FUNCTION: fn_15541
int SK_SC_AUTOSHADOWSPELL::GetAutoSpellMiliPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AutoSpellMiliPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (AutoSpellMiliPercentTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x0067021B
// FUNCTION: fn_15540
int SK_SC_AUTOSHADOWSPELL::GetAutoSpellLevel(int in_SKLevel, int in_Level) const
{
	static STRUCT_SK_INTVALUE* AutoSpellLevelTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return in_Level > (AutoSpellLevelTbl)->value.GetValue(in_SKLevel - 1) ? (AutoSpellLevelTbl)->value.GetValue(in_SKLevel - 1) : in_Level;
}
// OFFSET: 0x00671729
// FUNCTION: fn_15583
int SK_SC_FEINTBOMB::GetSplashAtkRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashAtkRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashAtkRangeTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x0067152D
// FUNCTION: fn_15579
float SK_SC_INVISIBILITY::GetReduceSPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (float)(ReduceSPPercentTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x006712C1
// FUNCTION: fn_15574
int SK_SC_FATALMENACE::GetHitPercent2(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* MinusHitPercetTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (MinusHitPercetTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x006713B9
// FUNCTION: fn_15576
int SK_SC_FATALMENACE::GetPlusHitPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* PlusHitPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusHitPercentTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x006714B1
// FUNCTION: fn_15578
int SK_SC_FATALMENACE::GetSplashRange2(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x006706CB
// FUNCTION: fn_15550
int SK_SC_MANHOLE::GetEFSTLifeTime(int in_SKLevel)
{
	static SK_SC_MANHOLE* cpSK_SC_MANHOLE = (SK_SC_MANHOLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_MANHOLE);
	static STRUCT_SK_INTVALUE* EFSTLifeTimeTbl = (STRUCT_SK_INTVALUE*)cpSK_SC_MANHOLE->GetInfo(0x271a);
	return (EFSTLifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}
// OFFSET: 0x00670810
// FUNCTION: fn_15552
std::vector<int> SK_SC_AUTOSHADOWSPELL::GetImitationSKlist(CPC* in_pc) const
{
	union SKILLDATA
	{
		int value;
		struct
		{
			int SKID : 16;
			int level : 8;
		};
	};
	std::vector<int> list;
	const PC_SKILL_INFO* const plagiarism = in_pc->m_pcSkill.GetSkill(SKID_RG_PLAGIARISM, 0);
	if (plagiarism != NULL)
	{
		SKILLDATA data;
		data.value = plagiarism->Data;
		if (0 != data.SKID && 0 < data.level && IsAllowSkill(in_pc, data.SKID))
			list.push_back(data.SKID);
	}
	const PC_SKILL_INFO* const reproduce = in_pc->m_pcSkill.GetSkill(SKID_SC_REPRODUCE, 0);
	if (reproduce != NULL)
	{
		SKILLDATA data;
		data.value = reproduce->Data;
		if (0 != data.SKID && 0 < data.level && IsAllowSkill(in_pc, data.SKID))
			list.push_back(data.SKID);
	}
	return list;
}
// OFFSET: 0x006719A0
// FUNCTION: fn_15589
bool SK_SC_AUTOSHADOWSPELL::IsAllowSkill(CPC* in_pc, unsigned short in_SKID) const
{
	if (std::find(m_list.begin(), m_list.end(), in_SKID) == m_list.end())
		return false;
	PC_SKILL_INFO* info = in_pc->m_pcSkill.GetSkill(in_SKID, 0);
	if (info == NULL)
		return false;
	if (info->type != 4)
		return false;
	if (info->imitationLevel <= 0)
		return false;
	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti == NULL)
		return false;
	if (ti->GetType() != SKILLTYPE_PASSIVE)
		return true;
	return false;
}

// AutoShadowSpellList.lua: SC_AUTOSHADOWSPELL_SKILL_LIST, a table of skill names that the skill may imitate.
extern CPathData g_pathData;

// OFFSET: 0x006722AE
// FUNCTION: fn_15608
bool SK_SC_AUTOSHADOWSPELL::LoadAllowSkillListFile()
{
	lua_State* L = luaL_newstate();
	if (L == NULL)
		return false;

	if (luaL_loadfile(L, g_pathData.SetFileName("AutoShadowSpellList.lua")) != 0 || lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "AutoShadowSpellList.lua", MB_OK);
		lua_close(L);
		return false;
	}

	lua_getglobal(L, "SC_AUTOSHADOWSPELL_SKILL_LIST");
	if (lua_type(L, -1) != LUA_TTABLE)
		return false;

	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		const char* name = lua_tostring(L, -1);
		lua_settop(L, -2);

		int SKID = g_skillTypeInfoMgr.GetSKID(name);
		if (SKID == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skilltypeinfo3rd2_shadowchaser.cpp", 1789, "skill name(%s) not found ",
				name);
			lua_close(L);
			return false;
		}
		m_list.push_back(SKID);
	}

	lua_close(L);
	return true;
}

// Maelstrom's pull of the skills cast inside it: true when the skill's caster (a PC) and the target (a PC or a
// monster) are in the area; a PC is paid SP once per skill group (SC_MAELSTROM_Suction_SKGroupUniqueID).
// OFFSET: 0x006724EC
// FUNCTION: fn_15610
bool SK_SC_MAELSTROM::Suction(CSkill* const in_cpSkill, const unsigned long in_AID, const unsigned int in_SKGroupUniqueID,
	const int in_SKID, const int in_SKLevel)
{
	CCharacter* const target = CCharacterMgr::GetObj()->FastFindCharacter(in_AID);
	if (target == NULL)
		return false;

	const int type = target->GetType();
	if (type != NPC_MOB_TYPE && type != PC_TYPE)
		return false;

	CCharacter* const creator = CCharacterMgr::GetObj()->FastFindCharacter(in_cpSkill->GetCreatorAID());
	if (creator == NULL || creator->GetType() != PC_TYPE)
		return false;

	int xPos = 0;
	int yPos = 0;
	in_cpSkill->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpSkill->GetParameterValue(VAR_CURYPOS, yPos);
	if (!in_cpSkill->IsMyArea(xPos, yPos))
		return false;

	if (type != NPC_MOB_TYPE && !g_skillTypeInfoMgr.IsSkillCategory((unsigned short)in_SKID, 0))
	{
		if (creator->GetInstantVar(CInstantVar::SC_MAELSTROM_Suction_SKGroupUniqueID) != (int)in_SKGroupUniqueID)
		{
			creator->SetInstantVar(CInstantVar::SC_MAELSTROM_Suction_SKGroupUniqueID, (int)in_SKGroupUniqueID);
			int sp = 0;
			creator->GetParameterValue(VAR_JOBLEVEL, sp);
			creator->UpdateParameterValue(VAR_SP, (sp / 5 + in_cpSkill->m_level * in_SKLevel) / 2);
		}
	}

	return true;
}

// ICF twins of SK_WM_GLOOMYDAY::OnMsg (one body at 0x5b7a06 in the base build; npcevent69)
// FOLDED: fn_15361
int SK_SR_CRESCENTELBOW_AUTOSPELL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		{
			MSG_TYPE_SKILLDATA skilldata;
			skilldata.SKID = SKID;
			skilldata.skLevel = skLevel;
			skilldata.spCost = spCost;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID, (int)&skilldata, par4);
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15361
int SK_SC_STRIPACCESSARY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		{
			MSG_TYPE_SKILLDATA skilldata;
			skilldata.SKID = SKID;
			skilldata.skLevel = skLevel;
			skilldata.spCost = spCost;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID, (int)&skilldata, par4);
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// ICF twins of SK_WM_POEMOFNETHERWORLD::Init (one body at 0x5b66cf in the base build; npcevent69)
// FOLDED: fn_03031
void SK_SO_EARTH_INSIGNIA::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_SO_WIND_INSIGNIA::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_SO_WATER_INSIGNIA::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_SO_FIRE_INSIGNIA::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_SC_MANHOLE::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_GN_HELLS_PLANT::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_GN_THORNS_TRAP::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_RA_ELECTRICSHOCKER::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_RA_ICEBOUNDTRAP::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_RA_FIRINGTRAP::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_RA_VERDURETRAP::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_RA_MAIZETRAP::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_RA_MAGENTATRAP::Init()
{
	m_GNDRange = 1;
}

// FOLDED: fn_03031
void SK_RA_COBALTTRAP::Init()
{
	m_GNDRange = 1;
}
