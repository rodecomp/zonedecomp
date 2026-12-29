// PCFormula_SkillAttackSupport.obj: a player's skill attack steps (base build PDB, formula48 #246). No Gravity source;
// written from the base build's code. The friend in CActor and CPC lets it reach their non-public damage helpers.
#include "AegisChanges.h"
#include "ITP.h"
#include "GameNames.h"
#include "PC.h"
#include "PCFormula_SkillAttackSupport.h"
#include "PCSkill.h"
#include "MapRes.h"
#include "CharacterMgr.h"
#include "IVItItem.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include <mmsystem.h>

// OFFSET: 0x00457B0D
// FUNCTION: fn_02680
bool CPCFormula_SkillAttackSupport::IsEnableSkillAttack(CPC* in_cpPC, CCharacter* target, SKILLATTACK_MSG* msg)
{
	int state;
	target->GetParameterValue(VAR_STATE, state);
	if (state == 5)
		return false;

	int effectState;
	target->GetParameterValue(VAR_EFFECTSTATE, effectState);
	if (effectState & EFFECTSTATE_SPECIALHIDING)
		return false;
	if ((effectState & EFFECTSTATE_BURROW) && g_skillTypeInfoMgr.GetProperty(msg->SKID) != 2)
		return false;

	unsigned long flag = 2;
	if (msg->SKID == SKID_AM_DEMONSTRATION)
		flag = 6;
	switch (msg->SKID)
	{
	case SKID_HT_LANDMINE:
	case SKID_HT_FREEZINGTRAP:
	case SKID_HT_BLASTMINE:
	case SKID_HT_CLAYMORETRAP:
	case SKID_RA_CLUSTERBOMB:
	case SKID_RA_FIRINGTRAP:
	case SKID_RA_ICEBOUNDTRAP:
		flag |= 4;
		break;
	}

	if (msg->par1 != -30000 && !target->IsTarget(in_cpPC, flag))
		return false;

	if (msg->SKID != SKID_PA_GOSPEL && !in_cpPC->IsAttackable(msg->SKID))
		return false;

	int x;
	int y;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	if (in_cpPC->m_mapRes != NULL)
	{
		if (msg->m_Kind == 1 && !in_cpPC->m_mapRes->IsDirectPath(msg->m_Cell1, msg->m_Cell2, x, y, 0))
			return false;

		if (in_cpPC->GetEffective(EFST_STAR2, 0))
		{
			if (SKID_NPC_CRITICALWOUND == msg->SKID && msg->targetAID == in_cpPC->GetAccountID())
				return false;
			int maxHP;
			in_cpPC->GetParameterValue(VAR_MAXHP, maxHP);
			int hp;
			in_cpPC->GetParameterValue(VAR_HP, hp);
			if (hp < maxHP / 5)
			{
				in_cpPC->m_pcClientUpdater.OnDead(0);
				return false;
			}
		}

		return true;
	}
	return false;
}

