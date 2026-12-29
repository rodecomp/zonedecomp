// NPCFormula_PhysicsSupport.obj: an NPC's physical damage formula steps and action attack steps (base build PDB).
// formula48 brought all 16 functions into source, in the cut's order, logic checked against the cut.
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include "NPCFormula_PhysicsSupport.h"
#include "Skills/SK_MO_BLADESTOP.h"
#include "ZoneEnums.h"
#include "NPC.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "CBigMonster.h"
#include "MSGpar.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include "PCPacketHandler.h"
#include "SkillID.h"

// Unnamed fields the cut reads directly: +0x220 the target's flat damage reduction, +0x2e8 the reference count of
// the melee attack block, +0x324 the effect state flags.

// Auto Counter always hits; otherwise the hit percent, scaled by `percent`, against a d100 roll.
// ASB6 has this test in line in IsPhysicsATKHit (0x524297; name ours)
static inline bool IsNeverMissingSkill(int in_SKID)
{
	switch (in_SKID)
	{
	case SKID_NPC_FATALMENACE:
	case SKID_NPC_VENOMIMPRESS:
	case SKID_NPC_PHANTOMTHRUST:  // 0x578ae7
		return true;
	}
	return false;
}

// OFFSET: 0x00578AE7
// FUNCTION: fn_07906
bool CNPCFormula_PhysicsSupport::IsPhysicsATKHit(CCharacter* target, int percent, int a, int b, int c)
{
	if (m_npc->GetEffective(EFST_AUTOCOUNTER, 0) != 0)  // EFST_AUTOCOUNTER
		return true;
	if (IsNeverMissingSkill(c))
		return true;
	if (m_npc->GetAttackSuccessPercent(target, a, b, c) * percent / 100 > GetServerRandom(0, 20000) % 100)
		return true;
	return false;
}

// OFFSET: 0x005787FE
// FUNCTION: fn_07900
int CNPCFormula_PhysicsSupport::GetPhysicsFinalATKPower(CCharacter* target, int percent, int a, unsigned short skill,
	int b)
{
	const int plus = m_npc->m_characterInfo.ATKPercent + percent;
	const int total = plus + (m_npc->GetEffective(EFST_BERSERK, 0) > 0 ? 100 : -100);
	int base = m_npc->GetPhysicsBaseATKPower(target, skill, b, a == 1);
	int skValue = GetPhysicsAtkerSKValue(target, base, skill, a);
	return (int)((GetPhysicsTargetSKValue(target, skill, skValue + base, a) + skValue + base) * total / 100.0);
}

// OFFSET: 0x00578903
// FUNCTION: fn_07902
int CNPCFormula_PhysicsSupport::GetPhysicsStatusPower()
{
	return m_npc->GetStatusAttPower();
}

// OFFSET: 0x00578898
// FUNCTION: fn_07901
int CNPCFormula_PhysicsSupport::GetPhysicsItemPower(CCharacter* target, unsigned short skill, int& property, bool isRange)
{
	property = GetPhysicsATKProperty(target, property);
	int item = m_npc->GetItemAttPower();
	int atker = GetPhysicsAtkerSTDValue(target, item, property);
	int result = GetPhysicsTargetSTDValue(target, item + atker, property, skill, isRange) + atker + item;
	if (target != 0)
		target->GetType();  // the cut calls it and drops the result
	return result;
}

// OFFSET: 0x00578729
// FUNCTION: fn_07897
int CNPCFormula_PhysicsSupport::GetPhysicsATKProperty(CCharacter* target, int property)
{
	std::pair<bool, int> forced = m_npc->m_fvarh_ATK_Property();
	if (forced.first)
		return forced.second;
	if (target == 0 || target->GetType() == SKILL_TYPE)  // SKILL_TYPE
		return property;
	if (property != PROPERTY_NOTHING)
		return property;
	if (m_npc->GetEffective(EFST_ENCHANTPOISON, 0) != 0)  // EFST_ENCHANTPOISON: the poison property
		property = PROPERTY_POISON;
	else if (m_npc->GetType() == NPC_MERSOL_TYPE)  // NPC_MERSOL_TYPE
		property = m_npc->GetWeaponProperty(2, 0);
	return property;
}

// OFFSET: 0x005787B3
// FUNCTION: fn_07899
int CNPCFormula_PhysicsSupport::GetPhysicsAtkerSTDValue(CCharacter* target, int value, int property)
{
	int out = 0;
	if (target == 0)
		return 0;
	Check_SPIDERWEB(target, value, out, property);
	if (property == PROPERTY_NOTHING)
		return out;
	if (property != PROPERTY_NOTHING)
		out += m_npc->GetPlusPropertyDamage(target, property, value);
	return out;
}

// OFFSET: 0x00578944
// FUNCTION: fn_07904
int CNPCFormula_PhysicsSupport::GetPhysicsTargetSTDValue(CCharacter* target, int value, int property,
	unsigned short skill, bool isRange)
{
	int result = 0;
	if (target == 0)
		return 0;
	if (target->GetType() == PC_TYPE)  // PC_TYPE
		result = ((CPC*)target)->GetTargetSTDValue(m_npc, value, skill, property, false, isRange);
	else if (target->IsActor())
		result = ((CNPC*)target)->GetTargetSTDValue(m_npc, value, skill, property);
	return result;
}

