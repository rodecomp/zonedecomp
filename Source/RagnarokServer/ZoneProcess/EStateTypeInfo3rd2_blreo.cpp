// EStateTypeInfo3rd2_blreo.obj: the Shadow Chaser's curses and the Wanderer's and Minstrel's songs (base build PDB).
// Tasks in an anonymous namespace drain or restore HP and SP every few seconds.
#include "../shared/AegisChanges.h"
#include "ITP.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "TestTrace.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "EStateTypeInfoAll.h"
#include "EStateTypeInfo3rd2_WandererMinstrel.h"
#include "Actor.h"
#include "NPC.h"
#include "ActorScheduler.h"
#include "CharacterMgr.h"
#include "CharBuff.h"
#include "PCClientUpdater.h"
#include "PCItemInventoryMgr.h"
#include "PCPacketHandler.h"
#include "SkillID.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_SC_DEADLYINFECT.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>

// CPC's members not declared in PC.h yet
// CActor's buff parameters (+0x48c), not declared in Actor.h yet
// EFFECTIVE_INFO: the end time, then three values

namespace
{
// the handicap states and effective states DEADLYINFECT passes on
const int HandicapStateList[] = { 6, 10, 8, 7, 9, 12, 256, 30, 33 };
const int EffectList[] = { 34, 342, 343, 344, 345, 346, 347, 348, 349, 399 };

class CTask_SIRCLEOFNATURE : public ActorScheduler::CTask
{
public:
	// trades SP for HP every second; ends without the SP
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp < m_SP)
		{
			in_cpActor->UpdateEffectiveTime(EFST_SIRCLEOFNATURE, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(VAR_SP, -m_SP);
		in_cpActor->UpdateParameterValue(VAR_HP, m_HP);
		m_Time += 1000;
		return false;
	}
	CTask_SIRCLEOFNATURE(const int in_SP, const int in_HP) : CTask(5, timeGetTime()), m_SP(in_SP), m_HP(in_HP)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_SIRCLEOFNATURE() {}
private:
	int m_SP;
	int m_HP;
};

class CTask_SONG_OF_MANA : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, m_SP);
		m_Time += 5000;
		return false;
	}
	CTask_SONG_OF_MANA(const int in_SP) : CTask(7, timeGetTime()), m_SP(in_SP)
	{
		m_Time = timeGetTime() + 5000;
	}
	virtual ~CTask_SONG_OF_MANA() {}
private:
	int m_SP;
};

// the time between two losses (name ours)
inline int GetSaturdayNightFeverInterval(const int in_Level)
{
	switch (in_Level)
	{
	case 1: return 10000;
	case 2: return 8000;
	case 3: return 6000;
	case 4: return 4000;
	case 5: return 2000;
	}
	return 0;
}

class CTask_SATURDAY_NIGHT_FEVER : public ActorScheduler::CTask
{
public:
	// one percent of the maximum HP and SP, never the last point
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		int hp = 0;
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		int spCost = (int)(maxSP * 0.01);
		int hpCost = (int)(maxHP * 0.01);
		if (sp - spCost <= 0)
			spCost = sp - 1;
		if (hp - hpCost <= 0)
			hpCost = hp - 1;
		in_cpActor->UpdateParameterValue(VAR_SP, -spCost);
		in_cpActor->UpdateParameterValue(VAR_HP, -hpCost);
		m_Time += m_Interval;
		return false;
	}
	CTask_SATURDAY_NIGHT_FEVER(const int in_Interval) : CTask(8, timeGetTime()), m_Interval(in_Interval)
	{
		m_Time = timeGetTime() + m_Interval;
	}
	virtual ~CTask_SATURDAY_NIGHT_FEVER() {}
private:
	int m_Interval;
};

class CTask_STOMACHACHE : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		in_cpActor->UpdateParameterValue(VAR_SP, (int)(maxSP * -0.02));
		if (in_cpActor->GetType() == PC_TYPE)
			(static_cast<CPC*>(in_cpActor)->m_packetHandler).RequestSit();
		m_Time += 10000;
		return false;
	}
	CTask_STOMACHACHE() : CTask(40, timeGetTime())
	{
		m_Time = timeGetTime() + 10000;
	}
	virtual ~CTask_STOMACHACHE() {}
};

