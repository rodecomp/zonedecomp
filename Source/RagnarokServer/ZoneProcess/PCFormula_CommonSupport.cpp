// PCFormula_CommonSupport.obj: the formula helpers a player's physical and magic formulas share (base build PDB).
// Logic checked against the cut (formula48, #246); LTCG passes most arguments in registers and drops unused ones.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "PCFormula_CommonSupport.h"
#include "NPC.h"
#include "Skill.h"
#include "PCBattle.h"
#include "PCSkill.h"
#include "CharacterMgr.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "SkillID.h"
#include "../../common/packet.h"
#include "ZGuildMgr.h"
#include "MapRes.h"
#include "MapTypeProperty.h"
#include "ITP.h"
#include "CSPAmount.h"
#include "EStateTypeInfoStates.h"
#include "Skills/SK_WL_WHITEIMPRISON.h"
#include <windows.h>
#include "EFFECTIVE_INFO.h"
#include "CEnumConditionStateMgr.h"

// The badstate table index of melee attacks (CPCBattle::m_badSate_EFST_ATK[MLEATK]); a variable in the base build
unsigned short MLEATK = 0;
unsigned short RANGEATK = 4;  // 0x94df0c: read here, not known to the compiler; name ours
unsigned short MLEATTACKED = 1;  // 0x94df10, name ours
unsigned short MATTACKED = 3;  // 0x94df14, name ours

// OFFSET: 0x00579F69
// FUNCTION: fn_07926
void CPCFormula_CommonSupport::Check_MonsterType(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage,
	unsigned short skill, bool isMagic)
{
	if (leftDamage + damage <= 0)
		return;
	if (target->GetType() != NPC_MOB_TYPE)
		return;

	if (static_cast<CNPC*>(target)->m_characterInfo.def == 128)
		m_pc->KnuckBack(target, 3, 100, 1);

	int job;
	target->GetParameterValue(VAR_JOB, job);
	if (job == JT_EMPELIUM)
	{
		if (isMagic == false || (isMagic == true && skill == SKID_MO_TRIPLEATTACK))
		{
			if (g_ZGuildMgr.GetGuildSkillLevel(m_pc->m_characterInfo.GuildID, 10000) < 1)
			{
				damage = 0;
				leftDamage = 0;
			}
			else
			{
				int gdid = 0;
				target->GetParameterValue(VAR_GDID, gdid);
			}
		}
		else if (isMagic == true)
		{
			damage = 0;
			leftDamage = 0;
		}
	}

	int _class;
	target->GetParameterValue(VAR_CLASS, _class);
	if (_class == 4 && isMagic == true && skill != SKID_MO_TRIPLEATTACK)
	{
		damage = 0;
		leftDamage = 0;
	}
}

// OFFSET: 0x00579CE4
// FUNCTION: fn_07923
void CPCFormula_CommonSupport::Check_MAPPROPERTY(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage,
	int isRangeAttack, unsigned short skill, bool isMagic)
{
	if (leftDamage + damage <= 0)
		return;

	if (isMagic == true)
	{
		int _class;
		target->GetParameterValue(VAR_CLASS, _class);
		if (_class == 4 && skill == SKID_MO_TRIPLEATTACK)
			return;
		if (!(m_pc->IsItPossible(MAPPROPERTY_PKSERVER) && target->GetType() == PC_TYPE))
		{
			int percent = m_pc->GetMapRes()->GetSkillDamagePercent(skill);
			if (percent == 100)
				return;
			damage = damage * percent / 100;
			return;
		}
		damage = damage * 60 / 100;
		return;
	}

	int percent;
	if (m_pc->IsItPossible(MAPPROPERTY_PKSERVER) && target->GetType() == PC_TYPE)
		percent = isRangeAttack ? 70 : 80;
	else if (isRangeAttack)
		percent = m_pc->IsItPossible(MAPPROPERTY_RANGE_DAMAGE);
	else
		percent = m_pc->IsItPossible(MAPPROPERTY_NORMAL_DAMAGE);
	if (percent == 100)
		return;

	if (damage > 1)
	{
		damage = damage * percent / 100;
		if (damage < 1)
			damage = 1;
	}
	if (leftDamage > 1)
	{
		leftDamage = (LEFTDAMAGE)(leftDamage * percent / 100);
		if (leftDamage < 1)
			leftDamage = 1;
	}
}

// OFFSET: 0x0057AE70
// FUNCTION: fn_07939
void CPCFormula_CommonSupport::ProcessAtkerEffectByAttack(CCharacter* target, int damage, int isRangeAttack,
	bool isSkill)
{
	if (damage <= 0)
		return;
	Check_SetHandicapStateByAttack(target, isRangeAttack, isSkill);
	Check_SNATCHER(target, isRangeAttack, isSkill);
	Check_MELTDOWN(target);
	Check_STAR(target);
	Check_PYROCLASTIC(target, isRangeAttack, isSkill);
	Check_AtkerSTDByAttack(target);
}

