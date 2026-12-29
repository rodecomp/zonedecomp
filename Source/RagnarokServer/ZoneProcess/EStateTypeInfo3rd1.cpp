// EStateTypeInfo3rd1.obj: the third jobs' (first branch) effect states (base build PDB): the Guillotine Cross's poisons
// (tasks that hurt every few seconds), the Mechanic's (overheat, neutral barrier, stealth field, magnetic field), the
// Ranger's camouflage, the Arch Bishop's laudas and the Warlock's Marsh of Abyss.
#include "../shared/AegisChanges.h"
#include "ScriptFunc.h"
#include "../../common/packet.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "EStateTypeInfo3rd1.h"
#include "EStateTypeInfoAll.h"
#include "EStateTypeInfo3rd2.h"
#include "Actor.h"
#include "NPC.h"
#include "ActorScheduler.h"
#include "CharacterMgr.h"
#include "CharBuff.h"
#include "CSKCastingApplyObjMgr.h"
#include "ITZMsg.h"
#include "NewPoisonItemInfo.h"
#include "SKcastingTMvar.h"
#include "SkillID.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>

using SKcastingTMvarStuff::CIdentity;

// CActor's members not declared in Actor.h yet: its buff totals (+0x48c), a counter Death Hurt lowers (+0x4b0)

void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst,
	unsigned long in_Tick, int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F);

// the poisons' damage: an attack motion of in_Damage on the actor itself, and the command that applies it
// OFFSET: 0x005ABA8E
// FUNCTION: fn_09384
void ESTATE_VENOMIMPRESS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateResistByProperty(PROPERTY_POISON, -in_Val1);
}

// OFFSET: 0x005AAA87
// FUNCTION: fn_09340
void ESTATE_VENOMIMPRESS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateResistByProperty(PROPERTY_POISON, in_Val1);
}

namespace
{
class CTask_TOXIN : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9D8B
	// FUNCTION: fn_09295
	virtual bool operator()(CActor* in_cpActor)
	{
		int hp = 0;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		if (hp > 1)
		{
			int attackMT = 0;
			int attackedMT = 0;
			in_cpActor->GetParameterValue(VAR_ATTACKMT, attackMT);
			in_cpActor->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
			unsigned long now = timeGetTime();
			SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), now, attackMT,
				attackedMT, 1, 1, 0, 0);
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = now + attackMT;
			command.sender = in_cpActor->GetAccountID();
			command.par1 = 1;
			command.par2 = 1;
			in_cpActor->InsertCommand(&command);
			int maxSP = 0;
			in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
			in_cpActor->ReduceSPByUseSkill((int)(maxSP * 0.03));
		}
		m_Time += 10000;
		return false;
	}
	CTask_TOXIN() : CTask(9, timeGetTime())
	{
		m_Time = timeGetTime() + 10000;
	}
	virtual ~CTask_TOXIN() {}
};
}

// OFFSET: 0x005AB8E7
// FUNCTION: fn_09381
void ESTATE_TOXIN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, -100);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_TOXIN));
}

// OFFSET: 0x005AA968
// FUNCTION: fn_09337
void ESTATE_TOXIN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(9);
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, 100);
}

// OFFSET: 0x005AB6E6
// FUNCTION: fn_09376
void ESTATE_PARALYSE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
}

// OFFSET: 0x005AA869
// FUNCTION: fn_09333
void ESTATE_PARALYSE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
}

// OFFSET: 0x005ABA5A
// FUNCTION: fn_09383
void ESTATE_VENOMBLEED::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int job = 0;
	in_cpActor->GetParameterValue(VAR_JOB, job);
	if (job != JT_EMPELIUM)
		in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -15);
}

// OFFSET: 0x005AAA53
// FUNCTION: fn_09339
void ESTATE_VENOMBLEED::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	int job = 0;
	in_cpActor->GetParameterValue(VAR_JOB, job);
	if (job != JT_EMPELIUM)
		in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, 15);
}

