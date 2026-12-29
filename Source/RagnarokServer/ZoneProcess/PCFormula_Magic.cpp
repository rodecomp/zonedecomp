// PCFormula_Magic.obj: a player's magic damage and heal amount (base build PDB).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "NPC.h"
#include "PCFormula_CommonSupport.h"
#include "PCFormula_MagicSupport.h"
#include "PCFormula_SkillAttackSupport.h"
#include "Skills/SK_AB_HIGHNESSHEAL.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "SkillID.h"




// OFFSET: 0x0057B331
// FUNCTION: fn_07944
int CPC::GetMagicAttackFinalDamage(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
	int in_Property)
{
	return GetMagicFinalDamage(in_cpTarget, in_Percent, in_HitPercent, in_SKID, in_Property);
}

// OFFSET: 0x0057B442
// FUNCTION: fn_07948
int CPC::GetMagicFinalDamage(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
	int in_Property)
{
	CPCFormula_MagicSupport formula(this);
	if (!formula.IsMagicATKHit(in_cpTarget))
		return 0;
	formula.PreWork_BeforeGetMagicFinalDamage(in_cpTarget, in_Percent, in_SKID);
	int damage = GetMagicFinalATKPower(in_cpTarget, in_Percent, in_HitPercent, in_SKID, 0, in_Property);
	formula.ModifyMagicFinalATKPowerByTargetMDEF(in_cpTarget, damage);
	formula.ModifyMagicFinalATKPower_AfterApplyTargetMDEF(in_cpTarget, damage, in_SKID);
	return damage;
}

// OFFSET: 0x0057B33A
// FUNCTION: fn_07945
int CPC::GetMagicAttackModifiedPower(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
	int in_BaseATK)
{
	int property = PROPERTY_NOTHING;
	if (0 != in_SKID)
	{
		CPCFormula_SkillAttackSupport formula(this);
		property = formula.GetSkillAttackProperty(0, g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID));
	}
	return GetMagicFinalATKPower(in_cpTarget, in_Percent, in_HitPercent, in_SKID, in_BaseATK, property);
}

// OFFSET: 0x0057B3C0
// FUNCTION: fn_07947
int CPC::GetMagicFinalATKPower(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
	int in_BaseATK, int in_Property)
{
	CPCFormula_MagicSupport formula(this);
	if (in_BaseATK == 0)
		in_BaseATK = GetMagicBaseATKPower(in_cpTarget);
	int atker = formula.GetMagicAtkerSTDValue(in_cpTarget, in_BaseATK, in_Property);
	int power = atker + in_BaseATK;
	int target = formula.GetMagicTargetSTDValue(in_cpTarget, power, in_SKID, in_Property);
	power = target + atker + in_BaseATK;
	int atkerSK = formula.GetMagicAtkerSKValue(in_cpTarget, power, in_SKID);
	return (formula.GetMagicTargetSKValue(in_cpTarget, atkerSK + power, in_SKID) + atkerSK + power) * in_Percent / 100;
}

// OFFSET: 0x0057B389
// FUNCTION: fn_07946
int CPC::GetMagicBaseATKPower(CCharacter* in_cpTarget)
{
	CPCFormula_MagicSupport formula(this);
	int statusPower = m_pcproperty->m_propertys.statusMagicPower;
	int power = statusPower + formula.GetMagicItemPower();
	formula.ModifyMagicBaseATKPower(power);
	return power;
}

// OFFSET: 0x0057B4B6
// FUNCTION: fn_07949
int CPC::GetMagicTargetSKValue(CCharacter* in_cpAttacker, int in_Value, unsigned short in_SKID)
{
	int result = 0;
	CPCFormula_CommonSupport formula(this);
	formula.Check_AddRaceTolerace(this, in_cpAttacker, in_Value, result);
	formula.Check_ClassAddDamageUSER(this, in_cpAttacker, in_Value, result);
	return result;
}

// OFFSET: 0x0057B4F7
// FUNCTION: fn_07950
int CPC::GetStatusMagicDef()
{
	if (m_fvarmin_SetNumMDEF.IsSet())
		return m_fvarmin_SetNumMDEF();
	return (int)(m_pcproperty->m_propertys.statusMDef * m_characterInfo.MDEFFluctuation / 100);
}

// OFFSET: 0x0057B23D
// FUNCTION: fn_07943
int CPC::GetItemMagicDef()
{
	if (m_fvarmin_SetNumItemMDEF.IsSet())
		return m_fvarmin_SetNumItemMDEF();
	if (GetEffective(EFST_DBARRIER, 0) != 0)
		return 90;
	if (GetEffective(EFST_DPUNISH, 0) == 1)
		return 0;
	int power = m_pcitemInventoryMgr.GetPlusPowerOfItem(0x80) + m_characterInfo.extMagicDefPower;
	if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE || m_characterPInfo.bodyState == BODYSTATE_FREEZING)
		return (int)(power * 125 / 100);
	power += GetEffective(EFST_ENDURE_MDEF, 0);
	const int value = (int)(m_fvarm_Item_MDEF_INC_Percent() / 100.0 * power + (double)(m_fvars_Item_MDEF_INC_Amount() + power)
		- m_fvarm_Item_MDEF_DEC_Percent() / 100.0 * power);
	return (int)(value < 0 ? 0 : value);
}

// OFFSET: 0x0057B096
// FUNCTION: fn_07941
void CPC::ApplyExtraMDEF(int& io_Value)
{
	int percent = m_characterInfo.MDEFPercent - 100;
	if (7 == GetBodyState())
		percent -= 25;
	io_Value = (int)((float)(io_Value * percent) / 100.0f + (float)io_Value);  // 0x57b0b9: in single precision
	io_Value = (int)((float)io_Value * m_characterInfo.extMDEFPercent / 100.0f);
	io_Value = (int)((float)(m_characterInfo.MDEFFluctuation * io_Value) / 100.0f);
	}

// OFFSET: 0x0057B11E
// FUNCTION: fn_07942
__int64 CPC::GetHealAmount(CCharacter* in_cpTarget, short in_SKLevel, unsigned short in_SKID)
{
	int level = in_SKID == SKID_AB_HIGHNESSHEAL ? 10 : in_SKLevel;
	const __int64 amount = (GetIntValue() + m_characterInfo.clevel) / 5 * level * 3;
	int percent = m_pcSkill.GetSkillLevel(SKID_HP_MEDITATIO, 0) * 2;
	percent += m_pcBattle.m_optionInfo.healSkillPercent;
	if (in_cpTarget->IsRightProperty(PROPERTY_UNDEAD) != 0 || in_cpTarget->GetEffective(EFST_PROPERTYUNDEAD, 0) != 0)
		percent += m_pcBattle.GetDamagePercent_SKID(in_SKID, 1);
	// 0x57b11e: in 64 bits (so is the original's result)
	__int64 heal = m_pcBattle.GetMagicATKPower(in_cpTarget, false) + percent * amount / 100 + amount;
	if (in_SKID == SKID_AB_HIGHNESSHEAL)
		heal = (__int64)(SK_AB_HIGHNESSHEAL::GetHealPercent(in_SKLevel) / 100.0 * heal);
	return heal;
}
