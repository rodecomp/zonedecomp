// ASB7 only: the songs, dances and ensembles: no longer performed on the ground, but a state for those around at once. Read
// from the ASB7 exe, 0x454197-0x456b16; the operations have Gravity's names, those of the helpers are ours. Included at the
// end of PCThirdJob.cpp, after PCCommonSkillsAsb7.inc.

#define SONG_SKILL(NAME) static SK_##NAME* cpSK_##NAME = static_cast<SK_##NAME*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_##NAME))

namespace
{
// 0x456552: what the partner pays, a fifth less under Adaptation
void ReducePartnerSP(CPC* in_cpPartner, int in_SKID, int in_SKLevel)
{
	int cost = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID)->GetSPCost(in_SKLevel);
	if (in_cpPartner->GetEffective(EFST_ADAPTATION, 0) != 0)
		cost = (int)(cost * 0.8f);
	in_cpPartner->ReduceSPByUseSkill(cost);
}

inline void SetEncoreSkill(CPC* in_cpPC, int in_SKID, int in_SKLevel)
{
	in_cpPC->m_pcSkill.m_encoreSKID = (unsigned short)in_SKID;
	in_cpPC->m_pcSkill.m_encoreSkLevel = (unsigned short)in_SKLevel;
}

// 0x454197, 0x4565ab
struct BA_APPLEIDUNoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BA_APPLEIDUNoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		SONG_SKILL(BA_APPLEIDUN);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_APPLEIDUN, cpSK_BA_APPLEIDUN->GetVAL1(in_SKLevel), in_SKLevel, cpSK_BA_APPLEIDUN->GetVAL3(in_SKLevel), cpSK_BA_APPLEIDUN->GetVAL4(in_SKLevel), 0);
	}
};

// 0x454197, 0x456674
struct BA_ASSASSINCROSSoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BA_ASSASSINCROSSoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		SONG_SKILL(BA_ASSASSINCROSS);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_ASSASSINCROSS, cpSK_BA_ASSASSINCROSS->GetVAL1(in_SKLevel), cpSK_BA_ASSASSINCROSS->GetVAL3(in_SKLevel), 0, 0, 0);
	}
};

// 0x454197, 0x45672f
struct BA_POEMBRAGIoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BA_POEMBRAGIoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		SONG_SKILL(BA_POEMBRAGI);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_POEMBRAGI, cpSK_BA_POEMBRAGI->GetVAL1(in_SKLevel), in_SKLevel, cpSK_BA_POEMBRAGI->GetVAL3(in_SKLevel), cpSK_BA_POEMBRAGI->GetVAL4(in_SKLevel), 0);
	}
};

// 0x454197, 0x4567f8
struct BA_WHISTLEoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BA_WHISTLEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		SONG_SKILL(BA_WHISTLE);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_WHISTLE, cpSK_BA_WHISTLE->GetVAL1(in_SKLevel), in_SKLevel, cpSK_BA_WHISTLE->GetVAL3(in_SKLevel), cpSK_BA_WHISTLE->GetVAL4(in_SKLevel), 0);
	}
};

// 0x454197, 0x4568c1
struct DC_FORTUNEKISSoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit DC_FORTUNEKISSoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			SONG_SKILL(DC_FORTUNEKISS);
			(*iter)->SetEffective(EFST_FORTUNEKISS, cpSK_DC_FORTUNEKISS->GetVAL1(in_SKLevel), in_SKLevel, cpSK_DC_FORTUNEKISS->GetVAL3(in_SKLevel), cpSK_DC_FORTUNEKISS->GetVAL4(in_SKLevel), 0);
		}
	}
};

// 0x454197, 0x456993
struct DC_HUMMINGoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit DC_HUMMINGoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		SONG_SKILL(DC_HUMMING);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_HUMMING, cpSK_DC_HUMMING->GetVAL1(in_SKLevel), cpSK_DC_HUMMING->GetVAL3(in_SKLevel), 0, 0, 0);
	}
};