namespace
{
class CTask_MAGICMUSHROOM : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9963
	// FUNCTION: fn_09288
	virtual bool operator()(CActor* in_cpActor)
	{
		int job = 0;
		in_cpActor->GetParameterValue(VAR_JOB, job);
		if (job != JT_EMPELIUM)
		{
			if (in_cpActor->GetType() == PC_TYPE)
			{
				int SKID = CNewPoisonItemInfo::GetObj()->GetMagicMushroomRandomSKID();
				if (SKID != 0)
				{
					CITZMsg msg;
					msg.m_command = SF_Skill;
					msg.m_pad0 = SKID;
					msg.m_statusID = VAR_EXP;
					in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
				}
			}
			int hp = 0;
			int maxHP = 0;
			hp = (int)in_cpActor->GetParameterValue64(5);
			maxHP = (int)in_cpActor->GetParameterValue64(6);
			int damage = (int)(maxHP * 0.03);
			if (damage > hp)
				damage = hp - 1;
			if (damage > 0)
				in_cpActor->UpdateParameterValue(VAR_HP, -damage);
		}
		m_Time += 4000;
		return false;
	}
	CTask_MAGICMUSHROOM() : CTask(10, timeGetTime())
	{
		m_Time = timeGetTime() + 4000;
	}
	virtual ~CTask_MAGICMUSHROOM() {}
};
}

// OFFSET: 0x005AB2A0
// FUNCTION: fn_09368
void ESTATE_MAGICMUSHROOM::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_MAGICMUSHROOM));
}

// OFFSET: 0x005AA693
// FUNCTION: fn_09323
void ESTATE_MAGICMUSHROOM::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(10);
}

// FOLDED: fn_09345
bool ESTATE_PYREXIA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// OFFSET: 0x005AAFD9
// FUNCTION: fn_09360
void ESTATE_DEATHHURT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2.m_heal.hp_modifyPercent) -= 20;
}

// OFFSET: 0x005AA539
// FUNCTION: fn_09315
void ESTATE_DEATHHURT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2.m_heal.hp_modifyPercent) += 20;
}

namespace
{
class CTask_PYREXIA : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9BC7
	// FUNCTION: fn_09292
	virtual bool operator()(CActor* in_cpActor)
	{
		int attackMT = 0;
		int attackedMT = 0;
		in_cpActor->GetParameterValue(VAR_ATTACKMT, attackMT);
		in_cpActor->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
		unsigned long now = timeGetTime();
		SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), now, attackMT,
			attackedMT, 100, 1, 0, 0);
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = now + attackMT;
		command.sender = in_cpActor->GetAccountID();
		command.par1 = 100;
		command.par2 = 1;
		in_cpActor->InsertCommand(&command);
		m_Time += 3000;
		return false;
	}
	CTask_PYREXIA() : CTask(11, timeGetTime())
	{
		m_Time = timeGetTime() + 3000;
	}
	virtual ~CTask_PYREXIA() {}
};
}

// OFFSET: 0x005AB71A
// FUNCTION: fn_09377
void ESTATE_PYREXIA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->UpdateParameterValue(VAR_BASICHIT, 0);
	in_cpActor->SetEffective(EFST_ILLUSION, in_Time, 1, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_TIME_HEALTHSTATE, 0, in_Time, 16, MSGpar::CVar());
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_PYREXIA));
}

// OFFSET: 0x005AA89D
// FUNCTION: fn_09334
void ESTATE_PYREXIA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_ILLUSION, 0);
	if (in_cpActor->GetHealthState() & HEALTHSTATE_BLIND)
		in_cpActor->ResetHealthState(0x10);
	in_cpActor->DeleteSchedule(11);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->UpdateParameterValue(VAR_BASICHIT, 0);
}

// OFFSET: 0x005AAC34
// FUNCTION: fn_09348
bool ESTATE_OBLIVIONCURSE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	int intValue = 0;
	in_cpActor->GetParameterValue(VAR_INT, intValue);
	int resist = intValue * 8 / 10;
	if (resist < 5)
		resist = EFST_CLOAKING;
	if (GetServerRandom(0, 20000) % 100 < resist)
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// OFFSET: 0x005AB5A4
// FUNCTION: fn_09373
void ESTATE_OBLIVIONCURSE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, -100);
	in_cpActor->ValidTest_SkillUseBlock();
}

