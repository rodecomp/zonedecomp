// EStateTypeInfo_Homun.obj: the homunculus S skills' effect states (base build PDB): Needle of Paralyze, Pain Killer,
// Overed Boost, Midnight Frenzy's post delay, Goldene Ferse, Angriffs Modus, Tinder Breaker, CBC, EQC, Granitic Armor,
// Pyroclastic and Volcanic Ash.
#include "../shared/AegisChanges.h"
#include "../../common/packet.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "EStateTypeInfo_Homun.h"
#include "Actor.h"
#include "NPC.h"
#include "ActorScheduler.h"
#include "CharacterMgr.h"
#include "CharBuff.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_MH_ANGRIFFS_MODUS.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>
#include <map>

// CActor's members not declared in Actor.h yet

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_SKILLINFO_UPDATE2
{
	short PacketType;
	unsigned short SKID;
	int type;
	short level;
	short spcost;
	short attackRange;
	bool upgradable;
};
#pragma pack(pop)

class CTask_ANGRIFFS_MODUS : public ActorScheduler::CTask
{
public:
	// a second's HP and SP; at none the homunculus dies or the mode ends
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_HP, -100);
		in_cpActor->UpdateParameterValue(VAR_SP, -20);
		int hp = 0;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		if (hp == 0)
		{
			if (in_cpActor->GetType() == NPC_HO_TYPE)
				((CNPC*)in_cpActor)->OnDead(0);
			return true;
		}
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp == 0)
		{
			in_cpActor->ResetEffective(EFST_ANGRIFFS_MODUS, 0);
			return true;
		}
		m_Time += 1000;
		return false;
	}
	CTask_ANGRIFFS_MODUS() : CTask(76, timeGetTime())
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_ANGRIFFS_MODUS() {}
};

class CTask_CBC_HP : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_HP, -m_Amount);
		int hp;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		if (hp <= 1)
		{
			in_cpActor->ResetEffective(EFST_CBC, 0);
			return true;
		}
		m_Time += m_Interval;
		return false;
	}
	CTask_CBC_HP(int in_Amount, int in_Interval) : CTask(78, timeGetTime())
	{
		m_Amount = in_Amount;
		m_Interval = in_Interval;
		m_Time = timeGetTime() + m_Interval;
	}
	virtual ~CTask_CBC_HP() {}
private:
	int m_Amount;  // +0xc
	int m_Interval;  // +0x10
};

class CTask_CBC_SP : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_Amount);
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp == 0)
		{
			in_cpActor->ResetEffective(EFST_CBC, 0);
			return true;
		}
		m_Time += 3000;
		return false;
	}
	CTask_CBC_SP(int in_Amount) : CTask(79, timeGetTime())
	{
		m_Amount = in_Amount;
		m_Time = timeGetTime() + 3000;
	}
	virtual ~CTask_CBC_SP() {}
private:
	int m_Amount;  // +0xc
};
}

// OFFSET: 0x005B4D43
// FUNCTION: fn_09750
void ESTATE_NEEDLE_OF_PARALYZE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	if (in_cpActor->GetType() == PC_TYPE)
	{
		const int percent = in_Val1 * -5;
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(8019, in_Time, percent);
		((CPC*)in_cpActor)->m_pcBattle.SetMDEFPercentInfo(8019, in_Time, percent);
	}
	else
	{
		const int percent = in_Val1 * -5;
		((CNPC*)in_cpActor)->SetDEFPercentInfo(8019, in_Time, percent);
		((CNPC*)in_cpActor)->SetMDEFPercentInfo(8019, in_Time, percent);
	}
}

// OFFSET: 0x005B4634
// FUNCTION: fn_09735
void ESTATE_NEEDLE_OF_PARALYZE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcBattle.ResetDEFPercentInfo(8019);
		((CPC*)in_cpActor)->m_pcBattle.ResetMDEFPercentInfo(8019);
	}
	else
	{
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(8019);
		((CNPC*)in_cpActor)->ResetMDEFPercentInfo(8019);
	}
}

// OFFSET: 0x005B4DDE
// FUNCTION: fn_09752
void ESTATE_PAIN_KILLER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int efst = 577;
	in_cpActor->m_AspdSlowPercentEfstList[efst] = 0;
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->m_fvars_FinalDamage_DEC_Amount.Set(8021, in_Val2);
	EFFECTIVE_INFO* info = in_cpActor->GetEffectiveInfo(1);
	if (info == NULL || info->time != 9999)
		in_cpActor->SetEffective(EFST_ENDURE, in_Time, 1, 0, 0, 0);
}

// OFFSET: 0x005B46FA
// FUNCTION: fn_09737
void ESTATE_PAIN_KILLER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	reinterpret_cast<FactorVAR::BOOLvar&>(in_cpActor->m_fvars_FinalDamage_DEC_Amount).Reset(8021);  // the base build's ICF name of SUMvar's Reset
	EFFECTIVE_INFO* info = in_cpActor->GetEffectiveInfo(1);
	if (info != NULL && info->time != 9999)
		in_cpActor->ResetEffective(EFST_ENDURE, 0);
}

