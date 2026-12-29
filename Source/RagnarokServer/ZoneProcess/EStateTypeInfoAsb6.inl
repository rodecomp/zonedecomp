// The functions of ASB6's own effect states (EStateTypeInfoAsb6.h), included by EStateTypeInfo.cpp. Every function was
// read from ASB6 (addresses at the functions); parameter and local names are ours.

#include "../shared/AegisChanges.h"
#include "ScriptFunc.h"
#include "Skills/SkillTypeInfoAsb6.h"

using SKcastingTMvarStuff::CIdentity;
using SKcastingTMvarStuff::IDENTITY_EFST;

namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);

// the operations over a list of actors (ASB6's RTTI: SkillStuff::Operation_BT)
class Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const = 0;
};

// FOLDED: fn_02046
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{
typedef std::tr1::shared_ptr<ActorScheduler::CTask> ASB6_TASK;

// 0x558dd3: 2000 damage every two seconds
class CTask_BURNT : public ActorScheduler::CTask
{
public:
	CTask_BURNT() : CTask(109, timeGetTime()) { m_Time = timeGetTime() + 2000; }
	virtual ~CTask_BURNT() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime();
		command.sender = in_cpActor->GetAccountID();
		command.par1 = 2000;
		command.par6 = 3;
		in_cpActor->InsertCommand(&command);
		m_Time += 2000;
		return false;
	}
};

// 0x55f188: Full Throttle takes a share of the SP every second and ends when there is not enough
class CTask_FULL_THROTTLE : public ActorScheduler::CTask
{
public:
	const int m_SPPercent;

	CTask_FULL_THROTTLE(int in_SPPercent) : CTask(103, timeGetTime()), m_SPPercent(in_SPPercent) {}
	virtual ~CTask_FULL_THROTTLE() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		int maxSP = 0;
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		const int amount = (int)(m_SPPercent * maxSP / 100.0);
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (amount > sp)
		{
			in_cpActor->UpdateEffectiveTime(EFST_FULL_THROTTLE, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(VAR_SP, -amount);
		m_Time += 1000;
		return false;
	}
};

// 0x55f56f: the player pants every two seconds
class CTask_REBOUND : public ActorScheduler::CTask
{
public:
	CTask_REBOUND() : CTask(104, timeGetTime()) {}
	virtual ~CTask_REBOUND() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() != PC_TYPE)
			return true;
		static_cast<CPC*>(in_cpActor)->OnEmotion(ET_SWEAT);
		m_Time += 2000;
		return false;
	}
};

// 0x561ec4: King's Grace heals every second
class CTask_KINGS_GRACE : public ActorScheduler::CTask
{
public:
	const int m_Amount;

	CTask_KINGS_GRACE(int in_Amount) : CTask(106, timeGetTime()), m_Amount(in_Amount) {}
	virtual ~CTask_KINGS_GRACE() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_HP, m_Amount);
		m_Time += 1000;
		return false;
	}
};

// Frigg's Song does the same
class CTask_FRIGG_SONG : public ActorScheduler::CTask
{
public:
	const int m_Amount;

	CTask_FRIGG_SONG(int in_Amount) : CTask(101, timeGetTime()), m_Amount(in_Amount) {}
	virtual ~CTask_FRIGG_SONG() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_HP, m_Amount);
		m_Time += 1000;
		return false;
	}
};

// 0x417890: the one who set the crimson marker and the party see the target on the small map
class CTask_C_MARKER : public ActorScheduler::CTask
{
public:
	const unsigned long m_CreatorAID;

	CTask_C_MARKER(unsigned long in_CreatorAID) : CTask(112, timeGetTime()), m_CreatorAID(in_CreatorAID)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_C_MARKER() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(m_CreatorAID, 0);
		if (creator == NULL)
			return true;
		CPCFriendClass::Send_ZC_C_MARKERINFO(static_cast<CPC*>(creator), in_cpActor);
		m_Time += 1000;
		return false;
	}
};

// 0x417eaf: when the slug shot's stun is over the player can't move for the rest of the time
class CTask_SLUGSHOT : public ActorScheduler::CTask
{
public:
	const int m_RestTime;

	CTask_SLUGSHOT(int in_RestTime, int in_Delay) : CTask(113, timeGetTime()), m_RestTime(in_RestTime)
	{
		m_Time = timeGetTime() + in_Delay;
	}
	virtual ~CTask_SLUGSHOT() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor != NULL && in_cpActor->GetType() == PC_TYPE)
			in_cpActor->SetEffective(EFST_SITDOWN_FORCE, m_RestTime, 2570, 0, 0, 0);
		return true;
	}
};
}

// FOLDED: fn_02063
bool ESTATE_GUILD_STORAGE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetType() == PC_TYPE;
}

// 0x55856b, base's ESTATE_SUPER_STAR's: not while it is already on
#define AEGIS_ASB6_REFUSE_IF_ON(in_Class) \
	bool in_Class::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3) \
	{ \
		return in_cpActor->GetEffective(m_EfstID, 0) == 0; \
	}
// 0x558..: a new one replaces the old one
#define AEGIS_ASB6_RESET_IF_ON(in_Class) \
	bool in_Class::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3) \
	{ \
		if (in_cpActor->GetEffective(m_EfstID, 0)) \
			in_cpActor->ResetEffective(m_EfstID, 0); \
		return true; \
	}
// the later ones name their state themselves
#define AEGIS_ASB6_REFUSE_IF_STATE_ON(in_Class, in_EfstID) \
	bool in_Class::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3) \
	{ \
		return in_cpActor->GetEffective(in_EfstID, 0) ? false : true; \
	}
#define AEGIS_ASB6_RESET_IF_STATE_ON(in_Class, in_EfstID) \
	bool in_Class::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3) \
	{ \
		if (in_cpActor->GetEffective(in_EfstID, 0)) \
			in_cpActor->ResetEffective(in_EfstID, 0); \
		return true; \
	}
// 0x557f9a, base's ESTATE_SOULLINK's
#define AEGIS_ASB6_PC_ONLY(in_Class) \
	bool in_Class::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3) \
	{ \
		return in_cpActor->GetType() == PC_TYPE; \
	}

