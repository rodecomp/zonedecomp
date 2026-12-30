// ActorFormula_CommonSupport.obj: the formula helpers every actor's damage formulas share (base build PDB). Logic
// checked against the cut (formula46, #240); LTCG passes most arguments in registers and drops unused ones.
#include "AegisBuilds.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "NPC.h"
#include "Skill.h"
#include "PCBattle.h"
#include "PCSkill.h"
#include "CRACE_INFO.h"
#include "CharacterMgr.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "Skills/SK_LG_REFLECTDAMAGE.h"
#include "ZoneProcessStuff.h"
#include <vector>
#include <algorithm>
#include <set>
#include "ZoneEnums.h"
#include "PCFormula_PhysicsSupport.h"
#include <set>

namespace
{
// OFFSET: 0x005766F4
// FUNCTION: fn_07848
__declspec(noinline) bool Defence_JT_SAFETYWALL(CSkill* skill, int& damage, LEFTDAMAGE& leftDamage)
{
	if (!skill || damage <= 0)
		return false;
	skill->UpdateParameterValue(VAR_HP, -damage);
	damage = 0;
	leftDamage = 0;
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, skill, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
	return true;
}
}

// 0x576844: the properties whose attacks do nothing to the target. Name ours.
// OFFSET: 0x00576844
// FUNCTION: fn_07851
static std::set<int> GetImmuneProperties(CCharacter* in_cpTarget)
{
	std::set<int> Properties;
	if (in_cpTarget->m_fvarb_ImmuneProperty_Nothing())
		Properties.insert(0);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Water())
		Properties.insert(1);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Ground())
		Properties.insert(2);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Fire())
		Properties.insert(3);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Wind())
		Properties.insert(4);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Poison())
		Properties.insert(5);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Saint())
		Properties.insert(6);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Darkness())
		Properties.insert(7);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Telekinesis())
		Properties.insert(8);
	if (in_cpTarget->m_fvarb_ImmuneProperty_Undead())
		Properties.insert(9);
	return Properties;
}

