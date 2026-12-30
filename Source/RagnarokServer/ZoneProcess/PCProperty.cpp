// CPCProperty: a player's status and item powers, defences, flee, hit and attack motion
// time. Written from the cut in its function order.
#include "AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include <vector>
#include <algorithm>
#include <utility>
#include <math.h>
#include "PC.h"
#include "PCProperty.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "CharMTInfo.h"
#include "SkillTypeInfoMgr.h"
#include "PCStuff.h"
#include "MSGpar.h"
#include "fatsovector.h"
#include "ZoneEnums.h"
CPCProperty::CPCProperty(CPC* in_cpOwner)
{
	m_pc = in_cpOwner;
	this->Reset();
}

// OFFSET: 0x00569C14
// FUNCTION: fn_07513
void CPCProperty::Reset()
{
	memset(&m_propertys, 0, sizeof(m_propertys));
}

// OFFSET: 0x0056A660
// FUNCTION: fn_07525
void CPCProperty::UpdateStatusAttPower()
{
	int dex = m_pc->GetDexValue();
	int str = m_pc->GetStrValue();
	int luk = m_pc->GetLukValue();
	int clevel = m_pc->m_characterInfo.clevel;
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (weapon != NULL && weapon->IsRangeWeapon())
		m_propertys.statusAttPower = (int)(str / 5.0 + dex + luk / 3.0 + clevel * 0.25);
	else
		m_propertys.statusAttPower = (int)(dex / 5.0 + str + luk / 3.0 + clevel * 0.25);
	if (m_pc->GetITPEquipedWeapon() == NULL)
		this->UpdateItemAttPower();
}

// OFFSET: 0x0056A2E5
// FUNCTION: fn_07519
void CPCProperty::UpdateItemAttPower()
{
	int rhandPower = m_pc->GetPlusPowerOfItem(0x95);
	int lhandPower = m_pc->GetPlusPowerOfItem(0x96);
	bool isBow = false;
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (weapon != NULL && weapon->IsRangeWeapon())
		isBow = true;

	int weaponLevel = 1;

	m_propertys.rhandPowerMin = 0;
	m_propertys.rhandPowerMax = 0;
	m_propertys.lhandPowerMin = 0;
	m_propertys.lhandPowerMax = 0;

	if (rhandPower != 0)
	{
		if (weapon != NULL)
			weaponLevel = weapon->GetItemLevel();
		if (isBow)
		{
			const int stat = m_pc->GetDexValue();
			m_propertys.rhandPowerMin = (int)(rhandPower - weaponLevel * rhandPower * 5 / 100.0 + stat * rhandPower / 200.0);
			m_propertys.rhandPowerMax = (int)(rhandPower + weaponLevel * rhandPower * 5 / 100.0 + stat * rhandPower / 200.0);
		}
		else
		{
			const int stat = m_pc->GetStrValue();
			m_propertys.rhandPowerMin = (int)(rhandPower - weaponLevel * rhandPower * 5 / 100.0 + stat * rhandPower / 200.0);
			m_propertys.rhandPowerMax = (int)(rhandPower + weaponLevel * rhandPower * 5 / 100.0 + stat * rhandPower / 200.0);
		}
	}

	if (lhandPower != 0)
	{
		IVItEquipItem* item = m_pc->GetEquipItem(LOCATION_LARM);
		if (item == NULL)
			return;
		CITP* itp = g_itpMgr.GetITP(item->GetID());
		if (itp == NULL || itp->GetType() != TYPE_WEAPON)
			return;
		int weaponLevel = itp->GetItemLevel();
		if (isBow)
		{
			const int stat = m_pc->GetDexValue();
			m_propertys.lhandPowerMin = (int)(lhandPower - weaponLevel * lhandPower * 5 / 100.0 + stat * lhandPower / 200.0);
			m_propertys.lhandPowerMax = (int)(lhandPower + weaponLevel * lhandPower * 5 / 100.0 + stat * lhandPower / 200.0);
		}
		else
		{
			const int stat = m_pc->GetStrValue();
			m_propertys.lhandPowerMin = (int)(lhandPower - weaponLevel * lhandPower * 5 / 100.0 + stat * lhandPower / 200.0);
			m_propertys.lhandPowerMax = (int)(lhandPower + weaponLevel * lhandPower * 5 / 100.0 + stat * lhandPower / 200.0);
		}
	}
}