// OFFSET: 0x0043FB3F
// FUNCTION: fn_02030
// OFFSET: 0x0043FC23
// FUNCTION: fn_02034
// FOLDED: fn_08216
AEGIS_ASB6_REFUSE_IF_ON(ESTATE_ENTRY_QUEUE_APPLY_DELAY)
AEGIS_ASB6_REFUSE_IF_ON(ESTATE_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT)
AEGIS_ASB6_REFUSE_IF_ON(ESTATE_UNKNOWN_NAME)
AEGIS_ASB6_REFUSE_IF_ON(ESTATE_RAY_OF_PROTECTION)
AEGIS_ASB6_REFUSE_IF_STATE_ON(ESTATE_B_TRAP, EFST_B_TRAP)  // 0x41746e
AEGIS_ASB6_REFUSE_IF_STATE_ON(ESTATE_H_MINE, EFST_H_MINE)  // 0x4174e1
// 0x43fb5e: another player's marker takes the place of the one that is on
// OFFSET: 0x0043FB5E
// FUNCTION: fn_02031
bool ESTATE_C_MARKER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int markerAID = in_cpActor->GetEffective(EFST_C_MARKER, 0);
	if (markerAID == 0)
		return true;
	if (markerAID != io_Val1)
	{
		in_cpActor->ResetEffective(EFST_C_MARKER, 0);
		return true;
	}
	return false;
}
// OFFSET: 0x0043FB20
// FUNCTION: fn_02029
// FOLDED: fn_02035
// OFFSET: 0x0043FC76
// FUNCTION: fn_02036
// OFFSET: 0x0044060D
// FUNCTION: fn_02063
// OFFSET: 0x005AAD23
// FUNCTION: fn_09351
// OFFSET: 0x005AC653
// FUNCTION: fn_09418
AEGIS_ASB6_REFUSE_IF_STATE_ON(ESTATE_ANTI_M_BLAST, EFST_ANTI_M_BLAST)  // 0x417e5a
AEGIS_ASB6_RESET_IF_STATE_ON(ESTATE_UNLIMIT, EFST_UNLIMIT)  // 0x55b726
AEGIS_ASB6_RESET_IF_STATE_ON(ESTATE_TELEKINESIS_INTENSE, EFST_TELEKINESIS_INTENSE)  // 0x55c8e0
AEGIS_ASB6_RESET_IF_ON(ESTATE_P_ALTER)  // 0x417b07
AEGIS_ASB6_RESET_IF_STATE_ON(ESTATE_SLUGSHOT, EFST_SLUGSHOT)  // 0x417f27
bool ESTATE_FULL_THROTTLE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetType() == PC_TYPE ? true : false;
}
// FOLDED: fn_02063
AEGIS_ASB6_PC_ONLY(ESTATE_GC_POISONINGWEAPON_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_WS_WEAPONREFINE_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_NC_MAGICDECOY_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_GN_CHANGEMATERIAL_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_GN_MIX_COOKING_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_GN_MAKEBOMB_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_GN_S_PHARMACY_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR)
AEGIS_ASB6_PC_ONLY(ESTATE_SO_EL_ANALYSIS_COMBINATION_OPERATOR)

#undef AEGIS_ASB6_REFUSE_IF_ON
#undef AEGIS_ASB6_RESET_IF_ON
#undef AEGIS_ASB6_REFUSE_IF_STATE_ON
#undef AEGIS_ASB6_RESET_IF_STATE_ON
#undef AEGIS_ASB6_PC_ONLY

// 0x55853d: ASB6 counts an error for the player when the wait for the battlefield ran out (val2 1: it was answered)
// OFFSET: 0x005A5769
// FUNCTION: fn_09140
void ESTATE_ENTRY_QUEUE_NOTIFY_ADMISSION_TIME_OUT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_Val2 != 1)
		in_cpActor->AddErrorCnt("EStateTypeInfo.cpp", 2257, 4, timeGetTime());
}

// 0x558661
// OFFSET: 0x005A75F8
// FUNCTION: fn_09202
void ESTATE_RAY_OF_PROTECTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetHandicapState(in_cpActor, BODY_STONECURSE);
	in_cpActor->ResetHandicapState(in_cpActor, BODY_FREEZING);
	in_cpActor->ResetHandicapState(in_cpActor, BODY_STUN);
	in_cpActor->ResetHandicapState(in_cpActor, BODY_SLEEP);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_POISON);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_CURSE);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_SILENCE);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_CONFUSION);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_BLIND);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_BLOODING);
	in_cpActor->m_fvarb_BODYSTATE_STONECURSE_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_BODYSTATE_FREEZING_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_BODYSTATE_STUN_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_BODYSTATE_SLEEP_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_POISON_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_CURSE_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_SILENCE_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_CONFUSION_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_BLIND_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_BLOODING_Cancel.Set(SKID_ALL_RAY_OF_PROTECTION);
}

// 0x558742
// OFFSET: 0x005A6056
// FUNCTION: fn_09154
void ESTATE_RAY_OF_PROTECTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_BODYSTATE_STONECURSE_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_BODYSTATE_FREEZING_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_BODYSTATE_STUN_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_BODYSTATE_SLEEP_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_POISON_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_CURSE_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_SILENCE_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_CONFUSION_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_BLIND_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
	in_cpActor->m_fvarb_HEALTH_BLOODING_Cancel.Reset(SKID_ALL_RAY_OF_PROTECTION);
}

// 0x558d56
// FOLDED: fn_09199
void ESTATE_PC_STOP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
}

// FOLDED: fn_09151
void ESTATE_PC_STOP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
}

// 0x558d65
// OFFSET: 0x005A79D2
// FUNCTION: fn_09208
void ESTATE_WIDEWEB::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_NPC_WIDEWEB);
}

// 0x558d81
// OFFSET: 0x005A6305
// FUNCTION: fn_09160
void ESTATE_WIDEWEB::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_NPC_WIDEWEB);
	CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(in_Val1, 4);
	if (creator != NULL)
		static_cast<CActor*>(creator)->InsertRemoveEffectTarget(EFST_WIDEWEB, in_cpActor->GetAccountID());
}

// 0x558d9b: chill puts the fire out
// OFFSET: 0x005A6538
// FUNCTION: fn_09166
bool ESTATE_CHILL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_CHILL, 0))
		return false;
	in_cpActor->ResetEffective(EFST_BURNT, 0);
	return true;
}

