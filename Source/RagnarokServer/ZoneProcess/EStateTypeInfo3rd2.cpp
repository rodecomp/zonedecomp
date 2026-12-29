// EStateTypeInfo3rd2.obj: the third jobs' (second class) effect states (base build PDB): the Sorcerer's Striking, the
// Genetic's Cold/Warmer, carts, traps, Blood Sucker, Spore Explosion, Demonic Fire and Fire Expansion, the Shadow
// Chaser's Shadow Form/Reproduce, the Royal Guard's Reflect Damage/Force of Vanguard, the macro states and the
// DEF/MDEF setters. Timed effects are tasks in the actor's scheduler (anonymous namespace, identities in
// ActorSchedulerIdentity).
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "../../common/packet.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "EStateTypeInfo3rd2.h"
#include "EStateTypeInfoStates.h"
#include <mmsystem.h>
#include <stdlib.h>
#include <algorithm>
#include <new>
#include <vector>
#include "Actor.h"
#include "ActorScheduler.h"
#include "NPC.h"
#include "Skill.h"
#include "CharacterMgr.h"
#include "CInstantVar.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_SO_STRIKING.h"
#include "CSKCastingApplyObjMgr.h"
#include "SKcastingTMvar.h"
#include "CPCFriendClass.h"
#include "PCProperty.h"
#include "SKILLATTACK_MSG.h"
#include "ZoneEnums.h"

// effect state, parameter (VAR) and skill IDs are the base build's numbers (ZoneEnums.h lacks most of these names)

class CMapRes;

// free functions without source (their units: ZoneProcessStuff.cpp, CharacterMgr.cpp's packet helpers, SkillStuff.cpp)
void AKAITSUKIOperation(CCharacter* in_cpCharacter, __int64 in_Amount, int in_SKID, int in_Flag);
void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_GID, unsigned long in_targetGID,
	unsigned long in_startTime, int in_attackMT, int in_attackedMT, int in_damage, short in_count, unsigned char in_action,
	int in_leftDamage);
namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}

// CPC's members not declared in PC.h yet: the critical bonus (+0x930), the property recalculator (+0x2170)
// EFFECTIVE_INFO: the end time, then three values

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
class Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const = 0;
};
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_MSG_STATE_CHANGE2
{
	short PacketType;
	unsigned short index;
	unsigned long AID;
	bool state;
	unsigned long RemainMS;
	int val[3];
};
#pragma pack(pop)

class CTask_STRIKING : public ActorScheduler::CTask
{
public:
	const int m_LoopTime;
	int m_SPValue;
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_SPValue);
		int sp;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp == 0)
		{
			in_cpActor->UpdateEffectiveTime(445, 0);
			return true;
		}
		m_Time += m_LoopTime;
		return false;
	}
	CTask_STRIKING(const int in_SPValue) : CTask(43, timeGetTime()), m_LoopTime(1000)
	{
		m_Time = timeGetTime() + 1000;
		m_SPValue = in_SPValue;
	}
	virtual ~CTask_STRIKING() {}
};

class CTask_COLD : public ActorScheduler::CTask
{
public:
	const int m_LoopTime;
	// OFFSET: 0x005AD53E
	// FUNCTION: fn_09449
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		in_cpActor->UpdateParameterValue(VAR_HP, maxHP * -2 / 100);
		in_cpActor->UpdateParameterValue(VAR_SP, maxSP / -100);
		int hp;
		int sp;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (hp != 0 && sp != 0)
		{
			m_Time += m_LoopTime;
			return false;
		}
		in_cpActor->UpdateEffectiveTime(437, 0);
		return true;
	}
	CTask_COLD() : CTask(6, timeGetTime()), m_LoopTime(1000)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_COLD() {}
};

class CTask_WARMER : public ActorScheduler::CTask
{
public:
	const float m_Percent;
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		const int amount = (int)(m_Percent / 100.0 * maxHP);
		if (in_cpActor->GetEffective(EFST_AKAITSUKI, 0))
			AKAITSUKIOperation(in_cpActor, amount, SKID_SO_WARMER, 1);
		else
			in_cpActor->UpdateParameterValue(VAR_HP, amount);
		m_Time += 3000;
		return false;
	}
	CTask_WARMER(const float in_Percent) : CTask(18, timeGetTime()), m_Percent(in_Percent)
	{
		m_Time = timeGetTime() + 3000;
	}
};

