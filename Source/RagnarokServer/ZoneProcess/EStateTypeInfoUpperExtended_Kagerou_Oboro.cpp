// EStateTypeInfoUpperExtended_Kagerou_Oboro.obj: the Kagerou's and Oboro's effect states (base build PDB). Tasks in an
// anonymous namespace heal (MEIKYOUSISUI), drain SP (KAGEMUSYA) or watch the ground skill (ZENKAI) every few seconds.
#include "AegisChanges.h"
#include "PartyBookingPacket.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "EStateTypeInfoUpperExtended_Kagerou_Oboro.h"
#include "EStateTypeInfo3rd1_RuneKnight.h"
#include "EStateTypeInfoMgr.h"
#include "Actor.h"
#include "ActorScheduler.h"
#include "CharacterMgr.h"
#include "CSKCastingApplyObjMgr.h"
#include "MapRes.h"
#include "MapTypeProperty.h"
#include "SKcastingTMvar.h"
#include "Skill.h"
#include "SkillID.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>
#include <utility>
#include <vector>

using SKcastingTMvarStuff::CIdentity;
using SKcastingTMvarStuff::IDENTITY_EFST;

namespace
{
class CTask_MEIKYOUSISUI : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->UpdateParameterValue(VAR_HP, (int)(m_HPPercent / 100.0 * maxHP));
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		in_cpActor->UpdateParameterValue(VAR_SP, (int)(m_SPPercent / 100.0 * maxSP));
		m_Time += 1000;
		return false;
	}
	CTask_MEIKYOUSISUI(const int in_HPPercent, const int in_SPPercent)
		: CTask((92), timeGetTime()), m_HPPercent(in_HPPercent), m_SPPercent(in_SPPercent)
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_MEIKYOUSISUI() {}
private:
	int m_HPPercent;
	int m_SPPercent;
};

class CTask_ZENKAI : public ActorScheduler::CTask
{
public:
	// ends when the actor leaves the ground skill's area
	virtual bool operator()(CActor* in_cpActor)
	{
		int xPos = 0;
		int yPos = 0;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		CSkill* skill = (CSkill*)CCharacterMgr::GetObj()->FindCharacter(m_SkillAID, SKILL_TYPE);
		if (skill != NULL && skill->IsMyArea(xPos, yPos))
		{
			m_Time += 500;
			return false;
		}
		return true;
	}
	CTask_ZENKAI(const unsigned long in_SkillAID) : CTask((93), timeGetTime()), m_SkillAID(in_SkillAID)
	{
		m_Time = timeGetTime() + 500;
	}
	virtual ~CTask_ZENKAI() {}
private:
	unsigned long m_SkillAID;
};

class CTask_KAGEMUSYA : public ActorScheduler::CTask
{
public:
	// one SP a second; the state ends with the SP
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_SP, -1);
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp > 0)
		{
			m_Time += 1000;
			return false;
		}
		in_cpActor->UpdateEffective(EFST_KAGEMUSYA, 0, 0);
		return true;
	}
	CTask_KAGEMUSYA() : CTask((94), timeGetTime())
	{
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_KAGEMUSYA() {}
};

struct ApplyVaues
{
	int m_Percent;  // from this percent of HP/SP up
	int m_EvenValue;
	int m_OddValue;

	ApplyVaues(int in_Percent, int in_EvenValue, int in_OddValue)
		: m_Percent(in_Percent), m_EvenValue(in_EvenValue), m_OddValue(in_OddValue)
	{
	}
};

// OFFSET: 0x005FE664
// FUNCTION: fn_12221
std::vector<ApplyVaues> SetApplyHpVaues()
{
	std::vector<ApplyVaues> list;
	list.push_back(ApplyVaues(76, 4, 20));
	list.push_back(ApplyVaues(51, 8, 16));
	list.push_back(ApplyVaues(31, 12, 12));
	list.push_back(ApplyVaues(16, 16, 8));
	list.push_back(ApplyVaues(0, 20, 4));
	return list;
}

