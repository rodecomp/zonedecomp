// ASB7 only (AEGIS_ASB7): the monster skills 739-768 that ASB6 has not. Read from the ASB7 exe, 0x550eab-0x556400; the
// names of the operations are ours. Included in NPCSkillAttack.cpp after NPCSkillAttackAsb6.inc.
#include "Skills/SkillTypeInfoAsb7.h"
#include "SkillOperationAsb7.h"
#include "PACKET_ZC_USESKILL.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"

CCharacter* TopOwnerOfAsb7(CCharacter* in_cpCharacter);  // PC3rd1_Warlock.cpp

// 0x55c96b, name ours: the notice of a skill with damage, with none to show
// OFFSET: 0x0055C96B
// FUNCTION: fn_07270
static void NotifySkillOf(CNPC* in_cpNPC, unsigned short in_SKID, short in_SKLevel, unsigned long in_TargetAID)
{
	int attackMT = 0;
	in_cpNPC->GetParameterValue(VAR_ATTACKMT, attackMT);
	PACKET_ZC_NOTIFY_SKILL2 packet = {};
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = in_SKID;
	packet.AID = in_cpNPC->GetAccountID();
	packet.targetID = in_TargetAID;
	packet.startTime = timeGetTime();
	packet.attackMT = attackMT;
	packet.attackedMT = 0;
	packet.damage = -30000;
	packet.level = in_SKLevel;
	packet.count = 1;
	packet.action = ACTION_SKILL;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpNPC, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

struct Asb7NpcSkills  // CNPC's friend
{
	// 0x54f36a: the nearer the harder
	struct NPC_IGNITIONBREAK_Operation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_xPos;
		int m_yPos;
		int m_SKLevel;
		NPC_IGNITIONBREAK_Operation(CNPC* in_cpNPC, int in_xPos, int in_yPos, int in_SKLevel)
			: m_cpNPC(in_cpNPC), m_xPos(in_xPos), m_yPos(in_yPos), m_SKLevel(in_SKLevel) {}
		// OFFSET: 0x0054F36A
		// FUNCTION: fn_07134
		virtual void operator()(CCharacter* in_cpTarget) const
		{
		static SK_NPC_IGNITIONBREAK* cpSK_NPC_IGNITIONBREAK = static_cast<SK_NPC_IGNITIONBREAK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_IGNITIONBREAK));
			if (m_cpNPC == in_cpTarget || in_cpTarget->IsTarget(m_cpNPC, 0) == 0)
				return;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_IGNITIONBREAK;
			msg.targetAID = in_cpTarget->GetAccountID();
			msg.actionType = ACTION_SPLASH;
			msg.m_SKLevel = (short)m_SKLevel;
			msg.skLevel = (short)m_SKLevel;
			msg.m_Cell1 = (short)m_xPos;
			msg.m_Cell2 = (short)m_yPos;
			msg.Property = (char)cpSK_NPC_IGNITIONBREAK->GetProperty();
			int xPos = 0;
			int yPos = 0;
			in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
			in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
			const int xDistance = abs(m_xPos - xPos);
			const int yDistance = abs(m_yPos - yPos);
			const int percent = cpSK_NPC_IGNITIONBREAK->GetATKPercentAt(xDistance, yDistance, m_SKLevel);
			static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false);
		}
	};

	// 0x54f628, 0x55f3b7: the poisoned ones around the target; ends their poison
	struct NPC_POISON_BUSTER_Operation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		mutable std::vector<CCharacter*> m_List;
		explicit NPC_POISON_BUSTER_Operation(CNPC* in_cpNPC) : m_cpNPC(in_cpNPC) {}
		// OFFSET: 0x0054F628
		// FUNCTION: fn_07138
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || !in_cpTarget->IsActor())
				return;
			int property = PROPERTY_NOTHING;
			CCharacter* cpTarget = in_cpTarget;
			cpTarget->GetParameterValue(VAR_PROPERTY, property);
			if (property % 10 == 5 || (static_cast<CActor*>(in_cpTarget)->GetHealthState() & (HEALTHSTATE_POISON | HEALTHSTATE_HEAVYPOISON)) == 0 || in_cpTarget->IsTarget(m_cpNPC, 0) == 0)
				return;
			m_List.push_back(cpTarget);
		}

		// OFFSET: 0x0055F3B7
		// FUNCTION: fn_07284
		void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
		{
			if (m_List.empty())
				return;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_POISON_BUSTER;
			msg.actionType = ACTION_SPLASH;
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_HitCount = 1;
			msg.m_Cell1 = (short)in_xPos;
			msg.m_Cell2 = (short)in_yPos;
			for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			{
				CCharacter* target = *iter;
				msg.targetAID = target->GetAccountID();
				if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				{
					target->UpdateParameterValue(VAR_RESETHEALTHSTATE, 1);
					target->UpdateParameterValue(VAR_RESETHEALTHSTATE, 0x80);
				}
			}
		}
	};

	// 0x54f914
	struct NPC_WIDEDISPEL_Operation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_SKLevel;
		NPC_WIDEDISPEL_Operation(CNPC* in_cpNPC, int in_SKLevel) : m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel) {}
		// OFFSET: 0x0054F914
		// FUNCTION: fn_07144
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || in_cpTarget->IsTarget(m_cpNPC, 0) == 0 || in_cpTarget->GetType() != PC_TYPE)
				return;
			CPC* pc = static_cast<CPC*>(in_cpTarget);
			if (pc->IsInvincibleTime() == true || pc->GetEffective(EFST_SOULLINK, 0) == 0x11 || CPC::GetCategorySecondJob(pc->m_characterInfo.job) == JT_LINKER)
				return;
			static_cast<CActor*>(pc)->ResetAllEffective(1);
			CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_TIME_HEALTHSTATE, 0, 0, 0, MSGpar::CVar());
			m_cpNPC->NotifyUseSkill(SKID_NPC_WIDEDISPEL, pc->GetAccountID(), m_cpNPC->GetAccountID(), m_SKLevel, true);
		}
	};

	// 0x54fa5c: to the cell beside the monster; another monster only when it is a player's
	struct NPC_WIDELEASH_Operation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		PosInfo m_Pos;
		int m_SKLevel;
		NPC_WIDELEASH_Operation(CNPC* in_cpNPC, const PosInfo& in_Pos, int in_SKLevel) : m_cpNPC(in_cpNPC), m_Pos(in_Pos), m_SKLevel(in_SKLevel) {}
		// OFFSET: 0x0054FA5C
		// FUNCTION: fn_07147
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			PosInfo its;
			in_cpTarget->GetParameterValue(VAR_CURXPOS, its.x);
			in_cpTarget->GetParameterValue(VAR_CURYPOS, its.y);
			const int direction = m_cpNPC->GetDirection(m_Pos, its);
			PosInfo pos;
			m_cpNPC->GetForwardPosition(m_Pos.x, m_Pos.y, direction, 1, pos);
			switch (in_cpTarget->GetType())
			{
			case PC_TYPE:
				CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_MOVE_STOP, pos.x, pos.y, 1, MSGpar::CVar());
				break;
			case NPC_MOB_TYPE:
			case NPC_HO_TYPE:
			case NPC_MERSOL_TYPE:
			case NPC_ELEMENTAL_TYPE:
			case 13:
			{
				CCharacter* owner = TopOwnerOfAsb7(in_cpTarget);
				if (owner == NULL || owner->GetType() != PC_TYPE)
					return;
				static_cast<CNPC*>(in_cpTarget)->MoveStop(pos.x, pos.y, 1, false);
				break;
			}
			default:
				return;
			}
			m_cpNPC->NotifyUseSkill(SKID_NPC_WIDELEASH, in_cpTarget->GetAccountID(), m_cpNPC->GetAccountID(), m_SKLevel, true);
		}
	};

	// 0x54f884: the eight skills 756-763; not on a boss
	struct NPC_WIDEHANDICAP_Operation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDEHANDICAP_Operation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// OFFSET: 0x0054F884
		// FUNCTION: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	struct NPC_WIDEBLEEDING2HandicapOperation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDEBLEEDING2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// FOLDED: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	struct NPC_WIDESILENCE2HandicapOperation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDESILENCE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// FOLDED: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	struct NPC_WIDESTONE2HandicapOperation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDESTONE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// FOLDED: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	struct NPC_WIDESLEEP2HandicapOperation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDESLEEP2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// FOLDED: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	struct NPC_WIDECURSE2HandicapOperation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDECURSE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// FOLDED: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	struct NPC_WIDECONFUSE2HandicapOperation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDECONFUSE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// FOLDED: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	struct NPC_WIDEFREEZE2HandicapOperation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_State;
		int m_SKLevel;
		int m_Percent;
		int m_Time;
		NPC_WIDEFREEZE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
			: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
		// FOLDED: fn_07142
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
		}
	};

	// 0x54f2b1
	struct NPC_HELLJUDGEMENT2_Operation : public SkillStuff::OperationCharacter_BT
	{
		CNPC* m_cpNPC;
		int m_SKLevel;
		int m_ATKPercent;
		int m_HitPercent;
		int m_CursePercent;
		int m_CurseTime;
		__forceinline NPC_HELLJUDGEMENT2_Operation(CNPC* in_cpNPC, int in_SKLevel, int in_ATKPercent, int in_HitPercent, int in_CursePercent, int in_CurseTime)
			: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_ATKPercent(in_ATKPercent), m_HitPercent(in_HitPercent),
			m_CursePercent(in_CursePercent), m_CurseTime(in_CurseTime) {}
		// OFFSET: 0x0054F2B1
		// FUNCTION: fn_07133
		virtual void operator()(CCharacter* in_cpTarget) const
		{
			if (m_cpNPC == in_cpTarget)
				return;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_HELLJUDGEMENT2;
			msg.targetAID = in_cpTarget->GetAccountID();
			msg.srcAID = m_cpNPC->GetAccountID();
			msg.actionType = ACTION_SPLASH;
			msg.skLevel = (short)m_SKLevel;
			msg.m_SKLevel = (short)m_SKLevel;
			msg.m_Cell1 = (short)m_cpNPC->GetParameterValue64(VAR_CURXPOS);
			msg.m_Cell2 = (short)m_cpNPC->GetParameterValue64(VAR_CURYPOS);
			if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, m_HitPercent, false) == 0 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
				return;
			m_cpNPC->SetHandicapState(HEALTH_CURSE, in_cpTarget, m_CursePercent, m_cpNPC->GetParameterValue64(VAR_ATTACKMT), m_CurseTime, 0, 0);
		}
	};
};

