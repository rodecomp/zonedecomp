// ASB7 only: the Doram's skills (5019-5056). Read from the ASB7 exe, 0x458372-0x45b86a; the operations have Gravity's
// names, the helpers' names are ours. Included at the end of PCThirdJob.cpp, after PCRebellionAsb6.inc.
#include <cmath>
#include "SkillOperationAsb7.h"

#define DORAM_SKILL(NAME) static SK_##NAME* cpSK_##NAME = static_cast<SK_##NAME*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_##NAME))

namespace
{
const int SHRIMP_ITEM = 567;
const int CARROT_ITEM = 515;
const int CATNIP_FRUIT_ITEM = 11602;

// 0x458ad0: how often a player's claws strike again, by base level; nothing from level 210
int SURepeatChance(unsigned short in_Level)
{
	if (30 > in_Level)
		return 0;
	if (60 > in_Level)
		return 20;
	if (90 > in_Level)
		return 30;
	if (120 > in_Level)
		return 40;
	if (150 > in_Level)
		return 50;
	if (180 > in_Level)
		return 60;
	if (210 > in_Level)
		return 70;
	return 0;
}

// 0x4587c4: the skill once more, free of charge, after the motion
void SURepeat(CPC* in_cpPC, unsigned long in_TargetAID, int in_SKID, int in_SKLevel)
{
	const int chance = SURepeatChance((unsigned short)in_cpPC->m_characterInfo.clevel);
	if (GetServerRandom(0, 20000) % 100 < chance)
	{
		COMMAND_QUEUE command;
		command.commandID = USE_AUTOSPELL_IN;
		command.executionTime = timeGetTime() + 100 + in_cpPC->GetAttackMotionTime();
		command.sender = in_cpPC->GetAccountID();
		command.par1 = in_SKID;
		command.par2 = in_TargetAID;
		command.par3 = in_SKLevel;
		command.par4 = 0;
		static_cast<CActor*>(in_cpPC)->InsertCommand(&command);
	}
}

// 0x458864: Spirit of Land gives each plant skill's user a state of three seconds
void SUSpiritOfLand(CPC* in_cpPC, int in_SKID)
{
	if (0 >= in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFLAND, 0))
		return;
	switch (in_SKID)
	{
	case SKID_SU_SV_STEMSPEAR:
		in_cpPC->SetEffective(EFST_SPIRITOFLAND_STEMSPEAR, 3000, 1, 0, 0, 0);
		break;
	case SKID_SU_CN_POWDERING:
		in_cpPC->SetEffective(EFST_SPIRITOFLAND_POWDERING, 3000, in_cpPC->m_characterInfo.clevel / 12 * 10, 0, 0, 0);
		break;
	case SKID_SU_SV_ROOTTWIST:
		in_cpPC->SetEffective(EFST_SPIRITOFLAND_ROOTTWIST, 3000, in_cpPC->m_characterInfo.clevel, 0, 0, 0);
		break;
	case SKID_SU_CN_METEOR:
	{
		const short stemSpear = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SV_STEMSPEAR, 0);
		if (0 < stemSpear)
			in_cpPC->SetEffective(EFST_SPIRITOFLAND_METEOR, 3000, stemSpear, 1000, 0, 0);
		break;
	}
	case SKID_SU_NYANGGRASS:
		in_cpPC->SetEffective(EFST_SPIRITOFLAND_NYANGGRASS, 3000, in_cpPC->m_characterInfo.clevel, 0, 0, 0);
		break;
	}
}

}  // namespace

// 0x458786
// OFFSET: 0x00458786
// FUNCTION: fn_02696
void CPC::CRootTwistTargets::Add(const unsigned long in_AID, const int in_MaxCount)
{
	Remove(in_AID, in_MaxCount);
	m_targets.insert((__int64)timeGetTime() << 32 | in_AID);
}

// 0x458b34: those who are gone or free again are forgotten, and with the greatest number the oldest is let go
// OFFSET: 0x00458B34
// FUNCTION: fn_02701
void CPC::CRootTwistTargets::Remove(const unsigned long in_AID, const int in_MaxCount)
{
	for (std::set<__int64>::iterator iter = m_targets.begin(); iter != m_targets.end();)
	{
		if (in_AID == (unsigned long)*iter)
		{
			iter = m_targets.erase(iter);
			continue;
		}
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter((unsigned long)*iter, 4);
		if (target != NULL && target->GetEffective(EFST_SV_ROOTTWIST, 0) != 0)
			++iter;
		else
			iter = m_targets.erase(iter);
	}
	if ((unsigned int)(in_MaxCount - 1) < m_targets.size())
	{
		const unsigned long AID = (unsigned long)*m_targets.begin();
		m_targets.erase(m_targets.begin());
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(AID, 4);
		if (target != NULL)
			target->ResetEffective(EFST_SV_ROOTTWIST, 0);
	}
}

