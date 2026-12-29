// PCFormula_MagicSupport.obj: a player's magic damage formula steps (base build PDB).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "PCFormula_MagicSupport.h"
#include "NPC.h"
#include "CRACE_INFO.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include <map>
#include "ZoneEnums.h"

// OFFSET: 0x0057B877
// FUNCTION: fn_07956
void CPCFormula_MagicSupport::PreWork_BeforeGetMagicFinalDamage(CCharacter* target, int& damage, int skill)
{
	damage += m_pc->m_characterInfo.MATKPercent - 100;
	int targetRace;
	target->GetParameterValue(VAR_RACE, targetRace);
	if (targetRace == RACETYPE_DRAGON)
		damage += m_pc->m_pcSkill.GetSkillLevel(SKID_SA_DRAGONOLOGY, 1) * 2;
	damage += m_pc->m_fvarind_Appoint_Skill_MATK_Percent(skill);
}

// OFFSET: 0x0057B72E
// FUNCTION: fn_07953
int CPCFormula_MagicSupport::GetMagicItemPower()
{
	int power;
	if (m_pc->GetEffective(EFST_RECOGNIZEDSPELL, 0) != 0 || m_pc->GetEffective(EFST_ITEM_MATKMAX, 0) != 0)
		power = m_pc->m_pcproperty->m_propertys.itemMPowerMax;
	else if (m_pc->GetEffective(EFST_ITEM_MATKMIN, 0) != 0)
		power = m_pc->m_pcproperty->m_propertys.itemMPowerMin;
	else
		power = GetServerRandom(m_pc->m_pcproperty->m_propertys.itemMPowerMin, m_pc->m_pcproperty->m_propertys.itemMPowerMax);
	power += m_pc->GetRandomRefinePower(2);
	return m_pc->m_fvarshistory_ItemMATK_Amount.m_Value + power;
}

// OFFSET: 0x0057B7B8
// FUNCTION: fn_07954
void CPCFormula_MagicSupport::ModifyMagicBaseATKPower(int& power)
{
	const int effect = m_pc->GetEffective(EFST_MAGICPOWER, 0);
	if (effect != 0 && (effect & 0xffffff00) != 0)
	{
		const int basePower = power;
		power = basePower * ((m_pc->GetEffective(EFST_MAGICPOWER, 0) & 0xff) + 100) / 100;
	}
}

#define PC_JOB_MAGIC_BONUS(pc) (((CPC*)(pc))->m_pcBattle.m_magicDamagePercent_MON[1])

// OFFSET: 0x0057B5D0
// FUNCTION: fn_07952
int CPCFormula_MagicSupport::GetMagicAtkerSTDValue(CCharacter* target, int value, int a)
{
	int bonus = 0;
	int out = 0;
	int basePower = m_pc->GetEffective(EFST_PLUSMAGICPOWER, 0);
	basePower += m_pc->m_characterInfo.extAttMPower + m_pc->m_pcSkill.GetNumOfSouls() * 3;
	const int& base = basePower;
	if (m_pc->m_characterInfo.extMagicAtkPercent != 0)
		bonus = (value + base) * m_pc->m_characterInfo.extMagicAtkPercent / 100;
	int scale = 0;
	target->GetParameterValue(VAR_SCALE, scale);
	const int scalePercent = m_pc->m_fvarind_AttackMDamagePercent_Scale(scale);
	if (scalePercent != 0)
		bonus += (base + bonus + value) * scalePercent / 100;
	if (m_pc->m_pcBattle.m_magicDamagePercent_MON[1].size() > 0)
	{
		int job;
		target->GetParameterValue(VAR_JOB, job);
		std::map<unsigned short, int>::iterator it = m_pc->m_pcBattle.m_magicDamagePercent_MON[1].find((unsigned short)job);
		if (it != m_pc->m_pcBattle.m_magicDamagePercent_MON[1].end())
			bonus += (base + bonus + value) * it->second / 100;
	}
	int targetProperty = 0;
	target->GetParameterValue(VAR_CURRENTSTATE, targetProperty);
	targetProperty = targetProperty % 10;
	bonus += (base + bonus + value) * m_pc->m_fvarind_AttackMDamagePercent_Property(targetProperty) / 100;
	CActorFormula_CommonSupport::Check_SPIDERWEB(target, out + bonus + base + value, out, a);
	return out + bonus + base;
}

// FOLDED: fn_07875
int CPCFormula_MagicSupport::GetMagicTargetSTDValue(CCharacter* target, int value, unsigned short skill, int a)
{
	int result = 0;
	if (target->GetType() == PC_TYPE)
		result = static_cast<CPC*>(target)->GetTargetSTDValue(m_pc, value, skill, a, true);
	else if (target->IsActor())
		result = static_cast<CNPC*>(target)->GetTargetSTDValue(m_pc, value, skill, a);
	return result;
}

// FOLDED: fn_07874
int CPCFormula_MagicSupport::GetMagicTargetSKValue(CCharacter* target, int value, unsigned short skill)
{
	int result = 0;
	if (target->GetType() == PC_TYPE)
		result = static_cast<CPC*>(target)->GetMagicTargetSKValue(m_pc, value, skill);
	else if (target->IsActor())
		result = static_cast<CNPC*>(target)->GetMagicTargetSKValue(m_pc, value, skill);
	return result;
}

// OFFSET: 0x0057B51E
// FUNCTION: fn_07951
int CPCFormula_MagicSupport::GetMagicAtkerSKValue(CCharacter* target, int value, unsigned short skill)
{
	int size = 0;
	int power = 0;
	target->GetParameterValue(VAR_CLASS, size);
	int raceInfo = m_pc->GetRaceInfo(target, CRACE_INFO::FIELD_PLUSMDAMAGEPERCENT, 0);
	if (raceInfo != 0)
		power += raceInfo * value / 100.0;
	int sizeBonus = (short)m_pc->m_characterInfo.classInfo[size * 3 + 1];
	if (sizeBonus != 0)
		power += (value + power) * sizeBonus / 100;
	int passive = m_pc->m_pcSkill.GetPassiveSkillPlusAttackPowerbyPercent(m_pc->GetITPEquipedWeapon(), target, skill);
	return power + (passive - 100) * (value + power) / 100;
}

// FOLDED: fn_07876
void CPCFormula_MagicSupport::ModifyMagicFinalATKPowerByTargetMDEF(CCharacter* target, int& damage)
{
	damage = static_cast<CActor*>(m_pc)->GetModifiedDamageByTargetMDEF(target, damage, 1);
}

// OFFSET: 0x0057B805
// FUNCTION: fn_07955
void CPCFormula_MagicSupport::ModifyMagicFinalATKPower_AfterApplyTargetMDEF(CCharacter* target, int& damage,
	unsigned short skill)
{
	damage -= target->m_fvars_FinalDamage_DEC_Amount();  // m_fvars_FinalDamage_DEC_Amount's sum
	damage = damage > 0 ? damage : 0;
	int percent = GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, skill);
	if (percent != 100)
		damage = damage * percent / 100;
	if (target->GetEffective(EFST_COLD, 0) != 0 && g_skillTypeInfoMgr.GetProperty(skill) == 4)
		damage = damage * 150 / 100;
}