// The second parameter is isRangeAttack (ProcessAtkerEffectByAttack passes it through)
// OFFSET: 0x0057A84A
// FUNCTION: fn_07935
void CPCFormula_CommonSupport::Check_SetHandicapStateByAttack(CCharacter* target, int isRangeAttack, bool isSkill)
{
	if (isRangeAttack)
	{
		for (std::map<unsigned short, unsigned short>::iterator iter = m_pc->m_pcBattle.m_badState_ArrowATK[1].begin();
			iter != m_pc->m_pcBattle.m_badState_ArrowATK[1].end(); ++iter)
			m_pc->SetHandicapState(iter->first, target, iter->second,
				m_pc->GetAttackMotionTime() + 500, 0, 0, 0);

		for (std::map<int, CPCBattle::stBADSTATE_EFST_INFO>::iterator iter = m_pc->m_pcBattle.m_badSate_EFST_ATK[RANGEATK][1].begin();
			iter != m_pc->m_pcBattle.m_badSate_EFST_ATK[RANGEATK][1].end(); ++iter)
			m_pc->SetHandicapStateEFST(target, iter->first, m_pc->GetAttackMotionTime() + 500, iter->second.wPercent,
				iter->second.dwKeepTime);
	}
	else
	{
		for (int i = 0; i <= 1; ++i)
		{
			CCharacter* ch;
			int time;
			if (i == 0)
			{
				ch = m_pc;
				time = m_pc->GetAttackedMotionTime();
			}
			else
			{
				ch = target;
				time = m_pc->GetAttackMotionTime() + 500;
			}

			for (std::map<unsigned short, unsigned short>::iterator iter = m_pc->m_pcBattle.m_badState_MLEATK[i].begin();
				iter != m_pc->m_pcBattle.m_badState_MLEATK[i].end(); ++iter)
				m_pc->SetHandicapState(iter->first, ch, iter->second, time, 0, 0, 0);

			for (std::map<int, CPCBattle::stBADSTATE_EFST_INFO>::iterator iter =
				m_pc->m_pcBattle.m_badSate_EFST_ATK[MLEATK][i].begin();
				iter != m_pc->m_pcBattle.m_badSate_EFST_ATK[MLEATK][i].end(); ++iter)
				m_pc->SetHandicapStateEFST(ch, iter->first, time, iter->second.wPercent, iter->second.dwKeepTime);
		}
	}

	// race based badstates and effects on melee and range attacks, not on skills
	if (!isSkill && (int)m_pc->m_pcBattle.m_AttackInfoForRace.m_RaceAtkInfo.size() > 0)
	{
		int race = 0;
		target->GetParameterValue(VAR_RACE, race);
		const std::map<int, CPCBattle::CAttackInfoForRace::stValues>& info =
			m_pc->m_pcBattle.m_AttackInfoForRace.GetInfo(race);
		for (std::map<int, CPCBattle::CAttackInfoForRace::stValues>::const_iterator iter = info.begin();
			iter != info.end(); ++iter)
		{
			if (EnumConditionState::CEnumConditionStateMgr::GetObj()->IsExist(iter->first))
			{
				m_pc->SetHandicapState(iter->first, target, iter->second.value1,
					m_pc->GetAttackMotionTime(), iter->second.value2, 0, iter->second.value2);
			}
			else if (iter->first == 20001)
			{
				int chance = iter->second.value1;
				if (GetServerRandom(0, 20000) % 1000 < chance)
					target->SetEffective(EFST_SET_NUM_DEF, iter->second.value2, iter->second.value3, 0, 0, 0);
			}
			else if (iter->first == 20002)
			{
				int chance = iter->second.value1;
				if (GetServerRandom(0, 20000) % 1000 < chance)
					target->SetEffective(EFST_SET_NUM_MDEF, iter->second.value2, iter->second.value3, 0, 0, 0);
			}
		}
	}

	// EDP: deadly poison (handicap 11), else enchant poison (handicap 6)
	int edp = m_pc->GetEffective(EFST_EDP, 0);
	if (edp > 0)
	{
		m_pc->SetHandicapState(HEALTH_HEAVYPOISON, target, edp, m_pc->GetAttackMotionTime(), 0, 0, 0);
		return;
	}
	int poison = m_pc->GetEffective(EFST_ENCHANTPOISON, 0);
	if (poison > 0)
		m_pc->SetHandicapState(HEALTH_POISON, target, poison, m_pc->GetAttackMotionTime(), 0, 0, 0);
}