// OFFSET: 0x005FE71F
// FUNCTION: fn_12222
std::vector<ApplyVaues> SetApplySpVaues()
{
	std::vector<ApplyVaues> list;
	list.push_back(ApplyVaues(76, 3, 15));
	list.push_back(ApplyVaues(51, 6, 12));
	list.push_back(ApplyVaues(31, 9, 9));
	list.push_back(ApplyVaues(16, 12, 6));
	list.push_back(ApplyVaues(0, 15, 3));
	return list;
}

// GENSOU: the HP and SP change by the percent of each left and its parity
// OFFSET: 0x005FE20E
// FUNCTION: fn_12212
std::pair<int, int> ApplyValues_HP_SP(int in_HP, int in_SP, int in_MaxHP, int in_MaxSP, int in_AddPercent)
{
	static std::vector<ApplyVaues> List_Hp = SetApplyHpVaues();
	static std::vector<ApplyVaues> List_Sp = SetApplySpVaues();

	// ASB6 0x594456: no division by zero
	const int hpPercent = in_HP * 100 / (in_MaxHP < 1 ? 1 : in_MaxHP);
	const int spPercent = in_SP * 100 / (in_MaxSP < 1 ? 1 : in_MaxSP);

	int hp = 0;
	for (std::vector<ApplyVaues>::iterator iter = List_Hp.begin(); iter != List_Hp.end(); ++iter)
	{
		if (hpPercent >= iter->m_Percent)
		{
			if (in_HP % 2 == 0)
				hp = (int)((iter->m_EvenValue + in_AddPercent) / 100.0 * in_HP);
			else
				hp = (int)((iter->m_OddValue + in_AddPercent) / 100.0 * -in_HP);
			break;
		}
	}

	int sp = 0;
	for (std::vector<ApplyVaues>::iterator iter = List_Sp.begin(); iter != List_Sp.end(); ++iter)
	{
		if (spPercent >= iter->m_Percent)
		{
			if (in_SP % 2 == 0)
				sp = (int)((iter->m_EvenValue + in_AddPercent) / 100.0 * in_SP);
			else
				sp = (int)((iter->m_OddValue + in_AddPercent) / 100.0 * -in_SP);
			break;
		}
	}

	return std::pair<int, int>(hp, sp);
}

#pragma pack(push, 1)
struct AegisKO_PACKET_ZC_NOTIFY_SKILL2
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

// OFFSET: 0x005FEC8E
// FUNCTION: fn_12232
void ESTATE_MEIKYOUSISUI::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_KO_MEIKYOUSISUI);
	in_cpActor->InsertSchedule(std::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_MEIKYOUSISUI(in_Val1 * 2, in_Val1)));
}

// OFFSET: 0x005FE5EF
// FUNCTION: fn_12218
void ESTATE_MEIKYOUSISUI::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_KO_MEIKYOUSISUI);
	in_cpActor->DeleteSchedule((92));
}

// OFFSET: 0x005FE82C
// FUNCTION: fn_12225
bool ESTATE_KYOUGAKU::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_MONSTER_TRANSFORM, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005FEBE4
// FUNCTION: fn_12231
void ESTATE_KYOUGAKU::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int amount = -GetServerRandom(in_Val2 * 2, in_Val2 * 3);
	in_cpActor->OnChangeStatusAmount(SKID_KO_KYOUGAKU, VAR_STR, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_KO_KYOUGAKU, VAR_AGI, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_KO_KYOUGAKU, VAR_VIT, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_KO_KYOUGAKU, VAR_INT, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_KO_KYOUGAKU, VAR_DEX, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_KO_KYOUGAKU, VAR_LUK, 9999, amount);
	in_cpActor->m_fvarb_WearTakeOff_Forbid.Set(SKID_KO_KYOUGAKU);
}

