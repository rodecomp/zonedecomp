// ASB7 only: the Star Emperor's skills (2574-2595). Read from the ASB7 exe, 0x461041-0x46303c; the operations have
// Gravity's names, the helpers' names are ours. Included at the end of PCThirdJob.cpp, after PCDoramAsb7.inc.
#include "ActorFormula_CommonSupport.h"
#include "TimeEventNotify.h"

namespace
{
// 0x451f6d, 0x45b902, 0x461041: the actors and ice walls around a cell that the player may attack
std::vector<CCharacter*> SJTargets(CPC* in_cpPC, int in_xPos, int in_yPos, int in_Range)
{
	std::vector<CCharacter*> targets;
	const std::vector<CCharacter*> all = SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_xPos, in_yPos, in_Range);
	for (std::vector<CCharacter*>::const_iterator it = all.begin(); it != all.end(); ++it)
	{
		if (*it == in_cpPC || (*it)->IsTarget(in_cpPC, 0) == 0)
			continue;
		if ((*it)->GetType() == SKILL_TYPE ? static_cast<CSkill*>(*it)->GetSKID() == SKID_WZ_ICEWALL : (*it)->IsActor())
			targets.push_back(*it);
	}
	return targets;
}

double SJLevelFactor(CPC* in_cpPC, int in_Least)
{
	int level = 0;
	in_cpPC->GetParameterValue(VAR_CLEVEL, level);
	return (level < in_Least ? in_Least : level) / 100.0;
}

void SJNotify(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	RLNotify(in_cpPC, in_cpTarget, in_Data);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
}
}  // namespace

namespace
{
// 0x45b902, 0x462d52: blinds
struct SJ_FULLMOONKICK_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SJ_FULLMOONKICK_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) == 0 || in_cpTarget == m_cpPC)  // 0x45b902 (virtual table 0x827d10): Land Protector isn't asked
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_BlindTime, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_FULLMOONKICK;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				static_cast<CActor*>(m_cpPC)->SetHandicapState(HEALTH_BLIND, target, in_BlindTime, m_cpPC->GetAttackedMotionTime() + 100, 0, 0, 0);
		}
	}
};

// 0x461041
struct SJ_NEWMOONKICK_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SJ_NEWMOONKICK_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpPC == in_cpTarget || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_NEWMOONKICK;
		msg.actionType = ACTION_SPLASH;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
	}
};

// 0x461041, 0x462bfe
struct SJ_FALLINGSTAR_ATK2_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SJ_FALLINGSTAR_ATK2_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpPC == in_cpTarget || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_FALLINGSTAR_ATK2;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Flag = 1;
		msg.m_HitCount = 3;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
	}
};

// 0x451f6d, 0x462e01
struct SJ_PROMINENCEKICK_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SJ_PROMINENCEKICK_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_PROMINENCEKICK;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.Property = (char)m_cpPC->GetEffective(EFST_TK_SEVENWIND, 0);
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			m_cpPC->SkillAttack_Manual(&msg, in_ATKPercent, 100);
		}
	}
};

// 0x451f6d, 0x462e92
struct SJ_SOLARBURST_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SJ_SOLARBURST_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_SOLARBURST;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 3;
		msg.m_Flag = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.Property = (char)m_cpPC->GetEffective(EFST_TK_SEVENWIND, 0);
		const int clevel = max(100, m_cpPC->GetParameterValue64(VAR_CLEVEL));
		const int percent = (int)((in_SKLevel + 9) * 100 * (clevel / 100.0));
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			m_cpPC->SkillAttack_Manual(&msg, percent, 100);
		}
	}
};

// 0x451f6d, 0x462f81: silences
struct SJ_STAREMPEROR_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SJ_STAREMPEROR_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos, int in_Val1, int in_Time) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_STAREMPEROR;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			msg.targetAID = target->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
			if (target->IsActor())
				static_cast<CActor*>(target)->SetHandicapState(HEALTH_SILENCE, target, in_Time, 0, in_Val1, 0, 0);
		}
	}
};

