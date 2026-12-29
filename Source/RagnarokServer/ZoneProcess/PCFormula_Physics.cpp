// PCFormula_Physics.obj: a player's physical attack, hit, critical and defence numbers (base build PDB).
// ProcessActionAttack, a player's normal attack, too.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "PCProperty.h"
#include "NPC.h"
#include "PCFormula_PhysicsSupport.h"
#include "ActorFormula_CommonSupport.h"
#include "CRACE_INFO.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "Skills/SK_NC_TRAININGAXE.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "PCPacketHandlerPackets.h"
#include "ZoneEnums.h"
// CPC's members the formulas read, not declared in PC.h yet (offsets in the base build's PDB)



// the 2nd-job category 0x19 bonus of the item power and the item defence

static __forceinline int AegisCat19Bonus(CPC* pc, int value)
{
	int factor = pc->m_pcSkill.m_spiritsType == 2 ? (int)pc->m_pcSkill.m_charmsTime.size() : 0;
	return (int)((double)(factor * value * 10) / 100.0);
}

// OFFSET: 0x0057BB68
// FUNCTION: fn_07961
int CPC::GetAttackFinalDamage(CCharacter* in_cpTarget, int in_Position, int in_SkillProperty, int in_PlusATTPowerPercent,
	int in_PlusATTSuccessPercent, int in_CalculateType, int in_IsRangeAttack, unsigned short in_SKID, short in_SKLevel)
{
	return GetPhysicsFinalDamage(in_cpTarget, in_Position, in_SkillProperty, in_PlusATTPowerPercent,
		in_PlusATTSuccessPercent, in_CalculateType, in_IsRangeAttack, in_SKID, in_SKLevel);
}

// OFFSET: 0x0057C070
// FUNCTION: fn_07970
int CPC::GetPhysicsFinalDamage(CCharacter* target, int a, int b, int c, int d, int e, int f, unsigned short skill,
	short level)
{
	CPCFormula_PhysicsSupport formula(this);
	formula.PreWork_BeforeGetPhysicsFinalDamage(c, d, skill);
	int result = 0;
	if (formula.IsPhysicsATKHit(target, d, e, f, skill) == true)
	{
		int damage = formula.GetPhysicsFinalATKPower(target, a, b, c, d, e, f, skill, level);
		formula.ModifyPhysicsFinalATKPowerByTargetDEF(target, damage, e);
		formula.ModifyPhysicsFinalATKPower_AfterApplyTargetDEF(target, damage, a, e, skill);
		result = damage;
	}
	return result;
}

// OFFSET: 0x0057BFE7
// FUNCTION: fn_07968
int CPC::GetNormalAttackPower(CCharacter* in_cpTarget, const int in_CalculateType, int in_Kind, unsigned short in_SKID, short in_SKLevel,
	int in_Property, bool in_isRange)
{
	return GetPhysicsBaseATKPower(in_cpTarget, in_CalculateType, in_Kind, in_SKID, in_SKLevel, in_Property, in_isRange);
}

// OFFSET: 0x0057BFF0
// FUNCTION: fn_07969
int CPC::GetPhysicsBaseATKPower(CCharacter* target, int a, int b, unsigned short skill, short level, int c,
	bool in_isRange)
{
	CPCFormula_PhysicsSupport formula(this);
	int power;
	if (formula.PreWork_BeforeGetPhysicsBaseATKPower(a))
	{
		power = formula.GetPhysicsExceptionalBaseATKPower(target, a);
	}
	else
	{
		int status = formula.GetPhysicsStatusPower(target) * 2;
		int item = formula.GetPhysicsItemPower(target, c, b, a, skill, level, in_isRange);
		if (a == 0x20)
			power = item * 3 / 4 + status / 2;
		else
			power = item + status;
	}
	return power;
}