// 0x550eab
// OFFSET: 0x00550EAB
// FUNCTION: fn_07172
void CNPC::ACIDBREATH2(int in_SKLevel, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg)
{
	static SK_NPC_ACIDBREATH2* cpSK_NPC_ACIDBREATH2 = static_cast<SK_NPC_ACIDBREATH2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ACIDBREATH2));
	if (cpSK_NPC_ACIDBREATH2 == NULL)
		return;
	int xRange = 0;
	int yRange = 0;
	cpSK_NPC_ACIDBREATH2->GetSplashRange(in_SKLevel, xRange, yRange);
	PosInfo pos;
	pos.isCheckPos = 0;
	pos.x = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	pos.y = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	MSG_TYPE1_TWODWORD skill = { SKID_NPC_ACIDBREATH2, in_SKLevel };
	static_cast<CActor*>(this)->SplashAttack2(cpSK_NPC_ACIDBREATH2->GetATKPercent(in_SKLevel), pos, 0, xRange, yRange, &skill, 1, cpSK_NPC_ACIDBREATH2->GetHitPercent(in_SKLevel), NULL);
}

// 0x550fc4
// OFFSET: 0x00550FC4
// FUNCTION: fn_07173
void CNPC::ALL_STAT_DOWN(int in_SKLevel, CCharacter* in_cpTarget)
{
	if (in_cpTarget == NULL || this == in_cpTarget || in_cpTarget->IsTarget(this, 8) == 0)
		return;
	static SK_NPC_ALL_STAT_DOWN* cpSK_NPC_ALL_STAT_DOWN = static_cast<SK_NPC_ALL_STAT_DOWN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ALL_STAT_DOWN));
	const int value = cpSK_NPC_ALL_STAT_DOWN->GetVAL1(in_SKLevel);
	const int time = cpSK_NPC_ALL_STAT_DOWN->GetVAL2(in_SKLevel);
	in_cpTarget->SetEffective(EFST_ALL_STAT_DOWN, time, value, 0, 0, 0);
	NotifySkillOf(this, SKID_NPC_ALL_STAT_DOWN, in_SKLevel, in_cpTarget->GetAccountID());
	NotifyUseSkill(SKID_NPC_ALL_STAT_DOWN, in_cpTarget->GetAccountID(), GetAccountID(), in_SKLevel, true);
}

