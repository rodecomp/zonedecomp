// EStateTypeInfo.obj: the Arch Bishop's, Royal Guard's, Sura's and the cash/event effect states (base build PDB):
// Renovatio, Adoramus, Invisibility, the shield spells, Prestige, Banding, Earth Drive, Inspiration, Raising Dragon,
// Lightning Walk, the Gentle Touches, riding, Soul Link and others. Timed effects are tasks in the actor's scheduler
// (anonymous namespace).
#include "AegisChanges.h"
#include "ScriptFunc.h"
#include "GameNames.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PC.h"
#include "EStateTypeInfoStates.h"
#include "EStateTypeInfoCommon.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "CEnumConditionStateMgr.h"
#include <mmsystem.h>
#include <new>
#include <map>
#include "Actor.h"
#include "ActorScheduler.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "Skills/SK_SC_INVISIBILITY.h"
#include "Skills/SK_ALL_ODINS_POWER.h"
#include "Skills/SK_LG_BANDING.h"
#include "Skills/SK_LG_EARTHDRIVE.h"
#include "Skills/SK_LG_INSPIRATION.h"
#include "Skills/SK_LG_PRESTIGE.h"
#include "Skills/SK_SR_GENTLETOUCH_CHANGE.h"
#include "Skills/SK_SR_GENTLETOUCH_REVITALIZE.h"
#include "Skills/SK_SR_RAISINGDRAGON.h"
#include "ZoneEnums.h"
#include "SkillID.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "EStateTypeInfo3rd2_Genetic.h"
#include "IVItItem.h"
#include "Inventory.h"
#include "PosInfo.h"
#include "ZoneProcessStuff.h"
#include "ITZMsg.h"
#include "CharBuff.h"
#include "PCStuff.h"
#include "Skill.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "PartyBookingPacket.h"
#include "EStateTypeInfoAsb6.h"
#include "CPCFriendClass.h"
#include "PCProperty.h"
#include "CSKCastingApplyObjMgr.h"
#include "SKcastingTMvar.h"

// effect state, parameter (VAR) and skill IDs are the base build's numbers (ZoneEnums.h lacks most of these names)

// free functions without source (ZoneProcessStuff.cpp)
void AKAITSUKIOperation(CCharacter* in_cpCharacter, __int64 in_Amount, int in_SKID, int in_Flag);

// SKILLATTACK_MSG's members not declared yet (SKILLATTACK_MSG.h is partial)
// CActor's members not declared in Actor.h yet: a map<int,int> (+0x378), the CCharBuff (+0x48c)
// CPC's count of spirit spheres (+0x12b0, in its CPCSkill)
// CPC's members not declared in PC.h yet: a state flag word (+0x81c), the job level (+0x872)
// EFFECTIVE_INFO: the end time, then three values

namespace
{
class CTask_AB_RENOVATIO : public ActorScheduler::CTask
{
public:
	const unsigned long m_SpellPlayerAID;
	const int m_HPRecoveryPercent;
	virtual bool operator()(CActor* in_cpActor)
	{
		int prop = 0;
		in_cpActor->GetParameterValue(VAR_RACE, prop);
		if (!in_cpActor->IsRightProperty(PROPERTY_UNDEAD))
		{
			if (in_cpActor->GetEffective(EFST_BERSERK, 0))
			{
				m_Time += 5000;
				return false;
			}
			int maxHP = 1;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			int amount = (int)(m_HPRecoveryPercent / 100.0 * maxHP);
			if (in_cpActor->GetEffective(EFST_AKAITSUKI, 0))
				AKAITSUKIOperation(in_cpActor, amount, SKID_AB_RENOVATIO, 1);
			else if (in_cpActor->GetType() == PC_TYPE)
				static_cast<CPC*>(in_cpActor)->NotifyRecoveryValue(5, amount, maxHP);
			else
				CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_cpActor, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
		}
		m_Time += 5000;
		return false;
	}
	CTask_AB_RENOVATIO(unsigned long in_AID, int in_Percent)
		: CTask(29, timeGetTime()), m_SpellPlayerAID(in_AID), m_HPRecoveryPercent(in_Percent)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_AB_RENOVATIO() {}
};

class CTask_SC_INVISIBILITY : public ActorScheduler::CTask
{
public:
	const int m_ReduceSPPercent;
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		int reduce = (int)max(1.0, m_ReduceSPPercent / 100.0 * maxSP);
		if (reduce < sp)
		{
			in_cpActor->UpdateParameterValue(VAR_SP, -reduce);
			m_Time += 1000;
			return false;
		}
		in_cpActor->UpdateEffectiveTime(403, 0);
		return true;
	}
	CTask_SC_INVISIBILITY(int in_Percent) : CTask(21, timeGetTime()), m_ReduceSPPercent(in_Percent)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_SC_INVISIBILITY() {}
};
}

// OFFSET: 0x005A76E7
// FUNCTION: fn_09203
void ESTATE_RENOVATIO::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_AB_RENOVATIO(in_Val1, in_Val2)));
}

// OFFSET: 0x005A60E1
// FUNCTION: fn_09155
void ESTATE_RENOVATIO::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(29);
}

// OFFSET: 0x005A6885
// FUNCTION: fn_09181
void ESTATE_ADORAMUS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_DEC_AGI, 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_AGI_CHANGE, in_Val1, in_Time, 2040, MSGpar::CVar());
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005A54EC
// FUNCTION: fn_09130
void ESTATE_ADORAMUS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_AB_ADORAMUS, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005A667D
// FUNCTION: fn_09172
bool ESTATE_INVISIBILITY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if ((in_cpActor->GetEffectState() & EFFECTSTATE_HIDING) != 0)
		return false;
	return true;
}

