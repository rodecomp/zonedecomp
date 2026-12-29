// The functions of ASB7's own effect states (EStateTypeInfoAsb7.h), included by
// EStateTypeInfo.cpp after EStateTypeInfoAsb6.inc. Read from ASB7 (addresses at the functions); local names are ours.

#include "../shared/AegisChanges.h"
#include "ScriptFunc.h"
#include <time.h>

void SendPacket_ZC_NOTIFY_ACT(CCharacter*, unsigned long, unsigned long, unsigned long, int, int, int, short, unsigned char, int);  // CharSkill.cpp

namespace
{
// 0x43de3c: the catnip powder's sleepiness ends when its skill or its cell is left
class CTask_CATNIPPOWDER : public ActorScheduler::CTask
{
public:
	const unsigned long m_SkillAID;

	CTask_CATNIPPOWDER(unsigned long in_SkillAID) : CTask(0x7d, timeGetTime()), m_SkillAID(in_SkillAID)
	{
		m_Time = timeGetTime() + 500;
	}
	virtual ~CTask_CATNIPPOWDER() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		int xPos;
		int yPos;
		if (CCharacterMgr::GetObj()->FindCharacter(m_SkillAID, 3) != NULL)
		{
			xPos = 0;
			yPos = 0;
			in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
			in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
			if (CCharacterMgr::GetObj()->GetSkillByJob(0x106, xPos, yPos, in_cpActor->GetMapRes()) != NULL)
			{
				m_Time += 500;
				return false;
			}
		}
		in_cpActor->UpdateEffectiveTime(EFST_CATNIPPOWDER, 0);
		return true;
	}
};

// 0x43def8: every second 100 poison damage from the one who twisted the roots
class CTask_SV_ROOTTWIST : public ActorScheduler::CTask
{
public:
	const unsigned long m_CreatorAID;

	CTask_SV_ROOTTWIST(unsigned long in_CreatorAID) : CTask(0x7a, timeGetTime()), m_CreatorAID(in_CreatorAID)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_SV_ROOTTWIST() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(m_CreatorAID, 0);
		if (creator == NULL)
			return true;

		SKILLATTACK_MSG msg;
		msg.SKID = 5030;
		msg.srcAID = in_cpActor->GetAccountID();
		msg.targetAID = in_cpActor->GetAccountID();
		msg.msgtype = 1;
		msg.m_SKLevel = -1;
		msg.actionType = ACTION_SPLASH;
		msg.Property = 5;
		msg.par1 = 100;
		int xPos = 0;
		int yPos = 0;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		msg.m_Cell1 = (short)xPos;
		msg.m_Cell2 = (short)yPos;
		static_cast<CActor*>(creator)->SkillAttack(&msg, 100, 100, false);
		m_Time += 1000;
		return false;
	}
};

// 0x43dda5: val1 percent of the max HP every second
class CTask_BITESCAR : public ActorScheduler::CTask
{
public:
	const int m_Percent;

	CTask_BITESCAR(int in_Percent) : CTask(0x7b, timeGetTime()), m_Percent(in_Percent) { m_Time = timeGetTime() + 1000; }
	virtual ~CTask_BITESCAR() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		int hp = 0;
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		int damage = (int)(m_Percent / 100.0 * maxHP);
		damage = damage > hp ? hp : damage;
		if (damage > 0)
			in_cpActor->UpdateParameterValue(VAR_HP, -damage);
		in_cpActor->OnShowEffect3(0x293, damage);
		m_Time += 1000;
		return false;
	}
};

// 0x43debf
class CTask_FRESHSHRIMP : public ActorScheduler::CTask
{
public:
	const int m_Interval;
	const int m_Amount;

	CTask_FRESHSHRIMP(int in_Interval, int in_Amount)
		: CTask(0x7c, timeGetTime()), m_Interval(in_Interval), m_Amount(in_Amount)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_FRESHSHRIMP() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		static_cast<CPC*>(in_cpActor)->NotifyRecoveryValue(5, m_Amount, maxHP);
		m_Time += m_Interval;
		return false;
	}
};

// 0x440308
class CTask_SP_SOULCOLLECT : public ActorScheduler::CTask
{
public:
	const int m_Interval;

	CTask_SP_SOULCOLLECT(int in_Interval) : CTask(0x86, timeGetTime()), m_Interval(in_Interval)
	{
		m_Time = timeGetTime() + m_Interval;
	}
	virtual ~CTask_SP_SOULCOLLECT() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		static_cast<CPC*>(in_cpActor)->m_pcSkill.AddSoul();
		m_Time += m_Interval;
		return false;
	}
};

// 0x440329: every three seconds, as long as the one who united the souls is within 11 cells
class CTask_SP_SOULUNITY : public ActorScheduler::CTask
{
public:
	const int m_Amount;
	const int m_Val2;

	CTask_SP_SOULUNITY(int in_Amount, int in_Val2) : CTask(0x87, timeGetTime()), m_Amount(in_Amount), m_Val2(in_Val2)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_SP_SOULUNITY() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->IsRightProperty(PROPERTY_UNDEAD) == 0 && in_cpActor->GetEffective(EFST_BERSERK, 0) == 0)
		{
			const unsigned long creatorAID = in_cpActor->GetEffective(EFST_SOULUNITY, 2);
			CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(creatorAID, 0);
			if (creator == NULL)
			{
				in_cpActor->ResetEffective(EFST_SOULUNITY, 0);
				return true;
			}
			if (creator->IsMyArea(in_cpActor, 11) == 0)
			{
				in_cpActor->ResetEffective(EFST_SOULUNITY, 0);
				return true;
			}
			static_cast<CPC*>(in_cpActor)->NotifyRecoveryValue(5, m_Amount, (int)in_cpActor->GetParameterValue64(VAR_MAXHP));
		}
		m_Time += 3000;
		return false;
	}
};

#pragma pack(push, 1)
struct PACKET_ZC_DIMENSION  // name ours
{
	short PacketType;
	unsigned long AID;
	short state;
	short unused;
};
#pragma pack(pop)

}

// 0x44094f; PCFormula_CommonSupport.cpp calls it too
// OFFSET: 0x0044094F
// FUNCTION: fn_02074
void SendDimension(CActor* in_cpActor)
{
	short state = 0;
	if (in_cpActor->GetEffective(EFST_DIMENSION2, 0) > 0)
		state = 1;
	if (in_cpActor->GetEffective(EFST_DIMENSION2, 1) > 0)
		state = 2;
	PACKET_ZC_DIMENSION packet = { 0 };
	packet.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
	packet.AID = in_cpActor->GetAccountID();
	packet.state = state;
	packet.unused = 0;
	in_cpActor->Send(sizeof(packet), (char*)&packet);
	in_cpActor->MultiCast((char*)&packet, sizeof(packet));
}

namespace
{
// 0x44145e: val1 percent of the max HP every second
class CTask_GRADUAL_GRAVITY : public ActorScheduler::CTask
{
public:
	const int m_Percent;

	CTask_GRADUAL_GRAVITY(int in_Percent) : CTask(0x83, timeGetTime()), m_Percent(in_Percent) { m_Time = timeGetTime() + 1000; }
	virtual ~CTask_GRADUAL_GRAVITY() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		const int damage = (int)(m_Percent / 100.0 * maxHP);
		if (damage > 0)
			in_cpActor->UpdateParameterValue(VAR_HP, -damage);
		m_Time += 1000;
		return false;
	}
};

// 0x441ca0: a normal attack was taken: val2 SP
void NormalAttackedSP(CCharacter* in_cpChar)
{
	const int amount = in_cpChar->GetEffective(EFST_NORMAL_ATKED_SP, 1);
	if (amount != 0)
		in_cpChar->UpdateParameterValue(VAR_SP, amount);
}

// 0x5a7a24: the skills Adaptation makes cheaper
std::vector<int> GetAdaptationSkills()
{
	std::vector<int> skills;
	skills.push_back(330);
	skills.push_back(317);
	skills.push_back(329);
	skills.push_back(321);
	skills.push_back(327);
	skills.push_back(320);
	skills.push_back(328);
	skills.push_back(322);
	skills.push_back(325);
	skills.push_back(319);
	skills.push_back(307);
	skills.push_back(310);
	skills.push_back(313);
	skills.push_back(312);
	skills.push_back(311);
	skills.push_back(306);
	skills.push_back(309);
	skills.push_back(308);
	return skills;
}
}

// 0x43ef73
// OFFSET: 0x0043EF73
// FUNCTION: fn_01993
void ESTATE_SUHIDE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_HideFromMonster.Set(SKID_SU_HIDE);
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_SU_HIDE);
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_SU_HIDE);
	in_cpActor->m_fvarb_ItemUseBlock.Set(SKID_SU_HIDE);
	in_cpActor->m_fvarb_ItemMoveBlock.Set(SKID_SU_HIDE);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(SKID_SU_HIDE);
}

// 0x43e7e2: used again it ends
// OFFSET: 0x0043E7E2
// FUNCTION: fn_01973
bool ESTATE_SUHIDE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) > 0)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return false;
	}
	return true;
}

// 0x43e609
// OFFSET: 0x0043E609
// FUNCTION: fn_01962
void ESTATE_SUHIDE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_HideFromMonster.Reset(SKID_SU_HIDE);
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_SU_HIDE);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_SU_HIDE);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(SKID_SU_HIDE);
	in_cpActor->m_fvarb_ItemMoveBlock.Reset(SKID_SU_HIDE);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(SKID_SU_HIDE);
}

// 0x43efce
// OFFSET: 0x0043EFCE
// FUNCTION: fn_01994
void ESTATE_SU_STOOP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_Magic_Damage_DEC_Percent.Set(SKID_SU_STOOP, in_Val1);
	in_cpActor->m_fvarmh_Physics_Damage_DEC_Percent.Set(SKID_SU_STOOP, in_Val1);
}

// 0x43e664
// OFFSET: 0x0043E664
// FUNCTION: fn_01963
void ESTATE_SU_STOOP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_Magic_Damage_DEC_Percent.Reset(SKID_SU_STOOP);
	in_cpActor->m_fvarmh_Physics_Damage_DEC_Percent.Reset(SKID_SU_STOOP);
}

// 0x43e94a: val2 and val3 are two numbers each: item and base attack less, two values of the item server more
// OFFSET: 0x0043E94A
// FUNCTION: fn_01976
void ESTATE_CATNIPPOWDER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int itemATK = (unsigned short)(in_Val2 >> 16);
	const int baseATK = (unsigned short)in_Val2;
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(SKID_SU_CN_POWDERING, 50);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_HPACCELERATION;
	msg.m_amount = (in_Val3 >> 16) & 0xffffU;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	msg.m_statusID = VAR_SPACCELERATION;
	msg.m_amount = in_Val3 & 0xffffU;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(SKID_SU_CN_POWDERING, -itemATK);
	in_cpActor->UpdateParameterValue(VAR_MAGICATKPERCENT, -baseATK);
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_CATNIPPOWDER(in_Val1)));
}

// 0x43e706
// OFFSET: 0x0043E706
// FUNCTION: fn_01967
bool ESTATE_CATNIPPOWDER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	int monsterClass = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, monsterClass);
	return monsterClass != 1;
}

// 0x43e215
// OFFSET: 0x0043E215
// FUNCTION: fn_01945
void ESTATE_CATNIPPOWDER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(SKID_SU_CN_POWDERING);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(SKID_SU_CN_POWDERING);
	in_cpActor->UpdateParameterValue(VAR_MAGICATKPERCENT, in_Val2 & 0xffffU);
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_HPACCELERATION;
	msg.m_amount = (in_Val3 >> 16) & 0xffffU;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	msg.m_statusID = VAR_SPACCELERATION;
	msg.m_amount = in_Val3 & 0xffffU;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	in_cpActor->DeleteSchedule(0x7d);
}