// OFFSET: 0x0056A719
// FUNCTION: fn_07526
void CPCProperty::UpdateStatusDef()
{
	int value;
	if (m_pc->m_fvarmin_SetNumDEF.IsSet())
		value = m_pc->m_fvarmin_SetNumDEF();
	else
	{
		int level = m_pc->m_characterInfo.clevel;
		int vit = m_pc->GetVitValue();
		int agi = m_pc->GetAgiValue();
		int effect = m_pc->GetEffective(EFST_ANGELUS, 0);
		if (effect != 0)
			vit += effect * vit / 100;
		effect = m_pc->GetEffective(EFST_PROVOKE, 0);
		if (effect != 0)
		{
			if (effect > 10)
				effect = 10;
			vit += (effect + 1) * vit * -5 / 100;
		}
		value = (int)((vit + level) * 0.5 + agi / 5.0);
	}
	m_propertys.statusDef = value;
}

// OFFSET: 0x0056A850
// FUNCTION: fn_07528
void CPCProperty::UpdateStatusMagicPower()
{
	const int level = m_pc->m_characterInfo.clevel;
	const int intValue = m_pc->GetIntValue();
	const int dexValue = m_pc->GetDexValue();
	const int lukValue = m_pc->GetLukValue();
	m_propertys.statusMagicPower = intValue + intValue / 2 + (lukValue / 3 + dexValue / 5) + level / 4;
}

// OFFSET: 0x0056A7CC
// FUNCTION: fn_07527
void CPCProperty::UpdateStatusMagicDef()
{
	int value;
	if (m_pc->m_fvarmin_SetNumMDEF.IsSet())
		value = m_pc->m_fvarmin_SetNumMDEF();
	else
	{
		const int level = m_pc->m_characterInfo.clevel;
		const int intValue = m_pc->GetIntValue();
		const int vit = m_pc->GetVitValue();
		const int dex = m_pc->GetDexValue();
		value = (int)(level * 0.25 + intValue + (dex + vit) / 5.0);
	}
	m_propertys.statusMDef = value;
}

void CPCProperty::UpdateStatusMagicPowerReduce()
{
	m_propertys.statusMPowerReduce = (m_pc->GetAgiValue() + m_pc->GetLukValue()) / 10;
}

// OFFSET: 0x0056A4A7
// FUNCTION: fn_07520
void CPCProperty::UpdateItemMagicPower()
{
	int power = m_pc->m_pcitemInventoryMgr.GetPlusPowerOfItem(0xc4);
	m_propertys.itemMPowerMin = 0;
	m_propertys.itemMPowerMax = 0;
	int weaponLevel = 1;
	if (power != 0)
	{
		CITP* weapon = m_pc->GetITPEquipedWeapon();
		if (weapon != NULL)
			weaponLevel = weapon->GetItemLevel();
		int variance = weaponLevel * power * 10 / 100;
		m_propertys.itemMPowerMin = power - variance;
		m_propertys.itemMPowerMax = power + variance;
	}
}

// OFFSET: 0x0056A294
// FUNCTION: fn_07518
void CPCProperty::UpdateCriticalSuccessValue()
{
	const int level = m_pc->m_characterInfo.clevel;
	const int luk = m_pc->GetLukValue();
	const int criPercent = m_pc->m_characterInfo.criPercent;
	const int effect = m_pc->GetEffective(EFST_EXPLOSIONSPIRITS, 0);
	m_propertys.criticalSuccess = level / 10 + (luk * 3 + criPercent + effect) + 10;
}

// OFFSET: 0x0056A26C
// FUNCTION: fn_07517
void CPCProperty::UpdateCriticalDef()
{
	const int level = m_pc->m_characterInfo.clevel;
	const int luk = m_pc->GetLukValue();
	m_propertys.criticalDef = level / 15 + 2 * luk;
}

namespace
{
	// a fixed flee overrides the formula
	// OFFSET: 0x0056970F
	// FUNCTION: fn_07508
	bool EXCEPTION_UpdateAvoidableSucPerOnClient_FixedFlee(CPC* in_cpPC, int& out_Value)
	{
		if (in_cpPC->GetEffective(EFST_TINDER_BREAKER, 0) != 0)
		{
			out_Value = 0;
			return true;
		}
		int value = in_cpPC->GetEffective(EFST_OVERED_BOOST, 0);
		if (value != 0)
		{
			out_Value = value;
			return true;
		}
		return false;
	}
}