// OFFSET: 0x0057C107
// FUNCTION: fn_07971
int CPC::GetPhysicsTargetSKValue(CCharacter* attacker, unsigned short skill, int value, int a)
{
	int race, cls;  // read and not used, as in the base build
	attacker->GetParameterValue(VAR_RACE, race);
	attacker->GetParameterValue(VAR_CLASS, cls);
	int out = 0;
	CActorFormula_CommonSupport formula(this);
	formula.Check_RaceAddDamageSelf(this, attacker, value, out);
	formula.Check_AddRaceTolerace(this, attacker, value, out);
	formula.Check_AddRangeAttackDamageUSER(this, skill, a, value, out);
	if (GetEffective(EFST_KAITE, 0) != 0)
		out += (out + value) * 400 / 100;
	if (a != 0)
	{
		int e = GetEffective(EFST_GS_ADJUSTMENT, 0);
		if (e != 0)
			out += (out + value) * e / -100;
	}
	return out;
}

// OFFSET: 0x0057C2EC
// FUNCTION: fn_07974
int CPC::GetStatusAttPower()
{
	return m_pcproperty->m_propertys.statusAttPower;
}

void CPC::UpdateStatusAttPower()
{
	m_pcproperty->UpdateStatusAttPower();
}

// OFFSET: 0x0057BCC8
// FUNCTION: fn_07966
int CPC::GetItemAttPower(int c, int a, int b)
{
	int min = 0, max = 0;
	if (b == 2)
	{
		min = m_pcproperty->m_propertys.rhandPowerMin;
		max = m_pcproperty->m_propertys.rhandPowerMax;
	}
	else if (b == 0x20)
	{
		min = m_pcproperty->m_propertys.lhandPowerMin;
		max = m_pcproperty->m_propertys.lhandPowerMax;
	}
	int power;
	if (!(a & 4) && GetEffective(EFST_MAXIMIZE, 0) == 0 && GetEffective(EFST_ITEM_ATKMAX, 0) == 0)
		power = GetEffective(EFST_ITEM_ATKMIN, 0) != 0 ? min : GetServerRandom(min, max);  // 724 the weapon's maximum, 725 its minimum
	else
		power = max;
	power += GetRefiningAttPower(b);
	power += GetRandomRefinePower(b);
	power += GetEffective(EFST_STRIKING, 0);
	power += GetInstantVar((CInstantVar::enumVAR)0x31);
	if (GetEffective(EFST_P_ALTER, 0) != 0)
		power += GetInstantVar(CInstantVar::RL_P_ALTER_INC_ITEMATK_AMOUNT);
	if (GetCategorySecondJob(m_characterInfo.job) == JT_NINJA)
		power += AegisCat19Bonus(this, power);
	return power;
}

// OFFSET: 0x0057C2F6
// FUNCTION: fn_07975
int CPC::GetStatusDef()
{
	if (m_fvarmin_SetNumDEF.IsSet())
		return m_fvarmin_SetNumDEF();
	int def = m_pcproperty->m_propertys.statusDef;
	int e = GetEffective(EFST_DEFENCE, 0);
	if (e == 2)
		return 0;
	if (e == 1)
		def *= 2;
	int value = (int)((double)m_fvarm_Status_DEF_INC_Percent() / 100.0 * def + (double)(m_fvars_Status_DEF_INC_Amount() + def));
	int n = (int)m_enemyInfo.size();
	if (n >= 3)
	{
		if (n > 0x16)
			n = 0x16;
		value += (n - 2) * value * -5 / 100;
	}
	return m_characterInfo.DEFFluctuation * value / 100;
}