// 0x43effd
// OFFSET: 0x0043EFFD
// FUNCTION: fn_01995
void ESTATE_SV_ROOTTWIST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_SV_ROOTTWIST(in_Val1)));
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_SU_SV_ROOTTWIST);
}

// 0x43e68c
// OFFSET: 0x0043E68C
// FUNCTION: fn_01964
void ESTATE_SV_ROOTTWIST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(0x7a);
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_SU_SV_ROOTTWIST);
}

// 0x43e895
// OFFSET: 0x0043E895
// FUNCTION: fn_01975
void ESTATE_BITESCAR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetHandicapState(BODY_STUN, in_cpActor, 1000, 300, 2000, 0, 0);
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_BITESCAR(in_Val1)));
}

// 0x43e6ee
// OFFSET: 0x0043E6EE
// FUNCTION: fn_01966
bool ESTATE_BITESCAR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetEffectiveInfo(m_EfstID) == NULL;
}

// 0x43e204
// OFFSET: 0x0043E204
// FUNCTION: fn_01944
void ESTATE_BITESCAR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(0x7b);
}

// 0x43e81a
// OFFSET: 0x0043E81A
// FUNCTION: fn_01974
void ESTATE_ARCLOUSEDASH::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, in_Val1);
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Set(SKID_SU_ARCLOUSEDASH, 25);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	if (in_Val2 > 0)
	{
		CITZMsg msg;
		msg.m_command = SF_AddRangeAttackDamage;
		msg.m_pad0 = 1;
		msg.m_statusID = in_Val2;
		in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	}
}

// 0x43e6b1
// OFFSET: 0x0043E6B1
// FUNCTION: fn_01965
bool ESTATE_ARCLOUSEDASH::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	EFFECTIVE_INFO* info = in_cpActor->GetEffectiveInfo(m_EfstID);
	if (info != NULL)
	{
		if (info->val[0] <= io_Val1)
			in_cpActor->ResetEffective(m_EfstID, 0);
		else
			return false;
	}
	return true;
}

// 0x43e185
// OFFSET: 0x0043E185
// FUNCTION: fn_01943
void ESTATE_ARCLOUSEDASH::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, -in_Val1);
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Reset(SKID_SU_ARCLOUSEDASH);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	if (in_Val2 > 0)
	{
		CITZMsg msg;
		msg.m_command = SF_AddRangeAttackDamage;
		msg.m_pad0 = 1;
		msg.m_statusID = -in_Val2;
		in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	}
}

// 0x43ee61
// OFFSET: 0x0043EE61
// FUNCTION: fn_01986
void ESTATE_SHRIMP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(SKID_SU_FRESHSHRIMP, in_Val2);
	in_cpActor->UpdateParameterValue(VAR_MAGICATKPERCENT, in_Val2);
}

// 0x43e508
// OFFSET: 0x0043E508
// FUNCTION: fn_01955
void ESTATE_SHRIMP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(SKID_SU_FRESHSHRIMP);
	in_cpActor->UpdateParameterValue(VAR_MAGICATKPERCENT, -in_Val2);
}

// 0x441c47
// OFFSET: 0x00441C47
// FUNCTION: fn_02163
void ESTATE_STONESKIN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarmh_Physics_Damage_DEC_Percent.Set(675, in_Val1);
	in_cpActor->m_fvarshistory_Magic_Damage_INC_Percent.Set(675, in_Val2);
}

// 0x4417b4
// OFFSET: 0x004417B4
// FUNCTION: fn_02138
void ESTATE_STONESKIN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarmh_Physics_Damage_DEC_Percent.Reset(675);
	in_cpActor->m_fvarshistory_Magic_Damage_INC_Percent.Reset(675);
}

// 0x441846 (one body for both)
// FOLDED: fn_02141
bool ESTATE_STONESKIN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) > io_Val1)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x44196c
// OFFSET: 0x0044196C
// FUNCTION: fn_02145
void ESTATE_ANTIMAGIC::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarmh_Physics_Damage_INC_Percent.Set(676, in_Val1);
	in_cpActor->m_fvarshistory_Magic_Damage_DEC_Percent.Set(676, in_Val2);
}

// 0x441546
// OFFSET: 0x00441546
// FUNCTION: fn_02118
void ESTATE_ANTIMAGIC::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarmh_Physics_Damage_INC_Percent.Reset(676);
	in_cpActor->m_fvarshistory_Magic_Damage_DEC_Percent.Reset(676);
}

// 0x441846 (one body for both)
// OFFSET: 0x00441846
// FUNCTION: fn_02141
bool ESTATE_ANTIMAGIC::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) > io_Val1)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x43e79e: a weaker one does not take a stronger one's place
// OFFSET: 0x0043E79E
// FUNCTION: fn_01971
bool ESTATE_SHRIMP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return true;
	}
	return false;
}

// 0x43e742
// OFFSET: 0x0043E742
// FUNCTION: fn_01969
bool ESTATE_FRESHSHRIMP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if ((in_cpActor->GetEffectState() & EFFECTSTATE_MADOGEAR) != 0)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 1) > io_Val2)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x43eb4f
// OFFSET: 0x0043EB4F
// FUNCTION: fn_01980
void ESTATE_FRESHSHRIMP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_FRESHSHRIMP(in_Val3, in_Val2)));
}

// 0x43e367
// OFFSET: 0x0043E367
// FUNCTION: fn_01949
void ESTATE_FRESHSHRIMP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(0x7c);
}

// 0x43ef47
// OFFSET: 0x0043EF47
// FUNCTION: fn_01992
void ESTATE_SPRITEMABLE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_MAXSPAMOUNT, in_Val2);
}

// 0x43e5d9
// OFFSET: 0x0043E5D9
// FUNCTION: fn_01961
void ESTATE_SPRITEMABLE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_MAXSPAMOUNT, -in_Val2);
}

// 0x43ed0c
// OFFSET: 0x0043ED0C
// FUNCTION: fn_01982
void ESTATE_HISS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Set(SKID_SU_HISS, in_Val3);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->SetEffective(EFST_HISS_AVOID, in_Val2, in_Val1, 0, 0, 0);
}

// 0x43e3cb
// OFFSET: 0x0043E3CB
// FUNCTION: fn_01951
void ESTATE_HISS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Reset(SKID_SU_HISS);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->ResetEffective(EFST_HISS_AVOID, 0);
}

// 0x43ed55
// OFFSET: 0x0043ED55
// FUNCTION: fn_01983
void ESTATE_HISS_AVOID::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_PLUSAVOIDSUCCESSVALUE;
	msg.m_amount = in_Val1;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43e405
// OFFSET: 0x0043E405
// FUNCTION: fn_01952
void ESTATE_HISS_AVOID::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_PLUSAVOIDSUCCESSVALUE;
	msg.m_amount = in_Val1;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43ed55
// FOLDED: fn_01983
void ESTATE_SPIRITOFLAND_POWDERING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_PLUSAVOIDSUCCESSVALUE;
	msg.m_amount = in_Val1;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43e405
// FOLDED: fn_01952
void ESTATE_SPIRITOFLAND_POWDERING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_PLUSAVOIDSUCCESSVALUE;
	msg.m_amount = in_Val1;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43ed9f: a player's DEF and MDEF become 0, the others lose half
// OFFSET: 0x0043ED9F
// FUNCTION: fn_01984
void ESTATE_NYANGGRASS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		in_cpActor->m_fvarmin_SetNumItemDEF.Set(SKID_SU_NYANGGRASS, 0);
		in_cpActor->m_fvarmin_SetNumItemMDEF.Set(SKID_SU_NYANGGRASS, 0);
	}
	else
	{
		in_cpActor->m_fvarm_Item_DEF_DEC_Percent.Set(SKID_SU_NYANGGRASS, 50);
		in_cpActor->m_fvarm_Item_MDEF_DEC_Percent.Set(SKID_SU_NYANGGRASS, 50);
	}
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MDEFPOWER, 0);
}

// 0x43e44f
// OFFSET: 0x0043E44F
// FUNCTION: fn_01953
void ESTATE_NYANGGRASS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		in_cpActor->m_fvarmin_SetNumItemDEF.Reset(SKID_SU_NYANGGRASS);
		in_cpActor->m_fvarmin_SetNumItemMDEF.Reset(SKID_SU_NYANGGRASS);
	}
	else
	{
		in_cpActor->m_fvarm_Item_DEF_DEC_Percent.Reset(SKID_SU_NYANGGRASS);
		in_cpActor->m_fvarm_Item_MDEF_DEC_Percent.Reset(SKID_SU_NYANGGRASS);
	}
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MDEFPOWER, 0);
}

// 0x43eab7
// OFFSET: 0x0043EAB7
// FUNCTION: fn_01977
void ESTATE_CHATTERING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetEffective(EFST_CHATTERING_OPT_ATK_MATK, in_Val1, 1, 0, 0, 0);
	in_cpActor->SetEffective(EFST_CHATTERING_OPT_HASTE, in_Val2, 1, 0, 0, 0);
}

// 0x43e2e7
// OFFSET: 0x0043E2E7
// FUNCTION: fn_01946
void ESTATE_CHATTERING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_CHATTERING_OPT_ATK_MATK, 0);
	in_cpActor->ResetEffective(EFST_CHATTERING_OPT_HASTE, 0);
}

// 0x43eafb
// OFFSET: 0x0043EAFB
// FUNCTION: fn_01978
void ESTATE_CHATTERING_OPT_ATK_MATK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, 100);
	in_cpActor->UpdateParameterValue(0xc8, 100);
}

// 0x43e315
// OFFSET: 0x0043E315
// FUNCTION: fn_01947
void ESTATE_CHATTERING_OPT_ATK_MATK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -100);
	in_cpActor->UpdateParameterValue(0xc8, -100);
}

// 0x43eb24
// OFFSET: 0x0043EB24
// FUNCTION: fn_01979
void ESTATE_CHATTERING_OPT_HASTE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Set(SKID_SU_CHATTERING, 100);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x43e33e
// OFFSET: 0x0043E33E
// FUNCTION: fn_01948
void ESTATE_CHATTERING_OPT_HASTE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Reset(SKID_SU_CHATTERING);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x43ef1c
// OFFSET: 0x0043EF1C
// FUNCTION: fn_01991
void ESTATE_SPIRITOFLAND_STEMSPEAR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Set(SKID_SU_SPIRITOFLAND, 100);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x43e5b0
// OFFSET: 0x0043E5B0
// FUNCTION: fn_01960
void ESTATE_SPIRITOFLAND_STEMSPEAR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_INC_Percent.Reset(SKID_SU_SPIRITOFLAND);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x43eeff
// OFFSET: 0x0043EEFF
// FUNCTION: fn_01990
void ESTATE_SPIRITOFLAND_ROOTTWIST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Set(SKID_SU_SV_ROOTTWIST, in_Val1);
}

// 0x43e596
// OFFSET: 0x0043E596
// FUNCTION: fn_01959
void ESTATE_SPIRITOFLAND_ROOTTWIST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Reset(SKID_SU_SV_ROOTTWIST);
}

// 0x43eee2
// OFFSET: 0x0043EEE2
// FUNCTION: fn_01989
void ESTATE_SPIRITOFLAND_NYANGGRASS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Set(SKID_SU_NYANGGRASS, in_Val1);
}

// 0x43e57c
// OFFSET: 0x0043E57C
// FUNCTION: fn_01958
void ESTATE_SPIRITOFLAND_NYANGGRASS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Reset(SKID_SU_NYANGGRASS);
}

