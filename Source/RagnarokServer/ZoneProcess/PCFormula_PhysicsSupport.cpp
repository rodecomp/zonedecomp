// PCFormula_PhysicsSupport.obj: a player's physical damage formula steps and action attack steps (base build PDB).
// phys43 (#230) started it, formula44 (#236) and formula45 (#238) finished it: all functions in source, see
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "PCFormula_PhysicsSupport.h"
#include "ActorFormula_CommonSupport.h"
#include "Skills/SK_RA_TOOTHOFWUG.h"
#include "Skills/SK_MO_BLADESTOP.h"
#include <memory>
#include "CRACE_INFO.h"
#include "EStateTypeInfoCommon.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "PCStuff.h"
#include "MSGpar.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneScript.h"
#include "MapRes.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "PCPacketHandler.h"
#include "PCPacketHandlerPackets.h"

// The base ATK modifiers by skill: the table is a function-local static, filled once (the base build's anonymous
// namespace classes, vtable slot 0 is the call operator).
namespace
{
	class lcPhysicsBaseATKPowerModifier
	{
public:
		virtual std::pair<int, bool> operator()(CPC* pc, CCharacter* target, int atk, int percent) const;
		lcPhysicsBaseATKPowerModifier() {}
		virtual ~lcPhysicsBaseATKPowerModifier() {}
	};

	class lcPhysicsBaseATKPowerModifier_WUGATTACK : public lcPhysicsBaseATKPowerModifier
	{
public:
		virtual std::pair<int, bool> operator()(CPC* pc, CCharacter* target, int atk, int percent) const;
		lcPhysicsBaseATKPowerModifier_WUGATTACK() {}
		~lcPhysicsBaseATKPowerModifier_WUGATTACK() {}
	};

	class lcPhysicsBaseATKPowerModifier_LK_SPIRALPIERCE : public lcPhysicsBaseATKPowerModifier
	{
public:
		virtual std::pair<int, bool> operator()(CPC* pc, CCharacter* target, int atk, int percent) const;
		lcPhysicsBaseATKPowerModifier_LK_SPIRALPIERCE() {}
		~lcPhysicsBaseATKPowerModifier_LK_SPIRALPIERCE() {}
	};


// OFFSET: 0x0057CFC8
// FUNCTION: fn_07993
std::pair<int, bool> lcPhysicsBaseATKPowerModifier::operator()(CPC* pc, CCharacter* target, int atk, int percent) const
{
	return std::make_pair(atk, false);
}

// OFFSET: 0x0057D067
// FUNCTION: fn_07995
std::pair<int, bool> lcPhysicsBaseATKPowerModifier_WUGATTACK::operator()(CPC* pc, CCharacter* target, int atk, int percent) const
{
	int level = pc->m_pcSkill.GetSkillLevel(SKID_RA_TOOTHOFWUG, 0);
	int plus = level > 0 ? SK_RA_TOOTHOFWUG::GetPlusATKAmount(level) : 0;
	return std::make_pair((plus + atk) * percent / 100, true);
}

// OFFSET: 0x0057CFDB
// FUNCTION: fn_07994
std::pair<int, bool> lcPhysicsBaseATKPowerModifier_LK_SPIRALPIERCE::operator()(CPC* pc, CCharacter* target, int atk, int percent) const
{
	int value = (int)(atk * 0.7);
	CITP* weapon = pc->GetITPEquipedWeapon();
	if (weapon != NULL)
		value = (int)((weapon->m_weight / 10) * 0.7 + value);
	int scale = target->GetScale();
	if (scale == 1)
		value = (int)(value * 0x73 / 100.0);
	else if (scale == 0)
		value = (int)(value * 0x82 / 100.0);
	return std::make_pair(value, false);
}

	typedef std::map<int, std::tr1::shared_ptr<lcPhysicsBaseATKPowerModifier> > ModifierMap;

	// OFFSET: 0x0057DC4D
	// FUNCTION: fn_08007
	ModifierMap GetModifierTbl()
	{
		ModifierMap tbl;
		std::map<int, int> categories = GetSkillCategoryTbl();
		for (std::map<int, int>::iterator it = categories.begin(); it != categories.end(); ++it)
		{
			if (it->second == 0xa)
				tbl.insert(std::make_pair(it->first, std::tr1::shared_ptr<lcPhysicsBaseATKPowerModifier>(
					new(std::nothrow) lcPhysicsBaseATKPowerModifier_WUGATTACK)));
		}
		tbl.insert(std::make_pair(0x18d, std::tr1::shared_ptr<lcPhysicsBaseATKPowerModifier>(
			new(std::nothrow) lcPhysicsBaseATKPowerModifier_LK_SPIRALPIERCE)));
		return tbl;
	}

	// OFFSET: 0x0057EB1B
	// FUNCTION: fn_08021
	std::pair<int, bool> ModifyPhysicsBaseATKPower(int skill, CPC* pc, CCharacter* target, int atk, int percent)
	{
		static ModifierMap Tbl = GetModifierTbl();
		ModifierMap::iterator it = Tbl.find(skill);
		return it != Tbl.end() ? (*it->second)(pc, target, atk, percent) : std::make_pair(atk, false);
	}
}

void CPCFormula_PhysicsSupport::Check_OVERTHRUST()
{
	if (m_pc->GetEffective(EFST_OVERTHRUST, 0) != 0 || m_pc->GetEffective(EFST_OVERTHRUSTMAX, 0) != 0)
	{
		if (GetServerRandom(0, 20000) % 1000 < 1)
			m_pc->OnDamagedWeapon();
	}
}

// OFFSET: 0x0057EECC
// FUNCTION: fn_08025
void CPCFormula_PhysicsSupport::ModifyPlusATKPercent_PhysicsFinalDamage(int& percent, unsigned short skill)
{
	if (m_pc->m_characterInfo.ATKPercent == 0)
	{
		percent = 0;
		return;
	}
	percent += m_pc->m_characterInfo.ATKPercent - 100;
	int overThrust = m_pc->GetEffective(EFST_OVERTHRUST, 0);
	if (overThrust != 0)
		percent += overThrust * 5;
	else
		percent += m_pc->GetEffective(EFST_OVERTHRUSTMAX, 0);
	percent += m_pc->GetEffective(EFST_PATTACK, 0);
	if (m_pc->GetEffective(EFST_BERSERK, 0) > 0)
		percent += 200;
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (weapon != 0 && weapon->GetClass() == WEAPONTYPE_CATARRH)
	{
		percent += g_skillTypeInfoMgr.SendMsg(0, SKID_ASC_KATAR, 0xe,
			(short)(unsigned short)m_pc->GetSkillLevel(SKID_ASC_KATAR, 0), 0, 0, MSGpar::CVar()) * percent / 100;
	}
	// 0x57efa5: Giant Growth, half as much on a player-killing or siege map
	if (m_pc->GetEffective(EFST_GIANTGROWTH, 0) > 0 && GetPureJob(m_pc->m_characterInfo.job) == JT_RUNE_KNIGHT
		&& !g_skillTypeInfoMgr.IsSkillCategory(skill, 11))
	{
		if (!m_pc->IsItPossible(0) && !m_pc->IsSiegeMode())
			percent += 250;
		else
			percent += 125;
	}
}

