// SkillTypeInfo3rd2_Sorcerer.obj: the Sorcerer's skills' value tables (read once from the skill script, tokens 10009...), cast
// conditions, OnMsg and Init (base build PDB). The cpSK_X globals, the stubs of the units without source and the
// (SkillTypeBaseInfo, other units).

#include <vector>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "Skill.h"
#include "CInstantVar.h"
#include "FactorVAR.h"
#include "PCSkill.h"
#include "PC_SKILL_INFO.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_SO_ARRULLO.h"
#include "Skills/SK_SO_CLOUD_KILL.h"
#include "Skills/SK_SO_DIAMONDDUST.h"
#include "Skills/SK_SO_EARTHGRAVE.h"
#include "Skills/SK_SO_EARTH_INSIGNIA.h"
#include "Skills/SK_SO_ELECTRICWALK.h"
#include "Skills/SK_SO_EL_ACTION.h"
#include "Skills/SK_SO_EL_ANALYSIS.h"
#include "Skills/SK_SO_EL_CONTROL.h"
#include "Skills/SK_SO_EL_CURE.h"
#include "Skills/SK_SO_EL_SYMPATHY.h"
#include "Skills/SK_SO_FIREWALK.h"
#include "Skills/SK_SO_FIRE_INSIGNIA.h"
#include "Skills/SK_SO_POISON_BUSTER.h"
#include "Skills/SK_SO_PSYCHIC_WAVE.h"
#include "Skills/SK_SO_SPELLFIST.h"
#include "Skills/SK_SO_STRIKING.h"
#include "Skills/SK_SO_SUMMON_AGNI.h"
#include "Skills/SK_SO_SUMMON_AQUA.h"
#include "Skills/SK_SO_SUMMON_TERA.h"
#include "Skills/SK_SO_SUMMON_VENTUS.h"
#include "Skills/SK_SO_VACUUM_EXTREME.h"
#include "Skills/SK_SO_VARETYR_SPEAR.h"
#include "Skills/SK_SO_WARMER.h"
#include "Skills/SK_SO_WATER_INSIGNIA.h"
#include "Skills/SK_SO_WIND_INSIGNIA.h"

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