// OFFSET: 0x0057A42C
// FUNCTION: fn_07931
void CPCFormula_CommonSupport::Check_SNATCHER(CCharacter* target, int isRangeAttack, bool isSkill)
{
	if (target->GetType() != NPC_MOB_TYPE || isRangeAttack != 0 || isSkill)
		return;
	if (m_pc->m_pcSkill.GetSkillLevel(SKID_RG_SNATCHER, 0) < 1)
		return;

	int percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_RG_SNATCHER, 0xe,
		m_pc->m_pcSkill.GetSkillLevel(SKID_RG_SNATCHER, 0), 0, 0, MSGpar::CVar());
	if (GetServerRandom(0, 20000) % 100 >= percent)
		return;

	int level = m_pc->m_pcSkill.GetSkillLevel(SKID_TF_STEAL, 0);
	m_pc->m_pcSkill.UpdateSkillType(SKID_TF_STEAL, 3, level);
	CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_USE_SKILL, SKID_TF_STEAL, target->GetAccountID(), level, MSGpar::CVar());
}

// OFFSET: 0x00579E2D
// FUNCTION: fn_07925
void CPCFormula_CommonSupport::Check_MELTDOWN(CCharacter* target)
{
	int weaponBreak = m_pc->GetEffective(EFST_MELTDOWN, 0);
	int armorBreak = m_pc->GetEffective(EFST_MELTDOWN, 1);
	if (weaponBreak == 0 && armorBreak == 0)
		return;

	int type = target->GetType();
	if (type == NPC_MOB_TYPE)
	{
		int _class;
		target->GetParameterValue(VAR_CLASS, _class);
		if (_class == 1)
			return;
		if (weaponBreak > 0 && weaponBreak > GetServerRandom(0, 20000) % 10000)
			static_cast<CNPC*>(target)->SetATKPercentInfo(SKID_WS_MELTDOWN, 5000, -25);
		else if (armorBreak > 0 && armorBreak > GetServerRandom(0, 20000) % 10000)
			static_cast<CNPC*>(target)->SetDEFPercentInfo(SKID_WS_MELTDOWN, 5000, -25);
	}
	else if (type == PC_TYPE)
	{
		if (weaponBreak > 0 && weaponBreak > GetServerRandom(0, 20000) % 10000)
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
		else if (armorBreak > 0 && armorBreak > GetServerRandom(0, 20000) % 10000)
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_ARMOR, 0, 0, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x00579727
// FUNCTION: fn_07918
void CPCFormula_CommonSupport::Check_AtkerSTDByAttack(CCharacter* target)
{
	if (target->GetType() != PC_TYPE)
		return;
	if (m_pc->m_characterInfo.attackDamageWeapon[1] != 0 && m_pc->m_characterInfo.attackDamageWeapon[1] > GetServerRandom(0, 20000) % 100)
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, target, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
	if (m_pc->m_characterInfo.attackDamageArmor[1] != 0 && m_pc->m_characterInfo.attackDamageArmor[1] > GetServerRandom(0, 20000) % 100)
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, target, CM_DAMAGE_ARMOR, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0057A511
// FUNCTION: fn_07932
void CPCFormula_CommonSupport::Check_STAR(CCharacter* target)
{
	if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) != JT_STAR)
		return;

	if (target->GetType() == NPC_MOB_TYPE)
	{
		int mobClass;
		target->GetParameterValue(VAR_JOB, mobClass);
		if (m_pc->GetEffective(EFST_SKE, 0))
		{
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, target, CM_SETEFFECTIVE, 0xac, 3000,
				(m_pc->m_pcSkill.GetSkillLevel(SKID_SG_STAR_BLESS, 0) + 5) * 20, MSGpar::CVar());
		}
		else if (m_pc->m_pcSkill.GetWarpInfoXpos(2) == mobClass)
		{
			SYSTEMTIME st;
			GetLocalTime(&st);
			if (st.wDay % 5 == 0)
				CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, target, CM_SETEFFECTIVE, 0xac, 3000,
					(m_pc->m_pcSkill.GetSkillLevel(SKID_SG_STAR_BLESS, 0) + 5) * 20, MSGpar::CVar());
		}
		else if (m_pc->m_pcSkill.GetWarpInfoXpos(1) == mobClass)
		{
			SYSTEMTIME st;
			GetLocalTime(&st);
			if (st.wDay % 2 == 1)
				CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, target, CM_SETEFFECTIVE, 0xac, 3000,
					(m_pc->m_pcSkill.GetSkillLevel(SKID_SG_MOON_BLESS, 0) + 10) * 10, MSGpar::CVar());
		}
		else if (m_pc->m_pcSkill.GetWarpInfoXpos(0) == mobClass)
		{
			SYSTEMTIME st;
			GetLocalTime(&st);
			if (st.wDay % 2 == 0)
				CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, target, CM_SETEFFECTIVE, 0xac, 3000,
					(m_pc->m_pcSkill.GetSkillLevel(SKID_SG_SUN_BLESS, 0) + 10) * 10, MSGpar::CVar());
		}
	}

	if (GetServerRandom(0, 20000) % 20000 == 27)
	{
		int luk;
		m_pc->GetParameterValue(VAR_AGI, luk);
		if (luk == 0)
			luk = 1;
		if (GetServerRandom(0, 20000) % luk <= 45 && m_pc->IsItPossible(41) != 0)  // MAPPROPERTY_SUNMOONSTAR_MIRACLE
			m_pc->SetEffective(EFST_SKE, 3600000, 1, 0, 0, 1);
	}
}