// OFFSET: 0x0057F010
// FUNCTION: fn_08026
void CPCFormula_PhysicsSupport::ModifyPlusHITPercent_PhysicsFinalDamage(int& percent)
{
	percent += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_BS_WEAPONRESEARCH, 0xe, (short)(unsigned short)m_pc->GetSkillLevel(SKID_BS_WEAPONRESEARCH, 0), 0, 0,
		MSGpar::CVar());
}

// OFFSET: 0x0057F362
// FUNCTION: fn_08030
void CPCFormula_PhysicsSupport::PreWork_BeforeGetPhysicsFinalDamage(int& atkPercent, int& hitPercent,
	unsigned short skill)
{
	  // 0x57f362: no weapon breaks here in ASB7
	ModifyPlusATKPercent_PhysicsFinalDamage(atkPercent, skill);
	ModifyPlusHITPercent_PhysicsFinalDamage(hitPercent);
}

// OFFSET: 0x0057EAC2
// FUNCTION: fn_08020
bool CPCFormula_PhysicsSupport::IsPhysicsATKHit(CCharacter* target, int a, int flags, int b, unsigned short& skill)
{
	if (skill == SKID_RA_CLUSTERBOMB || skill == SKID_RA_FIRINGTRAP || skill == SKID_RA_ICEBOUNDTRAP)
	{
		skill = 0;
		return true;
	}
	if (flags & 4)
		return true;
	return m_pc->IsAttackHit(target, b, a, g_skillTypeInfoMgr.GetSkillPattern(skill));
}

// OFFSET: 0x0057F2F4
// FUNCTION: fn_08029
bool CPCFormula_PhysicsSupport::PreWork_BeforeGetPhysicsBaseATKPower(int type)
{
	bool result = false;
	if (type == 2)
	{

		CITP* weapon = m_pc->GetITPEquipedWeapon();
		if (weapon != 0)
		{
			if (weapon->m_ITID == 0x64d)
			{
				if ((int)m_pc->m_SPAmount > 2)
					m_pc->UpdateParameterValue(VAR_SP, -2);
				else
					result = true;
			}
			if (m_pc->m_fvars_SPAmount_Action() != 0)
			{
				if ((int)m_pc->m_SPAmount + m_pc->m_fvars_SPAmount_Action() >= 0)
					m_pc->UpdateParameterValue(VAR_SP, m_pc->m_fvars_SPAmount_Action());
				else
					result = true;
			}
		}
	}
	return result;
}

// OFFSET: 0x0057E303
// FUNCTION: fn_08010
int CPCFormula_PhysicsSupport::GetPhysicsExceptionalBaseATKPower(CCharacter* target, int type)
{
	int power = GetPhysicsStatusPower(target);
	if (type == 0x20)
		power /= 2;
	return power;
}

// OFFSET: 0x0057E4CA
// FUNCTION: fn_08013
int CPCFormula_PhysicsSupport::GetPhysicsStatusPower(CCharacter* target)
{
	const int status = m_pc->GetStatusAttPower();
	{
		int property;
		target->GetParameterValue(VAR_CURRENTSTATE, property);
		int effect = m_pc->GetEffective(EFST_TK_SEVENWIND, 0);
		const int attackProperty = effect;
		if (attackProperty != 0)
			return g_zoneScript.GetAttackPlusPower(property, attackProperty, status) + status;
		return g_zoneScript.GetAttackPlusPower(property, PROPERTY_NOTHING, status) + status;
	}
}

// OFFSET: 0x0057F642
// FUNCTION: fn_08032
void CPCFormula_PhysicsSupport::ResetHidingStateByActionAttack()
{
	if (m_pc->GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
		m_pc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
	if ((m_pc->GetEffectState() & EFFECTSTATE_HIDING) != 0 && m_pc->GetEffective(EFST_INVISIBILITY, 0) == 0)
		m_pc->ResetEffectState(EFFECTSTATE_HIDING);
}

// OFFSET: 0x0057D636
// FUNCTION: fn_08003
int CPCFormula_PhysicsSupport::GetActionAttackATKProperty()
{
	int property;
	int skill = ESTATE_SPELLFIST::lcVar::GetSKID(m_pc);
	if (skill != 0)
	{
		property = g_skillTypeInfoMgr.GetProperty((unsigned short)skill);
	}
	else
	{
		property = m_pc->GetWeaponProperty(2, 1);
		CPC* pc = m_pc;
	if (pc->m_characterPInfo.attack == 0)
		{
			int blacksmith;
			if (pc->m_pcitemInventoryMgr.GetBlacksmithWeaponProperty(2, blacksmith))
				property = blacksmith;
		}
	}
	return property;
}

bool IsIgnoreWeaponProperty(int skill);

// 0x57dc23: the property of an attack; without one of its own it takes the weapon's. Name ours.
// OFFSET: 0x0057DC23
// FUNCTION: fn_08006
int CPCFormula_PhysicsSupport::GetATKProperty(int in_SKID, int in_Property)
{
	if (in_Property == 0 && !IsIgnoreWeaponProperty(in_SKID))
		return GetActionAttackATKProperty();
	return in_Property;
}

// OFFSET: 0x0057F6A0
// FUNCTION: fn_08033
bool CPCFormula_PhysicsSupport::SetActionAttackStartTime(unsigned long& time)
{
	long last;
	m_pc->GetAttackLastTime(last);
	unsigned long now = timeGetTime();
	if (m_pc->GetEffective(EFST_AUTOCOUNTER, 0) == 0 && m_pc->GetEffective(EFST_POISONREACT, 1) < 2
		&& now - last < (unsigned long)(m_pc->GetAttackMotionTime() * 2))
		return false;
	m_pc->SetAttackLastTime(now);
	time = now;
	return true;
}

// OFFSET: 0x0057F240
// FUNCTION: fn_08028
void CPCFormula_PhysicsSupport::PostWork_AfterActionAttack(int motion, int arrows)
{
	if (motion != 0)
		m_pc->SetReadyMotion(0);
	m_pc->ResetEffective(EFST_CAMOUFLAGE, 0);
	m_pc->ResetEffective(EFST_EXEEDBREAK, 0);
	m_pc->ResetEffective(EFST_CRUSHSTRIKE, 0);
	if (m_pc->GetEffective(EFST_SPELLFIST, 0) != 0)
	{
		m_pc->UpdateEffective(EFST_SPELLFIST, -1, 0);
		if (m_pc->GetEffective(EFST_SPELLFIST, 0) == 0)
			m_pc->ResetEffective(EFST_SPELLFIST, 0);
	}
	if (arrows > 0)
		m_pc->m_pcBattle.CheckConsumedArrow(m_pc->ConsumeEquipedArrow((short)arrows));
}

// ASB6 0x52ac03: Double Attack without a bow or gun; with one, Fear Breeze first, then Chain Action, which the state
// E_CHAIN gives to every weapon. A chained shot costs two bullets and readies Quick Draw for two seconds.
// OFFSET: 0x0057D691
// FUNCTION: fn_08004
bool CPCFormula_PhysicsSupport::GetActionAttackCount(short& count, int& arrows, unsigned long targetAID)
{
	count = 1;
	arrows = 0;
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (weapon == NULL)
		return true;
	int percent = 0;  // the bow's chance has the double attack's in it too
	const int doubleLevel = m_pc->m_pcSkill.GetSkillLevel(SKID_TF_DOUBLE, 0);
	if (doubleLevel >= 1)
	{
		if (m_pc->m_pcSkill.GetSkillType(SKID_TF_DOUBLE) != 0)
			percent = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_TF_DOUBLE, SM_GETINFO_SKILL, doubleLevel, 0, 0, 0);
		else if (1 == weapon->GetClass())
			percent = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_TF_DOUBLE, SM_GETINFO_SKILL, doubleLevel, 0, 0, 0);
	}
	if (8 == weapon->GetType() || 0xf == weapon->GetType())
	{
		if (m_pc->m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
			return false;
		arrows = 1;
		const int shots = m_pc->RA_FEARBREEZE_AttackCount(m_pc->m_pcitemInventoryMgr.GetEquipedArrow()->GetCount());
		if (shots > 0)
		{
			arrows = shots;
			count = (short)shots;
			return true;
		}
		int level = m_pc->GetEffective(EFST_E_CHAIN, 0);
		if (level > 0)
			percent += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_GS_CHAINACTION, SM_GETINFO_SKILL, level, 0, 0, 0);
		else if (0x11 == weapon->GetClass())
		{
			level = m_pc->m_pcSkill.GetSkillLevel(SKID_GS_CHAINACTION, 0);
			if (level > 0)
				percent += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_GS_CHAINACTION, SM_GETINFO_SKILL, level, 0, 0, 0);
		}
		if (GetServerRandom(0, 20000) % 100 < percent)
		{
			if (level > 0)
				m_pc->SetEffective(754, 2000, targetAID, 0, 0, 0);  // EFST_QD_SHOT_READY
			arrows = 1;
			count = 2;
		}
		return true;
	}

	if (GetServerRandom(0, 20000) % 100 < percent)
		count = 2;
	return true;
}