// OFFSET: 0x0056A129
// FUNCTION: fn_07516
void CPCProperty::UpdateAvoidableSucPerOnClient()
{
	if (EXCEPTION_UpdateAvoidableSucPerOnClient_FixedFlee(m_pc, m_propertys.basicAvoidance) == true)
		return;

	int clevel = m_pc->m_characterInfo.clevel;
	int agi = m_pc->GetAgiValue();
	int luk = m_pc->GetLukValue();
	int skLevel = m_pc->m_pcSkill.GetSkillLevel(SKID_TF_MISS, 0);
	int skillBonus = 0;
	if (skLevel != 0)
	{
		skillBonus = g_skillTypeInfoMgr.SendMsg(NULL, SKID_TF_MISS, 0xe, skLevel, 0, 0, MSGpar::CVar());
		int category = CPC::GetCategorySecondJob(m_pc->m_characterInfo.job);
		if (category == 0x11 || category == 0xc)
			skillBonus += skLevel;
	}

	int skLevel2 = m_pc->m_pcSkill.GetSkillLevel(SKID_MO_DODGE, 0);
	int skillBonus2 = 0;
	if (skLevel2 != 0)
		skillBonus2 = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_MO_DODGE, 0xe, skLevel2, 0, 0, MSGpar::CVar());
	const int penalty = (m_pc->GetEffective(EFST_SPIDERWEB, 0) != 0) ? 50 : 0;
	const short dodge = m_pc->m_characterInfo.extDodgePercent;
	const int buff = m_pc->m_charBuff2.GetParameterValue(VAR_BASICAVOIDANCE);

	m_propertys.basicAvoidance = clevel + agi + luk / 5 + dodge - penalty + buff + skillBonus2 + skillBonus + 100;
	m_propertys.basicAvoidance -= m_propertys.basicAvoidance * this->GetAvoidDecPercent() / 100;
}

// OFFSET: 0x005697C8
// FUNCTION: fn_07510
int CPCProperty::GetAvoidDecPercent()
{
	fatsovector<int> list(6);
	list.push_back((m_pc->GetHealthState() & HEALTHSTATE_FEAR) ? 20 : 0);
	list.push_back((m_pc->GetEffective(EFST_PARALYSE, 0) != 0) ? 10 : 0);
	list.push_back(m_pc->GetEffective(EFST_INFRAREDSCAN, 0));
	list.push_back((m_pc->GetHealthState() & HEALTHSTATE_BLIND) ? 25 : 0);
	list.push_back((m_pc->GetEffective(EFST_PYREXIA, 0) != 0) ? 25 : 0);
	list.push_back((m_pc->GetEffective(EFST_FIRE_EXPANSION_TEAR_GAS, 0) != 0) ? 50 : 0);
	return *std::max_element(list.begin(), list.end());
}

// OFFSET: 0x005698ED
// FUNCTION: fn_07511
int CPCProperty::GetBasicHitDecPercent()
{
	std::vector<short> list;
	list.push_back((m_pc->GetHealthState() & HEALTHSTATE_FEAR) ? 20 : 0);
	list.push_back((m_pc->GetEffective(EFST_FIRE_EXPANSION_TEAR_GAS, 0) != 0) ? 50 : 0);
	list.push_back((m_pc->GetEffective(EFST_PARALYSE, 0) != 0) ? 10 : 0);
	list.push_back((short)m_pc->GetEffective(EFST_INFRAREDSCAN, 0));
	list.push_back((m_pc->GetHealthState() & HEALTHSTATE_BLIND) ? 25 : 0);
	list.push_back((m_pc->GetEffective(EFST_PYREXIA, 0) != 0) ? 25 : 0);
	return *std::max_element(list.begin(), list.end());
}

// OFFSET: 0x00569C25
// FUNCTION: fn_07514
void CPCProperty::UpdateAttSucPercentOnClient()
{
	int clevel = m_pc->m_characterInfo.clevel;
	int dex = m_pc->GetDexValue();
	int luk = m_pc->GetLukValue();
	CPC* const pc = m_pc;
	const short hit = pc->m_characterInfo.hitPercent;
	const int bonus = pc->m_charBuff2.GetParameterValue(VAR_HITSUCCESSVALUE) + pc->GetEffective(EFST_LKCONCENTRATION, 0);
	m_propertys.basicHit = clevel + dex + luk / 3 + hit + bonus + 175;
	m_propertys.basicHit -= m_propertys.basicHit * this->GetBasicHitDecPercent() / 100;
}

namespace
{
	// a fixed attack speed overrides the formula
	// OFFSET: 0x005696E0
	// FUNCTION: fn_07507
	std::pair<bool, int> EXCEPTION_ModifyAttackMotionTime_FixedASPD(CPC* in_cpPC)
	{
		int value = in_cpPC->GetEffective(EFST_OVERED_BOOST, 1);
		if (value != 0)
			return std::pair<bool, int>(true, value);
		return std::pair<bool, int>(false, 0);
	}

