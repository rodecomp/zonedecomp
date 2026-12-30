// PCFormula.obj: a player's skill attack and the damage it takes (base build PDB, no source). Logic checked against
// the cut. LTCG passes most arguments in registers and drops unused ones.
#include "AegisChanges.h"
#include "ExpParameter.h"
#include "ITP.h"
#include "GameNames.h"
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include <string.h>
#include <map>
#include <vector>
#include "PC.h"
#include "PCSkill.h"
#include "PCBattle.h"
#include "PCClientUpdater.h"
#include "PCProperty.h"
#include "PCFormula_CommonSupport.h"
#include "PCFormula_SkillAttackSupport.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "MSGpar.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "NPC.h"


namespace SkillStuff
{
struct Operation_BT
{
	virtual void operator()(CActor*) const = 0;
};
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
// OFFSET: 0x004400E9
// FUNCTION: fn_02046
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}
  // namespace SkillStuff

// A copy of the base build's out-of-line one (the charm spirits: water, earth, fire, wind)

bool CPCSkill::IsSpiritsCharm() const
{
	if (m_spiritsType == 3 || m_spiritsType == 4 || m_spiritsType == 1 || m_spiritsType == 2)
		return true;
	return false;
}

// 0x57920d: as before with the limits of the options, and three new bonuses: magic damage by the attacker's size, weapon
// damage by its race and from a distance
// OFFSET: 0x0057920D
// FUNCTION: fn_07914
int CPC::GetTargetSTDValue(CCharacter* attacker, int value, unsigned short skill, int property, bool isMagic,
	bool in_isRange)
{
	int scale;
	int attackerProperty;
	attacker->GetParameterValue(VAR_SCALE, scale);
	attacker->GetParameterValue(VAR_CURRENTSTATE, attackerProperty);
	attackerProperty %= 10;
	const int pattern = g_skillTypeInfoMgr.GetSkillPattern(skill);
	int add = 0;
	if (isMagic)
	{
		const int scalePercent = m_fvarind_AttackedMDamagePercent_Scale(scale);
		if (scalePercent != 0)
			add += (value + add) * scalePercent / 100;
	}
	else
	{
		const int scalePercent = m_fvarind_AttackedDamagePercent_Scale(scale);
		if (scalePercent != 0)
			add += (value + add) * scalePercent / 100;
	}

	if (m_pcBattle.m_damagePercent_MON[0].size() > 0)
	{
		int job;
		attacker->GetParameterValue(VAR_JOB, job);
		const std::map<unsigned short, int>::const_iterator it = m_pcBattle.m_damagePercent_MON[0].find((unsigned short)job);
		if (it != m_pcBattle.m_damagePercent_MON[0].end())
			add += (value + add) * it->second / 100;
	}
	if (!isMagic)
		CPCFormula_CommonSupport(this).Check_ClassAddDamageUSER(this, attacker, value, add);

	const int racePercent = m_fvars_AttackedWeaponPowerPercent_Race((int)attacker->GetParameterValue64(VAR_RACE));
	if (racePercent != 0)
		add += (value + add) * racePercent / 100;
	if (in_isRange)
	{
		const int rangePercent = m_fvars_AttackedRangeWeaponPowerPercent();
		if (rangePercent != 0)
			add += (value + add) * rangePercent / 100;
	}

	int propertyAdd = 0;
	if (pattern == 2)
	{
		const int p = m_fvarind_AttackedMDamagePercent_Property(attackerProperty);
		propertyAdd = (value + add) * p / 100;
	}
	else
	{
		const int p = m_fvarind_AttackedDamagePercent_Property(attackerProperty);
		propertyAdd = (value + add) * p / 100;
	}

	int resist = m_resistByProperty(property);
	if (property == m_pcSkill.m_spiritsType)
		resist += 2 * m_pcSkill.GetNumOfCharms();
	if (isMagic == true)
	{
		resist += m_fvarind_MagicTolerance_Property(property);
	}
	else if (0 == skill)
	{
		resist += m_fvarind_MeleeTolerance_Property(property);
	}
	else
	{
		switch (pattern)
		{
		case 1:
			resist += m_fvarind_MeleeTolerance_Property(property);
			break;
		case 2:
			resist += m_fvarind_MagicTolerance_Property(property);
			break;
		}
	}

	int result = add + (propertyAdd - (propertyAdd + add + value) * resist / 100);
	if (0 != skill && attacker->GetType() == PC_TYPE && pattern == 2)
	{
		const int percent = static_cast<CPC*>(attacker)->m_pcBattle.GetMagicDamagePercent_PROP((unsigned short)property);
		if (percent != 0)
			result += (value + result) * percent / 100;
	}
	return result;
}