// OFFSET: 0x005A7130
// FUNCTION: fn_09195
void ESTATE_INVISIBILITY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_SC_INVISIBILITY* cpSK_SC_INVISIBILITY = (SK_SC_INVISIBILITY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_INVISIBILITY);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_SET_EFFFECTSTATE, 4, 0, 0, MSGpar::CVar());
	in_cpActor->OnChangeStatusAmount(SKID_SC_INVISIBILITY, VAR_CRITICALSUCCESSVALUE, 9999, cpSK_SC_INVISIBILITY->GetCRIPercent(in_Val1) * 10);
	in_cpActor->ValidTest_ItemUseBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SC_INVISIBILITY((int)cpSK_SC_INVISIBILITY->GetReduceSPPercent(in_Val1))));
}

// OFFSET: 0x005A586B
// FUNCTION: fn_09144
void ESTATE_GUILD_STORAGE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if ((int)timeGetTime() >= in_Val2 + 120000)
		static_cast<CPC*>(in_cpActor)->CloseGuildStore(true);
	else
		static_cast<CPC*>(in_cpActor)->CloseGuildStore(false);
}

// OFFSET: 0x005A5D0C
// FUNCTION: fn_09147
void ESTATE_INVISIBILITY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_RESET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
	in_cpActor->ResetStatusAmount(SKID_SC_INVISIBILITY, 0);
	in_cpActor->ValidTest_ItemUseBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	in_cpActor->DeleteSchedule(21);
}

// FOLDED: fn_09163
bool ESTATE_WEAKNESS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_09187
void ESTATE_SWING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005A777F
// FUNCTION: fn_09204
void ESTATE_SHIELDSPELL_DEF::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	// base: tests val1 and adds val2 (as ResetComplete does), not val2/val3
	if (in_Val1 == 3)
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
}

// OFFSET: 0x005A60F2
// FUNCTION: fn_09156
void ESTATE_SHIELDSPELL_DEF::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_Val1 == 3)
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
}

// OFFSET: 0x005A779E
// FUNCTION: fn_09205
void ESTATE_SHIELDSPELL_MDEF::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	// base: tests val1, not val2
	if (in_Val1 == 3)
	{
		in_cpActor->SetEffective(EFST_MAGNIFICAT, in_Time, 1, 0, 0, 0);
		in_cpActor->Broadcast_ZC_NOTIFY_SKILL2(in_cpActor->GetAccountID(), SKID_PR_MAGNIFICAT, 1);
	}
}

// OFFSET: 0x005A6113
// FUNCTION: fn_09157
void ESTATE_SHIELDSPELL_MDEF::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_Val1 == 3)
		in_cpActor->ResetEffective(EFST_MAGNIFICAT, 0);
}

// OFFSET: 0x005A77DC
// FUNCTION: fn_09206
void ESTATE_SHIELDSPELL_REF::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	// base: the mode is val1 and the amount val2 (as ResetComplete), not val2/val3
	if (in_Val1 == 1)
	{
		// 0x5a77ee: only the states there are
		const std::set<int> states = EnumConditionState::CEnumConditionStateMgr::GetObj()->GetList();
		for (std::set<int>::const_iterator iter = states.begin(); iter != states.end(); ++iter)
			static_cast<CPC*>(in_cpActor)->m_fvars_ResistHandicapState.Set(*iter, in_Val2);
	}
	else if (in_Val1 == 2)
	{
		CITZMsg msg;
		msg.m_command = SF_AddExtParam;
		msg.m_statusID = VAR_ITEMDEFPOWER;
		msg.m_amount = in_Val2;
		in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	}
}

// OFFSET: 0x005A612F
// FUNCTION: fn_09158
void ESTATE_SHIELDSPELL_REF::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_Val1 == 1)
	{
		// 0x5a612f: only the states there are
		const std::set<int> states = EnumConditionState::CEnumConditionStateMgr::GetObj()->GetList();
		for (std::set<int>::const_iterator iter = states.begin(); iter != states.end(); ++iter)
			static_cast<CPC*>(in_cpActor)->m_fvars_ResistHandicapState.Set(*iter, -in_Val2);
	}
	else if (in_Val1 == 2)
	{
		CITZMsg msg;
		msg.m_command = SF_SubExtParam;
		msg.m_statusID = VAR_ITEMDEFPOWER;
		msg.m_amount = in_Val2;
		in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	}
}

// OFFSET: 0x005A67DF
// FUNCTION: fn_09178
bool ESTATE_PRESTIGE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_PRESTIGE, 0) > io_Val1)
		return false;
	in_cpActor->ResetEffective(EFST_PRESTIGE, 0);
	return true;
}

// OFFSET: 0x005A745F
// FUNCTION: fn_09200
void ESTATE_PRESTIGE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A5F63
// FUNCTION: fn_09152
void ESTATE_PRESTIGE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = in_Val2;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

namespace
{
class CTask_BANDING_REDUCESP : public ActorScheduler::CTask
{
public:
	const int m_Interval;
	const int m_SPValue;
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -m_SPValue);
		int sp;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp == 0)
		{
			in_cpActor->UpdateEffectiveTime(405, 0);
			return true;
		}
		m_Time += m_Interval;
		return false;
	}
	CTask_BANDING_REDUCESP(int in_SPValue) : CTask(38, timeGetTime()), m_Interval(5000), m_SPValue(in_SPValue)
	{
		m_Time = timeGetTime() + 5000;
	}
	virtual ~CTask_BANDING_REDUCESP() {}
};

