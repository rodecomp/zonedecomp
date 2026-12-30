// NPCFormula_Physics.obj: an NPC's physical attack, hit, flee and defence numbers (base build PDB), and
// ProcessRevengeEnemy, an NPC's normal attack. PCFormula_Physics.cpp is the player sibling.
#include "AegisChanges.h"
#include "GameNames.h"
#include <set>
#include "PC.h"
#include "NPC.h"
#include "NpcHomun.h"
#include "NPCMercenaryV2.h"
#include "NPCElemental.h"
#include "NPCFormula_PhysicsSupport.h"
#include "ActorFormula_CommonSupport.h"
#include "CRACE_INFO.h"
#include "CharBuff.h"
#include "ENEMY_INFO.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_NC_RESEARCHFE.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "ZGuildMgr.h"
#include "SkillID.h"
#include "ZoneEnums.h"

void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst,
	unsigned long in_Tick, int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F);

// the buff table (m_charBuff, +0x48c)
static __forceinline CCharBuff* AegisNpcCharBuff(CNPC* npc)
{
	return &npc->m_charBuff2;
}

// OFFSET: 0x00577AB4
// FUNCTION: fn_07880
int CNPC::GetAttackFinalDamage(CCharacter* in_cpTarget, int in_A, int in_B, unsigned short in_SKID, int in_C, int in_D)
{
	return GetPhysicsFinalDamage(in_cpTarget, in_A, in_B, in_SKID, in_C, in_D);
}

// OFFSET: 0x0057804A
// FUNCTION: fn_07889
int CNPC::GetPhysicsFinalDamage(CCharacter* in_cpTarget, int in_A, int in_PlusATTSuccessPercent, unsigned short in_SKID,
	int in_C, int in_D)
{
	CNPCFormula_PhysicsSupport formula(this);
	int result = 0;
	if (formula.IsPhysicsATKHit(in_cpTarget, in_PlusATTSuccessPercent, g_skillTypeInfoMgr.GetSkillPattern(in_SKID), in_D,
			in_SKID))
	{
		// base: edx (percent) = in_A, stack a = in_D
		int damage = formula.GetPhysicsFinalATKPower(in_cpTarget, in_A, in_D, in_SKID, in_C);
		formula.ModifyPhysicsFinalATKPowerByTargetDEF(in_cpTarget, damage);
		formula.ModifyPhysicsFinalATKPower_AfterApplyTargetDEF(in_cpTarget, damage, in_SKID);
		result = damage;
	}
	return result;
}

// OFFSET: 0x00577ABD
// FUNCTION: fn_07881
int CNPC::GetAttackPoint(CCharacter* in_cpTarget, unsigned short in_SKID, int in_A, bool in_isRange)
{
	return GetPhysicsBaseATKPower(in_cpTarget, in_SKID, in_A, in_isRange);
}

// the status power plus the item power (the target's type is read twice and never used)
// OFFSET: 0x00577FFA
// FUNCTION: fn_07888
int CNPC::GetPhysicsBaseATKPower(CCharacter* in_cpTarget, unsigned short in_SKID, int in_A, bool in_isRange)
{
	CNPCFormula_PhysicsSupport formula(this);
	int status = formula.GetPhysicsStatusPower();
	if (in_cpTarget != NULL)
		in_cpTarget->GetType();
	int power = status + formula.GetPhysicsItemPower(in_cpTarget, in_SKID, in_A, in_isRange);
	if (in_cpTarget != NULL)
		in_cpTarget->GetType();
	return power;
}