// 0x558e62
// OFFSET: 0x005A64EB
// FUNCTION: fn_09164
bool ESTATE_BURNT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (!in_cpActor->IsActor())
		return false;
	if (in_cpActor->GetEffective(EFST_CHILL, 0))
		return false;
	return true;
}

// 0x558e90: up to five times, each 20 % fire resistance (and 200 of the item server's two values: 0x2b1 and 0x1b)
// OFFSET: 0x005A6B56
// FUNCTION: fn_09188
void ESTATE_BURNT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetInstantVar(CInstantVar::APPLY_BURNT_CNT) >= 5)
		return;

	in_cpActor->UpdateResistByProperty(PROPERTY_FIRE, -20);
	CITZMsg msg;
	msg.m_command = SF_AddMDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_VIRTUE;
	msg.m_amount = 200;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_AddDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_VIRTUE;
	msg.m_amount = 200;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	if (in_cpActor->GetInstantVar(CInstantVar::APPLY_BURNT_CNT) == 0)
	{
		in_cpActor->SetInstantVar(CInstantVar::APPLY_BURNT_CNT, 1);
		in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_BURNT()));
	}
	else
		in_cpActor->IncInstantVar(CInstantVar::APPLY_BURNT_CNT);
}

// 0x558fe8
// OFFSET: 0x005A5637
// FUNCTION: fn_09137
void ESTATE_BURNT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateResistByProperty(PROPERTY_FIRE, in_cpActor->GetInstantVar(CInstantVar::APPLY_BURNT_CNT) * 20);
	CITZMsg msg;
	msg.m_command = SF_SubMDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_VIRTUE;
	msg.m_amount = in_cpActor->GetInstantVar(CInstantVar::APPLY_BURNT_CNT) * 200;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_SubDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_VIRTUE;
	msg.m_amount = in_cpActor->GetInstantVar(CInstantVar::APPLY_BURNT_CNT) * 200;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	in_cpActor->DeleteSchedule(109);
	in_cpActor->SetInstantVar(CInstantVar::APPLY_BURNT_CNT, 0);
}

// 0x558856
// OFFSET: 0x005A65EB
// FUNCTION: fn_09169
bool ESTATE_HANDICAPSTATE_ICEEXPLO::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if (in_cpActor->GetEffective(EFST_HANDICAPSTATE_ICEEXPLO, 0))
		return false;
	return true;
}

// FOLDED: fn_09187
void ESTATE_HANDICAPSTATE_ICEEXPLO::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

namespace
{
#pragma pack(push, 1)
struct ASB6_PACKET_ZC_NOTIFY_GROUNDSKILL
{
	short PacketType;
	unsigned short SKID;
	unsigned long AID;
	short level;
	short xPos;
	short yPos;
	unsigned long startTime;
};

struct ASB6_PACKET_ZC_NOTIFY_SKILL2
{
	short PacketType;
	unsigned short SKID;
	unsigned long AID;
	unsigned long targetID;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	int damage;
	short level;
	short count;
	unsigned char action;
};
#pragma pack(pop)
}

// 0x558888: the ice bursts: 30 % of each neighbour's max HP less its MDEF, half the HP of a player's trap or wall
// OFFSET: 0x005A5892
// FUNCTION: fn_09145
void ESTATE_HANDICAPSTATE_ICEEXPLO::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	int xPos = 0;
	int yPos = 0;
	in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
	const std::vector<CCharacter*> neighbors = SkillStuff::GetNeighborCharacterList(in_cpActor->GetMapRes(), xPos, yPos, 2);

	{
		ASB6_PACKET_ZC_NOTIFY_GROUNDSKILL packet = { 0 };
		packet.PacketType = HEADER_ZC_NOTIFY_GROUNDSKILL;
		packet.SKID = SKID_NPC_ICEEXPLO;
		packet.AID = in_cpActor->GetAccountID();
		packet.level = -1;
		packet.startTime = timeGetTime();
		packet.xPos = (short)xPos;
		packet.yPos = (short)yPos;
		in_cpActor->Send(sizeof(packet), (char*)&packet);
		in_cpActor->MultiCast((char*)&packet, sizeof(packet));
	}

	std::vector<CCharacter*> targets;  // ASB6 has a second list it never fills
	for (std::vector<CCharacter*>::const_iterator it = neighbors.begin(); it != neighbors.end(); ++it)
	{
		if (in_cpActor == *it)
			continue;
		switch ((*it)->GetType())
		{
		case SKILL_TYPE:
		{
			CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(static_cast<CSkill*>(*it)->GetCreatorAID(), 4);
			if (creator == NULL)
				break;
			if (creator->GetType() == NPC_MOB_TYPE)
				break;
			CCharacter* target = *it;
			int maxHP = 0;
			target->GetParameterValue(VAR_MAXHP, maxHP);
			int damage = maxHP / 2;
			int attackMT = static_cast<CPC*>(in_cpActor)->GetAttackMotionTime();
			ASB6_PACKET_ZC_NOTIFY_SKILL2 skill = { 0 };
			skill.PacketType = HEADER_ZC_NOTIFY_SKILL2;
			skill.startTime = timeGetTime();
			skill.AID = in_cpActor->GetAccountID();
			skill.targetID = target->GetAccountID();
			skill.SKID = SKID_NPC_ICEEXPLO;
			skill.level = 1;
			skill.attackMT = attackMT;
			skill.action = ACTION_ATTACK_NOMOTION;
			skill.attackedMT = 100;
			skill.count = 1;
			skill.damage = damage;
			CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_cpActor, CM_SEND_DAMAGEPACKET, sizeof(skill), (int)&skill, 0, MSGpar::CVar());
			if (damage > 0)
			{
				COMMAND_QUEUE command;
				command.commandID = ATTACKED_IN;
				command.executionTime = timeGetTime() + attackMT;
				command.sender = in_cpActor->GetAccountID();
				command.par1 = damage;
				command.par5 = SKID_NPC_ICEEXPLO;
				target->InsertCommand(&command);
			}
			break;
		}
		case PC_TYPE:
		case NPC_PET_TYPE:
		case NPC_HO_TYPE:
		case NPC_MERSOL_TYPE:
		case NPC_ELEMENTAL_TYPE:
		case 13:  // 0x5a5995
		{
			CCharacter* target = *it;
			int maxHP = 0;
			target->GetParameterValue(VAR_MAXHP, maxHP);
			const int mdef = in_cpActor->GetModifiedTargetTotalMDEF(target);
			int damage = (int)(maxHP * 0.3 - mdef);
			int attackedMT = 0;
			int attackMT = static_cast<CPC*>(in_cpActor)->GetAttackMotionTime();
			target->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
			ASB6_PACKET_ZC_NOTIFY_SKILL2 skill = { 0 };
			skill.PacketType = HEADER_ZC_NOTIFY_SKILL2;
			skill.startTime = timeGetTime();
			skill.AID = in_cpActor->GetAccountID();
			skill.targetID = target->GetAccountID();
			skill.SKID = SKID_NPC_ICEEXPLO;
			skill.level = 1;
			skill.attackMT = attackMT;
			skill.attackedMT = attackedMT;
			skill.count = 1;
			skill.action = ACTION_ATTACK_NOMOTION;
			skill.damage = damage;
			CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_cpActor, CM_SEND_DAMAGEPACKET, sizeof(skill), (int)&skill, 0, MSGpar::CVar());
			if (damage > 0)
			{
				COMMAND_QUEUE command;
				command.commandID = ATTACKED_IN;
				command.executionTime = timeGetTime() + attackMT;
				command.sender = in_cpActor->GetAccountID();
				command.par1 = damage;
				command.par5 = SKID_NPC_ICEEXPLO;
				target->InsertCommand(&command);
			}
			break;
		}
		}
	}
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// 0x559993, 0x5599a2: the item window is shut while the player chooses
// OFFSET: 0x005A9275
// FUNCTION: fn_09275
void ESTATE_GC_POISONINGWEAPON_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
}