// OFFSET: 0x0057EBF6
// FUNCTION: fn_08022
void CPCFormula_PhysicsSupport::ModifyPhysicsFinalATKPowerByTargetDEF(CCharacter* target, int& damage, int flags)
{
	int cls;
	target->GetParameterValue(VAR_CLASS, cls);
	if ((flags & 5) == 0)
		return;
	// +0xa38: a 12-byte entry per target class; +0xab4: an ignore-DEF value (offsets in the base build's PDB)
	if (m_pc->GetRaceInfo(target, CRACE_INFO::FIELD_IGNOREDEFCOUNT, 0) == 0
		&& m_pc->m_characterInfo.classInfo[cls * 3] == 0 && m_pc->m_characterInfo.investigateCount <= 0)
		damage = m_pc->GetModifiedDamageByTargetDEF(target, damage, 0);
}

// OFFSET: 0x0057EC55
// FUNCTION: fn_08023
void CPCFormula_PhysicsSupport::ModifyPhysicsFinalATKPower_AfterApplyTargetDEF(CCharacter* target, int& damage,
	int position, int flags, unsigned short skill)
{
	damage -= target->m_fvars_FinalDamage_DEC_Amount();
	damage = max(damage, 0);
	damage += m_pc->GetEffective(EFST_AURABLADE, 0);
	if (0 == skill)
	{
		int mdefBonus = m_pc->GetEffective(EFST_ENCHANTBLADE, 1);
		if (mdefBonus != 0)
		{
			int mdef = m_pc->GetModifiedTargetTotalMDEF(target);
			int extra = mdefBonus - mdef + m_pc->GetMagicAttackModifiedPower(target, 100, 100, 0, 0);
			if (extra < 0)
				extra = 0;
			damage += extra;
		}
		// for normal attacks only: a skill's damage is never tripled
		if (damage > 0 && m_pc->GetEffective(EFST_GIANTGROWTH, 0) != 0)
		{
			if (GetServerRandom(0, 20000) % 100 < 15)
			{
				damage *= 2;
				if (GetServerRandom(0, 20000) % 1000 < 1)
					m_pc->OnDamagedWeapon();
			}
		}
	}
	int percent = GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, skill);
	if (percent != 100)
		damage = damage * percent / 100;
	if (target->GetEffective(EFST_COLD, 0) != 0)
	{
		IVItEquipItem* item = m_pc->m_pcitemInventoryMgr.GetEquipedItem(position);
		if (item != 0)
		{
			CITP* itp = g_itpMgr.GetITP(item->m_ID);
			if (itp != 0)
			{
				switch (itp->GetClass())
				{
				case WEAPONTYPE_SHORTSWORD:
				case WEAPONTYPE_SWORD:
				case WEAPONTYPE_TWOHANDSWORD:
				case WEAPONTYPE_BOW:
					damage /= 2;
					break;
				case WEAPONTYPE_AXE:
				case WEAPONTYPE_TWOHANDAXE:
				case WEAPONTYPE_MACE:
				case WEAPONTYPE_TWOHANDMACE:
					damage = damage * 150 / 100;
					break;
				}
			}
		}
	}
	if (flags & 4)
		damage = damage * 140 / 100;
}

namespace
{
// OFFSET: 0x0057D5CC
// FUNCTION: fn_08002
std::pair<bool, int> EXCEPTION_GetPhysicsItemPower_WUGATTACK(CPC* pc, CCharacter* target, unsigned short skill, int power)
{
	if (!g_skillTypeInfoMgr.IsSkillCategory(skill, 10))
		return std::pair<bool, int>(false, 0);
	if (target == 0)
		return std::pair<bool, int>(true, 0);
	int property;
	target->GetParameterValue(VAR_CURRENTSTATE, property);
	return std::make_pair(true, g_zoneScript.GetAttackPlusPower(property, PROPERTY_NOTHING, power) + power);
}
}

// OFFSET: 0x0057E3F8
// FUNCTION: fn_08012
int CPCFormula_PhysicsSupport::GetPhysicsItemPower(CCharacter* target, int a, int b, int c, unsigned short skill,
	int d, bool in_isRange)
{

	int item = m_pc->GetItemAttPower(0, b, c);  // the hit flags, the position; the first is never read
	ModifyPhysicsItemPowerByScale(target, item, c);
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (weapon != 0 && weapon->IsRangeWeapon())
		item += m_pc->m_pcitemInventoryMgr.GetPlusPowerOfItem(0x81);
	int power = item;  // the attacker's item power by effect states is in GetPhysicsAtkerSTDValue
	std::pair<bool, int> wug = EXCEPTION_GetPhysicsItemPower_WUGATTACK(m_pc, target, skill, power);
	if (wug.first == true)
		return wug.second;
	int atker = GetPhysicsAtkerSTDValue(target, power, a, b, c, skill, (short)d, in_isRange);
	return GetPhysicsTargetSTDValue(target, atker + power, a, b, c, skill, (short)d, in_isRange) + atker + power;
}