// 0x461098, 0x462c8d: a star on each marked target, and 300 ms later what is around it
struct SJ_FALLINGSTAR_ATK_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit SJ_FALLINGSTAR_ATK_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpTarget) const
	{
		if (m_cpPC != in_cpTarget && in_cpTarget->GetEffective(EFST_FLASHKICK, 0) != 0 && in_cpTarget->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_FALLINGSTAR_ATK;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Flag = 1;
		msg.m_HitCount = 3;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(300, TIME_EVENT_NOTIFY::EVENT_FALLING_STAR,
					m_cpPC->GetAccountID(), msg.targetAID, in_SKLevel);
		}
	}
};
}  // namespace

#define SJ_SKILL(NAME) static SK_SJ_##NAME* cpSK_SJ_##NAME = static_cast<SK_SJ_##NAME*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SJ_##NAME))
#define SJ_NOTIFY(NAME, TARGET) in_cpPC->NotifyUseSkill(SKID_SJ_##NAME, TARGET->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true)

// 0x461c67 Light of the Moon, 0x461d42 of the Stars, 0x461e1d of the Sun: VAL2 for VAL1
#define SJ_LIGHT(NAME, EFST) \
CActor::SKILL_RETURN CPCFriendClass::SJ_##NAME(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data) \
{ \
	SJ_SKILL(NAME); \
	SJ_NOTIFY(NAME, in_cpPC); \
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost); \
	in_cpPC->SetEffective(EFST, cpSK_SJ_##NAME->GetVAL1(in_Data.skLevel), cpSK_SJ_##NAME->GetVAL2(in_Data.skLevel), 0, 0, 0); \
	return CActor::SKILL_RETURN_SUCCESS; \
}
// OFFSET: 0x00461C67
// FUNCTION: fn_02819
// OFFSET: 0x00461D42
// FUNCTION: fn_02820
// OFFSET: 0x00461E1D
// FUNCTION: fn_02821
SJ_LIGHT(LIGHTOFMOON, 1035)
SJ_LIGHT(LIGHTOFSTAR, 1037)
SJ_LIGHT(LIGHTOFSUN, 1036)

// 0x461ef8, 0x46290a, 0x462a06, 0x462b02: the four stances, on or off
#define SJ_STANCE(NAME, EFST) \
CActor::SKILL_RETURN CPCFriendClass::SJ_##NAME(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data) \
{ \
	SJ_SKILL(NAME); \
	SJ_NOTIFY(NAME, in_cpPC); \
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost); \
	if (in_cpPC->GetEffective(EFST, 0) != 0) \
		in_cpPC->ResetEffective(EFST, 0); \
	else \
		in_cpPC->SetEffective(EFST, 9999, cpSK_SJ_##NAME->GetVAL1(in_Data.skLevel), 0, 0, 0); \
	return CActor::SKILL_RETURN_SUCCESS; \
}
// OFFSET: 0x00461EF8
// FUNCTION: fn_02822
// OFFSET: 0x0046290A
// FUNCTION: fn_02828
// OFFSET: 0x00462A06
// FUNCTION: fn_02829
// OFFSET: 0x00462B02
// FUNCTION: fn_02830
SJ_STANCE(LUNARSTANCE, 1038)
SJ_STANCE(STARSTANCE, 1043)
SJ_STANCE(SUNSTANCE, 1040)
SJ_STANCE(UNIVERSESTANCE, 1039)