// OFFSET: 0x005AA5AA
// FUNCTION: fn_09317
void ESTATE_GC_POISONINGWEAPON_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
}

// FOLDED: fn_09275
void ESTATE_WS_WEAPONREFINE_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
}

// OFFSET: 0x005A8384
// FUNCTION: fn_09234
void ESTATE_WS_WEAPONREFINE_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(1);
}

// 0x5599b1
// FOLDED: fn_09237
bool ESTATE_BS_REPAIRWEAPON_OPERATOR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0))
		in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x5599f4: val1 is the owner of the weapon, whose item window is shut
// OFFSET: 0x005A8C0F
// FUNCTION: fn_09256
void ESTATE_BS_REPAIRWEAPON_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(in_Val1, 0);
	if (owner == NULL)
		return;
	static_cast<CPC*>(owner)->OnDisableItemMove();
	static_cast<CPC*>(in_cpActor)->m_pcSkill.m_weaponMasterAID = in_Val1;
}

// 0x559a21
// OFFSET: 0x005A7DEE
// FUNCTION: fn_09215
void ESTATE_BS_REPAIRWEAPON_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(in_Val1, 0);
	if (owner != NULL)
		static_cast<CPC*>(owner)->OnEnableItemMove(0);
	static_cast<CPC*>(in_cpActor)->m_pcSkill.m_weaponMasterAID = 0;
}

// 0x55b96c
// OFFSET: 0x005AB4F7
// FUNCTION: fn_09371
void ESTATE_NC_MAGICDECOY_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_makingItemFlag = 1;
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
	in_cpActor->SetEffective(EFST_STOP, 9999, 1, 0, 0, 0);
}

// 0x55b99e
// OFFSET: 0x005AA727
// FUNCTION: fn_09326
void ESTATE_NC_MAGICDECOY_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_makingItemFlag = 0;
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
	in_cpActor->ResetEffective(EFST_STOP, 0);
}

// the states of the skills that open a list of materials (0x561b77 to 0x5631ea): the item window is shut and the player
// is busy (state 47)
// OFFSET: 0x005B19E8
// FUNCTION: fn_09630
void ESTATE_GN_CHANGEMATERIAL_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
	in_cpActor->SetInstantVar(CInstantVar::GN_CHANGEMATERIAL_WAIT_CNT,
		in_cpActor->GetInstantVar(CInstantVar::GN_CHANGEMATERIAL_WAIT_CNT) + 1);
	in_cpActor->SetEffective(EFST_NOACTION, 9999, 4, 0, 0, 0);
}

// OFFSET: 0x005B148B
// FUNCTION: fn_09608
void ESTATE_GN_CHANGEMATERIAL_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
	in_cpActor->SetInstantVar(CInstantVar::GN_CHANGEMATERIAL_WAIT_CNT,
		in_cpActor->GetInstantVar(CInstantVar::GN_CHANGEMATERIAL_WAIT_CNT) - 1);
	in_cpActor->ResetEffective(EFST_NOACTION, 0);
}

// OFFSET: 0x005B1A75
// FUNCTION: fn_09632
void ESTATE_GN_MIX_COOKING_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
	in_cpActor->SetEffective(EFST_NOACTION, 9999, 4, 0, 0, 0);
	in_cpActor->SetInstantVar(CInstantVar::GN_MIX_COOKING_SPELL_LEVEL, in_Val1);
}

// OFFSET: 0x005B1500
// FUNCTION: fn_09610
void ESTATE_GN_MIX_COOKING_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
	in_cpActor->ResetEffective(EFST_NOACTION, 0);
	in_cpActor->SetInstantVar(CInstantVar::GN_MIX_COOKING_SPELL_LEVEL, 0);
}

// OFFSET: 0x005B1A34
// FUNCTION: fn_09631
void ESTATE_GN_MAKEBOMB_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
	in_cpActor->SetEffective(EFST_NOACTION, 9999, 4, 0, 0, 0);
	in_cpActor->SetInstantVar(CInstantVar::GN_MAKEBOMB_SPELL_LEVEL, in_Val1);
}

// OFFSET: 0x005B14CC
// FUNCTION: fn_09609
void ESTATE_GN_MAKEBOMB_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
	in_cpActor->ResetEffective(EFST_NOACTION, 0);
	in_cpActor->SetInstantVar(CInstantVar::GN_MAKEBOMB_SPELL_LEVEL, 0);
}

// OFFSET: 0x005B1AB6
// FUNCTION: fn_09633
void ESTATE_GN_S_PHARMACY_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
	in_cpActor->SetEffective(EFST_NOACTION, 9999, 4, 0, 0, 0);
	in_cpActor->SetInstantVar(CInstantVar::GN_S_PHARMACY_SPELL_LEVEL, in_Val1);
}