// 0x43eea3
// OFFSET: 0x0043EEA3
// FUNCTION: fn_01988
void ESTATE_SPIRITOFLAND_METEOR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetAutoSpell2_MLEATKED(1, SKID_SU_SV_STEMSPEAR, in_Val1, in_Val2, 0);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetAutoSpell2_MAGATKED(1, SKID_SU_SV_STEMSPEAR, in_Val1, in_Val2, 0);
}

// 0x43e549
// OFFSET: 0x0043E549
// FUNCTION: fn_01957
void ESTATE_SPIRITOFLAND_METEOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetAutoSpell2_MLEATKED(1, SKID_SU_SV_STEMSPEAR, 0);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetAutoSpell2_MAGATKED(1, SKID_SU_SV_STEMSPEAR, 0);
}

namespace
{
// 0x43e11e
std::vector<int> GetGroomingHandicapStates()
{
	return { 3, 2, 1, 4, 8, 12, 6, 29, 34, 33 };
}
}

// 0x43ebe7: takes ten handicaps off (the list: 0x43e11e)
// OFFSET: 0x0043EBE7
// FUNCTION: fn_01981
void ESTATE_GROOMING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static const std::vector<int> states = GetGroomingHandicapStates();
	std::for_each(states.begin(), states.end(), [&](const int state)
	{
		if (in_cpActor->IsHandicapState(state))
			in_cpActor->ResetHandicapState(in_cpActor, state);
	});
	if (in_cpActor->GetEffective(EFST_MANDRAGORA, 0) != 0)
		in_cpActor->ResetEffective(EFST_MANDRAGORA, 0);
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
	msg.m_amount = 100;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43e378
// OFFSET: 0x0043E378
// FUNCTION: fn_01950
void ESTATE_GROOMING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
	msg.m_amount = 100;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43ee0f
// OFFSET: 0x0043EE0F
// FUNCTION: fn_01985
void ESTATE_PROTECTIONOFSHRIMP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_SPACCELERATION;
	msg.m_amount = in_Val1;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43e4b6
// OFFSET: 0x0043E4B6
// FUNCTION: fn_01954
void ESTATE_PROTECTIONOFSHRIMP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_SPACCELERATION;
	msg.m_amount = in_Val1;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x43ee94
// OFFSET: 0x0043EE94
// FUNCTION: fn_01987
void ESTATE_SOULATTACK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->NotifyAttackRange();
}

// 0x43e53a
// OFFSET: 0x0043E53A
// FUNCTION: fn_01956
void ESTATE_SOULATTACK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->NotifyAttackRange();
}

// The light states: more damage of the kick or the falling star; only one of them at a time
// 0x441282
// OFFSET: 0x00441282
// FUNCTION: fn_02104
void ESTATE_LIGHTOFMOON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_SJ_FULLMOONKICK, in_Val1, 1);
}

// 0x440e25
// OFFSET: 0x00440E25
// FUNCTION: fn_02091
bool ESTATE_LIGHTOFMOON::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(EFST_LIGHTOFSUN, 0);
		in_cpActor->ResetEffective(EFST_LIGHTOFSTAR, 0);
		in_cpActor->ResetEffective(EFST_LIGHTOFMOON, 0);
		return true;
	}
	return false;
}

// 0x440b89
// OFFSET: 0x00440B89
// FUNCTION: fn_02080
void ESTATE_LIGHTOFMOON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_SJ_FULLMOONKICK, -in_Val1, 1);
}

// 0x4412e6
// OFFSET: 0x004412E6
// FUNCTION: fn_02106
void ESTATE_LIGHTOFSUN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_SJ_SOLARBURST, in_Val1, 1);
}

// 0x440ef9
// OFFSET: 0x00440EF9
// FUNCTION: fn_02093
bool ESTATE_LIGHTOFSUN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(EFST_LIGHTOFMOON, 0);
		in_cpActor->ResetEffective(EFST_LIGHTOFSUN, 0);
		in_cpActor->ResetEffective(EFST_LIGHTOFSTAR, 0);
		return true;
	}
	return false;
}

// 0x440bf1
// OFFSET: 0x00440BF1
// FUNCTION: fn_02082
void ESTATE_LIGHTOFSUN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_SJ_SOLARBURST, -in_Val1, 1);
}

// 0x4412a1
// OFFSET: 0x004412A1
// FUNCTION: fn_02105
void ESTATE_LIGHTOFSTAR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CPCBattle& battle = static_cast<CPC*>(in_cpActor)->m_pcBattle;
	battle.SetDamagePercent_SKID(SKID_SJ_FALLINGSTAR, in_Val1, 1);
	battle.SetDamagePercent_SKID(SKID_SJ_FALLINGSTAR_ATK, in_Val1, 1);
	battle.SetDamagePercent_SKID(SKID_SJ_FALLINGSTAR_ATK2, in_Val1, 1);
}

// 0x440e8f
// OFFSET: 0x00440E8F
// FUNCTION: fn_02092
bool ESTATE_LIGHTOFSTAR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(EFST_LIGHTOFSTAR, 0);
		in_cpActor->ResetEffective(EFST_LIGHTOFMOON, 0);
		in_cpActor->ResetEffective(EFST_LIGHTOFSUN, 0);
		return true;
	}
	return false;
}

// 0x440bab
// OFFSET: 0x00440BAB
// FUNCTION: fn_02081
void ESTATE_LIGHTOFSTAR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_SJ_FALLINGSTAR, -in_Val1, 1);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_SJ_FALLINGSTAR_ATK, -in_Val1, 1);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_SJ_FALLINGSTAR_ATK2, -in_Val1, 1);
}

// 0x441305
// OFFSET: 0x00441305
// FUNCTION: fn_02107
void ESTATE_LUNARSTANCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1);
}

// 0x440f63
// OFFSET: 0x00440F63
// FUNCTION: fn_02094
bool ESTATE_LUNARSTANCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(EFST_SUNSTANCE, 0);
	in_cpActor->ResetEffective(EFST_STARSTANCE, 0);
	in_cpActor->ResetEffective(EFST_UNIVERSESTANCE, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
	in_cpActor->ResetEffective(EFST_LIGHTOFSUN, 0);
	in_cpActor->ResetEffective(EFST_DIMENSION, 0);
	return true;
}

// 0x440c13
// OFFSET: 0x00440C13
// FUNCTION: fn_02083
void ESTATE_LUNARSTANCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val1);
	in_cpActor->ResetEffective(EFST_LIGHTOFMOON, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
}

// 0x44135a
// FOLDED: fn_02110
void ESTATE_STARSTANCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, in_Val1);
}

// 0x44104e
// OFFSET: 0x0044104E
// FUNCTION: fn_02097
bool ESTATE_STARSTANCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(EFST_SUNSTANCE, 0);
	in_cpActor->ResetEffective(EFST_LUNARSTANCE, 0);
	in_cpActor->ResetEffective(EFST_UNIVERSESTANCE, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
	in_cpActor->ResetEffective(EFST_LIGHTOFSUN, 0);
	in_cpActor->ResetEffective(EFST_DIMENSION, 0);
	return true;
}

// 0x440c90
// OFFSET: 0x00440C90
// FUNCTION: fn_02086
void ESTATE_STARSTANCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, -in_Val1);
	in_cpActor->ResetEffective(EFST_LIGHTOFSTAR, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
}

// 0x441393
// OFFSET: 0x00441393
// FUNCTION: fn_02112
void ESTATE_UNIVERSESTANCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_STRAMOUNT, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_VITAMOUNT, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_INTAMOUNT, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_DEXAMOUNT, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_LUKAMOUNT, in_Val1);
}

// 0x441140
// OFFSET: 0x00441140
// FUNCTION: fn_02099
bool ESTATE_UNIVERSESTANCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(EFST_LUNARSTANCE, 0);
	in_cpActor->ResetEffective(EFST_SUNSTANCE, 0);
	in_cpActor->ResetEffective(EFST_STARSTANCE, 0);
	in_cpActor->ResetEffective(EFST_DIMENSION, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
	return true;
}

// 0x440d12
// OFFSET: 0x00440D12
// FUNCTION: fn_02088
void ESTATE_UNIVERSESTANCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_STRAMOUNT, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_VITAMOUNT, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_INTAMOUNT, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_DEXAMOUNT, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_LUKAMOUNT, -in_Val1);
	in_cpActor->ResetEffective(EFST_LIGHTOFMOON, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
}

// 0x441376
// OFFSET: 0x00441376
// FUNCTION: fn_02111
void ESTATE_SUNSTANCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(SKID_SJ_SUNSTANCE, in_Val1);
}

// 0x4410cf
// OFFSET: 0x004410CF
// FUNCTION: fn_02098
bool ESTATE_SUNSTANCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(EFST_LUNARSTANCE, 0);
	in_cpActor->ResetEffective(EFST_UNIVERSESTANCE, 0);
	in_cpActor->ResetEffective(EFST_STARSTANCE, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
	in_cpActor->ResetEffective(EFST_DIMENSION, 0);
	return true;
}

// 0x440cd4
// OFFSET: 0x00440CD4
// FUNCTION: fn_02087
void ESTATE_SUNSTANCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(SKID_SJ_SUNSTANCE);
	in_cpActor->ResetEffective(EFST_LIGHTOFSUN, 0);
	in_cpActor->ResetEffective(EFST_FALLINGSTAR, 0);
}

// 0x43e727
// FOLDED: fn_01968
bool ESTATE_FLASHKICK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x440a6d
// OFFSET: 0x00440A6D
// FUNCTION: fn_02078
void ESTATE_FLASHKICK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(in_Val1, 0);
	if (creator != NULL)
		static_cast<CActor*>(creator)->InsertRemoveEffectTarget(m_EfstID, in_cpActor->GetAccountID());
}

// 0x44131e
// OFFSET: 0x0044131E
// FUNCTION: fn_02108
void ESTATE_NEWMOON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_SET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
}

// 0x440fe4
// OFFSET: 0x00440FE4
// FUNCTION: fn_02095
bool ESTATE_NEWMOON::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return false;
	}
	return true;
}

// 0x440c54
// OFFSET: 0x00440C54
// FUNCTION: fn_02084
void ESTATE_NEWMOON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_RESET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
}

// 0x4411dd
// OFFSET: 0x004411DD
// FUNCTION: fn_02101
void ESTATE_DIMENSION1::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubSkillDelay;
	msg.m_pad0 = SKID_SJ_NOVAEXPLOSING;
	msg.m_statusID = in_Val2;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x440d94
// OFFSET: 0x00440D94
// FUNCTION: fn_02089
bool ESTATE_DIMENSION1::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if (in_cpActor->GetEffective(EFST_DIMENSION1, 0) != 0)
	{
		in_cpActor->ResetEffective(EFST_DIMENSION1, 0);
		return false;
	}
	if (in_cpActor->GetEffective(EFST_DIMENSION2, 0) != 0)
		return false;
	in_cpActor->ResetEffective(EFST_DIMENSION, 0);
	return true;
}

// 0x440a0b
// OFFSET: 0x00440A0B
// FUNCTION: fn_02076
void ESTATE_DIMENSION1::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddSkillDelay;
	msg.m_pad0 = SKID_SJ_NOVAEXPLOSING;
	msg.m_statusID = in_Val2;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x44122f
// OFFSET: 0x0044122F
// FUNCTION: fn_02102
void ESTATE_DIMENSION2::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	SendDimension(in_cpActor);
}

// 0x440df7
// OFFSET: 0x00440DF7
// FUNCTION: fn_02090
bool ESTATE_DIMENSION2::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(EFST_DIMENSION, 0);
	return true;
}