// 0x579df7 (name ours)
// OFFSET: 0x00579DF7
// FUNCTION: fn_07924
static bool IsReflectingMeleeDamage(CPC* in_cpPC, int in_isRangeAttack, int in_type)
{
	if (in_isRangeAttack == 0 && in_cpPC->m_characterInfo.reflectPercent > 0 && in_cpPC->GetEffective(EFST_KYOMU, 0) == 0
		&& in_type == 1)
		return true;
	return false;
}

// OFFSET: 0x0057AEC6
// FUNCTION: fn_07940
void CPCFormula_CommonSupport::ProcessTargetEffectByAttacked(CCharacter* target, int& damage, int isRangeAttack,
	int type, int skill, int property)
{
	if (damage <= 0)
		return;

	if (property == PROPERTY_WATER)
	{
		if (m_pc->GetEffective(EFST_FIRE_INSIGNIA, 0))
			damage = (int)(damage * 1.5);
	}
	else if (property == PROPERTY_WIND)
	{
		if (m_pc->GetEffective(EFST_WATER_INSIGNIA, 0))
			damage = (int)(damage * 1.5);
	}
	else if (property == PROPERTY_GROUND)
	{
		if (m_pc->GetEffective(EFST_WIND_INSIGNIA, 0))
			damage = (int)(damage * 1.5);
	}
	else if (property == PROPERTY_FIRE)
	{
		if (m_pc->GetEffective(EFST_EARTH_INSIGNIA, 0))
			damage = (int)(damage * 1.5);
	}

	if (SK_WL_WHITEIMPRISON::ModifyDamageATKED(m_pc, target, damage, skill) <= 0)
		return;

	if (m_pc->IsHandicapState(HANDICAPSTATE_DEEPSLEEP))
		damage = (int)(damage * 1.5);

	if (type == 1 && m_pc->GetEffective(EFST_FIRE_EXPANSION_SMOKE_POWDER, 0))
		damage = (int)((isRangeAttack ? 50 : 85) / 100.0 * damage);

	Check_VOLCANIC_ASH(damage, property);
	Check_STONEHARDSKIN(target, isRangeAttack, skill);

	if (IsReflectingMeleeDamage(m_pc, isRangeAttack, type) == true)
		m_pc->m_pcBattle.ReflectDamage(target, m_pc->m_characterInfo.reflectPercent * damage / 100);

	Check_ENERGYCOAT(target, damage);
	if (type == 1)
	{
		Check_SWORDREJECT(target, damage);
		Check_POISONREACT(target);
		Check_NINJA(target, damage);
	}

	if (m_pc->GetEffective(EFST_LIGHTNINGWALK, 0) && (isRangeAttack != 0 || type == 2))
	{
		if (ESTATE_LIGHTNINGWALK::Invoke(m_pc, target, skill))
		{
			damage = 0;
			m_pc->ResetEffective(EFST_LIGHTNINGWALK, 0);
		}
	}

	Check_SetHandicapStateByAttacked(target, type);
}

// OFFSET: 0x0057A6E9
// FUNCTION: fn_07933
void CPCFormula_CommonSupport::Check_STONEHARDSKIN(CCharacter* target, int isRangeAttack, int skill)
{
	if (skill != 0 || isRangeAttack != 0)
		return;
	if (!m_pc->GetEffective(EFST_STONEHARDSKIN, 0))
		return;
	if (GetServerRandom(0, 20000) % 100 >= 30)
		return;

	if (target->GetType() == PC_TYPE)
	{
		static_cast<CPC*>(target)->OnDamagedWeapon();
	}
	else if (target->IsActor())
	{
		int isBoss;
		target->GetParameterValue(VAR_CLASS, isBoss);
		if (isBoss != 1)
			static_cast<CNPC*>(target)->SetATKPercentInfo(0x7df, 10000, -25);
	}
}