// OFFSET: 0x00576B31
// FUNCTION: fn_07856
CCharacter* CActorFormula_CommonSupport::ModifyAttackDamage(CCharacter* target, int& damage, int isRangeAttack,
	unsigned short skill, short level, bool isMagic, int type, int property)
{
	const int inDamage = damage;
	if (inDamage <= 0)
		return target;
	if (target->m_asb6Fvar400())  // King's Grace: no damage at all
	{
		damage = 0;
		return target;
	}
	const std::set<int> immuneProperties = GetImmuneProperties(target);
	if (!immuneProperties.empty())
	{
		int attackProperty = property;
		if (0 != skill && type != 2 && m_actor->GetType() == PC_TYPE)
		{
			CPCFormula_PhysicsSupport physics((CPC*)m_actor);
			attackProperty = physics.GetATKProperty(skill, property);
		}
		if (immuneProperties.end() != std::find(immuneProperties.begin(), immuneProperties.end(), attackProperty))
		{
			damage = 0;
			return target;
		}
	}
	int targetType = target->GetType();
	if (skill == SKID_WL_SOULEXPANSION && target->IsActor() && ((CActor*)target)->GetBodyState() == BODYSTATE_IMPRISON)
		damage *= 2;
	const int closePercent = target->m_asb6Fvar320();  // Dark Crow: the target takes this percent from close attacks
	if (closePercent > 0 && isRangeAttack == 0)
		damage = (int)(damage * closePercent / 100.0);
	if (m_actor->m_asb6Fvar418(skill) > 0)  // Telekinesis: the attacker's percent for this skill
		damage = (int)(m_actor->m_asb6Fvar418(skill) / 100.0 * damage);
	if (target->GetEffective(EFST_LEXAETERNA, 0))
	{
		const int orgDamage = damage;
		damage = orgDamage * 2;
		target->ResetEffective(EFST_LEXAETERNA, 0);
	}
	else
	{
		int count = target->GetEffective(EFST_RAID, 0);
		if (count > 0)  // the state ends by its time, not by the number of hits
		{
			if (target->GetParameterValue64(VAR_CLASS) == 1)
				damage = damage * 115 / 100;
			else
				damage = damage * 130 / 100;
		}
	}
	if ((targetType == 0 || targetType == 9) && target->GetEffective(EFST_KYRIE, 0) > 0)
	{
		const int before = damage;
		int rest = target->GetEffective(EFST_BARRIER, 0) - before;
		target->UpdateEffective(EFST_KYRIE, -1, 0);
		const int amount = -damage;
		target->UpdateEffective(EFST_BARRIER, amount, 0);
		if (type != 2)
		{
			if (skill == SKID_PA_PRESSURE)
				damage /= 2;
			else
			{
				damage = rest >= 0 ? 0 : -rest;
			}
		}
		if (target->GetEffective(EFST_KYRIE, 0) == 1 || target->GetEffective(EFST_BARRIER, 0) <= 0 || skill == SKID_AL_HOLYLIGHT || skill == SKID_PA_PRESSURE)
		{
			target->ResetEffective(EFST_KYRIE, 0);
			target->ResetEffective(EFST_BARRIER, 0);
		}
	}
	if (damage > 0 && target->GetEffective(EFST_TUNAPARTY, 0) != 0)  // the tuna takes the damage as long as it lasts
	{
		const int rest = target->UpdateEffective(EFST_TUNAPARTY, -damage, 0);
		if (rest > 0)
			damage = 0;
		else
		{
			damage = -rest;
			target->ResetEffective(EFST_TUNAPARTY, 0);
		}
	}
	if (targetType == 0 && ((CPC*)target)->m_pcSkill.DamageToMillenniumShield(damage) == true)
		damage = 0;
	else if (targetType == 5 && ((CNPC*)target)->m_npcSkill.DamageToMillenniumShield(damage) == true)
		damage = 0;
	if (!isMagic)
	{
		if (targetType == 0)
		{
			if (((CPC*)target)->Act_EFST_DWARNING(m_actor) == 1)
				damage = 0;
			if (((CPC*)target)->Act_EFST_KAUPE() == 1)
				damage = 0;
		}
		if (target->GetEffective(EFST_WALLSHIFT, 0))
		{
			target->OnShowEffect(0x1ce);
			damage = 0;
			target->SetEffective(EFST_WALLSHIFT, 100, 2, 0, 0, 1);
		}
	}
	else
	{
		if (type != 2)
		{
			if (target->mfvarb_Skill_ATKED_Cancel())
				damage = 0;
		}
		else
		{
			const int percent = target->mfvarm_Magic_ATKED_Cancel_Percent();
			if (GetServerRandom(0, 20000) % 100 < percent)
				damage = 0;
		}
		if (targetType == 0)
		{
			CPC* pc = (CPC*)target;
			if (pc->Act_EFST_KAUPE() == 1)
				damage = 0;
			if (pc->Act_EFST_DWARNING(m_actor) == 1)
				damage = 0;
			if (pc->Act_EFST_DBLOCK(m_actor, isRangeAttack) == 1)
				damage = 0;
		}
	}
	if (targetType == 0)
	{
		CPC* pc = (CPC*)target;
		pc->ModifyDamage_ATKED(m_actor, damage, isRangeAttack, type, property, skill, 0);
		if (isMagic)
		{
			LEFTDAMAGE leftDamage = 0;
			Check_SAFETYWALL(target, damage, leftDamage, isRangeAttack, skill, isMagic, type);
			Check_PNEUMA(target, damage, leftDamage, isRangeAttack, skill, isMagic, type);
			int v;
			target->GetParameterValue(VAR_ISMAGICIMMUNE, v);
			if (v != 0 && type == 2)
				damage = 0;
		}
		unsigned long aid = target->GetAccountID();
		pc->ModifyDamage(m_actor, damage, isRangeAttack, type, aid, skill, level);
		if (aid != target->GetAccountID())
		{
			CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(aid, 4);
			if (ch)
			{
				target = ch;
				target->GetType();
			}
		}
	}
	else if (targetType == 5 || targetType == 9)
	{
		CNPC* npc = (CNPC*)target;
		npc->ModifyDamage_ATKED(m_actor, damage, isRangeAttack, type, property, skill);
		if (isMagic)
		{
			LEFTDAMAGE leftDamage = 0;
			Check_SAFETYWALL(target, damage, leftDamage, isRangeAttack, skill, isMagic, type);
			Check_PNEUMA(target, damage, leftDamage, isRangeAttack, skill, isMagic, type);
			int v = 0;
			target->GetParameterValue(VAR_ISMAGICIMMUNE, v);
			if (v != 0 && type == 2)
				damage = 0;
		}
		npc->ModifyDamage(damage, isRangeAttack, type, m_actor, skill);
	}
	else if (targetType == 3)
	{
		((CSkill*)target)->ModifyDamage_ATKED(m_actor, damage, isRangeAttack, type, property, skill);
		((CSkill*)target)->ModifyDamage(damage, isRangeAttack, type, m_actor, skill);
	}
	return target;
}

// The cut passes parameter 3 to PARRYING/AUTOGUARD's type test and parameter 5 to NEUTRALBARRIER's range test:
// parameter 3 is the attack type and parameter 5 is isRangeAttack (formula47).
// OFFSET: 0x0057637F
// FUNCTION: fn_07844
bool CActorFormula_CommonSupport::Check_TargetDamageToZero(CCharacter* target, int& damage, int type,
	unsigned short skill, int isRangeAttack)
{
	if (Check_PARRYING(target, damage, type) == true)
		return true;
	if (Check_AUTOGUARD(target, damage, type, skill) == true)
		return true;
	if (Check_NEUTRALBARRIER(m_actor, damage, isRangeAttack, type) == true)
		return true;
	return false;
}

// OFFSET: 0x005761DC
// FUNCTION: fn_07841
void CActorFormula_CommonSupport::Check_SAFETYWALL(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage,
	int isRangeAttack, unsigned short skill, bool isMagic, int par)
{
	if (leftDamage + damage <= 0 || isRangeAttack == 1)
		return;
	if (isMagic == true)
	{
		if (par == 2)
			return;
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
		if (info && (info->GetFlag() & 0x40))
			return;
	}
	int x, y;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	CSkill* wall = CCharacterMgr::GetObj()->GetSkillByJob(0x7e, x, y, target->m_mapRes);
	Defence_JT_SAFETYWALL(wall, damage, leftDamage);
}