#pragma pack(push, 1)
struct AegisB2_PACKET_CZ_REQUEST_MOVE
{
	short PacketType;
	unsigned char dest[3];
};
#pragma pack(pop)
}

// OFFSET: 0x005B0845
// FUNCTION: fn_09582
void ESTATE_DEADLYINFECT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->GetType();
}

// OFFSET: 0x005B02C8
// FUNCTION: fn_09559
bool IsAgitTrigerNPC(int in_Job)
{
	if (in_Job == 1288 || (in_Job > 1904 && in_Job <= 1908))
		return true;
	return false;
}

// OFFSET: 0x005B02EE
// FUNCTION: fn_09560
bool IsAgitTrigerNPC(CCharacter* in_cpCharacter)
{
	int job = -1;
	in_cpCharacter->GetParameterValue(VAR_JOB, job);
	return IsAgitTrigerNPC(job);
}

// a hit from an actor under DEADLYINFECT passes its handicap states and effective states on
// OFFSET: 0x005B10B2
// FUNCTION: fn_09598
void ESTATE_DEADLYINFECT::TransferEFST(CActor* in_cpSrc, CActor* in_cpDest) const
{
	static SK_SC_DEADLYINFECT* cpSK_SC_DEADLYINFECT =
		(SK_SC_DEADLYINFECT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_DEADLYINFECT);

	const int level = in_cpSrc->GetEffective(EFST_DEADLYINFECT, 0);
	if (level <= 0)
		return;
	if (IsAgitTrigerNPC(in_cpDest))
		return;
	const int percent = cpSK_SC_DEADLYINFECT->GetSuccessPercent(level);
	if (GetServerRandom(0, 20000) % 100 >= percent)
		return;

	for (int i = 0; i < sizeof(HandicapStateList) / sizeof(HandicapStateList[0]); ++i)
	{
		const int state = HandicapStateList[i];
		if (in_cpSrc->IsHandicapState(state) && !in_cpDest->IsHandicapState(state))
		{
			const unsigned long remain = in_cpSrc->GetHandcapStateRemainTime(state);
			if (remain != 0)
				in_cpSrc->SetHandicapState(state, in_cpDest, 1000, 0, remain, 0, 0);
		}
	}

	const unsigned long now = timeGetTime();
	for (int i = 0; i < sizeof(EffectList) / sizeof(EffectList[0]); ++i)
	{
		const int efst = EffectList[i];
		if (in_cpSrc->GetEffective(efst, 0) && !in_cpDest->GetEffective(efst, 0))
		{
			EFFECTIVE_INFO* info = in_cpSrc->GetEffectiveInfo(efst);
			if (info != NULL)
			{
				const unsigned long endTime = ((info)->time);
				int time;
				if (endTime > now)
					time = endTime - now;
				else
					time = 0;
				if (endTime == 9999)
					time = endTime;
				in_cpDest->SetEffective(efst, time, ((info)->val[0]), ((info)->val[1]),
					((info)->val[2]), 0);
			}
		}
	}
}

// OFFSET: 0x005B08A5
// FUNCTION: fn_09584
void ESTATE_ENERVATION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int type = in_cpActor->GetType();
	if (type == PC_TYPE)
		((CPC*)in_cpActor)->m_pcBattle.SetATKPercentInfo(SKID_SC_ENERVATION, in_Time, -in_Val1);
	else if (type == NPC_MOB_TYPE)
		((CNPC*)in_cpActor)->SetATKPercentInfo(SKID_SC_ENERVATION, in_Time, -in_Val1);
}

// OFFSET: 0x005B0404
// FUNCTION: fn_09564
void ESTATE_ENERVATION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	const int type = in_cpActor->GetType();
	if (type == PC_TYPE)
		((CPC*)in_cpActor)->m_pcBattle.ResetATKPercentInfo(SKID_SC_ENERVATION);
	else if (type == NPC_MOB_TYPE)
		((CNPC*)in_cpActor)->ResetATKPercentInfo(SKID_SC_ENERVATION);
}

// OFFSET: 0x005B08F1
// FUNCTION: fn_09585
void ESTATE_GROOMY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, -in_Val3);
}

// OFFSET: 0x005B043E
// FUNCTION: fn_09565
void ESTATE_GROOMY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->UpdateParameterValue(VAR_HITSUCCESSVALUE, in_Val3);
}