// an NPC's normal attack on its enemy (the state updater's enemy when ch is 0). A lucky target dodges (action 11);
// a target under EFST 0x22 or 0x15b sees a random number instead of the damage.
// 0x524a82 (name ours): against the Emperium (job 1288), a homunculus' summoned monsters do no damage unless the owner's
// guild has the official approval. ASB6 runs a homunculus' ProcessEffect_ATK (its HP drain) only against the Emperium
// OFFSET: 0x0057859E
// FUNCTION: fn_07895
void CNPCFormula_PhysicsSupport::ModifyActionAttackDamage(CCharacter* target, int& damage )
{
	if (damage <= 0)
		return;
	int job;
	target->GetParameterValue(VAR_JOB, job);
	if (job != JT_EMPELIUM)
		return;
	if (m_npc->GetType() == NPC_MOB_TYPE)
	{
		const unsigned long parentAID = m_npc->GetParentAID();
		if (parentAID == 0)
			return;
		CNpcHomun* homun = (CNpcHomun*)CCharacterMgr::GetObj()->FindCharacter(parentAID, 8);
		if (homun == NULL)
			return;
		CPC* owner = homun->GetOwner();
		if (owner != NULL)
		{
			int value = 0;
			owner->GetParameterValue(VAR_GDID, value);  // ASB6 asks for it and doesn't use it
			if (g_ZGuildMgr.GetGuildSkillLevel(owner->m_characterInfo.GuildID, SKID_GD_APPROVAL) <= 0)
				damage = 0;
		}
	}
	else if (m_npc->GetType() == NPC_HO_TYPE)
		((CNpcHomun*)m_npc)->ProcessEffect_ATK(target, damage, 0, 0);
}

// OFFSET: 0x005781C5
// FUNCTION: fn_07893
int CNPC::ProcessRevengeEnemy(CCharacter* ch)
{
	CNPCFormula_PhysicsSupport formula(this);
	if (ch == NULL)
		ch = CCharacterMgr::GetObj()->FastFindCharacter(m_npcStateUpdater.m_npcStateInfo.enemyAID);

	bool isDone = false;
	if (!formula.IsEnableRevengeEnemy(ch, isDone))
		return 0;
	if (isDone)
		return 1;

	int x, y;
	GetParameterValue(VAR_CURXPOS, x);
	GetParameterValue(VAR_CURYPOS, y);
	m_npcUpdater.StopMove((short)x, (short)y, 0, false);
	if (formula.ProcessRevengeEnemyNoDamage(ch))
		return 1;
	if (formula.ProcessActionAttackCounter(ch))
		return 1;
	formula.PreWork_BeforeActionAttack(ch);

	int damage = 0;
	LEFTDAMAGE leftDamage = 0;
	const int attackRange = m_characterInfo.attackRange;
	int isRangeAttack = attackRange >= 4 ? 1 : 0;
	unsigned long targetAID = ch->GetAccountID();
	int action = ACTION_ATTACK;
	if (ch->IsLucky())
		action = ACTION_ATTACK_LUCKY;
	else
		damage = formula.GetActionAttackDamage(ch, action, isRangeAttack);
	{
		if (damage > 0)
		{
			formula.Check_SAFETYWALL(ch, damage, leftDamage, isRangeAttack, 0, false, 0);
			formula.Check_PNEUMA(ch, damage, leftDamage, isRangeAttack, 0, false, 0);
			formula.ModifyActionAttackDamage(ch, damage );
			ch = formula.ModifyAttackDamage(ch, damage, isRangeAttack, 0, 0, false, 1, PROPERTY_NOTHING);
			formula.TargetReflectAttackDamage(ch, damage, leftDamage, isRangeAttack, 0);
			formula.Check_LIGHTGUARD(ch, damage);
			if (ch->GetType() == NPC_MOB_TYPE && damage > 1 && ((CNPC*)ch)->IsMustDamageOne(isRangeAttack, 1))
				damage = 1;
		}
	}

	int display = damage;
	if (ch->GetEffective(EFST_ILLUSION, 0) != 0 || ch->GetEffective(EFST_PYREXIA, 0) != 0)
	{
		int r = GetServerRandom(0, 20000) % 5;
		if (r == 4)
			display = GetServerRandom(10000, 32000);
		else
		{
			int lo = 1;
			if (r > 0)
			{
				do
					lo *= 10;
				while (--r);
			}
			display = GetServerRandom(lo, lo * 10);
		}
	}

	unsigned long now = timeGetTime();
	m_npcStateUpdater.m_npcStateInfo.reChargeTime = now;
	int attackMT = GetAttackMotionTime();
	int attackedMT = 0;
	if (!ch->IsDamageMotionPossible())
	{
		if (action != ACTION_ATTACK_LUCKY)
			action = ACTION_ATTACK_NOMOTION;
	}
	else
		ch->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
	SendPacket_ZC_NOTIFY_ACT(this, GetAccountID(), targetAID, now, attackMT, attackedMT, display, 1, (unsigned char)action, 0);

	if (damage > 0)
	{
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime() + (attackMT > 1000 ? 1000 : attackMT);
		command.sender = GetAccountID();
		command.par3 = 0;  // base: +0x14 and +0x18
		command.par1 = damage;
		command.par4 = attackRange < 4 ? 1 : 0;
		ch->InsertCommand(&command);
		m_npcUpdater.AddEnemy(ch, 0, damage);
	}
	m_isFSMDependent = 0;
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + attackMT;
	return 1;
}