// OFFSET: 0x0057EDE6
// FUNCTION: fn_08024
void CPCFormula_PhysicsSupport::ModifyPhysicsItemPowerByScale(CCharacter* target, int& power, int position)
{
	int scale = target->GetScale();
	if (power <= 0 || m_pc->GetEffective(EFST_WEAPONPERFECT, 0) != 0 || m_pc->m_characterInfo.perfectDamage != 0)
		return;
	short itemClass = 0;
	IVItEquipItem* item = m_pc->m_pcitemInventoryMgr.GetEquipedItem(position);
	if (item != 0)
	{
		CITP* itp = g_itpMgr.GetITP(item->m_ID);
		if (itp != 0)
			itemClass = (unsigned short)itp->GetClass();
	}
	int percent = m_pc->m_pcBattle.GetDamagePercent(itemClass, scale);
	CPC* pc = m_pc;
	// +0x324: the player's effect state (read directly here, GetEffectState() below)
	if ((pc->m_characterPInfo.effectState & EFFECTSTATE_CHICKEN) != 0)
	{
		if ((itemClass == 4 || itemClass == 5) && scale == 1)
			percent = 100;
	}
	else if (DragonStuff::IsMount(pc->GetEffectState(), DragonStuff::KINDMASK_ALL))
	{
		if (itemClass == 4 || itemClass == 5)
			percent = 100;
	}
	if (percent != 100)
		power = power * percent / 100;
}

// OFFSET: 0x0057E76C
// FUNCTION: fn_08017
void CPCFormula_PhysicsSupport::InsertActionImplicitAttackCommandQueue(CCharacter* target, int a, int b, int delay,
	bool isDouble)
{
	COMMAND_QUEUE command;
	if (isDouble)
		command.commandID = IMPLICIT_ATTACKED_SP_IN;
	else
		command.commandID = IMPLICIT_ATTACKED_HP_IN;
	command.executionTime = timeGetTime() + delay + 10;
	command.sender = m_pc->GetAccountID();
	command.par1 = a;
	command.par2 = target->GetAccountID();
	target->InsertCommand(&command);
	// +0xa2c: the attacker gets its own command too (offset in the base build's PDB)
	if (m_pc->m_characterInfo.splashRange != 0)
	{
		int x, y;
		target->GetParameterValue(VAR_CURXPOS, x);
		target->GetParameterValue(VAR_CURYPOS, y);
		if (isDouble)
			command.commandID = IMPLICIT_SPLASH_ATTACK_SP_IN;
		else
			command.commandID = IMPLICIT_SPLASH_ATTACK_HP_IN;
		command.executionTime = timeGetTime();
		command.sender = m_pc->GetAccountID();
		command.par1 = b;
		command.par2 = x;
		command.par3 = y;
		command.par4 = target->GetAccountID();
		m_pc->InsertCommand(&command);
	}
}

// OFFSET: 0x0057E608
// FUNCTION: fn_08016
void CPCFormula_PhysicsSupport::InsertActionAttackCommandQueue(CCharacter* target, int a, LEFTDAMAGE b, int delay,
	int count, int noDouble, int par6 , __int64 in_Unknown)
{
	COMMAND_QUEUE command;
	if (count > 1)
		command.commandID = MULTIPLE_ATTACKED_IN;
	else if (target->GetType() == NPC_MOB_TYPE)
	{
		// state 7 (+0x604) and range at +0x718 (base build's PDB offsets)
		CNPC* npc = (CNPC*)target;
		const short range = npc->m_characterInfo.attackRange;
		if ((int)npc->m_currentState == 7 && npc->GetEnemyAID() != m_pc->GetAccountID()
			&& m_pc->IsMyArea(npc, range + 1))
			command.commandID = MILLI_ATTACKED_IN;
		else
			command.commandID = ATTACKED_IN;
	}
	else
		command.commandID = ATTACKED_IN;
	command.executionTime = timeGetTime() + delay + 10;
	command.sender = m_pc->GetAccountID();
	command.par1 = a + b;
	command.par2 = count;
	command.par3 = 0;
	command.par4 = noDouble == 0;
	command.par6 = par6;
	command.m_unknown28 = in_Unknown;  // 0 from the only caller (0x57c9e5)
	target->InsertCommand(&command);
	if (m_pc->m_characterInfo.splashRange != 0)
	{
		int value1;
		int value2;
		target->GetParameterValue(VAR_CURXPOS, value1);
		target->GetParameterValue(VAR_CURYPOS, value2);
		command.commandID = SPLASH_ATTACK_IN;
		command.executionTime = timeGetTime();
		command.sender = m_pc->GetAccountID();
		command.par1 = 0;
		command.par2 = value1;
		command.par3 = value2;
		command.par4 = target->GetAccountID();
		command.par5 = 1;
		command.m_unknown28 = in_Unknown;
		m_pc->InsertCommand(&command);
	}
}

// OFFSET: 0x0057E31D
// FUNCTION: fn_08011
int CPCFormula_PhysicsSupport::GetPhysicsFinalATKPower(CCharacter* target, int a, int b, int c, int d, int e, int f,
	unsigned short skill, short level)
{
	// d (the hit percent) is not used, the base build drops it. e: the calculate type flags, f: a range attack
	int element;
	target->GetParameterValue(VAR_CLASS, element);  // 0x57e331: the class
	if (m_pc->m_characterInfo.investigateCount > 0
		&& m_pc->GetRaceInfo(target, CRACE_INFO::FIELD_IGNOREDEFCOUNT, 0) == 0
		&& m_pc->m_characterInfo.classInfo[element * 3] == 0)
		e |= 0x10;
	int base = m_pc->GetPhysicsBaseATKPower(target, a, e, skill, level, b, f == 1);
	std::pair<int, bool> modified = ModifyPhysicsBaseATKPower(skill, m_pc, target, base, c);
	if (modified.second)
		return modified.first;
	int skValue = GetPhysicsAtkerSKValue(target, modified.first, e, a, skill, level, f);
	int targetValue = GetPhysicsTargetSKValue(target, skill, skValue + modified.first, f);
	return (targetValue + skValue + modified.first) * c / 100;
}