class CTask_BANDING_PLUS_ATK_DEF : public ActorScheduler::CTask
{
public:
	const int m_Interval;
	int m_ATK;
	int m_DEF;
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() == PC_TYPE)
		{
			int count = 0;
			int averageHP = 0;
			RoyalGuardBanding::GetPlayerCountAndAverageHP(static_cast<CPC*>(in_cpActor), count, averageHP);
			int hp;
			in_cpActor->GetParameterValue(VAR_HP, hp);
			in_cpActor->UpdateParameterValue(VAR_HP, averageHP - hp);
			int atk = in_cpActor->GetEffective(EFST_BANDING, 1);
			int def = in_cpActor->GetEffective(EFST_BANDING, 2);
			if (atk != 0 || def != 0)
			{
				in_cpActor->UpdateEffective(EFST_BANDING, -atk, 1);
				in_cpActor->UpdateEffective(EFST_BANDING, -def, 2);
				in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -atk);
				CITZMsg msg;
				msg.m_command = SF_SubExtParam;
				msg.m_statusID = VAR_ITEMDEFPOWER;
				msg.m_amount = def;
				in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
			}
			if (count > 1)
			{
				int plusATK = m_ATK * count;
				int plusDEF = m_DEF * count;
				in_cpActor->UpdateEffective(EFST_BANDING, plusATK, 1);
				in_cpActor->UpdateEffective(EFST_BANDING, plusDEF, 2);
				in_cpActor->UpdateParameterValue(VAR_ATTPOWER, plusATK);
				CITZMsg msg;
				msg.m_command = SF_AddExtParam;
				msg.m_statusID = VAR_ITEMDEFPOWER;
				msg.m_amount = plusDEF;
				in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
			}
		}
		m_Time += m_Interval;
		return false;
	}
	CTask_BANDING_PLUS_ATK_DEF(int in_ATK, int in_DEF) : CTask(39, timeGetTime()), m_Interval(5000)
	{
		m_Time = timeGetTime();
		m_ATK = in_ATK;
		m_DEF = in_DEF;
	}
	virtual ~CTask_BANDING_PLUS_ATK_DEF() {}
};
}

// OFFSET: 0x005A639E
// FUNCTION: fn_09162
bool ESTATE_BANDING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_BANDING, 0) > io_Val1)
		return false;
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	int xPos;
	int yPos;
	in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), xPos, yPos,
		in_cpActor->GetMapRes(), 236, in_cpActor->GetAccountID(), 9999, (short)io_Val1, SKID_LG_BANDING, 1, 0, 0, -1);
	if (skill == NULL)
		return false;
	static_cast<CPC*>(in_cpActor)->m_pcSkill.AddPlayingSkill(skill->GetAccountID(), 0, 0);
	io_Val2 = 0;
	io_val3 = 0;
	in_cpActor->ResetEffective(EFST_BANDING, 0);
	in_cpActor->ResetEffective(EFST_PRESTIGE, 0);
	return true;
}

// OFFSET: 0x005A6904
// FUNCTION: fn_09184
void ESTATE_BANDING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_LG_BANDING* cpSK_LG_BANDING = (SK_LG_BANDING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_BANDING);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_BANDING_REDUCESP(cpSK_LG_BANDING->GetReduceSPValue(in_Val1))));
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_BANDING_PLUS_ATK_DEF(cpSK_LG_BANDING->GetPlusATK(in_Val1), cpSK_LG_BANDING->GetPlusDEF(in_Val1))));
}

// OFFSET: 0x005A554F
// FUNCTION: fn_09133
void ESTATE_BANDING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(38);
	in_cpActor->DeleteSchedule(39);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = in_Val3;
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	if (in_cpActor->GetType() == PC_TYPE)
		static_cast<CPC*>(in_cpActor)->m_pcSkill.DestroyPlayingSkill();
}

// OFFSET: 0x005A6ABD
// FUNCTION: fn_09185
void ESTATE_BANDING_DEFENCE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int efst = 505;
	in_cpActor->m_MspdSlowPercentEfstList[efst] = 0;
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005A6570
// FUNCTION: fn_09167
bool ESTATE_EARTHDRIVE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_EARTHDRIVE, 0) > io_Val1)
		return false;
	in_cpActor->ResetEffective(EFST_EARTHDRIVE, 0);
	return true;
}

// OFFSET: 0x005A6D27
// FUNCTION: fn_09190
void ESTATE_EARTHDRIVE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_PLUSASPDPERCENT, -in_Val1);
	if (in_cpActor->GetType() == PC_TYPE)
		static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDEFPercentInfo(2323, in_Time, -in_Val1);
	else
		static_cast<CNPC*>(in_cpActor)->SetDEFPercentInfo(2323, in_Time, -in_Val1);
}

// OFFSET: 0x005A5723
// FUNCTION: fn_09139
void ESTATE_EARTHDRIVE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_PLUSASPDPERCENT, in_Val1);
	if (in_cpActor->GetType() == PC_TYPE)
		static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetDEFPercentInfo(2323);
	else
		static_cast<CNPC*>(in_cpActor)->ResetDEFPercentInfo(2323);
}

// OFFSET: 0x005A663C
// FUNCTION: fn_09171
bool ESTATE_INSPIRATION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_INSPIRATION, 0);
	in_cpActor->ResetEffective(EFST_PRESTIGE, 0);
	in_cpActor->ResetEffective(EFST_BANDING, 0);
	return true;
}

namespace
{
class CTask_INSPIRATION : public ActorScheduler::CTask
{
public:
	const int m_Interval;
	const int m_ReduceHPValue;
	const int m_ReduceSPValue;
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		int maxSP;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		int reduceSP = m_ReduceSPValue * maxSP / 1000;
		in_cpActor->UpdateParameterValue(VAR_HP, m_ReduceHPValue * maxHP / -1000);
		in_cpActor->UpdateParameterValue(VAR_SP, -reduceSP);
		int hp;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		int sp;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (hp == 0 && in_cpActor->GetType() == PC_TYPE)
		{
			in_cpActor->UpdateEffectiveTime(407, 0);
			static_cast<CPC*>(in_cpActor)->m_pcClientUpdater.OnDead(0);
			return true;
		}
		if (hp == 0 || sp == 0)
		{
			in_cpActor->UpdateEffectiveTime(407, 0);
			return true;
		}
		m_Time += m_Interval;
		return false;
	}
	CTask_INSPIRATION(int in_Interval, int in_ReduceHPValue, int in_ReduceSPValue)
		: CTask(1, timeGetTime()), m_Interval(in_Interval), m_ReduceHPValue(in_ReduceHPValue), m_ReduceSPValue(in_ReduceSPValue)
	{
		m_Time = timeGetTime() + in_Interval;
	}
	virtual ~CTask_INSPIRATION() {}
};

}