#pragma float_control(precise, on, push)  // the division comes before the multiplication (0x528139 + 0x115): the rounding shows in the result
// OFFSET: 0x0057BDF4
// FUNCTION: fn_07967
int CPC::GetItemDef(int, int notClient)  // 0x57bdf4
{
	if (m_fvarmin_SetNumItemDEF.IsSet())
		return m_fvarmin_SetNumItemDEF();
	if (GetEffective(EFST_DBARRIER, 0) != 0)
		return 0x5a;
	if (GetEffective(EFST_DPUNISH, 0) != 1 && GetEffective(EFST_DEFENCE, 0) != 2)
	{
		int a = m_pcitemInventoryMgr.GetPlusPowerOfItem(0x83) + m_pcitemInventoryMgr.GetPlusPowerOfItem(0x7f)
		+ m_characterInfo.plusDEF;
		int body = GetBodyState();
		if (body == 1 || body == 2)
			a = a * 50 / 100;
		int e = GetEffective(EFST_LKCONCENTRATION, 0);
		if (e != 0)
			a = (100 - e / 2) * a / 100;
		if (GetEffective(EFST_DEFENCE, 0) == 1)
			a *= 2;
	int c = m_fvars_Item_DEF_INC_Amount() + a;
	int b = m_fvarm_Item_DEF_INC_Percent();
	int d = m_fvarm_Item_DEF_DEC_Percent();
		int value = (int)((double)b / 100.0 * a + (double)c - (double)d / 100.0 * a);
		int n = notClient == 0 ? (int)m_enemyInfo.size() : 0;
		if (n >= 3)
		{
			if (n > 0x16)
				n = 0x16;
			value -= (n - 2) * value * 5 / 100;
			return (int)value;
		}
	int category = GetCategorySecondJob(m_characterInfo.job);
	if (notClient == 0 && category == 0xe && (short)m_pcSkill.m_spellCastingSKID == 0xfe)
			value = value * 2 / 3;
		if (category == 0x19)
			value += AegisCat19Bonus(this, value);
		return (int)value;
	}
	return 0;
}
#pragma float_control(pop)

// OFFSET: 0x0057C468
// FUNCTION: fn_07977
int CPC::IsCritical(CCharacter* target, int v)
{
	if (GetEffective(EFST_AUTOCOUNTER, 0) != 0)
		return 1;
	int value = GetRaceInfo(target, CRACE_INFO::FIELD_PLUSCRIPERCENT, 0) + v;  // v has the player's own value in it
	value += GetEffective(EFST_CAMOUFLAGE, 2) * 100;
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon != 0 && weapon->GetClass() == WEAPONTYPE_CATARRH)
		value *= 2;
	int t2;
	target->GetParameterValue(VAR_BODYSTATE, t2);
	if (t2 == 4)
		value *= 2;
	int t3;
	target->GetParameterValue(VAR_CRITICAL_DEF, t3);
	value -= t3;
	return GetServerRandom(0, 20000) % 1000 <= value;
}

// OFFSET: 0x0057BC4C
// FUNCTION: fn_07965
int CPC::GetAvoidableSuccessPercent()
{
	int value = GetAvoidableSucPerOnClient();
	if (IsSiegeMode() != 0 || IsBattleFieldMode())
		value += value * -20 / 100;
	if (GetEffective(EFST_BERSERK, 0) > 0)
		value /= 2;
	if (value != 0)
	{
		int n = (int)m_enemyInfo.size();
		if (n >= 3)
		{
			if (n > 0xc)
				n = 0xc;
			value += (n - 2) * value * -10 / 100;
		}
	}
	return value;
}

void CPC::UpdateAvoidableSucPerOnClient()
{
	m_pcproperty->UpdateAvoidableSucPerOnClient();
	NotifyParameter(VAR_BASICAVOIDANCE, 0);
}

// OFFSET: 0x0057BC42
// FUNCTION: fn_07964
int CPC::GetAvoidableSucPerOnClient()
{
	return m_pcproperty->m_propertys.basicAvoidance;
}

void CPC::UpdateAttSucPercentOnClient()
{
	m_pcproperty->UpdateAttSucPercentOnClient();
	NotifyParameter(VAR_BASICHIT, 0);
}

// OFFSET: 0x0057BB5D
// FUNCTION: fn_07960
short CPC::GetAttSucPercentOnClient()
{
	return (short)m_pcproperty->m_propertys.basicHit;
}

