// NPCFormula.obj: an NPC's skill attack and the damage modifiers it applies as attacker and as target (base build
// PDB). Checked against the cut (formula48).
#include "../shared/AegisChanges.h"
#include "../../common/packet.h"
#include "GameNames.h"
#include "PC.h"
#include "NPC.h"
#include "NPCFormula_SkillAttackSupport.h"
#include "ActorFormula_CommonSupport.h"
#include "SKILLATTACK_MSG.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_WL_WHITEIMPRISON.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include <stdlib.h>
#include "ZoneEnums.h"
#include "SkillID.h"
// the target's resistance to the attack's property (m_resistByProperty, +0x434) lowers the value; a player target
// hit by a magic skill adds its magic damage percent (CPCBattle::GetMagicDamagePercent_PROP) on top
// OFFSET: 0x005773DC
// FUNCTION: fn_07862
int CNPC::GetTargetSTDValue(CCharacter* target, int value, unsigned short skill, int property)
{
	int result = m_resistByProperty(property) * value / -100;  // +0x44c
	if (0 != skill && target->GetType() == PC_TYPE && g_skillTypeInfoMgr.GetSkillPattern(skill) == 2)
	{
		int percent = ((CPC*)target)->m_pcBattle.GetMagicDamagePercent_PROP((unsigned short)property);
		if (percent != 0)
			result += (value + result) * percent / 100;
	}
	return result;
}


// 0x451063: the skill's own range decides, not the distance; name ours
// OFFSET: 0x00451063
// FUNCTION: fn_02571
static int IsRangeSkillAttackAsb7(bool in_isRange, unsigned short in_SKID)
{
	switch (in_SKID)
	{
	case SKID_LK_SPIRALPIERCE:
	case SKID_SR_RAMPAGEBLASTER:
		return 1;
	case SKID_NPC_MAXPAIN_ATK:
		return 0;
	}
	return in_isRange;
}

// OFFSET: 0x004511E7
// FUNCTION: fn_02573
int CNPC::SkillAttack(SKILLATTACK_MSG* msg, int a, int b, const bool c)
{
	const int originalSKID = msg->SKID;
	unsigned long srcAID = msg->srcAID;
	if (srcAID == 0)
		srcAID = GetAccountID();

	CCharacter* const target = CCharacterMgr::GetObj()->FastFindCharacter(msg->targetAID);
	if (target == NULL)
		return 0;
	const std::tuple<bool, int, int, bool, CSkillTypeInfo*> info = GetSkillAttackInfo(target, msg);
	if (std::get<0>(info) == false)
		return 0;

	int property = std::get<1>(info);
	const int damage = GetSkillAttackDamage(property, std::get<2>(info), std::get<3>(info), target, msg, a, b);
	return ApplySkillAttack(std::get<4>(info), originalSKID, srcAID, damage, property, std::get<2>(info), std::get<3>(info), target, msg);
}

// OFFSET: 0x00451282
// FUNCTION: fn_02574
int CNPC::GetSkillAttackDamage(int& in_Property, int in_Pattern, int in_isRangeAttack, CCharacter* in_cpTarget,
	SKILLATTACK_MSG* in_msg, int in_Percent, int in_Percent2)
{
	CNPCFormula_SkillAttackSupport formula(this);
	return formula.GetSkillAttackDamage(in_cpTarget, in_Percent, in_Percent2, in_Property, in_Pattern, in_isRangeAttack, in_msg);
}