// OFFSET: 0x005A6EB9
// FUNCTION: fn_09194
void ESTATE_INSPIRATION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_LG_INSPIRATION* cpSK_LG_INSPIRATION = (SK_LG_INSPIRATION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_INSPIRATION);
	int jobLevel = GetVAL3JobLevel(in_Val3);
	int baseLevel = GetVAL3BaseLevel(in_Val3);
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_HITSUCCESSVALUE, in_Val1 * 5 + jobLevel / 2);
	int amount = jobLevel / 5 + baseLevel / 10;
	in_cpActor->OnChangeStatusAmount(SKID_LG_INSPIRATION, VAR_STR, in_Time, amount);
	in_cpActor->OnChangeStatusAmount(SKID_LG_INSPIRATION, VAR_DEX, in_Time, amount);
	in_cpActor->OnChangeStatusAmount(SKID_LG_INSPIRATION, VAR_AGI, in_Time, amount);
	in_cpActor->OnChangeStatusAmount(SKID_LG_INSPIRATION, VAR_VIT, in_Time, amount);
	in_cpActor->OnChangeStatusAmount(SKID_LG_INSPIRATION, VAR_INT, in_Time, amount);
	in_cpActor->OnChangeStatusAmount(SKID_LG_INSPIRATION, VAR_LUK, in_Time, amount);
	const int maxHP = (int)(in_Val1 * in_Val2 * 5 / 100.0 + in_Val1 * 600);
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, maxHP);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		int atk = jobLevel * 3 + in_Val1 * 40;
		// ASB6 0x55735c: the state object, which all players share, no longer keeps the amount
		int percent = static_cast<CPC*>(in_cpActor)->m_pcBattle.GetDamagePercent_SKID(SKID_LG_INSPIRATION, 1);
		if (percent > 0)
			atk = (int)(atk + percent / 100.0 * atk);
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, atk);
	}
	int reduceHP = cpSK_LG_INSPIRATION->GetReduceHPValue(in_Val1);
	int reduceSP = cpSK_LG_INSPIRATION->GetReduceSPValue(in_Val1);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_INSPIRATION(5000, reduceHP, reduceSP)));
}

// OFFSET: 0x005A5C28
// FUNCTION: fn_09146
void ESTATE_INSPIRATION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	const int jobLevel = GetVAL3JobLevel(in_Val3);
	(static_cast<CActor*>(in_cpActor)->m_charBuff2).UpdateParameterValue(VAR_HITSUCCESSVALUE, in_Val1 * -5 - jobLevel / 2);
	in_cpActor->ResetStatusAmount(SKID_LG_INSPIRATION, 0);
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, -(int)(in_Val1 * in_Val2 * 5 / 100.0 + in_Val1 * 600));
	if (in_cpActor->GetType() == PC_TYPE)
	{
		// ASB6 0x55754f
		int atk = jobLevel * 3 + in_Val1 * 40;
		int percent = static_cast<CPC*>(in_cpActor)->m_pcBattle.GetDamagePercent_SKID(SKID_LG_INSPIRATION, 1);
		if (percent > 0)
			atk = (int)(atk + percent / 100.0 * atk);
		in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -atk);
	}
	in_cpActor->DeleteSchedule(1);
}

namespace
{
class CTask_RAISINGDRAGON : public ActorScheduler::CTask
{
public:
	const int m_Interval;
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->UpdateParameterValue(VAR_HP, (int)(maxHP / -100.0));
		int hp = 0;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		if (hp < maxHP / 95.0 * 5.0)
		{
			in_cpActor->UpdateEffectiveTime(410, 0);
			return true;
		}
		m_Time += m_Interval;
		return false;
	}
	CTask_RAISINGDRAGON() : CTask(2, timeGetTime()), m_Interval(5000)
	{
		m_Time = timeGetTime() + 5000;
	}
	virtual ~CTask_RAISINGDRAGON() {}
};
}

// OFFSET: 0x005A6819
// FUNCTION: fn_09179
bool ESTATE_RAISINGDRAGON::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_RAISINGDRAGON, 0) > io_Val1)
		return false;
	in_cpActor->ResetEffective(EFST_RAISINGDRAGON, 0);
	return true;
}

// OFFSET: 0x005A74A8
// FUNCTION: fn_09201
void ESTATE_RAISINGDRAGON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_InstantVar((CInstantVar::enumVAR)8, in_Val2);
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val3);
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, in_Val3);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_RAISINGDRAGON()));
	in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, -100);
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, -100);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPC* pc = static_cast<CPC*>(in_cpActor);
		int level = pc->m_pcSkill.GetSkillLevel(SKID_MO_EXPLOSIONSPIRITS, 1);
		if (level > 0)
			in_cpActor->SetEffective(EFST_EXPLOSIONSPIRITS, 9999, (level + 3) * 25, level, 0, 0);
		int spirits = (static_cast<CPC*>(in_cpActor)->m_pcSkill.GetNumOfSpirits());
		int maxSpirits = pc->GetEnableMaxNumSpirits(0);
		if (spirits < maxSpirits)
			pc->m_pcSkill.AddSpirits(maxSpirits - spirits, 5);
	}
}