// 0x454197, 0x456a4e
struct DC_SERVICEFORYOUoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit DC_SERVICEFORYOUoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		SONG_SKILL(DC_SERVICEFORYOU);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_SERVICEFORYOU, cpSK_DC_SERVICEFORYOU->GetVAL1(in_SKLevel), in_SKLevel, cpSK_DC_SERVICEFORYOU->GetVAL3(in_SKLevel), cpSK_DC_SERVICEFORYOU->GetVAL4(in_SKLevel), 0);
	}
};

// 0x4541ba
struct BA_DISSONANCEoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit BA_DISSONANCEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpPC && in_cpActor->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(static_cast<CCharacter*>(in_cpActor));
	}
	void final(int in_SKLevel, float in_Percent) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_BA_DISSONANCE;
		msg.actionType = ACTION_SKILL;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			m_cpPC->SkillAttack_Manual(&msg, (int)in_Percent, 100);
		}
	}
};

// 0x4541ee
struct BD_DRUMBATTLEFIELDoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_DRUMBATTLEFIELDoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		m_List.push_back(in_cpActor);
	}
	void final(int in_Time, int in_VAL3, int in_VAL4, int in_SKLevel) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_DRUMBATTLEFIELD, in_Time, in_SKLevel, in_VAL3, in_VAL4, 0);
	}
};

// 0x454201
struct BD_ETERNALCHAOSoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_ETERNALCHAOSoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC != in_cpActor && in_cpActor->GetType() == PC_TYPE && in_cpActor->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpActor);
	}
	void final(int in_Time) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_ETERNALCHAOS, in_Time, 1, 0, 0, 0);
	}
};

// 0x454197
struct BD_INTOABYSSoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_INTOABYSSoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_Time) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_INTOABYSS, in_Time, 1, 0, 0, 0);
	}
};

// 0x451dcb
struct BD_LULLABYoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_LULLABYoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02587
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpPC && in_cpActor->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpActor);
	}
	void final(int in_Time, int in_Percent) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			static_cast<CActor*>(m_cpPC)->SetHandicapState(BODY_SLEEP, *iter, in_Percent, 0, in_Time, 0, 0);
	}
};

// 0x4541ee
struct BD_RICHMANKIMoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_RICHMANKIMoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		m_List.push_back(in_cpActor);
	}
	void final(int in_Time, int in_Percent) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_RICHMANKIM, in_Time, in_Percent, 0, 0, 0);
	}
};

// 0x4541ee
struct BD_RINGNIBELUNGENoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_RINGNIBELUNGENoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_Time) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			const int value = rand() % 11 + 1;
			target->SetEffective(EFST_RINGNIBELUNGEN, in_Time, in_SKLevel, value, 0, 0);
		}
	}
};

// 0x45423d
struct BD_ROKISWEILoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_ROKISWEILoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC != in_cpActor && in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	void final(int in_Time) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_ROKISWEIL, in_Time, 1, 0, 0, 0);
	}
};

// 0x4541ee
struct BD_SIEGFRIEDoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit BD_SIEGFRIEDoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		m_List.push_back(in_cpActor);
	}
	void final(int in_Time, int in_VAL3, int in_VAL4, int in_SKLevel) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_SIEGFRIED, in_Time, in_SKLevel, in_VAL3, in_VAL4, 0);
	}
};

// 0x454201
struct DC_DONTFORGETMEoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	explicit DC_DONTFORGETMEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC != in_cpActor && in_cpActor->GetType() == PC_TYPE && in_cpActor->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpActor);
	}
	void final(int in_Time, int in_Speed, int in_ASPD) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			(*iter)->SetEffective(EFST_DONTFORGETME, in_Time, in_ASPD, in_Speed, 0, 0);
	}
};

// 0x454265
struct DC_UGLYDANCEoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CPC*> m_List;
	explicit DC_UGLYDANCEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpPC && in_cpActor->GetType() == PC_TYPE && in_cpActor->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(static_cast<CPC*>(in_cpActor));
	}
	void final(int in_Percent, int in_Rate) const
	{
		for (std::vector<CPC*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CPC* target = *iter;
			if (GetServerRandom(0, 20000) % 100 < in_Rate)
			{
				const int amount = (int)target->GetParameterValue64(VAR_MAXSP) * in_Percent;
				target->UpdateParameterValue(VAR_SP, (int)(amount / -100.0));
			}
		}
	}
};
}  // namespace