// 0x440a5d
// OFFSET: 0x00440A5D
// FUNCTION: fn_02077
void ESTATE_DIMENSION2::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	SendDimension(in_cpActor);
}

// 0x4411b1
// OFFSET: 0x004411B1
// FUNCTION: fn_02100
void ESTATE_CREATINGSTAR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(SKID_SJ_BOOKOFCREATINGSTAR, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x4409e2
// OFFSET: 0x004409E2
// FUNCTION: fn_02075
void ESTATE_CREATINGSTAR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(SKID_SJ_BOOKOFCREATINGSTAR);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x441340
// OFFSET: 0x00441340
// FUNCTION: fn_02109
void ESTATE_NOVAEXPLOSING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_SJ_NOVAEXPLOSING);
}

// 0x44101c
// OFFSET: 0x0044101C
// FUNCTION: fn_02096
bool ESTATE_NOVAEXPLOSING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(EFST_DIMENSION1, 0) == 0)
		return true;
	return false;
}

// 0x440c76
// OFFSET: 0x00440C76
// FUNCTION: fn_02085
void ESTATE_NOVAEXPLOSING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_SJ_NOVAEXPLOSING);
}

// 0x44123f
// OFFSET: 0x0044123F
// FUNCTION: fn_02103
void ESTATE_GRAVITYCONTROL::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_SJ_GRAVITYCONTROL);
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_SJ_GRAVITYCONTROL);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(SKID_SJ_GRAVITYCONTROL);
	in_cpActor->m_asb6Fvar400.Set(SKID_SJ_GRAVITYCONTROL);
}

// 0x44060d
// FOLDED: fn_02063
bool ESTATE_GRAVITYCONTROL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetType() == PC_TYPE;
}

// 0x440aa3: val2 is the damage of the fall
// OFFSET: 0x00440AA3
// FUNCTION: fn_02079
void ESTATE_GRAVITYCONTROL::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_SJ_GRAVITYCONTROL);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_SJ_GRAVITYCONTROL);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(SKID_SJ_GRAVITYCONTROL);
	in_cpActor->m_asb6Fvar400.Reset(SKID_SJ_GRAVITYCONTROL);
	if (in_Val2 <= 0)
		return;
	SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), timeGetTime(), 0, 0, in_Val2,
		1, 0, 0);
	in_cpActor->OnShowEffect(223);
	in_cpActor->OnShowEffect(330);
	COMMAND_QUEUE command;
	command.commandID = ATTACKED_IN;
	command.executionTime = timeGetTime();
	command.sender = in_cpActor->GetAccountID();
	command.par1 = in_Val2;
	command.par2 = SKID_SJ_GRAVITYCONTROL;
	in_cpActor->InsertCommand(&command);
}

// 0x4406ae
// OFFSET: 0x004406AE
// FUNCTION: fn_02066
void ESTATE_SOULCOLLECT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_SP_SOULCOLLECT(in_Val1)));
}

// 0x44060d
// FOLDED: fn_02063
bool ESTATE_SOULCOLLECT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetType() == PC_TYPE;
}

// 0x44047c
// OFFSET: 0x0044047C
// FUNCTION: fn_02055
void ESTATE_SOULCOLLECT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(0x86);
}

// 0x43dadf
// FOLDED: fn_01925
bool ESTATE_SOULREAPER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x43dadf
// FOLDED: fn_01925
bool ESTATE_SOULENERGY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x440857
// OFFSET: 0x00440857
// FUNCTION: fn_02072
void ESTATE_SOULUNITY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_SP_SOULUNITY(in_Val1, in_Val2)));
	CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(in_Val3, 0);
	if (creator != NULL && (unsigned long)in_Val3 != in_cpActor->GetAccountID())
		static_cast<CActor*>(creator)->InsertAddEffectTarget(EFST_SOULUNITY, in_cpActor->GetAccountID());
}

// 0x43dadf
// FOLDED: fn_01925
bool ESTATE_SOULUNITY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x440594
// OFFSET: 0x00440594
// FUNCTION: fn_02061
void ESTATE_SOULUNITY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(0x87);
	CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(in_Val3, 0);
	if (creator != NULL && (unsigned long)in_Val3 != in_cpActor->GetAccountID())
		static_cast<CActor*>(creator)->InsertRemoveEffectTarget(EFST_SOULUNITY, in_cpActor->GetAccountID());
}

// 0x44081f
// OFFSET: 0x0044081F
// FUNCTION: fn_02071
void ESTATE_SOULSHADOW::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnChangeStatusAmount(SKID_SP_SOULSHADOW, VAR_CRITICALSUCCESSVALUE, 9999, in_Val1 * 10);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, in_Val2);
}

// 0x440668
// FOLDED: fn_02065
bool ESTATE_SOULSHADOW::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return true;
	}
	return false;
}

// 0x440567
// OFFSET: 0x00440567
// FUNCTION: fn_02060
void ESTATE_SOULSHADOW::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_SP_SOULSHADOW, 0);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, -in_Val2);
}

// 0x440756
// OFFSET: 0x00440756
// FUNCTION: fn_02068
void ESTATE_SOULFAIRY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(0xc8, in_Val1);
	CITZMsg msg;
	msg.m_command = SF_SubSpellCastTime;
	msg.m_pad0 = in_Val2;
	msg.m_statusID = VAR_SPEED;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x440668
// OFFSET: 0x00440668
// FUNCTION: fn_02065
bool ESTATE_SOULFAIRY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return true;
	}
	return false;
}

// 0x4404a3
// OFFSET: 0x004404A3
// FUNCTION: fn_02057
void ESTATE_SOULFAIRY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(0xc8, -in_Val1);
	CITZMsg msg;
	msg.m_command = SF_AddSpellCastTime;
	msg.m_pad0 = in_Val2;
	msg.m_statusID = VAR_SPEED;
	msg.m_amount = 0;
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// 0x4407b8
// OFFSET: 0x004407B8
// FUNCTION: fn_02069
void ESTATE_SOULFALCON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
}

// 0x440668
// FOLDED: fn_02065
bool ESTATE_SOULFALCON::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return true;
	}
	return false;
}

// 0x440507
// OFFSET: 0x00440507
// FUNCTION: fn_02058
void ESTATE_SOULFALCON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
}

// 0x4407e4
// OFFSET: 0x004407E4
// FUNCTION: fn_02070
void ESTATE_SOULGOLEM::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->OnChangeStatusAmount(SKID_SP_SOULGOLEM, VAR_MDEFPOWER, 9999, in_Val1);
	static_cast<CPC*>(in_cpActor)->m_characterInfo.plusDEF += in_Val2;
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
}

// 0x440668
// FOLDED: fn_02065
bool ESTATE_SOULGOLEM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return true;
	}
	return false;
}

// 0x440537
// OFFSET: 0x00440537
// FUNCTION: fn_02059
void ESTATE_SOULGOLEM::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_SP_SOULGOLEM, 0);
	static_cast<CPC*>(in_cpActor)->m_characterInfo.plusDEF -= in_Val2;
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
}

// 0x440743
// OFFSET: 0x00440743
// FUNCTION: fn_02067
void ESTATE_SOULDIVISION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_characterInfo.reducePostDelay -= in_Val1;
}

// 0x440622
// OFFSET: 0x00440622
// FUNCTION: fn_02064
bool ESTATE_SOULDIVISION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
		in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x440490
// OFFSET: 0x00440490
// FUNCTION: fn_02056
void ESTATE_SOULDIVISION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->m_characterInfo.reducePostDelay += in_Val1;
}

// 0x440924
// OFFSET: 0x00440924
// FUNCTION: fn_02073
void ESTATE_SP_SHA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(SKID_SP_SHA, 50);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x4405e4
// OFFSET: 0x004405E4
// FUNCTION: fn_02062
void ESTATE_SP_SHA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(SKID_SP_SHA);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x441517
// OFFSET: 0x00441517
// FUNCTION: fn_02116
void ESTATE_ALL_LIGHTGUARD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_ALL_LIGHTGUARD_DELAY, 0);
}

// 0x4419e8
// OFFSET: 0x004419E8
// FUNCTION: fn_02149
void ESTATE_DRESS_UP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffectState(EFFECTSTATE_SUMMER);
	in_cpActor->ResetEffectState(EFFECTSTATE_SANTA);
	in_cpActor->ResetEffectState(EFFECTSTATE_HANBOK);
	in_cpActor->ResetEffectState(EFFECTSTATE_OKTOBERFEST);
	in_cpActor->m_fvarb_SkillUseBlock.Set(12000);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(12000);
}

// 0x441881
// OFFSET: 0x00441881
// FUNCTION: fn_02142
bool ESTATE_DRESS_UP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return in_cpActor->GetType() == PC_TYPE;
}

// 0x4415bc
// OFFSET: 0x004415BC
// FUNCTION: fn_02122
void ESTATE_DRESS_UP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Reset(12000);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(12000);
}

// 0x5ab144
// FOLDED: fn_09362
void ESTATE_NPC_HALLUCINATIONWALK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CCharBuff& buff = (static_cast<CActor*>(in_cpActor)->m_charBuff2);
	buff.UpdateParameterValue(VAR_BASICAVOIDANCE, in_Val2);
	buff.m_immuneMagic.percent += in_Val3;
}

// 0x5aa7d9
// OFFSET: 0x005AA7D9
// FUNCTION: fn_09329
void ESTATE_NPC_HALLUCINATIONWALK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, -in_Val2);
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).m_immuneMagic.percent -= in_Val3;
	in_cpActor->SetEffective(EFST_NPC_HALLUCINATIONWALK_POSTDELAY, 10000, in_Val1 * 10, 0, 0, 0);
}

// 0x5ab16f
// FOLDED: fn_09363
void ESTATE_NPC_HALLUCINATIONWALK_POSTDELAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x5a7f06
// FOLDED: fn_09218
void ESTATE_NPC_HALLUCINATIONWALK_POSTDELAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x441bea
// OFFSET: 0x00441BEA
// FUNCTION: fn_02161
void ESTATE_NORMAL_ATKED_SP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_normalAttackedEvent.Add(m_EfstID, NormalAttackedSP);
}

// 0x4418a9
// OFFSET: 0x004418A9
// FUNCTION: fn_02143
bool ESTATE_NORMAL_ATKED_SP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const EFFECTIVE_INFO* info = in_cpActor->GetEffectiveInfo(m_EfstID);
	if (info != NULL)
	{
		io_Val2 += info->val[1];
		in_cpActor->ResetEffective(m_EfstID, 0);
	}
	return true;
}

// 0x44175c
// OFFSET: 0x0044175C
// FUNCTION: fn_02136
void ESTATE_NORMAL_ATKED_SP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_normalAttackedEvent.Remove(m_EfstID);
}

// 0x5a50ef: what is left until in_End (seconds since 1970), in ms
// OFFSET: 0x005A50EF
// FUNCTION: fn_09124
void ESTATE_PERIOD::TimeUntil(int& out_Time, const int& in_End)
{
	int left = 0;
	const int now = (int)time(NULL);
	if (in_End > now)
		left = (in_End - now) * 1000;
	out_Time = left;
}

// 0x5a67b3
// OFFSET: 0x005A67B3
// FUNCTION: fn_09177
bool ESTATE_PERIOD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	TimeUntil(io_Time, io_val3);
	return SetCheckupInPeriod(in_cpActor, io_Time, io_Val1, io_Val2, io_val3);
}