// the reflections, the packet (a random number for a player under EFST 0x22 or 0x15b) and the damage command on the target
// OFFSET: 0x004512AE
// FUNCTION: fn_02575
int CNPC::ApplySkillAttack(CSkillTypeInfo* in_pInfo, int in_OriginalSKID, unsigned long in_SrcAID, int in_Damage, int in_Property,
	int in_Pattern, bool in_isRangeAttack, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_msg)
{
	CNPCFormula_SkillAttackSupport formula(this);
	bool redirected = false;
	const int targetType = in_cpTarget->GetType();
	if (in_Damage > 0 && (targetType == PC_TYPE || targetType == NPC_MERSOL_TYPE || targetType == NPC_MOB_TYPE))
	{
		CCharacter* const oldTarget = in_cpTarget;
		in_cpTarget = formula.ModifyAttackDamage(in_cpTarget, in_Damage, in_isRangeAttack, in_msg->SKID, in_msg->skLevel, true,
			in_Pattern, in_Property);
		if (oldTarget != in_cpTarget)
			redirected = true;
		if (in_Damage <= 0)
		{
			NotifyMissSkill(in_msg->SKID, in_msg->targetAID, in_SrcAID, 0);
			return 0;
		}
		formula.Check_LIGHTGUARD(in_cpTarget, in_Damage);
		formula.Check_IMITATIONSKILL(in_cpTarget, in_OriginalSKID, in_msg->skLevel);
	}

	PACKET_ZC_NOTIFY_SKILL2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = in_msg->SKID;
	packet.AID = in_SrcAID;
	packet.targetID = in_msg->targetAID;
	packet.startTime = timeGetTime();
	packet.attackMT = GetAttackMotionTime();
	int attackedMT = 0;
	in_cpTarget->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
	packet.attackedMT = attackedMT;
	packet.level = GetType() == 8 ? in_msg->skLevel : -1;
	packet.count = in_msg->m_HitCount;
	packet.action = in_msg->actionType;
	if (packet.count > 1)
	{
		if (in_msg->m_Flag != 0)
			in_Damage /= packet.count;
		in_Damage *= packet.count;
		packet.action = ACTION_ATTACK_MULTIPLE;
	}
	if (!in_cpTarget->IsDamageMotionPossible())
		packet.action = packet.action == ACTION_ATTACK_MULTIPLE ? 9 : 4;

	if (in_Damage > 0)
	{
		bool reflected = false;
		formula.TargetReflectSkillDamage(in_cpTarget, in_Damage, in_msg, in_pInfo, in_isRangeAttack, in_Pattern, reflected, in_Property);
		if (reflected == true)
			return 0;
		if (formula.Check_KAITE(in_cpTarget, in_Damage, &packet, in_pInfo, in_Pattern) == true)
			return 0;
	}

	packet.damage = in_Damage;
	if (in_cpTarget->GetType() == PC_TYPE && (in_cpTarget->GetEffective(EFST_ILLUSION, 0) != 0 || in_cpTarget->GetEffective(EFST_PYREXIA, 0) != 0))
	{
		const int r = GetServerRandom(0, 20000) % 5;
		if (r == 4)
			packet.damage = GetServerRandom(10000, 32000);
		else
		{
			int lo = 1;
			for (int i = 0; i < r; ++i)
				lo *= 10;
			packet.damage = GetServerRandom(lo, lo * 10);
		}
	}

	if (in_msg->SKID != SKID_NPC_SELFDESTRUCTION)
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		if (redirected)
		{
			packet.level = -1;
			packet.SKID = 0;
			packet.attackMT = 0;
			packet.AID = in_cpTarget->GetAccountID();
			packet.targetID = in_cpTarget->GetAccountID();
			CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		}
	}

	in_msg->finalDamage = in_Damage;
	if (in_Damage > 0)
	{
		if (in_msg->SKID == SKID_NPC_BLOODDRAIN || in_msg->SKID == SKID_NPC_ENERGYDRAIN)
		{
			COMMAND_QUEUE command;
			command.commandID = HPPLUS_IN;
			command.executionTime = timeGetTime() + 1200;
			command.sender = GetAccountID();
			command.par1 = in_Damage;
			InsertCommand(&command);
		}

		{
			COMMAND_QUEUE command;
			command.commandID = in_msg->m_HitCount > 1 ? MULTIPLE_ATTACKED_IN : 6;
			if (in_msg->srcAID == 0 && in_msg->SKID != SKID_NPC_SELFDESTRUCTION)
				command.executionTime = timeGetTime() + (packet.attackMT > 1000 ? 1000 : packet.attackMT);
			else
				command.executionTime = timeGetTime();
			command.sender = GetMyCreatorPCAID() != 0 ? GetMyCreatorPCAID() : GetAccountID();
			if (2 == (short)in_Pattern)
				command.par3 |= 2;
			command.par1 = in_Damage;
			command.par4 = !in_isRangeAttack;
			command.par5 = in_msg->SKID;
			command.par6 = in_Property;
			in_cpTarget->InsertCommand(&command);
		}
		return 1;
	}
	return 0;
}