// OFFSET: 0x005A5FAC
// FUNCTION: fn_09153
void ESTATE_RAISINGDRAGON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_InstantVar((CInstantVar::enumVAR)8, 0);
	// base: takes back val3, the amount SetComplete added, not val2
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val3);
	in_cpActor->UpdateParameterValue(VAR_MAXSPPERCENT, -in_Val3);
	in_cpActor->DeleteSchedule(2);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		int spirits = (static_cast<CPC*>(in_cpActor)->m_pcSkill.GetNumOfSpirits());
		int maxSpirits = static_cast<CPC*>(in_cpActor)->GetEnableMaxNumSpirits(0);
		if (spirits > maxSpirits)
			static_cast<CPC*>(in_cpActor)->m_pcSkill.MinusSpirits((short)(spirits - maxSpirits));
	}
	in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, 100);
	in_cpActor->UpdateParameterValue(VAR_SPACCELERATION, 100);
	in_cpActor->ResetEffective(EFST_EXPLOSIONSPIRITS, 0);
}

// OFFSET: 0x005A6696
// FUNCTION: fn_09173
bool ESTATE_LIGHTNINGWALK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return in_cpActor->GetEffective(EFST_LIGHTNINGWALK, 0) <= io_Val1 ? true : false;
}

// OFFSET: 0x005A53B4
// FUNCTION: fn_09128
bool ESTATE_LIGHTNINGWALK::Invoke(CPC* in_cpPlayer, CCharacter* in_cpAttacker, int in_SKID)
{
	int percent = in_cpPlayer->GetEffective(EFST_LIGHTNINGWALK, 0);
	if (percent == 0 || GetServerRandom(0, 20000) % 100 >= percent)
		return false;
	switch (g_skillTypeInfoMgr.GetType(in_SKID))
	{
	case 1:
		if (g_skillTypeInfoMgr.GetSkillPattern(in_SKID) == 2)
			return false;
		break;
	case 2:
		return false;
	}
	PosInfo myPos;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, myPos.x);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, myPos.y);
	PosInfo attackerPos;
	in_cpAttacker->GetParameterValue(VAR_CURXPOS, attackerPos.x);
	in_cpAttacker->GetParameterValue(VAR_CURYPOS, attackerPos.y);
	int dir = in_cpPlayer->GetDirection(attackerPos, myPos);
	PosInfo destPos;
	in_cpPlayer->GetForwardPosition(attackerPos.x, attackerPos.y, dir, 1, destPos);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpPlayer, CM_MOVE_STOP, destPos.x, destPos.y, 1, MSGpar::CVar());
	return true;
}

// OFFSET: 0x005AEEC5
// FUNCTION: fn_09520
void ESTATE_CURSEDCIRCLE_ATKER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(EFST_CURSEDCIRCLE_ATKER);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(EFST_CURSEDCIRCLE_ATKER);
}

// OFFSET: 0x005A5797
// FUNCTION: fn_09141
void ESTATE_FALLENEMPIRE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
}

// OFFSET: 0x005A514D
// FUNCTION: fn_09126
int ESTATE_SPELLFIST::lcVar::GetSKID(CActor* in_cpActor)
{
	return in_cpActor->GetEffective(EFST_SPELLFIST, 2) & 0xffff;
}

// FOLDED: fn_09168
bool ESTATE_GENTLETOUCH_REVITALIZE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_ENERGYGAIN, 0);
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_CHANGE, 0);
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_REVITALIZE, 0);
	return true;
}

// OFFSET: 0x005A6D8E
// FUNCTION: fn_09192
void ESTATE_GENTLETOUCH_CHANGE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int amount = GetVal2STR(in_Val2) / 2 + GetVal2DEX(in_Val2) / 4;
	in_cpActor->m_InstantVar((CInstantVar::enumVAR)49, (int)(amount * (in_Val1 / 5.0)));
	int value = 0;
	in_cpActor->GetParameterValue(VAR_STANDARD_AGI, value);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, (int)(value * in_Val1 / 60.0));
	const int divisor = (short)in_Val3 > 0 ? (short)in_Val3 : 0;
	in_cpActor->m_fvars_Item_MDEF_INC_Amount.Set(SKID_SR_GENTLETOUCH, (int)(-200.0f / (float)divisor * (float)in_Val1));
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1 * -4);
}

// OFFSET: 0x005A57AE
// FUNCTION: fn_09142
void ESTATE_GENTLETOUCH_CHANGE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_InstantVar((CInstantVar::enumVAR)49, 0);
	int value = 0;
	in_cpActor->GetParameterValue(VAR_STANDARD_AGI, value);
	in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, (int)(value * in_Val1 / -60.0));
	in_cpActor->m_fvars_Item_MDEF_INC_Amount.Reset(SKID_SR_GENTLETOUCH);
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1 * 4);
}

// OFFSET: 0x005A6E7A
// FUNCTION: fn_09193
void ESTATE_GENTLETOUCH_REVITALIZE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, in_Val3);
	in_cpActor->m_fvars_Status_DEF_INC_Amount.Set(2348, in_Val2);
}

// OFFSET: 0x005A582B
// FUNCTION: fn_09143
void ESTATE_GENTLETOUCH_REVITALIZE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val1);
	in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, -in_Val3);
	reinterpret_cast<FactorVAR::BOOLvar&>(in_cpActor->m_fvars_Status_DEF_INC_Amount).Reset(2348);  // the base build's ICF name of SUMvar's Reset
}

// OFFSET: 0x005A72A2
// FUNCTION: fn_09196
void ESTATE_ITEMSKILL_POSTDELAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		in_cpActor->SetSkillSinglePostDelay((unsigned short)m_SKID, in_Time);
}