// 0x5512d3
// OFFSET: 0x005512D3
// FUNCTION: fn_07176
void CNPC::BLEEDING2(int in_SKLevel, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg)
{
	if (in_cpTarget == NULL)
		return;
	static SK_NPC_BLEEDING2* cpSK_NPC_BLEEDING2 = static_cast<SK_NPC_BLEEDING2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_BLEEDING2));
	if (cpSK_NPC_BLEEDING2 == NULL)
		return;
	if (static_cast<CActor*>(this)->SkillAttack(in_cpMsg, cpSK_NPC_BLEEDING2->GetATKPercent(in_SKLevel), cpSK_NPC_BLEEDING2->GetHitPercent(in_SKLevel), false) == 0
		|| in_cpTarget->IsTarget(this, 8) == 0)
		return;
	SetHandicapState(HEALTH_BLOODING, in_cpTarget, cpSK_NPC_BLEEDING2->GetVAL1(in_SKLevel), 0, cpSK_NPC_BLEEDING2->GetVAL2(in_SKLevel), 0, 0);
}

// 0x5514da: a new cloud ends the old one
// OFFSET: 0x005514DA
// FUNCTION: fn_07178
void CNPC::CLOUD_KILL(int in_SKLevel, short in_xPos, short in_yPos)
{
	static SK_NPC_CLOUD_KILL* cpSK_NPC_CLOUD_KILL = static_cast<SK_NPC_CLOUD_KILL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_CLOUD_KILL));
	const unsigned long old = GetInstantVar(CInstantVar::NPC_CLOUD_KILL_AID);
	CSkill* skill = static_cast<CSkill*>(CCharacterMgr::GetObj()->FindCharacter(old, 3));
	if (skill != NULL && skill->GetCreatorAID() == GetAccountID())
		CCharacterMgr::GetObj()->SendMsg(this, old, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
	NotifyGroundSkillUsing(SKID_NPC_CLOUD_KILL, in_SKLevel, in_xPos, in_yPos, timeGetTime());
	CSkill* cloud = CCharacterMgr::GetObj()->CreateSkill3(0xe0, m_mapRes, in_xPos, in_yPos, CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),
		cpSK_NPC_CLOUD_KILL->GetGNDRange(in_SKLevel), GetAccountID(), cpSK_NPC_CLOUD_KILL->GetVAL2(in_SKLevel) + timeGetTime(), in_SKLevel, SKID_NPC_CLOUD_KILL, 1, 0, 0);
	if (cloud != NULL)
		SetInstantVar(CInstantVar::NPC_CLOUD_KILL_AID, cloud->GetAccountID());
	else
		SetInstantVar(CInstantVar::NPC_CLOUD_KILL_AID, 0);
}