class CTask_SHADOWFORM : public ActorScheduler::CTask
{
public:
	const int m_ReduceSPamount;
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_ReduceSPamount);
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp <= 0)
		{
			in_cpActor->UpdateEffectiveTime(394, 0);
			return true;
		}
		int targetAID = in_cpActor->GetEffective(EFST_SHADOWFORM, 1);
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(targetAID, PC_TYPE);
		if (target == NULL || !target->IsMyArea(in_cpActor, 11))
		{
			in_cpActor->UpdateEffectiveTime(394, 0);
			return true;
		}
		m_Time += 1000;
		return false;
	}
	CTask_SHADOWFORM(const int in_ReduceSPamount) : CTask(20, timeGetTime()), m_ReduceSPamount(in_ReduceSPamount)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_SHADOWFORM() {}
};

class CTask_SC_REPRODUCE : public ActorScheduler::CTask
{
public:
	const int m_ReduceSPamount;
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_ReduceSPamount);
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp <= 0)
		{
			in_cpActor->UpdateEffectiveTime(385, 0);
			return true;
		}
		m_Time += 1000;
		return false;
	}
	CTask_SC_REPRODUCE(const int in_ReduceSPamount) : CTask(22, timeGetTime()), m_ReduceSPamount(in_ReduceSPamount)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_SC_REPRODUCE() {}
};

class CTask_GN_THORNS_TRAP : public ActorScheduler::CTask
{
public:
	const unsigned long m_SkillAID;
	int m_Damage;
	const unsigned long m_SpellPlayerAID;
	// OFFSET: 0x005ADA70
	// FUNCTION: fn_09456
	virtual bool operator()(CActor* in_cpActor)
	{
		if (CCharacterMgr::GetObj()->FindCharacter(m_SkillAID, 3) == NULL)
		{
			in_cpActor->UpdateEffectiveTime(463, 0);
			return true;
		}
		CCharacter* spellPlayer = CCharacterMgr::GetObj()->FindCharacter(m_SpellPlayerAID, PC_TYPE);
		if (spellPlayer != NULL && spellPlayer->GetMapRes() == in_cpActor->GetMapRes())
		{
			const unsigned long now = timeGetTime();
			int attackMT;
			int attackedMT;
			in_cpActor->GetParameterValue(VAR_ATTACKMT, attackMT);
			in_cpActor->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
			if (in_cpActor->GetType() == NPC_MOB_TYPE && ((CNPC*)in_cpActor)->IsMustDamageOne(0, 2))
				m_Damage = 1;
			SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), now, attackMT,
				attackedMT, m_Damage, 1, 0, 0);
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = attackMT + now;
			command.sender = m_SpellPlayerAID;
			command.par1 = m_Damage;
			command.par2 = 1;
			in_cpActor->InsertCommand(&command);
		}
		m_Time += 1000;
		return false;
	}
	// OFFSET: 0x005AD4DF
	// FUNCTION: fn_09448
	CTask_GN_THORNS_TRAP(const unsigned long in_SkillAID, const unsigned long in_SpellPlayerAID, const int in_Damage)
		: CTask(23, timeGetTime()), m_SkillAID(in_SkillAID), m_Damage(in_Damage), m_SpellPlayerAID(in_SpellPlayerAID)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_GN_THORNS_TRAP() {}
};

class CTask_GN_BLOOD_SUCKER : public ActorScheduler::CTask
{
public:
	const int m_Damage;
	const int m_HPSuckerPercent;
	const unsigned long m_SpellPlayerAID;
	// OFFSET: 0x005AD6B8
	// FUNCTION: fn_09452
	virtual bool operator()(CActor* in_cpActor)
	{
		CPC* spellPlayer = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_SpellPlayerAID, PC_TYPE);
		if (spellPlayer != NULL && !spellPlayer->IsDeadState() && spellPlayer->GetMapRes() == in_cpActor->GetMapRes())
		{
			int playerX = 0;
			int playerY = 0;
			spellPlayer->GetParameterValue(VAR_CURXPOS, playerX);
			spellPlayer->GetParameterValue(VAR_CURYPOS, playerY);
			int targetX = 0;
			int targetY = 0;
			in_cpActor->GetParameterValue(VAR_CURXPOS, targetX);
			in_cpActor->GetParameterValue(VAR_CURYPOS, targetY);
			if (abs(targetX - playerX) > 12 || targetY - playerY > 12)
			{
				in_cpActor->UpdateEffectiveTime(464, 0);
				return true;
			}
			const unsigned long now = timeGetTime();
			int attackMT;
			int attackedMT;
			in_cpActor->GetParameterValue(VAR_ATTACKMT, attackMT);
			in_cpActor->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
			CActorFormula_CommonSupport support(spellPlayer);
			const int base = m_Damage;
			int damage = (int)(support.GetFinalDamageATKPercent_AfterApplyTargetMDEF(in_cpActor, SKID_GN_BLOOD_SUCKER) * base / 100.0);
			if (in_cpActor->GetType() != PC_TYPE && ((CNPC*)in_cpActor)->IsMustDamageOne(0, 0))
				damage = 1;
			SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), now,
				attackMT, attackedMT, damage, 1, 0, 0);
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = attackMT + now;
			command.sender = m_SpellPlayerAID;
			command.par1 = damage;
			command.par2 = 1;
			in_cpActor->InsertCommand(&command);
			const int heal = (int)(m_HPSuckerPercent / 100.0 * damage);
			if (heal >= 0)
				spellPlayer->UpdateParameterValue(VAR_HP, heal);
			m_Time += 1000;
			return false;
		}
		in_cpActor->UpdateEffectiveTime(464, 0);
		return true;
	}
	// OFFSET: 0x005AD480
	// FUNCTION: fn_09447
	CTask_GN_BLOOD_SUCKER(const unsigned long in_SpellPlayerAID, const int in_Damage, const int in_HPSuckerPercent)
		: CTask(24, timeGetTime()), m_Damage(in_Damage), m_HPSuckerPercent(in_HPSuckerPercent),
		  m_SpellPlayerAID(in_SpellPlayerAID)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_GN_BLOOD_SUCKER() {}
};