namespace
{
// the player itself, or a player of the party, or a homunculus or mercenary of one
__forceinline bool IsSUPartyActor(CPC* const& in_cpPC, CActor* in_cpActor)
{
	unsigned long AID;
	switch (in_cpActor->GetType())
	{
	case PC_TYPE:
		AID = in_cpActor->GetAccountID();
		break;
	case NPC_HO_TYPE:
	case NPC_MERSOL_TYPE:
	{
		CCharacter* owner = static_cast<CNPC*>(in_cpActor)->GetMyOwner();
		if (owner == NULL)
			return false;
		AID = owner->GetAccountID();
		break;
	}
	default:
		return false;
	}
	return in_cpPC->IsMyPartyMember(AID) != 0;
}

// 0x4584bb, 0x45896c
struct SU_BUNCHOFSHRIMPoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit SU_BUNCHOFSHRIMPoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpPC || IsSUPartyActor(m_cpPC, in_cpActor))
			m_List.push_back(in_cpActor);
	}
	void final(int in_Time, int in_SKLevel, int in_Interval, int) const
	{
		DORAM_SKILL(SU_BUNCHOFSHRIMP);
		const int healLevel = cpSK_SU_BUNCHOFSHRIMP->GetHealLevel(in_SKLevel);
		const int healPercent = cpSK_SU_BUNCHOFSHRIMP->GetHealPercent(in_SKLevel);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* actor = *iter;
			m_cpPC->NotifyUseSkill(SKID_SU_BUNCHOFSHRIMP, actor->GetAccountID(), actor->GetAccountID(), in_SKLevel, true);
			if (((*iter)->GetEffectState() & EFFECTSTATE_MADOGEAR) == 0)  // nobody in a Madogear
			{
				const int amount = (int)(m_cpPC->GetHealAmount(*iter, healLevel, 0) * (healPercent / 100.0));
				CCharacterMgr::GetObj()->SendMsg(m_cpPC, *iter, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
				(*iter)->OnShowEffect3(657, amount);
			}
			(*iter)->SetEffective(EFST_SHRIMP, in_Time, in_SKLevel, in_Interval, 0, 0);
		}
	}
};

// 0x45851a, 0x45b3ca
struct SU_HISSoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit SU_HISSoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC == in_cpActor || IsSUPartyActor(m_cpPC, in_cpActor))
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		DORAM_SKILL(SU_HISS);
		const int val1 = cpSK_SU_HISS->GetVAL1(in_SKLevel);
		const int noticeTime = cpSK_SU_HISS->GetNoticeTime(in_SKLevel);
		const int percent = cpSK_SU_HISS->GetPercent(in_SKLevel);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* actor = *iter;
			m_cpPC->NotifyUseSkill(SKID_SU_HISS, actor->GetAccountID(), actor->GetAccountID(), in_SKLevel, true);
			(*iter)->SetEffective(EFST_HISS, cpSK_SU_HISS->GetVAL2(in_SKLevel), val1, noticeTime, percent, 0);
		}
	}
};

// 0x458579, 0x45b1d7
struct SU_LUNATICCARROTBEAToperation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	int m_StunTime;
	mutable std::vector<CCharacter*> m_List;
	SU_LUNATICCARROTBEAToperation(CPC* in_cpPC, int in_StunTime) : m_cpPC(in_cpPC), m_StunTime(in_StunTime) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter != m_cpPC && in_cpCharacter->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpCharacter);
	}
	void final(int in_SKLevel) const
	{
		DORAM_SKILL(SU_LUNATICCARROTBEAT);
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_SU_LUNATICCARROTBEAT;
			msg.srcAID = m_cpPC->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = in_SKLevel;
			msg.skLevel = in_SKLevel;
			msg.actionType = ACTION_SPLASH;
			msg.m_Flag = 1;
			msg.m_HitCount = 3;
			msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
			const int percent = (int)(SKill_Animal_Series::GetATKRate(m_cpPC) * (float)cpSK_SU_LUNATICCARROTBEAT->GetATKPercent(in_SKLevel));
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false) != 0 && m_StunTime > 0)
			{
				const int delay = m_cpPC->GetAttackedMotionTime() + 200;
				m_cpPC->SetHandicapState(BODY_STUN, target, m_StunTime, delay, 0, 0, 0);
			}
		}
	}
};

// 0x45851a (virtual table 0x827bcc), 0x45b4da
struct SU_MEOWMEOWoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit SU_MEOWMEOWoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC == in_cpActor || IsSUPartyActor(m_cpPC, in_cpActor))
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		DORAM_SKILL(SU_MEOWMEOW);
		const int val1 = cpSK_SU_MEOWMEOW->GetVAL1(in_SKLevel);
		const int val2 = cpSK_SU_MEOWMEOW->GetVAL2(in_SKLevel);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* actor = *iter;
			m_cpPC->NotifyUseSkill(SKID_SU_MEOWMEOW, actor->GetAccountID(), actor->GetAccountID(), in_SKLevel, true);
			(*iter)->SetEffective(EFST_CHATTERING, val1 > val2 ? val1 : val2, val1, val2, 0, 0);
		}
	}
};

// 0x4585a6
struct SU_POWEROFFLOCKoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_Time;
	SU_POWEROFFLOCKoperation(CPC* in_cpPC, int in_Time) : m_cpPC(in_cpPC), m_Time(in_Time) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpPC && in_cpActor->IsTarget(m_cpPC, 0) != 0)
		{
			m_cpPC->SetHandicapState(HEALTH_FEAR, in_cpActor, m_Time, 100, 0, 0, 0);
			m_cpPC->SetHandicapState(BODY_FREEZING, in_cpActor, m_Time, 100, 0, 0, 0);
		}
	}
};