int CPC::SkillAttack(SKILLATTACK_MSG* msg, int in_Percent, int in_Percent2, const bool in_bSilenceSkill)
{
	msg->Property = -1;
	msg->bSilenceSkill = in_bSilenceSkill;
	return SkillAttack_Manual(msg, in_Percent, in_Percent2);
}

namespace
{
// Gathers the actors around a player hit by a magic skill under Oborogensou, then sends each the transition attack
struct OB_OBOROGENSOU_TRANSITION_ATKoperation : public SkillStuff::Operation_BT
{
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpSelf || m_mapRes == NULL)
			return;
		int xPos = 0;
		int yPos = 0;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		if (m_mapRes->IsDirectPath2(m_xPos, m_yPos, xPos, yPos, 1))
			m_list.push_back(in_cpActor);
	}
	// OFFSET: 0x00577348
	// FUNCTION: fn_07861
	bool final(int in_Damage) const
	{
		if (m_list.empty())
			return false;
		const unsigned long now = timeGetTime();
		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* actor = *it;
			COMMAND_QUEUE command;
			command.commandID = USE_OB_OBOROGENSOU_TRANSITION_ATK;
			command.executionTime = now + 100;
			command.sender = m_cpSelf->GetAccountID();
			command.par1 = in_Damage;
			command.par2 = actor->GetAccountID();
			m_cpSelf->InsertCommand(&command);
		}
		return true;
	}
	explicit OB_OBOROGENSOU_TRANSITION_ATKoperation(CCharacter* in_cpSelf) : m_cpSelf(in_cpSelf)
	{
		m_mapRes = in_cpSelf->m_mapRes;
		in_cpSelf->GetParameterValue(VAR_CURXPOS, m_xPos);
		in_cpSelf->GetParameterValue(VAR_CURYPOS, m_yPos);
	}

	CCharacter* m_cpSelf;
	mutable std::vector<CActor*> m_list;
	CMapRes* m_mapRes;
	int m_xPos;
	int m_yPos;
};

// 0x457a58: some skills count as ranged or melee whatever the skill's range; Sacrifice goes by the distance
int ExceptionRangeAttack(bool in_isRangeAttack, unsigned short in_SKID, CPC* in_cpPC, CCharacter* in_cpTarget)
{
	switch (in_SKID)
	{
	case SKID_AM_DEMONSTRATION:
		return 0;
	case SKID_PA_SACRIFICE:
	{
		const int xPos = (int)in_cpTarget->GetParameterValue64(VAR_CURXPOS);
		const int yPos = (int)in_cpTarget->GetParameterValue64(VAR_CURYPOS);
		if (abs(in_cpPC->m_pathInfo.m_moveInfo.xPos - xPos) >= 4 || abs(in_cpPC->m_pathInfo.m_moveInfo.yPos - yPos) >= 4)
			return 1;
		break;
	}
	case SKID_KN_BRANDISHSPEAR:
	case SKID_CR_SHIELDBOOMERANG:
	case SKID_PA_SHIELDCHAIN:
	case SKID_GS_DESPERADO:
	case SKID_SR_RAMPAGEBLASTER:
	case SKID_RL_B_TRAP:
	case SKID_RL_QD_SHOT:
	case SKID_RL_FIREDANCE:
	case SKID_RL_R_TRIP:
	case SKID_RL_D_TAIL:
	case SKID_RL_FIRE_RAIN:
	case SKID_RL_R_TRIP_PLUSATK:
		return 1;
	}
	return in_isRangeAttack;
}