class SPORE_EXPLOSIONoperation : public SkillStuff::Operation_BT
{
public:
	CCharacter* const m_cpSpellPlayer;
	CActor* const m_cpCenter;
	const int m_SpellLevel;
	const int m_Damage;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (!in_cpActor->IsTarget(m_cpSpellPlayer, 0))
			return;
		int xPos = 0;
		int yPos = 0;
		m_cpSpellPlayer->GetParameterValue(VAR_CURXPOS, xPos);
		m_cpSpellPlayer->GetParameterValue(VAR_CURYPOS, yPos);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GN_SPORE_EXPLOSION;
		msg.m_SKLevel = (short)m_SpellLevel;
		msg.skLevel = (short)m_SpellLevel;
		msg.m_Cell1 = (short)xPos;
		msg.m_Cell2 = (short)yPos;
		msg.m_HitCount = 3;  // 0x5ade08
		msg.m_Flag = 1;
		msg.actionType = ACTION_SPLASH;
		msg.targetAID = in_cpActor->GetAccountID();
		((CActor*)m_cpSpellPlayer)->SkillAttack(&msg, m_Damage, 100, 1);
	}
	SPORE_EXPLOSIONoperation(CCharacter* in_cpSpellPlayer, CActor* in_cpCenter, const int in_SpellLevel, const int in_Damage)
		: m_cpSpellPlayer(in_cpSpellPlayer), m_cpCenter(in_cpCenter), m_SpellLevel(in_SpellLevel), m_Damage(in_Damage)
	{
	}
};

class CTask_GN_DEMONIC_FIRE : public ActorScheduler::CTask
{
public:
	const int m_MATKpercent;
	const int m_BURNNINGpercent;
	const int m_BURNNINGLifeTM;
	const unsigned long m_SKAID;
	// OFFSET: 0x005AD8AB
	// FUNCTION: fn_09453
	virtual bool operator()(CActor* in_cpActor)
	{
		CSkill* skill = (CSkill*)CCharacterMgr::GetObj()->FindCharacter(m_SKAID, 3);
		if (skill == NULL)
			return true;
		CActor* creator = (CActor*)CCharacterMgr::GetObj()->FindCharacter(skill->GetCreatorAID(), PC_TYPE);
		if (creator == NULL || creator->GetMapRes() != in_cpActor->GetMapRes())
			return true;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GN_DEMONIC_FIRE;
		msg.srcAID = m_SKAID;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = 1;
		msg.skLevel = 1;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = skill->GetxPos();
		msg.m_Cell2 = skill->GetyPos();
		int percent = skill->GetInstantVar(CInstantVar::GN_DEMONIC_FIRE_MATKPERCENT_ADD);
		percent += m_MATKpercent;
		creator->SkillAttack(&msg, percent, 100, 0);
		creator->SetHandicapState(BODY_BURNNING, in_cpActor, m_BURNNINGpercent * 10, 0, m_BURNNINGLifeTM, 0, 0);
		m_Time += 2000;
		return false;
	}
	CTask_GN_DEMONIC_FIRE(const int in_MATKpercent, const int in_BURNNINGpercent, const int in_BURNNINGLifeTM,
		const unsigned long in_SKAID)
		: CTask(27, timeGetTime()), m_MATKpercent(in_MATKpercent), m_BURNNINGpercent(in_BURNNINGpercent),
		  m_BURNNINGLifeTM(in_BURNNINGLifeTM), m_SKAID(in_SKAID)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_GN_DEMONIC_FIRE() {}
};

class CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT1 : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005AD9A1
	// FUNCTION: fn_09454
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() == PC_TYPE)
			((CPC*)in_cpActor)->OnEmotion(ET_CRY);
		else if (in_cpActor->GetType() == NPC_MOB_TYPE)
			((CNPC*)in_cpActor)->OnEmotion(ET_CRY);
		m_Time += 3000;
		return false;
	}
	CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT1() : CTask(88, timeGetTime())
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT1() {}
};

class CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT2 : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005AD9E3
	// FUNCTION: fn_09455
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() == NPC_MOB_TYPE && ((CNPC*)in_cpActor)->IsMustDamageOne(0, 0))
		{
			in_cpActor->UpdateParameterValue(VAR_HP, -1);
			m_Time += 2000;
			return false;
		}
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->UpdateParameterValue(VAR_HP, (__int64)-(maxHP * 5 / 100.0));
		m_Time += 2000;
		return false;
	}
	CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT2() : CTask(89, timeGetTime())
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT2() {}
};

class CTask_LG_REFLECTDAMAGE : public ActorScheduler::CTask
{
public:
	const int m_LoopTime;
	int m_ReduceSPValue;
	// OFFSET: 0x005ADB93
	// FUNCTION: fn_09457
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_ReduceSPValue);
		int sp;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp == 0)
		{
			in_cpActor->UpdateEffectiveTime(390, 0);
			return true;
		}
		m_Time += m_LoopTime;
		return false;
	}
	CTask_LG_REFLECTDAMAGE(const int in_ReduceSPValue) : CTask(36, timeGetTime()), m_LoopTime(10000)
	{
		m_Time = timeGetTime() + 10000;
		m_ReduceSPValue = in_ReduceSPValue;
	}
	virtual ~CTask_LG_REFLECTDAMAGE() {}
};

class CTask_FORCEOFVANGUARD : public ActorScheduler::CTask
{
public:
	const int m_LoopTime;
	int m_ReduceSPValue;
	// OFFSET: 0x005AD5E3
	// FUNCTION: fn_09450
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_ReduceSPValue);
		int sp;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp == 0)
		{
			in_cpActor->UpdateEffectiveTime(391, 0);
			return true;
		}
		m_Time += m_LoopTime;
		return false;
	}
	CTask_FORCEOFVANGUARD(const int in_ReduceSPValue) : CTask(37, timeGetTime()), m_LoopTime(10000)
	{
		m_Time = timeGetTime() + 10000;
		m_ReduceSPValue = in_ReduceSPValue;
	}
	virtual ~CTask_FORCEOFVANGUARD() {}
};

class CTask_MACRO_PLAY : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		unsigned long PlayStartTM = in_cpActor->GetEffective(EFST_MACRO_PLAY, 0);
		unsigned long PermitTM = in_cpActor->GetEffective(EFST_MACRO_PERMIT, 0);
		if (PlayStartTM == 0 || PermitTM == 0)
		{
			in_cpActor->UpdateEffectiveTime(631, 0);
			return true;
		}
		if (PermitTM <= timeGetTime() - PlayStartTM)
		{
			in_cpActor->UpdateEffectiveTime(631, 0);
			return true;
		}
		m_Time += 1000;
		return false;
	}
	CTask_MACRO_PLAY() : CTask(85, timeGetTime())
	{
	}
	virtual ~CTask_MACRO_PLAY() {}
};
}

// ---- the Sorcerer's Striking: SP every second, a critical bonus

// OFFSET: 0x005AED16
// FUNCTION: fn_09516
bool ESTATE_STRIKING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_STRIKING, 0);
	return true;
}

// OFFSET: 0x005AFA5B
// FUNCTION: fn_09540
void ESTATE_STRIKING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_SO_STRIKING* cpSK_SO_STRIKING = (SK_SO_STRIKING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_STRIKING);
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	const int SPValue = cpSK_SO_STRIKING->GetReduceSPValue(in_Val2);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_STRIKING(SPValue)));
	const int CRIpercent = cpSK_SO_STRIKING->GetPlusCRIpercent(in_Val2);
	in_cpActor->UpdateParameterValue(VAR_UNKNOWN_01, 0);
	(static_cast<CPC*>(in_cpActor)->m_characterInfo.criPercent) += CRIpercent;
	in_cpActor->UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
}