// 0x45851a, 0x45b5d2
struct SU_PURRINGoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit SU_PURRINGoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC == in_cpActor || IsSUPartyActor(m_cpPC, in_cpActor))
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		DORAM_SKILL(SU_PURRING);
		DORAM_SKILL(SU_GROOMING);
		const unsigned short grooming = m_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_GROOMING, 0);
		const int percent = cpSK_SU_GROOMING->GetPercent((short)grooming);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* actor = *iter;
			m_cpPC->NotifyUseSkill(SKID_SU_PURRING, actor->GetAccountID(), actor->GetAccountID(), in_SKLevel, true);
			(*iter)->SetEffective(EFST_GROOMING, cpSK_SU_PURRING->GetVAL1(in_SKLevel), 1, percent, 0, 0);
		}
	}
};

// 0x45178d, 0x45b11e
struct SU_SCRATCHoperation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SU_SCRATCHoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (m_cpPC != in_cpCharacter && in_cpCharacter->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpCharacter);
	}
	void final(int in_SKLevel, int in_ATKPercent, int in_BleedingTime) const
	{
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_SU_SCRATCH;
			msg.srcAID = m_cpPC->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = in_SKLevel;
			msg.skLevel = in_SKLevel;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 1;
			msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
			{
				const int delay = m_cpPC->GetAttackMotionTime() + 200;
				m_cpPC->SetHandicapState(HEALTH_BLOODING, target, in_BleedingTime, delay, 0, 0, 0);
			}
		}
	}
};

// 0x45851a, 0x45b72b
struct SU_SHRIMPARTYoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit SU_SHRIMPARTYoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC == in_cpActor || IsSUPartyActor(m_cpPC, in_cpActor))
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		DORAM_SKILL(SU_FRESHSHRIMP);
		const int healPercent = 0 < m_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFSEA, 0) ? 80 : 50;
		// without Fresh Shrimp the interval is 0
		const int interval = cpSK_SU_FRESHSHRIMP->GetVAL1((short)m_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_FRESHSHRIMP, 0));
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* actor = *iter;
			m_cpPC->NotifyUseSkill(SKID_SU_SHRIMPARTY, actor->GetAccountID(), actor->GetAccountID(), in_SKLevel, true);
			actor->SetEffective(EFST_FRESHSHRIMP, 120000, in_SKLevel, (int)(m_cpPC->GetHealAmount(actor, 5, 0) * healPercent / 100), interval, 0);
		}
	}
};

// everyone at most one cell beside the line from the player to one cell behind the target
class SU_SVG_SPIRIToperation : public SkillStuff::Operation_BT_V2
{
public:
	SU_SVG_SPIRIToperation(CPC* in_cpPC, const int in_xPos, const int in_yPos)  // 0x458372
		: m_cpPC(in_cpPC), m_cpMapRes(in_cpPC->m_mapRes), m_xEnd(in_xPos), m_yEnd(in_yPos)
	{
		in_cpPC->GetParameterValue(VAR_CURXPOS, m_xPos);
		in_cpPC->GetParameterValue(VAR_CURYPOS, m_yPos);
		// the y distance isn't used, a fixed 2 is added, as for Sharp Shooting (the original's fault)
		const float distance = (float)sqrt(std::pow(m_xPos - m_xEnd, 2) + (m_yPos - m_yEnd, 2));
		const float xStep = (m_xEnd - m_xPos) / distance;
		const float yStep = (m_yEnd - m_yPos) / distance;
		m_xEnd = (int)((distance + 1.0f) * xStep + m_xPos);
		m_yEnd = (int)((distance + 1.0f) * yStep + m_yPos);
	}
	virtual void operator()(CCharacter* in_cpCharacter)  // 0x4585f4
	{
		if (!in_cpCharacter->IsTarget(m_cpPC, 0) || in_cpCharacter == m_cpPC)
			return;
		int xPos = 0;
		int yPos = 0;
		in_cpCharacter->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpCharacter->GetParameterValue(VAR_CURYPOS, yPos);
		if (in_cpCharacter->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpCharacter)->GetSKID())
				return;
		}
		else
		{
			if (!in_cpCharacter->IsActor())
				return;
			if (!m_cpMapRes->IsDirectPath2(m_xPos, m_yPos, xPos, yPos, true))
				return;
		}
		const float fromStart = (float)((m_xEnd - m_xPos) * (xPos - m_xPos) + (m_yEnd - m_yPos) * (yPos - m_yPos));
		if (0 > fromStart)
			return;
		const float fromEnd = (float)((m_xPos - m_xEnd) * (xPos - m_xEnd) + (m_yPos - m_yEnd) * (yPos - m_yEnd));
		if (0 > fromEnd)
			return;
		const float distance = (float)(std::pow(xPos - m_xPos, 2) + std::pow(yPos - m_yPos, 2));
		const float length = (float)(std::pow(m_xEnd - m_xPos, 2) + std::pow(m_yEnd - m_yPos, 2));
		if (distance - fromStart * fromStart / length > 1.0f)
			return;
		m_targets.push_back(static_cast<CActor*>(in_cpCharacter));
	}
	void final(const int in_SKLevel, const int in_Percent)  // 0x45b339
	{
		if (m_targets.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SU_SVG_SPIRIT;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_SKLevel = in_SKLevel;
		msg.skLevel = in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		for (std::vector<CActor*>::const_iterator iter = m_targets.begin(); iter != m_targets.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Percent, 100, false);
		}
	}