// OFFSET: 0x005B0928
// FUNCTION: fn_09586
void ESTATE_IGNORANCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_SkillUseBlock();
}

// OFFSET: 0x005B0473
// FUNCTION: fn_09566
void ESTATE_IGNORANCE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_SkillUseBlock();
}

// in_Val2: low byte the ASPD amount, the next byte the status amount
// OFFSET: 0x005B0937
// FUNCTION: fn_09587
void ESTATE_LAZINESS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	if (in_cpActor->GetType() == PC_TYPE)
		(static_cast<CPC*>(in_cpActor)->m_characterInfo.reduceSpellCastTime) -= (char)in_Val2;
	in_cpActor->OnChangeStatusAmount(SKID_SC_LAZINESS, VAR_BASICAVOIDANCE, 9999, -(in_Val2 << 16 >> 24));
}

// OFFSET: 0x005B0482
// FUNCTION: fn_09567
void ESTATE_LAZINESS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	if (in_cpActor->GetType() == PC_TYPE)
		(static_cast<CPC*>(in_cpActor)->m_characterInfo.reduceSpellCastTime) += (char)in_Val2;
	in_cpActor->ResetStatusAmount(SKID_SC_LAZINESS, 0);
}

// OFFSET: 0x005B0FCB
// FUNCTION: fn_09596
void ESTATE_UNLUCKY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_SC_UNLUCKY, VAR_CRITICALSUCCESSVALUE, 9999, (char)in_Val2 * -10);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)in_cpActor;
		static_cast<CPC*>(pc)->m_fvars_PerfectDodge.Set((in_Val2 << 16 >> 24) * -10);
		pc->m_pcClientUpdater.NotifyParameter(VAR_PLUSAVOIDSUCCESSVALUE, pc->GetPlusAvoidableSucPerOnClient());
	}
}

// OFFSET: 0x005B0643
// FUNCTION: fn_09575
void ESTATE_UNLUCKY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_SC_UNLUCKY, 0);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)in_cpActor;
		static_cast<CPC*>(pc)->m_fvars_PerfectDodge.Set((in_Val2 << 16 >> 24) * 10);
		pc->m_pcClientUpdater.NotifyParameter(VAR_PLUSAVOIDSUCCESSVALUE, pc->GetPlusAvoidableSucPerOnClient());
	}
}

// a skill under UNLUCKY costs zeny (val1's high word)
// OFFSET: 0x005B125B
// FUNCTION: fn_09599
bool ESTATE_UNLUCKY::UseSkill(CPC* in_cpPC)
{
	const int zeny = in_cpPC->GetEffective(EFST_UNLUCKY, 1) >> 16;
	if (!in_cpPC->CheckZeny(zeny))
		return false;
	in_cpPC->UpdateParameterValue(VAR_MONEY, -zeny);
	return true;
}

// OFFSET: 0x005B1030
// FUNCTION: fn_09597
void ESTATE_WEAKNESS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val2);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_RARM);
		((CPC*)in_cpActor)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_LARM);
		((CPC*)in_cpActor)->CheckWeaponState();
	}
	in_cpActor->SetEffective(EFST_NOEQUIPWEAPON, 9999, m_EfstID, 0, 0, 0);
	in_cpActor->SetEffective(EFST_NOEQUIPSHIELD, 9999, m_EfstID, 0, 0, 0);
}

// OFFSET: 0x005B0697
// FUNCTION: fn_09576
void ESTATE_WEAKNESS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val2);
	if (m_EfstID == in_cpActor->GetEffective(EFST_NOEQUIPWEAPON, 0))
		in_cpActor->ResetEffective(EFST_NOEQUIPWEAPON, 0);
	if (m_EfstID == in_cpActor->GetEffective(EFST_NOEQUIPSHIELD, 0))
		in_cpActor->ResetEffective(EFST_NOEQUIPSHIELD, 0);
}