// OFFSET: 0x005B1534
// FUNCTION: fn_09611
void ESTATE_GN_S_PHARMACY_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
	in_cpActor->ResetEffective(EFST_NOACTION, 0);
	in_cpActor->SetInstantVar(CInstantVar::GN_S_PHARMACY_SPELL_LEVEL, 0);
}

// OFFSET: 0x005B3233
// FUNCTION: fn_09688
void ESTATE_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
	in_cpActor->SetEffective(EFST_NOACTION, 9999, 4, 0, 0, 0);
	in_cpActor->SetInstantVar(CInstantVar::SO_EL_ANALYSIS_DISASSEMBLY_WAIT_CNT, 1);
}

// OFFSET: 0x005B2E4E
// FUNCTION: fn_09682
void ESTATE_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
	in_cpActor->ResetEffective(EFST_NOACTION, 0);
	in_cpActor->SetInstantVar(CInstantVar::SO_EL_ANALYSIS_DISASSEMBLY_WAIT_CNT, 0);
}

// OFFSET: 0x005B31F3
// FUNCTION: fn_09687
void ESTATE_SO_EL_ANALYSIS_COMBINATION_OPERATOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnDisableItemMove();
	in_cpActor->SetEffective(EFST_NOACTION, 9999, 4, 0, 0, 0);
	in_cpActor->SetInstantVar(CInstantVar::SO_EL_ANALYSIS_COMBINATION_WAIT_CNT, 1);
}

// OFFSET: 0x005B2E1A
// FUNCTION: fn_09681
void ESTATE_SO_EL_ANALYSIS_COMBINATION_OPERATOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnEnableItemMove(0);
	in_cpActor->ResetEffective(EFST_NOACTION, 0);
	in_cpActor->SetInstantVar(CInstantVar::SO_EL_ANALYSIS_COMBINATION_WAIT_CNT, 0);
}

// 0x55b759: more long range damage, but DEF and MDEF are 1
// OFFSET: 0x005AB989
// FUNCTION: fn_09382
void ESTATE_UNLIMIT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	CITZMsg msg;
	msg.m_command = SF_AddRangeAttackDamage;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Val1;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	in_cpActor->m_fvarmin_SetNumDEF.Set(SKID_RA_UNLIMIT, 1);
	in_cpActor->m_fvarmin_SetNumItemDEF.Set(SKID_RA_UNLIMIT, 1);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	in_cpActor->m_fvarmin_SetNumMDEF.Set(SKID_RA_UNLIMIT, 1);
	in_cpActor->m_fvarmin_SetNumItemMDEF.Set(SKID_RA_UNLIMIT, 1);
	in_cpActor->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MDEFPOWER, 0);
}

// 0x55b827
// OFFSET: 0x005AA98A
// FUNCTION: fn_09338
void ESTATE_UNLIMIT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	CITZMsg msg;
	msg.m_command = SF_SubRangeAttackDamage;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Val1;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	in_cpActor->m_fvarmin_SetNumDEF.Reset(SKID_RA_UNLIMIT);
	in_cpActor->m_fvarmin_SetNumItemDEF.Reset(SKID_RA_UNLIMIT);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	in_cpActor->m_fvarmin_SetNumMDEF.Reset(SKID_RA_UNLIMIT);
	in_cpActor->m_fvarmin_SetNumItemMDEF.Reset(SKID_RA_UNLIMIT);
	in_cpActor->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MDEFPOWER, 0);
}

// 0x55b8f3: a stronger dark claw stays
// OFFSET: 0x005AAB1F
// FUNCTION: fn_09344
bool ESTATE_DARKCROW::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int level = in_cpActor->GetEffective(EFST_DARKCROW, 0);
	if (level > 0 && level >= io_Val1)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x55b934
// OFFSET: 0x005AAFBC
// FUNCTION: fn_09359
void ESTATE_DARKCROW::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_asb6Fvar320.Set(SKID_GC_DARKCROW, in_Val1);
}

// 0x55b953
// OFFSET: 0x005AA51F
// FUNCTION: fn_09314
void ESTATE_DARKCROW::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_asb6Fvar320.Reset(SKID_GC_DARKCROW);
}

namespace
{
// 0x55c913: the ghost property skills: Soul Strike, Napalm Beat, Napalm Vulcan, the Soul Expansion's and Crimson Rock's
std::vector<int> GetTelekinesisSkills()
{
	std::vector<int> list;
	list.push_back(13);
	list.push_back(11);
	list.push_back(400);
	list.push_back(2202);
	list.push_back(2201);
	return list;
}
}

// 0x55c999: val1 damage, val2 magic power (the item server's), val3 less SP
// OFFSET: 0x005ACAE6
// FUNCTION: fn_09426
void ESTATE_TELEKINESIS_INTENSE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static const std::vector<int> skills = GetTelekinesisSkills();
	for (std::vector<int>::const_iterator iter = skills.begin(); iter != skills.end(); ++iter)
	{
		in_cpActor->m_asb6Fvar418.Set(*iter, in_Val1);
		in_cpActor->m_fvarindminhistory_UseSkill_SPcost_Percent.Set(*iter, SKID_WL_TELEKINESIS_INTENSE, -in_Val3);
	}
	CITZMsg msg;
	msg.m_command = SF_SubSpellCastTime;
	msg.m_pad0 = in_Val2;
	msg.m_statusID = VAR_SPEED;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x55ca54
// OFFSET: 0x005AC4CF
// FUNCTION: fn_09416
void ESTATE_TELEKINESIS_INTENSE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static const std::vector<int> skills = GetTelekinesisSkills();
	for (std::vector<int>::const_iterator iter = skills.begin(); iter != skills.end(); ++iter)
	{
		const int skill = *iter;
		in_cpActor->m_asb6Fvar418.Set(skill, -in_Val1);
		in_cpActor->m_fvarindminhistory_UseSkill_SPcost_Percent.Reset(skill, SKID_WL_TELEKINESIS_INTENSE);
	}
	CITZMsg msg;
	msg.m_command = SF_AddSpellCastTime;
	msg.m_pad0 = in_Val2;
	msg.m_statusID = VAR_SPEED;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x55f23b: full HP, the speed potion's state and 20 % more of every status; val1 is the SP share the task takes