// (level + VIT) / 2 with the status DEF factors; 90 under EFST_STEELBODY. The enemy size scaling is computed and
// dropped.
// OFFSET: 0x005780D1
// FUNCTION: fn_07891
int CNPC::GetStatusDef()
{
	if (GetEffective(EFST_STEELBODY, 0) != 0)
		return 90;
	int t = (m_characterInfo.clevel + m_characterInfo.Vit) / 2;
	int value = (int)((double)m_fvarm_Status_DEF_INC_Percent() / 100.0 * t + (m_fvars_Status_DEF_INC_Amount() + t));
	return (int)value;
}

// the NPC's DEF: halved while frozen or stoned, -15% under EFST 0x33, the item DEF factors; 90 under EFST 0x2f
// level 4
// OFFSET: 0x00577D15
// FUNCTION: fn_07884
int CNPC::GetDefencePoint()
{
	if (GetEffective(EFST_NOACTION, 0) == 4)
		return 90;
	int def = (short)m_characterInfo.def;
	if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE || m_characterPInfo.bodyState == BODYSTATE_FREEZING)
		def = def * 50 / 100;
	if (GetEffective(EFST_NOEQUIPSHIELD, 0) != 0)
		def += def * -15 / 100;
	const int incPercent = m_fvarm_Item_DEF_INC_Percent();
	const int amount = m_fvars_Item_DEF_INC_Amount() + def;
	const int decPercent = m_fvarm_Item_DEF_DEC_Percent();
	int value = (int)(incPercent / 100.0 * def + amount - decPercent / 100.0 * def);
	return (int)GetModifiedValueByEnemySize(value);
}

// FOLDED: fn_07580
int CNPC::GetModifiedTargetItemMDEF2(CCharacter* in_cpTarget)
{
	int value;
	value = (int)in_cpTarget->GetParameterValue64(VAR_MAGICITEMDEFPOWER);
	return value;
}

// FLEE: base flee plus the buff, the health states and the flee buffs; 0 under EFST 0x258
// OFFSET: 0x00577BD9
// FUNCTION: fn_07883
int CNPC::GetAvoidableSuccessPercent()
{
	if (GetEffective(EFST_TINDER_BREAKER, 0) != 0)
		return 0;
	int value = GetBaseFlee();
	value += AegisNpcCharBuff(this)->GetParameterValue(VAR_BASICAVOIDANCE);
	int healthState = m_characterPInfo.healthState;
	if (healthState & HEALTHSTATE_BLIND)
		value += value * -25 / 100;
	if (healthState & HEALTHSTATE_FEAR)
		value += value * -20 / 100;
	if (GetEffective(EFST_AGIUP, 0) != 0)
		value *= 2;
	if (GetEffective(EFST_INVINCIBLE, 0) != 0)
		value *= 2;
	if (GetEffective(EFST_BERSERK, 0) > 0)
		value /= 2;
	if (GetEffective(EFST_SPIDERWEB, 0) != 0)
		value -= 50;
	if (GetEffective(EFST_TAROTCARD, 0) != 0)
		value -= GetEffective(EFST_TAROTCARD, 0);
	if (GetEffective(EFST_VOLCANIC_ASH, 0) != 0 && GetType() == 5 && m_characterPInfo.armor % 10 == 1)
		value += value * -50 / 100;
	return GetModifiedValueByEnemySize(value);
}