// OFFSET: 0x005AA827
// FUNCTION: fn_09330
void ESTATE_OBLIVIONCURSE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, 100);
	in_cpActor->ValidTest_SkillUseBlock();
}

namespace
{
class CTask_LEECHESEND : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9832
	// FUNCTION: fn_09287
	virtual bool operator()(CActor* in_cpActor)
	{
		int job = 0;
		in_cpActor->GetParameterValue(VAR_JOB, job);
		if (job != JT_EMPELIUM)
		{
			int level = in_cpActor->GetEffective(EFST_LEECHESEND, 1);
			int vit = 0;
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_VIT, vit);
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			int damage = (level - 3) * vit + maxHP / 100;
			if (damage > 0)
			{
				unsigned long now = timeGetTime();
				int attackMT = 0;
				int attackedMT = 0;
				in_cpActor->GetParameterValue(VAR_ATTACKMT, attackMT);
				in_cpActor->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
				SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), now, attackMT,
					attackedMT, damage, 1, 0, 0);
				COMMAND_QUEUE command;
				command.commandID = ATTACKED_IN;
				command.executionTime = now + attackMT;
				command.sender = in_cpActor->GetAccountID();
				command.par1 = damage;
				command.par2 = 1;
				in_cpActor->InsertCommand(&command);
			}
		}
		m_Time += 1000;
		return false;
	}
	CTask_LEECHESEND() : CTask(12, timeGetTime())
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_LEECHESEND() {}
};
}

// OFFSET: 0x005AABA9
// FUNCTION: fn_09346
bool ESTATE_LEECHESEND::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	if (in_cpActor->GetType() == NPC_MOB_TYPE && static_cast<CNPC*>(in_cpActor)->IsMustDamageOne(0, 1))
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// OFFSET: 0x005AB20F
// FUNCTION: fn_09367
void ESTATE_LEECHESEND::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_LEECHESEND));
}

// OFFSET: 0x005AA682
// FUNCTION: fn_09322
void ESTATE_LEECHESEND::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(12);
}

namespace
{
class CTask_WEAPONBLOCKING : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9E92
	// FUNCTION: fn_09296
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -3);
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp <= 0)
		{
			in_cpActor->UpdateEffectiveTime(337, 0);
			return true;
		}
		m_Time += 5000;
		return false;
	}
	CTask_WEAPONBLOCKING() : CTask(13, timeGetTime())
	{
		m_Time = timeGetTime() + 5000;
	}
	virtual ~CTask_WEAPONBLOCKING() {}
};
}

// OFFSET: 0x005ABAA8
// FUNCTION: fn_09385
void ESTATE_WEAPONBLOCKING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_WEAPONBLOCKING));
}

// OFFSET: 0x005AAA9E
// FUNCTION: fn_09341
void ESTATE_WEAPONBLOCKING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(13);
	in_cpActor->ResetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 0);
	in_cpActor->ResetEffective(EFST_WEAPONBLOCK_ON, 0);
}

// OFFSET: 0x005ABB39
// FUNCTION: fn_09386
void ESTATE_WEAPONBLOCKING_POSTDELAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->NotifyUseSkill(SKID_GC_WEAPONBLOCKING, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), 1, true);
		in_cpActor->SetEffective(EFST_WEAPONBLOCK_ON, 10000, 1, 0, 0, 0);
	}
}

// OFFSET: 0x005AAF8A
// FUNCTION: fn_09358
void ESTATE_CLOAKINGEXCEED::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_SET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005AA4ED
// FUNCTION: fn_09313
void ESTATE_CLOAKINGEXCEED::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_RESET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005AB144
// FUNCTION: fn_09362
void ESTATE_HALLUCINATIONWALK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CCharBuff& buff = (static_cast<CActor*>(in_cpActor)->m_charBuff2);
	buff.UpdateParameterValue(VAR_BASICAVOIDANCE, in_Val2);
	buff.m_immuneMagic.percent += in_Val3;
}