private:
	CPC* const m_cpPC;
	std::vector<CActor*> m_targets;  // an ice wall may be in it
	CMapRes* const m_cpMapRes;
	int m_xPos;
	int m_yPos;
	int m_xEnd;
	int m_yEnd;
};
}  // namespace

// 0x458be7: the Doram are faster still
// OFFSET: 0x00458BE7
// FUNCTION: fn_02702
CActor::SKILL_RETURN CPCFriendClass::SU_ARCLOUSEDASH(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_ARCLOUSEDASH);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_ARCLOUSEDASH, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	int job = 0;
	in_cpTarget->GetParameterValue(VAR_JOB, job);
	in_cpTarget->SetEffective(EFST_ARCLOUSEDASH, cpSK_SU_ARCLOUSEDASH->GetVAL1(in_Data.skLevel), cpSK_SU_ARCLOUSEDASH->GetVAL2(in_Data.skLevel), GetPureJob(job) == 4218 ? 10 : 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x458cf0
// OFFSET: 0x00458CF0
// FUNCTION: fn_02703
CActor::SKILL_RETURN CPCFriendClass::SU_BITE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_BITE);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_BITE, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SU_BITE;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = in_Data.skLevel;
	msg.skLevel = in_Data.skLevel;
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	int maxHP = 0;
	int hp = 0;
	in_cpTarget->GetParameterValue(VAR_MAXHP, maxHP);
	in_cpTarget->GetParameterValue(VAR_HP, hp);
	const double factor = hp * 100 / (maxHP < 1 ? 1 : maxHP) <= 50 ? 1.5 : 1.0;
	const int percent = (int)(cpSK_SU_BITE->GetATKPercent(in_Data.skLevel) * factor);
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, percent, 100, false);
	if ((int)in_Data.spCost > 0)
		SURepeat(in_cpPC, in_cpTarget->GetAccountID(), SKID_SU_BITE, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x458e94: heals the party
// OFFSET: 0x00458E94
// FUNCTION: fn_02704
CActor::SKILL_RETURN CPCFriendClass::SU_BUNCHOFSHRIMP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_BUNCHOFSHRIMP);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeItemByUseSkill(SHRIMP_ITEM, 1, true);
	in_cpPC->NotifyUseSkill(SKID_SU_BUNCHOFSHRIMP, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SU_BUNCHOFSHRIMPoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, 15), op);
	const short spiritOfSea = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFSEA, 0);
	op.final(cpSK_SU_BUNCHOFSHRIMP->GetVAL1(in_Data.skLevel) + (0 < spiritOfSea ? 120000 : 0), in_Data.skLevel, 10, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x458ffd
// OFFSET: 0x00458FFD
// FUNCTION: fn_02705
CActor::SKILL_RETURN CPCFriendClass::SU_CHATTERING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_CHATTERING);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_CHATTERING, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	const int val1 = cpSK_SU_CHATTERING->GetVAL1(in_Data.skLevel);
	const int val2 = cpSK_SU_CHATTERING->GetVAL2(in_Data.skLevel);
	in_cpPC->SetEffective(EFST_CHATTERING, val1 > val2 ? val1 : val2, val1, val2, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4590df: VAL4 meteors around the cell; with a catnip fruit they are skill 5042's
// OFFSET: 0x004590DF
// FUNCTION: fn_02706
CActor::SKILL_RETURN CPCFriendClass::SU_CN_METEOR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_CN_METEOR);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const int SKID = in_cpPC->ConsumeItemByUseSkill(CATNIP_FRUIT_ITEM, 1, true) == true ? SKID_SU_CN_METEOR2 : SKID_SU_CN_METEOR;
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int i = 1; i <= cpSK_SU_CN_METEOR->GetVAL4(in_Data.skLevel); ++i)
	{
		const SK_SU_CN_METEOR::SCell cell = cpSK_SU_CN_METEOR->GetRandomCell(in_Data.skLevel);
		CCharacterMgr::GetObj()->CreateSkill3(0x86, in_cpPC->GetMapRes(), in_Data.xPos + cell.x, in_Data.yPos + cell.y, group,
			cpSK_SU_CN_METEOR->GetVAL2(in_Data.skLevel), in_cpPC->GetAccountID(), timeGetTime() + 10000, in_Data.skLevel, SKID, i, 0, 0);
	}
	SUSpiritOfLand(in_cpPC, SKID_SU_CN_METEOR);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45927c