// OFFSET: 0x00575F42
// FUNCTION: fn_07837
void CActorFormula_CommonSupport::Check_PNEUMA(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int isRangeAttack,
	unsigned short skill, bool isMagic, int par)
{
	if (leftDamage + damage <= 0 || isRangeAttack == 0)
		return;
	if (isMagic && par == 2)
		return;
	if (target->GetType() != PC_TYPE && target->IsActor())
		((CNPC*)target)->SetRangedAttacked(true, m_actor->GetAccountID());
	int x, y;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	if (CCharacterMgr::GetObj()->GetSkillByJob(0x85, x, y, m_actor->m_mapRes))
	{
		if (skill == SKID_PA_PRESSURE)
		{
			damage /= 3;
			leftDamage /= 3;
		}
		else
		{
			damage = 0;
			leftDamage = 0;
		}
	}
}

// OFFSET: 0x00575A17
// FUNCTION: fn_07829
void CActorFormula_CommonSupport::Check_DEATHBOUND(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int par)
{
	if (leftDamage + damage <= 0 || !target->IsActor() || par != 0)
		return;
	int d = damage;
	((CActor*)target)->RK_DEATHBOUND_REFLECT(m_actor, d, leftDamage);
	damage = d;
}

// OFFSET: 0x00575AFB
// FUNCTION: fn_07832
void CActorFormula_CommonSupport::Check_IMITATIONSKILL(CCharacter* target, unsigned short skill, short level)
{
	if (target->GetType() != PC_TYPE)
		return;
	CPC* pc = (CPC*)target;
	if (CPC::GetCategorySecondJob(pc->m_characterInfo.job) != JT_ROGUE)
		return;
	if (target->GetEffective(EFST_REPRODUCE, 0) > 0)
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, pc, CM_SKILL_ADDIMITATION3rd, skill, level, 0x8ed, MSGpar::CVar());
	else
	{
		const int plagiarism = pc->m_pcSkill.GetSkillLevel(SKID_RG_PLAGIARISM, 0);
		if (plagiarism >= 1)
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, pc, CM_SKILL_ADDIMITATION3rd, skill, level, 0xe1, MSGpar::CVar());
	}
}

// INLINED
__declspec(noinline) static int GetNotifySkillID(int skillID)
{
	return skillID;
}

// OFFSET: 0x005760D9
// FUNCTION: fn_07840
bool CActorFormula_CommonSupport::Check_ReflectMagicDamage(CCharacter* target, int damage, SKILLATTACK_MSG* msg,
	CSkillTypeInfo* info, int par)
{
	if (par != 2 || damage <= 0 || msg->SKID == SKID_NPC_SELFDESTRUCTION)
		return false;
	if (target->GetType() == PC_TYPE && info && info->GetType() != SKILLTYPE_TOGROUND
		&& ((CPC*)target)->m_pcBattle.ReflectMagic(m_actor, msg, damage))
		return true;
	if (target->GetEffective(EFST_KYOMU, 0))
		return false;
	const int percent = target->GetEffective(EFST_MAGICMIRROR, 0);
	if (percent > 0 && percent > GetServerRandom(0, 20000) % 100)
	{
		ConstraintReflectDamage(target, damage);
		const int skillID = GetNotifySkillID(msg->SKID);
		if (m_actor->GetType() == PC_TYPE)
			((CPC*)m_actor)->NotifySkillAction(target, target, m_actor, damage, msg->m_HitCount, -1, skillID);
		else
			((CNPC*)m_actor)->NotifySkillAction(target, target, m_actor, damage, msg->m_HitCount, -1, skillID);
		return true;
	}
	return false;
}

// OFFSET: 0x00575A65
// FUNCTION: fn_07830
void CActorFormula_CommonSupport::Check_FOGWALL(CCharacter* target, int& damage, int isRangeAttack, unsigned short skill)
{
	if (isRangeAttack == 0 || !m_actor->GetEffective(EFST_FOGWALL, 0))
		return;
	if (skill == 0)
	{
		damage = damage * 25 / 100;
		return;
	}
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
	if (!info || info->GetType() == SKILLTYPE_TOGROUND)
		return;
	damage = damage * 75 / 100;
}

// OFFSET: 0x00575E99
// FUNCTION: fn_07836
bool CActorFormula_CommonSupport::Check_PARRYING(CCharacter* target, int& damage, int type)
{
	if (type == 1)
	{
		int v = m_actor->GetEffective(EFST_PARRYING, 0);
		if (GetServerRandom(0, 20000) % 1000 < v)
		{
			damage = 0;
			if (m_actor->GetType() == PC_TYPE)
			{
				CPC* pc = (CPC*)m_actor;
				pc->NotifyUseSkill(SKID_LK_PARRYING, target->GetAccountID(), m_actor->GetAccountID(), 1, true);
				pc->SetAttackLastTime(timeGetTime());
			}
			else
			{
				CNPC* npc = (CNPC*)m_actor;
				npc->NotifyUseSkill(SKID_MS_PARRYING, target->GetAccountID(), m_actor->GetAccountID(), 1, true);
			}
			return true;
		}
	}
	return false;
}