// 0x4542a4
// OFFSET: 0x004542A4
// FUNCTION: fn_02626
CActor::SKILL_RETURN CPCFriendClass::BA_APPLEIDUN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BA_APPLEIDUN);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	BA_APPLEIDUNoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BA_APPLEIDUN->GetVAL2(in_Data.skLevel), op, true);
	op.final(in_Data.skLevel);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4543b7
// OFFSET: 0x004543B7
// FUNCTION: fn_02627
CActor::SKILL_RETURN CPCFriendClass::BA_ASSASSINCROSS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BA_ASSASSINCROSS);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	BA_ASSASSINCROSSoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BA_ASSASSINCROSS->GetVAL2(in_Data.skLevel), op, true);
	op.final(in_Data.skLevel);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4544ca
// OFFSET: 0x004544CA
// FUNCTION: fn_02628
CActor::SKILL_RETURN CPCFriendClass::BA_DISSONANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BA_DISSONANCE);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	BA_DISSONANCEoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_BA_DISSONANCE->GetVAL1(in_Data.skLevel)), op);

	float percent = (float)(in_cpPC->m_characterInfo.joblevel / 10.0) * (float)(cpSK_BA_DISSONANCE->GetATKPercent(in_Data.skLevel) + in_Data.skLevel * 10.0);
	op.final(in_Data.skLevel, percent);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4546bf
// OFFSET: 0x004546BF
// FUNCTION: fn_02629
CActor::SKILL_RETURN CPCFriendClass::BA_MUSICALSTRIKE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BA_MUSICALSTRIKE);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeEquipedArrow(cpSK_BA_MUSICALSTRIKE->GetNeedArrowCount(in_Data.skLevel));
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_BA_MUSICALSTRIKE;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 2;
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, cpSK_BA_MUSICALSTRIKE->GetATKPercent(in_Data.skLevel), 100, false);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4547eb
// OFFSET: 0x004547EB
// FUNCTION: fn_02630
CActor::SKILL_RETURN CPCFriendClass::BA_PANGVOICE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BA_PANGVOICE);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	static_cast<CActor*>(in_cpPC)->SetHandicapState(HEALTH_CONFUSION, in_cpTarget, cpSK_BA_PANGVOICE->GetVAL1(in_Data.skLevel), 0, cpSK_BA_PANGVOICE->GetVAL2(in_Data.skLevel), 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4548c1
// OFFSET: 0x004548C1
// FUNCTION: fn_02631
CActor::SKILL_RETURN CPCFriendClass::BA_POEMBRAGI(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BA_POEMBRAGI);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	BA_POEMBRAGIoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BA_POEMBRAGI->GetVAL2(in_Data.skLevel), op, true);
	op.final(in_Data.skLevel);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4549d4
// OFFSET: 0x004549D4
// FUNCTION: fn_02632
CActor::SKILL_RETURN CPCFriendClass::BA_WHISTLE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BA_WHISTLE);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	BA_WHISTLEoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BA_WHISTLE->GetVAL2(in_Data.skLevel), op, true);
	op.final(in_Data.skLevel);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x454ae7
// OFFSET: 0x00454AE7
// FUNCTION: fn_02633
CActor::SKILL_RETURN CPCFriendClass::BD_ADAPTATION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_ADAPTATION);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_ADAPTATION, cpSK_BD_ADAPTATION->GetVAL1(in_Data.skLevel), cpSK_BD_ADAPTATION->GetVAL2(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x454bc1
// OFFSET: 0x00454BC1
// FUNCTION: fn_02634
CActor::SKILL_RETURN CPCFriendClass::BD_DRUMBATTLEFIELD(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_DRUMBATTLEFIELD);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	BD_DRUMBATTLEFIELDoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BD_DRUMBATTLEFIELD->GetVAL2(in_Data.skLevel), op, false);
	op.final(cpSK_BD_DRUMBATTLEFIELD->GetVAL1(in_Data.skLevel), cpSK_BD_DRUMBATTLEFIELD->GetVAL3(in_Data.skLevel), cpSK_BD_DRUMBATTLEFIELD->GetVAL4(in_Data.skLevel), in_Data.skLevel);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_DRUMBATTLEFIELD, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x454dcd