// OFFSET: 0x00673A01
// FUNCTION: fn_15651
int SK_SO_FIREWALK::GetMaxInstallCellNum(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MaxInstallCellNumTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (MaxInstallCellNumTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673985
// FUNCTION: fn_15650
int SK_SO_ELECTRICWALK::GetMaxInstallCellNum(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MaxInstallCellNumTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (MaxInstallCellNumTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673529
// FUNCTION: fn_15641
int SK_SO_SPELLFIST::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067296A
// FUNCTION: fn_15617
int SK_SO_SPELLFIST::GetAtkCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AtkCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AtkCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673D65
// FUNCTION: fn_15658
int SK_SO_PSYCHIC_WAVE::GetRepeatAtkCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RepeatAtkCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RepeatAtkCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006734AD
// FUNCTION: fn_15640
int SK_SO_CLOUD_KILL::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672872
// FUNCTION: fn_15615
int SK_SO_POISON_BUSTER::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673A7D
// FUNCTION: fn_15652
int SK_SO_STRIKING::GetPlusCRIpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusCRIpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (PlusCRIpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006735A5
// FUNCTION: fn_15642
int SK_SO_STRIKING::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673CE9
// FUNCTION: fn_15657
int SK_SO_STRIKING::GetReduceSPValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10030);
	return (ReduceSPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006727F6
// FUNCTION: fn_15614
int SK_SO_EARTHGRAVE::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672A62
// FUNCTION: fn_15619
int SK_SO_EARTHGRAVE::GetBloodingPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BloodingPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (BloodingPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067277A
// FUNCTION: fn_15613
int SK_SO_DIAMONDDUST::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672ADE
// FUNCTION: fn_15620
int SK_SO_DIAMONDDUST::GetColdPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ColdPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ColdPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067388D
// FUNCTION: fn_15648
int SK_SO_WARMER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673811
// FUNCTION: fn_15647
int SK_SO_VACUUM_EXTREME::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006728EE
// FUNCTION: fn_15616
int SK_SO_VARETYR_SPEAR::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673DE1
// FUNCTION: fn_15659
int SK_SO_VARETYR_SPEAR::GetStunPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StunPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (StunPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006726FE
// FUNCTION: fn_15612
int SK_SO_ARRULLO::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672BD6
// FUNCTION: fn_15622
int SK_SO_ARRULLO::GetDeepSleepPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DeepSleepPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DeepSleepPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672B5A
// FUNCTION: fn_15621
int SK_SO_ARRULLO::GetDeepSleepDelayTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DeepSleepDelayTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (DeepSleepDelayTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673621
// FUNCTION: fn_15643
int SK_SO_SUMMON_AGNI::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673AF9
// FUNCTION: fn_15653
int SK_SO_SUMMON_AGNI::GetReduceSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006732BD
// FUNCTION: fn_15636
int SK_SO_SUMMON_AGNI::GetItemID(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemIDTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (ItemIDTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006730CD
// FUNCTION: fn_15632
int SK_SO_SUMMON_AGNI::GetItemCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemCntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (ItemCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067369D
// FUNCTION: fn_15644
int SK_SO_SUMMON_AQUA::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673B75
// FUNCTION: fn_15654
int SK_SO_SUMMON_AQUA::GetReduceSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673339
// FUNCTION: fn_15637
int SK_SO_SUMMON_AQUA::GetItemID(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemIDTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (ItemIDTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673149
// FUNCTION: fn_15633
int SK_SO_SUMMON_AQUA::GetItemCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemCntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (ItemCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673795
// FUNCTION: fn_15646
int SK_SO_SUMMON_VENTUS::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673C6D
// FUNCTION: fn_15656
int SK_SO_SUMMON_VENTUS::GetReduceSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673431
// FUNCTION: fn_15639
int SK_SO_SUMMON_VENTUS::GetItemID(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemIDTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (ItemIDTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673241
// FUNCTION: fn_15635
int SK_SO_SUMMON_VENTUS::GetItemCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemCntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (ItemCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673719
// FUNCTION: fn_15645
int SK_SO_SUMMON_TERA::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673BF1
// FUNCTION: fn_15655
int SK_SO_SUMMON_TERA::GetReduceSPAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006733B5
// FUNCTION: fn_15638
int SK_SO_SUMMON_TERA::GetItemID(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemIDTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (ItemIDTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006731C5
// FUNCTION: fn_15634
int SK_SO_SUMMON_TERA::GetItemCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ItemCntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (ItemCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672FC3
// FUNCTION: fn_15630
int SK_SO_EL_SYMPATHY::GetIncMaxHPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncMaxHPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	if (in_SKLevel < 1 || in_SKLevel > 10)
		return 0;
	return (IncMaxHPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673048
// FUNCTION: fn_15631
int SK_SO_EL_SYMPATHY::GetIncMaxSPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncMaxSPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	if (in_SKLevel < 1 || in_SKLevel > 10)
		return 0;
	return (IncMaxSPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672F3E
// FUNCTION: fn_15629
int SK_SO_EL_SYMPATHY::GetIncATKMATKAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncATKMATKAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	if (in_SKLevel < 1 || in_SKLevel > 10)
		return 0;
	return (IncATKMATKAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672CCE
// FUNCTION: fn_15624
int SK_SO_EL_SYMPATHY::GetELSummonDecReduceSPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ELSummonDecReduceSPPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (ELSummonDecReduceSPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674285
// FUNCTION: fn_15670
int SK_SO_FIREWALK::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 1;
	if (ch->GetEffective(EFST_PROPERTYWALK, 0) == 2443)
	{
		result = 23;
		return 0;
	}
	int installed = ((CPC*)ch)->m_pcSkill.GetLimitedSkillNum(SKID_SO_FIREWALK);
	if (this->GetMaxInstallCellNum(level) <= installed)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00674007
// FUNCTION: fn_15664
int SK_SO_ELECTRICWALK::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 1;
	if (ch->GetEffective(EFST_PROPERTYWALK, 0) == 2444)
	{
		result = 23;
		return 0;
	}
	int installed = ((CPC*)ch)->m_pcSkill.GetLimitedSkillNum(SKID_SO_ELECTRICWALK);
	if (this->GetMaxInstallCellNum(level) <= installed)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00673EEB
// FUNCTION: fn_15661
int SK_SO_ARRULLO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(715, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SO_CLOUD_KILL, 715, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// 0x673e5d: the red gemstones are asked for when there is a cost
// OFFSET: 0x00673E5D
// FUNCTION: fn_15660
std::pair<bool, int> SK_SO_CLOUD_KILL::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const
{
	if (ch->GetType() == PC_TYPE && par != 0 && !((CActor*)ch)->IsExistItem(716, 2, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SO_CLOUD_KILL, 716, 2);
		return std::pair<bool, int>(false, 70);
	}
	int result = 10;
	if (!this->IsSpellConditionGratify(ch, target, level, result))
		return std::pair<bool, int>(false, result);
	return std::pair<bool, int>(true, 0);
}

// OFFSET: 0x00673F3D
// FUNCTION: fn_15662
int SK_SO_CLOUD_KILL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	CInstantVar* iv = &ch->m_InstantVar;
	unsigned long aid = ch->GetInstantVar(CInstantVar::SO_CLOUD_KILL_InstalledSkillAID);
	CCharacter* installed = CCharacterMgr::GetObj()->FindCharacter(aid, 3);
	if (installed != NULL && ((CSkill*)installed)->GetCreatorAID() == ch->GetAccountID())
		CCharacterMgr::GetObj()->SendMsg(ch, aid, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
	else
		(*iv)(CInstantVar::SO_CLOUD_KILL_InstalledSkillAID, 0);
	return 1;
}

// OFFSET: 0x00674345
// FUNCTION: fn_15672
int SK_SO_SPELLFIST::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !g_skillTypeInfoMgr.IsSkillCategory(((CPC*)ch)->GetSpellCasting(), 1))
		return 0;
	return 1;
}

// OFFSET: 0x00674178
// FUNCTION: fn_15668
int SK_SO_EL_CONTROL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->GetNpcElemental() == NULL)
	{
		result = 79;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067412F
// FUNCTION: fn_15667
int SK_SO_EL_ANALYSIS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && (ch->GetInstantVar(CInstantVar::SO_EL_ANALYSIS_DISASSEMBLY_WAIT_CNT) != 0 || ch->GetInstantVar(CInstantVar::SO_EL_ANALYSIS_COMBINATION_WAIT_CNT) != 0))
	{
		result = 23;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006742F1
// FUNCTION: fn_15671
int SK_SO_FIRE_INSIGNIA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(6360, level, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SO_FIRE_INSIGNIA, 6360, level);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00674517
// FUNCTION: fn_15677
int SK_SO_WATER_INSIGNIA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(6361, level, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SO_WATER_INSIGNIA, 6361, level);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067456B
// FUNCTION: fn_15678
int SK_SO_WIND_INSIGNIA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(6362, level, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SO_WIND_INSIGNIA, 6362, level);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00673FB3
// FUNCTION: fn_15663
int SK_SO_EARTH_INSIGNIA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(6363, level, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SO_EARTH_INSIGNIA, 6363, level);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006741AA
// FUNCTION: fn_15669
int SK_SO_EL_CURE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->m_Elemental.GetAID() != 0)
	{
		int a = 0, b = 0;
		ch->GetParameterValue(VAR_MAXHP, a);
		ch->GetParameterValue(VAR_HP, b);
		if ((double)b < (double)a * 0.1)
		{
			result = 2;
			return 0;
		}
		int c = 0, d = 0;
		ch->GetParameterValue(VAR_MAXSP, c);
		ch->GetParameterValue(VAR_SP, d);
		if ((double)d < (double)c * 0.1)
		{
			result = 1;
			return 0;
		}
		return 1;
	}
	result = 79;
	return 0;
}

// OFFSET: 0x006740DB
// FUNCTION: fn_15666
int SK_SO_EL_ACTION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->m_Elemental.GetAID() == 0)
	{
		result = 79;
		return 0;
	}
	if (target != NULL && target->IsTarget(ch, 0))
		return 1;
	result = 11;
	return 0;
}

// OFFSET: 0x00674377
// FUNCTION: fn_15673
int SK_SO_SUMMON_AGNI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int itemID = this->GetItemID(level);
		int count = this->GetItemCnt(level);
		if (((CPC*)ch)->GetItemCount((ITEMID)itemID) < count)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, this->m_SKID, itemID, count);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006743DF
// FUNCTION: fn_15674
int SK_SO_SUMMON_AQUA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int itemID = this->GetItemID(level);
		int count = this->GetItemCnt(level);
		if (((CPC*)ch)->GetItemCount((ITEMID)itemID) < count)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, this->m_SKID, itemID, count);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00674447
// FUNCTION: fn_15675
int SK_SO_SUMMON_TERA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int itemID = this->GetItemID(level);
		int count = this->GetItemCnt(level);
		if (((CPC*)ch)->GetItemCount((ITEMID)itemID) < count)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, this->m_SKID, itemID, count);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006744AF
// FUNCTION: fn_15676
int SK_SO_SUMMON_VENTUS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int itemID = this->GetItemID(level);
		int count = this->GetItemCnt(level);
		if (((CPC*)ch)->GetItemCount((ITEMID)itemID) < count)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, this->m_SKID, itemID, count);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00672DC7
// FUNCTION: fn_15626
int SK_SO_PSYCHIC_WAVE::GetGNDRange(short in_SKLevel)
{
	static STRUCT_SK_INTVALUE* GNDRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (GNDRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672D4A
// FUNCTION: fn_15625
int SK_SO_CLOUD_KILL::GetGNDRange(short in_SKLevel)
{
	static STRUCT_SK_INTVALUE* GNDRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (GNDRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672EC1
// FUNCTION: fn_15628
int SK_SO_WARMER::GetGNDRange(short in_SKLevel)
{
	static STRUCT_SK_INTVALUE* GNDRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (GNDRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672E44
// FUNCTION: fn_15627
int SK_SO_VACUUM_EXTREME::GetGNDRange(short in_SKLevel)
{
	static STRUCT_SK_INTVALUE* GNDRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (GNDRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006745BF
// FUNCTION: fn_15679
int SK_SO_EL_SYMPATHY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			FactorVAR::INDMINHISTORYvar& h = ((CPC*)sender)->m_fvarindminhistory_UseSkill_SPcost_Percent;
			h.Set(0x999, 0x99f, -GetELSummonDecReduceSPPercent(skLevel));
			h.Set(0x99a, 0x99f, -GetELSummonDecReduceSPPercent(skLevel));
			h.Set(0x99b, 0x99f, -GetELSummonDecReduceSPPercent(skLevel));
			h.Set(0x99c, 0x99f, -GetELSummonDecReduceSPPercent(skLevel));
		}
		break;
	case SM_RESET_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			FactorVAR::INDMINHISTORYvar& h = ((CPC*)sender)->m_fvarindminhistory_UseSkill_SPcost_Percent;
			h.Reset(0x999, 0x99f);
			h.Reset(0x99a, 0x99f);
			h.Reset(0x99b, 0x99f);
			h.Reset(0x99c, 0x99f);
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}