// OFFSET: 0x0045927C
// FUNCTION: fn_02707
void CPCFriendClass::SU_CN_METEOR_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, unsigned long in_SkillAID, int in_Level, int in_xPos,
	int in_yPos, bool in_bCurse)
{
	DORAM_SKILL(SU_CN_METEOR);
	if (in_cpPC == in_cpTarget || in_cpTarget->IsTarget(in_cpPC, 0) == 0 || IsOn_SA_LANDPROTECTOR(in_cpTarget))
		return;
	SKILLATTACK_MSG msg;
	msg.srcAID = in_SkillAID;
	msg.SKID = SKID_SU_CN_METEOR;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = in_Level;
	msg.skLevel = in_Level;
	msg.m_Flag = 1;
	msg.m_HitCount = cpSK_SU_CN_METEOR->GetVAL3(in_Level);
	msg.m_Cell1 = (short)in_xPos;
	msg.m_Cell2 = (short)in_yPos;
	const int percent = cpSK_SU_CN_METEOR->GetATKPercent(in_Level);
	if (static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, percent, 100, false) != 0 && in_bCurse)
		in_cpPC->SetHandicapState(HEALTH_CURSE, in_cpTarget, cpSK_SU_CN_METEOR->GetCurseTime(in_Level), 0, 0, 0, 0);
}

// 0x4593ba: a cloud on the target's cell; the player keeps its number
// OFFSET: 0x004593BA
// FUNCTION: fn_02708
CActor::SKILL_RETURN CPCFriendClass::SU_CN_POWDERING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_CN_POWDERING);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeItemByUseSkill(CATNIP_FRUIT_ITEM, 1, false);
	in_cpPC->NotifyUseSkill(SKID_SU_CN_POWDERING, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SUSpiritOfLand(in_cpPC, SKID_SU_CN_POWDERING);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill3(0x106, in_cpPC->GetMapRes(), xPos, yPos, group,
		cpSK_SU_CN_POWDERING->GetVAL1(in_Data.skLevel), in_cpPC->GetAccountID(),
		timeGetTime() + cpSK_SU_CN_POWDERING->GetVAL2(in_Data.skLevel), in_Data.skLevel, SKID_SU_CN_POWDERING, 1, 0, 0);
	if (skill != NULL)
	{
		in_cpPC->SetInstantVar(CInstantVar::SU_CN_POWDERING_AID, skill->GetAccountID());
		return CActor::SKILL_RETURN_SUCCESS;
	}
	return CActor::SKILL_RETURN_FAIL;
}

// 0x459560: the state lasts as long as the cloud
// OFFSET: 0x00459560
// FUNCTION: fn_02709
void CPCFriendClass::SU_CN_POWDERING_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, unsigned long in_SkillAID, int in_Level)
{
	DORAM_SKILL(SU_CN_POWDERING);
	CSkill* skill = static_cast<CSkill*>(CCharacterMgr::GetObj()->FindCharacter(in_SkillAID, SKILL_TYPE));
	if (skill == NULL || !in_cpTarget->IsActor() || in_cpTarget->IsTarget(in_cpPC, 0) == 0)
		return;
	const unsigned long expireTime = skill->m_expireTime;
	const int rest = (int)(expireTime - timeGetTime());
	if (rest < 0)
		return;
	in_cpTarget->ResetEffective(EFST_CATNIPPOWDER, 0);
	const int val2 = (cpSK_SU_CN_POWDERING->GetSpeedPercent(in_Level) << 16) + cpSK_SU_CN_POWDERING->GetSpeedPercent(in_Level);
	const int val3 = (cpSK_SU_CN_POWDERING->GetPercent(in_Level) << 16) + cpSK_SU_CN_POWDERING->GetPercent(in_Level);
	in_cpTarget->SetEffective(EFST_CATNIPPOWDER, rest, (int)in_SkillAID, val2, val3, 0);
	CCharacterMgr::GetObj()->SendMsg(in_cpPC, in_cpTarget, CM_SETINVINCIBLE, rest, SKID_SU_CN_POWDERING, 0, MSGpar::CVar());
}