// The attacker's skill and equipment bonuses on a physical hit (the cut, base build PDB). `a` is the ATK so far, `b`
// the hit flags (4: the PC's extra rate applies), `c` the blacksmith skill level `level` is dropped by the build and `d` is a range attack.
// OFFSET: 0x0057DE26
// FUNCTION: fn_08008
int CPCFormula_PhysicsSupport::GetPhysicsAtkerSKValue(CCharacter* target, int a, int b, int c, unsigned short skill,
	short level, int d)
{
	int sum = 0;
	int res = 0;
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	sum += m_pc->m_pcSkill.GetPassiveSkillPlusAttackPower(m_pc->GetITPEquipedWeapon(), target, skill);
	sum += m_pc->GetEffective(EFST_IMPOSITIO, 0);
	sum += m_pc->m_pcSkill.GetNumOfSpirits() * 3;  // 0x57de68: three other bonuses are gone
	if (skill == SKID_RA_WUGDASH)
		sum += m_pc->GetBodyItemWeight() / 8;
	else if (skill == SKID_HT_FREEZINGTRAP)
		sum += m_pc->GetInstantVar((CInstantVar::enumVAR)0xd);
	sum += m_pc->GetEffective(EFST_CAMOUFLAGE, 2) * 30;
	int v;
	sum += m_pc->GetEffective(EFST_GS_MADNESSCANCEL, 1);  // no Weaponry Research here
	v = m_pc->GetEffective(EFST_GS_GATLINGFEVER, 2);
	if (v != 0)
		sum += g_skillTypeInfoMgr.SendMsg(NULL, SKID_GS_GATLINGFEVER, 0xe, v, 1, 0, MSGpar::CVar());
	if ((b & 4) && m_pc->m_pcBattle.m_optionInfo.damagePercent_CRI[1] != 0)
		res += (res + sum + a) * m_pc->m_pcBattle.m_optionInfo.damagePercent_CRI[1] / 100;
	Check_AddRangeAttackDamageTARGET(m_pc, skill, d, sum + a, res);
	int partyLevel = m_pc->m_pcSkill.GetSkillLevel(SKID_TK_POWER, 0);
	if (partyLevel != 0)
	{
		int others = m_pc->GetPartyMemberCountInMyMap() - 1;
		if (others > 0)
			res += (res + sum + a) * others * partyLevel * 2 / 100;
	}
	int percent = m_pc->m_pcSkill.GetPassiveSkillPlusMeleeAttackPowerbyPercent(weapon, target, skill);
	return (percent - 100) * (res + sum + a) / 100 + res + sum;
}

// No skill ignores the weapon property in this build (base: xor al, al; ret). The name is the public one at that
// address; the parameter is only known by its type.
// OFFSET: 0x0057EA5E
// FUNCTION: fn_08019
bool IsIgnoreWeaponProperty(int skill)
{
	switch (skill)  // 0x57ea5e
	{
	case SKID_MC_CARTREVOLUTION:
		return true;
	case SKID_AM_DEMONSTRATION:
		return true;
	case SKID_CR_SHIELDBOOMERANG:
		return true;
	case SKID_MO_EXTREMITYFIST:
		return true;
	case SKID_BA_DISSONANCE:
		return true;
	case SKID_NJ_ISSEN:
		return true;
	case SKID_NC_ARMSCANNON:
		return true;
	case SKID_GN_REMODELING_CART:
		return false;
	case SKID_GN_CARTCANNON:
		return true;
	case SKID_RL_D_TAIL:
		return true;
	case SKID_RL_SLUGSHOT:
		return true;
	case SKID_RL_HAMMER_OF_GOD:
		return true;
	case SKID_SJ_NOVAEXPLOSING:
		return true;
	case SKID_KO_BAKURETSU:
		return true;
	}
	return false;
}

// Mapping of the stack arguments from the one call site (GetPhysicsItemPower): power = the item power so far, a = [0x14],
// flags = [0x18] (bit 0x10: halve the target's item DEF in), c = [0x1c]. Bonuses: base (stats/refine), bonus (race, size,
// class percents), then the SPIDERWEB step and the blacksmith property damage.
// OFFSET: 0x0057DFDE
// FUNCTION: fn_08009
int CPCFormula_PhysicsSupport::GetPhysicsAtkerSTDValue(CCharacter* target, int power, int a, int flags, int c,
	unsigned short skill, short level, bool in_isRange)
{
	int base = 0;
	int bonus = 0;
	int web = 0;
	int param;
	target->GetParameterValue(VAR_CURRENTSTATE, param);
	param %= 10;
	const int pattern = g_skillTypeInfoMgr.GetSkillPattern(skill);
	if (flags & 0x10)
		base = m_pc->GetModifiedTargetItemDEF(target) / 2;
	base += m_pc->m_characterInfo.extAttPower;
	base += m_pc->GetEffective(EFST_PLUSATTACKPOWER, 0);
	if (0x196 != skill && m_pc->GetEffective(EFST_SUB_WEAPONPROPERTY, 0) > 0
		&& (0 == skill || pattern == 1))
	{
		int percent = m_pc->GetEffective(EFST_SUB_WEAPONPROPERTY, 0);
		int plus = m_pc->GetEffective(EFST_SUB_WEAPONPROPERTY, 1);
		base += (m_pc->GetPlusPropertyDamageWithBlackSmithWeapon(target, power, flags, plus, c, 0) + power) * percent / 100;
	}
	if (skill == SKID_TF_POISON)
		base += level * 15;
	const int atk = base + m_pc->m_fvarshistory_ItemATK_Amount.m_Value;  // 0x57e0f7
	int size;
	target->GetParameterValue(VAR_SCALE, size);
	int raceInfo = m_pc->GetRaceInfo(target, CRACE_INFO::FIELD_PLUSBYRACE, 0);
	if (raceInfo != 0)
		bonus = (atk + power) * raceInfo / 100;
	int sizeInfo = m_pc->m_fvarind_AttackDamagePercent_Scale(size);
	if (sizeInfo != 0)
		bonus += (atk + bonus + power) * sizeInfo / 100;
	if (m_pc->m_pcBattle.m_damagePercent_MON[1].size() >= 1)
	{
		int job;
		target->GetParameterValue(VAR_JOB, job);
		std::map<unsigned short, int>::iterator it = m_pc->m_pcBattle.m_damagePercent_MON[1].find((unsigned short)job);
		if (it != m_pc->m_pcBattle.m_damagePercent_MON[1].end())
			bonus += (atk + bonus + power) * it->second / 100;
	}
	if (in_isRange && m_pc->m_fvars_AttackRangeWeaponPowerPercent() != 0)  // 0x57e1b2
		bonus += (atk + bonus + power) * m_pc->m_fvars_AttackRangeWeaponPowerPercent() / 100;
	bonus += (atk + bonus + power) * m_pc->m_fvarind_AttackDamagePercent_Property(param) / 100;
	if (m_pc->GetEffective(EFST_EDP, 0) > 0 && (0 == skill || (0x196 != skill && 0x89 != skill && pattern == 1)))
		bonus += (atk + bonus + power) * m_pc->GetEffective(EFST_EDP, 1) / 100;
	bonus = (int)Check_ClassAddDamageTARGET(m_pc, target, 1, atk + power, bonus);
	bonus = (int)(m_pc->m_fvarshistory_INC_ItemATK_Percent.m_Value * (atk + power) / 100.0 + bonus);  // 0x57e26a
	Check_SPIDERWEB(target, web + bonus + atk + power, web, GetATKProperty(skill, a));
	return m_pc->GetPlusPropertyDamageWithBlackSmithWeapon(target, web + bonus + atk + power, flags, a,
		0xbbe == skill ? 0 : c, skill) + web + bonus + atk;
}