// OFFSET: 0x005AA5BB
// FUNCTION: fn_09318
void ESTATE_HALLUCINATIONWALK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, -in_Val2);
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).m_immuneMagic.percent -= in_Val3;
	in_cpActor->SetEffective(EFST_HALLUCINATIONWALK_POSTDELAY, 25000, 50, 0, 0, 0);
}

// OFFSET: 0x005AB16F
// FUNCTION: fn_09363
void ESTATE_HALLUCINATIONWALK_POSTDELAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// FOLDED: fn_09218
void ESTATE_HALLUCINATIONWALK_POSTDELAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// FOLDED: fn_09134
void ESTATE_GN_CARTBOOST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}


namespace
{
class CTask_OVERHEAT_LIMITPOINT : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9AE7
	// FUNCTION: fn_09291
	virtual bool operator()(CActor* in_cpActor)
	{
		int point = in_cpActor->GetEffective(EFST_OVERHEAT_LIMITPOINT, 1);
		int lastTime = in_cpActor->GetEffective(EFST_OVERHEAT_LIMITPOINT, 0);
		unsigned long now = timeGetTime();
		if (point > 0 && now - lastTime > 10000)
		{
			in_cpActor->UpdateEffective(EFST_OVERHEAT_LIMITPOINT, -1, 1);
			if (in_cpActor->GetEffective(EFST_OVERHEAT, 0) != 0)
			{
				ZC_OVERHEAT_POINT packet = { 0 };
				packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE3;
				packet.index = EFST_OVERHEAT;
				packet.TotalMS = 9999;
				packet.RemainMS = 9999;
				packet.AID = in_cpActor->GetAccountID();
				packet.state = true;
				packet.val[0] = point - 1;
				packet.val[1] = 0;
				packet.val[2] = 0;
				in_cpActor->Send(sizeof(packet), (char*)&packet);
			}
		}
		m_Time += 1000;
		return false;
	}
	CTask_OVERHEAT_LIMITPOINT() : CTask(14, timeGetTime())
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_OVERHEAT_LIMITPOINT() {}
};
}

// OFFSET: 0x005AB655
// FUNCTION: fn_09375
void ESTATE_OVERHEAT_LIMITPOINT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_OVERHEAT_LIMITPOINT));
}

// OFFSET: 0x005AA858
// FUNCTION: fn_09332
void ESTATE_OVERHEAT_LIMITPOINT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(14);
}

namespace
{
class CTask_OVERHEAT : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9A5C
	// FUNCTION: fn_09290
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetEffective(EFST_OVERHEAT_LIMITPOINT, 1) <= 0)
		{
			in_cpActor->UpdateEffectiveTime(373, 0);
			return true;
		}
		int maxHP = 0;
		int hp = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->GetParameterValue(VAR_HP, hp);
		int damage = maxHP / 100;
		if (hp - damage <= 1)
			damage = hp - 1;
		in_cpActor->UpdateParameterValue(VAR_HP, -damage);
		m_Time += 1000;
		return false;
	}
	CTask_OVERHEAT() : CTask(15, timeGetTime())
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_OVERHEAT() {}
};
}

// OFFSET: 0x005AB5C4
// FUNCTION: fn_09374
void ESTATE_OVERHEAT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_OVERHEAT));
}

// OFFSET: 0x005AA847
// FUNCTION: fn_09331
void ESTATE_OVERHEAT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(15);
}

// OFFSET: 0x005AACC0
// FUNCTION: fn_09349
bool ESTATE_SHAPESHIFT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	in_cpActor->GetParameterValue(VAR_CURRENTSTATE, io_val3);
	return true;
}

// OFFSET: 0x005AB828
// FUNCTION: fn_09379
void ESTATE_SHAPESHIFT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_CURRENTSTATE, in_Val2);
}

// OFFSET: 0x005AA8F9
// FUNCTION: fn_09335
void ESTATE_SHAPESHIFT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	int property = PROPERTY_NOTHING;
	in_cpActor->GetParameterValue(VAR_CURRENTSTATE, property);
	if (property == in_Val2)
		in_cpActor->UpdateParameterValue(VAR_CURRENTSTATE, in_Val3);
}