// OFFSET: 0x005AF222
// FUNCTION: fn_09527
void ESTATE_FULL_THROTTLE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	CPC* pc = static_cast<CPC*>(in_cpActor);
	int maxHP = 0;
	int hp = 0;
	in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
	in_cpActor->GetParameterValue(VAR_HP, hp);
	pc->NotifyRecoveryValue(VAR_HP, maxHP - hp, maxHP);
	in_cpActor->SetEffective(EFST_MOVHASTE_POTION, in_Time, 100, 0, 0, 0);

	const int strAmount = (int)(pc->m_characterInfo.Str * 0.2);
	const int intAmount = (int)(pc->m_characterInfo.Int * 0.2);
	const int dexAmount = (int)(pc->m_characterInfo.Dex * 0.2);
	const int agiAmount = (int)(pc->m_characterInfo.Agi * 0.2);
	const int lukAmount = (int)(pc->m_characterInfo.Luk * 0.2);
	const int vitAmount = (int)(pc->m_characterInfo.Vit * 0.2);
	in_cpActor->SetInstantVar(CInstantVar::FULL_THROTTLE_STR_AMOUNT, strAmount);
	in_cpActor->SetInstantVar(CInstantVar::FULL_THROTTLE_INT_AMOUNT, intAmount);
	in_cpActor->SetInstantVar(CInstantVar::FULL_THROTTLE_DEX_AMOUNT, dexAmount);
	in_cpActor->SetInstantVar(CInstantVar::FULL_THROTTLE_AGI_AMOUNT, agiAmount);
	in_cpActor->SetInstantVar(CInstantVar::FULL_THROTTLE_LUK_AMOUNT, lukAmount);
	in_cpActor->SetInstantVar(CInstantVar::FULL_THROTTLE_VIT_AMOUNT, vitAmount);
	in_cpActor->UpdateParameterValue(VAR_STRAMOUNT, strAmount);
	in_cpActor->UpdateParameterValue(VAR_INTAMOUNT, intAmount);
	in_cpActor->UpdateParameterValue(VAR_DEXAMOUNT, dexAmount);
	in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, agiAmount);
	in_cpActor->UpdateParameterValue(VAR_LUKAMOUNT, lukAmount);
	in_cpActor->UpdateParameterValue(VAR_VITAMOUNT, vitAmount);
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_FULL_THROTTLE(in_Val1)));
}

// 0x55f465: then ten seconds of exhaustion
// OFFSET: 0x005AE598
// FUNCTION: fn_09489
void ESTATE_FULL_THROTTLE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->ResetEffective(EFST_MOVHASTE_POTION, 0);
	const int strAmount = -in_cpActor->GetInstantVar(CInstantVar::FULL_THROTTLE_STR_AMOUNT);
	const int intAmount = -in_cpActor->GetInstantVar(CInstantVar::FULL_THROTTLE_INT_AMOUNT);
	const int dexAmount = -in_cpActor->GetInstantVar(CInstantVar::FULL_THROTTLE_DEX_AMOUNT);
	const int agiAmount = -in_cpActor->GetInstantVar(CInstantVar::FULL_THROTTLE_AGI_AMOUNT);
	const int lukAmount = -in_cpActor->GetInstantVar(CInstantVar::FULL_THROTTLE_LUK_AMOUNT);
	const int vitAmount = -in_cpActor->GetInstantVar(CInstantVar::FULL_THROTTLE_VIT_AMOUNT);
	in_cpActor->UpdateParameterValue(VAR_STRAMOUNT, strAmount);
	in_cpActor->UpdateParameterValue(VAR_INTAMOUNT, intAmount);
	in_cpActor->UpdateParameterValue(VAR_DEXAMOUNT, dexAmount);
	in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, agiAmount);
	in_cpActor->UpdateParameterValue(VAR_LUKAMOUNT, lukAmount);
	in_cpActor->UpdateParameterValue(VAR_VITAMOUNT, vitAmount);

	in_cpActor->DeleteSchedule(103);
	in_cpActor->SetEffective(EFST_REBOUND, 10000, 1, 0, 0, 0);
}

// 0x55f5d6: 25 % slower
// OFFSET: 0x005AF7C3
// FUNCTION: fn_09535
void ESTATE_REBOUND::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(SKID_ALL_FULL_THROTTLE, 25);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_REBOUND()));
}

// 0x55f690
// OFFSET: 0x005AE785
// FUNCTION: fn_09496
void ESTATE_REBOUND::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(SKID_ALL_FULL_THROTTLE);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->DeleteSchedule(104);
}

// 0x55f6c1
// OFFSET: 0x005AF127
// FUNCTION: fn_09525
void ESTATE_FLASHCOMBO::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val1);
}

// 0x55f6d5
// OFFSET: 0x005AE533
// FUNCTION: fn_09487
void ESTATE_FLASHCOMBO::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val1);
}

// 0x561af6
// OFFSET: 0x005B17E7
// FUNCTION: fn_09622
bool ESTATE_ILLUSIONDOPING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_ILLUSIONDOPING, 0);
	return true;
}

// 0x561b11: 50 less hit
// OFFSET: 0x005B1AF7
// FUNCTION: fn_09634
void ESTATE_ILLUSIONDOPING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, -50);
	else
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_HITSUCCESSVALUE, -50);
}

// 0x561b44
// OFFSET: 0x005B1568
// FUNCTION: fn_09612
void ESTATE_ILLUSIONDOPING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, 50);
	else
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_HITSUCCESSVALUE, 50);
}

namespace
{
// 0x561d88
std::vector<int> GetKingsGraceHandicapStates()
{
	std::vector<int> list;
	list.push_back(6);
	list.push_back(10);
	list.push_back(2);
	list.push_back(1);
	list.push_back(3);
	list.push_back(4);
	list.push_back(12);
	list.push_back(7);
	list.push_back(9);
	list.push_back(11);
	list.push_back(30);
	list.push_back(34);
	list.push_back(33);
	list.push_back(32);
	list.push_back(8);
	list.push_back(29);
	return list;
}
}

// 0x561f1d: the states that King's Grace takes off can't be put on either
bool IsHandicapStateBlockedByKingsGrace(int in_State)
{
	static const std::vector<int> handicapStates = GetKingsGraceHandicapStates();
	return handicapStates.end() != std::find(handicapStates.begin(), handicapStates.end(), in_State);
}