	// names ours
	template <class T> __forceinline T MaxOf(T a, T b) { return b < a ? a : b; }
	template <class T> __forceinline T MinOf(T a, T b) { return b > a ? a : b; }

	// OFFSET: 0x00569A15
	// FUNCTION: fn_07512
	float ModifyAttackMotionTime(CPC* in_cpPC, const int in_Level, float in_ASPD)
	{
		std::pair<bool, int> fixed = EXCEPTION_ModifyAttackMotionTime_FixedASPD(in_cpPC);
		if (fixed.first == true)
			return (float)fixed.second;

		float result = in_cpPC->GetEffective(EFST_FIGHTINGSPIRIT, 2) + in_ASPD;
		if (in_cpPC->GetEffectState() & EFFECTSTATE_CHICKEN)
			result = (float)((in_cpPC->m_pcSkill.GetSkillLevel(SKID_KN_CAVALIERMASTERY, 0) + 5) * 10 * result / AEGIS_F7(100.0));

		if (DragonStuff::IsMount(in_cpPC->GetEffectState(), DragonStuff::KINDMASK_ALL))
		{
			const int level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_RK_DRAGONTRAINING, 0);
			int percent = 0;
			if (level == 0)
				percent = 75;
			else
				g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RK_DRAGONTRAINING, 0x2719, level, percent);
			result = (float)(percent * result / AEGIS_F7(100.0));
		}

		int slow = in_cpPC->GetAttackSlowValue();
		slow += in_cpPC->m_charBuff2.GetParameterValue(VAR_PLUSASPDPERCENT);
		float room = MaxOf(2.0f, (float)(AEGIS_F7(195.0) - result));
		result = (float)(slow * room / 100.0 + result);

		if (in_cpPC->m_pcSkill.m_spellCastingSKID != 0)
		{
			const int level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SA_FREECAST, 0);
			if (level != 0)
				result = (float)((level + 10) * 5 * result / AEGIS_F7(100.0));
		}

		int effect = in_cpPC->GetEffective(EFST_DEFENDER, 0);
		if (effect != 0)
			result = (float)((effect + 15) * 5 * result / AEGIS_F7(100.0));

		result = MaxOf<float>(0, result);
		result = in_cpPC->m_characterInfo.plusAttackSpeed + result;

		if (in_Level <= 99)
			result = MinOf(190.0f, result);
		else
			result = MinOf(193.0f, result);
		return result;
	}
}

// OFFSET: 0x00569CBE
// FUNCTION: fn_07515
void CPCProperty::UpdateAttackMotionTime()
{
	int myJob = m_pc->m_characterInfo.job;
	CITP* rightWeapon = NULL;
	CITP* leftWeapon = NULL;
	IVItEquipItem* item = m_pc->GetEquipItem(LOCATION_RARM);
	if (item != NULL)
		rightWeapon = g_itpMgr.GetITP(item->GetID());
	item = m_pc->GetEquipItem(LOCATION_LARM);
	if (item != NULL)
		leftWeapon = g_itpMgr.GetITP(item->GetID());
	double firstASPD;

	if (rightWeapon != NULL && rightWeapon->IsRangeWeapon())
	{
		int WeaponASPD = g_charMTInfo.GetAttackMT(myJob, rightWeapon->GetClass());
		int shieldMT = (leftWeapon != NULL && !leftWeapon->IsWeapon()) ? g_charMTInfo.GetAttackMT(myJob, 100) : 0;
		int myAGI = __max(1, m_pc->GetAgiValue());
		int myDEX = __max(1, m_pc->GetDexValue());
		firstASPD = ((194 - shieldMT - WeaponASPD)
			+ sqrt((myAGI / 1.09) * sqrt((float)myAGI) / sqrt(myAGI / 220.0) + myDEX * 0.25) / 7.0 * 6.0 * __min(1.0, WeaponASPD / 50.0));
	}
	else if (leftWeapon != NULL && leftWeapon->IsWeapon() && !(rightWeapon != NULL && rightWeapon->IsBothHandWeapon()))
	{
		int RightHandWeaponASPD = g_charMTInfo.GetAttackMT(myJob, (rightWeapon != NULL) ? rightWeapon->GetClass() : 0);
		int LeftHandWeaponASPD = g_charMTInfo.GetAttackMT(myJob, leftWeapon->GetClass());
		int myAGI = __max(1, m_pc->GetAgiValue());
		int myDEX = __max(1, m_pc->GetDexValue());
		firstASPD = ((194.0 - (LeftHandWeaponASPD * 0.25 + RightHandWeaponASPD))
			+ sqrt((myAGI / 1.09) * sqrt((float)myAGI) / sqrt(myAGI / 220.0) + myDEX * 0.25) / 10.0 * 9.0);
	}
	else
	{
		int WeaponASPD = g_charMTInfo.GetAttackMT(myJob, (rightWeapon != NULL) ? rightWeapon->GetClass() : 0);
		int shieldMT = (leftWeapon != NULL && !leftWeapon->IsWeapon()) ? g_charMTInfo.GetAttackMT(myJob, 100) : 0;
		int myAGI = __max(1, m_pc->GetAgiValue());
		int myDEX = __max(1, m_pc->GetDexValue());
		firstASPD = ((194 - shieldMT - WeaponASPD)
			+ sqrt((myAGI / 1.08) * sqrt((float)myAGI) / sqrt(myAGI / 220.0) + myDEX * 0.25) / 7.0 * 6.0 * __min(1.0, WeaponASPD / 50.0));
	}

	int haste = this->GetAttackMotionTime_STD();
	const float& baseASPD = (float)firstASPD;
	const float& bonusASPD = (float)((200.0f - baseASPD) * (haste / 100.0));
	const float secondASPD = baseASPD + bonusASPD;
	m_propertys.attackMotionTime
		= (200 - (int)ModifyAttackMotionTime(m_pc, m_pc->m_characterInfo.clevel, secondASPD)) * 10;
}