// Earth Strain's strip: the higher the level, the more equipment it strips
void ActivateStripSkill(CPC* in_cpPC, CCharacter* in_cpTarget, int in_Level)
{
	int percent = in_cpPC->GetDexValue() / 10 + in_cpPC->m_characterInfo.joblevel / 4 + in_Level * 6;
	if (GetServerRandom(0, 20000) % 100 >= percent)
		return;
	COMMAND_QUEUE command;
	command.commandID = USE_AUTOSPELL_IN;
	command.executionTime = timeGetTime();
	command.sender = in_cpPC->GetAccountID();
	command.par2 = in_cpTarget->GetAccountID();
	command.par3 = in_Level;
	switch (in_Level)
	{
	case 5:
		command.par1 = SKID_SC_STRIPACCESSARY;
		command.par7 = MSGpar::PutBool(true);
		in_cpPC->InsertCommand(&command);
		// fall through
	case 4:
		command.par1 = SKID_RG_STRIPWEAPON;
		command.par7 = MSGpar::PutBool(true);
		in_cpPC->InsertCommand(&command);
		// fall through
	case 3:
		command.par1 = SKID_RG_STRIPARMOR;
		command.par7 = MSGpar::PutBool(true);
		in_cpPC->InsertCommand(&command);
		// fall through
	default:
		command.par1 = SKID_RG_STRIPSHIELD;
		command.par7 = MSGpar::PutBool(true);
		in_cpPC->InsertCommand(&command);
		command.par1 = SKID_RG_STRIPHELM;
		command.par7 = MSGpar::PutBool(true);
		in_cpPC->InsertCommand(&command);
		break;
	}
}
}
  // namespace

// 0x575d7b: magic that hits a player under Oborogensou also strikes the actors around, by 10 percent a level of the state
// OFFSET: 0x00575D7B
// FUNCTION: fn_07835
void CActorFormula_CommonSupport::Check_OBOROGENSOU(CCharacter* target, int damage, int skill, int type)
{
	if (target->GetType() != PC_TYPE || skill == SKID_OB_OBOROGENSOU_TRANSITION_ATK || type != 2
		|| target->GetEffective(EFST_GENSOU, 0) == 0)
		return;
	OB_OBOROGENSOU_TRANSITION_ATKoperation operation(target);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(target->m_mapRes, static_cast<CPC*>(target)->m_pathInfo.m_moveInfo.xPos,
		static_cast<CPC*>(target)->m_pathInfo.m_moveInfo.yPos, 3), operation);
	operation.final((int)(target->GetEffective(EFST_GENSOU, 0) * 10 / 100.0 * damage));
}

// OFFSET: 0x00457CD0
// FUNCTION: fn_02682
int CPC::SkillAttack_Manual(SKILLATTACK_MSG* in_msg, int in_Percent, int in_Percent2)
{
	const int originalSKID = in_msg->SKID;
	CCharacter* const target = CCharacterMgr::GetObj()->FastFindCharacter(in_msg->targetAID);
	if (target == NULL)
		return 0;
	const SKILLATTACK_INFO info = GetSkillAttackInfo(target, in_msg);
	if (info.m_isEnable == false)
		return 0;

	int property = info.m_Property;
	const int isRangeAttack = info.m_isRangeAttack;
	const int damage = GetSkillAttackDamage(property, info.m_Pattern, isRangeAttack, target, in_msg, in_Percent, in_Percent2);
	return ApplySkillAttack(originalSKID, property, info.m_Pattern, isRangeAttack, target, info.m_pInfo, damage, in_msg);
}

// OFFSET: 0x00457D54
// FUNCTION: fn_02683
int CPC::GetSkillAttackDamage(int& in_Property, int in_Pattern, int in_isRangeAttack, CCharacter* in_cpTarget,
	SKILLATTACK_MSG* in_msg, int in_Percent, int in_Percent2)
{
	CPCFormula_SkillAttackSupport formula(this);
	return formula.GetSkillAttackDamage(in_cpTarget, in_Percent, in_Percent2, in_Property, in_Pattern, in_isRangeAttack, in_msg);
}