// a = the attack property (0 = take the weapon's); the three skills below keep property 0. The NPC target call has one stack
// argument and the PC call two; the mapping follows the PC call.
// OFFSET: 0x0057E57B
// FUNCTION: fn_08015
int CPCFormula_PhysicsSupport::GetPhysicsTargetSTDValue(CCharacter* target, int c, int a, int b, int d,
	unsigned short skill, short level, bool in_isRange)
{
	int prop = a;
	if (prop == 0 && !IsIgnoreWeaponProperty(skill))
		prop = m_pc->GetWeaponProperty(d, (b & 8) != 0);
	int result = 0;
	if (target->GetType() == PC_TYPE)
		result = ((CPC*)target)->GetTargetSTDValue(m_pc, c, skill, prop, false, in_isRange);
	else if (target->IsActor())
		result = ((CNPC*)target)->GetTargetSTDValue(m_pc, c, skill, prop);
	return result;
}

// The vtable slots +0x54, +0x60 and +0x28 are IsTarget, IsAvoidable and GetAccountID (the base build's table has one extra
// slot after RecycleInit, so every offset is one slot above its header index).
// OFFSET: 0x0057E854
// FUNCTION: fn_08018
bool CPCFormula_PhysicsSupport::IsEnableActionAttack(CCharacter* target, int a, bool& out)
{
	out = false;
	if (!target->IsTarget(m_pc, 2))
		return false;
	if (m_pc->GetEffective(EFST_NOACTION, 0) != 0 && m_pc->GetEffective(EFST_AUTOGUARD, 0) != 0)
	{
		out = true;
		return false;
	}
	if (target->IsAvoidable(7, 0, 0))
		return false;
	if (!m_pc->IsAttackable(0))
		return false;
	if (m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)  // 0x57e8cb
		return false;
	if (m_pc->GetInstantVar(CInstantVar::MELEEATKBLOCK) > 0)
		return false;
	if (m_pc->m_fvarb_MeleeAtkBlock())
		return false;
	if (m_pc->GetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 0) != 0)
	{
		out = true;
		return false;
	}
	if (target->GetEffective(EFST_STEALTHFIELD, 0) != 0)
		return false;
	if (m_pc->GetEffective(EFST_COMBOATTACK, 0) != 0)
	{
		out = true;
		return false;
	}
	if ((short)m_pc->m_pcSkill.m_spellCastingSKID != 0 && m_pc->m_pcSkill.GetSkillLevel(SKID_SA_FREECAST, 0) == 0)
	{
		out = true;
		return false;
	}
	if (m_pc->GetEffective(EFST_STORMKICK_READY, 0) != 0 || m_pc->GetEffective(EFST_DOWNKICK_READY, 0) != 0
		|| m_pc->GetEffective(EFST_TURNKICK_READY, 0) != 0 || m_pc->GetEffective(EFST_COUNTER_READY, 0) != 0)
	{
		out = true;
		return false;
	}
	if (m_pc->m_mapRes == 0)
		return false;
	int x, y;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	if (!m_pc->m_mapRes->IsDirectPath(m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos, x, y, a == 0))
		return false;
	if (!m_pc->IsAttackableRange(target))
	{
		m_pc->InformAttFailureForDistance(target->GetAccountID(), (short)x, (short)y);
		return false;
	}
	return true;
}

// Slots +0x84, +0x88 and +0x8c are SetEffective, UpdateEffective and ResetEffective. Effective 0x2b is the counter-attack
// mark, 0x55 the "kaahi"-style link, 0x60 the NPC counter chance in 1/1000.
// OFFSET: 0x0057F382
// FUNCTION: fn_08031
bool CPCFormula_PhysicsSupport::ProcessActionAttackCounter(CCharacter* target, int a, int b)
{
	if (target->GetEffective(EFST_AUTOCOUNTER, 0) == 1)
	{
		int pcDir;
		int dir[3];  // the target's direction and the two beside it
		m_pc->GetParameterValue(VAR_CURDIR, pcDir);
		target->GetParameterValue(VAR_CURDIR, dir[0]);
		dir[1] = dir[0] - 1;
		if (dir[1] < 0)
			dir[1] = 7;
		dir[2] = (dir[0] + 1) % 8;
		if (pcDir != dir[0] && pcDir != dir[1] && pcDir != dir[2])
		{
			target->UpdateEffective(EFST_AUTOCOUNTER, 1, 0);
			if (target->GetType() == PC_TYPE)
			{
				static_cast<CPC*>(target)->m_packetHandler.CounterAttack(m_pc->GetAccountID());
			}
			else if (target->IsActor())
			{
				CNPC* npc = (CNPC*)target;
				npc->CancelNPCSkill();
				npc->SetEnemyAID(m_pc->GetAccountID());
				npc->SetCurrentFSMState(7);
			}
			m_pc->CancelLockOnMode();
			return true;
		}
		target->ResetEffective(EFST_AUTOCOUNTER, 0);
	}
	if (target->GetType() == PC_TYPE)
	{
		if (target->GetEffective(EFST_POISONREACT, 1) == 1 && a == 5)
		{
			target->UpdateEffective(EFST_POISONREACT, 1, 1);
			static_cast<CPC*>(target)->m_packetHandler.CounterAttack(m_pc->GetAccountID());
			m_pc->CancelLockOnMode();
			return true;
		}
		// the waiting for the blade has its own state in ASB7, and the attacker must be within 2 cells (0x57f4b6)
		if (target->GetEffective(EFST_BLADESTOPREADY, 0) == 0 || !target->IsMyArea(m_pc, 2))
		{
			((CPC*)target)->Act_EFST_KAAHI();
			return false;
		}
		static SK_MO_BLADESTOP* cpSK_MO_BLADESTOP = (SK_MO_BLADESTOP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MO_BLADESTOP);
		if (cpSK_MO_BLADESTOP == NULL)
			return true;
		int msg = cpSK_MO_BLADESTOP->GetHoldTime(target->GetEffective(EFST_BLADESTOPREADY, 0));
		target->ResetEffective(EFST_BLADESTOPREADY, 0);
		target->SetEffective(EFST_BLADESTOP, msg, m_pc->GetAccountID(), 0, 0, 0);
		m_pc->ResetEffective(EFST_BLADESTOPREADY, 0);
		m_pc->SetEffective(EFST_BLADESTOP, msg, target->GetAccountID(), 0, 0, 0);
		return true;
	}
	if (target->IsActor())
	{
		int chance = target->GetEffective(EFST_WEAPONBRAKER, 0);
		if (chance != 0 && b == 0 && GetServerRandom(0, 20000) % 1000 < chance)
			InstanceCCharacterMgr()->SendMsg(NULL, m_pc, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
	}
	return false;
}

// Rolls a LUK-based chance to raise a skill level (job 11 skill 0x81, job 0xfd8 skill 0x8c3).
// OFFSET: 0x0057F04E
// FUNCTION: fn_08027
void CPCFormula_PhysicsSupport::MotivateSkillByActionAttack(CCharacter* target)
{
	if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_HUNTER && (m_pc->GetEffectState() & EFFECTSTATE_BIRD))
	{
		int level = m_pc->m_pcSkill.GetSkillLevel(SKID_HT_BLITZBEAT, 0);
		if (level > 0)
		{
			CITP* weapon = m_pc->GetITPEquipedWeapon();
			if (weapon != NULL && 8 == weapon->GetType() && GetServerRandom(0, 20000) % 1000 < m_pc->GetLukValue() * 3)
			{
				int useLevel = level;
				if (CPC::GetCategoryThirdJob(m_pc->m_characterInfo.job) != JT_RANGER)  // a Ranger's hawk: the whole level (0x57f0f4)
				{
					int jobLevel = 0;
					m_pc->GetParameterValue(VAR_JOBLEVEL, jobLevel);
					useLevel = min(level, max(0, (jobLevel - 1) / 10 + 1));
				}
				m_pc->m_pcSkill.UpdateSkillType(0x81, 3, useLevel);
				InstanceCCharacterMgr()->SendMsg(m_pc, m_pc, CM_USE_SKILL, 0x81, target->GetAccountID(), useLevel, MSGpar::CVar());
			}
		}
	}
	if (GetPureJob(((CPC*)m_pc)->m_characterInfo.job) == 0xfd8 && (m_pc->GetEffectState() & EFFECTSTATE_WUG)) {
		const unsigned short skid = SKID_RA_WUGSTRIKE;
		int skLv = m_pc->m_pcSkill.GetSkillLevel(skid, 0);
		if (skLv && GetServerRandom(0, 20000) % 1000 < m_pc->GetLukValue() * 3) {
			m_pc->m_pcSkill.UpdateSkillType(skid, 3, skLv);
			InstanceCCharacterMgr()->SendMsg(m_pc, m_pc, CM_USE_SKILL, skid, target->GetAccountID(), skLv, MSGpar::CVar());
		}
	}
}