// 0x561f80: val1 % of the max HP every second; the player can't move, attack, use skills, use or change items
// OFFSET: 0x005B218F
// FUNCTION: fn_09653
void ESTATE_KINGS_GRACE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static const std::vector<int> handicapStates = GetKingsGraceHandicapStates();
	for (std::vector<int>::const_iterator iter = handicapStates.begin(); iter != handicapStates.end(); ++iter)
		in_cpActor->ResetHandicapState(in_cpActor, *iter);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		static_cast<CPC*>(in_cpActor)->ClearDevotionList();
		in_cpActor->ResetEffective(EFST_ILLUSION, 0);
	}
	in_cpActor->ResetEffective(EFST_DEVOTION, 0);
	in_cpActor->ResetEffective(EFST_MANDRAGORA, 0);
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_ItemUseBlock.Set(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_WearTakeOff_Forbid.Set(SKID_LG_KINGS_GRACE);
	in_cpActor->m_asb6Fvar400.Set(SKID_LG_KINGS_GRACE);
	int maxHP = 0;
	in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_KINGS_GRACE((int)(maxHP * in_Val1 / 100.0))));
}

// 0x56211f
// OFFSET: 0x005B210E
// FUNCTION: fn_09651
void ESTATE_KINGS_GRACE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(SKID_LG_KINGS_GRACE);
	in_cpActor->m_fvarb_WearTakeOff_Forbid.Reset(SKID_LG_KINGS_GRACE);
	in_cpActor->m_asb6Fvar400.Reset(SKID_LG_KINGS_GRACE);
	in_cpActor->DeleteSchedule(106);
}

namespace
{
// 0x56238b
std::vector<int> GetOffertoriumHandicapStates()
{
	std::vector<int> list;
	list.push_back(6);
	list.push_back(10);
	list.push_back(12);
	list.push_back(7);
	list.push_back(9);
	list.push_back(30);
	list.push_back(34);
	list.push_back(33);
	return list;
}

// 0x562444
std::vector<int> GetOffertoriumEffectStates()
{
	std::vector<int> list;
	list.push_back(470);
	list.push_back(343);
	list.push_back(349);
	list.push_back(348);
	list.push_back(346);
	list.push_back(342);
	list.push_back(347);
	list.push_back(345);
	list.push_back(344);
	list.push_back(34);
	return list;
}
}

// 0x56251f
// OFFSET: 0x005B2655
// FUNCTION: fn_09662
bool ESTATE_OFFERTORIUM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_MAGNIFICAT, 0);
	if (in_cpActor->GetEffective(EFST_OFFERTORIUM, 0))
		in_cpActor->ResetEffective(EFST_OFFERTORIUM, 0);
	std::vector<int> states = GetOffertoriumHandicapStates();
	for (std::vector<int>::iterator iter = states.begin(); iter != states.end(); ++iter)
		in_cpActor->ResetHandicapState(in_cpActor, *iter);
	states.clear();
	states = GetOffertoriumEffectStates();
	for (std::vector<int>::iterator iter = states.begin(); iter != states.end(); ++iter)
		in_cpActor->ResetEffective(*iter, 0);
	return true;
}

// 0x562628
// OFFSET: 0x005B27A3
// FUNCTION: fn_09665
void ESTATE_OFFERTORIUM::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddHealValue;
	const int percent = in_Val1 - 100;
	msg.m_pad0 = percent > 0 ? percent : 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x562672
// OFFSET: 0x005B2592
// FUNCTION: fn_09659
void ESTATE_OFFERTORIUM::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubHealValue;
	const int percent = in_Val1 - 100;
	msg.m_pad0 = percent > 0 ? percent : 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x563c2f: a weaker song does not replace a stronger one
// OFFSET: 0x005B3A25
// FUNCTION: fn_09708
bool ESTATE_FRIGG_SONG::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_FRIGG_SONG, 0) > io_Val1)
		return false;
	in_cpActor->ResetEffective(EFST_FRIGG_SONG, 0);
	return true;
}

// 0x563c69: val1 max HP, val2 heals every second
// OFFSET: 0x005B3C4E
// FUNCTION: fn_09712
void ESTATE_FRIGG_SONG::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1);
	else
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1);
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_FRIGG_SONG(in_Val2)));
}

// 0x563d2a
// OFFSET: 0x005B3898
// FUNCTION: fn_09701
void ESTATE_FRIGG_SONG::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val1);
	else
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val1);
	in_cpActor->DeleteSchedule(101);
}

// the Rebellion's (0x41746e to 0x41807a)

// 0x41748d
// OFFSET: 0x0043FCC6
// FUNCTION: fn_02038
void ESTATE_B_TRAP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(SKID_RL_B_TRAP, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x4174b9
// OFFSET: 0x0043F7B8
// FUNCTION: fn_02021
void ESTATE_B_TRAP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(SKID_RL_B_TRAP);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}


// 0x417545: val1 is who threw the mine
// OFFSET: 0x0043FFBA
// FUNCTION: fn_02043
void ESTATE_H_MINE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_Val1, CM_INSTANTVAR_ADD, 103, 1, 0, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_Val1, CM_ADD_GIVEN_EFST, EFST_H_MINE, 0, 0, MSGpar::CVar());
}

namespace
{
// 0x417598, 0x42851c: the mine bursts on everybody near it that its owner may hit
struct RL_H_MINE_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpOwner;
	mutable std::vector<CActor*> m_List;

	explicit RL_H_MINE_Operation(CPC* in_cpOwner) : m_cpOwner(in_cpOwner) {}
	~RL_H_MINE_Operation() {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpOwner, 0) != 0 && in_cpActor != m_cpOwner)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_xPos, int in_yPos) const
	{
		static const SK_RL_H_MINE* cpSK_RL_H_MINE = static_cast<const SK_RL_H_MINE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_H_MINE));
		if (m_List.empty())
			return;
		if (m_cpOwner == NULL)
			return;
		int percent = cpSK_RL_H_MINE->GetDamagePercent(in_SKLevel);  // 0x44011f
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_H_MINE;
		msg.actionType = ACTION_SPLASH;
		msg.skLevel = (short)in_SKLevel;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.m_HitCount = 1;
		msg.srcAID = m_cpOwner->GetAccountID();
		msg.m_Cell1 = (short)in_xPos;
		msg.Property = 3;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			if (target == NULL)
				break;
			msg.targetAID = target->GetAccountID();
			m_cpOwner->SkillAttack_Manual(&msg, percent, 100);
		}
	}
};
}