// OFFSET: 0x00580202
// FUNCTION: fn_08047
int CPCFormula_SkillAttackSupport::GetSkillAttackProperty(SKILLATTACK_MSG* msg, CSkillTypeInfo* info)
{
	int property = info ? info->GetProperty() : 0;
	if (msg == NULL)
		return property;

	if (msg->SKID >= SKID_SL_STIN && msg->SKID <= SKID_SL_SMA)
	{
		if (m_pc->GetEffective(EFST_PROPERTYWATER, 0))
			property = PROPERTY_WATER;
		else if (m_pc->GetEffective(EFST_PROPERTYFIRE, 0))
			property = PROPERTY_FIRE;
		else if (m_pc->GetEffective(EFST_PROPERTYDARK, 0))
			property = PROPERTY_DARKNESS;
		else if (m_pc->GetEffective(EFST_ASPERSIO, 0))
			property = PROPERTY_SAINT;
		else if (m_pc->GetEffective(EFST_PROPERTYTELEKINESIS, 0))
			property = PROPERTY_TELEKINESIS;
		else if (m_pc->GetEffective(EFST_PROPERTYWIND, 0))
			property = PROPERTY_WIND;
		else if (m_pc->GetEffective(EFST_PROPERTYGROUND, 0))
			property = PROPERTY_GROUND;
	}
	else if (msg->SKID == SKID_GS_GROUNDDRIFT)
	{
		switch (msg->par1)
		{
		case 0xbe: property = PROPERTY_WIND; break;
		case 0xbf: property = PROPERTY_DARKNESS; break;
		case 0xc0: property = PROPERTY_POISON; break;
		case 0xc1: property = PROPERTY_WATER; break;
		case 0xc2: property = PROPERTY_FIRE; break;
		}
	}
	else if (msg->SKID == SKID_LG_SHIELDSPELL)
	{
		if (m_pc->GetEffective(EFST_SHIELDSPELL_MDEF, 0) == 1)
			property = PROPERTY_SAINT;
	}
	else if (msg->SKID == SKID_LG_HESPERUSLIT)
	{
		if (msg->m_HitCount == 5)
			property = PROPERTY_SAINT;
	}
	else if ((unsigned int)(msg->SKID - SKID_SP_SPA) <= SKID_SP_SWHOO - SKID_SP_SPA)  // 0x58039e: the property Mild Wind gave
		property = m_pc->GetEffective(EFST_TK_SEVENWIND, 0);
	else
	{
		std::pair<bool, int> changed = m_pc->m_fvarindhistory_Appoint_Skill_Change_Property(msg->SKID);
		if (changed.first == true)
			property = changed.second;
	}
	return property;
}

// OFFSET: 0x0058016D
// FUNCTION: fn_08046
int CPCFormula_SkillAttackSupport::GetSkillAttackPattern(SKILLATTACK_MSG* msg, CSkillTypeInfo* info)
{
	int pattern = info ? info->GetPattern() : 0;
	if (msg->SKID == SKID_DA_CARTSWING)
	{
		if (GetServerRandom(0, 20000) % 2 == 0)
			pattern = 2;
	}
	else if (msg->SKID == SKID_LG_SHIELDSPELL)
	{
		if (m_pc->GetEffective(EFST_SHIELDSPELL_DEF, 0) == 1)
			pattern = 1;
		else if (m_pc->GetEffective(EFST_SHIELDSPELL_MDEF, 0) == 1)
			pattern = 2;
	}
	return pattern;
}

// 0x52b9e4, name ours: false for the skills that add the property damage themselves
// OFFSET: 0x005804AA
// FUNCTION: fn_08049
static bool IsPlusPropertyDamageSkill(int in_SKID, bool in_isPlus)
{
	if (in_SKID == SKID_ASC_BREAKER || in_SKID == SKID_NPC_MAGMA_ERUPTION_DOTDAMAGE || in_SKID == SKID_NC_ARMSCANNON ||
		in_SKID == SKID_GN_CARTCANNON || in_SKID == SKID_SR_FLASHCOMBO_ATK_STEP1)
		return false;
	return in_isPlus;
}

// OFFSET: 0x0057FFBB
// FUNCTION: fn_08044
int CPCFormula_SkillAttackSupport::GetSkillAttackDamage(CCharacter* target, int percent, int hitPercent, int& property,
	int type, int isRangeAttack, SKILLATTACK_MSG* msg)  // 0x57ffbb
{
	if (0 == msg->msgtype)
		return GetFormulaSkillAttackDamage(target, percent, hitPercent, property, type, isRangeAttack, msg);
	return GetGivenSkillAttackDamage(target, percent, hitPercent, property, type, isRangeAttack, msg);
}

