// ASB7 only: the Soul Reaper's skills (2596-2612). Read from the ASB7 exe, 0x45f85c-0x461040; the operations have
// Gravity's names. Included at the end of PCThirdJob.cpp, after PCStarEmperorAsb7.inc.

namespace
{
enum
{
	EFFECT_SOULSHADOW = 0x420,
	EFFECT_SOULFAIRY = 0x421,
	EFFECT_SOULFALCON = 0x422,
	EFFECT_SOULGOLEM = 0x423,
	EFFECT_SOULUNITY = 0x41f,
	EFFECT_SPA = 0x426,  // the player may use SP_SWHOO
	EFFECT_SHA = 0x427,
	EFFECT_SP_SHA_SLOW = 0x428,
	EFFECT_SWHOO = 0x43a,
};

// 0x451f6d, 0x460de2
struct SP_CURSEEXPLOSION_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SP_CURSEEXPLOSION_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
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

	// in_PlusPercent more on the cursed
	void SkillAttack(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent, int in_PlusPercent) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SP_CURSEEXPLOSION;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 7;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Flag = 1;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			int percent = in_ATKPercent;
			if (target->IsActor() == true && static_cast<CActor*>(target)->IsHandicapState(HEALTH_CURSE) == true)
				percent = in_ATKPercent + in_PlusPercent;
			msg.targetAID = target->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};

// 0x45b902, 0x460ea3
struct SP_SHA_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SP_SHA_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) == 0 || m_cpPC == in_cpTarget)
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

	// slows monsters; a player hit stuns the reaper itself for a second
	void SkillAttack(int in_SKLevel, int in_SlowTime, int in_ATKPercent) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SP_SHA;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.Property = 0;
		msg.srcAID = m_cpPC->GetAccountID();
		bool isPlayerHit = false;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0 && target->GetType() != PC_TYPE)
				target->SetEffective(EFFECT_SP_SHA_SLOW, in_SlowTime, 1, 0, 0, 0);
			if (target->GetType() == PC_TYPE)
				isPlayerHit = true;
		}
		if (isPlayerHit)
			static_cast<CActor*>(m_cpPC)->SetHandicapState(BODY_STUN, m_cpPC, 1000, 0, 0, 0, 0);
	}
};

// 0x45f89b, 0x460fa5: monsters only
struct SP_SWHOO_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit SP_SWHOO_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->GetType() == PC_TYPE || in_cpTarget->IsTarget(m_cpPC, 0) == 0 || m_cpPC == in_cpTarget)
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

	void SkillAttack(int in_SKLevel, int in_ATKPercent) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SP_SWHOO;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.Property = 0;
		msg.m_HitCount = 5;
		msg.m_Flag = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
	}
};

// 0x45f85c
struct SP_SOULCURSE_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit SP_SOULCURSE_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget != m_cpPC && in_cpTarget->IsTarget(m_cpPC, 0) != 0 && in_cpTarget->IsActor())
			m_List.push_back(static_cast<CActor*>(in_cpTarget));
	}

	void SetHandicapState(int in_Time) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			static_cast<CActor*>(m_cpPC)->SetHandicapState(HEALTH_CURSE, *iter, in_Time, 0, 0, 0, 0);
	}
};
}  // namespace

#define SP_SKILL(NAME) static SK_SP_##NAME* cpSK_SP_##NAME = static_cast<SK_SP_##NAME*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SP_##NAME))
#define SP_NOTIFY(NAME, TARGET) in_cpPC->NotifyUseSkill(SKID_SP_##NAME, TARGET->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true)