// 0x4596ba: Spirit of Sea makes it stronger
// OFFSET: 0x004596BA
// FUNCTION: fn_02710
CActor::SKILL_RETURN CPCFriendClass::SU_FRESHSHRIMP(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_FRESHSHRIMP);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_FRESHSHRIMP, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	const short spiritOfSea = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFSEA, 0);
	const int amount = (int)(in_cpPC->GetHealAmount(in_cpTarget, 5, 0) * (spiritOfSea > 0 ? 80 : 50) / 100.0);
	in_cpTarget->SetEffective(EFST_FRESHSHRIMP, 120000, in_Data.skLevel, amount, cpSK_SU_FRESHSHRIMP->GetVAL1(in_Data.skLevel), 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4597e4
// OFFSET: 0x004597E4
// FUNCTION: fn_02711
CActor::SKILL_RETURN CPCFriendClass::SU_GROOMING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_GROOMING);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_GROOMING, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->SetEffective(EFST_GROOMING, cpSK_SU_GROOMING->GetVAL1(in_Data.skLevel), 1, cpSK_SU_GROOMING->GetPercent(in_Data.skLevel), 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4598c0
// OFFSET: 0x004598C0
// FUNCTION: fn_02712
CActor::SKILL_RETURN CPCFriendClass::SU_HIDE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_HIDE);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_HIDE, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->SetEffective(933, 9999, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45997f
// OFFSET: 0x0045997F
// FUNCTION: fn_02713
CActor::SKILL_RETURN CPCFriendClass::SU_HISS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_HISS);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SU_HISSoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, 15), op);
	op.final(in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x459a7b: leaps to the cell if it is free and in a straight line, or on the spot
// OFFSET: 0x00459A7B
// FUNCTION: fn_02714
CActor::SKILL_RETURN CPCFriendClass::SU_LOPE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_LOPE);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	int xPos = in_Data.xPos;
	int yPos = in_Data.yPos;
	const unsigned long AID = in_cpPC->GetAccountID();
	if (in_cpPC->m_mapRes->m_sectionMgr.IsEmptyPos(AID, xPos, yPos) == 0
		|| !in_cpPC->m_mapRes->IsDirectPath2(in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, xPos, yPos, true))
	{
		xPos = in_cpPC->m_pathInfo.m_moveInfo.xPos;
		yPos = in_cpPC->m_pathInfo.m_moveInfo.yPos;
	}
	in_cpPC->OnMoveStop(xPos, yPos, 7, false);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x459b84: with a carrot it also stuns, and shows as skill 5043
// OFFSET: 0x00459B84
// FUNCTION: fn_02715
CActor::SKILL_RETURN CPCFriendClass::SU_LUNATICCARROTBEAT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_LUNATICCARROTBEAT);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	int stunTime = 0;
	if (in_cpPC->IsExistItem(CARROT_ITEM, 1, true))
	{
		in_cpPC->ConsumeItemByUseSkill(CARROT_ITEM, 1, true);
		in_cpPC->NotifyUseSkill(SKID_SU_LUNATICCARROTBEAT2, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
		stunTime = cpSK_SU_LUNATICCARROTBEAT->GetStunTime(in_Data.skLevel);
	}
	else
		in_cpPC->NotifyUseSkill(SKID_SU_LUNATICCARROTBEAT, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	int xPos;
	int yPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	SU_LUNATICCARROTBEAToperation op(in_cpPC, stunTime);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), xPos, yPos, cpSK_SU_LUNATICCARROTBEAT->GetVAL1(in_Data.skLevel)), op);
	op.final(in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x459d2a
// OFFSET: 0x00459D2A
// FUNCTION: fn_02716
CActor::SKILL_RETURN CPCFriendClass::SU_MEOWMEOW(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_MEOWMEOW);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SU_MEOWMEOWoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, 15, op, true);
	op.final(in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x459df5
// OFFSET: 0x00459DF5
// FUNCTION: fn_02717
CActor::SKILL_RETURN CPCFriendClass::SU_NYANGGRASS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_NYANGGRASS);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyGroundSkillUsing(SKID_SU_NYANGGRASS, in_Data.skLevel, in_Data.xPos, in_Data.yPos, timeGetTime());
	SUSpiritOfLand(in_cpPC, SKID_SU_NYANGGRASS);
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CCharacterMgr::GetObj()->CreateSkill3(0x107, in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos, group,
		cpSK_SU_NYANGGRASS->GetVAL1(in_Data.skLevel), in_cpPC->GetAccountID(),
		timeGetTime() + cpSK_SU_NYANGGRASS->GetVAL2(in_Data.skLevel), in_Data.skLevel, SKID_SU_NYANGGRASS, 1, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x459f36
// OFFSET: 0x00459F36
// FUNCTION: fn_02718
void CPCFriendClass::SU_NYANGGRASS_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget)
{
	if (in_cpTarget->IsTarget(in_cpPC, 0) == 0 || in_cpTarget->GetEffective(EFST_NYANGGRASS, 0) != 0)
		return;
	in_cpTarget->SetEffective(EFST_NYANGGRASS, 9999, 1, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETINVINCIBLE, 1000, SKID_SU_NYANGGRASS, 0, MSGpar::CVar());
}

// 0x459fa0: five pecks, twice as strong on a target with less than half its HP
// OFFSET: 0x00459FA0
// FUNCTION: fn_02719
CActor::SKILL_RETURN CPCFriendClass::SU_PICKYPECK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_PICKYPECK);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_PICKYPECK, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SU_PICKYPECK;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = in_Data.skLevel;
	msg.skLevel = in_Data.skLevel;
	msg.actionType = ACTION_SKILL;
	msg.m_Flag = 1;
	msg.m_HitCount = 5;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	int percent = cpSK_SU_PICKYPECK->GetATKPercent(in_Data.skLevel);
	const __int64 maxHP = in_cpTarget->GetParameterValue64(VAR_MAXHP);
	const __int64 hp = in_cpTarget->GetParameterValue64(VAR_HP);
	const int hpPercent = cpSK_SU_PICKYPECK->GetHPPercent(in_Data.skLevel);
	const __int64 targetPercent = hp * 100 / (maxHP < 1 ? 1 : maxHP);
	if (hpPercent > targetPercent)
		percent *= 2;
	percent = (int)(SKill_Animal_Series::GetATKRate(in_cpPC) * (float)percent);
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, percent, 100, false);
	if ((int)in_Data.spCost > 0 && cpSK_SU_PICKYPECK->IsRepeatSkill(in_Data.skLevel) == true)
		SURepeat(in_cpPC, in_cpTarget->GetAccountID(), SKID_SU_PICKYPECK, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45a1a2: fear and freezing around the player, by dexterity and luck
// OFFSET: 0x0045A1A2
// FUNCTION: fn_02720
CActor::SKILL_RETURN CPCFriendClass::SU_POWEROFFLOCK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_POWEROFFLOCK);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_POWEROFFLOCK, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	int dex;
	int luk;
	in_cpPC->GetParameterValue(VAR_DEX, dex);
	in_cpPC->GetParameterValue(VAR_LUK, luk);
	int time = (dex / 8 + 20 + luk / 5) * 10;
	if (time > 1000)
		time = 1000;
	SU_POWEROFFLOCKoperation op(in_cpPC, time);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_SU_POWEROFFLOCK->GetVAL1(in_Data.skLevel)), op);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45a2e7: grooming for the party