// OFFSET: 0x0057D181
// FUNCTION: fn_07999
void CPCFormula_PhysicsSupport::Check_ALL_LIGHTGUARD(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage)
{
	const int percent = target->GetEffective(EFST_ALL_LIGHTGUARD, 0);
	if (percent <= 0 || target->GetEffective(EFST_ALL_LIGHTGUARD_DELAY, 0) != 0)
		return;
	const int pause = target->GetEffective(EFST_ALL_LIGHTGUARD, 1);
	int maxHP = 0;
	target->GetParameterValue(VAR_MAXHP, maxHP);
	const int limit = (int)max(1.0, maxHP * percent / 100.0);
	damage = (std::min)(damage, limit);
	leftDamage = (std::min)(leftDamage, limit);
	target->SetEffective(EFST_ALL_LIGHTGUARD_DELAY, pause, 1, 0, 0, 0);
}

// Left-hand shield check shared by the dual-wield damage helpers: returns true when the left hand holds a shield (ITP type 5).
static __forceinline bool AegisHasLeftHandShield(CPC* pc)
{
	void* eq = pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
	if (!eq)
		return false;
	CITP* itp = g_itpMgr.GetITP(*(ITEMID*)((char*)eq + 4));
	return itp && itp->GetType() == TYPE_WEAPON;
}

template <typename T>
static __forceinline void AegisClampMustDamageOne(CCharacter* target, int type, T& v)
{
	if (v > 1 && (type == 5 || type == 9) && ((CNPC*)target)->IsMustDamageOne(0, 1))
		v = 1;
}

// Kagerou/Oboro: scales the left-hand damage (b) and right-hand damage (a) by the level of skills 0xbbb and 0xbba.
// OFFSET: 0x0057D426
// FUNCTION: fn_08001
void CPCFormula_PhysicsSupport::Check_Kagerou_OboroWeapon(CCharacter* target, int& a, LEFTDAMAGE& b)
{
	if (b + a <= 0 || CPC::GetCategorySecondJob(((CPC*)m_pc)->m_characterInfo.job) != 0x19)
		return;
	int type = target->GetType();
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (!AegisHasLeftHandShield(m_pc))
		return;
	b = (LEFTDAMAGE)m_pc->GetPhysicsFinalDamage(target, 0x20, 0, 100, 100, 1, 0, 0, 0);
	int lv = m_pc->m_pcSkill.GetSkillLevel(SKID_KO_LEFT, 0);
	if (lv > 5)
		lv = 5;
	const int left = b;
	b = (int)(left * g_skillTypeInfoMgr.SendMsg(NULL, SKID_KO_LEFT, SM_GET_PLUSATTPOWER, lv, 0, 0, MSGpar::CVar()) / 100.0);
	AegisClampMustDamageOne(target, type, b);
	if (a > 0 && weapon) {
		int lv2 = m_pc->m_pcSkill.GetSkillLevel(SKID_KO_RIGHT, 0);
		if (lv2 > 5)
			lv2 = 5;
		const int right = a;
		a = right * g_skillTypeInfoMgr.SendMsg(NULL, SKID_KO_RIGHT, SM_GET_PLUSATTPOWER, lv2, 0, 0, MSGpar::CVar()) / 100;
		AegisClampMustDamageOne(target, type, a);
	}
}

// Assassin: katar weapons (class 0x10) add a second-hit damage from skill 0x30; otherwise dual wield scales by skills 0x85 and 0x84.
// OFFSET: 0x0057D238
// FUNCTION: fn_08000
void CPCFormula_PhysicsSupport::Check_AssassinWeapon(CCharacter* target, int& a, LEFTDAMAGE& b)
{
	if (b + a <= 0 || CPC::GetCategorySecondJob(((CPC*)m_pc)->m_characterInfo.job) != 0xc)
		return;
	int type = target->GetType();
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (a > 0 && weapon && weapon->GetClass() == WEAPONTYPE_CATARRH) {
		const int right = a;
		b = (LEFTDAMAGE)((2 * m_pc->m_pcSkill.GetSkillLevel(SKID_TF_DOUBLE, 0) + 1) * right / 100);
		AegisClampMustDamageOne(target, type, b);
		return;
	}
	IVItEquipItem* item = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
	if (item == NULL)
		return;
	CITP* itp = g_itpMgr.GetITP(item->GetID());
	if (itp == NULL || itp->GetType() != TYPE_WEAPON)
		return;
	b = (LEFTDAMAGE)m_pc->GetPhysicsFinalDamage(target, 0x20, 0, 100, 100, 1, 0, 0, 0);
	int lv = m_pc->m_pcSkill.GetSkillLevel(SKID_AS_LEFT, 0);
	if (lv > 5)
		lv = 5;
	const int left = b;
	b = left * g_skillTypeInfoMgr.SendMsg(NULL, SKID_AS_LEFT, SM_GET_PLUSATTPOWER, lv, 0, 0, MSGpar::CVar()) / 100;
	AegisClampMustDamageOne(target, type, b);
	if (a > 0 && weapon) {
		int lv2 = m_pc->m_pcSkill.GetSkillLevel(SKID_AS_RIGHT, 0);
		if (lv2 > 5)
			lv2 = 5;
		const int right = a;
		a = right * g_skillTypeInfoMgr.SendMsg(NULL, SKID_AS_RIGHT, SM_GET_PLUSATTPOWER, lv2, 0, 0, MSGpar::CVar()) / 100;
		AegisClampMustDamageOne(target, type, a);
	}
}

