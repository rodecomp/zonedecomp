// NPCFormula_SkillAttackSupport.obj: an NPC's skill attack steps (base build PDB, formula48 #246). No Gravity source;
// written from the base build's code. The friend in CActor and CNPC lets it reach their protected damage helpers.
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "NPCFormula_SkillAttackSupport.h"
#include "NPC.h"
#include "MapRes.h"
#include "CharacterMgr.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "ZoneEnums.h"
#include "ZoneScript.h"
#include "ZoneProcessStuff.h"
#include <mmsystem.h>

// The NPC's int at +0x560 (no name in the PDB; checked before a monster may skill another monster)
// OFFSET: 0x0045109A
// FUNCTION: fn_02572
bool CNPCFormula_SkillAttackSupport::IsEnableSkillAttack(CNPC* in_cpNPC, CCharacter* target, SKILLATTACK_MSG* msg)
{
	int state;
	target->GetParameterValue(VAR_STATE, state);
	if (state == 5)
		return false;

	int effectState;
	target->GetParameterValue(VAR_EFFECTSTATE, effectState);
	if (effectState & EFFECTSTATE_SPECIALHIDING)
		return false;

	if (in_cpNPC->m_characterInfo._class != 1 && (effectState & EFFECTSTATE_BURROW))
	{
		if (g_skillTypeInfoMgr.GetProperty(msg->SKID) != 2)
			return false;
	}

	if (target->GetType() == NPC_MOB_TYPE && in_cpNPC->GetType() == NPC_MOB_TYPE)
	{
		if (!(msg->SKID == SKID_NPC_SELFDESTRUCTION || msg->SKID == SKID_HT_CLAYMORETRAP || msg->SKID == SKID_HT_FREEZINGTRAP
			|| msg->SKID == SKID_AL_HEAL || msg->SKID == SKID_MA_FREEZINGTRAP || msg->SKID == SKID_WL_WHITEIMPRISON)
			&& in_cpNPC->GetMyCreatorPCAID() == 0)
			return false;
	}

	if (!target->IsTarget(in_cpNPC, 2))
		return false;

	int job;
	target->GetParameterValue(VAR_JOB, job);
	if (job == JT_EMPELIUM)
		return false;

	int cls;
	target->GetParameterValue(VAR_CLASS, cls);
	if (cls == 4)
		return false;

	int x = 0;
	int y = 0;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	if (msg->m_Kind == 1 && !in_cpNPC->m_mapRes->IsDirectPath(msg->m_Cell1, msg->m_Cell2, x, y, 0))
		return false;

	return true;
}

// OFFSET: 0x005790FC
// FUNCTION: fn_07913
int CNPCFormula_SkillAttackSupport::GetSkillAttackDamage(CCharacter* target, int percent, int baseATK, int& property,
	int type, int isRangeAttack, SKILLATTACK_MSG* msg)
{
	int damage;
	if (msg->msgtype == 0)
	{
		if (type == 2)
		{
			damage = m_npc->GetMagicAttackFinalDamage(target, percent, baseATK, msg->SKID, -1);
			damage += m_npc->GetPlusPropertyDamage(target, property, damage);
		}
		else
		{
			damage = m_npc->GetAttackFinalDamage(target, percent, baseATK, msg->SKID, property, isRangeAttack);
		}
		return damage;
	}
		damage = msg->par1;
		if (damage > 0 && Check_WEAPONBLOCKING(m_npc, target, type, isRangeAttack))
			damage = 0;
		EXCEPTION_GetSkillAttackDamage_CheckDistinctDamage(target, damage, msg->SKID, isRangeAttack, type);

		if (!(msg->SKID == SKID_ASC_BREAKER || msg->SKID == SKID_WL_WHITEIMPRISON
			|| (msg->SKID == SKID_NPC_SELFDESTRUCTION && msg->skLevel == 2)))
		{
			int currentState;
			target->GetParameterValue(VAR_CURRENTSTATE, currentState);
			return damage + g_zoneScript.GetAttackPlusPower(currentState, property, damage);
		}
	return damage;
}

// OFFSET: 0x00578F49
// FUNCTION: fn_07912
bool CNPCFormula_SkillAttackSupport::Check_KAITE(CCharacter* target, int damage, PACKET_ZC_NOTIFY_SKILL2* packet,
	CSkillTypeInfo* info, int type)
{
	if (damage > 0 && target->GetType() == PC_TYPE && target->GetEffective(EFST_KAITE, 0) != 0 && info != NULL && type == 2
		&& info->GetType() != SKILLTYPE_TOGROUND && GetServerRandom(0, 20000) % 2 == 0)
	{
		int level;
		m_npc->GetParameterValue(VAR_CLEVEL, level);
		int cls;
		m_npc->GetParameterValue(VAR_CLASS, cls);

		if (level < 80 && cls != 1)
		{
			target->OnShowEffect(0x1b6);
			packet->attackMT = static_cast<CPC*>(target)->GetAttackMotionTime();
			int attackedMT = 0;
			m_npc->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
			packet->attackedMT = attackedMT;
			packet->AID = target->GetAccountID();
			packet->targetID = m_npc->GetAccountID();
			packet->damage = damage;
			CCharacterMgr::GetObj()->SendMsg(NULL, m_npc, CM_SEND_DAMAGEPACKET, 0x21, (int)packet, 0, MSGpar::CVar());

			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime() + packet->attackMT;
			command.sender = target->GetAccountID();
			command.par1 = damage;
			command.par2 = packet->count;
			m_npc->InsertCommand(&command);

			if (target->GetEffective(EFST_KAITE, 0) <= 1)
				static_cast<CActor*>(target)->UpdateEffectiveTime(EFST_KAITE, -60000);
			else
				target->UpdateEffective(EFST_KAITE, -1, 0);
			return true;
		}
	}

	return false;  // ASB7: 0x578f49: state 261 no longer helps against bosses and high levels
}