// 0x46027a, 0x460384, 0x46048e, 0x4607b2: the fairy's, falcon's, golem's and shadow's soul
#define SP_SOUL(NAME) \
CActor::SKILL_RETURN CPCFriendClass::SP_##NAME(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data) \
{ \
	SP_SKILL(NAME); \
	SP_NOTIFY(NAME, in_cpTarget); \
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost); \
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_##NAME->GetNeedSoulCount(in_Data.skLevel)); \
	in_cpTarget->SetEffective(EFFECT_##NAME, cpSK_SP_##NAME->GetVAL1(in_Data.skLevel), cpSK_SP_##NAME->GetVAL3(in_Data.skLevel), \
		cpSK_SP_##NAME->GetVAL4(in_Data.skLevel), 0, 0); \
	return CActor::SKILL_RETURN_SUCCESS; \
}
// OFFSET: 0x0046027A
// FUNCTION: fn_02795
// OFFSET: 0x00460384
// FUNCTION: fn_02796
// OFFSET: 0x0046048E
// FUNCTION: fn_02797
// OFFSET: 0x004607B2
// FUNCTION: fn_02800
SP_SOUL(SOULFAIRY)
SP_SOUL(SOULFALCON)
SP_SOUL(SOULGOLEM)
SP_SOUL(SOULSHADOW)

// 0x45f8fd: VAL2 percent more on the cursed
// OFFSET: 0x0045F8FD
// FUNCTION: fn_02788
CActor::SKILL_RETURN CPCFriendClass::SP_CURSEEXPLOSION(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(CURSEEXPLOSION);
	SP_NOTIFY(CURSEEXPLOSION, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SP_CURSEEXPLOSION_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpTarget->GetParameterValue64(VAR_CURXPOS),
		in_cpTarget->GetParameterValue64(VAR_CURYPOS), cpSK_SP_CURSEEXPLOSION->GetVAL1(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel, in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos,
		cpSK_SP_CURSEEXPLOSION->GetATKPercent(in_Data.skLevel), cpSK_SP_CURSEEXPLOSION->GetVAL2(in_Data.skLevel));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45fa64: VAL2 percent of the player's HP for as much of the target's SP
// OFFSET: 0x0045FA64
// FUNCTION: fn_02789
CActor::SKILL_RETURN CPCFriendClass::SP_KAUTE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(KAUTE);
	SP_NOTIFY(KAUTE, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_KAUTE->GetNeedSoulCount(in_Data.skLevel));
	const __int64 percent = cpSK_SP_KAUTE->GetVAL2(in_Data.skLevel);
	const __int64 hp = (__int64)(in_cpPC->GetParameterValue64(VAR_MAXHP) * percent / 100.0);
	in_cpPC->UpdateParameterValue(VAR_HP, -hp);
	const __int64 sp = (__int64)(in_cpTarget->GetParameterValue64(VAR_MAXSP) * percent / 100.0);
	in_cpTarget->UpdateParameterValue(VAR_SP, sp);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45fbaa
// OFFSET: 0x0045FBAA
// FUNCTION: fn_02790
CActor::SKILL_RETURN CPCFriendClass::SP_SHA(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SHA);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SHA->GetNeedSoulCount(in_Data.skLevel));
	if (in_cpTarget->GetType() == PC_TYPE && in_cpTarget->IsSiegeMode() == 1 && in_cpTarget->IsBattleFieldMode() == true
		&& in_cpTarget->IsItPossible(0) == 1)
		return CActor::SKILL_RETURN_SUCCESS;
	SP_NOTIFY(SHA, in_cpTarget);
	SP_SHA_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpTarget->GetParameterValue64(VAR_CURXPOS),
		in_cpTarget->GetParameterValue64(VAR_CURYPOS), cpSK_SP_SHA->GetVAL2(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel, cpSK_SP_SHA->GetVAL3(in_Data.skLevel), cpSK_SP_SHA->GetATKPercent(in_Data.skLevel));
	in_cpPC->SetEffective(EFFECT_SHA, 5000, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x460a93
// OFFSET: 0x00460A93
// FUNCTION: fn_02802
CActor::SKILL_RETURN CPCFriendClass::SP_SPA(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SPA);
	SP_NOTIFY(SPA, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SPA->GetNeedSoulCount(in_Data.skLevel));
	SKILLATTACK_MSG msg;  // the source stays empty
	msg.SKID = SKID_SP_SPA;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	const int percent = (int)(in_cpPC->GetParameterValue64(VAR_CLEVEL) * ((in_Data.skLevel + 2) * 250) / 100.0);
	if (static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, percent, 100, false) != 0)
		in_cpPC->SetEffective(EFFECT_SPA, 5000, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x460c09
// OFFSET: 0x00460C09
// FUNCTION: fn_02803
CActor::SKILL_RETURN CPCFriendClass::SP_SWHOO(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SWHOO);
	in_cpPC->ResetEffective(EFFECT_SPA, 0);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SWHOO->GetNeedSoulCount(in_Data.skLevel));
	SP_NOTIFY(SWHOO, in_cpTarget);
	const int clevel = max(100, in_cpPC->m_characterInfo.clevel);
	const int percent = (int)((in_Data.skLevel * 200.0 + cpSK_SP_SWHOO->GetATKPercent(in_Data.skLevel)) * (clevel / 100.0));
	SP_SWHOO_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpTarget->GetParameterValue64(VAR_CURXPOS),
		in_cpTarget->GetParameterValue64(VAR_CURYPOS), cpSK_SP_SWHOO->GetVAL2(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel, percent);
	in_cpPC->SetEffective(EFFECT_SWHOO, 5000, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45fd71: on or off
// OFFSET: 0x0045FD71
// FUNCTION: fn_02791
CActor::SKILL_RETURN CPCFriendClass::SP_SOULCOLLECT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SOULCOLLECT);
	SP_NOTIFY(SOULCOLLECT, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	if (in_cpPC->GetEffective(EFST_SOULCOLLECT, 0) != 0)
		in_cpPC->ResetEffective(EFST_SOULCOLLECT, 0);
	else
		in_cpPC->SetEffective(EFST_SOULCOLLECT, 9999, cpSK_SP_SOULCOLLECT->GetVAL1(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45fe6d: curses all within VAL1 cells for VAL3
// OFFSET: 0x0045FE6D
// FUNCTION: fn_02792
CActor::SKILL_RETURN CPCFriendClass::SP_SOULCURSE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SOULCURSE);
	SP_NOTIFY(SOULCURSE, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SOULCURSE->GetNeedSoulCount(in_Data.skLevel));
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	SP_SOULCURSE_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), xPos, yPos,
		cpSK_SP_SOULCURSE->GetVAL1(in_Data.skLevel)), op);
	op.SetHandicapState(cpSK_SP_SOULCURSE->GetVAL3(in_Data.skLevel));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45fff7
