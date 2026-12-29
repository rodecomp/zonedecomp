// NPCFormula_MagicSupport.obj: an NPC's magic damage formula steps (base build PDB).
#include "../shared/AegisChanges.h"
#include "ZoneEnums.h"
#include "PC.h"
#include "NPCFormula_MagicSupport.h"

// OFFSET: 0x005778EA
// FUNCTION: fn_07873
int CNPCFormula_MagicSupport::GetMagicAtkerSTDValue(CCharacter* target, int a, int b)
{
	int value = 0;
	Check_SPIDERWEB(target, a, value, b);
	return value;
}

// OFFSET: 0x00577959
// FUNCTION: fn_07875
int CNPCFormula_MagicSupport::GetMagicTargetSTDValue(CCharacter* target, int value, unsigned short skill, int b)
{
	int result = 0;
	if (target->GetType() == PC_TYPE)
		result = static_cast<CPC*>(target)->GetTargetSTDValue(m_npc, value, skill, b, true);  // base pushes 1 (audit67)
	else if (target->IsActor())
		result = static_cast<CNPC*>(target)->GetTargetSTDValue(m_npc, value, skill, b);
	return result;
}

// OFFSET: 0x0057790B
// FUNCTION: fn_07874
int CNPCFormula_MagicSupport::GetMagicTargetSKValue(CCharacter* target, int value, unsigned short skill)
{
	int result = 0;
	if (target->GetType() == PC_TYPE)
		result = static_cast<CPC*>(target)->GetMagicTargetSKValue(m_npc, value, skill);
	else if (target->IsActor())
		result = static_cast<CNPC*>(target)->GetMagicTargetSKValue(m_npc, value, skill);
	return result;
}

// OFFSET: 0x005779B0
// FUNCTION: fn_07876
void CNPCFormula_MagicSupport::ModifyMagicFinalATKPowerByTargetMDEF(CCharacter* target, int& damage)
{
	damage = static_cast<CActor*>(m_npc)->GetModifiedDamageByTargetMDEF(target, damage, 1);
}

// OFFSET: 0x005779D0
// FUNCTION: fn_07877
void CNPCFormula_MagicSupport::ModifyMagicFinalATKPower_AfterApplyTargetMDEF(CCharacter* target, int& damage,
	unsigned short skill)
{
	damage -= target->m_fvars_FinalDamage_DEC_Amount();  // m_fvars_FinalDamage_DEC_Amount's sum
	damage = damage > 0 ? damage : 0;
	int percent = GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, skill);
	if (percent != 100)
		damage = damage * percent / 100;
}