// OFFSET: 0x0045A2E7
// FUNCTION: fn_02721
CActor::SKILL_RETURN CPCFriendClass::SU_PURRING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_PURRING);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SU_PURRINGoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, 15), op);
	op.final(in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45a3e3: the scar may open on anyone but a boss
// OFFSET: 0x0045A3E3
// FUNCTION: fn_02722
CActor::SKILL_RETURN CPCFriendClass::SU_SCAROFTAROU(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_SCAROFTAROU);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_SCAROFTAROU, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SU_SCAROFTAROU;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = in_Data.skLevel;
	msg.skLevel = in_Data.skLevel;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	int isBoss = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, isBoss);
	const float atk = SKill_Animal_Series::GetATKRate(in_cpPC) * (float)cpSK_SU_SCAROFTAROU->GetATKPercent(in_Data.skLevel);
	int percent = (int)((float)(isBoss == 1 ? 2 : 1) * atk);
	if (in_cpTarget->GetEffective(EFST_BITESCAR, 0) != 0)
		percent *= 2;
	if (static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, percent, 100, false) != 0 && isBoss != 1)
	{
		const int chance = in_cpPC->m_characterInfo.Dex / 5 + in_cpPC->m_characterInfo.joblevel;
		if (GetServerRandom(0, 20000) % 100 < chance)
		{
			const int val2 = in_cpPC->m_characterInfo.Dex / 25 + in_Data.skLevel;
			in_cpTarget->SetEffective(EFST_BITESCAR, cpSK_SU_SCAROFTAROU->GetVAL1(in_Data.skLevel), val2, 0, 0, 0);
		}
	}
	if ((int)in_Data.spCost > 0 && cpSK_SU_SCAROFTAROU->IsRepeatSkill(in_Data.skLevel) == true)
		SURepeat(in_cpPC, in_cpTarget->GetAccountID(), SKID_SU_SCAROFTAROU, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45a61b: the target alone, or all within VAL1 cells; bleeding for VAL2
// OFFSET: 0x0045A61B
// FUNCTION: fn_02723
CActor::SKILL_RETURN CPCFriendClass::SU_SCRATCH(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_SCRATCH);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_SCRATCH, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	const int range = cpSK_SU_SCRATCH->GetVAL1(in_Data.skLevel);
	if (range > 0)
	{
		SU_SCRATCHoperation op(in_cpPC);
		int xPos;
		int yPos;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), xPos, yPos, range), op);
		op.final(in_Data.skLevel, cpSK_SU_SCRATCH->GetATKPercent(in_Data.skLevel), cpSK_SU_SCRATCH->GetVAL2(in_Data.skLevel));
	}
	else
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SU_SCRATCH;
		msg.srcAID = in_cpPC->GetAccountID();
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.m_SKLevel = in_Data.skLevel;
		msg.skLevel = in_Data.skLevel;
		msg.actionType = ACTION_SKILL;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
		const int percent = cpSK_SU_SCRATCH->GetATKPercent(in_Data.skLevel);
		if (static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, percent, 100, false) != 0)
		{
			const int delay = in_cpPC->GetAttackMotionTime() + 200;
			in_cpPC->SetHandicapState(HEALTH_BLOODING, in_cpTarget, cpSK_SU_SCRATCH->GetVAL2(in_Data.skLevel), delay, 0, 0, 0);
		}
	}
	if ((int)in_Data.spCost > 0)
		SURepeat(in_cpPC, in_cpTarget->GetAccountID(), SKID_SU_SCRATCH, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45a852: fresh shrimp for the party at the player's own level of it
// OFFSET: 0x0045A852
// FUNCTION: fn_02724
CActor::SKILL_RETURN CPCFriendClass::SU_SHRIMPARTY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_SHRIMPARTY);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SU_SHRIMPARTYoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, 15), op);
	op.final(in_Data.skLevel);
	in_cpPC->SetEffective(EFST_PROTECTIONOFSHRIMP, cpSK_SU_SHRIMPARTY->GetVAL1(in_Data.skLevel), cpSK_SU_SHRIMPARTY->GetPercent(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45a984
// OFFSET: 0x0045A984
// FUNCTION: fn_02725
CActor::SKILL_RETURN CPCFriendClass::SU_STOOP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_STOOP);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_STOOP, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->SetEffective(EFST_SU_STOOP, cpSK_SU_STOOP->GetLifeTime(in_Data.skLevel), cpSK_SU_STOOP->GetPercent(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45aa5f
// OFFSET: 0x0045AA5F
// FUNCTION: fn_02726
CActor::SKILL_RETURN CPCFriendClass::SU_SVG_SPIRIT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_SVG_SPIRIT);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_SVG_SPIRIT, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	int xPos;
	int yPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	SU_SVG_SPIRIToperation op(in_cpPC, xPos, yPos);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->m_mapRes, in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_SU_SVG_SPIRIT->GetAttackRange(in_Data.skLevel)), op);
	op.final(in_Data.skLevel, (int)(SKill_Animal_Series::GetATKRate(in_cpPC) * (float)cpSK_SU_SVG_SPIRIT->GetATKPercent(in_Data.skLevel)));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45abc8: at most three targets of a player are bound