// 0x5a72cf
// OFFSET: 0x005A72CF
// FUNCTION: fn_09197
void ESTATE_MACRO_DETECTOR_ANSWER_WAITING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(5060);
	in_cpActor->m_fvarb_ItemUseBlock.Set(5060);
	in_cpActor->m_fvarb_SkillUseBlock.Set(5060);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(5060);
	in_cpActor->m_fvarb_WearTakeOff_Forbid.Set(5060);
	in_cpActor->m_asb6Fvar400.Set(5060);
}

// 0x5a5d6d
// OFFSET: 0x005A5D6D
// FUNCTION: fn_09148
void ESTATE_MACRO_DETECTOR_ANSWER_WAITING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(5060);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(5060);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(5060);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(5060);
	in_cpActor->m_fvarb_WearTakeOff_Forbid.Reset(5060);
	in_cpActor->m_asb6Fvar400.Reset(5060);
}

// 0x5a6caf
// OFFSET: 0x005A6CAF
// FUNCTION: fn_09189
void ESTATE_CHEERUP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_WE_CHEERUP, VAR_STR, in_Time, 3);
	in_cpActor->OnChangeStatusAmount(SKID_WE_CHEERUP, VAR_INT, in_Time, 3);
	in_cpActor->OnChangeStatusAmount(SKID_WE_CHEERUP, VAR_DEX, in_Time, 3);
	in_cpActor->OnChangeStatusAmount(SKID_WE_CHEERUP, VAR_AGI, in_Time, 3);
	in_cpActor->OnChangeStatusAmount(SKID_WE_CHEERUP, VAR_LUK, in_Time, 3);
	in_cpActor->OnChangeStatusAmount(SKID_WE_CHEERUP, VAR_VIT, in_Time, 3);
}

// 0x5a651d
// OFFSET: 0x005A651D
// FUNCTION: fn_09165
bool ESTATE_CHEERUP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_CHEERUP, 0);
	return true;
}

// 0x5a570d
// OFFSET: 0x005A570D
// FUNCTION: fn_09138
void ESTATE_CHEERUP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_WE_CHEERUP, 0);
}

// 0x441c04
// OFFSET: 0x00441C04
// FUNCTION: fn_02162
void ESTATE_OPEN_REFINING_UI::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(5066);
	in_cpActor->m_fvarb_SkillUseBlock.Set(5066);
	in_cpActor->m_fvarb_ItemUseBlock.Set(5066);
	in_cpActor->m_fvarb_ItemMoveBlock.Set(5066);
}

// 0x441771
// OFFSET: 0x00441771
// FUNCTION: fn_02137
void ESTATE_OPEN_REFINING_UI::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(5066);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(5066);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(5066);
	in_cpActor->m_fvarb_ItemMoveBlock.Reset(5066);
}

// 0x441c75
// OFFSET: 0x00441C75
// FUNCTION: fn_02164
void ESTATE_SWAP_EQUIPITEM::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Set(5067);
	in_cpActor->m_fvarb_ItemUseBlock.Set(5067);
}

// 0x4417dc
// OFFSET: 0x004417DC
// FUNCTION: fn_02139
void ESTATE_SWAP_EQUIPITEM::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Reset(5067);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(5067);
}

// 0x4418e0
// OFFSET: 0x004418E0
// FUNCTION: fn_02144
void ESTATE_ALL_STAT_DOWN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_NPC_ALL_STAT_DOWN, VAR_STR, 9999, -in_Val1);
	in_cpActor->OnChangeStatusAmount(SKID_NPC_ALL_STAT_DOWN, VAR_AGI, 9999, -in_Val1);
	in_cpActor->OnChangeStatusAmount(SKID_NPC_ALL_STAT_DOWN, VAR_VIT, 9999, -in_Val1);
	in_cpActor->OnChangeStatusAmount(SKID_NPC_ALL_STAT_DOWN, VAR_INT, 9999, -in_Val1);
	in_cpActor->OnChangeStatusAmount(SKID_NPC_ALL_STAT_DOWN, VAR_DEX, 9999, -in_Val1);
	in_cpActor->OnChangeStatusAmount(SKID_NPC_ALL_STAT_DOWN, VAR_LUK, 9999, -in_Val1);
}

// 0x441807
// OFFSET: 0x00441807
// FUNCTION: fn_02140
bool ESTATE_ALL_STAT_DOWN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int old = in_cpActor->GetEffective(m_EfstID, 0);
	if (old > 0)
	{
		if (old > io_Val1)
			return false;
		in_cpActor->ResetEffective(m_EfstID, 0);
	}
	return true;
}

// 0x441530
// OFFSET: 0x00441530
// FUNCTION: fn_02117
void ESTATE_ALL_STAT_DOWN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_NPC_ALL_STAT_DOWN, 0);
}

// 0x441a4f
// OFFSET: 0x00441A4F
// FUNCTION: fn_02150
void ESTATE_GRADUAL_GRAVITY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_GRADUAL_GRAVITY(in_Val1)));
}

// 0x441807
// FOLDED: fn_02140
bool ESTATE_GRADUAL_GRAVITY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int old = in_cpActor->GetEffective(m_EfstID, 0);
	if (old > 0)
	{
		if (old > io_Val1)
			return false;
		in_cpActor->ResetEffective(m_EfstID, 0);
	}
	return true;
}

// 0x441644
// OFFSET: 0x00441644
// FUNCTION: fn_02125
void ESTATE_GRADUAL_GRAVITY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(0x83);
}

// 0x44199a
// OFFSET: 0x0044199A
// FUNCTION: fn_02146
void ESTATE_DAMAGE_HEAL1::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_DamageHeal[0].Set(753);
}

// 0x44156e
// OFFSET: 0x0044156E
// FUNCTION: fn_02119
void ESTATE_DAMAGE_HEAL1::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_DamageHeal[0].Reset(753);
}

// 0x441b34
// OFFSET: 0x00441B34
// FUNCTION: fn_02154
void ESTATE_IMMUNE_PROPERTY_NOTHING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[0].Set(754);
}

// 0x4416a6
// OFFSET: 0x004416A6
// FUNCTION: fn_02129
void ESTATE_IMMUNE_PROPERTY_NOTHING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[0].Reset(754);
}

// 0x441bb6
// OFFSET: 0x00441BB6
// FUNCTION: fn_02159
void ESTATE_IMMUNE_PROPERTY_WATER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[1].Set(754);
}

// 0x441728
// OFFSET: 0x00441728
// FUNCTION: fn_02134
void ESTATE_IMMUNE_PROPERTY_WATER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[1].Reset(754);
}

// 0x441b1a
// OFFSET: 0x00441B1A
// FUNCTION: fn_02153
void ESTATE_IMMUNE_PROPERTY_GROUND::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[2].Set(754);
}

// 0x444e55
// OFFSET: 0x0044168C
// FUNCTION: fn_02128
void ESTATE_IMMUNE_PROPERTY_GROUND::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[2].Reset(754);
}

// 0x441b00
// OFFSET: 0x00441B00
// FUNCTION: fn_02152
void ESTATE_IMMUNE_PROPERTY_FIRE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[3].Set(754);
}

// 0x441672
// OFFSET: 0x00441672
// FUNCTION: fn_02127
void ESTATE_IMMUNE_PROPERTY_FIRE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[3].Reset(754);
}

// 0x441bd0
// OFFSET: 0x00441BD0
// FUNCTION: fn_02160
void ESTATE_IMMUNE_PROPERTY_WIND::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[4].Set(754);
}

// 0x441742
// OFFSET: 0x00441742
// FUNCTION: fn_02135
void ESTATE_IMMUNE_PROPERTY_WIND::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[4].Reset(754);
}

// 0x441b4e
// OFFSET: 0x00441B4E
// FUNCTION: fn_02155
void ESTATE_IMMUNE_PROPERTY_POISON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[5].Set(754);
}

// 0x4e4f53
// OFFSET: 0x004416C0
// FUNCTION: fn_02130
void ESTATE_IMMUNE_PROPERTY_POISON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[5].Reset(754);
}

// 0x441b68
// OFFSET: 0x00441B68
// FUNCTION: fn_02156
void ESTATE_IMMUNE_PROPERTY_SAINT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[6].Set(754);
}

// 0x4416da
// OFFSET: 0x004416DA
// FUNCTION: fn_02131
void ESTATE_IMMUNE_PROPERTY_SAINT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[6].Reset(754);
}

// 0x441ae6
// OFFSET: 0x00441AE6
// FUNCTION: fn_02151
void ESTATE_IMMUNE_PROPERTY_DARKNESS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[7].Set(754);
}

// 0x441658
// OFFSET: 0x00441658
// FUNCTION: fn_02126
void ESTATE_IMMUNE_PROPERTY_DARKNESS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[7].Reset(754);
}

// 0x441b82
// OFFSET: 0x00441B82
// FUNCTION: fn_02157
void ESTATE_IMMUNE_PROPERTY_TELEKINESIS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[8].Set(754);
}

// 0x4416f4
// OFFSET: 0x004416F4
// FUNCTION: fn_02132
void ESTATE_IMMUNE_PROPERTY_TELEKINESIS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[8].Reset(754);
}

// 0x441b9c
// OFFSET: 0x00441B9C
// FUNCTION: fn_02158
void ESTATE_IMMUNE_PROPERTY_UNDEAD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[9].Set(754);
}

// 0x444145
// OFFSET: 0x0044170E
// FUNCTION: fn_02133
void ESTATE_IMMUNE_PROPERTY_UNDEAD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_ImmuneProperty[9].Reset(754);
}

// 0x4419b4
// OFFSET: 0x004419B4
// FUNCTION: fn_02147
void ESTATE_DAMAGE_HEAL2::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_DamageHeal[1].Set(753);
}

// 0x441588
// OFFSET: 0x00441588
// FUNCTION: fn_02120
void ESTATE_DAMAGE_HEAL2::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_DamageHeal[1].Reset(753);
}

// 0x4419ce
// OFFSET: 0x004419CE
// FUNCTION: fn_02148
void ESTATE_DAMAGE_HEAL3::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_DamageHeal[2].Set(753);
}

// 0x4415a2
// OFFSET: 0x004415A2
// FUNCTION: fn_02121
void ESTATE_DAMAGE_HEAL3::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_DamageHeal[2].Reset(753);
}

// 0x5a8e73
// OFFSET: 0x005A8E73
// FUNCTION: fn_09261
void ESTATE_ENSEMBLEFATIGUE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(in_Val1, 30);
	in_cpActor->m_fvarb_SkillUseBlock.Set(in_Val1);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, -30);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x5a7f86
// OFFSET: 0x005A7F86
// FUNCTION: fn_09220
void ESTATE_ENSEMBLEFATIGUE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(in_Val1);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(in_Val1);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, 30);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// 0x5a8b48: the songs and dances cost less SP
// OFFSET: 0x005A8B48
// FUNCTION: fn_09254
void ESTATE_ADAPTATION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static const std::vector<int> skills = GetAdaptationSkills();
	for (std::vector<int>::const_iterator iter = skills.begin(); iter != skills.end(); ++iter)
		in_cpActor->m_fvarindminhistory_UseSkill_SPcost_Percent.Set(*iter, SKID_BD_ADAPTATION, -in_Val1);
}

// 0x584777
// FOLDED: fn_08216
bool ESTATE_ADAPTATION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetEffective(m_EfstID, 0) == 0;
}

// 0x5a7d0d
// OFFSET: 0x005A7D0D
// FUNCTION: fn_09212
void ESTATE_ADAPTATION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static const std::vector<int> skills = GetAdaptationSkills();
	for (std::vector<int>::const_iterator iter = skills.begin(); iter != skills.end(); ++iter)
		in_cpActor->m_fvarindminhistory_UseSkill_SPcost_Percent.Reset(*iter, SKID_BD_ADAPTATION);
}