// OFFSET: 0x005AE928
// FUNCTION: fn_09502
void ESTATE_STRIKING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_SO_STRIKING* cpSK_SO_STRIKING = (SK_SO_STRIKING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_STRIKING);
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->DeleteSchedule(43);
	const int CRIpercent = cpSK_SO_STRIKING->GetPlusCRIpercent(in_Val2);
	in_cpActor->UpdateParameterValue(VAR_UNKNOWN_01, 0);
	(static_cast<CPC*>(in_cpActor)->m_characterInfo.criPercent) -= CRIpercent;
	in_cpActor->UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
}

// ---- the Genetic's Cold (frozen: HP and SP drain) and Warmer (heals)

// OFFSET: 0x005AEA9D
// FUNCTION: fn_09506
bool ESTATE_COLD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_COLD, 0) != 0)
		return false;
	if (in_cpActor->GetEffective(EFST_REFRESH, 0) != 0)
		return false;
	if (in_cpActor->GetEffective(EFST_WARMER, 0) != 0)
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	int mode;
	in_cpActor->GetParameterValue(VAR_CLASS, mode);
	if (mode == 1)
		return false;
	return true;
}

// OFFSET: 0x005AEE13
// FUNCTION: fn_09519
void ESTATE_COLD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_COLD));
}

// OFFSET: 0x005AE410
// FUNCTION: fn_09481
void ESTATE_COLD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->DeleteSchedule(6);
}

// OFFSET: 0x005AFC27
// FUNCTION: fn_09542
void ESTATE_WARMER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	float recovery = (float)in_Val1;
	float percent = recovery;
	if (in_cpActor->GetEffective(EFST_HEATER_OPTION, 0))
		percent = recovery * 3.0f;
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_WARMER(percent)));
}

// OFFSET: 0x005AEA0E
// FUNCTION: fn_09504
void ESTATE_WARMER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(18);
}

// ---- the Genetic's cart

// OFFSET: 0x005AF4CF
// FUNCTION: fn_09529
void ESTATE_GN_REMODELING_CART::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE && ((CPC*)in_cpActor)->m_isValid)
		((CPC*)in_cpActor)->m_pcitemInventoryMgr.NotifyCartItemCountInfo();
}

// OFFSET: 0x005AE6A5
// FUNCTION: fn_09490
void ESTATE_GN_REMODELING_CART::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE && ((CPC*)in_cpActor)->m_isValid)
		((CPC*)in_cpActor)->m_pcitemInventoryMgr.NotifyCartItemCountInfo();
}

// OFFSET: 0x005AF49D
// FUNCTION: fn_09528
void ESTATE_GN_CARTBOOST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_DEC_AGI, 0);
	in_cpActor->ResetStatusAmount(SKID_AL_DECAGI, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// ---- the Shadow Chaser's Shadow Form and Reproduce

// OFFSET: 0x005AECB1
// FUNCTION: fn_09514
bool ESTATE_SHADOWFORM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_SHADOWFORM, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005AF9A9
// FUNCTION: fn_09539
void ESTATE_SHADOWFORM::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_ItemUseBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SHADOWFORM(lcVal0(in_Val1).GetReduceSPAmount())));
}

// OFFSET: 0x005AE85A
// FUNCTION: fn_09500
void ESTATE_SHADOWFORM::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_ItemUseBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->DeleteSchedule(20);
}

// OFFSET: 0x005AF874
// FUNCTION: fn_09536
void ESTATE_REPRODUCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SC_REPRODUCE(in_Val2)));
}

// OFFSET: 0x005AE7B7
// FUNCTION: fn_09497
void ESTATE_REPRODUCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(22);
}

// ---- the Genetic's traps and plants

// OFFSET: 0x005AED31
// FUNCTION: fn_09517
bool ESTATE_THORNS_TRAP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) == 0)
	{
		int job = -1;
		in_cpActor->GetParameterValue(VAR_JOB, job);
		if (job >= 0 && job != JT_EMPELIUM)
			return true;
	}
	return false;
}

// OFFSET: 0x005AFBB0
// FUNCTION: fn_09541
void ESTATE_THORNS_TRAP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new(std::nothrow) CTask_GN_THORNS_TRAP(in_Val1, in_Val2, in_Val3)));
}

// OFFSET: 0x005AE9DC
// FUNCTION: fn_09503
void ESTATE_THORNS_TRAP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->DeleteSchedule(23);
	CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_Val1, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005AEA1F
// FUNCTION: fn_09505
bool ESTATE_BLOOD_SUCKER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	CPC* spellPlayer = (CPC*)CCharacterMgr::GetObj()->FindCharacter(io_Val1, PC_TYPE);
	if (spellPlayer == NULL || spellPlayer->GetInstantVar(CInstantVar::GN_BLOOD_SUCKER_CNT) > 3
		|| spellPlayer->IsDeadState())
		return false;
	int job = -1;
	in_cpActor->GetParameterValue(VAR_JOB, job);
	if (job < 0 || job == JT_EMPELIUM)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005AED76