// The damage of one action (normal) attack. Three effect states replace the normal formula: 0x2b (one strong hit, then
// the state ends), 0x9b (strong hit that costs the attacker HP: a command takes 1/13 of MAXHP against a player, 1/50
// otherwise, 0.5 s later; below 1/5 of MAXHP the attacker's client updater gets OnDead instead) and 0x1b0 (the stored
// skill hits as magic: low word the skill, high word the multiplier, effect value 1 a percent bonus). A critical
// single hit sets the packet's action to 10 (the critical motion).
// a critical hit: ASB7 also with more than one hit (0x57d863), the older builds only with one
// OFFSET: 0x0057D863
// FUNCTION: fn_08005
int CPCFormula_PhysicsSupport::GetActionAttackDamage(CCharacter* target, int isRange, PACKET_ZC_NOTIFY_ACT3* packet)
{
	int damage = 0;
	int critical = isRange ? m_pc->m_pcBattle.m_optionInfo.plusCRI_RANGE : 0;
	int atkPercent = 0;
	if (isRange == 0)
		atkPercent = m_pc->m_fvarshistory_NearPhysicsAtkPercent.m_Value;
	if (m_pc->GetEffective(EFST_AUTOCOUNTER, 0)) {
		if (m_pc->IsCritical(target, m_pc->m_pcproperty->m_propertys.criticalSuccess + critical)) {
			damage = m_pc->GetAttackFinalDamage(target, 2, PROPERTY_NOTHING, atkPercent + 100, 100, 4, isRange, 0, 0);
			packet->action = ACTION_ATTACK_CRITICAL;
		} else {
			damage = m_pc->GetAttackFinalDamage(target, 2, PROPERTY_NOTHING, atkPercent + 100, 120, 2, isRange, 0, 0);
		}
		m_pc->ResetEffective(EFST_AUTOCOUNTER, 0);
	} else if (m_pc->GetEffective(EFST_STAR2, 0)) {
		if (m_pc->IsCritical(target, m_pc->m_pcproperty->m_propertys.criticalSuccess + critical)) {
			damage = m_pc->GetAttackFinalDamage(target, 2, PROPERTY_NOTHING, atkPercent + 100, 100, 4, isRange, 0, 0);
			packet->action = ACTION_ATTACK_CRITICAL;
		} else {
			damage = m_pc->GetAttackFinalDamage(target, 2, PROPERTY_NOTHING, atkPercent + 100, 120, 2, isRange, 0, 0);
		}
		int maxHp;
		m_pc->GetParameterValue(VAR_MAXHP, maxHp);
		int hp;
		m_pc->GetParameterValue(VAR_HP, hp);
		if (hp < maxHp / 5) {
			m_pc->m_pcClientUpdater.OnDead(0);
		} else {
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime() + 500;
			command.sender = m_pc->GetAccountID();
			command.par1 = target->GetType() == PC_TYPE ? maxHp / 13 : maxHp / 50;
			command.par2 = 1;
			m_pc->InsertCommand(&command);
		}
	} else if (m_pc->GetEffective(EFST_SPELLFIST, 0)) {
		int stored = m_pc->GetEffective(EFST_SPELLFIST, 2);
		int skill = stored & 0xffff;
		unsigned int multiplier = (stored >> 16) & 0xffff;
		if (skill != 0 && multiplier != 0)
		{
			int property = g_skillTypeInfoMgr.GetProperty((unsigned short)skill);
			int bonus = m_pc->GetEffective(EFST_SPELLFIST, 1);
			damage = m_pc->GetMagicAttackFinalDamage(target, 100, 100, (unsigned short)skill, property);
			damage += m_pc->GetPlusPropertyDamage(target, g_skillTypeInfoMgr.GetProperty((unsigned short)skill), damage);
			damage = (multiplier * 100 + bonus) * (damage >= 0 ? damage : 0) / 100;
		}
	} else {
		int hitPercent = 0;
		if (packet->count >= 2)
			hitPercent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_TF_DOUBLE, SM_GETINFO_SKILL1, m_pc->m_pcSkill.GetSkillLevel(SKID_TF_DOUBLE, 0), 0, 0,
				MSGpar::CVar());
		if (m_pc->GetEffective(EFST_POISONREACT, 1) >= 2) {
			m_pc->ResetEffective(EFST_POISONREACT, 0);
			m_pc->SetHandicapState(HEALTH_POISON, target, 500, packet->attackMT, 0, 0, 0);
			atkPercent += m_pc->m_pcSkill.GetSkillLevel(SKID_AS_POISONREACT, 0) * 30;
		}
		if (m_pc->IsCritical(target, m_pc->m_pcproperty->m_propertys.criticalSuccess + critical)) {
			damage = m_pc->GetAttackFinalDamage(target, 2, PROPERTY_NOTHING, atkPercent + 100, 100, 4, isRange, 0, 0);
			packet->action = ACTION_ATTACK_CRITICAL;
		} else {
			damage = m_pc->GetAttackFinalDamage(target, 2, PROPERTY_NOTHING, atkPercent + 100, hitPercent + 100, 1, isRange, 0, 0);
		}
		if (m_pc->GetEffective(EFST_GS_MAGICAL_BULLET, 0) != 0)
			damage += m_pc->GetMagicAttackFinalDamage(target, 100, 100, 0, 0);
	}
	return damage;
}

// The target's skill bonus on a player's physical hit: only a player target has one. The base build folded this
// copy with CNPCFormula_PhysicsSupport's (one body at 501a4c, in NPCFormula_PhysicsSupport.obj).
// OFFSET: 0x0057E527
// FUNCTION: fn_08014
int CPCFormula_PhysicsSupport::GetPhysicsTargetSKValue(CCharacter* target, unsigned short skill, int value, int a)
{
	int result = 0;
	if (target->GetType() == PC_TYPE)
		result = ((CPC*)target)->GetPhysicsTargetSKValue(m_pc, skill, value, a);
	else if (target->IsActor())
		result = ((CNPC*)target)->GetPhysicsTargetSKValue(m_pc, skill, value, a);
	return result;
}