// OFFSET: 0x005A732A
// FUNCTION: fn_09198
void ESTATE_ODINS_POWER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_ALL_ODINS_POWER* cpSK_ALL_ODINS_POWER = (SK_ALL_ODINS_POWER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ALL_ODINS_POWER);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, cpSK_ALL_ODINS_POWER->GetATKValue(in_Val1));
	in_cpActor->UpdateParameterValue(200, cpSK_ALL_ODINS_POWER->GetMATKValue(in_Val1));
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = cpSK_ALL_ODINS_POWER->GetDEFValue(in_Val1);
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_statusID = VAR_MDEFPOWER;
	msg.m_amount = cpSK_ALL_ODINS_POWER->GetMDEFValue(in_Val1);
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A5DC8
// FUNCTION: fn_09149
void ESTATE_ODINS_POWER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	static SK_ALL_ODINS_POWER* cpSK_ALL_ODINS_POWER = (SK_ALL_ODINS_POWER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ALL_ODINS_POWER);
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -cpSK_ALL_ODINS_POWER->GetATKValue(in_Val1));
	in_cpActor->UpdateParameterValue(200, -cpSK_ALL_ODINS_POWER->GetMATKValue(in_Val1));
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = VAR_ITEMDEFPOWER;
	msg.m_amount = cpSK_ALL_ODINS_POWER->GetDEFValue(in_Val1);
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
	msg.m_statusID = VAR_MDEFPOWER;
	msg.m_amount = cpSK_ALL_ODINS_POWER->GetMDEFValue(in_Val1);
	in_cpActor->OnMsgFromItemServer(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005A634D
// FUNCTION: fn_09161
bool ESTATE_ALL_RIDING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0))
	{
		in_cpActor->ResetEffective(m_EfstID, 0);
		return false;
	}
	static int s_effectStateOfRiding = 0x7a80020;  // a variable in the data section, 0x94df2c; name ours
	if ((s_effectStateOfRiding & in_cpActor->GetEffectState()) != 0)
		return false;
	return true;
}

// OFFSET: 0x005A68C8
// FUNCTION: fn_09182
void ESTATE_ALL_RIDING::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005A5513
// FUNCTION: fn_09131
void ESTATE_ALL_RIDING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005A6AF9
// FUNCTION: fn_09186
void ESTATE_BEER_BOTTLE_CAP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarPassiveSKHPRecovery.Set(2538, in_Val1, in_Val2);
	in_cpActor->m_fvarPassiveSKSPRecovery.Set(2538, in_Val1, in_Val3);
}

// OFFSET: 0x005A55E6
// FUNCTION: fn_09135
void ESTATE_BEER_BOTTLE_CAP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarPassiveSKHPRecovery.Reset(2538);
	in_cpActor->m_fvarPassiveSKSPRecovery.Reset(2538);
}

// OFFSET: 0x005A66B7
// FUNCTION: fn_09174
bool ESTATE_MONSTER_TRANSFORM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	int prevEfst = in_cpActor->GetEffective(m_EfstID, 1);
	if (io_val3 == 0 && prevEfst != 0)
	{
		in_cpActor->ResetEffective(prevEfst, 0);
		in_cpActor->ResetEffective(m_EfstID, 0);
	}
	io_val3 = 0;
	in_cpActor->ResetEffective(EFST_KYOUGAKU, 0);
	return true;
}

// OFFSET: 0x005A68EF
// FUNCTION: fn_09183
void ESTATE_ATTHASTE_CASH::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005A553A
// FUNCTION: fn_09132
void ESTATE_ATTHASTE_CASH::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// FOLDED: fn_02063
bool ESTATE_SOULLINK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return false;
	return true;
}

// OFFSET: 0x005A7888
// FUNCTION: fn_09207
void ESTATE_SOULLINK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	(static_cast<CPC*>(in_cpActor)->m_characterInfo.virtue) |= 0x8000;
	if (in_Val1 != 4002)
		return;
	int amount = (static_cast<CPC*>(in_cpActor)->m_characterInfo.clevel) - 10;
	if (amount < 0)
		amount = 0;
	if (amount > 50)
		amount = 50;
	int value;
	in_cpActor->GetParameterValue(VAR_STR, value);
	value = amount - value;
	if (value > 0)
		in_cpActor->OnChangeStatusAmount(SKID_SL_HIGH, VAR_STR, in_Time, value);
	in_cpActor->GetParameterValue(VAR_INT, value);
	value = amount - value;
	if (value > 0)
		in_cpActor->OnChangeStatusAmount(SKID_SL_HIGH, VAR_INT, in_Time, value);
	in_cpActor->GetParameterValue(VAR_DEX, value);
	value = amount - value;
	if (value > 0)
		in_cpActor->OnChangeStatusAmount(SKID_SL_HIGH, VAR_DEX, in_Time, value);
	in_cpActor->GetParameterValue(VAR_VIT, value);
	value = amount - value;
	if (value > 0)
		in_cpActor->OnChangeStatusAmount(SKID_SL_HIGH, VAR_VIT, in_Time, value);
	in_cpActor->GetParameterValue(VAR_AGI, value);
	value = amount - value;
	if (value > 0)
		in_cpActor->OnChangeStatusAmount(SKID_SL_HIGH, VAR_AGI, in_Time, value);
	in_cpActor->GetParameterValue(VAR_LUK, value);
	value = amount - value;
	if (value > 0)
		in_cpActor->OnChangeStatusAmount(SKID_SL_HIGH, VAR_LUK, in_Time, value);
}

namespace
{
struct DeleteSkillInfo
{
	int SKID;
	int Level;