// OFFSET: 0x005B4DA3
// FUNCTION: fn_09751
void ESTATE_OVERED_BOOST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Item_DEF_DEC_Percent.Set(8023, 50);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005B4682
// FUNCTION: fn_09736
void ESTATE_OVERED_BOOST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Item_DEF_DEC_Percent.Reset(8023);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		const int maxSP = ((CPC*)in_cpActor)->GetMaxSP();
		in_cpActor->UpdateParameterValue(VAR_SP, -(maxSP / 2));
	}
	else
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_MODIFY_FULLNESS, -50, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005B4831
// FUNCTION: fn_09741
void ESTATE_MIDNIGHT_FRENZY_POSTDELAY::Send_PACKET_ZC_SKILLINFO_UPDATE2(CActor* in_cpActor, int in_SKLevel,
	int in_bUpgradable, int in_Type)
{
	PACKET_ZC_SKILLINFO_UPDATE2 packet;
	packet.PacketType = HEADER_ZC_SKILLINFO_UPDATE2;
	packet.SKID = SKID_MH_SONIC_CLAW;
	packet.type = in_Type;
	packet.level = in_SKLevel;
	packet.spcost = g_skillTypeInfoMgr.GetSkillSPCost(SKID_MH_SONIC_CLAW, in_SKLevel);
	packet.attackRange = g_skillTypeInfoMgr.GetAttackRange(SKID_MH_SONIC_CLAW, in_SKLevel);
	packet.upgradable = in_bUpgradable != 0;
	if (in_cpActor->GetType() == NPC_HO_TYPE)
		CCharacterMgr::GetObj()->SendMsg(NULL, static_cast<CNPC*>(in_cpActor)->GetParentAID(), CM_SEND_PACKET, sizeof(packet), (int)&packet, 0,
			MSGpar::CVar());
}

// OFFSET: 0x005B4D2C
// FUNCTION: fn_09749
void ESTATE_MIDNIGHT_FRENZY_POSTDELAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	Send_PACKET_ZC_SKILLINFO_UPDATE2(in_cpActor, in_Val1, in_Val2, 4);
}

// OFFSET: 0x005B461D
// FUNCTION: fn_09734
void ESTATE_MIDNIGHT_FRENZY_POSTDELAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	Send_PACKET_ZC_SKILLINFO_UPDATE2(in_cpActor, in_Val1, in_Val2, 1);
}

// OFFSET: 0x005B490B
// FUNCTION: fn_09743
bool ESTATE_GOLDENE_FERSE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	if (in_cpActor->GetEffective(EFST_ANGRIFFS_MODUS, 0))
		in_cpActor->ResetEffective(EFST_ANGRIFFS_MODUS, 0);
	return true;
}

// OFFSET: 0x005B4CF4
// FUNCTION: fn_09748
void ESTATE_GOLDENE_FERSE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, in_Val1);
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_PLUSASPDPERCENT, in_Val2);
}

// OFFSET: 0x005B458E
// FUNCTION: fn_09732
void ESTATE_GOLDENE_FERSE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, -in_Val1);
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_PLUSASPDPERCENT, -in_Val2);
}

// OFFSET: 0x005B48C9
// FUNCTION: fn_09742
bool ESTATE_ANGRIFFS_MODUS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	if (in_cpActor->GetEffective(EFST_GOLDENE_FERSE, 0))
		in_cpActor->ResetEffective(EFST_GOLDENE_FERSE, 0);
	return true;
}

// OFFSET: 0x005B49AF
// FUNCTION: fn_09745
void ESTATE_ANGRIFFS_MODUS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_MH_ANGRIFFS_MODUS* cpSK_MH_ANGRIFFS_MODUS =
		(SK_MH_ANGRIFFS_MODUS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_ANGRIFFS_MODUS);
	if (in_cpActor->GetType() != NPC_HO_TYPE)
		return;
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1 * 5);
	in_cpActor->OnChangeStatusAmount(SKID_MH_ANGRIFFS_MODUS, VAR_PLUSDEFPOWER, 9999, -cpSK_MH_ANGRIFFS_MODUS->GetDEFValue(in_Val1));
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_ATTPOWER, cpSK_MH_ANGRIFFS_MODUS->GetATKValue(in_Val1));
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, -cpSK_MH_ANGRIFFS_MODUS->GetFleeValue(in_Val1));
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_ANGRIFFS_MODUS));
}

// OFFSET: 0x005B441F
// FUNCTION: fn_09729
void ESTATE_ANGRIFFS_MODUS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_MH_ANGRIFFS_MODUS* cpSK_MH_ANGRIFFS_MODUS =
		(SK_MH_ANGRIFFS_MODUS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_ANGRIFFS_MODUS);
	if (in_cpActor->GetType() != NPC_HO_TYPE)
		return;
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1 * -5);
	in_cpActor->ResetStatusAmount(SKID_MH_ANGRIFFS_MODUS, 0);
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_ATTPOWER, -cpSK_MH_ANGRIFFS_MODUS->GetATKValue(in_Val1));
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_BASICAVOIDANCE, cpSK_MH_ANGRIFFS_MODUS->GetFleeValue(in_Val1));
	in_cpActor->DeleteSchedule(76);
}