// OFFSET: 0x00579A79
// FUNCTION: fn_07921
void CPCFormula_CommonSupport::Check_ENERGYCOAT(CCharacter* target, int& damage)
{
	if (!m_pc->GetEffective(EFST_ENERGYCOAT, 0))
		return;

	int maxSP = m_pc->GetMaxSP();
	int sp = m_pc->m_SPAmount;
	float fsp;
	float spCost;
	int percent;
	if (sp >= maxSP * 81 / 100)
	{
		percent = 30;
		fsp = (float)sp;
		spCost = ((float)(fsp * 3.0f) / 100.0f < 1.0f ? 1.0f : (float)(fsp * 3.0f) / 100.0f);
	}
	else if (sp >= maxSP * 61 / 100)
	{
		percent = 24;
		fsp = (float)sp;
		spCost = ((float)(fsp * 2.5f) / 100.0f < 1.0f ? 1.0f : (float)(fsp * 2.5f) / 100.0f);
	}
	else if (sp >= maxSP * 41 / 100)
	{
		percent = 18;
		fsp = (float)sp;
		spCost = ((float)(fsp * 2.0f) / 100.0f < 1.0f ? 1.0f : (float)(fsp * 2.0f) / 100.0f);
	}
	else if (sp >= maxSP * 21 / 100)
	{
		percent = 12;
		fsp = (float)sp;
		spCost = ((float)(fsp * 1.5f) / 100.0f < 1.0f ? 1.0f : (float)(fsp * 1.5f) / 100.0f);
	}
	else if (sp >= maxSP / 100)
	{
		percent = 6;
		fsp = (float)sp;
		spCost = ((float)(fsp) / 100.0f < 1.0f ? 1.0f : (float)(fsp) / 100.0f);
	}
	else
	{
		return;
	}

	if (!(fsp - spCost >= 0.0))
		return;

	damage -= percent * damage / 100;
	damage = max(1, damage);
	m_pc->UpdateParameterValue(VAR_SP, (__int64)-spCost);
}

// OFFSET: 0x0057A773
// FUNCTION: fn_07934
void CPCFormula_CommonSupport::Check_SWORDREJECT(CCharacter* target, int& damage)
{
	if (m_pc->GetEffective(EFST_SWORDREJECT, 0) <= 0)
		return;

	int weaponClass;
	if (target->GetType() == PC_TYPE)
	{
		CITP* weapon = static_cast<CPC*>(target)->GetITPEquipedWeapon();
		if (!weapon)
			return;
		weaponClass = weapon->GetClass();
	}
	else
	{
		weaponClass = 1;
	}

	if (weaponClass != WEAPONTYPE_SHORTSWORD && weaponClass != WEAPONTYPE_SWORD && weaponClass != WEAPONTYPE_TWOHANDSWORD)
		return;
	if (m_pc->GetEffective(EFST_SWORDREJECT, 1) <= GetServerRandom(0, 20000) % 100)
		return;

	m_pc->UpdateEffective(EFST_SWORDREJECT, -1, 0);
	damage /= 2;
	m_pc->m_pcBattle.ReflectDamage(target, damage);
	if (m_pc->GetEffective(EFST_SWORDREJECT, 0) <= 1)
		m_pc->ResetEffective(EFST_SWORDREJECT, 0);
}

// OFFSET: 0x0057A0E2
// FUNCTION: fn_07928
void CPCFormula_CommonSupport::Check_POISONREACT(CCharacter* target)
{
	if (m_pc->GetEffective(EFST_POISONREACT, 0) <= 0)
		return;
	if (GetServerRandom(0, 20000) % 100 >= 50)
		return;

	m_pc->OnUseSkill(0x34, target->GetAccountID(), 5, 0 , 0);
	m_pc->UpdateEffective(EFST_POISONREACT, -1, 0);
	if (m_pc->GetEffective(EFST_POISONREACT, 0) <= 1)
		m_pc->ResetEffective(EFST_POISONREACT, 0);
}

// OFFSET: 0x0057A04F
// FUNCTION: fn_07927
void CPCFormula_CommonSupport::Check_NINJA(CCharacter* target, int& damage)
{
	EFFECTIVE_INFO* info = m_pc->GetEffectiveInfo(EFST_NJ_UTSUSEMI);
	if (info != NULL)
	{
		--info->val[0];
		m_pc->KnuckBack(target, 7, 150, 0);
		m_pc->OnShowEffect(0x1cf);
		if (info->val[0] <= 1)
			m_pc->ResetEffective(EFST_NJ_UTSUSEMI, 0);
		damage = 0;
	}

	info = m_pc->GetEffectiveInfo(EFST_NJ_BUNSINJYUTSU);
	if (info != NULL)
	{
		--info->val[0];
		if (info->val[0] == 1)
			m_pc->ResetEffective(EFST_NJ_BUNSINJYUTSU, 0);
		damage = 0;
	}
}