	DeleteSkillInfo(int in_SKID, int in_Level) : SKID(in_SKID), Level(in_Level) {}
};

// the skills a soul link gave each second job category (removed when the link ends)
// OFFSET: 0x005A5167
// FUNCTION: fn_09127
std::multimap<int, DeleteSkillInfo> InitDeleteSkillInfo()
{
	std::multimap<int, DeleteSkillInfo> list;
	list.insert(std::make_pair(JT_ALCHEMIST, DeleteSkillInfo(SKID_AM_BERSERKPITCHER, 1)));
	list.insert(std::make_pair(JT_ALCHEMIST, DeleteSkillInfo(SKID_AM_BERSERKPITCHER, 1)));
	list.insert(std::make_pair(JT_ALCHEMIST, DeleteSkillInfo(SKID_AM_TWILIGHT1, 1)));
	list.insert(std::make_pair(JT_ALCHEMIST, DeleteSkillInfo(SKID_AM_TWILIGHT2, 1)));
	list.insert(std::make_pair(JT_ALCHEMIST, DeleteSkillInfo(SKID_AM_TWILIGHT3, 1)));
	list.insert(std::make_pair(JT_KNIGHT, DeleteSkillInfo(SKID_KN_ONEHAND, 1)));
	list.insert(std::make_pair(JT_STAR, DeleteSkillInfo(SKID_SG_FUSION, 1)));
	list.insert(std::make_pair(JT_BARD, DeleteSkillInfo(SKID_DC_HUMMING, 10)));
	list.insert(std::make_pair(JT_BARD, DeleteSkillInfo(SKID_DC_DONTFORGETME, 10)));
	list.insert(std::make_pair(JT_BARD, DeleteSkillInfo(SKID_DC_FORTUNEKISS, 10)));
	list.insert(std::make_pair(JT_BARD, DeleteSkillInfo(SKID_DC_SERVICEFORYOU, 10)));
	list.insert(std::make_pair(JT_DANCER, DeleteSkillInfo(SKID_BA_WHISTLE, 10)));
	list.insert(std::make_pair(JT_DANCER, DeleteSkillInfo(SKID_BA_ASSASSINCROSS, 10)));
	list.insert(std::make_pair(JT_DANCER, DeleteSkillInfo(SKID_BA_POEMBRAGI, 10)));
	list.insert(std::make_pair(JT_DANCER, DeleteSkillInfo(SKID_BA_APPLEIDUN, 10)));
	list.insert(std::make_pair(SKID_SL_BLACKSMITH, DeleteSkillInfo(SKID_BS_ADRENALINE2, 1)));
	list.insert(std::make_pair(SKID_SL_HUNTER, DeleteSkillInfo(SKID_HT_POWER, 1)));
	return list;
}
}

// OFFSET: 0x005A61DE
// FUNCTION: fn_09159
void ESTATE_SOULLINK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_SL_HIGH, 0);
	(static_cast<CPC*>(in_cpActor)->m_characterInfo.virtue) &= ~0x8000;
	static std::multimap<int, DeleteSkillInfo> deleteSkillList = InitDeleteSkillInfo();
	int category = CPC::GetCategorySecondJob((static_cast<CPC*>(in_cpActor)->m_characterInfo.job));
	std::pair<std::multimap<int, DeleteSkillInfo>::const_iterator, std::multimap<int, DeleteSkillInfo>::const_iterator> range =
		deleteSkillList.equal_range(category);
	if (range.first == deleteSkillList.end())
		return;
	for (std::multimap<int, DeleteSkillInfo>::const_iterator it = range.first; it != range.second; ++it)
		static_cast<CPC*>(in_cpActor)->m_pcSkill.DeleteSkillFromItemServer((unsigned short)it->second.SKID, it->second.Level);
	static_cast<CPC*>(in_cpActor)->m_pcSkill.NotifyAllSkillInfo();
}

// OFFSET: 0x0043F165
// FUNCTION: fn_02001
bool ESTATE_GM_BATTLE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_GM_BATTLE2, 0);
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// OFFSET: 0x0043F133
// FUNCTION: fn_02000
bool ESTATE_GM_BATTLE2::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_GM_BATTLE, 0);
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_08216
bool ESTATE_SUPER_STAR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return !in_cpActor->GetEffective(m_EfstID, 0);
}

// OFFSET: 0x005A6746
// FUNCTION: fn_09176
bool ESTATE_ON_PUSH_CART::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		if (static_cast<CPC*>(in_cpActor)->m_pcSkill.GetSkillLevel(SKID_MC_PUSHCART, 0) > 0
			|| static_cast<CPC*>(in_cpActor)->m_pcSkill.GetSkillLevel(SKID_DA_MAGICCART, 0) > 0)
		{
			if (in_cpActor->GetEffective(m_EfstID, 0))
				in_cpActor->ResetEffective(m_EfstID, 0);
			return true;
		}
	}
	return false;
}

// OFFSET: 0x005A5EF2
// FUNCTION: fn_09150
void ESTATE_ON_PUSH_CART::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CPC* pc = static_cast<CPC*>(in_cpActor);
	IVItItem* arrow = pc->m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow == NULL || arrow->GetCount() <= 0)
		return;
	CITP* itp = g_itpMgr.GetITP(arrow->GetID());
	if (itp == NULL || 19 != itp->GetType())
		return;
	Request request;
	request.par1 = arrow->GetIndex();
	request.SetID(12);
	pc->OnDispatchClientRequest(&request);
}

// OFFSET: 0x005A6718
// FUNCTION: fn_09175
bool ESTATE_MOVHASTE_INFINITY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_MOVHASTE_INFINITY, 0))
		in_cpActor->ResetEffective(EFST_MOVHASTE_INFINITY, 0);
	return true;
}

// OFFSET: 0x005A54B3
// FUNCTION: fn_09129
bool ESTATE_MOVHASTE_INFINITY::ResetCheckup(CActor* in_cpActor, int in_Val, EFFECTIVE_INFO* in_pInfo)
{
	if (in_Val > 0)
	{
		((in_pInfo)->val[0]) = in_Val;
		in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
		return false;
	}
	return true;
}

// FOLDED: fn_09136
void ESTATE_MELON_BOMB::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// ICF-folded into the keeper named on each line: the base linker kept one copy, the logic is the keeper's (#304)
// FOLDED: fn_09163
bool ESTATE_ENERVATION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_WEAKNESS@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005A6B30
// FUNCTION: fn_09187
void ESTATE_BODYPAINT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_SWING@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005A64B1
// FUNCTION: fn_09163
bool ESTATE_BODYPAINT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_WEAKNESS@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005A5611
// FUNCTION: fn_09136
void ESTATE_BODYPAINT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_MELON_BOMB@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005A6D77
// FUNCTION: fn_09191
void ESTATE_FALLENEMPIRE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_CURSEDCIRCLE_ATKER@@
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
}