// OFFSET: 0x00454DCD
// FUNCTION: fn_02635
CActor::SKILL_RETURN CPCFriendClass::BD_ETERNALCHAOS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_ETERNALCHAOS);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	BD_ETERNALCHAOSoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_BD_ETERNALCHAOS->GetVAL2(in_Data.skLevel)), op);
	op.final(cpSK_BD_ETERNALCHAOS->GetVAL1(in_Data.skLevel));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_ETERNALCHAOS, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x454fd3
// OFFSET: 0x00454FD3
// FUNCTION: fn_02636
CActor::SKILL_RETURN CPCFriendClass::BD_INTOABYSS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_INTOABYSS);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	BD_INTOABYSSoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BD_INTOABYSS->GetVAL2(in_Data.skLevel), op, false);
	op.final(cpSK_BD_INTOABYSS->GetVAL1(in_Data.skLevel));
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_INTOABYSS, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4551ae: the player's own fatigue names Into the Abyss
// OFFSET: 0x004551AE
// FUNCTION: fn_02637
CActor::SKILL_RETURN CPCFriendClass::BD_LULLABY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_LULLABY);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	BD_LULLABYoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_BD_LULLABY->GetVAL2(in_Data.skLevel)), op);
	op.final(cpSK_BD_LULLABY->GetVAL1(in_Data.skLevel), cpSK_BD_LULLABY->GetVAL3(in_Data.skLevel));
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_INTOABYSS, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4553c7
// OFFSET: 0x004553C7
// FUNCTION: fn_02638
CActor::SKILL_RETURN CPCFriendClass::BD_RICHMANKIM(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_RICHMANKIM);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	BD_RICHMANKIMoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BD_RICHMANKIM->GetVAL3(in_Data.skLevel), op, false);
	op.final(cpSK_BD_RICHMANKIM->GetVAL1(in_Data.skLevel), cpSK_BD_RICHMANKIM->GetVAL2(in_Data.skLevel));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_RICHMANKIM, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4555b8
// OFFSET: 0x004555B8
// FUNCTION: fn_02639
CActor::SKILL_RETURN CPCFriendClass::BD_RINGNIBELUNGEN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_RINGNIBELUNGEN);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	BD_RINGNIBELUNGENoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BD_RINGNIBELUNGEN->GetVAL2(in_Data.skLevel), op, false);
	op.final(in_Data.skLevel, cpSK_BD_RINGNIBELUNGEN->GetVAL1(in_Data.skLevel));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_RINGNIBELUNGEN, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4557ac: every player around; the player's own fatigue names the Drum
// OFFSET: 0x004557AC
// FUNCTION: fn_02640
CActor::SKILL_RETURN CPCFriendClass::BD_ROKISWEIL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_ROKISWEIL);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	BD_ROKISWEILoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_BD_ROKISWEIL->GetVAL2(in_Data.skLevel)), op);
	op.final(cpSK_BD_ROKISWEIL->GetVAL1(in_Data.skLevel));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_DRUMBATTLEFIELD, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4559b2: the player's own fatigue names the Drum
// OFFSET: 0x004559B2
// FUNCTION: fn_02641
CActor::SKILL_RETURN CPCFriendClass::BD_SIEGFRIED(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(BD_SIEGFRIED);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	CPC* partner = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_cpPC->m_pcSkill.m_partnerAID, PC_TYPE));
	if (partner == NULL)
		return CActor::SKILL_RETURN_FAIL;
	ReducePartnerSP(partner, SKID_BD_RICHMANKIM, in_Data.skLevel);
	partner->NotifyUseSkill((unsigned short)in_Data.SKID, partner->GetAccountID(), partner->GetAccountID(), in_Data.skLevel, true);
	partner->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, in_Data.SKID, 0, 0, 0);
	in_cpPC->m_pcSkill.m_partnerAID = 0;
	BD_SIEGFRIEDoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_BD_SIEGFRIED->GetVAL2(in_Data.skLevel), op, false);
	op.final(cpSK_BD_SIEGFRIED->GetVAL1(in_Data.skLevel), cpSK_BD_SIEGFRIED->GetVAL3(in_Data.skLevel), cpSK_BD_SIEGFRIED->GetVAL4(in_Data.skLevel), in_Data.skLevel);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->SetEffective(EFST_ENSEMBLEFATIGUE, 10000, SKID_BD_DRUMBATTLEFIELD, 0, 0, 0);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x455bbe