// 0x551673
// OFFSET: 0x00551673
// FUNCTION: fn_07179
void CNPC::CLOUD_KILL_Touch(CCharacter* in_cpTarget, int in_SKLevel, unsigned long in_SkillAID)
{
	static SK_NPC_CLOUD_KILL* cpSK_NPC_CLOUD_KILL = static_cast<SK_NPC_CLOUD_KILL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_CLOUD_KILL));
	if (in_cpTarget->IsTarget(this, 8) == 0 || IsOn_SA_LANDPROTECTOR(in_cpTarget))
		return;
	CCharacter* skill = CCharacterMgr::GetObj()->FindCharacter(in_SkillAID, 3);
	if (skill == NULL)
		return;
	int xPos;
	int yPos;
	skill->GetParameterValue(VAR_CURXPOS, xPos);
	skill->GetParameterValue(VAR_CURYPOS, yPos);
	SKILLATTACK_MSG msg;  // without a source, as in ASB7
	msg.SKID = SKID_NPC_CLOUD_KILL;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_Cell1 = (short)xPos;
	msg.m_Cell2 = (short)yPos;
	msg.actionType = ACTION_SPLASH;
	msg.m_HitCount = 1;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.Property = (char)cpSK_NPC_CLOUD_KILL->GetProperty();
	const int percent = cpSK_NPC_CLOUD_KILL->GetATKPercent(in_SKLevel);
	static_cast<CActor*>(this)->SkillAttack(&msg, percent, 100, false);
	SetHandicapState(HEALTH_POISON, in_cpTarget, 1000, 0, cpSK_NPC_CLOUD_KILL->GetPoisonTime(in_SKLevel), 0, 0);
}

// 0x551906
// OFFSET: 0x00551906
// FUNCTION: fn_07181
void CNPC::DAMAGE_HEAL(int in_SKLevel)
{
	static SK_NPC_DAMAGE_HEAL* cpSK_NPC_DAMAGE_HEAL = static_cast<SK_NPC_DAMAGE_HEAL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_DAMAGE_HEAL));
	int efst;
	if (in_SKLevel == 1)
		efst = EFST_DAMAGE_HEAL1;
	else if (in_SKLevel == 2)
		efst = EFST_DAMAGE_HEAL2;
	else if (in_SKLevel == 3)
		efst = EFST_DAMAGE_HEAL3;
	else
		return;
	SetEffective(efst, cpSK_NPC_DAMAGE_HEAL->GetVAL1(in_SKLevel), 1, 0, 0, 0);
	NotifyUseSkill(SKID_NPC_DAMAGE_HEAL, GetAccountID(), GetAccountID(), in_SKLevel, true);
}

// 0x551f99: heals undead and demons, hurts and blinds players
// OFFSET: 0x00551F99
// FUNCTION: fn_07187
void CNPC::EVILLAND2_Touch(CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg)
{
	static SK_NPC_EVILLAND2* cpSK_NPC_EVILLAND2 = static_cast<SK_NPC_EVILLAND2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_EVILLAND2));
	if (cpSK_NPC_EVILLAND2 == NULL)
		return;
	const int level = in_cpMsg->skLevel;
	const unsigned long skillAID = in_cpMsg->srcAID;
	const __int64 race = in_cpTarget->GetParameterValue64(VAR_RACE);
	if (race == RACETYPE_UNDEAD || race == RACETYPE_DEVIL)
	{
		// the monster's own state 0x6b, not the healed one's: so in ASB7 (0x55204c)
		const __int64 hp = in_cpTarget->GetParameterValue64(VAR_HP);
		if (in_cpTarget->GetParameterValue64(VAR_MAXHP) > hp && GetEffective(EFST_BERSERK, 0) == 0)
		{
			__int64 heal = cpSK_NPC_EVILLAND2->GetVAL3(level);
			in_cpTarget->GetModifiedHealAmount(heal, 0);
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_HEAL_HP, heal, 0, 0, MSGpar::CVar());
			PACKET_ZC_USESKILL packet = {};
			packet.PacketType = 0x9cb;
			packet.SKID = SKID_AL_HEAL;
			packet.targetAID = in_cpTarget->GetAccountID();
			packet.srcAID = skillAID;
			packet.level = heal;
			packet.result = true;
			CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		}
	}
	else if (this != in_cpTarget && in_cpTarget->GetType() == PC_TYPE && in_cpTarget->IsTarget(this, 0) != 0)
	{
		const int damage = cpSK_NPC_EVILLAND2->GetVAL3(level);
		if (damage >= 0)
		{
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = in_cpTarget->GetParameterValue64(VAR_ATTACKMT) + timeGetTime();
			command.sender = GetAccountID();
			command.par1 = damage;
			command.par2 = 1;
			in_cpTarget->InsertCommand(&command);
			if (in_cpTarget->IsTarget(this, 8) != 0)
				SetHandicapState(HEALTH_BLIND, in_cpTarget, cpSK_NPC_EVILLAND2->GetVAL4(level), GetParameterValue64(VAR_ATTACKMT), cpSK_NPC_EVILLAND2->GetVAL5(level), 0, 0);
		}
	}
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, cpSK_NPC_EVILLAND2->GetVAL2(level), SKID_NPC_EVILLAND2, 0, MSGpar::CVar());
}

// 0x552246
// OFFSET: 0x00552246
// FUNCTION: fn_07188
void CNPC::EVILLAND2(int in_SKLevel, int in_xPos, int in_yPos)
{
	static SK_NPC_EVILLAND2* cpSK_NPC_EVILLAND2 = static_cast<SK_NPC_EVILLAND2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_EVILLAND2));
	if (cpSK_NPC_EVILLAND2 == NULL)
		return;
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	const int range = cpSK_NPC_EVILLAND2->GetVAL1(in_SKLevel);
	const int xBegin = in_xPos - range;
	const int xEnd = in_xPos + range;
	const int yBegin = in_yPos - range;
	const int yEnd = in_yPos + range;
	for (int x = xBegin; x <= xEnd; ++x)
	{
		for (int y = yBegin; y <= yEnd; ++y)
			CCharacterMgr::GetObj()->CreateSkill2(group, x, y, GetMapRes(), 0xc7, GetAccountID(), cpSK_NPC_EVILLAND2->GetVAL6(in_SKLevel) + timeGetTime(), in_SKLevel, SKID_NPC_EVILLAND2, 1, 0, 0, -1);
	}
}