// OFFSET: 0x005AB195
// FUNCTION: fn_09364
void ESTATE_INFRAREDSCAN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
}

// OFFSET: 0x005AA606
// FUNCTION: fn_09319
void ESTATE_INFRAREDSCAN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
}

// OFFSET: 0x005AAE60
// FUNCTION: fn_09355
void ESTATE_ANALYZE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(SKID_NC_ANALYZE, 9999, -in_Val2);
		((CPC*)in_cpActor)->m_pcBattle.SetMDEFPercentInfo(SKID_NC_ANALYZE, 9999, -in_Val2);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		((CNPC*)in_cpActor)->SetDEFPercentInfo(SKID_NC_ANALYZE, 9999, -in_Val2);
		((CNPC*)in_cpActor)->SetMDEFPercentInfo(SKID_NC_ANALYZE, 9999, -in_Val2);
	}
}

// OFFSET: 0x005AA445
// FUNCTION: fn_09310
void ESTATE_ANALYZE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPCBattle& battle = ((CPC*)in_cpActor)->m_pcBattle;
		battle.ResetDEFPercentInfo(SKID_NC_ANALYZE);
		battle.ResetMDEFPercentInfo(SKID_NC_ANALYZE);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(SKID_NC_ANALYZE);
		((CNPC*)in_cpActor)->ResetMDEFPercentInfo(SKID_NC_ANALYZE);
	}
}

namespace
{
class CTask_MAGNETICFIELD : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9A34
	// FUNCTION: fn_09289
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_SP);
		m_Time += 1000;
		return false;
	}
	CTask_MAGNETICFIELD(const int in_SP) : CTask(16, timeGetTime())
	{
		m_SP = in_SP;
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_MAGNETICFIELD() {}
private:
	int m_SP;
};
}

// OFFSET: 0x005AB331
// FUNCTION: fn_09369
void ESTATE_MAGNETICFIELD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_MAGNETICFIELD(in_Val2)));
}

// OFFSET: 0x005AA6A4
// FUNCTION: fn_09324
void ESTATE_MAGNETICFIELD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->DeleteSchedule(16);
}

// OFFSET: 0x005AB52F
// FUNCTION: fn_09372
void ESTATE_NEUTRALBARRIER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPCBattle& battle = ((CPC*)in_cpActor)->m_pcBattle;
		battle.SetDEFPercentInfo(SKID_NC_NEUTRALBARRIER, 9999, in_Val2);
		battle.SetMDEFPercentInfo(SKID_NC_NEUTRALBARRIER, 9999, in_Val2);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		((CNPC*)in_cpActor)->SetDEFPercentInfo(SKID_NC_NEUTRALBARRIER, 9999, in_Val2);
		((CNPC*)in_cpActor)->SetMDEFPercentInfo(SKID_NC_NEUTRALBARRIER, 9999, in_Val2);
	}
}

// OFFSET: 0x005AA751
// FUNCTION: fn_09327
void ESTATE_NEUTRALBARRIER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPCBattle& battle = ((CPC*)in_cpActor)->m_pcBattle;
		battle.ResetDEFPercentInfo(SKID_NC_NEUTRALBARRIER);
		battle.ResetMDEFPercentInfo(SKID_NC_NEUTRALBARRIER);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(SKID_NC_NEUTRALBARRIER);
		((CNPC*)in_cpActor)->ResetMDEFPercentInfo(SKID_NC_NEUTRALBARRIER);
	}
}

// FOLDED: fn_09354
void ESTATE_NEUTRALBARRIER_MASTER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005AA7AA
// FUNCTION: fn_09328
void ESTATE_NEUTRALBARRIER_MASTER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	if (in_cpActor->GetType() == PC_TYPE)
		((CPC*)in_cpActor)->m_pcSkill.DestroyPlayingSkill();
}