// OFFSET: 0x00577A84
// FUNCTION: fn_07879
short CNPC::GetAttSucPercent()
{
	int value = GetBaseHit();
	value += AegisNpcCharBuff(this)->GetParameterValue(VAR_HITSUCCESSVALUE);
	return (short)(GetEffective(EFST_CONCENTRATION, 0) + value);
}

// HIT against the target (5..95). A player, mercenary or elemental target records the NPC as its enemy first.
namespace
{
// ASB6 0x523db6 and 0x523e0f (names ours): the skills a boss never misses with
// FOLDED: fn_07086
std::set<int> GetBossSureHitSkillTable()
{
	std::set<int> table;
	table.insert(SKID_NPC_DANCINGBLADE_ATK);
	return table;
}

// OFFSET: 0x00578135
// FUNCTION: fn_07892
bool IsBossSureHitSkill(int in_SKID)
{
	// GLOBAL: gl_03635
	static const std::set<int> table = GetBossSureHitSkillTable();
	return table.find(in_SKID) != table.end();
}
}

// OFFSET: 0x00577AC6
// FUNCTION: fn_07882
short CNPC::GetAttackSuccessPercent(CCharacter* in_cpTarget, int in_A, int in_B, int in_C)
{
	CActorFormula_CommonSupport formula(this);
	ENEMY_INFO info;
	if (in_cpTarget->GetType() == PC_TYPE)
	{
		info.AID = GetAccountID();
		((CPC*)in_cpTarget)->InsertEnemyInfo(&info);
	}
	else if (in_cpTarget->GetType() == NPC_MERSOL_TYPE)
	{
		info.AID = GetAccountID();
		((CNpcMercenary*)in_cpTarget)->InsertEnemyInfo(&info);
	}
	else if (in_cpTarget->GetType() == NPC_ELEMENTAL_TYPE)
	{
		info.AID = GetAccountID();
		((CNpcElemental*)in_cpTarget)->InsertEnemyInfo(&info);
	}

	// 0x523edb: Dancing Blade's strikes of a boss always hit
	if (in_A == 1 && IsBossSureHitSkill(in_C) == true)
	{
		int npcClass = 0;
		GetParameterValue(VAR_CLASS, npcClass);
		if (npcClass == 1)
			return 100;
	}
	int value = GetAttSucPercent();
	if (GetEffective(EFST_POWERUP, 0) != 0)
		value *= 2;
	if (GetEffective(EFST_INVINCIBLE, 0) != 0)
		value *= 2;
	formula.ModifyPhysicsAttackHITPercent(in_cpTarget, in_B, value, in_A);
	if (value < 5)
		value = 5;
	else if (value > 95)
		value = 95;
	return value;
}

// the target's status DEF2 (VAR 0x79): 0 under EFST 0x6b; plus VAR 0x7a against an undead-property or demon NPC,
// plus SK_NC_RESEARCHFE against fire or earth; plus skill 0x8bb's data against a brute, plant or insect NPC
// OFFSET: 0x00577E51
// FUNCTION: fn_07886
int CNPC::GetModifiedTargetStatusDEF2(CCharacter* in_cpTarget)
{
	if (in_cpTarget->GetEffective(EFST_BERSERK, 0) > 0)
		return 0;
	int value = 0;
	value = (int)in_cpTarget->GetParameterValue64(0x79);
	if (IsRightProperty(PROPERTY_UNDEAD) != 0 || m_characterInfo.race == RACETYPE_DEVIL)
	{
		int extra;
		in_cpTarget->GetParameterValue(VAR_PLUSDEFPOWERINACOLYTE, extra);
		value += extra;
	}
	else if ((IsRightProperty(PROPERTY_FIRE) != 0 || IsRightProperty(PROPERTY_GROUND) != 0) && in_cpTarget->GetType() == PC_TYPE)
		value += SK_NC_RESEARCHFE::GetPlusDEFamountByFIREorGROUND((CPC*)in_cpTarget);

	int race = m_characterInfo.race;
	if ((race == RACETYPE_ANIMAL || race == RACETYPE_PLANT || race == RACETYPE_FISHS) && in_cpTarget->GetType() == PC_TYPE)
	{
		int level = ((CPC*)in_cpTarget)->m_pcSkill.GetSkillLevel(SKID_RA_RANGERMAIN, 0);
		if (level > 0)
		{
			int data = 0;
			g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RA_RANGERMAIN, 0x271a, (short)level, data);
			value += data;
		}
	}
	return value;
}