// OFFSET: 0x0057FEE1
// FUNCTION: fn_08043
int CPCFormula_SkillAttackSupport::GetFormulaSkillAttackDamage(CCharacter* target, int percent, int hitPercent, int property,
	int type, int isRangeAttack, SKILLATTACK_MSG* msg)
{
	int damage;
	if (type == 2)
	{
		damage = m_pc->GetMagicAttackFinalDamage(target, percent, hitPercent, msg->SKID, property);
		damage += m_pc->GetPlusPropertyDamage(target, property, damage);
	}
	else
	{
		const int calculateType = GetSkillAttackDamageCalculateType(target, msg, isRangeAttack == 1);
		damage = m_pc->GetAttackFinalDamage(target, 2, property, percent, hitPercent, calculateType, isRangeAttack,
			msg->SKID, msg->skLevel);
		if (m_pc->GetITPEquipedWeapon() == NULL)
		{
			switch (msg->SKID)
			{
			case SKID_TK_STORMKICK:
			case SKID_TK_DOWNKICK:
			case SKID_TK_TURNKICK:
			case SKID_TK_COUNTER:
				damage += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_TK_RUN, SM_GET_PLUSATTPOWER,
					m_pc->m_pcSkill.GetSkillLevel(SKID_TK_RUN, 0), 0, 0, MSGpar::CVar());
				break;
			}
		}
	}
	return damage;
}

// OFFSET: 0x0057FDA7
// FUNCTION: fn_08042
int CPCFormula_SkillAttackSupport::GetGivenSkillAttackDamage(CCharacter* target, int percent, int hitPercent, int& property,
	int type, int isRangeAttack, SKILLATTACK_MSG* msg)
{
	int damage = (int)msg->par1;
	if (damage > 0 && Check_WEAPONBLOCKING(m_pc, target, type, isRangeAttack))
		damage = 0;
	EXCEPTION_GetSkillAttackDamage_CheckDistinctDamage(target, damage, msg->SKID, isRangeAttack, type);
	const unsigned short skillId = msg->SKID;
	const bool addPropertyDamage = IsPlusPropertyDamageSkill(skillId, true);
	if (skillId == SKID_RK_DRAGONBREATH)  // 0x57fe13
	{
		int web = 0;
		Check_SPIDERWEB(target, damage, web, property);
		damage += web;
	}
	if (SKID_HW_MAGICCRASHER == skillId || SKID_LK_SPIRALPIERCE == skillId)
	{
		damage += m_pc->GetRefiningAttPower(2);
		property = m_pc->GetWeaponProperty(2, 0);
		IVItEquipItem* const weapon = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
		if (weapon != NULL && weapon->m_slotInfo.info[0] == 0xff)
		{
			if (m_pc->m_characterPInfo.attack == 0)
				property = weapon->m_slotInfo.info[1] & 0xff;
			int bonus = weapon->m_slotInfo.info[1] >> 8;  // the star crumbs' value itself (5 or 10), three stars give 40
			if (bonus == 0xf)
				bonus = 40;
			damage += bonus;
		}
	}

	if (damage != -30000 && addPropertyDamage)
		damage += m_pc->GetPlusPropertyDamage(target, property, damage);
	return damage;
}