namespace
{
class CTask_STEALTHFIELD_MASTER : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9D0A
	// FUNCTION: fn_09294
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxSP = 0;
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		in_cpActor->GetParameterValue(VAR_SP, sp);
		int needSP = (int)max(1.0, maxSP * 0.01);
		if (sp < needSP)
		{
			in_cpActor->UpdateEffectiveTime(380, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(VAR_SP, -needSP);
		m_Time += m_Interval;
		return false;
	}
	CTask_STEALTHFIELD_MASTER(const int in_Interval) : CTask(17, timeGetTime())
	{
		m_Interval = in_Interval;
		m_Time = timeGetTime() + m_Interval;
	}
	virtual ~CTask_STEALTHFIELD_MASTER() {}
private:
	int m_Interval;
};
}

// OFFSET: 0x005AB841
// FUNCTION: fn_09380
void ESTATE_STEALTHFIELD_MASTER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_STEALTHFIELD_MASTER(in_Val2)));
}

// OFFSET: 0x005AA930
// FUNCTION: fn_09336
void ESTATE_STEALTHFIELD_MASTER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->DeleteSchedule(17);
	if (in_cpActor->GetType() == PC_TYPE)
		((CPC*)in_cpActor)->m_pcSkill.DestroyPlayingSkill();
}

// OFFSET: 0x005AAFEA
// FUNCTION: fn_09361
void ESTATE_FIXEDCASTINGTM_REDUCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	if (in_Val2 != 0)
	{
		std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(identity, CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), in_Val2));
		in_cpActor->FixedSKcastingTMPropertyAmountAdd(item);
	}
	else if (in_Val3 != 0)
	{
		std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(identity, CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), in_Val3));
		in_cpActor->FixedSKcastingTMPropertyPermillAdd(item);
	}
}

// OFFSET: 0x005AA54A
// FUNCTION: fn_09316
void ESTATE_FIXEDCASTINGTM_REDUCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	if (in_Val2 != 0)
		in_cpActor->FixedSKcastingTMPropertyAmountRemove(identity);
	else if (in_Val3 != 0)
		in_cpActor->FixedSKcastingTMPropertyPermillRemove(identity);
}

// OFFSET: 0x005AAD84
// FUNCTION: fn_09353
void ESTATE_AB_SECRAMENT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(identity, CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), -10 * in_Val2));
	in_cpActor->FixedSKcastingTMPropertyPermillAdd(item);
}

// OFFSET: 0x005AA402
// FUNCTION: fn_09309
void ESTATE_AB_SECRAMENT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	in_cpActor->FixedSKcastingTMPropertyPermillRemove(identity);
}

// OFFSET: 0x005AB1AD
// FUNCTION: fn_09365
void ESTATE_LAUDAAGNUS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val2);
}

// OFFSET: 0x005AA61E
// FUNCTION: fn_09320
void ESTATE_LAUDAAGNUS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val2);
}

// FOLDED: fn_02140
bool ESTATE_LAUDARAMUS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	int level = in_cpActor->GetEffective(m_EfstID, 0);
	if (level > 0)
	{
		if (level > io_Val1)
			return false;
		in_cpActor->ResetEffective(m_EfstID, 0);
	}
	return true;
}

// OFFSET: 0x005AB1C6
// FUNCTION: fn_09366
void ESTATE_LAUDARAMUS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	// 0x5ab1c6: the item server's player gets the amount (command 35), no status timer any more
	CITZMsg msg;
	msg.m_command = SF_AddDamage_CRI;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005AA639
// FUNCTION: fn_09321
void ESTATE_LAUDARAMUS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;	// 0x5aa639
	msg.m_command = SF_SubDamage_CRI;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005AABFA
// FUNCTION: fn_09347
bool ESTATE_MARSHOFABYSS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// OFFSET: 0x005AA254
// FUNCTION: fn_09307
float ESTATE_MARSHOFABYSS::GetReductionPercentAGIDEXForMonster(int in_Level) const
{
	static CSkillTypeInfo2* cpSK_WL_MARSHOFABYSS = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_MARSHOFABYSS);
	static STRUCT_SK_INTVALUE* ReductionPercentAGIDEXForMonsterTbl = (STRUCT_SK_INTVALUE*)cpSK_WL_MARSHOFABYSS->GetInfo(10010);
	return (float)(ReductionPercentAGIDEXForMonsterTbl)->value.GetValue(in_Level - 1);
}