// 0x552900
// OFFSET: 0x00552900
// FUNCTION: fn_07193
void CNPC::GRADUAL_GRAVITY(int in_SKLevel, CCharacter* in_cpTarget)
{
	if (in_cpTarget == NULL || this == in_cpTarget || in_cpTarget->IsTarget(this, 8) == 0)
		return;
	static SK_NPC_GRADUAL_GRAVITY* cpSK_NPC_GRADUAL_GRAVITY = static_cast<SK_NPC_GRADUAL_GRAVITY*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_GRADUAL_GRAVITY));
	const int value = cpSK_NPC_GRADUAL_GRAVITY->GetVAL1(in_SKLevel);
	const int time = cpSK_NPC_GRADUAL_GRAVITY->GetVAL2(in_SKLevel) + 500;
	in_cpTarget->SetEffective(EFST_GRADUAL_GRAVITY, time, value, 0, 0, 0);
	NotifyUseSkill(SKID_NPC_GRADUAL_GRAVITY, in_cpTarget->GetAccountID(), GetAccountID(), in_SKLevel, true);
}

// 0x5529ed
// OFFSET: 0x005529ED
// FUNCTION: fn_07194
void CNPC::HALLUCINATIONWALK(int in_SKLevel)
{
	static SK_NPC_HALLUCINATIONWALK* cpSK_NPC_HALLUCINATIONWALK = static_cast<SK_NPC_HALLUCINATIONWALK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_HALLUCINATIONWALK));
	NotifyUseSkill(SKID_NPC_HALLUCINATIONWALK, GetAccountID(), GetAccountID(), in_SKLevel, true);
	SetEffective(EFST_NPC_HALLUCINATIONWALK, cpSK_NPC_HALLUCINATIONWALK->GetVAL3(in_SKLevel), in_SKLevel, cpSK_NPC_HALLUCINATIONWALK->GetVAL1(in_SKLevel),
		cpSK_NPC_HALLUCINATIONWALK->GetVAL2(in_SKLevel), 0);
}

// 0x552d3b
// OFFSET: 0x00552D3B
// FUNCTION: fn_07197
void CNPC::HELLJUDGEMENT2(int in_SKLevel)
{
	static SK_NPC_HELLJUDGEMENT2* cpSK_NPC_HELLJUDGEMENT2 = static_cast<SK_NPC_HELLJUDGEMENT2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_HELLJUDGEMENT2));
	if (cpSK_NPC_HELLJUDGEMENT2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_HELLJUDGEMENT2->GetVAL1(in_SKLevel)),
		Asb7NpcSkills::NPC_HELLJUDGEMENT2_Operation(this, in_SKLevel, cpSK_NPC_HELLJUDGEMENT2->GetATKPercent(in_SKLevel),
		cpSK_NPC_HELLJUDGEMENT2->GetHitPercent(in_SKLevel), cpSK_NPC_HELLJUDGEMENT2->GetVAL2(in_SKLevel), cpSK_NPC_HELLJUDGEMENT2->GetVAL3(in_SKLevel)));
}

// 0x552e7b
// OFFSET: 0x00552E7B
// FUNCTION: fn_07198
void CNPC::ICEBREATH2(int in_SKLevel, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg)
{
	static SK_NPC_ICEBREATH2* cpSK_NPC_ICEBREATH2 = static_cast<SK_NPC_ICEBREATH2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ICEBREATH2));
	if (cpSK_NPC_ICEBREATH2 == NULL)
		return;
	int xRange = 0;
	int yRange = 0;
	cpSK_NPC_ICEBREATH2->GetSplashRange(in_SKLevel, xRange, yRange);
	PosInfo pos;
	pos.isCheckPos = 0;
	pos.x = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	pos.y = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	MSG_TYPE1_TWODWORD skill = { SKID_NPC_ICEBREATH2, in_SKLevel };
	static_cast<CActor*>(this)->SplashAttack2(cpSK_NPC_ICEBREATH2->GetATKPercent(in_SKLevel), pos, 0, xRange, yRange, &skill, 1, cpSK_NPC_ICEBREATH2->GetHitPercent(in_SKLevel), NULL);
}

// 0x55322e
// OFFSET: 0x0055322E
// FUNCTION: fn_07201
void CNPC::IGNITIONBREAK(int in_SKLevel)
{
	int xPos = 0;
	int yPos = 0;
	GetParameterValue(VAR_CURXPOS, xPos);
	GetParameterValue(VAR_CURYPOS, yPos);
	NotifyUseSkill(SKID_NPC_IGNITIONBREAK, GetAccountID(), GetAccountID(), in_SKLevel, true);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), SKID_RK_IGNITIONBREAK, in_SKLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, 5), Asb7NpcSkills::NPC_IGNITIONBREAK_Operation(this, xPos, yPos, in_SKLevel));
}