// 0x5a8c3d
// OFFSET: 0x005A8C3D
// FUNCTION: fn_09257
void ESTATE_DANCINGLESSON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, in_Val1);
}

// 0x5a7e1c
// OFFSET: 0x005A7E1C
// FUNCTION: fn_09216
void ESTATE_DANCINGLESSON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, -in_Val1);
}

// 0x5a8c3d
// FOLDED: fn_09257
void ESTATE_MUSICALLESSON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, in_Val1);
}

// 0x5a7e1c
// FOLDED: fn_09216
void ESTATE_MUSICALLESSON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, -in_Val1);
}

// 0x5a8c56
// OFFSET: 0x005A8C56
// FUNCTION: fn_09258
void ESTATE_DANCINGLESSON_EQUIPPED::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static const SK_DC_DANCINGLESSON* const info = (SK_DC_DANCINGLESSON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_DC_DANCINGLESSON);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, info->GetPlusATK(in_Val1));
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
	msg.m_amount = info->GetPlusCRI(in_Val1);
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x5a848c
// OFFSET: 0x005A848C
// FUNCTION: fn_09238
bool ESTATE_DANCINGLESSON_EQUIPPED::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && io_Val1 != in_cpActor->GetEffective(m_EfstID, 0))
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		if (14 == static_cast<CPC*>(in_cpActor)->m_pcitemInventoryMgr.GetEquipedWeaponType())
			return true;
	}
	return false;
}

// 0x444550
// OFFSET: 0x005A7E37
// FUNCTION: fn_09217
void ESTATE_DANCINGLESSON_EQUIPPED::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static const SK_DC_DANCINGLESSON* const info = (SK_DC_DANCINGLESSON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_DC_DANCINGLESSON);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -info->GetPlusATK(in_Val1));
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
	msg.m_amount = info->GetPlusCRI(in_Val1);
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x5a8fb1
// OFFSET: 0x005A8FB1
// FUNCTION: fn_09266
void ESTATE_MUSICALLESSON_EQUIPPED::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static const SK_BA_MUSICALLESSON* const info = (SK_BA_MUSICALLESSON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_BA_MUSICALLESSON);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, info->GetPlusATK(in_Val1));
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, info->GetPlusASPD(in_Val1));
}

// 0x5a876c
// OFFSET: 0x005A876C
// FUNCTION: fn_09245
bool ESTATE_MUSICALLESSON_EQUIPPED::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && io_Val1 != in_cpActor->GetEffective(m_EfstID, 0))
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		if (13 == static_cast<CPC*>(in_cpActor)->m_pcitemInventoryMgr.GetEquipedWeaponType())
			return true;
	}
	return false;
}

// 0x5a80c0
// OFFSET: 0x005A80C0
// FUNCTION: fn_09225
void ESTATE_MUSICALLESSON_EQUIPPED::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static const SK_BA_MUSICALLESSON* const info = (SK_BA_MUSICALLESSON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_BA_MUSICALLESSON);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -info->GetPlusATK(in_Val1));
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, -info->GetPlusASPD(in_Val1));
}

// 0x43db0f
// OFFSET: 0x0043DB0F
// FUNCTION: fn_01926
void ESTATE_ANCILLA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(212, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, in_Val2);
}

// 0x43dadf
// OFFSET: 0x0043DADF
// FUNCTION: fn_01925
bool ESTATE_ANCILLA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x43daac
// OFFSET: 0x0043DAAC
// FUNCTION: fn_01924
void ESTATE_ANCILLA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(212, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, -in_Val2);
}

// 0x5fdba6
// OFFSET: 0x005FDBA6
// FUNCTION: fn_12198
void ESTATE_MACEMASTERY_EQUIPPED::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
	msg.m_amount = in_Val1;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x5fd884
// OFFSET: 0x005FD884
// FUNCTION: fn_12191
bool ESTATE_MACEMASTERY_EQUIPPED::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && io_Val1 != in_cpActor->GetEffective(m_EfstID, 0))
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		const short weapon = static_cast<CPC*>(in_cpActor)->m_pcitemInventoryMgr.GetEquipedWeaponType();
		if (8 == weapon || 9 == weapon)
			return true;
	}
	return false;
}

// 0x5fd7f1
// OFFSET: 0x005FD7F1
// FUNCTION: fn_12189
void ESTATE_MACEMASTERY_EQUIPPED::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
	msg.m_amount = in_Val1;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x5a89d0: ASB7 also adds val1's second byte to a factor variable (+0x440, index val1's first byte) that nothing in it reads
// OFFSET: 0x005A89D0
// FUNCTION: fn_09250
bool ESTATE_SA_WEAPON_PROPERTY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	in_cpActor->ResetEffective(EFST_SA_WEAPON_PROPERTY, 0);
	return true;
}

// 0x5fd9a4
// OFFSET: 0x005FD9A4
// FUNCTION: fn_12194
void ESTATE_ASSUMPTIO_BUFF::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetOnShowEFST(0x800);
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = in_Val1 * 50;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_AddHealModifyPercent;
	msg.m_pad0 = in_Val1 * 2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x5a8449
// OFFSET: 0x005A8449
// FUNCTION: fn_09237
bool ESTATE_ASSUMPTIO_BUFF::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x5fd679
// OFFSET: 0x005FD679
// FUNCTION: fn_12186
void ESTATE_ASSUMPTIO_BUFF::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetOffShowEFST(0x800);
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = in_Val1 * 50;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_SubHealModifyPercent;
	msg.m_pad0 = in_Val1 * 2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x5fda26
// OFFSET: 0x005FDA26
// FUNCTION: fn_12195
void ESTATE_BASILICA_BUFF::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddSkillMDamage;
	msg.m_pad0 = 6;
	msg.m_statusID = in_Val1 * 3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_AddDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = VAR_SP;
	msg.m_amount = in_Val1 * 5;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_AddDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = VAR_POINT;
	msg.m_amount = in_Val1 * 5;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x5fd83a
// OFFSET: 0x005FD83A
// FUNCTION: fn_12190
bool ESTATE_BASILICA_BUFF::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		const int old = in_cpActor->GetEffective(m_EfstID, 0);
		if (old <= io_Val1)
		{
			if (old > 0)
				in_cpActor->ResetEffective(m_EfstID, 0);
			return true;
		}
	}
	return false;
}

// 0x5fd6fb
// OFFSET: 0x005FD6FB
// FUNCTION: fn_12187
void ESTATE_BASILICA_BUFF::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubSkillMDamage;
	msg.m_pad0 = 6;
	msg.m_statusID = in_Val1 * 3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_SubDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = VAR_SP;
	msg.m_amount = in_Val1 * 5;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_SubDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = VAR_POINT;
	msg.m_amount = in_Val1 * 5;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// 0x43f0e5: the two food states end each other
// OFFSET: 0x0043F0E5
// FUNCTION: fn_01998
bool ESTATE_ALMIGHTY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_ULTIMATECOOK, 0);
	return true;
}

// 0x43f1d1
// OFFSET: 0x0043F1D1
// FUNCTION: fn_02003
bool ESTATE_ULTIMATECOOK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_ALMIGHTY, 0);
	return true;
}

// 0x43e727 (and its twin 0x43e7d9): a new one replaces the old one
#define AEGIS_ASB7_RESET(in_Name) \
	bool ESTATE_##in_Name::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3) \
	{ \
		in_cpActor->ResetEffective(m_EfstID, 0); \
		return true; \
	}
// OFFSET: 0x0043E727
// FUNCTION: fn_01968
AEGIS_ASB7_RESET(SU_STOOP)
AEGIS_ASB7_RESET(SV_ROOTTWIST)
AEGIS_ASB7_RESET(HISS)
AEGIS_ASB7_RESET(CHATTERING)
AEGIS_ASB7_RESET(SPIRITOFLAND_XXX)
AEGIS_ASB7_RESET(SPIRITOFLAND_STEMSPEAR)
AEGIS_ASB7_RESET(SPIRITOFLAND_POWDERING)
AEGIS_ASB7_RESET(SPIRITOFLAND_METEOR)
AEGIS_ASB7_RESET(GROOMING)
AEGIS_ASB7_RESET(NPC_HALLUCINATIONWALK)
AEGIS_ASB7_RESET(NPC_HALLUCINATIONWALK_POSTDELAY)
AEGIS_ASB7_RESET(DAMAGE_HEAL1)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_NOTHING)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_WATER)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_GROUND)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_FIRE)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_WIND)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_POISON)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_SAINT)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_DARKNESS)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_TELEKINESIS)
AEGIS_ASB7_RESET(IMMUNE_PROPERTY_UNDEAD)
AEGIS_ASB7_RESET(DAMAGE_HEAL2)
AEGIS_ASB7_RESET(DAMAGE_HEAL3)
AEGIS_ASB7_RESET(ENSEMBLEFATIGUE)
AEGIS_ASB7_RESET(DANCINGLESSON)
AEGIS_ASB7_RESET(MUSICALLESSON)
#undef AEGIS_ASB7_RESET

// 0x43e7d9
// FOLDED: fn_01972
bool ESTATE_SPIRITOFLAND_ROOTTWIST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return ESTATE_SPIRITOFLAND_XXX::SetCheckup(in_cpActor, io_Time, io_Val1, io_Val2, io_val3);
}

// 0x43e7d9
// OFFSET: 0x0043E7D9
// FUNCTION: fn_01972
bool ESTATE_SPIRITOFLAND_NYANGGRASS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return ESTATE_SPIRITOFLAND_XXX::SetCheckup(in_cpActor, io_Time, io_Val1, io_Val2, io_val3);
}

// OFFSET: 0x004415E7
// FUNCTION: fn_02123
void ESTATE_GET_CNT_UNREAD_RODEX_CHARDB::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(100, TIME_EVENT_NOTIFY::EVENT_UNREAD_MAIL,
		in_cpActor->GetAccountID(), 0, 0, 0, 0);
}

// OFFSET: 0x00441610
// FUNCTION: fn_02124
void ESTATE_GET_CNT_UNREAD_RODEX_GLOBALDB::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (RODEX_SYSTEM::CRoDexMgr::GetObj()->IsUseGlobalDB())
		TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(100, TIME_EVENT_NOTIFY::EVENT_UNREAD_ACCOUNT_MAIL,
			in_cpActor->GetAccountID(), 0, 0, 0, 0);
}

// 0x5fd92c. in_Val2 is the maximum HP it adds
// OFFSET: 0x005FD92C
// FUNCTION: fn_12193
void ESTATE_ANGELUS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_CRUCIS, 0);
	in_cpActor->SetHealthStateTimeInfo(0, in_Time, 0x20);
	in_cpActor->ResetEffective(EFST_PROVOKE, 0);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, in_Val2);
	if (!m_isHealed)
	{
		in_cpActor->UpdateParameterValue(VAR_HP, in_Val2);
		m_isHealed = true;
	}
}

// 0x5fd635
// OFFSET: 0x005FD635
// FUNCTION: fn_12185
void ESTATE_ANGELUS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetHealthStateTimeInfo(0, 0, 0x20);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, -in_Val2);
	m_isHealed = false;
}

// 0x5fd8e8. in_Val2 is the hit it adds
// OFFSET: 0x005FD8E8
// FUNCTION: fn_12192
void ESTATE_ADRENALINE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, 10);
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, in_Val2);
}

// 0x5fd5e3
// OFFSET: 0x005FD5E3
// FUNCTION: fn_12184
void ESTATE_ADRENALINE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, -10);
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, -in_Val2);
}