// 0x46192d: blinds; ends the new moon
// OFFSET: 0x0046192D
// FUNCTION: fn_02817
CActor::SKILL_RETURN CPCFriendClass::SJ_FULLMOONKICK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(FULLMOONKICK);
	SJ_NOTIFY(FULLMOONKICK, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const double clevel = max(100.0, (double)in_cpPC->m_characterInfo.clevel);
	const int percent = (int)((in_Data.skLevel * 100.0 + cpSK_SJ_FULLMOONKICK->GetATKPercent(in_Data.skLevel)) * (clevel / 100.0));
	SJ_FULLMOONKICK_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos,
		cpSK_SJ_FULLMOONKICK->GetVAL1(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel, percent, cpSK_SJ_FULLMOONKICK->GetVAL2(in_Data.skLevel), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos);
	in_cpPC->ResetEffective(EFST_NEWMOON, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x461ff4: the new moon hides the player for 15 seconds, or shows again
// OFFSET: 0x00461FF4
// FUNCTION: fn_02823
CActor::SKILL_RETURN CPCFriendClass::SJ_NEWMOONKICK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(NEWMOONKICK);
	SJ_NOTIFY(NEWMOONKICK, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SJ_NEWMOONKICK_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos,
		cpSK_SJ_NEWMOONKICK->GetVAL1(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel, cpSK_SJ_NEWMOONKICK->GetATKPercent(in_Data.skLevel), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos);
	if (in_cpPC->GetEffective(EFST_NEWMOON, 0) != 0)
		in_cpPC->ResetEffective(EFST_NEWMOON, 0);
	else
		in_cpPC->SetEffective(EFST_NEWMOON, 15000, 9, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4617c6: marks up to five targets for the falling stars
// OFFSET: 0x004617C6
// FUNCTION: fn_02816
CActor::SKILL_RETURN CPCFriendClass::SJ_FLASHKICK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(FLASHKICK);
	SJ_NOTIFY(FLASHKICK, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SJ_FLASHKICK;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	if (static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, 100, 100, false) != 0 && in_cpPC->GetEffectTargetCount(EFST_FLASHKICK) < 5)
	{
		in_cpTarget->SetEffective(EFST_FLASHKICK, cpSK_SJ_FLASHKICK->GetVAL1(in_Data.skLevel), in_cpPC->GetAccountID(), 0, 0, 0);
		in_cpPC->InsertAddEffectTarget(EFST_FLASHKICK, in_cpTarget->GetAccountID());
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x461531
// OFFSET: 0x00461531
// FUNCTION: fn_02813
CActor::SKILL_RETURN CPCFriendClass::SJ_FALLINGSTAR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(FALLINGSTAR);
	SJ_NOTIFY(FALLINGSTAR, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_FALLINGSTAR, cpSK_SJ_FALLINGSTAR->GetVAL1(in_Data.skLevel), cpSK_SJ_FALLINGSTAR->GetVAL2(in_Data.skLevel),
		in_Data.skLevel, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4616da
// OFFSET: 0x004616DA
// FUNCTION: fn_02815
CActor::SKILL_RETURN CPCFriendClass::SJ_FALLINGSTAR_ATK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_NOTIFY(FALLINGSTAR_ATK, in_cpPC);
	SJ_FALLINGSTAR_ATK_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, 2), op);
	const double factor = in_cpPC->GetParameterValue64(VAR_CLEVEL) / 100.0;
	const int damageRate = (int)((in_Data.skLevel + 1) * 100 * factor);
	op.SkillAttack(in_Data.skLevel, damageRate, in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x46160e
// OFFSET: 0x0046160E
// FUNCTION: fn_02814
CActor::SKILL_RETURN CPCFriendClass::SJ_FALLINGSTAR_ATK2(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	const int xPos = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	const int yPos = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	SJ_FALLINGSTAR_ATK2_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), xPos, yPos, 1), op);
	const double factor = in_cpPC->GetParameterValue64(VAR_CLEVEL) / 100.0;
	op.SkillAttack(in_Data.skLevel, (int)((in_Data.skLevel + 1) * 100 * factor), xPos, yPos);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x462414: ATK percent on the target, VAL2 percent around it; the way to the solar burst
// OFFSET: 0x00462414
// FUNCTION: fn_02825
CActor::SKILL_RETURN CPCFriendClass::SJ_PROMINENCEKICK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(PROMINENCEKICK);
	SJ_NOTIFY(PROMINENCEKICK, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;  // the source stays empty
	msg.SKID = SKID_SJ_PROMINENCEKICK;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.Property = (char)in_cpPC->GetEffective(EFST_TK_SEVENWIND, 0);
	const int percent = cpSK_SJ_PROMINENCEKICK->GetATKPercent(in_Data.skLevel);
	in_cpPC->SkillAttack_Manual(&msg, percent, 100);
	{
		SJ_PROMINENCEKICK_Operation op(in_cpPC);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpTarget->GetMapRes(), in_cpTarget->GetParameterValue64(VAR_CURXPOS),
			in_cpTarget->GetParameterValue64(VAR_CURYPOS), cpSK_SJ_PROMINENCEKICK->GetVAL1(in_Data.skLevel)), op);
		op.SkillAttack(in_Data.skLevel, cpSK_SJ_PROMINENCEKICK->GetVAL2(in_Data.skLevel), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos);
	}
	bool isCombo = false;
	if (0 < in_cpPC->m_pcSkill.GetSkillLevel(SKID_SJ_SOLARBURST, 0))
		isCombo = true;
	in_cpPC->SetComboAttackPostDelay(1000, isCombo, 10, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x462613
// OFFSET: 0x00462613
// FUNCTION: fn_02826
CActor::SKILL_RETURN CPCFriendClass::SJ_SOLARBURST(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(SOLARBURST);
	SJ_NOTIFY(SOLARBURST, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ResetEffective(EFST_COMBOATTACK, 0);
	SJ_SOLARBURST_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos,
		cpSK_SJ_SOLARBURST->GetVAL1(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel, in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x46275a: VAL3 is the state's first value; with the book of dimension open the player gets a shield
// OFFSET: 0x0046275A
// FUNCTION: fn_02827
CActor::SKILL_RETURN CPCFriendClass::SJ_STAREMPEROR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(STAREMPEROR);
	SJ_NOTIFY(STAREMPEROR, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SJ_STAREMPEROR_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos,
		cpSK_SJ_STAREMPEROR->GetVAL1(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel, cpSK_SJ_STAREMPEROR->GetATKPercent(in_Data.skLevel), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos,
		cpSK_SJ_STAREMPEROR->GetVAL3(in_Data.skLevel), cpSK_SJ_STAREMPEROR->GetVAL2(in_Data.skLevel));
	if (in_cpPC->GetEffective(EFST_DIMENSION, 0) > 0)
		in_cpPC->SetEffective(EFST_DIMENSION2, cpSK_SJ_STAREMPEROR->GetVAL4(in_Data.skLevel), in_cpPC->GetMaxSP(), in_cpPC->GetMaxSP(), 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4621e2
// OFFSET: 0x004621E2
// FUNCTION: fn_02824
CActor::SKILL_RETURN CPCFriendClass::SJ_NOVAEXPLOSING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (in_cpPC->GetMapRes() == NULL)
		return CActor::SKILL_RETURN_FAIL;
	SJ_SKILL(NOVAEXPLOSING);
	SJ_NOTIFY(NOVAEXPLOSING, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const int attack = in_cpPC->GetNormalAttackPower(in_cpTarget, 1, SKID_SJ_NOVAEXPLOSING, (unsigned short)in_Data.skLevel, 0, 0);
	int damage = cpSK_SJ_NOVAEXPLOSING->GetATKPercent(in_Data.skLevel) * attack / 100;
	const int hp = (int)(in_cpPC->GetParameterValue64(VAR_MAXHP) / (6 - in_Data.skLevel));
	damage += 2 * in_Data.skLevel * (int)in_cpPC->GetParameterValue64(VAR_MAXSP);
	damage += hp;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SJ_NOVAEXPLOSING;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->GetParameterValue64(VAR_CURXPOS);
	msg.m_Cell2 = (short)in_cpPC->GetParameterValue64(VAR_CURYPOS);
	msg.msgtype = 1;
	msg.par1 = damage;
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, 100, 100, false);
	if (in_cpPC->GetEffective(EFST_DIMENSION, 0) > 0)
		in_cpPC->SetEffective(EFST_DIMENSION1, cpSK_SJ_NOVAEXPLOSING->GetVAL1(in_Data.skLevel), 1,
			g_skillTypeInfoMgr.GetSkillSinglePostDelay(SKID_SJ_NOVAEXPLOSING, in_Data.skLevel), 0, 0);
	in_cpPC->SetEffective(EFST_NOVAEXPLOSING, cpSK_SJ_NOVAEXPLOSING->GetVAL2(in_Data.skLevel), 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x461ae9: a player's own strength and burden weigh it down; again to let it go
// OFFSET: 0x00461AE9
// FUNCTION: fn_02818
CActor::SKILL_RETURN CPCFriendClass::SJ_GRAVITYCONTROL(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (in_cpTarget->GetType() != PC_TYPE)
		return CActor::SKILL_RETURN_FAIL;
	SJ_SKILL(GRAVITYCONTROL);
	SJ_NOTIFY(GRAVITYCONTROL, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	if (in_cpTarget->GetEffective(EFST_GRAVITYCONTROL, 0) != 0)
	{
		in_cpTarget->ResetEffective(EFST_GRAVITYCONTROL, 1);
	}
	else
	{
		int damage = in_cpPC->GetNormalAttackPower(in_cpTarget, 1, 0, 0, 0, 0);
		damage += static_cast<CPC*>(in_cpTarget)->m_pcitemInventoryMgr.GetBodyItemWeight() / 10;
		damage -= static_cast<CActor*>(in_cpPC)->GetModifiedTargetTotalDEF(in_cpTarget);
		const int percent = CActorFormula_CommonSupport(in_cpPC).GetFinalDamageATKPercent_AfterApplyTargetMDEF(in_cpTarget, 251);
		const double factor = percent / 100.0;
		if (damage < 0)
			damage = 0;
		in_cpTarget->SetEffective(EFST_GRAVITYCONTROL, cpSK_SJ_GRAVITYCONTROL->GetVAL1(in_Data.skLevel), 1, (int)(factor * damage), 0, 0);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x461383
// OFFSET: 0x00461383
// FUNCTION: fn_02811
CActor::SKILL_RETURN CPCFriendClass::SJ_BOOKOFDIMENSION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(BOOKOFDIMENSION);
	SJ_NOTIFY(BOOKOFDIMENSION, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_DIMENSION, cpSK_SJ_BOOKOFDIMENSION->GetVAL1(in_Data.skLevel), 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4610de
// OFFSET: 0x004610DE
// FUNCTION: fn_02809
CActor::SKILL_RETURN CPCFriendClass::SJ_BOOKOFCREATINGSTAR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(BOOKOFCREATINGSTAR);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyGroundSkillUsing(SKID_SJ_BOOKOFCREATINGSTAR, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill3(0x109, in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos, group,
		cpSK_SJ_BOOKOFCREATINGSTAR->GetVAL1(in_Data.skLevel), in_cpPC->GetAccountID(),
		timeGetTime() + cpSK_SJ_BOOKOFCREATINGSTAR->GetVAL2(in_Data.skLevel), (short)in_Data.skLevel, SKID_SJ_BOOKOFCREATINGSTAR, 1, 0, 0);
	if (skill != NULL)
	{
		skill->SetInstantVar(CInstantVar::SJ_CREATINGSTAR_TIME, timeGetTime());  // 0x4611e2: the object's own clock
		return CActor::SKILL_RETURN_SUCCESS;
	}
	return CActor::SKILL_RETURN_FAIL;
}

// 0x461239
// OFFSET: 0x00461239
// FUNCTION: fn_02810
void CPCFriendClass::SJ_BOOKOFCREATINGSTAR_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, int in_Level, unsigned long in_SkillAID,
	int in_xPos, int in_yPos)
{
	SJ_SKILL(BOOKOFCREATINGSTAR);
	if (in_cpPC == in_cpTarget || in_cpTarget->IsTarget(in_cpPC, 0) == 0 || IsOn_SA_LANDPROTECTOR(in_cpTarget))
		return;
	if (in_cpTarget->GetEffective(EFST_CREATINGSTAR, 0) == 0)
		in_cpTarget->SetEffective(EFST_CREATINGSTAR, 9999, 90, 0, 0, 0);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SJ_BOOKOFCREATINGSTAR;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = (short)in_Level;
	msg.skLevel = (short)in_Level;
	msg.actionType = ACTION_SPLASH;
	msg.m_HitCount = 1;
	msg.srcAID = in_SkillAID;
	msg.m_Cell1 = (short)in_xPos;
	msg.m_Cell2 = (short)in_yPos;
	msg.Property = (char)in_cpPC->GetEffective(EFST_TK_SEVENWIND, 0);
	const int percent = cpSK_SJ_BOOKOFCREATINGSTAR->GetATKPercent(in_Level);
	in_cpPC->SkillAttack_Manual(&msg, percent, 100);
}

// 0x46144d: level 1 forgets the felt places' names, 2 their monsters, 3 both
// OFFSET: 0x0046144D
// FUNCTION: fn_02812
CActor::SKILL_RETURN CPCFriendClass::SJ_DOCUMENT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SJ_SKILL(DOCUMENT);
	SJ_NOTIFY(DOCUMENT, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	if (in_Data.skLevel == 1 || in_Data.skLevel == 3)
		in_cpPC->m_pcSkill.UpdateStarPlace((char*)"", 300);
	if (in_Data.skLevel == 2 || in_Data.skLevel == 3)
		in_cpPC->m_pcSkill.UpdateStarPlace((char*)"", 400);
	return CActor::SKILL_RETURN_SUCCESS;
}
#undef SJ_STANCE
#undef SJ_LIGHT
#undef SJ_NOTIFY
#undef SJ_SKILL