// FOLDED: fn_09168
bool ESTATE_GENTLETOUCH_ENERGYGAIN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_GENTLETOUCH_REVITALIZE@@
{
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_ENERGYGAIN, 0);
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_CHANGE, 0);
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_REVITALIZE, 0);
	return true;
}

// OFFSET: 0x005A65AA
// FUNCTION: fn_09168
bool ESTATE_GENTLETOUCH_CHANGE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_GENTLETOUCH_REVITALIZE@@
{
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_ENERGYGAIN, 0);
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_CHANGE, 0);
	in_cpActor->ResetEffective(EFST_GENTLETOUCH_REVITALIZE, 0);
	return true;
}

// OFFSET: 0x00584777
// FUNCTION: fn_08216
bool ESTATE_ACTIVE_MONSTER_TRANSFORM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_SUPER_STAR@@
{
	return !in_cpActor->GetEffective(m_EfstID, 0);
}

// FOLDED: fn_09187
void ESTATE_MOVHASTE_INFINITY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_SWING@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// FOLDED: fn_09136
void ESTATE_MOVHASTE_INFINITY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_MELON_BOMB@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005A661D
// FUNCTION: fn_09170
bool ESTATE_ILLUSION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_KINGS_GRACE, 0))
		return false;
	return true;
}

// OFFSET: 0x005FDBEF
// FUNCTION: fn_12199
void ESTATE_MAGNIFICAT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetEffective(EFST_OFFERTORIUM, 0) != 0)
		in_cpActor->ResetEffective(EFST_OFFERTORIUM, 0);
}

// FOLDED: fn_08216
bool ESTATE_MOONSTAR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_SUPER_STAR@@
{
	return !in_cpActor->GetEffective(m_EfstID, 0);
}

// FOLDED: fn_08216
bool ESTATE_STRANGELIGHTS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_SUPER_STAR@@
{
	return !in_cpActor->GetEffective(m_EfstID, 0);
}

// FOLDED: fn_09163
bool ESTATE_GROOMY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_WEAKNESS@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_09163
bool ESTATE_IGNORANCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_WEAKNESS@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_09163
bool ESTATE_LAZINESS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_WEAKNESS@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_09163
bool ESTATE_UNLUCKY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_WEAKNESS@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_09136
void ESTATE_SWING::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_MELON_BOMB@@
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

namespace
{
class CTask_FULL_THROTTLE : public ActorScheduler::CTask
{
public:
	const int m_SPPercent;

	CTask_FULL_THROTTLE(int in_SPPercent) : CTask(103, timeGetTime()), m_SPPercent(in_SPPercent) {}
	// INLINED
	virtual ~CTask_FULL_THROTTLE() {}

	// OFFSET: 0x005AD633
	// FUNCTION: fn_09451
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

class CTask_REBOUND : public ActorScheduler::CTask
{
public:
	CTask_REBOUND() : CTask(104, timeGetTime()) {}
	// INLINED
	virtual ~CTask_REBOUND() {}

	// OFFSET: 0x005ADC1C
	// FUNCTION: fn_09459
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() != PC_TYPE)
			return true;
		static_cast<CPC*>(in_cpActor)->OnEmotion(ET_SWEAT);
		m_Time += 2000;
		return false;
	}
};

class CTask_SV_ROOTTWIST : public ActorScheduler::CTask
{
public:
	const unsigned long m_CreatorAID;

	CTask_SV_ROOTTWIST(unsigned long in_CreatorAID) : CTask(0x7a, timeGetTime()), m_CreatorAID(in_CreatorAID)
	{
		m_Time = timeGetTime() + 1000;
	}
	// INLINED
	virtual ~CTask_SV_ROOTTWIST() {}

	// OFFSET: 0x0043DEF8
	// FUNCTION: fn_01937
	virtual bool operator()(CActor* in_cpActor)
	{
		CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(m_CreatorAID, 0);
		if (creator == NULL)
			return true;

		SKILLATTACK_MSG msg;
		msg.SKID = 5030;
		msg.srcAID = in_cpActor->GetAccountID();
		msg.targetAID = in_cpActor->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.Property = 5;
		msg.par1 = 100;
		int xPos = 0;
		msg.msgtype = 1;
		int yPos = 0;
		msg.m_SKLevel = -1;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		msg.m_Cell1 = (short)xPos;
		msg.m_Cell2 = (short)yPos;
		static_cast<CActor*>(creator)->SkillAttack(&msg, 100, 100, false);
		m_Time += 1000;
		return false;
	}
};

class CTask_ONAIR : public ActorScheduler::CTask
{
public:
	CTask_ONAIR() : CTask(0x54, timeGetTime()) { m_Time += 10; }
	// INLINED
	virtual ~CTask_ONAIR() {}

	// OFFSET: 0x005ADBE3
	// FUNCTION: fn_09458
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

#include "EStateTypeInfoAsb6.inl"

namespace
{
// OFFSET: 0x0043F3CD
// FUNCTION: fn_02010
inline H_MINEoperation::~H_MINEoperation()
{
}

// OFFSET: 0x0044011F
// FUNCTION: fn_02048
void H_MINEoperation::final(int in_SKLevel, int in_xPos, int in_yPos) const
{
	// GLOBAL: gl_03615
	static const SK_RL_H_MINE* cpSK_RL_H_MINE = static_cast<const SK_RL_H_MINE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_H_MINE));
	if (m_List.empty())
		return;
	if (m_cpOwner == NULL)
		return;
	int percent = cpSK_RL_H_MINE->GetDamagePercent(in_SKLevel);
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
}

#include "Rodex/CRodexMgr.h"
#include "TimeEventNotify.h"
#include "EStateTypeInfoAsb7.h"
#include "Skills/SK_BA_MUSICALLESSON.h"
#include "Skills/SK_DC_DANCINGLESSON.h"
#include "EStateTypeInfoAsb7.inl"