// GetModifiedTargetStatusDEF2 without the EFST 0x6b check
// OFFSET: 0x00577F32
// FUNCTION: fn_07887
int CNPC::GetModifiedTargetStatusDEF(CCharacter* in_cpTarget)
{
	int value;
	value = (int)in_cpTarget->GetParameterValue64(0x79);
	if (IsRightProperty(PROPERTY_UNDEAD) != 0 || m_characterInfo.race == RACETYPE_DEVIL)
	{
		int extra;
		in_cpTarget->GetParameterValue(VAR_PLUSDEFPOWERINACOLYTE, extra);
		value += extra;
	}
	else if ((IsRightProperty(PROPERTY_FIRE) != 0 || IsRightProperty(PROPERTY_GROUND) != 0) && in_cpTarget->GetType() == PC_TYPE)
		value += SK_NC_RESEARCHFE::GetPlusDEFamountByFIREorGROUND((CPC*)in_cpTarget);

	int race = m_characterInfo.race;
	if ((race == RACETYPE_ANIMAL || race == RACETYPE_PLANT || race == RACETYPE_FISHS) && in_cpTarget->GetType() == PC_TYPE)
	{
		int level = ((CPC*)in_cpTarget)->m_pcSkill.GetSkillLevel(SKID_RA_RANGERMAIN, 0);
		if (level > 0)
		{
			int data = 0;
			g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RA_RANGERMAIN, 0x271a, (short)level, data);
			value += data;
		}
	}
	return value;
}

// the NPC's DEF percent, EFST 0x6e, and a player target's race and class reductions
// OFFSET: 0x00577A0E
// FUNCTION: fn_07878
void CNPC::ApplyExtraDEF(int& value, CCharacter* target)
{
	int percent = m_characterInfo.DEFPercent - 100;
	if (target->GetType() == PC_TYPE)
	{
		const int race = static_cast<CPC*>(target)->GetRaceInfo(this, CRACE_INFO::FIELD_IGNOREDEFPERCENT, 0);
		int y = 0;
		GetParameterValue(VAR_CLASS, y);
		int total = (short)static_cast<CPC*>(target)->m_characterInfo.classInfo[y * 3 + 2] + race;
		percent -= total;
	}
	value += value * max(-100, percent) / 100;
}

// atk1 80..120% (the maximum under EFST 0x1a), the buff, the item ATK factors
// OFFSET: 0x00577DCF
// FUNCTION: fn_07885
int CNPC::GetItemAttPower()
{
	int lo = m_characterInfo.atk1 * 8 / 10;
	int hi = m_characterInfo.atk1 * 12 / 10;
	int value = hi;
	if (GetEffective(EFST_MAXIMIZE, 0) == 0)
		value = GetServerRandom(lo, hi);
	value += AegisNpcCharBuff(this)->GetParameterValue(VAR_ATTPOWER);
	return (int)((double)(m_fvarshistory_INC_ItemATK_Percent() * value) / 100.0
		+ (m_fvarshistory_ItemATK_Amount() + value));
}

// OFFSET: 0x005780C3
// FUNCTION: fn_07890
int CNPC::GetStatusAttPower()
{
	return m_characterInfo.clevel + m_characterInfo.Str;
}