// type 1: a melee attack hit the player, type 2: a magic attack. Index 0 of each table acts on the player, 1 on the
// attacker.
// OFFSET: 0x0057AB50
// FUNCTION: fn_07936
void CPCFormula_CommonSupport::Check_SetHandicapStateByAttacked(CCharacter* target, int type)
{
	if (type == 1)
	{
		for (int i = 0; i <= 1; ++i)
		{
			CCharacter* receiver = (i == 0) ? m_pc : target;
			for (std::map<unsigned short, unsigned short>::const_iterator it = m_pc->m_pcBattle.m_badState_MLEAttacked[i].begin(); it != m_pc->m_pcBattle.m_badState_MLEAttacked[i].end(); ++it)
				m_pc->SetHandicapState(it->first, receiver, it->second, m_pc->GetAttackedMotionTime(), 0,
					0, 0);

			for (std::map<int, CPCBattle::stBADSTATE_EFST_INFO>::const_iterator it = m_pc->m_pcBattle.m_badSate_EFST_ATK[MLEATTACKED][i].begin(); it != m_pc->m_pcBattle.m_badSate_EFST_ATK[MLEATTACKED][i].end();
				 ++it)
				m_pc->SetHandicapStateEFST(receiver, it->first, m_pc->GetAttackMotionTime(), it->second.wPercent,
					it->second.dwKeepTime);
		}
	}
	else if (type == 2)
	{
		for (int i = 0; i <= 1; ++i)
		{
			CCharacter* receiver = (i == 0) ? m_pc : target;
			for (std::map<unsigned short, unsigned short>::const_iterator it = m_pc->m_pcBattle.m_badState_MAttacked[i].begin(); it != m_pc->m_pcBattle.m_badState_MAttacked[i].end(); ++it)
				m_pc->SetHandicapState(it->first, receiver, it->second, m_pc->GetAttackedMotionTime(), 0,
					0, 0);

			for (std::map<int, CPCBattle::stBADSTATE_EFST_INFO>::const_iterator it = m_pc->m_pcBattle.m_badSate_EFST_ATK[MATTACKED][i].begin(); it != m_pc->m_pcBattle.m_badSate_EFST_ATK[MATTACKED][i].end();
				 ++it)
				m_pc->SetHandicapStateEFST(receiver, it->first, m_pc->GetAttackMotionTime(), it->second.wPercent,
					it->second.dwKeepTime);
		}
	}
}

bool CPCFormula_CommonSupport::Check_BASILICA(CCharacter* target, int& damage)
{
	if (!m_pc->GetEffective(EFST_BASILICA, 0))
		return false;

	int targetClass;
	target->GetParameterValue(VAR_CLASS, targetClass);
	if (targetClass == 1)
		return false;

	int xPos, yPos;
	m_pc->GetParameterValue(VAR_CURXPOS, xPos);
	m_pc->GetParameterValue(VAR_CURYPOS, yPos);
	if (CCharacterMgr::GetObj()->GetSkill(SKID_HP_BASILICA, xPos, yPos, m_pc->m_mapRes) != NULL)
	{
		damage = 0;
		return true;
	}

	m_pc->ResetEffective(EFST_BASILICA, 0);
	return false;
}

void SendDimension(CActor* in_cpActor);  // EStateTypeInfoAsb7.inc

// The two shields of the Book of Dimension take the whole hit: first the second one (val1), then the first (val0).
// OFFSET: 0x005799AC
// FUNCTION: fn_07920
bool CPCFormula_CommonSupport::Check_DIMENSION(int& damage)
{
	if (m_pc->GetEffective(EFST_DIMENSION2, 0) == 0 || damage <= 0)
		return false;
	if (m_pc->GetEffective(EFST_DIMENSION2, 1) > 0)
	{
		const int second = m_pc->GetEffective(EFST_DIMENSION2, 1);
		if (second - damage <= 0)
		{
			m_pc->UpdateEffective(EFST_DIMENSION2, -second, 1);
			SendDimension(m_pc);
		}
		else
			m_pc->UpdateEffective(EFST_DIMENSION2, -damage, 1);
	}
	else
	{
		const int first = m_pc->GetEffective(EFST_DIMENSION2, 0);
		if (first - damage <= 0)
			m_pc->ResetEffective(EFST_DIMENSION2, 0);
		else
			m_pc->UpdateEffective(EFST_DIMENSION2, -damage, 0);
	}
	damage = 0;
	return true;
}