// OFFSET: 0x005756A1
// FUNCTION: fn_07822
bool CActorFormula_CommonSupport::Check_AUTOGUARD(CCharacter* target, int& damage, int type, unsigned short skill)
{
	if (type != 1 || skill == SKID_PA_PRESSURE)
		return false;
	int v = m_actor->GetEffective(EFST_AUTOGUARD, 0);
	if (!v || GetServerRandom(0, 20000) % 100 >= v)
		return false;
	damage = 0;
	if (m_actor->GetType() == PC_TYPE)
	{
		((CPC*)m_actor)->NotifyUseSkill(SKID_CR_AUTOGUARD, m_actor->GetAccountID(), m_actor->GetAccountID(), 1, true);
		if (GetServerRandom(0, 20000) % 100 < m_actor->GetEffective(EFST_CR_SHRINK, 0))
			((CPC*)m_actor)->KnuckBack(target, 2, 0x96, 1);
	}
	else
		((CNPC*)m_actor)->NotifyUseSkill(SKID_CR_AUTOGUARD, m_actor->GetAccountID(), m_actor->GetAccountID(), 1, true);
	m_actor->SetEffective(EFST_NOACTION, 300, 1, 0, 0, 0);
	return true;
}

// 0x57d181, name ours: the guard lets through at most val0 percent of the target's HP, then rests for val1 ms
void CActorFormula_CommonSupport::Check_ALL_LIGHTGUARD(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage)
{
	const int percent = target->GetEffective(EFST_ALL_LIGHTGUARD, 0);
	if (percent <= 0 || target->GetEffective(EFST_ALL_LIGHTGUARD_DELAY, 0) != 0)  // 792: the pause; our lists have no name for it
		return;
	const int pause = target->GetEffective(EFST_ALL_LIGHTGUARD, 1);
	int maxHP = 0;
	target->GetParameterValue(VAR_MAXHP, maxHP);
	const int limit = (int)(std::max)(1.0, (double)(maxHP * percent) / 100.0);
	damage = (std::min)(damage, limit);
	leftDamage = (std::min)(leftDamage, limit);
	target->SetEffective(EFST_ALL_LIGHTGUARD_DELAY, pause, 1, 0, 0, 0);
}

// OFFSET: 0x0057596B
// FUNCTION: fn_07828
void CActorFormula_CommonSupport::Check_DAMAGE_HEAL(CCharacter* target, int& damage, int type)
{
	if (m_actor->GetType() != NPC_MOB_TYPE)
		return;
	__int64 heal = damage;
	switch (type)
	{
	case 1:
		if (!m_actor->m_fvarb_DamageHeal1())
			return;
		m_actor->OnShowEffect3(0x138, heal);
		break;
	case 2:
		if (!m_actor->m_fvarb_DamageHeal2())
			return;
		m_actor->OnShowEffect3(0x477, heal);
		break;
	default:
		if (!m_actor->m_fvarb_DamageHeal3())
			return;
		m_actor->OnShowEffect3(0x478, heal);
		break;
	}
	m_actor->OnShowEffect3(0x291, heal);
	CCharacterMgr::GetObj()->SendMsg(m_actor, m_actor, CM_HEAL_HP, (int)heal, 0, 0, MSGpar::CVar());
	damage = 0;
}