// OFFSET: 0x005B0E7A
// FUNCTION: fn_09594
void ESTATE_STRIPACCESSARY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_ACCESSORY1);
		((CPC*)in_cpActor)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_ACCESSORY2);
		((CPC*)in_cpActor)->CheckWeaponState();
		in_cpActor->SetEffective(EFST_NOEQUIPACCESSARY, 9999, m_EfstID, 0, 0, 0);
	}
	else
	{
		int dex = 0;
		int intValue = 0;
		int luk = 0;
		in_cpActor->GetParameterValue(VAR_INT, dex);
		in_cpActor->GetParameterValue(VAR_DEX, intValue);
		in_cpActor->GetParameterValue(VAR_LUK, luk);
		in_cpActor->OnChangeStatusAmount(SKID_SC_STRIPACCESSARY, VAR_INT, 9999, (int)-(dex * 0.2));
		in_cpActor->OnChangeStatusAmount(SKID_SC_STRIPACCESSARY, VAR_DEX, 9999, (int)-(intValue * 0.2));
		in_cpActor->OnChangeStatusAmount(SKID_SC_STRIPACCESSARY, VAR_LUK, 9999, (int)-(luk * 0.2));
	}
}

// OFFSET: 0x005B05D6
// FUNCTION: fn_09573
void ESTATE_STRIPACCESSARY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		if (m_EfstID == in_cpActor->GetEffective(EFST_NOEQUIPACCESSARY, 0))
			in_cpActor->ResetEffective(EFST_NOEQUIPACCESSARY, 0);
	}
	else
	{
		in_cpActor->ResetStatusAmount(SKID_SC_STRIPACCESSARY, 0);
	}
}

// FOLDED: fn_09577
bool ESTATE_HARMONIZE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// OFFSET: 0x005B0FA5
// FUNCTION: fn_09595
void ESTATE_SYMPHONY_LOVE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnMsg(NULL, in_cpActor, CM_SET_MDEFPERCENT, SKID_WA_SYMPHONY_OF_LOVER, 9999, in_Val2, MSGpar::CVar());
}

// OFFSET: 0x005B0623
// FUNCTION: fn_09574
void ESTATE_SYMPHONY_LOVE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnMsg(NULL, in_cpActor, CM_RESET_MDEFPERCENT, SKID_WA_SYMPHONY_OF_LOVER, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005A7450
// FUNCTION: fn_09199
void ESTATE_NETHERWORLD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
}

// OFFSET: 0x005A5F54
// FUNCTION: fn_09151
void ESTATE_NETHERWORLD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
}

// OFFSET: 0x005B030F
// FUNCTION: fn_09561
int ESTATE_NETHERWORLD::ModifyTime(int in_Time, CCharacter* in_cpTarget)
{
	int level = 1;
	int jobLevel = 1;
	in_cpTarget->GetParameterValue(VAR_CLEVEL, level);
	in_cpTarget->GetParameterValue(VAR_JOBLEVEL, jobLevel);
	const int time = in_Time - (level / 50 + jobLevel / 10) * 1000;
	return time < 4000 ? 4000 : time;
}

// OFFSET: 0x005B077A
// FUNCTION: fn_09579
bool ESTATE_SIREN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	int job = -1;
	in_cpActor->GetParameterValue(VAR_JOB, job);
	if (job < 0 || job == JT_EMPELIUM)
		return false;
	return true;
}

// a monster under the siren's song walks to the singer (in_Val2), a cell off
// OFFSET: 0x005B0B96
// FUNCTION: fn_09591
void ESTATE_SIREN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() != NPC_MOB_TYPE)
		return;
	const int npcType = ((CNPC*)in_cpActor)->m_npcType;
	int isBoss = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, isBoss);
	if (isBoss == 1 || npcType == 15 || npcType == 11)
		return;

	const int singerId = in_Val2;
	CCharacter* singer = CCharacterMgr::GetObj()->FindCharacter(singerId, PC_TYPE);
	if (singer == NULL)
		return;

	int xPos = 0;
	int yPos = 0;
	singer->GetParameterValue(VAR_CURXPOS, xPos);
	singer->GetParameterValue(VAR_CURYPOS, yPos);
	const int dx = GetServerRandom(0, 20000) % 2 ? 1 : -1;
	xPos += dx;
	const int dy = GetServerRandom(0, 20000) % 2 ? 1 : -1;
	yPos += dy;

	AegisB2_PACKET_CZ_REQUEST_MOVE packet;
	packet.dest[0] = (unsigned char)(xPos >> 2);
	packet.dest[1] = (unsigned char)((xPos << 6) | ((yPos >> 4) & 0x3f));
	packet.dest[2] = (unsigned char)(yPos << 4);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_MOVE, (int)&packet, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005B0369