// 0x5532ea: level 1 to 10 is property 0 to 9
// OFFSET: 0x005532EA
// FUNCTION: fn_07202
void CNPC::IMMUNE_PROPERTY(int in_SKLevel)
{
	static SK_NPC_IMMUNE_PROPERTY* cpSK_NPC_IMMUNE_PROPERTY = static_cast<SK_NPC_IMMUNE_PROPERTY*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_IMMUNE_PROPERTY));
	int efst;
	if (in_SKLevel == 1)
		efst = EFST_IMMUNE_PROPERTY_NOTHING;
	else if (in_SKLevel == 2)
		efst = EFST_IMMUNE_PROPERTY_WATER;
	else if (in_SKLevel == 3)
		efst = EFST_IMMUNE_PROPERTY_GROUND;
	else if (in_SKLevel == 4)
		efst = EFST_IMMUNE_PROPERTY_FIRE;
	else if (in_SKLevel == 5)
		efst = EFST_IMMUNE_PROPERTY_WIND;
	else if (in_SKLevel == 6)
		efst = EFST_IMMUNE_PROPERTY_POISON;
	else if (in_SKLevel == 7)
		efst = EFST_IMMUNE_PROPERTY_SAINT;
	else if (in_SKLevel == 8)
		efst = EFST_IMMUNE_PROPERTY_DARKNESS;
	else if (in_SKLevel == 9)
		efst = EFST_IMMUNE_PROPERTY_TELEKINESIS;
	else if (in_SKLevel == 10)
		efst = EFST_IMMUNE_PROPERTY_UNDEAD;
	else
		return;
	SetEffective(efst, cpSK_NPC_IMMUNE_PROPERTY->GetVAL1(in_SKLevel), 1, 0, 0, 0);
	NotifyUseSkill(SKID_NPC_IMMUNE_PROPERTY, GetAccountID(), GetAccountID(), in_SKLevel, true);
}

// 0x553eed: hits a player and pulls the player beside the monster
// OFFSET: 0x00553EED
// FUNCTION: fn_07213
void CNPC::PHANTOMTHRUST(int in_SKLevel, CCharacter* in_cpTarget)
{
	static SK_NPC_PHANTOMTHRUST* cpSK_NPC_PHANTOMTHRUST = static_cast<SK_NPC_PHANTOMTHRUST*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_PHANTOMTHRUST));
	if (in_cpTarget->GetType() != PC_TYPE)
		return;
	NotifyUseSkill(SKID_NPC_PHANTOMTHRUST, in_cpTarget->GetAccountID(), GetAccountID(), in_SKLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_NPC_PHANTOMTHRUST;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.Property = (char)cpSK_NPC_PHANTOMTHRUST->GetProperty();
	static_cast<CActor*>(this)->SkillAttack(&msg, cpSK_NPC_PHANTOMTHRUST->GetATKPercent(in_SKLevel), 100, false);
	PosInfo mine;
	mine.x = m_pathInfo.m_moveInfo.xPos;
	mine.y = m_pathInfo.m_moveInfo.yPos;
	PosInfo its;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, its.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, its.y);
	const int direction = GetDirection(mine, its);
	PosInfo pos;
	GetForwardPosition(mine.x, mine.y, direction, 1, pos);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_MOVE_STOP, pos.x, pos.y, 1, MSGpar::CVar());
}

// 0x554073
// OFFSET: 0x00554073
// FUNCTION: fn_07214
void CNPC::POISON_BUSTER(int in_SKLevel, CCharacter* in_cpTarget)
{
	static SK_NPC_POISON_BUSTER* cpSK_NPC_POISON_BUSTER = static_cast<SK_NPC_POISON_BUSTER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_POISON_BUSTER));
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	Asb7NpcSkills::NPC_POISON_BUSTER_Operation op(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, xPos, yPos, cpSK_NPC_POISON_BUSTER->GetVAL1(in_SKLevel)), op);
	op.SkillAttack(in_SKLevel, cpSK_NPC_POISON_BUSTER->GetATKPercent(in_SKLevel), xPos, yPos);
}

// 0x555134
// OFFSET: 0x00555134
// FUNCTION: fn_07228
void CNPC::WIDEBLEEDING2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDEBLEEDING2* cpSK_NPC_WIDEBLEEDING2 = static_cast<SK_NPC_WIDEBLEEDING2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDEBLEEDING2));
	if (cpSK_NPC_WIDEBLEEDING2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDEBLEEDING2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDEBLEEDING2HandicapOperation(this, 12, in_SKLevel, cpSK_NPC_WIDEBLEEDING2->GetVAL1(in_SKLevel), cpSK_NPC_WIDEBLEEDING2->GetVAL3(in_SKLevel)));
}

// 0x555320
// OFFSET: 0x00555320
// FUNCTION: fn_07230
void CNPC::WIDECONFUSE2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDECONFUSE2* cpSK_NPC_WIDECONFUSE2 = static_cast<SK_NPC_WIDECONFUSE2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDECONFUSE2));
	if (cpSK_NPC_WIDECONFUSE2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDECONFUSE2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDECONFUSE2HandicapOperation(this, 9, in_SKLevel, cpSK_NPC_WIDECONFUSE2->GetVAL1(in_SKLevel), cpSK_NPC_WIDECONFUSE2->GetVAL3(in_SKLevel)));
}

// 0x555449
// OFFSET: 0x00555449
// FUNCTION: fn_07231
void CNPC::WIDECURSE2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDECURSE2* cpSK_NPC_WIDECURSE2 = static_cast<SK_NPC_WIDECURSE2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDECURSE2));
	if (cpSK_NPC_WIDECURSE2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDECURSE2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDECURSE2HandicapOperation(this, 7, in_SKLevel, cpSK_NPC_WIDECURSE2->GetVAL1(in_SKLevel), cpSK_NPC_WIDECURSE2->GetVAL3(in_SKLevel)));
}