// OFFSET: 0x00569756
// FUNCTION: fn_07509
int CPCProperty::GetAttackMotionTime_STD()
{
	int value = m_pc->GetAttackHasteValue1() + m_pc->GetAttackHasteValue2();
	value += (m_pc->GetSkillLevel(SKID_GS_SINGLEACTION, 0) + 1) / 2;
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (weapon != NULL && weapon->GetClass() == WEAPONTYPE_BOOK)
	{
		const int level = m_pc->GetSkillLevel(SKID_SA_ADVANCEDBOOK, 0);
		if (level != 0)
			value += (level - 1) / 2 + 1;
	}
	return value;
}

// OFFSET: 0x0056A5B7
// FUNCTION: fn_07524
void CPCProperty::UpdateNotifyItemPower()
{
	// the four bonuses are read before the effects
	const int power95 = m_pc->GetPlusPowerOfItem(0x95);
	const int power97 = m_pc->GetPlusPowerOfItem(0x97);
	const int power96 = m_pc->GetPlusPowerOfItem(0x96);
	const int power98 = m_pc->GetPlusPowerOfItem(0x98);
	m_propertys.notifyItemPower = (const int)(m_pc->GetEffective(EFST_STRIKING, 0) + m_pc->GetEffective(EFST_IMPOSITIO, 0)) + m_pc->m_characterInfo.extAttPower + power98 + power96 + power97 + power95;
}

// OFFSET: 0x0056A593
// FUNCTION: fn_07523
void CPCProperty::UpdateNotifyItemMPower()
{
	const int power = m_pc->GetPlusPowerOfItem(0xc4);
	m_propertys.notifyItemMPower = m_pc->m_characterInfo.extAttMPower + power;
}

// OFFSET: 0x0056A4FF
// FUNCTION: fn_07521
void CPCProperty::UpdateNotifyItemDef()
{
	int value;
	if (m_pc->m_fvarmin_SetNumItemDEF.IsSet())
		value = m_pc->m_fvarmin_SetNumItemDEF();
	else
	{
		const int power7f = m_pc->m_pcitemInventoryMgr.GetPlusPowerOfItem(0x7f);
		const int power83 = m_pc->m_pcitemInventoryMgr.GetPlusPowerOfItem(0x83);
		value = m_pc->m_characterInfo.plusDEF + power83 + power7f;
	}
	m_propertys.notifyItemDef = value;
}

// OFFSET: 0x0056A549
// FUNCTION: fn_07522
void CPCProperty::UpdateNotifyItemMDef()
{
	int value = m_pc->m_fvarmin_SetNumItemMDEF();
	if (m_pc->m_fvarmin_SetNumItemMDEF.IsSet())
	{
		m_propertys.notifyItemMDef = value;
		return;
	}
	const int itemPower = m_pc->m_pcitemInventoryMgr.GetPlusPowerOfItem(0x80);
	m_propertys.notifyItemMDef = m_pc->GetEffective(EFST_ENDURE_MDEF, 0) + m_pc->m_characterInfo.extMagicDefPower + itemPower;
}