// OFFSET: 0x005AA32B
// FUNCTION: fn_09308
float ESTATE_MARSHOFABYSS::GetReductionPercentAGIDEXForPlayer(int in_Level) const
{
	static CSkillTypeInfo2* cpSK_WL_MARSHOFABYSS = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_MARSHOFABYSS);
	static STRUCT_SK_INTVALUE* ReductionPercentAGIDEXForPlayerTbl = (STRUCT_SK_INTVALUE*)cpSK_WL_MARSHOFABYSS->GetInfo(10010);
	return (float)(ReductionPercentAGIDEXForPlayerTbl)->value.GetValue(in_Level - 1);
}

// OFFSET: 0x005AB3D0
// FUNCTION: fn_09370
void ESTATE_MARSHOFABYSS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_WL_MARSHOFABYSS, VAR_BASICAVOIDANCE, 9999, -in_Val2);
	int agi = 0;
	int dex = 0;
	in_cpActor->GetParameterValue(VAR_AGI, agi);
	in_cpActor->GetParameterValue(VAR_DEX, dex);
	float percent;
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(SKID_WL_MARSHOFABYSS, 9999, -in_Val2);
		((CPC*)in_cpActor)->m_pcBattle.SetMDEFPercentInfo(SKID_WL_MARSHOFABYSS, 9999, -in_Val2);
		percent = GetReductionPercentAGIDEXForPlayer(in_Val1) / 100.0f;
	}
	else
	{
		((CNPC*)in_cpActor)->SetDEFPercentInfo(SKID_WL_MARSHOFABYSS, 9999, -in_Val2);
		((CNPC*)in_cpActor)->SetMDEFPercentInfo(SKID_WL_MARSHOFABYSS, 9999, -in_Val2);
		percent = GetReductionPercentAGIDEXForMonster(in_Val1) / 100.0f;
	}
	int dexAmount = (int)(dex * percent);
	int agiAmount = (int)(agi * percent);
	in_cpActor->OnChangeStatusAmount(SKID_WL_MARSHOFABYSS, VAR_AGI, in_Time, -agiAmount);
	in_cpActor->OnChangeStatusAmount(SKID_WL_MARSHOFABYSS, VAR_DEX, in_Time, -dexAmount);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005AA6BD
// FUNCTION: fn_09325
void ESTATE_MARSHOFABYSS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->ResetStatusAmount(SKID_WL_MARSHOFABYSS, 0);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPCBattle& battle = ((CPC*)in_cpActor)->m_pcBattle;
		battle.ResetDEFPercentInfo(SKID_WL_MARSHOFABYSS);
		battle.ResetMDEFPercentInfo(SKID_WL_MARSHOFABYSS);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(SKID_WL_MARSHOFABYSS);
		((CNPC*)in_cpActor)->ResetMDEFPercentInfo(SKID_WL_MARSHOFABYSS);
	}
}

// OFFSET: 0x005AAAD5
// FUNCTION: fn_09342
bool ESTATE_ASSUMPTIO2::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_KYRIE, 0);
	in_cpActor->ResetEffective(EFST_BARRIER, 0);
	in_cpActor->ResetEffective(EFST_KAITE, 0);
	return true;
}

// OFFSET: 0x005AAEDD
// FUNCTION: fn_09356
void ESTATE_ASSUMPTIO2::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetOnShowEFST(0x800);
}

// OFFSET: 0x005AA49E
// FUNCTION: fn_09311
void ESTATE_ASSUMPTIO2::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (!in_cpActor->GetEffective(EFST_ASSUMPTIO, 0))
		in_cpActor->SetOffShowEFST(0x800);
}

namespace
{
class CTask_RA_CAMOUFLAGE : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005A9C88
	// FUNCTION: fn_09293
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_SP <= 0)
		{
			in_cpActor->ResetEffective(EFST_CAMOUFLAGE, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(VAR_SP, -m_SP);
		if (in_cpActor->GetEffective(EFST_CAMOUFLAGE, 2) < 10)
			in_cpActor->UpdateEffective(EFST_CAMOUFLAGE, 1, 2);
		m_Time += 1000;
		return false;
	}
	CTask_RA_CAMOUFLAGE(const int in_SP) : CTask(80, timeGetTime())
	{
		m_SP = in_SP;
	}
	virtual ~CTask_RA_CAMOUFLAGE() {}
private:
	int m_SP;
};
}