// OFFSET: 0x005787A1
// FUNCTION: fn_07898
int CNPCFormula_PhysicsSupport::GetPhysicsAtkerSKValue(CCharacter* target, int value, unsigned short skill, int a)
{
	return m_npc->GetEffective(EFST_IMPOSITIO, 0);  // EFST_IMPOSITIO
}

// Folded in the base build with CPCFormula_PhysicsSupport's copy (one body at 501a4c). ASB7's (0x57890e) has no branch
// for a monster as target, the player's (0x57e527) has one.
// OFFSET: 0x0057890E
// FUNCTION: fn_07903
int CNPCFormula_PhysicsSupport::GetPhysicsTargetSKValue(CCharacter* target, unsigned short skill, int value, int a)
{
	int result = 0;
	if (target->GetType() == PC_TYPE)  // PC_TYPE
		result = ((CPC*)target)->GetPhysicsTargetSKValue(m_npc, skill, value, a);
	return result;
}

// OFFSET: 0x00578B5A
// FUNCTION: fn_07907
void CNPCFormula_PhysicsSupport::ModifyPhysicsFinalATKPowerByTargetDEF(CCharacter* target, int& damage)
{
	if (m_npc->GetEffective(EFST_AUTOCOUNTER, 0) == 0)  // Auto Counter ignores the target's DEF
		damage = m_npc->GetModifiedDamageByTargetDEF(target, damage, 1);
}

// OFFSET: 0x00578B8F
// FUNCTION: fn_07908
void CNPCFormula_PhysicsSupport::ModifyPhysicsFinalATKPower_AfterApplyTargetDEF(CCharacter* target, int& damage,
	unsigned short skill)
{
	damage = (std::max)(0, damage - target->m_fvars_FinalDamage_DEC_Amount());
	if (0 == skill && m_npc->GetEffective(EFST_GIANTGROWTH, 0) != 0 && GetServerRandom(0, 20000) % 100 < 15)  // EFST_GIANTGROWTH
		damage *= 2;
	int percent = GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, skill);
	if (percent != 100)
		damage = percent * damage / 100;
	damage = damage <= 0 ? 1 : damage;
}

// Whether the NPC may strike back at `target` (or its current enemy). `winkCharm` is set when Wink of Charm
// binds the NPC to that target.
// OFFSET: 0x005789A4
// FUNCTION: fn_07905
bool CNPCFormula_PhysicsSupport::IsEnableRevengeEnemy(CCharacter* target, bool& winkCharm)
{
	winkCharm = false;
	if (target == 0) {
		target = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
		if (target == 0)
			return false;
	}
	if (target == m_npc)
		return false;
	if (target->GetEffective(EFST_STEALTHFIELD, 0) != 0)  // EFST_STEALTHFIELD
		return false;
	// ASB6 0x5245c3: a monster that can't act now keeps its enemy; false would send it back to idle
	if (m_npc->GetInstantVar((CInstantVar::enumVAR)7) > 0 || m_npc->m_fvarb_MeleeAtkBlock())
	{
		winkCharm = true;  // ASB7: 0x578adb: no attack, but the state stays
		return true;
	}
	if (!target->IsTarget(m_npc, 2))
		return false;
	int range = m_npc->m_characterInfo.attackRange;
	const int type = m_npc->GetType();
	if (type == NPC_HO_TYPE || type == NPC_MERSOL_TYPE)
		range += InstanceCBigMonster()->GetRadius(target);
	if (!m_npc->IsMyArea(target, (std::max)(1, range - m_npc->m_asDelta)))
		return false;
	int mapID;
	target->GetParameterValue(VAR_MAPID, mapID);  // VAR_MAPID
	if (mapID != m_npc->m_characterInfo.mapID)
		return false;
	if (!m_npc->IsAttackable())
		return false;
	if (target->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel))
		return false;
	if (m_npc->IsDirectPath(target, 0) == 0)
		return false;
	return true;
}

// OFFSET: 0x00578EE7
// FUNCTION: fn_07911
bool CNPCFormula_PhysicsSupport::ProcessRevengeEnemyNoDamage(CCharacter* target)
{
	if (!m_npc->IsRechargeTime() && m_npc->GetEffective(EFST_AUTOCOUNTER, 0) == 0)
		return true;
	if (m_npc->GetEffectState() & EFFECTSTATE_BURROW)
		return true;
	if (m_npc->GetEffective(EFST_BLADESTOP, 0) != 0) {  // EFST_BLADESTOP
		m_npc->m_npcStateUpdater.m_npcStateInfo.reChargeTime = timeGetTime();
		return true;
	}
	return false;
}