// OFFSET: 0x005FE5C6
// FUNCTION: fn_12217
void ESTATE_KYOUGAKU::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_KO_KYOUGAKU, 0);
	in_cpActor->m_fvarb_WearTakeOff_Forbid.Reset(SKID_KO_KYOUGAKU);
}

// OFFSET: 0x005FE9CB
// FUNCTION: fn_12229
void ESTATE_IZAYOI::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const CIdentity identity(IDENTITY_EFST, m_EfstID);
	{
		std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(identity,
			CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), -1000));
		in_cpActor->FixedSKcastingTMPropertyPermillAdd(item);
	}
	{
		std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(identity,
			CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), -500));
		in_cpActor->VariableSKcastingTMPropertyPermillAdd(item);
	}
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Set(SKID_KO_IZAYOI, in_Val1);
}

// OFFSET: 0x005FE533
// FUNCTION: fn_12215
void ESTATE_IZAYOI::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	const CIdentity identity(IDENTITY_EFST, m_EfstID);
	in_cpActor->FixedSKcastingTMPropertyPermillRemove(identity);
	in_cpActor->VariableSKcastingTMPropertyPermillRemove(identity);
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Reset(SKID_KO_IZAYOI);
}

// OFFSET: 0x005FED74
// FUNCTION: fn_12234
void ESTATE_ZENKAI::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemATK_Amount.Set(SKID_KO_ZENKAI, in_Val2);
	in_cpActor->InsertSchedule(std::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_ZENKAI(in_Val1)));
}

// OFFSET: 0x005FE63F
// FUNCTION: fn_12220
void ESTATE_ZENKAI::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemATK_Amount.Reset(SKID_KO_ZENKAI);
	in_cpActor->DeleteSchedule((93));
}

// OFFSET: 0x005FE811
// FUNCTION: fn_12224
bool ESTATE_KAGEMUSYA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(EFST_KAGEMUSYA, 0);
	return true;
}

// OFFSET: 0x005FEB3B
// FUNCTION: fn_12230
void ESTATE_KAGEMUSYA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	((CPC*)in_cpActor)->m_pcSkill.AddSkillFromItemServer(SKID_TF_DOUBLE, in_Val1, 1, -1);
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_KAGEMUSYA()));
}

// OFFSET: 0x005FE596
// FUNCTION: fn_12216
void ESTATE_KAGEMUSYA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CPCSkill& pcSkill = ((CPC*)in_cpActor)->m_pcSkill;
	pcSkill.DeleteSkillFromItemServer(SKID_TF_DOUBLE, in_Val1);
	pcSkill.NotifyAllSkillInfo();
	in_cpActor->DeleteSchedule((94));
}

// OFFSET: 0x005FE866
// FUNCTION: fn_12226
bool ESTATE_ZANGETSU::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_ZANGETSU, 0))
		in_cpActor->ResetEffective(EFST_ZANGETSU, 0);

	int hp = 0;
	int sp = 0;
	in_cpActor->GetParameterValue(VAR_HP, hp);
	in_cpActor->GetParameterValue(VAR_SP, sp);

	if (hp % 2 == 0)
		m_ATKAmount = io_Val1 * 20 + io_Val2 / 3;
	else
		m_ATKAmount = -(io_Val2 / 2) - io_Val1 * 30;

	if (sp % 2 == 0)
		m_MATKAmount = io_Val1 * 20 + io_Val2 / 3;
	else
		m_MATKAmount = io_Val2 / -3 - io_Val1 * 30;

	return true;
}

// OFFSET: 0x005FED3F
// FUNCTION: fn_12233
void ESTATE_ZANGETSU::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemATK_Amount.Set(SKID_OB_ZANGETSU, m_ATKAmount);
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Set(SKID_OB_ZANGETSU, m_MATKAmount);
}

// OFFSET: 0x005FE614
// FUNCTION: fn_12219
void ESTATE_ZANGETSU::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemATK_Amount.Reset(SKID_OB_ZANGETSU);
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Reset(SKID_OB_ZANGETSU);
}