// 0x4176f3: val3 2: the mine bursts
// OFFSET: 0x0043F987
// FUNCTION: fn_02026
void ESTATE_H_MINE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	bool isExplosion = in_Val3 == 2 ? true : false;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_Val1, CM_INSTANTVAR_ADD, 103, -1, 0, MSGpar::CVar());
	if (isExplosion == true)
	{
		CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(in_Val1, 0);
		if (owner != NULL && in_cpActor->GetMapRes() == owner->GetMapRes())
		{
			in_cpActor->SetEffective(EFST_H_MINE_EXPLOSION, 1, 1, 0, 0, 0);
			int xPos = 0;
			int yPos = 0;
			in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
			in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
			RL_H_MINE_Operation op(static_cast<CPC*>(owner));
			SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpActor->GetMapRes(), xPos, yPos, 2), op);
			op.final(in_Val2, xPos, yPos);
		}
	}
	CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_Val1, CM_REMOVE_GIVEN_EFST, EFST_H_MINE, 0, 0, MSGpar::CVar());
}

// 0x417924: val1 is who set the marker, val2 the flee it takes
// OFFSET: 0x0043FCF2
// FUNCTION: fn_02039
void ESTATE_C_MARKER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	// status 0x32 of the item server's (command 0x11 takes it), the buffer's 165 for monsters
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CITZMsg msg;
		msg.m_command = SF_AddExtParam;
		msg.m_pad0 = 0;
		msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
		msg.m_amount = -in_Val2;
		in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	}
	else
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, -in_Val2);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_Val1, CM_INSTANTVAR_ADD, 97, 1, 0, MSGpar::CVar());
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_C_MARKER(in_Val1)));
	CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_Val1, CM_ADD_GIVEN_EFST, EFST_C_MARKER, 0, 0, MSGpar::CVar());
}

// 0x417a5b
// OFFSET: 0x0043F7E1
// FUNCTION: fn_02022
void ESTATE_C_MARKER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	// status 0x32 of the item server's (command 0x11 takes it), the buffer's 165 for monsters
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CITZMsg msg;
		msg.m_command = SF_AddExtParam;
		msg.m_pad0 = 0;
		msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
		msg.m_amount = in_Val2;
		in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	}
	else
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, in_Val2);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_Val1, CM_INSTANTVAR_ADD, 97, -1, 0, MSGpar::CVar());
	in_cpActor->DeleteSchedule(112);
	CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_Val1, CM_REMOVE_GIVEN_EFST, EFST_C_MARKER, 0, 0, MSGpar::CVar());
}

// 0x417b3b
// OFFSET: 0x0043FFFD
// FUNCTION: fn_02044
void ESTATE_P_ALTER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetInstantVar(CInstantVar::RL_P_ALTER_INC_ITEMATK_AMOUNT, in_Val1);
}

// 0x417b94
// OFFSET: 0x0043FAC2
// FUNCTION: fn_02027
void ESTATE_P_ALTER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetInstantVar(CInstantVar::RL_P_ALTER_INC_ITEMATK_AMOUNT, 0);
}

// 0x417beb
// OFFSET: 0x0043FBDC
// FUNCTION: fn_02033
bool ESTATE_HEAT_BARREL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if (in_cpActor->GetEffective(EFST_HEAT_BARREL, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_GS_MADNESSCANCEL, 0))
		return false;
	return true;
}

// 0x417c32: val1 attack speed, val2 attack, val3 the fixed cast time (high word) and the hit it costs (low word)
// OFFSET: 0x0043FE69
// FUNCTION: fn_02041
void ESTATE_HEAT_BARREL::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int hit = LOWORD(in_Val3);
	int fixedCastingTM = HIWORD(in_Val3);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetATKPercentInfo(SKID_RL_HEAT_BARREL, 9999, in_Val2);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, -hit);
	const CIdentity identity(IDENTITY_EFST, m_EfstID);
	in_cpActor->FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>(new (std::nothrow)
		SKcastingTMvarStuff::CItem(identity, CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), -fixedCastingTM)));
}

// 0x417d57
// OFFSET: 0x0043F8D8
// FUNCTION: fn_02024
void ESTATE_HEAT_BARREL::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetATKPercentInfo(SKID_RL_HEAT_BARREL);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, LOWORD(in_Val3));
	const CIdentity identity(IDENTITY_EFST, m_EfstID);
	in_cpActor->FixedSKcastingTMPropertyPermillRemove(identity);
}

// 0x417de7
// OFFSET: 0x0043FF83
// FUNCTION: fn_02042
void ESTATE_HEAT_BARREL_AFTER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_RL_HEAT_BARREL);
	in_cpActor->m_fvarb_ItemUseBlock.Set(SKID_RL_HEAT_BARREL);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(SKID_RL_HEAT_BARREL);
}

// 0x417e20
// OFFSET: 0x0043F950
// FUNCTION: fn_02025
void ESTATE_HEAT_BARREL_AFTER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_RL_HEAT_BARREL);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(SKID_RL_HEAT_BARREL);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(SKID_RL_HEAT_BARREL);
}

// 0x417e79
// OFFSET: 0x0043FCA9
// FUNCTION: fn_02037
void ESTATE_ANTI_M_BLAST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_asb6Fvar4c.Set(SKID_RL_AM_BLAST, -in_Val2);
}

// 0x417e98
// OFFSET: 0x0043F7A1
// FUNCTION: fn_02020
void ESTATE_ANTI_M_BLAST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_asb6Fvar4c.Reset(SKID_RL_AM_BLAST);
}

// 0x417f5a: val1 is the time of the stun
// OFFSET: 0x0044001A
// FUNCTION: fn_02045
void ESTATE_SLUGSHOT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_RL_SLUGSHOT);
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_RL_SLUGSHOT);
	in_cpActor->m_fvarb_ItemUseBlock.Set(SKID_RL_SLUGSHOT);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(SKID_RL_SLUGSHOT);
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_SLUGSHOT(in_Time - in_Val1, in_Val1)));
}

// 0x418033
// OFFSET: 0x0043FADD
// FUNCTION: fn_02028
void ESTATE_SLUGSHOT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_RL_SLUGSHOT);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_RL_SLUGSHOT);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(SKID_RL_SLUGSHOT);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(SKID_RL_SLUGSHOT);
}