// OFFSET: 0x005763CF
// FUNCTION: fn_07845
void CActorFormula_CommonSupport::Check_TargetModifyDamage(CCharacter* target, int& damage, int isRangeAttack, int type,
	unsigned short skill)
{
	Check_ASSUMPTIO2(damage, skill);
	Check_GRANITIC_ARMOR(damage);
	Check_FOGWALL(target, damage, isRangeAttack, skill);
	// 0x5763f4: more or less damage of its kind, by the effect states
	{
		double value;
		if (type == 2)
			value = (m_actor->m_fvarshistory_Magic_Damage_INC_Percent() - m_actor->m_fvarshistory_Magic_Damage_DEC_Percent()) / 100.0 * damage + damage;
		else
			value = (m_actor->m_fvarmh_Physics_Damage_INC_Percent() - m_actor->m_fvarmh_Physics_Damage_DEC_Percent()) / 100.0 * damage + damage;
		double result = 0.0;
		if (!(0.0 > value))
			result = value;
		damage = (int)result;
	}
	if (m_actor->GetType() == NPC_MOB_TYPE && m_actor->GetEffective(EFST_MAXPAIN, 0))
	{
		EFFECTIVE_INFO* info = m_actor->GetEffectiveInfo(0x2c9);
		if (info != NULL)
		{
			const int before = damage;
			damage = (int)(before - (info->val[0] / 100.0) * before);
			const int absorbed = before - damage;
			if (absorbed > 0)
			{
				COMMAND_QUEUE command;
				command.commandID = USE_SKILL_IN;
				command.executionTime = timeGetTime();
				command.sender = m_actor->GetAccountID();
				command.par1 = SKID_NPC_MAXPAIN_ATK;
				command.par2 = m_actor->GetAccountID();
				command.par3 = 0;
				command.par4 = absorbed;
				command.par5 = 0;
				m_actor->InsertCommand(&command);
			}
		}
	}
	else if (type == 1)
	{
		const bool isNotReflected = target->GetType() == NPC_MOB_TYPE
			&& (static_cast<CNPC*>(target)->m_characterInfo.attr & 0x100) != 0;
		const int reflectPercent = m_actor->GetEffective(EFST_REFLECTSHIELD, 0);
		const int kyomu = m_actor->GetEffective(EFST_KYOMU, 0);
		if (kyomu == 0 && reflectPercent != 0 && !isNotReflected && isRangeAttack == 0 && skill == 0)
		{
			int reflect = damage * reflectPercent / 100;
			ConstraintReflectDamage(m_actor, reflect);
			if (reflect > 0)
			{
				if (m_actor->GetType() == PC_TYPE)
					((CPC*)m_actor)->NotifySkillAction(m_actor, target, target, reflect, 1, 1, SKID_CR_REFLECTSHIELD);
				else
					((CNPC*)m_actor)->NotifySkillAction(m_actor, target, target, reflect, 1, -1, SKID_CR_REFLECTSHIELD);
			}
		}
		const int guard = m_actor->GetEffective(EFST_DEFENDER, 0);
		if (guard != 0 && isRangeAttack != 0)
			damage -= (guard * 15 + 5) * damage / 100;
	}
	Check_DAMAGE_HEAL(target, damage, type);
}

// OFFSET: 0x00576AC3
// FUNCTION: fn_07855
bool CActorFormula_CommonSupport::IsPhysicsAttackExceptionMiss(CCharacter* target, int isRangeAttack, int b)
{
	if (isRangeAttack == 0)
	{
		if (Check_WEAPONBLOCKING(m_actor, target, 1, 0) == true)
			return true;
		if (GetServerRandom(0, 20000) % 100 < target->mfvarm_Melee_Physics_ATKED_Cancel_Percent())
			return true;
	}
	else
	{
		if (m_actor->GetEffective(EFST_NEUTRALBARRIER, 0) && b == 1)
			return true;
		if (target->mfvarb_RNG_Physics_ATKED_Cancel())
			return true;
	}
	return false;
}

// OFFSET: 0x00576A7D
// FUNCTION: fn_07854
bool CActorFormula_CommonSupport::IsPhysicsAttackExceptionHit(CCharacter* target, int a)
{
	int v;
	target->GetParameterValue(VAR_BODYSTATE, v);
	if (v == 2 || v == 3 || v == 4)
		return true;
	if (m_actor->GetEffective(EFST_STAR2, 0) != 0)
		return true;
	return false;
}

// OFFSET: 0x005770F8
// FUNCTION: fn_07857
void CActorFormula_CommonSupport::ModifyPhysicsAttackHITPercent(CCharacter* target, int a, int& v, int b)
{
	if (IsPhysicsAttackExceptionMiss(target, a, b) == true)
	{
		v = 0;
		return;
	}
	if (IsPhysicsAttackExceptionHit(target, a) == true)
	{
		v = 100;
		return;
	}
	int flee;
	target->GetParameterValue(VAR_AVOIDABLESUCCESSPERCENT, flee);
	v -= flee;
	int state;
	m_actor->GetParameterValue(VAR_HEALTHSTATE, state);
	if (state & 0x10)
		v -= v * 25 / 100;
	if (state & 0x100)
		v -= v * 20 / 100;
	if (m_actor->GetEffective(EFST_PYREXIA, 0))
		v -= v * 25 / 100;
	if (m_actor->GetEffective(EFST_VOLCANIC_ASH, 0))
		v -= v * 50 / 100;
	if (m_actor->GetEffective(EFST_TAROTCARD, 0))
		v -= m_actor->GetEffective(EFST_TAROTCARD, 0);
	if (a != 0 && target->GetEffective(EFST_FOGWALL, 0))
		v -= 50;
}

// OFFSET: 0x00575B9D
// FUNCTION: fn_07833
void CActorFormula_CommonSupport::Check_LG_REFLECTDAMAGE(CCharacter* target, int damage)
{
	if (!target || target->GetType() != PC_TYPE || target->GetEffective(EFST_KYOMU, 0))
		return;
	int percent = target->GetEffective(EFST_LG_REFLECTDAMAGE, 0);
	if (percent <= 0)
		return;
	static SK_LG_REFLECTDAMAGE* cpSK_LG_REFLECTDAMAGE = (SK_LG_REFLECTDAMAGE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_REFLECTDAMAGE);
	int level = target->GetEffective(EFST_LG_REFLECTDAMAGE, 2);
	if (GetServerRandom(0, 20000) % 100 >= cpSK_LG_REFLECTDAMAGE->GetSuccessRate(level))
		return;
	const int skillLevel = ((CPC*)target)->m_pcSkill.GetSkillLevel(SKID_LG_REFLECTDAMAGE, 0);
	int x;
	int y;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	MSG_TYPE2_THREEDWORD data(0x907, skillLevel, 0);  // SplashAttack reads all three
	((CActor*)target)->SplashAttack(percent * damage / 100, (short)x, (short)y, 0, 3, 3, target->GetAccountID(), &data, 0, 1);
	const int maxCount = cpSK_LG_REFLECTDAMAGE->GetDamageCountToSkillOff(level);
	if (maxCount <= (int)((CActor*)target)->IncInstantVar(CInstantVar::REFLECTDAMGE_COUNT))
		target->ResetEffective(EFST_LG_REFLECTDAMAGE, 0);
}