// OFFSET: 0x00457D80
// FUNCTION: fn_02684
int CPC::ApplySkillAttack(int in_OriginalSKID, int in_Property, int in_Pattern, int in_isRangeAttack, CCharacter* in_cpTarget,
	CSkillTypeInfo* in_pInfo, int in_Damage, SKILLATTACK_MSG* in_msg)
{
	CPCFormula_SkillAttackSupport formula(this);
	// The program runs the common helpers on the same object (both classes are the actor and the player)
	CPCFormula_CommonSupport& common = *reinterpret_cast<CPCFormula_CommonSupport*>(&formula);
	LEFTDAMAGE leftDamage = 0;
	bool targetChanged = false;
	if (in_Damage != -30000)
	{
		if (in_pInfo != NULL)
		{
			if (in_Pattern == 1)
				common.ProcessAtkerEffectByAttack(in_cpTarget, in_Damage, in_isRangeAttack, true);
			else if (in_Pattern == 2)
				m_pcBattle.ModifyDamage_MATK(in_cpTarget, in_Damage);
		}
		if (in_Damage > 0)
		{
			CCharacter* const oldTarget = in_cpTarget;
			in_cpTarget = formula.ModifyAttackDamage(in_cpTarget, in_Damage, in_isRangeAttack, in_msg->SKID, in_msg->skLevel, true,
				in_Pattern, in_Property);
			if (oldTarget != in_cpTarget)
				targetChanged = true;
		}
		common.Check_MonsterType(in_cpTarget, in_Damage, leftDamage, in_msg->SKID, true);
		formula.Check_IMITATIONSKILL(in_cpTarget, in_OriginalSKID, in_msg->skLevel);
		common.Check_MAPPROPERTY(in_cpTarget, in_Damage, leftDamage, in_isRangeAttack, in_msg->SKID, true);
		formula.Check_ALL_LIGHTGUARD_Skill(in_cpTarget, in_Damage, in_msg->SKID);
	}

	PACKET_ZC_NOTIFY_SKILL2 packet = {};
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.startTime = timeGetTime();
	packet.AID = in_msg->srcAID != 0 ? in_msg->srcAID : m_characterInfo.accountID;
	packet.targetID = in_msg->targetAID;
	packet.SKID = in_msg->SKID;
	packet.action = in_msg->actionType;
	packet.level = in_msg->m_SKLevel;
	packet.count = in_msg->m_HitCount;
	if (packet.count > 1)
	{
		// a monster that takes 1 from every hit takes it for each count (0x457ef6)
		if (in_msg->m_Flag != 0 && !(in_cpTarget->GetType() == NPC_MOB_TYPE
			&& static_cast<CNPC*>(in_cpTarget)->IsMustDamageOne(in_isRangeAttack, in_Pattern) == true))
			in_Damage /= packet.count;
		in_Damage *= packet.count;
		packet.action = ACTION_ATTACK_MULTIPLE;
	}
	if (!in_cpTarget->IsDamageMotionPossible())
	{
		if (packet.action != ACTION_SPLASH)
			packet.action = packet.action != ACTION_ATTACK_MULTIPLE ? 4 : 9;
		else
			packet.action = 14;
	}

	if (in_Damage > 0)
	{
		if (in_Pattern == 1)
			DrainDamage(in_Damage);
		bool reflected = false;
		formula.TargetReflectSkillDamage(in_cpTarget, in_Damage, in_msg, in_pInfo, in_isRangeAttack, in_Pattern, reflected, in_Property);
		if (reflected == true)
			return 0;
		if (formula.Check_KAITE(in_cpTarget, in_Damage, &packet, in_pInfo, in_Pattern) == true)
			return 0;
	}

	if (in_Damage < 0 && in_Damage != -30000)
		packet.damage = 0;
	else
		packet.damage = in_Damage;
	if (packet.damage >= 0 || packet.damage == -30000)
	{
		packet.attackMT = GetAttackMotionTime();
		int attackedMT = 0;
		in_cpTarget->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
		packet.attackedMT = attackedMT;
		if (in_cpTarget->GetType() == PC_TYPE && (in_cpTarget->GetEffective(EFST_ILLUSION, 0) != 0 || in_cpTarget->GetEffective(EFST_PYREXIA, 0) != 0))
			packet.damage = GetServerRandom(10000, 32000);
		if (packet.SKID == SKID_PA_GOSPEL)
		{
			NotifyAttackAction(this, in_cpTarget, in_cpTarget, packet.damage, 0);
			in_cpTarget->OnShowEffect(0xf5);
		}
		else
		{
			if (in_msg->bSilenceSkill)
				packet.level = -2;
			CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		}
		if (targetChanged)
		{
			packet.level = -1;
			packet.SKID = 0;
			packet.attackMT = 0;
			packet.AID = in_cpTarget->GetAccountID();
			packet.targetID = in_cpTarget->GetAccountID();
			CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		}
		packet.damage = in_Damage;
	}
	if (packet.damage > 0)
	{
		switch (in_msg->SKID)
		{
		case SKID_MB_B_GAIN:
			NotifyRecoveryValue2(VAR_HP, (in_msg->skLevel + 3) * packet.damage * 30 / 100, GetMaxHP());
			break;
		case SKID_WL_EARTHSTRAIN:
			ActivateStripSkill(this, in_cpTarget, in_msg->skLevel);
			break;
		}
		formula.InsertSkillAttackCommandQueue(in_cpTarget, in_msg, packet.damage, in_Pattern, in_Property, in_isRangeAttack);
		m_pcBattle.CheckSkillHandicap(in_msg->SKID, in_cpTarget, 1);
		return 1;
	}
	return 0;
}