// OFFSET: 0x00455BBE
// FUNCTION: fn_02642
CActor::SKILL_RETURN CPCFriendClass::CG_SPECIALSINGER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(CG_SPECIALSINGER);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ResetEffective(EFST_ENSEMBLEFATIGUE, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x455c70: slower by the dancer's DEX (ASPD) and AGI (movement)
// OFFSET: 0x00455C70
// FUNCTION: fn_02643
CActor::SKILL_RETURN CPCFriendClass::DC_DONTFORGETME(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(DC_DONTFORGETME);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	DC_DONTFORGETMEoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_DC_DONTFORGETME->GetVAL2(in_Data.skLevel)), op);
	int aspd = cpSK_DC_DONTFORGETME->GetVAL3(in_Data.skLevel);
	aspd += in_cpPC->GetDexValue() / 15 + in_Data.skLevel;
	int speed = cpSK_DC_DONTFORGETME->GetVAL4(in_Data.skLevel);
	const float agi = (float)(in_cpPC->GetAgiValue() / 20);
	speed = (int)(in_Data.skLevel * 0.5f + speed + agi);
	op.final(cpSK_DC_DONTFORGETME->GetVAL1(in_Data.skLevel), speed, aspd);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x455e5a
// OFFSET: 0x00455E5A
// FUNCTION: fn_02644
CActor::SKILL_RETURN CPCFriendClass::DC_FORTUNEKISS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(DC_FORTUNEKISS);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	DC_FORTUNEKISSoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_DC_FORTUNEKISS->GetVAL2(in_Data.skLevel), op, true);
	op.final(in_Data.skLevel);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x455f6d
// OFFSET: 0x00455F6D
// FUNCTION: fn_02645
CActor::SKILL_RETURN CPCFriendClass::DC_HUMMING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(DC_HUMMING);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	DC_HUMMINGoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_DC_HUMMING->GetVAL2(in_Data.skLevel), op, true);
	op.final(in_Data.skLevel);
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x456080
// OFFSET: 0x00456080
// FUNCTION: fn_02646
CActor::SKILL_RETURN CPCFriendClass::DC_SERVICEFORYOU(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(DC_SERVICEFORYOU);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	DC_SERVICEFORYOUoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, cpSK_DC_SERVICEFORYOU->GetVAL2(in_Data.skLevel), op, true);
	op.final(in_Data.skLevel);
	SetEncoreSkill(in_cpPC, SKID_DC_SERVICEFORYOU, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x456197
// OFFSET: 0x00456197
// FUNCTION: fn_02647
CActor::SKILL_RETURN CPCFriendClass::DC_THROWARROW(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(DC_THROWARROW);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeEquipedArrow(cpSK_DC_THROWARROW->GetNeedArrowCount(in_Data.skLevel));
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_DC_THROWARROW;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 2;
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, cpSK_DC_THROWARROW->GetATKPercent(in_Data.skLevel), 100, false);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4562c3: takes a part of the listeners' SP
// OFFSET: 0x004562C3
// FUNCTION: fn_02648
CActor::SKILL_RETURN CPCFriendClass::DC_UGLYDANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(DC_UGLYDANCE);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	DC_UGLYDANCEoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_DC_UGLYDANCE->GetVAL1(in_Data.skLevel)), op);
	op.final(cpSK_DC_UGLYDANCE->GetVAL2(in_Data.skLevel), cpSK_DC_UGLYDANCE->GetVAL3(in_Data.skLevel));
	SetEncoreSkill(in_cpPC, in_Data.SKID, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45647c
// OFFSET: 0x0045647C
// FUNCTION: fn_02649
CActor::SKILL_RETURN CPCFriendClass::DC_WINKCHARM(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	SONG_SKILL(DC_WINKCHARM);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	static_cast<CActor*>(in_cpPC)->SetHandicapState(HEALTH_CONFUSION, in_cpTarget, cpSK_DC_WINKCHARM->GetVAL1(in_Data.skLevel), 0, cpSK_DC_WINKCHARM->GetVAL2(in_Data.skLevel), 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}
#undef SONG_SKILL