// OFFSET: 0x005FE7DE
// FUNCTION: fn_12223
bool ESTATE_GENSOU::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(EFST_GENSOU, 0))
		in_cpActor->ResetEffective(EFST_GENSOU, 0);
	return true;
}

// OFFSET: 0x005FE93F
// FUNCTION: fn_12228
void ESTATE_GENSOU::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int maxHP = 0;
	int hp = 0;
	int maxSP = 0;
	int sp = 0;
	in_cpActor->GetParameterValue(VAR_HP, hp);
	in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
	in_cpActor->GetParameterValue(VAR_SP, sp);
	in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
	const std::pair<int, int> values = ApplyValues_HP_SP(hp, sp, maxHP, maxSP, in_Val1);
	in_cpActor->UpdateParameterValue(VAR_HP, values.first);
	in_cpActor->UpdateParameterValue(VAR_SP, values.second);
}

// OFFSET: 0x005FE92A
// FUNCTION: fn_12227
void ESTATE_AKAITSUKI::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, -100);
}

// OFFSET: 0x005FE51E
// FUNCTION: fn_12214
void ESTATE_AKAITSUKI::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_HPACCELERATION, 100);
}

// OFFSET: 0x005FE18B
// FUNCTION: fn_12211
void AKAITSUKIOperation(CCharacter* in_cpTarget, __int64 in_Damage, int in_SKID, int in_Level)
{
	static const ESTATE_AKAITSUKI* cpAKAITSUKI =
		static_cast<ESTATE_AKAITSUKI*>(EStateTypeInfoMgr::GetObj()->GetPtr(EFST_AKAITSUKI));
	cpAKAITSUKI->Operation(in_cpTarget, in_Damage, in_SKID, in_Level);
}

// the target takes half the damage (never below 1 HP) where players may hurt each other
// OFFSET: 0x005FE3BA
// FUNCTION: fn_12213
void ESTATE_AKAITSUKI::Operation(CCharacter* in_cpTarget, __int64 in_Damage, int in_SKID, int in_Level) const
{
	if (in_cpTarget->GetType() == PC_TYPE && in_cpTarget->IsSiegeMode() == 0
		&& in_cpTarget->m_mapRes->IsItPossible(MAPPROPERTY_PK) == 0 && !in_cpTarget->IsBattleFieldMode())
	{
		// the base build calls these again here and ignores them (a check left without its body)
		if (in_cpTarget->GetType() == PC_TYPE)
			in_cpTarget->IsSiegeMode();
		return;
	}

	__int64 hp = 0;
	hp = in_cpTarget->GetParameterValue64(VAR_HP);  // 0x5fe3ba
	__int64 damage = in_Damage / 2;
	if (hp - damage < 1)
		damage = hp - 1;
	in_cpTarget->UpdateParameterValue(VAR_HP, -damage);

	int attackMT = 0;
	in_cpTarget->GetParameterValue(VAR_ATTACKMT, attackMT);
	int attackedMT = 0;
	in_cpTarget->GetParameterValue(VAR_ATTACKEDMT, attackedMT);

	AegisKO_PACKET_ZC_NOTIFY_SKILL2 packet = { 0 };
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.startTime = timeGetTime();
	packet.AID = in_cpTarget->GetAccountID();
	packet.targetID = in_cpTarget->GetAccountID();
	packet.SKID = (unsigned short)in_SKID;
	packet.level = (short)in_Level;
	packet.attackMT = attackMT;
	packet.attackedMT = attackedMT;
	packet.count = 1;
	packet.action = ACTION_SKILL;
	packet.damage = (int)damage;
	CCharacterMgr::GetObj()->SendMsg(in_cpTarget, in_cpTarget, CM_SEND_DAMAGEPACKET, 33, (int)&packet, 0, MSGpar::CVar());
}