// OFFSET: 0x00458192
// FUNCTION: fn_02685
SKILLATTACK_INFO CPC::GetSkillAttackInfo(CCharacter* in_cpTarget, SKILLATTACK_MSG* in_msg)
{
	CPCFormula_SkillAttackSupport formula(this);
	if (SKID_WZ_FROSTNOVA == in_msg->SKID)
		in_msg->SKID = SKID_MG_FROSTDIVER;
	CSkillTypeInfo* const info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_msg->SKID);
	if (in_msg->actionType != ACTION_SPLASH)
		m_pcClientUpdater.StopMove();
	if (CPCFormula_SkillAttackSupport::IsEnableSkillAttack(this, in_cpTarget, in_msg) == false)
		return SKILLATTACK_INFO(info, false, 0, PROPERTY_NOTHING, false);

	const int property = in_msg->Property < 0 ? formula.GetSkillAttackProperty(in_msg, info) : in_msg->Property;
	const int pattern = formula.GetSkillAttackPattern(in_msg, info);
	const int isRangeAttack = info != NULL ? ExceptionRangeAttack(info->GetAttackRange(in_msg->m_SKLevel) >= 4, in_msg->SKID, this, in_cpTarget) : 0;
	return SKILLATTACK_INFO(info, isRangeAttack == 1, pattern, property, true);
}

// OFFSET: 0x00579563
// FUNCTION: fn_07916
void CPC::ModifyDamage_ATKED(CCharacter* in_cpAtkChar, int& io_damage, int in_isRangeAttack, int in_type,
	int in_property, int in_SKID, int in_par)
{
	CPCFormula_CommonSupport formula(this);
	formula.ProcessTargetEffectByAttacked(in_cpAtkChar, io_damage, in_isRangeAttack, in_type, in_SKID, in_property);
}