// OFFSET: 0x0057BB7B
// FUNCTION: fn_07963
short CPC::GetAttackSuccessPercent(CCharacter* target, const int p1, int p2)
{
	CActorFormula_CommonSupport formula(this);
	int value = GetAttSucPercentOnClient();
	formula.ModifyPhysicsAttackHITPercent(target, p2, value, p1);
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon != 0)
	{
		switch (weapon->GetClass())
		{
		case WEAPONTYPE_SHORTSWORD:
		case WEAPONTYPE_SWORD:
			value += GetEffective(EFST_GN_TRAINING_SWORD, 2);
			break;
		case WEAPONTYPE_AXE:
		case WEAPONTYPE_TWOHANDAXE:
			value += SK_NC_TRAININGAXE::GetPlusHitAmountByAXE(this);
			break;
		case WEAPONTYPE_MACE:
		case WEAPONTYPE_TWOHANDMACE:
			value += SK_NC_TRAININGAXE::GetPlusHitAmountByMACE(this);
			break;
		}
	}
	int level = m_pcSkill.GetSkillLevel(SKID_AC_VULTURE, 0);
	if (level != 0)
		value += g_skillTypeInfoMgr.SendMsg(this, SKID_AC_VULTURE, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
	if (value < 5)
		value = 5;
	else if (value > 100)
		value = 100;
	return (short)value;
}

// OFFSET: 0x0057C3B8
// FUNCTION: fn_07976
bool CPC::IsAttackHit(CCharacter* target, int a, int b, int c)  // here the attacker is asked (0x57c3b8), not the target
{
	if (target->GetEffective(EFST_MEIKYOUSISUI, 0) != 0 && GetServerRandom(0, 20000) % 100 < target->GetEffective(EFST_MEIKYOUSISUI, 0) * 10)
		return false;
	int hit = (short)GetAttackSuccessPercent(target, c, a) * b / 100;
	if (GetServerRandom(0, 20000) % 100 < hit)
		return true;
	if (m_characterInfo.guidedAttackPercent != 0 && m_characterInfo.guidedAttackPercent > GetServerRandom(0, 20000) % 100)
		return true;
	return false;
}

bool IsIgnoreWeaponProperty(int skill);  // PCFormula_PhysicsSupport.cpp

// OFFSET: 0x0057C1C9
// FUNCTION: fn_07972
int CPC::GetPlusPropertyDamageWithBlackSmithWeapon(CCharacter* target, int c, int b, int a, int d, unsigned short skill)
{
	int result = 0;
	int property = a;
	if (property == PROPERTY_NOTHING && !IsIgnoreWeaponProperty(skill))
	{
		property = GetWeaponProperty(d, ((unsigned int)b >> 3) & 1);
		if (m_characterPInfo.attack == 0)
		{
			int weaponProperty = 0;
			if (m_pcitemInventoryMgr.GetBlacksmithWeaponProperty(d, weaponProperty))
				property = weaponProperty;
		}
	}
	if (skill != SKID_MO_EXTREMITYFIST && skill != SKID_NJ_ISSEN && skill != SKID_CR_ACIDDEMONSTRATION && skill != SKID_NJ_KUNAI && target->GetType() != SKILL_TYPE)
		result = GetPlusPropertyDamage(target, property, c);
	return result;
}

// OFFSET: 0x0057C278
// FUNCTION: fn_07973
int CPC::GetRandomRefinePower(int kind)
{
	IVItEquipItem* item = m_pcitemInventoryMgr.GetEquipedItem(kind);
	if (item == 0)
		return 0;
	CITP* itp = g_itpMgr.GetITP(*(ITEMID*)((char*)item + 4));
	if (itp == 0)
		return 0;
	unsigned short type = itp->GetType();
	if (kind == 2 && 5 != type && 9 != type)
		return 0;
	const int level = item->GetRefiningLevel();
	return AddRandomAttackPower(itp->GetItemLevel(), level);
}

void CPC::UpdateAttackMotionTime()
{
	m_pcproperty->UpdateAttackMotionTime();
	NotifyParameter(VAR_ASPD, 0);
}

// OFFSET: 0x0057BB71
// FUNCTION: fn_07962
int CPC::GetAttackMotionTime()
{
	return m_pcproperty->m_propertys.attackMotionTime;
}