// OFFSET: 0x0045FFF7
// FUNCTION: fn_02793
CActor::SKILL_RETURN CPCFriendClass::SP_SOULDIVISION(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SOULDIVISION);
	static_cast<CActor*>(in_cpPC)->Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	SP_NOTIFY(SOULDIVISION, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SOULDIVISION->GetNeedSoulCount(in_Data.skLevel));
	in_cpTarget->SetEffective(EFST_SOULDIVISION, cpSK_SP_SOULDIVISION->GetVAL2(in_Data.skLevel), cpSK_SP_SOULDIVISION->GetVAL3(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x460109: the target's soul takes VAL2 percent of its HP along
// OFFSET: 0x00460109
// FUNCTION: fn_02794
CActor::SKILL_RETURN CPCFriendClass::SP_SOULEXPLOSION(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SOULEXPLOSION);
	SP_NOTIFY(SOULEXPLOSION, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SOULEXPLOSION->GetNeedSoulCount(in_Data.skLevel));
	in_cpTarget->ResetEffective(EFFECT_SOULSHADOW, 0);
	in_cpTarget->ResetEffective(EFFECT_SOULGOLEM, 0);
	in_cpTarget->ResetEffective(EFFECT_SOULFAIRY, 0);
	in_cpTarget->ResetEffective(EFFECT_SOULFALCON, 0);
	in_cpTarget->ResetEffective(EFST_SOULLINK, 0);
	const double percent = cpSK_SP_SOULEXPLOSION->GetVAL2(in_Data.skLevel) / 100.0;
	const int damage = (int)(in_cpTarget->GetParameterValue64(VAR_HP) * percent);
	in_cpPC->NotifySkillAction(in_cpPC, in_cpPC, in_cpTarget, damage, 1, (short)in_Data.skLevel, SKID_SP_SOULEXPLOSION);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x460598
// OFFSET: 0x00460598
// FUNCTION: fn_02798
CActor::SKILL_RETURN CPCFriendClass::SP_SOULREAPER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SOULREAPER);
	SP_NOTIFY(SOULREAPER, in_cpPC);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SOULREAPER->GetNeedSoulCount(in_Data.skLevel));
	in_cpPC->SetEffective(EFST_SOULREAPER, cpSK_SP_SOULREAPER->GetVAL2(in_Data.skLevel), cpSK_SP_SOULREAPER->GetVAL3(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x460691: the target's soul turns into VAL1 SP
CActor::SKILL_RETURN CPCFriendClass::SP_SOULREVOLVE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SOULREVOLVE);
	SP_NOTIFY(SOULREVOLVE, in_cpTarget);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpTarget->ResetEffective(EFFECT_SOULSHADOW, 0);
	in_cpTarget->ResetEffective(EFFECT_SOULGOLEM, 0);
	in_cpTarget->ResetEffective(EFFECT_SOULFAIRY, 0);
	in_cpTarget->ResetEffective(EFFECT_SOULFALCON, 0);
	in_cpTarget->ResetEffective(EFST_SOULLINK, 0);
	// DEVIATION: ASB7 (0x460691) uses the target as a player without a check; ours checks its type
	if (in_cpTarget->GetType() == PC_TYPE)
		static_cast<CPC*>(in_cpTarget)->NotifyRecoveryValue(VAR_SP, cpSK_SP_SOULREVOLVE->GetVAL1(in_Data.skLevel), in_cpTarget->GetParameterValue64(VAR_MAXSP));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4608bc: binds the party's players within VAL2 cells
// OFFSET: 0x004608BC
// FUNCTION: fn_02801
CActor::SKILL_RETURN CPCFriendClass::SP_SOULUNITY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SP_SKILL(SOULUNITY);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSouls(cpSK_SP_SOULUNITY->GetNeedSoulCount(in_Data.skLevel));
	static_cast<CActor*>(in_cpPC)->ResetEffectOfTargets(EFFECT_SOULUNITY);
	const int heal = in_Data.skLevel * 150;
	const int range = cpSK_SP_SOULUNITY->GetVAL2(in_Data.skLevel);
	for (std::list<unsigned long>::const_iterator it = in_cpPC->m_groupMember.begin(); it != in_cpPC->m_groupMember.end(); ++it)
	{
		CPC* member = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*it, PC_TYPE));
		if (member == NULL || member->GetAccountID() == in_cpPC->GetAccountID() || in_cpPC->IsMyArea(member, range) == 0)
			continue;
		static_cast<CActor*>(member)->ResetEffectOfTargets(EFFECT_SOULUNITY);
		static_cast<CActor*>(member)->InsertSetEffective(EFFECT_SOULUNITY, 0, cpSK_SP_SOULUNITY->GetVAL3(in_Data.skLevel), heal, range,
			in_cpPC->GetAccountID());
		SP_NOTIFY(SOULUNITY, member);
	}
	static_cast<CActor*>(in_cpPC)->InsertSetEffective(EFFECT_SOULUNITY, 0, cpSK_SP_SOULUNITY->GetVAL3(in_Data.skLevel), heal, range,
		in_cpPC->GetAccountID());
	SP_NOTIFY(SOULUNITY, in_cpPC);
	return CActor::SKILL_RETURN_SUCCESS;
}
#undef SP_SOUL
#undef SP_NOTIFY
#undef SP_SKILL