// OFFSET: 0x0057FFF9
// FUNCTION: fn_08045
int CPCFormula_SkillAttackSupport::GetSkillAttackDamageCalculateType(CCharacter* target, SKILLATTACK_MSG* msg, const bool in_isRange)
{
	int calculateType = 1;
	switch (msg->SKID)
	{
	case SKID_BA_MUSICALSTRIKE:
	case SKID_DC_THROWARROW:
	case SKID_CG_ARROWVULCAN:
	case SKID_WM_SEVERE_RAINSTORM_MELEE:  // 0x5800b8
		calculateType = 9;
		break;
	case SKID_SN_SHARPSHOOTING:
	case SKID_NJ_KIRIKAGE:
	{
		const int critical = m_pc->m_pcproperty->m_propertys.criticalSuccess;
		int bonus = g_skillTypeInfoMgr.SendMsg(NULL, msg->SKID, SM_GETINFO_SKILL, msg->m_SKLevel, 0, 0, MSGpar::CVar());
		if (msg->SKID == SKID_SN_SHARPSHOOTING)  // 0x58006e
			bonus += in_isRange ? m_pc->m_pcBattle.m_optionInfo.plusCRI_RANGE : 0;
		if (m_pc->IsCritical(target, critical + bonus))
			calculateType = 5;
		break;
	}
	case SKID_GC_COUNTERSLASH:
	case 5070:  // 0x5800b0: a skill our lists have no name for
		calculateType = 2;
		break;
	case SKID_LG_PINPOINTATTACK:
		calculateType = 5;
		break;
	}

	if (m_pc->GetEffective(EFST_STAR2, 0))
	{
		int maxHP;
		m_pc->GetParameterValue(VAR_MAXHP, maxHP);
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime() + 500;
		command.sender = m_pc->GetAccountID();
		command.par1 = target->GetType() == PC_TYPE ? maxHP / 13 : maxHP / 50;
		command.par2 = 1;
		m_pc->InsertCommand(&command);
		calculateType |= 4;
	}
	return calculateType;
}

// OFFSET: 0x0057FBF9
// FUNCTION: fn_08041
bool CPCFormula_SkillAttackSupport::Check_KAITE(CCharacter* target, int damage, PACKET_ZC_NOTIFY_SKILL2* packet,
	CSkillTypeInfo* info, int type)
{
	if (damage <= 0 || target->GetType() != PC_TYPE || target->GetEffective(EFST_KAITE, 0) == 0 || info == NULL || type != 2
		|| info->GetType() == SKILLTYPE_TOGROUND || GetServerRandom(0, 20000) % 2 != 0)
		return false;

	target->OnShowEffect(0x1b6);

	bool reflect = true;
	if (m_pc->GetEffective(EFST_SOULLINK, 0) == 9)
	{
		if (m_pc->ConsumeItem(0x1c99, 1, NULL, 0))
			reflect = false;
	}

	if (reflect)
	{
		packet->attackMT = static_cast<CPC*>(target)->GetAttackMotionTime();
		int attackedMT = 0;
		m_pc->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
		packet->attackedMT = attackedMT;
		packet->AID = target->GetAccountID();
		packet->targetID = m_pc->GetAccountID();
		packet->damage = damage;
		CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_SEND_DAMAGEPACKET, 0x21, (int)packet, 0, MSGpar::CVar());

		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime() + packet->attackMT;
		command.sender = target->GetAccountID();
		command.par1 = damage;
		command.par2 = packet->count;
		m_pc->InsertCommand(&command);
	}

	if (target->GetEffective(EFST_KAITE, 0) <= 1)
		target->ResetEffective(EFST_KAITE, 0);
	else
		target->UpdateEffective(EFST_KAITE, -1, 0);
	return true;
}

// OFFSET: 0x005803DF
// FUNCTION: fn_08048
void CPCFormula_SkillAttackSupport::InsertSkillAttackCommandQueue(CCharacter* target, SKILLATTACK_MSG* msg, int damage,
	int b, int c, int d)
{
	COMMAND_QUEUE command;
	int delay = m_pc->GetAttackMotionTime() + 10;
	if (msg->m_HitCount == 1)
		command.commandID = ATTACKED_IN;
	else if (msg->m_HitCount >= 2)
		command.commandID = MULTIPLE_ATTACKED_IN;
	command.executionTime = msg->srcAID ? timeGetTime() : timeGetTime() + delay;
	command.sender = m_pc->GetAccountID();
	command.par1 = damage;
	command.par2 = msg->m_HitCount;
	command.par3 |= 1;
	if (2 == (short)b)
		command.par3 |= 2;
	command.par4 = (d == 0);
	command.par5 = msg->SKID;
	command.par6 = c;
	target->InsertCommand(&command);
	msg->finalDamage = damage;
}