// OFFSET: 0x00576264
// FUNCTION: fn_07842
void CActorFormula_CommonSupport::Check_SHIELDSPELL_DEF(CCharacter* target, int damage, int isRangeAttack, int type)
{
	if (!target || target->GetType() != PC_TYPE || isRangeAttack != 0 || type == 2)
		return;
	if (target->GetEffective(EFST_SHIELDSPELL_DEF, 0) == 2)
	{
		int r;
		m_actor->GetParameterValue(VAR_CLASS, r);
		if (r != 1)
			((CPC*)target)->m_pcBattle.ReflectDamage(m_actor, target->GetEffective(EFST_SHIELDSPELL_DEF, 1) * damage / 100);
	}
}

// OFFSET: 0x0057600F
// FUNCTION: fn_07838
void CActorFormula_CommonSupport::Check_REFLECTSHIELD(CCharacter* target, int damage, int isRangeAttack)
{
	if (isRangeAttack != 0 || !target->IsActor())
		return;
	int r = target->GetEffective(EFST_KYOMU, 0) ? 0 : target->GetEffective(EFST_REFLECTSHIELD, 0);
	int reflect = r * damage / 100;
	ConstraintReflectDamage(target, reflect);
	if (reflect > 0)
	{
		if (target->GetType() == PC_TYPE)
			((CPC*)target)->NotifySkillAction(target, m_actor, m_actor, reflect, 1, 1, SKID_CR_REFLECTSHIELD);
		else
			((CNPC*)target)->NotifySkillAction(target, m_actor, m_actor, reflect, 1, 1, SKID_CR_REFLECTSHIELD);
	}
}

bool CActorFormula_CommonSupport::Check_ElementalDefensiveEffect(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int par)
{
	target->GetType();
	return false;
}

// OFFSET: 0x00577295
// FUNCTION: fn_07860
void CActorFormula_CommonSupport::TargetReflectSkillDamage(CCharacter* target, int& damage, SKILLATTACK_MSG* msg,
	CSkillTypeInfo* info, int isRangeAttack, int type, bool& reflected, int b)
{
	LEFTDAMAGE leftDamage = 0;
	reflected = false;
	if (type != 2)
		Check_REFLECTSHIELD(target, damage, isRangeAttack);
	if (type == 1 && isRangeAttack == 0 && CSkill::IsAvailableReflectDamage(msg->SKID) == true)
		Check_LG_REFLECTDAMAGE(target, damage);
	Check_SHIELDSPELL_DEF(target, damage, isRangeAttack, type);
	Check_OBOROGENSOU(target, damage, msg->SKID, type);
	if (type == 1)
		Check_DEATHBOUND(target, damage, leftDamage, isRangeAttack);
	else if (type == 2)
		reflected = Check_ReflectMagicDamage(target, damage, msg, info, type);
}

// OFFSET: 0x00577253
// FUNCTION: fn_07859
void CActorFormula_CommonSupport::TargetReflectAttackDamage(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage,
	int isRangeAttack, int par)
{
	if (isRangeAttack == 0)
		Check_LG_REFLECTDAMAGE(target, damage);
	Check_SHIELDSPELL_DEF(target, damage, isRangeAttack, 1);
	Check_DEATHBOUND(target, damage, leftDamage, isRangeAttack);
}

// OFFSET: 0x005762DF
// FUNCTION: fn_07843
void CActorFormula_CommonSupport::Check_SPIDERWEB(CCharacter* target, int value, int& out, int property)
{
	if (property % 10 != 3 || !target)
		return;
	if (!target->GetEffective(EFST_SPIDERWEB, 0))
		return;
	target->ResetEffective(EFST_SPIDERWEB, 0);
	out += value * 100 / 100;
	int x, y;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	CSkill* web = CCharacterMgr::GetObj()->GetSkill(SKID_PF_SPIDERWEB, x, y, target->m_mapRes);
	if (web)
		CCharacterMgr::GetObj()->SendMsg(target, web, CM_SKILL_EXPIRETIME, 500, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005767E4
// FUNCTION: fn_07850
int CActorFormula_CommonSupport::GetFinalDamageATKPercent_AfterApplyTargetMDEF(CCharacter* target, unsigned short skill)
{
	int percent = 100;
	if (0 != skill)
	{
		if (m_actor->GetType() == PC_TYPE)
			percent = ((CPC*)m_actor)->m_pcBattle.GetDamagePercent_SKID(skill, 1) + 100;
		if (target != NULL && target->GetType() == PC_TYPE)
			percent += ((CPC*)target)->m_pcBattle.GetDamagePercent_SKID(skill, 0);
	}
	return percent;
}

// OFFSET: 0x0057666B
// FUNCTION: fn_07847
bool CActorFormula_CommonSupport::Check_WEAPONBLOCKING(CCharacter* attacker, CCharacter* blocker, int isMelee, int b)
{
	if (b != 0)
		return false;
	if (isMelee != 1)
		return false;
	int percent = blocker->GetEffective(EFST_WEAPONBLOCKING, 1);
	if (!percent || blocker->GetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 0))
		return false;
	if (GetServerRandom(0, 20000) % 100 >= percent)
		return false;
	blocker->SetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 2000, attacker->GetAccountID(), 0, 0, 0);
	return true;
}