// 0x55567b
// OFFSET: 0x0055567B
// FUNCTION: fn_07233
void CNPC::WIDEFREEZE2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDEFREEZE2* cpSK_NPC_WIDEFREEZE2 = static_cast<SK_NPC_WIDEFREEZE2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDEFREEZE2));
	if (cpSK_NPC_WIDEFREEZE2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDEFREEZE2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDEFREEZE2HandicapOperation(this, 2, in_SKLevel, cpSK_NPC_WIDEFREEZE2->GetVAL1(in_SKLevel), cpSK_NPC_WIDEFREEZE2->GetVAL3(in_SKLevel)));
}

// 0x555a6d
// OFFSET: 0x00555A6D
// FUNCTION: fn_07237
void CNPC::WIDESILENCE2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDESILENCE2* cpSK_NPC_WIDESILENCE2 = static_cast<SK_NPC_WIDESILENCE2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDESILENCE2));
	if (cpSK_NPC_WIDESILENCE2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDESILENCE2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDESILENCE2HandicapOperation(this, 8, in_SKLevel, cpSK_NPC_WIDESILENCE2->GetVAL1(in_SKLevel), cpSK_NPC_WIDESILENCE2->GetVAL3(in_SKLevel)));
}

// 0x555c78
// OFFSET: 0x00555C78
// FUNCTION: fn_07239
void CNPC::WIDESLEEP2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDESLEEP2* cpSK_NPC_WIDESLEEP2 = static_cast<SK_NPC_WIDESLEEP2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDESLEEP2));
	if (cpSK_NPC_WIDESLEEP2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDESLEEP2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDESLEEP2HandicapOperation(this, 4, in_SKLevel, cpSK_NPC_WIDESLEEP2->GetVAL1(in_SKLevel), cpSK_NPC_WIDESLEEP2->GetVAL3(in_SKLevel)));
}

// 0x555da1
// OFFSET: 0x00555DA1
// FUNCTION: fn_07240
void CNPC::WIDESTONE2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDESTONE2* cpSK_NPC_WIDESTONE2 = static_cast<SK_NPC_WIDESTONE2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDESTONE2));
	if (cpSK_NPC_WIDESTONE2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDESTONE2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDESTONE2HandicapOperation(this, 1, in_SKLevel, cpSK_NPC_WIDESTONE2->GetVAL1(in_SKLevel), cpSK_NPC_WIDESTONE2->GetVAL3(in_SKLevel)));
}

// 0x555eca
// OFFSET: 0x00555ECA
// FUNCTION: fn_07241
void CNPC::WIDESTUN2(int in_SKLevel)
{
	if (m_mapRes == NULL)
		return;
	static SK_NPC_WIDESTUN2* cpSK_NPC_WIDESTUN2 = static_cast<SK_NPC_WIDESTUN2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDESTUN2));
	if (cpSK_NPC_WIDESTUN2 == NULL)
		return;
	const int xPos = this->GetParameterValue64(VAR_CURXPOS);
	const int yPos = this->GetParameterValue64(VAR_CURYPOS);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, cpSK_NPC_WIDESTUN2->GetVAL2(in_SKLevel)),
		Asb7NpcSkills::NPC_WIDEHANDICAP_Operation(this, 3, in_SKLevel, cpSK_NPC_WIDESTUN2->GetVAL1(in_SKLevel), cpSK_NPC_WIDESTUN2->GetVAL3(in_SKLevel)));
}

// 0x555572
// OFFSET: 0x00555572
// FUNCTION: fn_07232
void CNPC::WIDEDISPEL(int in_SKLevel, CCharacter* in_cpTarget)
{
	if (m_mapRes == NULL || this == in_cpTarget)
		return;
	static SK_NPC_WIDEDISPEL* cpSK_NPC_WIDEDISPEL = static_cast<SK_NPC_WIDEDISPEL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDEDISPEL));
	const int range = cpSK_NPC_WIDEDISPEL->GetSplashRange(in_SKLevel);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, range), Asb7NpcSkills::NPC_WIDEDISPEL_Operation(this, in_SKLevel));
}

// 0x55592a
// OFFSET: 0x0055592A
// FUNCTION: fn_07236
void CNPC::WIDELEASH(int in_SKLevel, CCharacter* in_cpTarget)
{
	if (m_mapRes == NULL || this == in_cpTarget || in_cpTarget->IsTarget(this, 0) == 0)
		return;
	static SK_NPC_WIDELEASH* cpSK_NPC_WIDELEASH = static_cast<SK_NPC_WIDELEASH*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDELEASH));
	const int range = cpSK_NPC_WIDELEASH->GetVAL1(in_SKLevel);
	PosInfo mine;
	GetParameterValue(VAR_CURXPOS, mine.x);
	GetParameterValue(VAR_CURYPOS, mine.y);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), xPos, yPos, range), Asb7NpcSkills::NPC_WIDELEASH_Operation(this, mine, in_SKLevel));
}