// OFFSET: 0x00579BA8
// FUNCTION: fn_07922
bool CPCFormula_CommonSupport::Check_MAGICROD(CCharacter* target, int& damage, unsigned short skill, short level)
{
	if (skill == 0 || skill == SKID_PA_PRESSURE)
		return false;

	int percent = m_pc->GetEffective(EFST_MAGICROD, 0);
	if (!percent)
		return false;

	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
	if (info == NULL || info->GetType() != SKILLTYPE_TOCHARACTER || info->GetPattern() != 2)
		return false;

	int targetType = target->GetType();
	if (!(targetType == NPC_MOB_TYPE &&
			  ((CNPC*)target)->GetEnemyAID() == m_pc->GetAccountID()) &&
		!(targetType == PC_TYPE && ((CPC*)target)->GetMagicTargetAID() == m_pc->GetAccountID()) &&
		skill != SKID_WZ_WATERBALL)
		return false;

	if (info->GetCastStatDelay(level) + info->GetCastFixedDelay(level) <= 0)
		return false;

	damage = 0;
	int sp = g_skillTypeInfoMgr.GetSkillSPCost(skill, level) * percent / 100;
	if (sp > 0)
	{
		m_pc->NotifyRecoveryValue(7, sp, m_pc->GetMaxSP());
		m_pc->NotifyUseSkill(SKID_SA_MAGICROD, m_pc->GetAccountID(), m_pc->GetAccountID(), 1, true);
	}
	return true;
}

// OFFSET: 0x0057ACFC
// FUNCTION: fn_07937
bool CPCFormula_CommonSupport::Check_TAEKWONCLASS_DODGE(CCharacter* target, int& damage, int isRangeAttack)
{
	if ((isRangeAttack != 0 || m_pc->GetEffective(EFST_STRUP, 0)) && m_pc->GetEffective(EFST_DODGE_ON, 0) &&
		GetServerRandom(0, 20000) % 100 < 20)
	{
		damage = 0;
		m_pc->SetEffective(EFST_DODGE_READY, 2000, target->GetAccountID(), 0, 0, 0);
		m_pc->NotifyUseSkill(SKID_TK_DODGE, m_pc->GetAccountID(), m_pc->GetAccountID(), 1, true);
		m_pc->m_pcSkill.NotifySkillInfo_FakeType(SKID_TK_JUMPKICK, 4);
		return true;
	}

	if (m_pc->GetEffective(EFST_WALLSHIFT, 0))
	{
		damage = 0;
		m_pc->OnShowEffect(0x1ce);
		m_pc->SetEffective(EFST_WALLSHIFT, 100, 2, 0, 0, 1);
		return true;
	}
	return false;
}

// The crusader (or mercenary) devoting to the player takes the hit (LTCG drops the unused target).
// FOLDED: fn_07255
bool CPCFormula_CommonSupport::Check_First(CCharacter* attacker, int& damage)
{
	return false;
}

// OFFSET: 0x005797C8
// FUNCTION: fn_07919
bool CPCFormula_CommonSupport::Check_DEVOTION(CCharacter* target, int& damage, int isRangeAttack, int type,
	unsigned long& targetID, unsigned short skill)
{
	unsigned long devoterAID = m_pc->GetEffective(EFST_DEVOTION, 0);
	if (!devoterAID)
		return false;

	CCharacter* devoter = CCharacterMgr::GetObj()->FindCharacter(devoterAID, UNKNOWN_TYPE);
	if (devoter != NULL)
	{
		if (devoter->GetType() == NPC_MERSOL_TYPE)
		{
			m_pc->ModifyDamage_EFST_DEVOTION((CNpcMercenary*)devoter, damage, targetID, type, isRangeAttack, skill);
		}
		else if (devoter->GetType() == PC_TYPE && devoter->GetState() != CHARACTER_STATE_DEAD)
		{
			CPC* crusader = (CPC*)devoter;
			int level = crusader->m_pcSkill.GetSkillLevel(SKID_CR_DEVOTION, 0);
			if (level != 0)
			{
				const int range = g_skillTypeInfoMgr.GetAttackRange(SKID_CR_DEVOTION, level);
				if (crusader->IsMyArea(m_pc, range))
				{
					for (std::list<unsigned long>::iterator it = crusader->m_devotionList.begin();
						 it != crusader->m_devotionList.end(); ++it)
					{
						if (*it != m_pc->GetAccountID())
							continue;

						targetID = devoterAID;
						if (type == 1)
						{
							int autoGuard = crusader->GetEffective(EFST_AUTOGUARD, 0);
							if (autoGuard && GetServerRandom(0, 20000) % 100 < autoGuard)
							{
								damage = 0;
								m_pc->NotifyUseSkill(SKID_CR_AUTOGUARD, targetID, targetID, 1, true);
								const unsigned short guardLevel = (unsigned short)crusader->GetEffective(EFST_AUTOGUARD, 1);
								const int delay = g_skillTypeInfoMgr.SendMsg(NULL, SKID_CR_AUTOGUARD, SM_GET_POSTDELAY,
									(short)guardLevel, 0, 0, MSGpar::CVar());
								m_pc->SetEffective(EFST_NOACTION, delay, 1, 0, 0, 0);
							}
							else if (isRangeAttack != 0)
							{
								int defender = crusader->GetEffective(EFST_DEFENDER, 0);
								if (defender)
									damage -= damage * (defender * 15 + 5) / 100;
							}
						}

						if (skill == 0 && damage != 0)
							m_pc->NotifyAttackAction(crusader, crusader, crusader, damage, 0);
						return true;
					}
				}
			}
		}
	}

	m_pc->ResetEffective(EFST_DEVOTION, 0);
	return true;
}