// OFFSET: 0x00576742
// FUNCTION: fn_07849
void CActorFormula_CommonSupport::EXCEPTION_GetSkillAttackDamage_CheckDistinctDamage(CCharacter* target, int& damage,
	unsigned short skill, int isRangeAttack, int b)
{
	if (damage == 0)
		return;
	if (!(g_skillTypeInfoMgr.GetFlag(skill) & 0x100))
		return;
	int add = 0;
	if (m_actor->GetType() == PC_TYPE)
	{
		Check_AddRangeAttackDamageTARGET((CPC*)m_actor, skill, isRangeAttack, damage, add);
		damage += add;
	}
	add = 0;
	if (target->GetType() == PC_TYPE)
	{
		Check_RaceAddDamageSelf((CPC*)target, m_actor, damage, add);
		Check_AddRaceTolerace((CPC*)target, m_actor, damage, add);
		Check_AddRangeAttackDamageUSER((CPC*)target, skill, isRangeAttack, damage, add);
		damage += add;
	}
}

// OFFSET: 0x005757A7
// FUNCTION: fn_07823
void CActorFormula_CommonSupport::Check_AddRangeAttackDamageTARGET(CPC* pc, unsigned short skill, int isRangeAttack,
	int damage, int& out)
{
	if (isRangeAttack == 0 || g_skillTypeInfoMgr.IsSkillCategory(skill, 10))
		return;
	int v = pc->m_fvars_AttackDamagePercent_RNG();
	if (pc->m_characterInfo.modifyDamge_BOW[1] != 0 && 11 == pc->m_pcitemInventoryMgr.GetEquipedWeaponType())  // a bow
		v += pc->m_characterInfo.modifyDamge_BOW[1];
	if (v)
		out += (damage + out) * v / 100;
}

// OFFSET: 0x0057580C
// FUNCTION: fn_07824
void CActorFormula_CommonSupport::Check_AddRangeAttackDamageUSER(CPC* pc, unsigned short skill, int isRangeAttack,
	int damage, int& out)
{
	if (isRangeAttack == 0 || g_skillTypeInfoMgr.IsSkillCategory(skill, 10))
		return;
	int v = pc->m_fvars_AttackedDamagePercent_RNG();
	if (pc->m_characterInfo.modifyDamge_BOW[0] != 0 && 11 == pc->m_pcitemInventoryMgr.GetEquipedWeaponType())  // a bow
		v += pc->m_characterInfo.modifyDamge_BOW[0];
	if (v)
		out += (damage + out) * v / 100;
}

static inline int GetRaceValue(CPC* pc, int race, CRACE_INFO::FIELD_TYPE field, int in_Option)
{
	return pc->GetRaceInfo(race, field, in_Option);
}

// OFFSET: 0x005760A6
// FUNCTION: fn_07839
void CActorFormula_CommonSupport::Check_RaceAddDamageSelf(CPC* pc, CCharacter* attacker, int damage, int& out)
{
	int v = pc->GetRaceInfo(attacker, CRACE_INFO::FIELD_PLUSDAMAGESELF, 0);
	if (v)
		out += (damage + out) * v / 100;
}

// OFFSET: 0x00575879
// FUNCTION: fn_07825
void CActorFormula_CommonSupport::Check_AddRaceTolerace(CPC* pc, CCharacter* attacker, int damage, int& out)
{
	int v = pc->GetRaceInfo(attacker, CRACE_INFO::FIELD_RESISTBYRACE, 0);
	if (v)
		out -= (damage + out) * v / 100;
}

// OFFSET: 0x00575923
// FUNCTION: fn_07827
void CActorFormula_CommonSupport::Check_ClassAddDamageUSER(CPC* pc, CCharacter* attacker, int damage, int& out)
{
	int cls = 0;
	attacker->GetParameterValue(VAR_CLASS, cls);
	int v = pc->m_fvarind_AttackedDamage_Class(cls);
	if (v)
		out += (damage + out) * v / 100;
}