// FUNCTION: fn_09562
int ESTATE_SIREN::ModifyTime(int in_Time, CCharacter* in_cpTarget)
{
	int level = 1;
	int jobLevel = 1;
	in_cpTarget->GetParameterValue(VAR_CLEVEL, level);
	in_cpTarget->GetParameterValue(VAR_JOBLEVEL, jobLevel);
	const int time = in_Time - (jobLevel / 5 + level / 10) * 1000;
	return time < 10000 ? 10000 : time;
}

// OFFSET: 0x005B0AF9
// FUNCTION: fn_09590
void ESTATE_SIRCLEOFNATURE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_SIRCLEOFNATURE(in_Val2, in_Val3)));
}

// OFFSET: 0x005B0594
// FUNCTION: fn_09570
void ESTATE_SIRCLEOFNATURE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(5);
}

// OFFSET: 0x005B0CBD
// FUNCTION: fn_09592
void ESTATE_SONG_OF_MANA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_SONG_OF_MANA(in_Val2)));
}

// OFFSET: 0x005B05A5
// FUNCTION: fn_09571
void ESTATE_SONG_OF_MANA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(7);
}

// OFFSET: 0x005B0854
// FUNCTION: fn_09583
void ESTATE_ECHOSONG::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(SKID_MI_ECHOSONG, 9999, in_Val2);
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
		((CNPC*)in_cpActor)->SetDEFPercentInfo(SKID_MI_ECHOSONG, 9999, in_Val2);
}

// OFFSET: 0x005B03C3
// FUNCTION: fn_09563
void ESTATE_ECHOSONG::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		((CPC*)in_cpActor)->m_pcBattle.ResetDEFPercentInfo(SKID_MI_ECHOSONG);
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(SKID_MI_ECHOSONG);
}

// OFFSET: 0x005B0718
// FUNCTION: fn_09578
bool ESTATE_SATURDAY_NIGHT_FEVER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0))
		return false;
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		int isBoss = 0;
		in_cpActor->GetParameterValue(VAR_CLASS, isBoss);
		if (isBoss == 1)
			return false;
	}
	return true;
}

// OFFSET: 0x005B09A2
// FUNCTION: fn_09589
void ESTATE_SATURDAY_NIGHT_FEVER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, GetATKAmount(in_Val1));
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(SKID_WM_SATURDAY_NIGHT_FEVER, 9999, GetDEFpercent(in_Val1));
	}
	else if (in_cpActor->IsActor())
	{
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_ATTPOWER, GetATKAmount(in_Val1));
		((CNPC*)in_cpActor)->SetDEFPercentInfo(SKID_WM_SATURDAY_NIGHT_FEVER, 9999, GetDEFpercent(in_Val1));
	}

	in_cpActor->OnChangeStatusAmount(SKID_WM_SATURDAY_NIGHT_FEVER, VAR_BASICAVOIDANCE, 9999, GetFLEEpercent(in_Val1));
	in_cpActor->ValidTest_ItemUseBlock();
	in_cpActor->InsertSchedule(std::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_SATURDAY_NIGHT_FEVER(GetInterval(in_Val1))));
}

// OFFSET: 0x005B04D9
// FUNCTION: fn_09569
void ESTATE_SATURDAY_NIGHT_FEVER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -GetATKAmount(in_Val1));
		((CPC*)in_cpActor)->m_pcBattle.ResetDEFPercentInfo(SKID_WM_SATURDAY_NIGHT_FEVER);
	}
	else if (in_cpActor->IsActor())
	{
		(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_ATTPOWER, -GetATKAmount(in_Val1));
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(SKID_WM_SATURDAY_NIGHT_FEVER);
	}
	in_cpActor->ResetStatusAmount(SKID_WM_SATURDAY_NIGHT_FEVER, 165);
	in_cpActor->ValidTest_ItemUseBlock();
	in_cpActor->DeleteSchedule(8);
	in_cpActor->SetEffective(EFST_SITDOWN_FORCE, 3000, SKID_WM_SATURDAY_NIGHT_FEVER, 0, 0, 0);
}

// OFFSET: 0x005B01C6
// FUNCTION: fn_09555
int ESTATE_SATURDAY_NIGHT_FEVER::GetATKAmount(int in_Level) const
{
	switch (in_Level)
	{
	case 1: return 100;
	case 2: return 200;
	case 3: return 300;
	case 4: return 400;
	case 5: return 500;
	default: return 0;
	}
}