// FUNCTION: fn_09518
void ESTATE_BLOOD_SUCKER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacter* spellPlayer = CCharacterMgr::GetObj()->FindCharacter(in_Val1, PC_TYPE);
	if (spellPlayer != NULL)
		spellPlayer->SetInstantVar(CInstantVar::GN_BLOOD_SUCKER_CNT,
			spellPlayer->GetInstantVar(CInstantVar::GN_BLOOD_SUCKER_CNT) + 1);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new(std::nothrow) CTask_GN_BLOOD_SUCKER(in_Val1, in_Val2, in_Val3)));
}

// OFFSET: 0x005AE3CD
// FUNCTION: fn_09480
void ESTATE_BLOOD_SUCKER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(24);
	CCharacter* spellPlayer = CCharacterMgr::GetObj()->FindCharacter(in_Val1, PC_TYPE);
	if (spellPlayer != NULL)
		spellPlayer->SetInstantVar(CInstantVar::GN_BLOOD_SUCKER_CNT,
			spellPlayer->GetInstantVar(CInstantVar::GN_BLOOD_SUCKER_CNT) - 1);
}

// OFFSET: 0x005AECD0
// FUNCTION: fn_09515
bool ESTATE_SPORE_EXPLOSION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	CPC* spellPlayer = (CPC*)CCharacterMgr::GetObj()->FindCharacter(io_Val2, PC_TYPE);
	if (spellPlayer == NULL || spellPlayer->IsDeadState())
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005AE883
// FUNCTION: fn_09501
void ESTATE_SPORE_EXPLOSION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacter* spellPlayer = CCharacterMgr::GetObj()->FindCharacter(in_Val2, PC_TYPE);
	if (spellPlayer == NULL)
		return;
	int xPos = 0;
	int yPos = 0;
	in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(spellPlayer->GetMapRes(), xPos, yPos, (in_Val3 >> 16) & 0xFFFF),
		SPORE_EXPLOSIONoperation(spellPlayer, in_cpActor, in_Val1, in_Val3 & 0xFFFF));
}

// OFFSET: 0x005AEF27
// FUNCTION: fn_09522
void ESTATE_DEMONIC_FIRE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int high = (in_Val3 >> 16) & 0xFFFF;
	const int low = in_Val3 & 0xFFFF;
	const int interval = in_Val1 * 8000;
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_GN_DEMONIC_FIRE(
		low, high, interval, in_Val2)));
}

// OFFSET: 0x005AE4CE
// FUNCTION: fn_09484
void ESTATE_DEMONIC_FIRE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(27);
}

// OFFSET: 0x005AEFE5
// FUNCTION: fn_09523
void ESTATE_FIRE_EXPANSION_SMOKE_POWDER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2,
	int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_GN_FIRE_EXPANSION_SMOKE_POWDER, VAR_BASICAVOIDANCE, 9999, 20);
}

// OFFSET: 0x005AE4DF
// FUNCTION: fn_09485
void ESTATE_FIRE_EXPANSION_SMOKE_POWDER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_GN_FIRE_EXPANSION_SMOKE_POWDER, 0);
}

// OFFSET: 0x005AF008
// FUNCTION: fn_09524
void ESTATE_FIRE_EXPANSION_TEAR_GAS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->UpdateParameterValue(VAR_BASICHIT, 0);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new(std::nothrow) CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT1));
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new(std::nothrow) CTask_GN_FIRE_EXPANSION_TEAR_GAS_EFFECT2));
}

// OFFSET: 0x005AE4F5
// FUNCTION: fn_09486
void ESTATE_FIRE_EXPANSION_TEAR_GAS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->UpdateParameterValue(VAR_BASICHIT, 0);
	in_cpActor->DeleteSchedule(88);
	in_cpActor->DeleteSchedule(89);
}

// OFFSET: 0x005AEB84
// FUNCTION: fn_09509
bool ESTATE_MANDRAGORA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0) != 0)
		return false;
	if (in_cpActor->GetEffective(EFST_KINGS_GRACE, 0) != 0)  // ASB6 0x55e6b2
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005AF5EE
// FUNCTION: fn_09533
void ESTATE_MANDRAGORA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_GN_MANDRAGORA, VAR_INT, 9999, -in_Val2);
	int maxSP = 0;
	in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
	in_cpActor->UpdateParameterValue(VAR_SP, (__int64)-(in_Val3 / 100.0 * maxSP));
	SKcastingTMvarStuff::CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new(std::nothrow) SKcastingTMvarStuff::CItem(identity,
		CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), (int)(in_Val1 * 0.5 * 1000.0)));
	in_cpActor->FixedSKcastingTMPropertyAmountAdd(item);
}