void CPC::ApplyExtraDEF(int& value, CCharacter* target)
{
	value += GetEffective(EFST_SUN_COMFORT, 0);
	int percent = m_characterInfo.DEFPercent - 100;
	percent += GetEffective(EFST_CAMOUFLAGE, 2) * -5;
	if (target->GetType() == PC_TYPE)
	{
		const int race = ((CPC*)target)->GetRaceInfo(this, CRACE_INFO::FIELD_IGNOREDEFPERCENT, 0);
		int y = 0;
		GetParameterValue(VAR_CLASS, y);
		percent -= static_cast<CPC*>(target)->m_characterInfo.classInfo[y * 3 + 2] + race;
	}
	// 0x57b959: neither percent takes more than all of it
	if (percent < -100)
		percent = -100;
	value = value * percent / 100 + value;
	value = (int)(max(0.0f, m_characterInfo.extDEFPercent) * value / 100.0f);
	value = max(0, m_characterInfo.DEFFluctuation) * value / 100;
}

// a normal attack on the target the packet names (in_Flag 7: keep attacking, lock-on mode). Races the player has a
// fixed-damage entry for (CPCBattle::SetPerDamage_Race, type 20003) lose a share of their max HP or SP instead.
// OFFSET: 0x0057C519
// FUNCTION: fn_07978
void CPC::ProcessActionAttack(PACKET_ZC_NOTIFY_ACT3* in_pAct, int in_Flag)
{
	CPCFormula_PhysicsSupport formula(this);
	m_pcClientUpdater.StopMove();
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_pAct->targetGID);
	if (target == NULL || target->GetState() == CHARACTER_STATE_DEAD || (int)target->m_mapRes == 0 || (int)m_mapRes == 0
		|| (int)target->m_mapRes != (int)m_mapRes
		|| target->m_fvarb_HideFromMonster()
	)
	{
		CancelLockOnMode();
		return;
	}

	int isRangeAttack;
	if (GetAttackDistance() < 4.0)
		isRangeAttack = 0;
	else
		isRangeAttack = 1;

	if (in_Flag == 7)
	{
		SetLockOnMode(1);
		SetTargetAID(in_pAct->targetGID);
	}
	else
		CancelLockOnMode();

	bool isDone = false;
	if (!formula.IsEnableActionAttack(target, isRangeAttack, isDone))
	{
		if (!isDone)
			CancelLockOnMode();
		return;
	}
	formula.ResetHidingStateByActionAttack();
	int property = formula.GetActionAttackATKProperty();

	int race = 0;
	target->GetParameterValue(VAR_RACE, race);
	const CPCBattle::CAttackInfoForRace::stValues& info = m_pcBattle.m_AttackInfoForRace.GetInfo(race, 20003);
	if (target->GetType() == NPC_MOB_TYPE)
	{
		char* p = (char*)&info;
		for (int i = 12; i != 0; --i)
			*p++ = 0;
	}

	if (info.value1 > 0)
	{
		int maxHP = 0;
		target->GetParameterValue(VAR_MAXHP, maxHP);
		in_pAct->damage = (int)(float)((double)(info.value1 * maxHP) / 100.0);
	}
	else if (info.value2 > 0)
	{
		int maxSP = 0;
		target->GetParameterValue(VAR_MAXSP, maxSP);
		in_pAct->damage = (int)(float)((double)(info.value2 * maxSP) / 100.0);
		in_pAct->IsSPDamage = 1;
	}
	else if (formula.ProcessActionAttackCounter(target, property, isRangeAttack) == true)
		return;

	if (!formula.SetActionAttackStartTime(in_pAct->startTime))
		return;
	in_pAct->attackMT = GetAttackMotionTime();
	int attackedMT;
	target->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
	in_pAct->attackedMT = attackedMT;
	int arrows = 0;
	if (!formula.GetActionAttackCount(in_pAct->count, arrows,
		target->GetAccountID()))
	{
		CancelLockOnMode();
		return;
	}

	// a target that takes no damage (VAR 0x89): the attack shows as missed
	int noDamage;
	target->GetParameterValue(VAR_ISLUCKY, noDamage);
	if (noDamage != 0)
	{
		in_pAct->action = ACTION_ATTACK_LUCKY;
		in_pAct->damage = 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, 34, (int)in_pAct, 0, MSGpar::CVar());
		if (arrows > 0)
			m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow((short)arrows));
		return;
	}

	if (info.value1 <= 0 && info.value2 <= 0)
	{
		int damage = formula.GetActionAttackDamage(target, isRangeAttack, in_pAct);
		LEFTDAMAGE leftDamage = 0;
		if (damage > 0)
			formula.MotivateSkillByActionAttack(target);
		if (!AttackByAutoSpell(target->GetAccountID(), isRangeAttack))
			return;
		if (isRangeAttack == 0 && AttackByTripleAttack(target->GetAccountID()))
			return;
		CastFallingStar();
		formula.ProcessAtkerEffectByAttack(target, damage, isRangeAttack, false);
		target = formula.ModifyAttackDamage(target, damage, isRangeAttack, 0, 0, false, 1, property);
		if (damage > 0 && in_pAct->count >= 2)
		{
			damage *= in_pAct->count;
			in_pAct->action = in_pAct->action == ACTION_ATTACK_CRITICAL ? 13 : 8;  // 13: a critical hit of more than one
		}
		if (!target->IsDamageMotionPossible())
			in_pAct->action = in_pAct->action == ACTION_ATTACK_MULTIPLE ? 9 : 4;
		if (damage > 0)
		{
			formula.Check_Kagerou_OboroWeapon(target, damage, leftDamage);
			formula.Check_AssassinWeapon(target, damage, leftDamage);
			formula.Check_SAFETYWALL(target, damage, leftDamage, isRangeAttack, 0, false, 0);
			formula.Check_PNEUMA(target, damage, leftDamage, isRangeAttack, 0, false, 0);
			formula.Check_MonsterType(target, damage, leftDamage, 0, false);
			formula.Check_MAPPROPERTY(target, damage, leftDamage, isRangeAttack, 0, false);
			formula.TargetReflectAttackDamage(target, damage, leftDamage, isRangeAttack, 0);
			formula.Check_ALL_LIGHTGUARD(target, damage, leftDamage);
			DrainDamage(leftDamage + damage);
		}
		in_pAct->damage = damage;
		int left = leftDamage;
		in_pAct->leftDamage = left;

		// a monster the player kills with one hit (ONE_KILL_MONSTER): it loses all its HP at once
		if (target->GetType() == NPC_MOB_TYPE && GetInstantVar(CInstantVar::ONE_KILL_MONSTER) != 0)
		{
			int hp = 0;
			target->GetParameterValue(VAR_HP, hp);
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime();
			command.sender = target->GetAccountID();
			command.par1 = hp;
			command.par2 = 1;
			target->InsertCommand(&command);
		}
		else if (left + damage > 0)
			formula.InsertActionAttackCommandQueue(target, damage, (LEFTDAMAGE)left, in_pAct->attackMT, in_pAct->count,
				isRangeAttack, property);

		// a player under 0x22 or 0x15b shows a random number instead
		if (target->GetType() == PC_TYPE && (target->GetEffective(EFST_ILLUSION, 0) != 0 || target->GetEffective(EFST_PYREXIA, 0) != 0))
			in_pAct->damage = GetServerRandom(10000, 32000);
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, 34, (int)in_pAct, 0, MSGpar::CVar());
		in_pAct->damage = damage;
		formula.PostWork_AfterActionAttack(left + damage, arrows);
		return;
	}

	unsigned short skill = 0;
	if (!formula.IsPhysicsATKHit(target, 100, 1, isRangeAttack, skill))
		in_pAct->damage = 0;
	// the target adjusts the damage for this attacker (base 0x505b0f-0x505b24: eax = target, first argument = this)
	static_cast<CPC*>(target)->ModifyDamage_ATKED(this, in_pAct->damage, isRangeAttack, 1, property, 0, 0);
	LEFTDAMAGE noLeftDamage = 0;
	formula.Check_ALL_LIGHTGUARD(target, in_pAct->damage, noLeftDamage);
	if (!target->IsDamageMotionPossible())
		in_pAct->action = ACTION_ATTACK_NOMOTION;
	formula.InsertActionImplicitAttackCommandQueue(target, in_pAct->damage,
		info.value1 > 0 ? info.value1 : info.value2, in_pAct->attackMT, info.value2 > 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, 34, (int)in_pAct, 0, MSGpar::CVar());
	formula.PostWork_AfterActionAttack(in_pAct->damage, arrows);
}