// OFFSET: 0x005AAB10
// FUNCTION: fn_09343
bool ESTATE_CAMOUFLAGE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	io_val3 = 0;
	return true;
}

// OFFSET: 0x005AAEF4
// FUNCTION: fn_09357
void ESTATE_CAMOUFLAGE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_RA_CAMOUFLAGE(in_Val2)));
}

// OFFSET: 0x005AA4CB
// FUNCTION: fn_09312
void ESTATE_CAMOUFLAGE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(80);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005AACE9
// FUNCTION: fn_09350
bool ESTATE_STASIS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_STASIS, 0))
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// ICF-folded into the keeper named on each line: the base linker kept one copy, the logic is the keeper's (#304)
// FOLDED: fn_09134
void ESTATE_BANDING_DEFENCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_GN_CARTBOOST@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// FOLDED: fn_00643
void ESTATE_LIGHTNINGWALK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE@@
{}

// FOLDED: fn_00642
void ESTATE_LIGHTNINGWALK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE@@
{}

// FOLDED: fn_09345
bool ESTATE_TOXIN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_PYREXIA@@
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// FOLDED: fn_09345
bool ESTATE_PARALYSE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_PYREXIA@@
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// FOLDED: fn_09345
bool ESTATE_VENOMBLEED::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_PYREXIA@@
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// FOLDED: fn_09345
bool ESTATE_MAGICMUSHROOM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_PYREXIA@@
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// OFFSET: 0x005AAB60
// FUNCTION: fn_09345
bool ESTATE_DEATHHURT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_PYREXIA@@
{
	if (in_cpActor->GetEffective(EFST_REFRESH, 0))
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	in_cpActor->ResetAllEffective(7);
	return true;
}

// FOLDED: fn_00642
void ESTATE_WEAPONBLOCKING_POSTDELAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE@@
{}

// OFFSET: 0x005AAE4B
// FUNCTION: fn_09354
void ESTATE_ACCELERATION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_NEUTRALBARRIER_MASTER@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005A55D1
// FUNCTION: fn_09134
void ESTATE_ACCELERATION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_GN_CARTBOOST@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// FOLDED: fn_00643
void ESTATE_HOVERING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE@@
{}

// FOLDED: fn_00642
void ESTATE_HOVERING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE@@
{}

// FOLDED: fn_02140
bool ESTATE_LAUDAAGNUS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_LAUDARAMUS@@
{
	int level = in_cpActor->GetEffective(m_EfstID, 0);
	if (level > 0)
	{
		if (level > io_Val1)
			return false;
		in_cpActor->ResetEffective(m_EfstID, 0);
	}
	return true;
}

// FOLDED: fn_00643
void ESTATE_SPORE_EXPLOSION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE@@
{}

void ESTATE_MACRO_PERMIT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE@@
{}

// FOLDED: fn_00643
void ESTATE_CIRCLE_OF_FIRE_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE@@
{}

// FOLDED: fn_00642
void ESTATE_CIRCLE_OF_FIRE_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE@@
{}

// FOLDED: fn_00643
void ESTATE_STYLE_CHANGE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE@@
{}

// FOLDED: fn_00642
void ESTATE_STYLE_CHANGE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE@@
{}

// folded in the base build, bytes read from its twin
// FOLDED: fn_00642
__declspec(noinline) void CActor::OnChangeStatusAmount(int, unsigned short, unsigned long, int)
{
}

// FOLDED: fn_00642
__declspec(noinline) void CActor::SkillUseAck(unsigned short, unsigned short, bool, unsigned char)
{
}

// FOLDED: fn_00643
__declspec(noinline) void CActor::DetectHidingCharacter(int, SKILLATTACK_MSG*, int, int, int)
{
}

// FOLDED: fn_00642
__declspec(noinline) void CNPC::OpSKToSelf_SKID_MER_MAGNIFICAT(int, int, int, int)
{
}