namespace
{
// the packet behind the item script's Clairvoyance (ScriptEventHandlerAsb7.inc has it too)
#pragma pack(push, 1)
struct PACKET_ZC_CLAIRVOYANCE_STATE
{
	short PacketType;  // 0xaf5
	bool isOn;
};
#pragma pack(pop)

// on the air all SP goes back every 10 ms
class CTask_ONAIR : public ActorScheduler::CTask
{
public:
	CTask_ONAIR() : CTask(0x54, timeGetTime()) { m_Time += 10; }
	virtual ~CTask_ONAIR() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxSP);
		in_cpActor->UpdateParameterValue(VAR_HP, maxSP);
		m_Time += 10;
		return false;
	}
};
}

// OFFSET: 0x005A91F3
// FUNCTION: fn_09274
void ESTATE_WHISTLE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
	msg.m_amount = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_PLUSAVOIDSUCCESSVALUE;
	msg.m_amount = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A8AEE
// FUNCTION: fn_09253
bool ESTATE_WHISTLE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_WHISTLE, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_WHISTLE, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_ASSASSINCROSS, 0);
		in_cpActor->ResetEffective(EFST_POEMBRAGI, 0);
		in_cpActor->ResetEffective(EFST_APPLEIDUN, 0);
	}
	return true;
}

// OFFSET: 0x005A8302
// FUNCTION: fn_09233
void ESTATE_WHISTLE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
	msg.m_amount = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_PLUSAVOIDSUCCESSVALUE;
	msg.m_amount = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x0044135A
// FUNCTION: fn_02110
void ESTATE_ASSASSINCROSS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, in_Val1);
}

// OFFSET: 0x005A83EF
// FUNCTION: fn_09236
bool ESTATE_ASSASSINCROSS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_ASSASSINCROSS, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_ASSASSINCROSS, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_WHISTLE, 0);
		in_cpActor->ResetEffective(EFST_POEMBRAGI, 0);
		in_cpActor->ResetEffective(EFST_APPLEIDUN, 0);
	}
	return true;
}

// OFFSET: 0x005A7DD0
// FUNCTION: fn_09214
void ESTATE_ASSASSINCROSS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, -in_Val1);
}

// OFFSET: 0x005A9055
// FUNCTION: fn_09267
void ESTATE_POEMBRAGI::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubSpellDelay;
	msg.m_pad0 = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A87C5
// FUNCTION: fn_09246
bool ESTATE_POEMBRAGI::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_POEMBRAGI, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_POEMBRAGI, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_WHISTLE, 0);
		in_cpActor->ResetEffective(EFST_ASSASSINCROSS, 0);
		in_cpActor->ResetEffective(EFST_APPLEIDUN, 0);
	}
	return true;
}

// OFFSET: 0x005A8168
// FUNCTION: fn_09226
void ESTATE_POEMBRAGI::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubSpellDelay;
	msg.m_pad0 = -in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A8BE9
// FUNCTION: fn_09255
void ESTATE_APPLEIDUN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val2);
	in_cpActor->m_charBuff2.m_heal.hp_modifyPercent += in_Val3;
}

// OFFSET: 0x005A8395
// FUNCTION: fn_09235
bool ESTATE_APPLEIDUN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_APPLEIDUN, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_APPLEIDUN, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_ASSASSINCROSS, 0);
		in_cpActor->ResetEffective(EFST_POEMBRAGI, 0);
		in_cpActor->ResetEffective(EFST_WHISTLE, 0);
	}
	return true;
}

// OFFSET: 0x005A7DA8
// FUNCTION: fn_09213
void ESTATE_APPLEIDUN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val2);
	in_cpActor->m_charBuff2.m_heal.hp_modifyPercent -= in_Val3;
}

// OFFSET: 0x005A8F98
// FUNCTION: fn_09265
void ESTATE_HUMMING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, in_Val1);
}

// OFFSET: 0x005A86A5
// FUNCTION: fn_09243
bool ESTATE_HUMMING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_HUMMING, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_HUMMING, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_SERVICEFORYOU, 0);
		in_cpActor->ResetEffective(EFST_FORTUNEKISS, 0);
		in_cpActor->ResetEffective(EFST_DONTFORGETME, 0);
	}
	return true;
}

// OFFSET: 0x005A80A5
// FUNCTION: fn_09224
void ESTATE_HUMMING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, -in_Val1);
}

// OFFSET: 0x005A8D23
// FUNCTION: fn_09259
void ESTATE_DONTFORGETME::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_INC_AGI, 0);
	in_cpActor->ResetEffective(EFST_WINDWALK, 0);
	in_cpActor->ResetEffective(EFST_SWING, 0);
	in_cpActor->ResetEffective(EFST_CARTBOOST, 0);
	in_cpActor->ResetEffective(EFST_GN_CARTBOOST, 0);
	in_cpActor->ResetEffective(EFST_MOVHASTE_HORSE, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->ResetEffective(EFST_TWOHANDQUICKEN, 0);
	in_cpActor->ResetEffective(EFST_ADRENALINE, 0);
	in_cpActor->ResetEffective(EFST_ADRENALINE2, 0);
	in_cpActor->ResetEffective(EFST_SPEARQUICKEN, 0);
	in_cpActor->ResetEffective(EFST_ONEHANDQUICKEN, 0);
	in_cpActor->ResetEffective(EFST_ASSASSINCROSS, 0);
	in_cpActor->ResetEffective(EFST_ATTHASTE_POTION1, 0);
	in_cpActor->ResetEffective(EFST_ATTHASTE_POTION2, 0);
	in_cpActor->ResetEffective(EFST_ATTHASTE_POTION3, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005A84E5
// FUNCTION: fn_09239
bool ESTATE_DONTFORGETME::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_DONTFORGETME, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_DONTFORGETME, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_FORTUNEKISS, 0);
		in_cpActor->ResetEffective(EFST_HUMMING, 0);
		in_cpActor->ResetEffective(EFST_SERVICEFORYOU, 0);
	}
	return true;
}

// OFFSET: 0x005A7F06
// FUNCTION: fn_09218
void ESTATE_DONTFORGETME::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005A8F1F
// FUNCTION: fn_09264
void ESTATE_FORTUNEKISS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
	msg.m_amount = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_AddDamage_CRI;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A864B
// FUNCTION: fn_09242
bool ESTATE_FORTUNEKISS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_FORTUNEKISS, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_FORTUNEKISS, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_SERVICEFORYOU, 0);
		in_cpActor->ResetEffective(EFST_HUMMING, 0);
		in_cpActor->ResetEffective(EFST_DONTFORGETME, 0);
	}
	return true;
}

// OFFSET: 0x005A802C
// FUNCTION: fn_09223
void ESTATE_FORTUNEKISS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
	msg.m_amount = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_command = SF_SubDamage_CRI;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A9116
// FUNCTION: fn_09272
void ESTATE_SERVICEFORYOU::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, in_Val2);
	CITZMsg msg;
	msg.m_command = SF_SubSPconsumption;
	msg.m_pad0 = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A89FE
// FUNCTION: fn_09251
bool ESTATE_SERVICEFORYOU::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	const int cur = in_cpActor->GetEffective(EFST_SERVICEFORYOU, 0);
	if (cur != 0)
	{
		if (cur > io_Val1)
			return false;
		in_cpActor->ResetEffective(EFST_SERVICEFORYOU, 0);
	}
	else
	{
		in_cpActor->ResetEffective(EFST_FORTUNEKISS, 0);
		in_cpActor->ResetEffective(EFST_HUMMING, 0);
		in_cpActor->ResetEffective(EFST_DONTFORGETME, 0);
	}
	return true;
}

// OFFSET: 0x005A821D
// FUNCTION: fn_09231
void ESTATE_SERVICEFORYOU::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, -in_Val2);
	CITZMsg msg;
	msg.m_command = SF_SubSPconsumption;
	msg.m_pad0 = -in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A9093
// FUNCTION: fn_09268
void ESTATE_RICHMANKIM::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->UpdateRaceInfo(99, 9999, in_Val1, 0);
}

// OFFSET: 0x005A881F
// FUNCTION: fn_09247
bool ESTATE_RICHMANKIM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		in_cpActor->ResetEffective(EFST_RINGNIBELUNGEN, 0);
		in_cpActor->ResetEffective(EFST_ETERNALCHAOS, 0);
		in_cpActor->ResetEffective(EFST_DRUMBATTLEFIELD, 0);
		in_cpActor->ResetEffective(EFST_SIEGFRIED, 0);
		in_cpActor->ResetEffective(EFST_ROKISWEIL, 0);
		in_cpActor->ResetEffective(EFST_INTOABYSS, 0);
		return true;
	}
	return false;
}

// OFFSET: 0x005A81A8
// FUNCTION: fn_09227
void ESTATE_RICHMANKIM::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static_cast<CPC*>(in_cpActor)->UpdateRaceInfo(99, 9999, -in_Val1, 0);
}

// OFFSET: 0x005A8EBA
// FUNCTION: fn_09262
void ESTATE_ETERNALCHAOS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarmin_SetNumDEF.Set(SKID_BD_ETERNALCHAOS, 0);
	in_cpActor->m_fvarmin_SetNumItemDEF.Set(SKID_BD_ETERNALCHAOS, 0);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
}

// OFFSET: 0x005A85D5
// FUNCTION: fn_09241
bool ESTATE_ETERNALCHAOS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	in_cpActor->ResetEffective(EFST_RICHMANKIM, 0);
	in_cpActor->ResetEffective(EFST_RINGNIBELUNGEN, 0);
	in_cpActor->ResetEffective(EFST_DRUMBATTLEFIELD, 0);
	in_cpActor->ResetEffective(EFST_SIEGFRIED, 0);
	in_cpActor->ResetEffective(EFST_ROKISWEIL, 0);
	in_cpActor->ResetEffective(EFST_INTOABYSS, 0);
	return true;
}

// OFFSET: 0x005A7FCB
// FUNCTION: fn_09221
void ESTATE_ETERNALCHAOS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarmin_SetNumDEF.Reset(SKID_BD_ETERNALCHAOS);
	in_cpActor->m_fvarmin_SetNumItemDEF.Reset(SKID_BD_ETERNALCHAOS);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
}

// OFFSET: 0x005A8E1B
// FUNCTION: fn_09260
void ESTATE_DRUMBATTLEFIELD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A853F
// FUNCTION: fn_09240
bool ESTATE_DRUMBATTLEFIELD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		in_cpActor->ResetEffective(EFST_RICHMANKIM, 0);
		in_cpActor->ResetEffective(EFST_RINGNIBELUNGEN, 0);
		in_cpActor->ResetEffective(EFST_ETERNALCHAOS, 0);
		in_cpActor->ResetEffective(EFST_SIEGFRIED, 0);
		in_cpActor->ResetEffective(EFST_ROKISWEIL, 0);
		in_cpActor->ResetEffective(EFST_INTOABYSS, 0);
		return true;
	}
	return false;
}