// 0x5563d0, name ours: Electric Walk and Fire Walk; CNPCUpdater::ProcessMove leaves the cells
// OFFSET: 0x005563D0
// FUNCTION: fn_07246
void CNPC::PropertyWalk(int in_SKID, int in_SKLevel)
{
	NotifyUseSkill(in_SKID, GetAccountID(), GetAccountID(), in_SKLevel, true);
	if (SetEffective(EFST_NPC_PROPERTYWALK, 30000, in_SKID, in_SKLevel, 0, 0))
		SetInstantVar(CInstantVar::NPC_PROPERTYWALK_CNT, 0);
}

// 0x55642e: the next cell of an Electric Walk or a Fire Walk
// OFFSET: 0x0055642E
// FUNCTION: fn_07247
void CNPC::PropertyWalkCell(int in_xPos, int in_yPos)
{
	static SK_NPC_ELECTRICWALK* cpSK_NPC_ELECTRICWALK = static_cast<SK_NPC_ELECTRICWALK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ELECTRICWALK));
	static SK_NPC_FIREWALK* cpSK_NPC_FIREWALK = static_cast<SK_NPC_FIREWALK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_FIREWALK));
	std::vector<CSkill*> skills;
	if (CCharacterMgr::GetObj()->GetSkillList(in_xPos, in_yPos, skills, NULL, m_mapRes) != 0)
		return;
	EFFECTIVE_INFO* walk = GetEffectiveInfo(871);
	const int SKID = walk->val[0];
	SK_NPC_XXXWALK* info = static_cast<SK_NPC_XXXWALK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID));
	const int level = walk->val[1];
	const int most = info->GetVAL2(level);
	int count = GetInstantVar(CInstantVar::NPC_PROPERTYWALK_CNT);
	if (most <= count)
	{
		ResetEffective(EFST_NPC_PROPERTYWALK, 0);
		return;
	}
	std::vector<unsigned long>* cells = &m_electricWalkCells;
	if (SKID != SKID_NPC_ELECTRICWALK)
		cells = &m_fireWalkCells;
	if (cells->size() >= most)
		cells->erase(cells->begin());
	const int time = cpSK_NPC_ELECTRICWALK->GetVAL3(level);  // Fire Walk's too
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_xPos, in_yPos, GetMapRes(), info->GetUnitJob(),
		GetAccountID(), timeGetTime() + time, level, SKID, 1, 0, 0, -1);
	if (skill == NULL)
		return;
	cells->push_back(skill->GetAccountID());
	SetInstantVar(CInstantVar::NPC_PROPERTYWALK_CNT, count + 1);
	if (most <= count + 1)
		ResetEffective(EFST_NPC_PROPERTYWALK, 0);
}

// 0x55668c, name ours
// OFFSET: 0x0055668C
// FUNCTION: fn_07248
void CNPC::PropertyWalk_Touch(CCharacter* in_cpTarget, int in_SKID, short in_SKLevel, int in_xPos, int in_yPos, unsigned long in_SkillAID)
{
	if (CCharacterMgr::GetObj()->FindCharacter(in_SkillAID, 3) == NULL || in_cpTarget->IsTarget(this, 0) == 0)
		return;
	SK_NPC_XXXWALK* info = static_cast<SK_NPC_XXXWALK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID));
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_SKID;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.srcAID = in_SkillAID;
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = in_SKLevel;
	msg.skLevel = in_SKLevel;
	msg.m_Cell1 = (short)in_xPos;
	msg.m_Cell2 = (short)in_yPos;
	static_cast<CActor*>(this)->SkillAttack(&msg, info->GetVAL1(in_SKLevel), 100, false);
	CCharacterMgr::GetObj()->SendMsg(this, in_SkillAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 200, in_SKID, 0, MSGpar::CVar());
}

// 0x553527: pulls the target to the cell beside the monster on the target's side
// OFFSET: 0x00553527
// FUNCTION: fn_07204
void CNPC::LEASH(int in_Level, CCharacter* target)
{
	if (this == target || target->IsTarget(this, 0) == 0)
		return;
	NotifyUseSkill(SKID_NPC_LEASH, target->GetAccountID(), GetAccountID(), in_Level, true);
	PosInfo mine;
	mine.x = m_pathInfo.m_moveInfo.xPos;
	mine.y = m_pathInfo.m_moveInfo.yPos;
	PosInfo its;
	target->GetParameterValue(VAR_CURXPOS, its.x);
	target->GetParameterValue(VAR_CURYPOS, its.y);
	const int direction = GetDirection(mine, its);
	PosInfo pos;
	GetForwardPosition(mine.x, mine.y, direction, 1, pos);
	CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_MOVE_STOP, pos.x, pos.y, 1, MSGpar::CVar());
}

// 0x553e05: the monster and its target change places
// OFFSET: 0x00553E05
// FUNCTION: fn_07212
void CNPC::MOVE_COORDINATE(int in_Level, CCharacter* target)
{
	if (target == NULL || this == target || target->IsTarget(this, 8) == 0)
		return;
	NotifyUseSkill(SKID_NPC_MOVE_COORDINATE, target->GetAccountID(), GetAccountID(), in_Level, true);
	NotifySkillOf(this, SKID_NPC_MOVE_COORDINATE, in_Level, target->GetAccountID());
	PosInfo mine;
	GetParameterValue(VAR_CURXPOS, mine.x);
	GetParameterValue(VAR_CURYPOS, mine.y);
	PosInfo its;
	target->GetParameterValue(VAR_CURXPOS, its.x);
	target->GetParameterValue(VAR_CURYPOS, its.y);
	CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, its.x, its.y, 1, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg(this, target, CM_MOVE_STOP, mine.x, mine.y, 1, MSGpar::CVar());
}