// OFFSET: 0x0045ABC8
// FUNCTION: fn_02727
CActor::SKILL_RETURN CPCFriendClass::SU_SV_ROOTTWIST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_SV_ROOTTWIST);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_SV_ROOTTWIST, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	int isBoss = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, isBoss);
	if (isBoss == 1)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpTarget->IsTarget(in_cpPC, 0) == 0)
		return CActor::SKILL_RETURN_FAIL;
	SUSpiritOfLand(in_cpPC, SKID_SU_SV_ROOTTWIST);
	in_cpTarget->SetEffective(EFST_SV_ROOTTWIST, cpSK_SU_SV_ROOTTWIST->GetVAL1(in_Data.skLevel) + 300, (int)in_cpPC->GetAccountID(), 0, 0, 0);
	in_cpPC->m_rootTwistTargets.Add(in_cpTarget->GetAccountID(), cpSK_SU_SV_ROOTTWIST->GetMaxTargetCount(in_Data.skLevel));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45ad03: VAL2 is the property of the blow
// OFFSET: 0x0045AD03
// FUNCTION: fn_02728
CActor::SKILL_RETURN CPCFriendClass::SU_SV_STEMSPEAR(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_SV_STEMSPEAR);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_SV_STEMSPEAR, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SU_SV_STEMSPEAR;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = in_Data.skLevel;
	msg.skLevel = in_Data.skLevel;
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.Property = (char)cpSK_SU_SV_STEMSPEAR->GetVAL2(in_Data.skLevel);
	if (in_cpPC->SkillAttack_Manual(&msg, cpSK_SU_SV_STEMSPEAR->GetATKPercent(in_Data.skLevel), 100) != 0)
	{
		const int delay = in_cpPC->GetAttackMotionTime() + 200;
		in_cpPC->SetHandicapState(HEALTH_BLOODING, in_cpTarget, cpSK_SU_SV_STEMSPEAR->GetVAL1(in_Data.skLevel), delay, 0, 0, 0);
	}
	SUSpiritOfLand(in_cpPC, SKID_SU_SV_STEMSPEAR);
	if ((int)in_Data.spCost > 0 && cpSK_SU_SV_STEMSPEAR->IsRepeatSkill(in_Data.skLevel) == true)
		SURepeat(in_cpPC, in_cpTarget->GetAccountID(), SKID_SU_SV_STEMSPEAR, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45aea1: VAL1 percent of the target's HP
// OFFSET: 0x0045AEA1
// FUNCTION: fn_02729
CActor::SKILL_RETURN CPCFriendClass::SU_TUNABELLY(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_TUNABELLY);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_TUNABELLY, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	if (in_cpPC != in_cpTarget && (in_cpPC->IsDeadState() == true || in_cpTarget->IsTarget(in_cpPC, 0) != 0))
	{
		in_cpPC->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_TOTARGET);
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	}
	int maxHP;
	int hp;
	in_cpTarget->GetParameterValue(VAR_MAXHP, maxHP);
	in_cpTarget->GetParameterValue(VAR_HP, hp);
	int amount = (int)(maxHP * cpSK_SU_TUNABELLY->GetVAL1(in_Data.skLevel) / 100.0);
	if (amount + hp > maxHP)
		amount = maxHP - hp;
	in_cpTarget->UpdateParameterValue(VAR_HP, amount);
	in_cpTarget->OnShowEffect3(657, amount);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45affd: a shield of a tenth of the player's HP for a level, a fifth with Spirit of Sea
// OFFSET: 0x0045AFFD
// FUNCTION: fn_02730
CActor::SKILL_RETURN CPCFriendClass::SU_TUNAPARTY(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	DORAM_SKILL(SU_TUNAPARTY);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SU_TUNAPARTY, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	const double factor = 0 < in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFSEA, 0) ? 0.2 : 0.1;
	const int amount = (int)(in_Data.skLevel * factor * in_cpPC->GetMaxHP());
	in_cpTarget->SetEffective(EFST_TUNAPARTY, 30000, amount, in_Data.skLevel, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}