// Val1: the AID of the other side of the hold; ending it here ends the other's state too
// OFFSET: 0x005B494D
// FUNCTION: fn_09744
bool ESTATE_TINDER_BREAKER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	int otherAID = in_cpActor->GetEffective(m_EfstID, 0);
	in_cpActor->ResetEffective(m_EfstID, 0);
	if (otherAID != 0 && io_Val1 != otherAID)
	{
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter(otherAID, 4);
		if (other != NULL)
			other->ResetEffective(EFST_TINDER_BREAKER, 0);
	}
	return true;
}

// OFFSET: 0x005B4EAC
// FUNCTION: fn_09754
void ESTATE_TINDER_BREAKER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
}

// OFFSET: 0x005B4797
// FUNCTION: fn_09739
void ESTATE_TINDER_BREAKER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
}

// OFFSET: 0x005B4B2A
// FUNCTION: fn_09746
void ESTATE_CBC::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_CBC_HP(in_Val1, 2000)));
	if (in_cpActor->GetType() == NPC_MOB_TYPE)
		in_cpActor->InsertSchedule(
			std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_CBC_HP(in_Val2 * 10, 3000)));
	else
		in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_CBC_SP(in_Val2)));
}

// OFFSET: 0x005B4503
// FUNCTION: fn_09730
void ESTATE_CBC::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(78);
	if (in_cpActor->GetType() == NPC_MOB_TYPE)
		in_cpActor->DeleteSchedule(78);
	else
		in_cpActor->DeleteSchedule(79);
}

// OFFSET: 0x005B4C7B
// FUNCTION: fn_09747
void ESTATE_EQC::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val1 * 2);
	int percent = in_Val1 * -5;
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcBattle.SetATKPercentInfo(8038, in_Time, percent);
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(8038, in_Time, percent);
	}
	else
	{
		((CNPC*)in_cpActor)->SetATKPercentInfo(8038, in_Time, percent);
		((CNPC*)in_cpActor)->SetDEFPercentInfo(8038, in_Time, percent);
	}
}

// OFFSET: 0x005B4532
// FUNCTION: fn_09731
void ESTATE_EQC::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1 * 2);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcBattle.ResetATKPercentInfo(8038);
		((CPC*)in_cpActor)->m_pcBattle.ResetDEFPercentInfo(8038);
	}
	else
	{
		((CNPC*)in_cpActor)->ResetATKPercentInfo(8038);
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(8038);
	}
}

// the armor's end takes Val2 percent of the max HP, leaving one at least
// OFFSET: 0x005B45CA
// FUNCTION: fn_09733
void ESTATE_GRANITIC_ARMOR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	int maxHP;
	int hp;
	in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
	in_cpActor->GetParameterValue(VAR_HP, hp);
	int damage = maxHP * in_Val2 / 100;
	if (hp < damage)
		in_cpActor->UpdateParameterValue(VAR_HP, 1 - hp);
	else
		in_cpActor->UpdateParameterValue(VAR_HP, -damage);
}

// OFFSET: 0x005B4E5C
// FUNCTION: fn_09753
void ESTATE_PYROCLASTIC::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarh_ATK_Property.Set(8042, 3);
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
	else
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_ATTPOWER, in_Val2);
}

// OFFSET: 0x005B4747
// FUNCTION: fn_09738
void ESTATE_PYROCLASTIC::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarh_ATK_Property.Reset(8042);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	}
	else
	{
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	}
}

// OFFSET: 0x005B4EDA
// FUNCTION: fn_09755
void ESTATE_VOLCANIC_ASH::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != NPC_MOB_TYPE)
		return;
	int race = 0;
	int property = PROPERTY_NOTHING;
	in_cpActor->GetParameterValue(VAR_RACE, race);
	in_cpActor->GetParameterValue(VAR_ARMORPROPERTY, property);
	if (race == RACETYPE_PLANT)
		((CNPC*)in_cpActor)->SetDEFPercentInfo(8043, in_Time, -50);
	if (property % 10 == 1)
		((CNPC*)in_cpActor)->SetATKPercentInfo(8043, in_Time, -50);
}

// OFFSET: 0x005B47C5
// FUNCTION: fn_09740
void ESTATE_VOLCANIC_ASH::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != NPC_MOB_TYPE)
		return;
	int race = 0;
	int property = PROPERTY_NOTHING;
	in_cpActor->GetParameterValue(VAR_RACE, race);
	in_cpActor->GetParameterValue(VAR_ARMORPROPERTY, property);
	if (race == RACETYPE_PLANT)
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(8043);
	if (property % 10 == 1)
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(8043);  // the base build resets DEF here too (ATK stays)
}