// OFFSET: 0x005AE71F
// FUNCTION: fn_09494
void ESTATE_MANDRAGORA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_GN_MANDRAGORA, 0);
	in_cpActor->FixedSKcastingTMPropertyAmountRemove(
		SKcastingTMvarStuff::CIdentity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID));
}

// ---- the Sura's Cursed Circle

#include "NPCSkillAttackAsb6.h"

// OFFSET: 0x005AE439
// FUNCTION: fn_09482
void ESTATE_CURSEDCIRCLE_ATKER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(EFST_CURSEDCIRCLE_ATKER);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(EFST_CURSEDCIRCLE_ATKER);
}

// OFFSET: 0x005AEB16
// FUNCTION: fn_09507
bool ESTATE_CURSEDCIRCLE_TARGET::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	int mode = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, mode);
	if (mode == 1)
		return false;
	return true;
}

// OFFSET: 0x005AEEF0
// FUNCTION: fn_09521
void ESTATE_CURSEDCIRCLE_TARGET::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(EFST_CURSEDCIRCLE_TARGET);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(EFST_CURSEDCIRCLE_TARGET);
	in_cpActor->m_fvarb_SkillUseBlock.Set(EFST_CURSEDCIRCLE_TARGET);
}

// OFFSET: 0x005AE464
// FUNCTION: fn_09483
void ESTATE_CURSEDCIRCLE_TARGET::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(EFST_CURSEDCIRCLE_TARGET);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(EFST_CURSEDCIRCLE_TARGET);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(EFST_CURSEDCIRCLE_TARGET);
	CActor* attacker = (CActor*)CCharacterMgr::GetObj()->FindCharacter(in_Val1, 4);
	if (attacker != NULL && attacker->IsActor())
		attacker->InsertRemoveEffectTarget(EFST_CURSEDCIRCLE_TARGET, in_cpActor->GetAccountID());  // 0x5ae464
}

// ---- the Royal Guard's Reflect Damage and Force of Vanguard: SP every ten seconds

// OFFSET: 0x005AF512
// FUNCTION: fn_09531
void ESTATE_LG_REFLECTDAMAGE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_REFLECTSHIELD, 0);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new(std::nothrow) CTask_LG_REFLECTDAMAGE(in_Val2)));
	in_cpActor->SetInstantVar((CInstantVar::enumVAR)73, 0);
}

// OFFSET: 0x005AE6E8
// FUNCTION: fn_09492
void ESTATE_LG_REFLECTDAMAGE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(36);
}

// OFFSET: 0x005AF140
// FUNCTION: fn_09526
void ESTATE_FORCEOFVANGUARD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int level = (in_Val2 >> 16) & 0xFFFF;
	const int SPValue = in_Val2 & 0xFFFF;
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, level * 3);
	if (in_cpActor->GetType() == PC_TYPE)
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(2313, in_Time, level * 2);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new(std::nothrow) CTask_FORCEOFVANGUARD(SPValue)));
}

// OFFSET: 0x005AE54E
// FUNCTION: fn_09488
void ESTATE_FORCEOFVANGUARD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, ((in_Val2 >> 16) & 0xFFFF) * -3);
	if (in_cpActor->GetType() == PC_TYPE)
		((CPC*)in_cpActor)->m_pcBattle.ResetDEFPercentInfo(2313);
	in_cpActor->DeleteSchedule(37);
}

// ---- the macro (auto play) states

// OFFSET: 0x005AF5D3
// FUNCTION: fn_09532
void ESTATE_MACRO::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetInstantVar((CInstantVar::enumVAR)71, 0);
}

void ESTATE_MACRO_PERMIT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetEffective(EFST_MACRO_POSTDELAY, 86400000, 1, 0, 0, 0);
}

void ESTATE_MACRO_PLAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_MACRO_PLAY));
}