// OFFSET: 0x004516B8
// FUNCTION: fn_02576
std::tuple<bool, int, int, bool, CSkillTypeInfo*> CNPC::GetSkillAttackInfo(CCharacter* in_cpTarget, SKILLATTACK_MSG* in_msg)
{
	if (SKID_WZ_FROSTNOVA == in_msg->SKID)
		in_msg->SKID = SKID_MG_FROSTDIVER;
	if (CNPCFormula_SkillAttackSupport::IsEnableSkillAttack(this, in_cpTarget, in_msg) == false)
		return std::tuple<bool, int, int, bool, CSkillTypeInfo*>(false, PROPERTY_NOTHING, 0, false, nullptr);

	CSkillTypeInfo* const info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_msg->SKID);
	const int skillProperty = info != NULL ? info->GetProperty() : 0;
	const int property = in_msg->Property != -1 ? in_msg->Property : skillProperty;
	const int pattern = info != NULL ? info->GetPattern() : -1;
	int isRangeAttack = 0;
	if (info != NULL)
		isRangeAttack = IsRangeSkillAttackAsb7(info->GetAttackRange(in_msg->m_SKLevel) >= 4, in_msg->SKID);
	return std::tuple<bool, int, int, bool, CSkillTypeInfo*>(true, property, pattern, isRangeAttack == 1, info);
}

// the target side: EFST 0x2f level 5 takes 1, EFST 0x11f an eighth of a ranged non-magic hit, then the damage-to-zero
// checks and the target's own modifiers
// OFFSET: 0x00577451
// FUNCTION: fn_07863
void CNPC::ModifyDamage(int& damage, int isRangeAttack, int type, CCharacter* attacker, unsigned short skill)
{
	CActorFormula_CommonSupport formula(this);
	if (damage <= 0)
		return;
	if (GetEffective(EFST_NOACTION, 0) == 5)
	{
		damage = 1;
		return;
	}
	if (isRangeAttack != 0 && type != 2 && GetEffective(EFST_NPC_DEFENDER, 0) != 0)
	{
		damage /= 8;
		return;
	}
	if (formula.Check_TargetDamageToZero(attacker, damage, type, skill, isRangeAttack) == true)
		return;
	formula.Check_TargetModifyDamage(attacker, damage, isRangeAttack, type, skill);
}

// the NPC is hit: x1.5 under its property's weakness state, SK_WL_WHITEIMPRISON, x1.5 under handicap 0x20, EFST 0x1d3
// against normal attacks (85%, 50% ranged), EFST_VOLCANIC_ASH, and monsters that always take 1
// OFFSET: 0x005774E1
// FUNCTION: fn_07864
void CNPC::ModifyDamage_ATKED(CCharacter* attacker, int& damage, int isRangeAttack, int type, int property, int skill)
{
	if (damage <= 0)
		return;
	if (property == PROPERTY_WATER)
	{
		if (GetEffective(EFST_FIRE_INSIGNIA, 0) != 0)
			damage = (int)((double)damage * 1.5);
	}
	else if (property == PROPERTY_WIND)
	{
		if (GetEffective(EFST_WATER_INSIGNIA, 0) != 0)
			damage = (int)((double)damage * 1.5);
	}
	else if (property == PROPERTY_GROUND)
	{
		if (GetEffective(EFST_WIND_INSIGNIA, 0) != 0)
			damage = (int)((double)damage * 1.5);
	}
	else if (property == PROPERTY_FIRE)
	{
		if (GetEffective(EFST_EARTH_INSIGNIA, 0) != 0)
			damage = (int)((double)damage * 1.5);
	}

	if (SK_WL_WHITEIMPRISON::ModifyDamageATKED(this, attacker, damage, skill) <= 0)
		return;
	if (IsHandicapState(HANDICAPSTATE_DEEPSLEEP))
		damage = (int)((double)damage * 1.5);
	if (type == 1 && GetEffective(EFST_FIRE_EXPANSION_SMOKE_POWDER, 0) != 0)
	{
		int percent = isRangeAttack != 0 ? 50 : 85;
		damage = (int)((double)percent / 100.0 * damage);
	}
	CActorFormula_CommonSupport formula(this);
	formula.Check_VOLCANIC_ASH(damage, property);
	// 0x5775f0: monsters that take a tenth, a hundredth or a thousandth of the damage
	if (m_characterInfo.attr & 0x200)
		damage = (int)(damage * 0.1);
	if (m_characterInfo.attr & 0x400)
		damage = (int)(damage * 0.01);
	if (m_characterInfo.attr & 0x800)
		damage = (int)(damage * 0.001);
	if (damage > 1 && IsMustDamageOne(isRangeAttack, type))
		damage = 1;
}