// OFFSET: 0x0057A26F
// FUNCTION: fn_07930
bool CPCFormula_CommonSupport::Check_SHADOWFORM(CCharacter* target, int& damage, int isRangeAttack, int type,
	unsigned long& targetID, unsigned short skill)
{
	if (!m_pc->GetEffective(EFST_SHADOWFORM, 0))
		return false;

	unsigned long shadowAID = m_pc->GetEffective(EFST_SHADOWFORM, 1);
	CCharacter* shadow = CCharacterMgr::GetObj()->FindCharacter(shadowAID, PC_TYPE);
	if (shadow == NULL || shadow->GetState() == CHARACTER_STATE_DEAD || !shadow->IsMyArea(m_pc, 11))
	{
		m_pc->ResetEffective(EFST_SHADOWFORM, 0);
	}
	else
	{
		targetID = shadowAID;
		if (type == 1)
		{
			int autoGuard = shadow->GetEffective(EFST_AUTOGUARD, 0);
			if (autoGuard)
			{
				if (GetServerRandom(0, 20000) % 100 < autoGuard)
				{
					m_pc->NotifyUseSkill(SKID_CR_AUTOGUARD, targetID, targetID, 1, true);
					damage = 0;
					const unsigned short level = shadow->GetEffective(EFST_AUTOGUARD, 1);
					const int delay = g_skillTypeInfoMgr.SendMsg(NULL, SKID_CR_AUTOGUARD, SM_GET_POSTDELAY,
						(short)level, 0, 0, MSGpar::CVar());
					m_pc->SetEffective(EFST_NOACTION, delay, 1, 0, 0, 0);
				}
			}
			else if (isRangeAttack != 0)
			{
				int defender = shadow->GetEffective(EFST_DEFENDER, 0);
				if (defender)
					damage -= damage * (defender * 15 + 5) / 100;
			}
		}

		if (damage != 0)
		{
			m_pc->UpdateEffective(EFST_SHADOWFORM, -1, 2);
			if (m_pc->GetEffective(EFST_SHADOWFORM, 2) <= 0)
				m_pc->ResetEffective(EFST_SHADOWFORM, 0);
			if (0 == skill)
				m_pc->NotifyAttackAction(shadow, shadow, shadow, damage, 0);
		}
	}
	return true;
}

// LTCG drops the unused target, isRangeAttack and type.
// OFFSET: 0x0057AE00
// FUNCTION: fn_07938
bool CPCFormula_CommonSupport::Check_WATER_SCREEN(CCharacter* target, int& damage, int isRangeAttack, int type,
	unsigned long& targetID, unsigned short skill)
{
	unsigned long elementalAID = m_pc->GetEffective(EFST_WATER_SCREEN_OPTION, 0);
	if (!elementalAID)
		return false;

	CCharacter* elemental = CCharacterMgr::GetObj()->FindCharacter(elementalAID, NPC_TYPE);
	if (elemental == NULL || elemental->GetState() == CHARACTER_STATE_DEAD)
		return false;

	targetID = elementalAID;
	if (damage != 0 && 0 == skill)
		m_pc->NotifyAttackAction(elemental, elemental, elemental, damage, 0);
	return true;
}

// A chance to cast Hammer Fall (at the level of the state) on the target's cell after a normal attack.
// OFFSET: 0x0057A163
// FUNCTION: fn_07929
void CPCFormula_CommonSupport::Check_PYROCLASTIC(CCharacter* target, int isRangeAttack, bool isSkill)
{
	if (isRangeAttack == 1 || isSkill == true)
		return;
	int percent = m_pc->GetEffective(EFST_PYROCLASTIC, 0);
	if (percent && m_pc->GetITPEquipedWeapon() != NULL && GetServerRandom(0, 20000) % 100 < percent)
	{
		int level = m_pc->GetEffective(EFST_PYROCLASTIC, 2);
		int xPos = 0;
		int yPos = 0;
		target->GetParameterValue(VAR_CURXPOS, xPos);
		target->GetParameterValue(VAR_CURYPOS, yPos);
		COMMAND_QUEUE command;
		command.commandID = USE_AUTOSPELL_GROUND_IN;
		command.executionTime = m_pc->GetAttackMotionTime() + timeGetTime();
		command.sender = m_pc->GetAccountID();
		command.par1 = SKID_BS_HAMMERFALL;
		command.par2 = xPos;
		command.par3 = yPos;
		command.par4 = level;
		m_pc->InsertCommand(&command);
	}
}