void ESTATE_MACRO_PLAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(85);
	const unsigned long elapsed = timeGetTime() - in_Val1;
	const unsigned long playTime = in_cpActor->GetEffective(EFST_MACRO_PERMIT, 0);
	if (playTime == 0)
		return;
	const int remain = elapsed < playTime ? playTime - elapsed : 0;
	if (remain <= 0)
	{
		in_cpActor->ResetEffective(EFST_MACRO_PERMIT, 0);
		return;
	}
	EFFECTIVE_INFO* info = in_cpActor->GetEffectiveInfo(630);
	if (info == NULL)
		return;
	((info)->val[0]) = remain;
	PACKET_ZC_MSG_STATE_CHANGE2 packet = { 0 };
	packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE2;
	packet.index = 630;
	packet.RemainMS = ((info)->time);
	packet.AID = in_cpActor->GetAccountID();
	packet.val[0] = ((info)->val[0]);
	packet.val[1] = ((info)->val[1]);
	packet.val[2] = ((info)->val[2]);
	packet.state = true;
	in_cpActor->Send(sizeof(packet), (char*)&packet);
}

// ---- recovery and DEF/MDEF setters

// OFFSET: 0x005AEB51
// FUNCTION: fn_09508
bool ESTATE_HANDICAPSTATE_NORECOVER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_HANDICAPSTATE_NORECOVER, 0) > 0)
		in_cpActor->ResetEffective(EFST_HANDICAPSTATE_NORECOVER, 0);
	return true;
}

// OFFSET: 0x005AF4F9
// FUNCTION: fn_09530
void ESTATE_HANDICAPSTATE_NORECOVER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CPCFriendClass::HPRecoveryProhibitionSet((CPC*)in_cpActor);
	CPCFriendClass::SPRecoveryProhibitionSet((CPC*)in_cpActor);
}

// OFFSET: 0x005AE6CF
// FUNCTION: fn_09491
void ESTATE_HANDICAPSTATE_NORECOVER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CPCFriendClass::HPRecoveryProhibitionReset((CPC*)in_cpActor);
	CPCFriendClass::SPRecoveryProhibitionReset((CPC*)in_cpActor);
}

// OFFSET: 0x005AEBD7
// FUNCTION: fn_09510
bool ESTATE_SET_NUM_DEF::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_SET_NUM_DEF, 0) > 0)
		in_cpActor->ResetEffective(EFST_SET_NUM_DEF, 0);
	return true;
}

// OFFSET: 0x005AF90B
// FUNCTION: fn_09537
void ESTATE_SET_NUM_DEF::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->m_fvarmin_SetNumDEF.Set(0, in_Val1);
	in_cpActor->m_fvarmin_SetNumItemDEF.Set(0, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
}

// OFFSET: 0x005AE7C8
// FUNCTION: fn_09498
void ESTATE_SET_NUM_DEF::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->m_fvarmin_SetNumDEF.Reset(0);
	in_cpActor->m_fvarmin_SetNumItemDEF.Reset(0);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
}

// OFFSET: 0x005AEC0A
// FUNCTION: fn_09511
bool ESTATE_SET_NUM_MDEF::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_SET_NUM_MDEF, 0) > 0)
		in_cpActor->ResetEffective(EFST_SET_NUM_MDEF, 0);
	return true;
}

// OFFSET: 0x005AF95A
// FUNCTION: fn_09538
void ESTATE_SET_NUM_MDEF::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->m_fvarmin_SetNumMDEF.Set(0, in_Val1);
	in_cpActor->m_fvarmin_SetNumItemMDEF.Set(0, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MDEFPOWER, 0);
}

// OFFSET: 0x005AE811
// FUNCTION: fn_09499
void ESTATE_SET_NUM_MDEF::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->m_fvarmin_SetNumMDEF.Reset(0);
	in_cpActor->m_fvarmin_SetNumItemMDEF.Reset(0);
	in_cpActor->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MDEFPOWER, 0);
}

// OFFSET: 0x005AEC3D
// FUNCTION: fn_09512
bool ESTATE_SET_PER_DEF::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	io_Val1 += in_cpActor->GetEffective(EFST_SET_PER_DEF, 0);
	if (io_Val1 == 0)
	{
		in_cpActor->ResetEffective(EFST_SET_PER_DEF, 0);
		return false;
	}
	return true;
}

// OFFSET: 0x005AEC77
// FUNCTION: fn_09513
bool ESTATE_SET_PER_MDEF::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	io_Val1 += in_cpActor->GetEffective(EFST_SET_PER_MDEF, 0);
	if (io_Val1 == 0)
	{
		in_cpActor->ResetEffective(EFST_SET_PER_MDEF, 0);
		return false;
	}
	return true;
}

// ICF-folded into the keeper named on each line: the base linker kept one copy, the logic is the keeper's (#304)
// OFFSET: 0x005AE6F9
// FUNCTION: fn_09493
void ESTATE_MACRO::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_MACRO_PERMIT@@
{
	in_cpActor->SetEffective(EFST_MACRO_POSTDELAY, 86400000, 1, 0, 0, 0);
}