// OFFSET: 0x00579435
// FUNCTION: fn_07915
short CPC::ModifyDamage(CCharacter* attacker, int& damage, int isRangeAttack, int type, unsigned long& aid,
	unsigned short skill, short level)
{
	CPCFormula_CommonSupport formula(this);
	if (attacker == NULL || damage <= 0)
		return 0;
	if (skill == SKID_NPC_SELFDESTRUCTION && level == 2)
		return 0;
	if (formula.Check_First(attacker, damage) == true)
		return 0;
	if (formula.Check_MAGICROD(attacker, damage, skill, level) == true)
		return 0;
	if (formula.Check_TAEKWONCLASS_DODGE(attacker, damage, isRangeAttack) == true)
		return 0;
	if (formula.Check_TargetDamageToZero(attacker, damage, type, skill, isRangeAttack) == true)
		return 1;
	if (formula.Check_DIMENSION(damage) == true)
		return 0;
	if (GetEffective(EFST_STEELBODY, 0) != 0)
		damage /= 10;
	formula.Check_TargetModifyDamage(attacker, damage, isRangeAttack, type, skill);
	if (formula.Check_DEVOTION(attacker, damage, isRangeAttack, type, aid, skill))
		return 0;
	if (formula.Check_SHADOWFORM(attacker, damage, isRangeAttack, type, aid, skill))
		return 0;
	formula.Check_WATER_SCREEN(attacker, damage, isRangeAttack, type, aid, skill);
	return 0;
}

// OFFSET: 0x0057958C
// FUNCTION: fn_07917
void CPC::NotifyParameter(unsigned long in_VarID, __int64 in_Count)
{
	switch (in_VarID)
	{
	case VAR_MONEY:  // money
		m_pcClientUpdater.NotifyLongParameter(VAR_MONEY, m_characterInfo.money);
		return;
	case VAR_WEIGHT:  // weight
		m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, GetBodyMaxItemWeight());
		m_pcClientUpdater.NotifyParameter(VAR_WEIGHT, GetBodyItemWeight());
		return;
	case VAR_ITEMDEFPOWER:
		m_pcClientUpdater.NotifyParameter(VAR_PLUSDEFPOWER, m_pcproperty->m_propertys.notifyItemDef);
		return;
	case VAR_MDEFPOWER:
		m_pcClientUpdater.NotifyParameter(VAR_PLUSMDEFPOWER, m_pcproperty->m_propertys.notifyItemMDef);
		return;
	case VAR_CRITICALSUCCESSVALUE:
		m_pcClientUpdater.NotifyParameter(VAR_CRITICALSUCCESSVALUE, GetCriticalSuccessValue());
		return;
	case VAR_ASPD:
		m_pcClientUpdater.NotifyParameter(VAR_ASPD, m_pcproperty->m_propertys.attackMotionTime);
		return;
	case VAR_STATUSDEFPOWER:
		m_pcClientUpdater.NotifyParameter(VAR_ITEMDEFPOWER, m_pcproperty->m_propertys.statusDef);
		return;
	case VAR_MAGICSTATUSDEFPOWER:
		m_pcClientUpdater.NotifyParameter(VAR_MDEFPOWER, m_pcproperty->m_propertys.statusMDef);
		return;
	case VAR_STATUSATTACKPOWER:
		m_pcClientUpdater.NotifyParameter(VAR_ATTPOWER, GetStatusAttPower());
		return;
	case VAR_BASICAVOIDANCE:
		m_pcClientUpdater.NotifyParameter(VAR_AVOIDSUCCESSVALUE, GetAvoidableSucPerOnClient());
		return;
	case VAR_BASICHIT:
		m_pcClientUpdater.NotifyParameter(VAR_HITSUCCESSVALUE, GetAttSucPercentOnClient());
		return;
	case VAR_UNKNOWN_01:
		m_pcClientUpdater.NotifyParameter(VAR_REFININGPOWER, m_pcproperty->m_propertys.notifyItemPower);
		return;
	case VAR_UNKNOWN_03:
		m_pcClientUpdater.NotifyParameter(VAR_MIN_MATTPOWER, m_pcproperty->m_propertys.statusMagicPower);
		return;
	case VAR_UNKNOWN_05:
		m_pcClientUpdater.NotifyParameter(VAR_MAX_MATTPOWER, m_pcproperty->m_propertys.notifyItemMPower);
		return;
	default:
		m_pcClientUpdater.NotifyParameter((unsigned short)in_VarID, in_Count);
		return;
	}
}
