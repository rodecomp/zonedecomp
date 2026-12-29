// NPCFormula_Magic.obj: an NPC's magic damage (base build PDB).
#include "PC.h"
#include "NPC.h"
#include "ZoneEnums.h"
#include "NPCFormula_MagicSupport.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"

// OFFSET: 0x005777A8
// FUNCTION: fn_07868
int CNPC::GetMagicAttackFinalDamage(CCharacter* target, int percent, int hitPercent, unsigned short skill, int property)
{
	return GetMagicFinalDamage(target, percent, hitPercent, skill, property);
}

// OFFSET: 0x00577854
// FUNCTION: fn_07871
int CNPC::GetMagicFinalDamage(CCharacter* target, int percent, int hitPercent, unsigned short skill, int property)
{
	CNPCFormula_MagicSupport formula(this);
	if (!formula.IsMagicATKHit(target))
		return 0;
	int damage = GetMagicFinalATKPower(target, percent, hitPercent, skill, 0, property);
	formula.ModifyMagicFinalATKPowerByTargetMDEF(target, damage);
	formula.ModifyMagicFinalATKPower_AfterApplyTargetMDEF(target, damage, skill);
	return damage;
}

// OFFSET: 0x005777B1
// FUNCTION: fn_07869
int CNPC::GetMagicAttackModifiedPower(CCharacter* target, int percent, int hitPercent, unsigned short skill, int baseATK)
{
	return GetMagicFinalATKPower(target, percent, hitPercent, skill, baseATK, -1);  // 0x5777b1
}

// OFFSET: 0x005777CE
// FUNCTION: fn_07870
int CNPC::GetMagicFinalATKPower(CCharacter* target, int percent, int hitPercent, unsigned short skill, int baseATK, int)
{
	CNPCFormula_MagicSupport formula(this);
	percent += m_characterInfo.MATKPercent - 100;
	if (baseATK == 0)
		baseATK = GetMagicAttPower();
	const int property = g_skillTypeInfoMgr.GetProperty(skill);
	const int atker = formula.GetMagicAtkerSTDValue(target, baseATK, property);
	int power = formula.GetMagicTargetSTDValue(target, baseATK + atker, skill, property) + atker + baseATK;
	return (formula.GetMagicTargetSKValue(target, power, skill) + power) * percent / 100;
}

// OFFSET: 0x005776A6
// FUNCTION: fn_07866
int CNPC::GetItemMagicDef()
{
	if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE || m_characterPInfo.bodyState == BODYSTATE_FREEZING)
		return m_characterInfo.mdef * 125 / 100;
	if (GetEffective(EFST_NOACTION, 0) == 4)
		return m_characterInfo.mdef * 2;
	// 0x5776d8: the states' amount and percents
	const int value = (int)((double)m_fvarm_Item_MDEF_INC_Percent() / 100.0 * m_characterInfo.mdef + (m_fvars_Item_MDEF_INC_Amount() + m_characterInfo.mdef)
		- (double)m_fvarm_Item_MDEF_DEC_Percent() / 100.0 * m_characterInfo.mdef);
	return value < 0 ? 0 : value;
}

// OFFSET: 0x005778BA
// FUNCTION: fn_07872
int CNPC::GetStatusMagicDef()
{
	int def = (m_characterInfo.clevel + m_characterInfo.Int) / 4;
	if (GetEffective(EFST_STEELBODY, 0) != 0)
		def = 90;
	return def;
}

// OFFSET: 0x0057774A
// FUNCTION: fn_07867
int CNPC::GetMagicAttPower()
{
	int level = m_characterInfo.clevel;
	int intMagic = m_characterInfo.Int;
	int minPower = m_characterInfo.atk2 * 7 / 10;
	int maxPower = m_characterInfo.atk2 * 13 / 10;
	if (minPower == 0)
		minPower = 1;
	if (maxPower == 0)
		maxPower = 1;
	const int power = GetServerRandom(minPower, maxPower) + intMagic + level;
	return power + m_fvarshistory_ItemMATK_Amount.m_Value;
}

// OFFSET: 0x00577670
// FUNCTION: fn_07865
void CNPC::ApplyExtraMDEF(int& value)
{
	int percent = m_characterInfo.MDEFPercent - 100;
	if (7 == GetBodyState())
		percent -= 25;
	value += value * percent / 100;
}

// no monster takes more or less from one skill (folded with the other functions that return 0, ret 0xc)
// FOLDED: fn_01385
int CNPC::GetMagicTargetSKValue(CCharacter*, int, unsigned short)
{
	return 0;
}

// OFFSET: 0x0056EC53
// FUNCTION: fn_07629
int CNPC::GetPhysicsTargetSKValue(CCharacter*, unsigned short, int, int)
{
	return 0;
}