// OFFSET: 0x005A7F2C
// FUNCTION: fn_09219
void ESTATE_DRUMBATTLEFIELD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// the Ring of Nibelungen gives one of eleven things: 0x5a9284 (names ours)
// OFFSET: 0x005A9284
// FUNCTION: fn_09276
void ESTATE_RINGNIBELUNGEN::AddNibelungen(CActor* in_cpActor, const int in_Kind)
{
	switch (in_Kind)
	{
	case 1:
		in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, 20);
		in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case 2:
		static_cast<CPC*>(in_cpActor)->UpdateRaceInfo(103, 9999, 20, 0);
		break;
	case 3:
		in_cpActor->UpdateParameterValue(VAR_MAGICATKPERCENT, 20);
		break;
	case 4:
		in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, 30);
		break;
	case 5:
		in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, 30);
		break;
	case 6:
		in_cpActor->UpdateParameterValue(VAR_STRAMOUNT, 15);
		in_cpActor->UpdateParameterValue(VAR_INTAMOUNT, 15);
		in_cpActor->UpdateParameterValue(VAR_VITAMOUNT, 15);
		in_cpActor->UpdateParameterValue(VAR_DEXAMOUNT, 15);
		in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, 15);
		in_cpActor->UpdateParameterValue(VAR_LUKAMOUNT, 15);
		break;
	case 7:
		in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, 50);
		break;
	case 8:
		{
			CITZMsg msg;
			msg.m_command = SF_AddExtParam;
			msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
			msg.m_amount = 50;
			in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
		}
		break;
	case 9:
		{
			CITZMsg msg;
			msg.m_command = SF_SubSPconsumption;
			msg.m_pad0 = 30;
			in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
		}
		break;
	case 10:
		in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, 100);
		break;
	case 11:
		in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, 100);
		break;
	}
}

// 0x5a7b99: and takes it back. The flee (8) goes with the adding command and a negative number
// OFFSET: 0x005A7B99
// FUNCTION: fn_09211
void ESTATE_RINGNIBELUNGEN::RemoveNibelungen(CActor* in_cpActor, const int in_Kind)
{
	switch (in_Kind)
	{
	case 1:
		in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, -20);
		in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case 2:
		static_cast<CPC*>(in_cpActor)->UpdateRaceInfo(103, 9999, -20, 0);
		break;
	case 3:
		in_cpActor->UpdateParameterValue(VAR_MAGICATKPERCENT, -20);
		break;
	case 4:
		in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -30);
		break;
	case 5:
		in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, -30);
		break;
	case 6:
		in_cpActor->UpdateParameterValue(VAR_STRAMOUNT, -15);
		in_cpActor->UpdateParameterValue(VAR_INTAMOUNT, -15);
		in_cpActor->UpdateParameterValue(VAR_VITAMOUNT, -15);
		in_cpActor->UpdateParameterValue(VAR_DEXAMOUNT, -15);
		in_cpActor->UpdateParameterValue(VAR_AGIAMOUNT, -15);
		in_cpActor->UpdateParameterValue(VAR_LUKAMOUNT, -15);
		break;
	case 7:
		in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, -50);
		break;
	case 8:
		{
			CITZMsg msg;
			msg.m_command = SF_AddExtParam;
			msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
			msg.m_amount = -50;
			in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
		}
		break;
	case 9:
		{
			CITZMsg msg;
			msg.m_command = SF_SubSPconsumption;
			msg.m_pad0 = -30;
			in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
		}
		break;
	case 10:
		in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, -100);
		break;
	case 11:
		in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, -100);
		break;
	}
}

// OFFSET: 0x005A90AE
// FUNCTION: fn_09269
void ESTATE_RINGNIBELUNGEN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	AddNibelungen(in_cpActor, in_Val2);
}

// OFFSET: 0x005A88B5
// FUNCTION: fn_09248
bool ESTATE_RINGNIBELUNGEN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		in_cpActor->ResetEffective(EFST_RICHMANKIM, 0);
		in_cpActor->ResetEffective(EFST_ETERNALCHAOS, 0);
		in_cpActor->ResetEffective(EFST_DRUMBATTLEFIELD, 0);
		in_cpActor->ResetEffective(EFST_SIEGFRIED, 0);
		in_cpActor->ResetEffective(EFST_ROKISWEIL, 0);
		in_cpActor->ResetEffective(EFST_INTOABYSS, 0);
		return true;
	}
	return false;
}

// OFFSET: 0x005A81C6
// FUNCTION: fn_09228
void ESTATE_RINGNIBELUNGEN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	RemoveNibelungen(in_cpActor, in_Val2);
}

// OFFSET: 0x005A90C0
// FUNCTION: fn_09270
void ESTATE_ROKISWEIL::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetHandicapState(HEALTH_CONFUSION, in_cpActor, 1000, 0, 0, 0, 0);
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_BD_ROKISWEIL);
}

// OFFSET: 0x005A894B
// FUNCTION: fn_09249
bool ESTATE_ROKISWEIL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) == 0)
	{
		in_cpActor->ResetEffective(EFST_RICHMANKIM, 0);
		in_cpActor->ResetEffective(EFST_RINGNIBELUNGEN, 0);
		in_cpActor->ResetEffective(EFST_ETERNALCHAOS, 0);
		in_cpActor->ResetEffective(EFST_DRUMBATTLEFIELD, 0);
		in_cpActor->ResetEffective(EFST_SIEGFRIED, 0);
		in_cpActor->ResetEffective(EFST_INTOABYSS, 0);
		return true;
	}
	return false;
}

// OFFSET: 0x005A81D8
// FUNCTION: fn_09229
void ESTATE_ROKISWEIL::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_BD_ROKISWEIL);
}

// OFFSET: 0x005A86FF
// FUNCTION: fn_09244
bool ESTATE_INTOABYSS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_INTOABYSS, 0);
	in_cpActor->ResetEffective(EFST_RICHMANKIM, 0);
	in_cpActor->ResetEffective(EFST_RINGNIBELUNGEN, 0);
	in_cpActor->ResetEffective(EFST_ETERNALCHAOS, 0);
	in_cpActor->ResetEffective(EFST_DRUMBATTLEFIELD, 0);
	in_cpActor->ResetEffective(EFST_SIEGFRIED, 0);
	in_cpActor->ResetEffective(EFST_ROKISWEIL, 0);
	return true;
}

// OFFSET: 0x005A9163
// FUNCTION: fn_09273
void ESTATE_SIEGFRIED::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CPC* pc = static_cast<CPC*>(in_cpActor);
	pc->m_resistByProperty.Set(2, in_Val2);
	pc->m_resistByProperty.Set(1, in_Val2);
	pc->m_resistByProperty.Set(3, in_Val2);
	pc->m_resistByProperty.Set(4, in_Val2);
	pc->m_fvars_ResistHandicapState.Set(10, in_Val3);
	pc->m_fvars_ResistHandicapState.Set(1, in_Val3);
	pc->m_fvars_ResistHandicapState.Set(2, in_Val3);
	pc->m_fvars_ResistHandicapState.Set(3, in_Val3);
	pc->m_fvars_ResistHandicapState.Set(7, in_Val3);
	pc->m_fvars_ResistHandicapState.Set(4, in_Val3);
	pc->m_fvars_ResistHandicapState.Set(8, in_Val3);
}

// OFFSET: 0x005A8A58
// FUNCTION: fn_09252
bool ESTATE_SIEGFRIED::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(m_EfstID, 0) <= io_Val1)
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		in_cpActor->ResetEffective(EFST_RICHMANKIM, 0);
		in_cpActor->ResetEffective(EFST_RINGNIBELUNGEN, 0);
		in_cpActor->ResetEffective(EFST_ETERNALCHAOS, 0);
		in_cpActor->ResetEffective(EFST_DRUMBATTLEFIELD, 0);
		in_cpActor->ResetEffective(EFST_ROKISWEIL, 0);
		in_cpActor->ResetEffective(EFST_INTOABYSS, 0);
		return true;
	}
	return false;
}

// OFFSET: 0x005A826E
// FUNCTION: fn_09232
void ESTATE_SIEGFRIED::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CPC* pc = static_cast<CPC*>(in_cpActor);
	pc->m_resistByProperty.Set(2, -in_Val2);
	pc->m_resistByProperty.Set(1, -in_Val2);
	pc->m_resistByProperty.Set(3, -in_Val2);
	pc->m_resistByProperty.Set(4, -in_Val2);
	pc->m_fvars_ResistHandicapState.Set(10, -in_Val3);
	pc->m_fvars_ResistHandicapState.Set(1, -in_Val3);
	pc->m_fvars_ResistHandicapState.Set(2, -in_Val3);
	pc->m_fvars_ResistHandicapState.Set(3, -in_Val3);
	pc->m_fvars_ResistHandicapState.Set(7, -in_Val3);
	pc->m_fvars_ResistHandicapState.Set(4, -in_Val3);
	pc->m_fvars_ResistHandicapState.Set(8, -in_Val3);
}

// OFFSET: 0x0043F1EC
// FUNCTION: fn_02004
void ESTATE_CLAIRVOYANCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CPC* pc = static_cast<CPC*>(in_cpActor);
	const int old = pc->m_fvars_Clairvoyance();
	pc->m_fvars_Clairvoyance.Set(1);
	if (old == 0)
	{
		PACKET_ZC_CLAIRVOYANCE_STATE packet;
		packet.PacketType = 0xaf5;
		packet.isOn = true;
		in_cpActor->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x0043F100
// FUNCTION: fn_01999
bool ESTATE_CLAIRVOYANCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_CLAIRVOYANCE, 0) != 0)
		in_cpActor->ResetEffective(EFST_CLAIRVOYANCE, 0);
	return true;
}

// OFFSET: 0x0043F0A9
// FUNCTION: fn_01997
void ESTATE_CLAIRVOYANCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CPC* pc = static_cast<CPC*>(in_cpActor);
	pc->m_fvars_Clairvoyance.Set(-1);
	if (pc->m_fvars_Clairvoyance() == 0)
	{
		PACKET_ZC_CLAIRVOYANCE_STATE packet;
		packet.PacketType = 0xaf5;
		packet.isOn = false;
		in_cpActor->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x0043FE34
// FUNCTION: fn_02040
void ESTATE_GS_MADNESSCANCEL::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetEffective(EFST_DISABLEMOVE, in_Time, 1, 0, 0, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x0043FBA0
// FUNCTION: fn_02032
bool ESTATE_GS_MADNESSCANCEL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_HEAT_BARREL, 0) == 0 && in_cpActor->GetEffective(EFST_P_ALTER, 0) == 0)
		return true;
	return false;
}

// OFFSET: 0x0043F8AE
// FUNCTION: fn_02023
void ESTATE_GS_MADNESSCANCEL::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_DISABLEMOVE, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005AF73A
// FUNCTION: fn_09534
void ESTATE_ONAIR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(ASB6_TASK(new(std::nothrow) CTask_ONAIR()));
}

// FOLDED: fn_08216
bool ESTATE_ONAIR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetEffective(m_EfstID, 0) == 0;
}

// OFFSET: 0x005AE774
// FUNCTION: fn_09495
void ESTATE_ONAIR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(0x54);
}

// FOLDED: fn_08216
bool ESTATE_HAT_EFFECT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetEffective(m_EfstID, 0) == 0;
}

// 0x43fc42
// FOLDED: fn_02035
bool ESTATE_CASH_PLUSEXP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x43fc42
// OFFSET: 0x0043FC42
// FUNCTION: fn_02035
bool ESTATE_CASH_DEATHPENALTY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x43fc42
// FOLDED: fn_02035
bool ESTATE_CASH_RECEIVEITEM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x43fc42
// FOLDED: fn_02035
bool ESTATE_CASH_PLUSONLYJOBEXP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// 0x5a90f1: val1 is an index and a value of a byte each
// OFFSET: 0x005A90F1
// FUNCTION: fn_09271
void ESTATE_SA_WEAPON_PROPERTY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarind_MagicDamagePercent_Property.Set((unsigned char)in_Val1, (unsigned char)((unsigned int)in_Val1 >> 8));
}

// 0x5a81f2
// OFFSET: 0x005A81F2
// FUNCTION: fn_09230
void ESTATE_SA_WEAPON_PROPERTY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_Val1 > 0)
		in_cpActor->m_fvarind_MagicDamagePercent_Property.Set((unsigned char)in_Val1, -(int)(unsigned char)((unsigned int)in_Val1 >> 8));
}