// A player's counters to the NPC's attack: Auto Counter, Poison React and Blade Stop.
// OFFSET: 0x00578C9E
// FUNCTION: fn_07910
bool CNPCFormula_PhysicsSupport::ProcessActionAttackCounter(CCharacter* target)
{
	if (target->GetType() != PC_TYPE)  // PC_TYPE
		return false;
	CPC* pc = (CPC*)target;
	if (pc->GetEffective(EFST_AUTOCOUNTER, 0) == 1) {  // EFST_AUTOCOUNTER
		int npcDir;
		int pcDir[3];
		m_npc->GetParameterValue(VAR_CURDIR, npcDir);
		pc->GetParameterValue(VAR_CURDIR, pcDir[0]);
		pcDir[1] = pcDir[0] - 1 < 0 ? 7 : pcDir[0] - 1;
		pcDir[2] = (pcDir[0] + 1) % 8;
		if (npcDir != pcDir[0] && npcDir != pcDir[1] && npcDir != pcDir[2]) {
			pc->UpdateEffective(EFST_AUTOCOUNTER, 1, 0);
			pc->m_packetHandler.CounterAttack(m_npc->GetAccountID());
			m_npc->m_npcStateUpdater.m_npcStateInfo.reChargeTime = timeGetTime();
			return true;
		}
		pc->ResetEffective(EFST_AUTOCOUNTER, 0);
	}
	if (pc->GetEffective(EFST_POISONREACT, 1) == 1 && m_npc->IsRightProperty(PROPERTY_POISON)) {  // EFST_POISONREACT against a poison NPC
		pc->UpdateEffective(EFST_POISONREACT, 1, 1);
		pc->m_packetHandler.CounterAttack(m_npc->GetAccountID());
		m_npc->m_npcStateUpdater.m_npcStateInfo.reChargeTime = timeGetTime();
		return true;
	}
	if (pc->GetEffective(EFST_BLADESTOPREADY, 0) != 0 && pc->IsMyArea(m_npc, 2)) {  // 0x578dae
		static CSkillTypeInfo* cpSK_MO_BLADESTOP = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MO_BLADESTOP);
		if (cpSK_MO_BLADESTOP == 0)
			return true;
		int time = static_cast<SK_MO_BLADESTOP*>(cpSK_MO_BLADESTOP)->GetHoldTime(pc->GetEffective(EFST_BLADESTOPREADY, 0));
		if (m_npc->m_characterInfo._class == 1)  // a boss is held for a fifth of the time
			time /= 5;
		pc->ResetEffective(EFST_BLADESTOPREADY, 0);
		pc->SetEffective(EFST_BLADESTOP, time, m_npc->GetAccountID(), 0, 0, 0);  // MO_BLADESTOP holds both
		m_npc->SetEffective(EFST_BLADESTOP, time, pc->GetAccountID(), 0, 0, 0);
		return true;
	}
	pc->Act_EFST_KAAHI();
	return false;
}

// OFFSET: 0x00578C14
// FUNCTION: fn_07909
void CNPCFormula_PhysicsSupport::PreWork_BeforeActionAttack(CCharacter* target)
{
	if (m_npc->GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)  // EFST_CLOAKINGEXCEED
		m_npc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
	int poison = m_npc->GetEffective(EFST_ENCHANTPOISON, 0);  // EFST_ENCHANTPOISON
	if (poison != 0)
		m_npc->SetHandicapState(HEALTH_POISON, target, poison, m_npc->GetAttackMotionTime(), 0, 0, 0);
	if ((m_npc->m_characterPInfo.effectState & 4) != 0 && m_npc->GetEffective(EFST_INVISIBLE, 0) == 0)  // EFST_INVISIBLE
		m_npc->ResetEffectState(EFFECTSTATE_HIDING);
}

// `action` gets 10 for an Auto Counter strike, else 0.
// OFFSET: 0x00578659
// FUNCTION: fn_07896
int CNPCFormula_PhysicsSupport::GetActionAttackDamage(CCharacter* target, int& action, int isRangeAttack)
{
	const int golden = m_npc->GetEffective(EFST_GOLDENE_FERSE, 2);  // EFST_GOLDENE_FERSE
	action = ACTION_ATTACK;
	int damage;
	if (m_npc->GetEffective(EFST_AUTOCOUNTER, 0) != 0) {  // EFST_AUTOCOUNTER
		damage = m_npc->GetAttackFinalDamage(target, 100, 120, 0, 0, isRangeAttack);
		action = ACTION_ATTACK_CRITICAL;
		m_npc->ResetEffective(EFST_AUTOCOUNTER, 0);
	}
	else if (m_npc->GetEffective(EFST_MAGICATTACK, 0) != 0)  // EFST_MAGICATTACK
		damage = m_npc->GetMagicAttackFinalDamage(target, 100, 100, 0 , -1);
	else {
		if (isRangeAttack == 0 && golden != 0 && GetServerRandom(0, 20000) % 100 < golden)
			damage = m_npc->GetAttackFinalDamage(target, 100, 100, 0, 6, 0);
		else
			damage = m_npc->GetAttackFinalDamage(target, 100, 100, 0, 0, isRangeAttack);
	}
	return damage;
}