// OFFSET: 0x005B0246
// FUNCTION: fn_09557
int ESTATE_SATURDAY_NIGHT_FEVER::GetDEFpercent(int in_Level) const
{
	switch (in_Level)
	{
	case 1: return -20;
	case 2: return -30;
	case 3: return -40;
	case 4: return -50;
	case 5: return -60;
	default: return 0;
	}
}

// OFFSET: 0x005B020C
// FUNCTION: fn_09556
int ESTATE_SATURDAY_NIGHT_FEVER::GetFLEEpercent(int in_Level) const
{
	switch (in_Level)
	{
	case 1: return -50;
	case 2: return -60;
	case 3: return -70;
	case 4: return -80;
	case 5: return -90;
	default: return 0;
	}
}

// OFFSET: 0x005B0280
// FUNCTION: fn_09558
unsigned long ESTATE_SATURDAY_NIGHT_FEVER::GetInterval(int in_Level) const
{
	switch (in_Level)
	{
	case 1: return 10000;
	case 2: return 8000;
	case 3: return 6000;
	case 4: return 4000;
	case 5: return 2000;
	default: return 0;
	}
}

// OFFSET: 0x005B07BE
// FUNCTION: fn_09580
bool ESTATE_SITDOWN_FORCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	if (in_cpActor->GetType() == PC_TYPE)
		(static_cast<CPC*>(in_cpActor)->m_packetHandler).RequestSit();
	return true;
}

// OFFSET: 0x005B0989
// FUNCTION: fn_09588
void ESTATE_LERADS_DEW::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, in_Val2);
}

// OFFSET: 0x005B04BE
// FUNCTION: fn_09568
void ESTATE_LERADS_DEW::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, -in_Val2);
}

// OFFSET: 0x005B07F1
// FUNCTION: fn_09581
bool ESTATE_STOMACHACHE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	int vit = 0;
	in_cpActor->GetParameterValue(VAR_VIT, vit);
	io_Time += vit / -10 * 1000;
	if (io_Time <= 0)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005B0D54
// FUNCTION: fn_09593
void ESTATE_STOMACHACHE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	const int amount = -GetServerRandom(5, 10);
	in_cpActor->OnChangeStatusAmount(SKID_GN_SLINGITEM, VAR_STR, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_GN_SLINGITEM, VAR_AGI, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_GN_SLINGITEM, VAR_VIT, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_GN_SLINGITEM, VAR_INT, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_GN_SLINGITEM, VAR_DEX, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_GN_SLINGITEM, VAR_LUK, 9999, amount);
	in_cpActor->InsertSchedule(std::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_STOMACHACHE()));
}

// OFFSET: 0x005B05B6
// FUNCTION: fn_09572
void ESTATE_STOMACHACHE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_GN_SLINGITEM, 0);
	in_cpActor->DeleteSchedule(40);
}

// ICF-folded into the keeper named on each line: the base linker kept one copy, the logic is the keeper's (#304)
// FOLDED: fn_09577
bool ESTATE_SWING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_SYMPHONY_LOVE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_SIRCLEOFNATURE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_SONG_OF_MANA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_ECHOSONG::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_LERADS_DEW::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_UNLIMITED_HUMMING_VOICE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// OFFSET: 0x005AB800
// FUNCTION: fn_09378
void ESTATE_ROLLINGCUTTER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_DEADLYINFECT@@
{
	if (in_cpActor->GetType() == PC_TYPE)
		TestTrace(in_cpActor, "RollingCutter Count = %d", in_Val1);
}

// FOLDED: fn_09199
void ESTATE_VACUUM_EXTREME::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_NETHERWORLD@@
{
	in_cpActor->ValidTest_MoveBlock();
}

// FOLDED: fn_09151
void ESTATE_VACUUM_EXTREME::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_NETHERWORLD@@
{
	in_cpActor->ValidTest_MoveBlock();
}

// FOLDED: fn_09577
bool ESTATE_MOONLIT_SERENADE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_RUSH_WINDMILL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_GLOOMYDAY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_DANCE_WITH_WUG::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// FOLDED: fn_09577
bool ESTATE_MELODYOFSINK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// OFFSET: 0x005B06F8
// FUNCTION: fn_09577
bool ESTATE_BEYOND_OF_WARCRY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_HARMONIZE@@
{
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}