// OFFSET: 0x005758B0
// FUNCTION: fn_07826
__int64 CActorFormula_CommonSupport::Check_ClassAddDamageTARGET(CPC* pc, CCharacter* target, int in_Type, int damage,
	__int64 in_Bonus)  // 0x5758b0
{
	if (in_Type == 2)
		return in_Bonus;
	__int64 bonus = in_Bonus;
	int cls;
	target->GetParameterValue(VAR_CLASS, cls);
	const int v = pc->m_fvarind_AttackDamage_Class(cls);
	if (v != 0)
		bonus += (damage + bonus) * v / 100;
	return bonus;
}

// OFFSET: 0x00575D46
// FUNCTION: fn_07834
bool CActorFormula_CommonSupport::Check_NEUTRALBARRIER(CCharacter* target, int& damage, int isRangeAttack, int type)
{
	if (isRangeAttack == 1 && target->GetEffective(EFST_NEUTRALBARRIER, 0) && type != 2)
	{
		damage = 0;
		return true;
	}
	return false;
}

// OFFSET: 0x00575AC0
// FUNCTION: fn_07831
void CActorFormula_CommonSupport::Check_GRANITIC_ARMOR(int& damage)
{
	if (damage <= 0)
		return;
	int v = m_actor->GetEffective(EFST_GRANITIC_ARMOR, 0);
	if (v)
		damage -= damage * v / 100;
}

// OFFSET: 0x00575617
// FUNCTION: fn_07821
void CActorFormula_CommonSupport::Check_ASSUMPTIO2(int& damage, unsigned short skill)
{
	switch (skill)
	{
	case 0x98:
	case 0x16f:
	case 0x1e4:
	case 0x29e:
	case SKID_NPC_VENOMFOG:  // 0x5230f1
		return;
	}
	if (!m_actor->GetEffective(EFST_ASSUMPTIO2, 0))
		return;
	if (m_actor->m_mapRes && (m_actor->IsSiegeMode() || m_actor->IsItPossible(0) || m_actor->IsBattleFieldMode()))
		damage = damage * 2 / 3;
	else
		damage = damage / 2;
}

// Light Guard of the monsters' attacks (0x5784f7; the players' own one is Check_ALL_LIGHTGUARD): once per interval a hit takes at most this percent of the maximum HP (at least 1). State 792 is the
// interval, for the time in the state's second value.
// OFFSET: 0x0057FB10
// FUNCTION: fn_08040
void CActorFormula_CommonSupport::Check_ALL_LIGHTGUARD_Skill(CCharacter* target, int& damage, int in_SKID)
{
	if (in_SKID == SKID_NPC_MAGMA_ERUPTION_DOTDAMAGE || in_SKID == SKID_SR_FLASHCOMBO_ATK_STEP1)
		return;
	const int percent = target->GetEffective(EFST_ALL_LIGHTGUARD, 0);
	if (percent <= 0 || target->GetEffective(EFST_ALL_LIGHTGUARD_DELAY, 0) != 0)
		return;
	const int time = target->GetEffective(EFST_ALL_LIGHTGUARD, 1);
	const double value = (double)(target->GetParameterValue64(VAR_MAXHP) * percent) / 100.0;
	const __int64 limit = (__int64)(value < 1.0 ? 1.0 : value);
	damage = (int)(limit < (__int64)damage ? limit : (__int64)damage);
	target->SetEffective(EFST_ALL_LIGHTGUARD_DELAY, time, 1, 0, 0, 0);
}

// OFFSET: 0x005784F7
// FUNCTION: fn_07894
void CActorFormula_CommonSupport::Check_LIGHTGUARD(CCharacter* target, int& damage)
{
	const int percent = target->GetEffective(EFST_ALL_LIGHTGUARD, 0);
	if (percent <= 0 || target->GetEffective(EFST_ALL_LIGHTGUARD_DELAY, 0) != 0)
		return;
	const int time = target->GetEffective(EFST_ALL_LIGHTGUARD, 1);
	int maxHP = 0;
	target->GetParameterValue(VAR_MAXHP, maxHP);
	double value = (double)(maxHP * percent) / 100.0;
	if (value < 1.0)
		value = 1.0;
	const int limit = (int)value;
	damage = (std::min)(damage, limit);
	target->SetEffective(EFST_ALL_LIGHTGUARD_DELAY, time, 1, 0, 0, 0);
}

// OFFSET: 0x0057662E
// FUNCTION: fn_07846
void CActorFormula_CommonSupport::Check_VOLCANIC_ASH(int& value, int property)
{
	if (property % 10 == 3 && m_actor->GetEffective(EFST_VOLCANIC_ASH, 0))
		value = value * 150 / 100;
}

// OFFSET: 0x005769CF
// FUNCTION: fn_07853
bool CActorFormula_CommonSupport::IsMagicATKHit(CCharacter* target)
{
	std::vector<int> cancel;
	cancel.push_back(target->GetEffective(EFST_PRESTIGE, 0));
	if (target->GetEffective(EFST_MEIKYOUSISUI, 0))
		cancel.push_back(target->GetEffective(EFST_MEIKYOUSISUI, 0) * 10);
	std::vector<int>::iterator iter = std::max_element(cancel.begin(), cancel.end());
	int percent = *iter;
	if (GetServerRandom(0, 20000) % 100 < percent)
		return false;
	return true;
}
