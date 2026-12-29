// ASB6 only (AEGIS_ASB6_LOGIC): the monster skills 706-738 that the base build has not. Read from the ASB6 exe,
// 0x50558c-0x508c61 and 0x4fd0f1-0x4fd372; the names of the functions and classes are ours. Included in
// NPCSkillAttack.cpp before CNPC::OnGroundSkill.
#include "Skills/SkillTypeInfoAsb6.h"
#include "NPCSkillAttackAsb6.h"

extern bool IsOn_SA_LANDPROTECTOR(CCharacter* in_cpCharacter);


namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_USE_SKILL_ASB6
{
	short PacketType;  // 0x11a
	unsigned short SKID;
	int level;  // packet 0x9cb
	unsigned long targetAID;
	unsigned long srcAID;
	unsigned char result;
};

struct PACKET_ZC_NOTIFY_GROUNDSKILL_ASB6
{
	short PacketType;  // 0x117
	unsigned short SKID;
	unsigned long AID;
	short level;
	short xPos;
	short yPos;
	unsigned long startTime;
};
#pragma pack(pop)

// 0x4fd0f1, 0x4fd136: the nearer to the centre the harder
struct NPC_COMET_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	mutable std::vector<CActor*> m_List;

	explicit NPC_COMET_Operation(CNPC* in_cpNPC)
		: m_cpNPC(in_cpNPC)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpNPC && in_cpActor->IsTarget(m_cpNPC, 0) != 0 && in_cpActor->GetType() != NPC_MOB_TYPE
			&& !IsOn_SA_LANDPROTECTOR(in_cpActor))
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent1, int in_ATKPercent2, int in_ATKPercent3, int in_ATKPercent4) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			SKILLATTACK_MSG msg;  // without a source, as in ASB6
			msg.SKID = SKID_NPC_COMET;
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_Cell1 = (short)in_xPos;
			msg.m_Cell2 = (short)in_yPos;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 20;
			msg.m_Flag = 1;
			msg.Property = -1;
			msg.bSilenceSkill = false;
			int xPos = 0;
			int yPos = 0;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			int percent = in_ATKPercent4;
			if (abs(in_xPos - xPos) <= 3 && abs(in_yPos - yPos) <= 3)
				percent = in_ATKPercent1;
			else if (abs(in_xPos - xPos) <= 5 && abs(in_yPos - yPos) <= 5)
				percent = in_ATKPercent2;
			else if (abs(in_xPos - xPos) <= 7 && abs(in_yPos - yPos) <= 7)
				percent = in_ATKPercent3;
			if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false) != 0)
				m_cpNPC->SetHandicapState(BODY_BURNNING, target, 1000, 0, 0, 0, 0);
		}
	}
};

// 0x505d3c, 0x505d68
struct NPC_PULSESTRIKE2_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	mutable std::vector<CActor*> m_List;

	explicit NPC_PULSESTRIKE2_Operation(CNPC* in_cpNPC)
		: m_cpNPC(in_cpNPC)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpNPC && in_cpActor->IsTarget(m_cpNPC, 0) != 0)
			m_List.push_back(in_cpActor);
	}
	void final(int in_ATKPercent, int in_Property) const
	{
		if (m_List.empty())
			return;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_PULSESTRIKE2;
			msg.srcAID = m_cpNPC->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.m_HitCount = 1;
			msg.m_SKLevel = 1;
			msg.skLevel = 1;
			msg.Property = (char)in_Property;
			msg.msgtype = 1;
			msg.actionType = ACTION_SKILL;
			msg.par1 = m_cpNPC->m_characterInfo.atk1;
			PosInfo targetPos = { 0 };
			PosInfo pos = { 0 };
			PosInfo pushed = { 0 };
			m_cpNPC->GetParameterValue(VAR_CURXPOS, pos.x);
			m_cpNPC->GetParameterValue(VAR_CURYPOS, pos.y);
			target->GetParameterValue(VAR_CURXPOS, targetPos.x);
			target->GetParameterValue(VAR_CURYPOS, targetPos.y);
			m_cpNPC->GetPushedPosition(pos, targetPos, 3, pushed);
			const int& xPos = pushed.x;
			const int& yPos = pushed.y;
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				CCharacterMgr::GetObj()->SendMsg(m_cpNPC, target, CM_KNOCKBACK, xPos, yPos, 1, MSGpar::CVar());
		}
	}
};

// 0x50601a, 0x505ec8
class CTask_NPC_PULSESTRIKE2 : public ActorScheduler::CTask
{
public:
	int m_Property;
	int m_ATKPercent;
	int m_AttackCount;
	int m_IntervalTM;
	int m_Count;

	CTask_NPC_PULSESTRIKE2() : CTask(99, timeGetTime()), m_Count(0)
	{
		static SK_NPC_PULSESTRIKE2* cpSK_NPC_PULSESTRIKE2 = static_cast<SK_NPC_PULSESTRIKE2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_PULSESTRIKE2));
		m_Property = cpSK_NPC_PULSESTRIKE2->GetProperty();
		m_ATKPercent = cpSK_NPC_PULSESTRIKE2->GetATKPercent(1);
		m_AttackCount = cpSK_NPC_PULSESTRIKE2->GetAttackCount();
		m_IntervalTM = cpSK_NPC_PULSESTRIKE2->GetIntervalTM();
		m_Time = timeGetTime() + 200;
	}
	virtual ~CTask_NPC_PULSESTRIKE2() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		CNPC* npc = (CNPC*)in_cpActor;
		NPC_PULSESTRIKE2_Operation op(npc);
		int xPos = 0;
		int yPos = 0;
		npc->GetParameterValue(VAR_CURXPOS, xPos);
		npc->GetParameterValue(VAR_CURYPOS, yPos);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, 5), op);
		npc->NotifyGroundSkillUsing(SKID_NPC_PULSESTRIKE2, 1, (short)xPos, (short)yPos, timeGetTime());
		op.final(m_ATKPercent, m_Property);
		m_Time += m_IntervalTM;
		++m_Count;
		if (m_Count >= m_AttackCount)
			return true;
		return false;
	}
};

// 0x506b1b
struct NPC_WIDEWEB_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;

	explicit NPC_WIDEWEB_Operation(CNPC* in_cpNPC, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpNPC && in_cpActor->GetType() == PC_TYPE)
		{
			m_cpNPC->InsertAddEffectTarget(EFST_WIDEWEB, in_cpActor->GetAccountID());
			in_cpActor->SetEffective(EFST_WIDEWEB, 3000, m_cpNPC->GetAccountID(), 0, 0, 0);
		}
	}
};

// 0x506c11, 0x506c4b: takes in_Percent of the players' HP
struct NPC_WIDESUCK_Operation : public SkillStuff::Operation_BT
{
	CActor* m_cpActor;
	mutable std::vector<CActor*> m_List;

	explicit NPC_WIDESUCK_Operation(CActor* in_cpActor) : m_cpActor(in_cpActor) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpActor != in_cpActor && in_cpActor->GetType() == PC_TYPE && in_cpActor->GetState() != CHARACTER_STATE_DEAD)
			m_List.push_back((CPC*)in_cpActor);
	}
	void final(int in_Percent) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CPC* target = (CPC*)*iter;
			int maxHP = 0;
			target->GetParameterValue(VAR_MAXHP, maxHP);
			target->UpdateParameterValue(VAR_HP, (int)(maxHP * in_Percent / -100.0));
			int hp = 0;
			target->GetParameterValue(VAR_HP, hp);
			if (hp <= 0)
				target->m_pcClientUpdater.OnDead(m_cpActor->GetAccountID());
		}
	}
};

// 0x506cd2
class CTask_NPC_WIDESUCK : public ActorScheduler::CTask
{
public:
	int m_SuckCount;
	int m_SuckPercent;
	int m_ApplyRange;
	int m_Count;

	CTask_NPC_WIDESUCK(int in_SuckCount, int in_SuckPercent, int in_ApplyRange)
		: CTask(108, timeGetTime()), m_SuckCount(in_SuckCount), m_SuckPercent(in_SuckPercent), m_ApplyRange(in_ApplyRange), m_Count(0)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_NPC_WIDESUCK() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		if (m_Count > m_SuckCount)
			return true;
		if (in_cpActor->GetType() != NPC_MOB_TYPE)
			return true;
		++m_Count;
		m_Time += 1000;
		int xPos = 0;
		int yPos = 0;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		{
			PACKET_ZC_NOTIFY_GROUNDSKILL_ASB6 packet;
			packet.PacketType = HEADER_ZC_NOTIFY_GROUNDSKILL;
			packet.SKID = SKID_NPC_WIDESUCK;
			packet.AID = in_cpActor->GetAccountID();
			packet.level = -1;
			packet.xPos = (short)xPos;
			packet.yPos = (short)yPos;
			packet.startTime = timeGetTime();
			in_cpActor->MultiCast((char*)&packet, sizeof(packet));
		}
		NPC_WIDESUCK_Operation op(in_cpActor);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpActor->GetMapRes(), xPos, yPos, m_ApplyRange), op);
		op.final(m_SuckPercent);
		return false;
	}
};

// 0x50717e, 0x5071ac
struct NPC_FIRESTORM_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	mutable std::vector<CActor*> m_List;

	explicit NPC_FIRESTORM_Operation(CNPC* in_cpNPC, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		CCharacter* target = in_cpActor;
		if (target != m_cpNPC && target->IsActor() && target->IsTarget(m_cpNPC, 8) != 0)  // 0x54f272
			m_List.push_back(static_cast<CActor*>(target));
	}
	void final() const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			if (target == NULL)
				continue;
			static SK_NPC_FIRESTORM* cpSK_NPC_FIRESTORM = static_cast<SK_NPC_FIRESTORM*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_FIRESTORM));
			PosInfo pos;
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_FIRESTORM;
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)m_SKLevel;  // ASB6 sets only this level
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 1;
			msg.srcAID = m_cpNPC->GetAccountID();
			msg.m_Cell1 = (short)pos.x;
			msg.m_Cell2 = (short)pos.y;
			msg.Property = 3;
			msg.par1 = m_cpNPC->m_characterInfo.atk2;
			int percent = cpSK_NPC_FIRESTORM->GetATKPercent(m_SKLevel);
			static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false);
			target->SetEffective(EFST_BURNT, 10000, 1, 0, 0, 0);
		}
	}
};

// 0x5073ea, 0x5072bf
class CTask_NPC_FIRESTORM : public ActorScheduler::CTask
{
public:
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_AttackCount;
	int m_ApplyRange;
	int m_ATKPercent;
	int m_Count;

	CTask_NPC_FIRESTORM(CNPC* in_cpNPC, int in_SKLevel, int in_AttackCount, int in_ApplyRange, int in_ATKPercent)
		: CTask(110, timeGetTime()), m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_AttackCount(in_AttackCount),
		  m_ApplyRange(in_ApplyRange), m_ATKPercent(in_ATKPercent), m_Count(0)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_NPC_FIRESTORM() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		++m_Count;
		m_Time += 1000;
		int xPos = 0;
		int yPos = 0;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		NPC_FIRESTORM_Operation op(m_cpNPC, m_SKLevel);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpActor->GetMapRes(), xPos, yPos, m_ApplyRange), op);
		op.final();
		if (m_AttackCount <= m_Count)
			return true;
		return false;
	}
};

// 0x507568: the players near the monsters' reverberation
struct NPC_REVERBERATION_Operation : public SkillStuff::Operation_BT
{
	mutable std::vector<CCharacter*> m_List;
	CNPC* m_cpNPC;

	explicit NPC_REVERBERATION_Operation(CNPC* in_cpNPC) : m_cpNPC(in_cpNPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	int final(int in_SKLevel, unsigned long in_SkillAID, int in_ATKPercent) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_REVERBERATION;
		msg.m_SKLevel = (short)in_SKLevel;  // ASB6 sets only this level
		msg.actionType = ACTION_SPLASH;
		msg.srcAID = in_SkillAID;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			int xPos;
			int yPos;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			msg.targetAID = target->GetAccountID();
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
		return m_List.size();
	}
};

// 0x50782b
struct NPC_LEX_AETERNA_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;

	explicit NPC_LEX_AETERNA_Operation(CNPC* in_cpNPC, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpNPC && in_cpActor->IsActor() && in_cpActor->IsTarget(m_cpNPC, 0) != 0 && 1 != in_cpActor->GetBodyState()
			&& 2 != in_cpActor->GetBodyState())
			CCharacterMgr::GetObj()->SendMsg(m_cpNPC, in_cpActor, CM_SETEFFECTIVE, 0x16, 9999, 1, MSGpar::CVar());
	}
};

// 0x507982
struct NPC_ARROWSTORM_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_AttackCount;
	int m_ATKPercent;
	short m_xPos;
	short m_yPos;

	explicit NPC_ARROWSTORM_Operation(CNPC* in_cpNPC, int in_SKLevel, int in_AttackCount, int in_ATKPercent, int in_xPos, int in_yPos)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_AttackCount(in_AttackCount), m_ATKPercent(in_ATKPercent), m_xPos((short)in_xPos), m_yPos((short)in_yPos)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_ARROWSTORM;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = (short)m_AttackCount;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, 100, false);
	}
};

// 0x507b03
struct NPC_CHEAL_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	PARAMVALUE m_HealAmount;

	explicit NPC_CHEAL_Operation(CNPC* in_cpNPC, PARAMVALUE in_HealAmount)
		: m_cpNPC(in_cpNPC), m_HealAmount(in_HealAmount)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() != NPC_MOB_TYPE || in_cpActor->GetState() == CHARACTER_STATE_DEAD)
			return;
		in_cpActor->ResetEffective(EFST_BITESCAR, 0);  // 0x54f0b9
		CCharacterMgr::GetObj()->SendMsg(m_cpNPC, in_cpActor, CM_HEAL_HP, m_HealAmount, 0, 0, MSGpar::CVar());
		m_cpNPC->NotifyUseSkill(SKID_AB_CHEAL, in_cpActor->GetAccountID(), m_cpNPC->GetAccountID(), (AEGIS_USESKILL_LEVEL)m_HealAmount, true);
	}
};

// 0x507c64
struct NPC_SR_CURSEDCIRCLE_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_LifeTM;
	int m_StonePercent;

	explicit NPC_SR_CURSEDCIRCLE_Operation(CNPC* in_cpNPC, int in_LifeTM, int in_StonePercent)
		: m_cpNPC(in_cpNPC), m_LifeTM(in_LifeTM), m_StonePercent(in_StonePercent)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpNPC || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		if (in_cpActor->GetState() == CHARACTER_STATE_DEAD || in_cpActor->GetEffective(EFST_ONAIR, 0) != 0)  // 0x54f719
			return;
		if (in_cpActor->GetType() == PC_TYPE && ((CPC*)in_cpActor)->IsInvincibleTime() == true)
			return;
		in_cpActor->SetHandicapState(HEALTH_SILENCE, in_cpActor, m_StonePercent, 0, 0, 0, 0);  // the target itself is the source, as in ASB6
		if (in_cpActor->GetEffective(EFST_CURSEDCIRCLE_TARGET, 0) == 0)
		{
			in_cpActor->SetEffective(EFST_CURSEDCIRCLE_TARGET, m_LifeTM, m_cpNPC->GetAccountID(), 0, 0, 0);
			static_cast<CActor*>(m_cpNPC)->InsertAddEffectTarget(EFST_CURSEDCIRCLE_TARGET, in_cpActor->GetAccountID());
		}
	}
};

// 0x507ea9
struct NPC_DRAGONBREATH_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	short m_xPos;
	short m_yPos;
	int m_ApplyRange;
	int m_Property;
	int m_StatePercent;
	int m_ATKPercent;
	int m_SKLevel;

	explicit NPC_DRAGONBREATH_Operation(CNPC* in_cpNPC, int in_xPos, int in_yPos, int in_ApplyRange, int in_Property, int in_StatePercent, int in_ATKPercent, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ApplyRange(in_ApplyRange), m_Property(in_Property), m_StatePercent(in_StatePercent), m_ATKPercent(in_ATKPercent), m_SKLevel(in_SKLevel)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpNPC || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_DRAGONBREATH;
		msg.srcAID = m_cpNPC->GetAccountID();
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		msg.actionType = ACTION_SPLASH;
		msg.Property = (char)m_Property;
		msg.m_Flag = 1;
		int percent = m_ATKPercent;
		if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false) != 1)
			return;
		if (m_Property == 3)
			m_cpNPC->SetHandicapState(BODY_BURNNING, in_cpActor, m_StatePercent, 0, 0, 0, 0);
		else if (m_Property == 1)
			m_cpNPC->SetHandicapState(HANDICAPSTATE_FROSTMISTY, in_cpActor, m_StatePercent, 0, 0, 0, 0);
	}
};

// 0x508075, 0x5080a1: takes the targets along to another place of the map
struct NPC_FATALMENACE_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	mutable std::vector<CActor*> m_List;

	explicit NPC_FATALMENACE_Operation(CNPC* in_cpNPC)
		: m_cpNPC(in_cpNPC)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC != in_cpActor && in_cpActor->IsTarget(m_cpNPC, 8) != 0)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_ATKPercent, int in_WarpPercent) const
	{
		if (m_List.empty())
			return;
		const unsigned long now = timeGetTime();
		CMapRes* mapRes = m_cpNPC->GetMapRes();
		int xPos = 0;
		int yPos = 0;
		m_cpNPC->GetParameterValue(VAR_CURXPOS, xPos);
		m_cpNPC->GetParameterValue(VAR_CURYPOS, yPos);
		int warpX = xPos;
		int warpY = yPos;
		if (mapRes->GetRandomPosExceptWarp(warpX, warpY) == 0)
			return;
		int warpCount = 0;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_FATALMENACE;
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_HitCount = 1;
			msg.actionType = ACTION_SPLASH;
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false) == 0)
				continue;
			if (GetServerRandom(0, 20000) % 1000 > in_WarpPercent)
				continue;
			int x = warpX;
			int y = warpY;
			if (mapRes->GetRandomPosByRange(x, y, 2, 2, 0) == 0)
				continue;
			COMMAND_QUEUE command;
			command.commandID = TELEPORT_IN;
			command.executionTime = now + 500 + warpCount * 50;
			command.sender = m_cpNPC->GetAccountID();
			command.par1 = (unsigned long)mapRes->m_mapName;
			command.par2 = x;
			command.par3 = y;
			command.par4 = 0;
			target->InsertCommand(&command);
			++warpCount;
		}
		if (warpCount > 0)
		{
			COMMAND_QUEUE command;
			command.commandID = TELEPORT_IN;
			command.executionTime = now + 300;
			command.sender = m_cpNPC->GetAccountID();
			command.par1 = (unsigned long)mapRes->m_mapName;
			command.par2 = warpX;
			command.par3 = warpY;
			command.par4 = 0;
			static_cast<CActor*>(m_cpNPC)->InsertCommand(&command);
		}
	}
};

// 0x508382
struct NPC_MAGMA_ERUPTION_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	short m_xPos;
	short m_yPos;
	int m_ATKPercent;
	int m_AttackCount;
	int m_StunPercent;

	explicit NPC_MAGMA_ERUPTION_Operation(CNPC* in_cpNPC, int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent, int in_AttackCount, int in_StunPercent)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ATKPercent(in_ATKPercent), m_AttackCount(in_AttackCount), m_StunPercent(in_StunPercent)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpNPC || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_MAGMA_ERUPTION;
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		msg.targetAID = in_cpActor->GetAccountID();
		int percent = m_ATKPercent;
		if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false) == 1)
			m_cpNPC->SetHandicapState(BODY_STUN, in_cpActor, m_StunPercent, m_cpNPC->GetAttackMotionTime(), 0, 0, 0);
	}
};

// 0x508688
struct NPC_MANDRAGORA_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_SuccessPercent;
	int m_LifeTM;
	int m_EFSTVal3;
	int m_EFSTVal2;

	explicit NPC_MANDRAGORA_Operation(CNPC* in_cpNPC, int in_SKLevel, int in_SuccessPercent, int in_LifeTM, int in_EFSTVal3, int in_EFSTVal2)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_SuccessPercent(in_SuccessPercent), m_LifeTM(in_LifeTM), m_EFSTVal3(in_EFSTVal3), m_EFSTVal2(in_EFSTVal2)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		if (in_cpActor->GetState() == CHARACTER_STATE_DEAD)  // 0x54f5b9
			return;
		int percent = m_SuccessPercent;
		if (GetServerRandom(0, 20000) % 100 < percent)
			in_cpActor->SetEffective(EFST_MANDRAGORA, m_LifeTM, m_SKLevel, m_EFSTVal2, m_EFSTVal3, 0);
	}
};

// 0x50893e
struct NPC_RAYOFGENESIS_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_AttackCount;
	int m_StatePercent;
	short m_xPos;
	short m_yPos;
	int m_ATKPercent;

	explicit NPC_RAYOFGENESIS_Operation(CNPC* in_cpNPC, int in_SKLevel, int in_AttackCount, int in_StatePercent, int in_xPos, int in_yPos, int in_ATKPercent)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_AttackCount(in_AttackCount), m_StatePercent(in_StatePercent), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ATKPercent(in_ATKPercent)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_RAYOFGENESIS;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = (short)m_AttackCount;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, 100, false);
	}
};

// 0x508aba
struct NPC_VENOMIMPRESS_Operation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_LifeTM;
	int m_ReducePercent;
	short m_xPos;
	short m_yPos;
	int m_ATKPercent;

	explicit NPC_VENOMIMPRESS_Operation(CNPC* in_cpNPC, int in_SKLevel, int in_LifeTM, int in_ReducePercent, int in_xPos, int in_yPos, int in_ATKPercent)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_LifeTM(in_LifeTM), m_ReducePercent(in_ReducePercent), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ATKPercent(in_ATKPercent)
	{
	}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		in_cpActor->SetEffective(EFST_VENOMIMPRESS, m_LifeTM, m_ReducePercent, 0, 0, 0);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_VENOMIMPRESS;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = 1;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, 100, false);
	}
};

// 0x4fd007, 0x4fcf6f, 0x4fcd6e: the Warlock's Tetra Vortex cast by a monster: always the four elements in the same order, then
// one of their states at random
class CTask_NPC_TETRAVORTEX : public ActorScheduler::CTask
{
public:
	int m_Count;
	int m_Percent;
	SKILLATTACK_MSG m_Msg;

	CTask_NPC_TETRAVORTEX(const SKILLATTACK_MSG& in_Msg, int in_Percent)
		: CTask(0x2a, timeGetTime()), m_Count(0), m_Percent(in_Percent), m_Msg(in_Msg)
	{
		m_Time = timeGetTime() + 200;
	}
	virtual ~CTask_NPC_TETRAVORTEX() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		CNPC* npc = (CNPC*)in_cpActor;
		CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(m_Msg.targetAID);
		if (target == NULL || npc->GetMapRes() != target->GetMapRes())
			return true;
		if (target->GetType() == PC_TYPE && ((CPC*)target)->IsDeadState())
			return true;
		if (m_Count >= 4)
		{
			CActor* actor = (CActor*)target;
			switch (GetServerRandom(0, 20000) % 4)
			{
			case 0:
				npc->SetHandicapState(BODY_BURNNING, actor, 1000, 0, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_FIRE, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			case 1:
				target->SetEffective(EFST_FROSTMISTY, ESTATE_FROSTMISTY::GetDefaultLifeTM(target), m_Msg.m_SKLevel, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WATER, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			case 2:
				npc->SetHandicapState(HEALTH_BLOODING, actor, 10000, 0, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WIND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			case 3:
				npc->SetHandicapState(BODY_STUN, actor, 1000, 0, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_GROUND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			}
			return true;
		}
		if (m_Count == 0)
		{
			m_Msg.Property = 0;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_FIRE, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		else if (m_Count == 1)
		{
			m_Msg.Property = 2;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WIND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		else if (m_Count == 2)
		{
			m_Msg.Property = 1;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WATER, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		else if (m_Count == 3)
		{
			m_Msg.Property = 3;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_GROUND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		static_cast<CActor*>(npc)->SkillAttack(&m_Msg, m_Percent, 100, false);
		++m_Count;
		m_Time += 200;
		return false;
	}
};

}  // namespace

// 0x4fd492: the Warlock's Earth Strain cast by a monster, a row of 15 cells beside the caster. Both points GetDirection
// gets are the caster's own cell, so the row always goes the same way
// OFFSET: 0x0055EC8E
// FUNCTION: fn_07280
void CNPC::EARTHSTRAIN(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_WL_EARTHSTRAIN* cpSK_WL_EARTHSTRAIN = static_cast<SK_WL_EARTHSTRAIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_EARTHSTRAIN));
	int xPos = npc->m_pathInfo.m_moveInfo.xPos;
	int yPos = npc->m_pathInfo.m_moveInfo.yPos;
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	int direction = cpSK_WL_EARTHSTRAIN->GetDirection(CMyPoint(xPos, yPos), CMyPoint(xPos, yPos));
	if (direction == 0)
	{
		for (int i = -7; i <= 7; ++i)
			CCharacterMgr::GetObj()->CreateSkill2(group, xPos + i, yPos + 1, npc->m_mapRes, 0xcb, npc->m_characterInfo.accountID,
				timeGetTime() + 60000, (short)in_SKLevel, SKID_WL_EARTHSTRAIN, 0, 0, 0, -1);
	}
	else if (direction == 2)
	{
		for (int i = -7; i <= 7; ++i)
			CCharacterMgr::GetObj()->CreateSkill2(group, xPos - 1, yPos + i, npc->m_mapRes, 0xcb, npc->m_characterInfo.accountID,
				timeGetTime() + 60000, (short)in_SKLevel, SKID_WL_EARTHSTRAIN, 2, 0, 0, -1);
	}
	else if (direction == 4)
	{
		for (int i = -7; i <= 7; ++i)
			CCharacterMgr::GetObj()->CreateSkill2(group, xPos + i, yPos - 1, npc->m_mapRes, 0xcb, npc->m_characterInfo.accountID,
				timeGetTime() + 60000, (short)in_SKLevel, SKID_WL_EARTHSTRAIN, 4, 0, 0, -1);
	}
	else if (direction == 6)
	{
		for (int i = -7; i <= 7; ++i)
			CCharacterMgr::GetObj()->CreateSkill2(group, xPos + 1, yPos + i, npc->m_mapRes, 0xcb, npc->m_characterInfo.accountID,
				timeGetTime() + 60000, (short)in_SKLevel, SKID_WL_EARTHSTRAIN, 6, 0, 0, -1);
	}
}

// 0x4fd372
// OFFSET: 0x0055EF61
// FUNCTION: fn_07281
void CNPC::EARTHSTRAIN_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID)
{  CNPC* const npc = this;
	static SK_WL_EARTHSTRAIN* cpSK_WL_EARTHSTRAIN = static_cast<SK_WL_EARTHSTRAIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_EARTHSTRAIN));
	if (target->IsTarget(npc, 0) == 0)
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_WL_EARTHSTRAIN;
	msg.targetAID = target->GetAccountID();
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SPLASH;
	msg.srcAID = in_SkillAID;
	msg.m_Cell1 = (short)npc->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)npc->m_pathInfo.m_moveInfo.yPos;
	msg.m_HitCount = (short)cpSK_WL_EARTHSTRAIN->GetContinueAtkCnt(in_SKLevel);
	msg.m_Flag = 1;
	int percent = (int)((in_SKLevel + 20) * 100 * (npc->m_characterInfo.clevel / 100.0));
	static_cast<CActor*>(npc)->SkillAttack(&msg, percent, 100, false);
	CCharacterMgr::GetObj()->SendMsg(npc, target, CM_SETINVINCIBLE, 1000, SKID_WL_EARTHSTRAIN, 0, MSGpar::CVar());
}

// 0x4fd007
// OFFSET: 0x0055F0BD
// FUNCTION: fn_07282
void CNPC::TETRAVORTEX(int in_SKLevel, CCharacter* target)
{  CNPC* const npc = this;
	int isImmune = 0;
	target->GetParameterValue(VAR_ISMAGICIMMUNE, isImmune);
	if (isImmune != 0)
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_WL_TETRAVORTEX;
	msg.targetAID = target->GetAccountID();
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.actionType = ACTION_SPLASH;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)npc->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)npc->m_pathInfo.m_moveInfo.yPos;
	msg.bSilenceSkill = true;
	int percent = in_SKLevel * 2000 + 500;
	npc->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_NPC_TETRAVORTEX(msg, percent)));
}

// 0x50558c
// OFFSET: 0x00554C6F
// FUNCTION: fn_07225
void CNPC::VENOMFOG(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_VENOMFOG* cpSK_NPC_VENOMFOG = static_cast<SK_NPC_VENOMFOG*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_VENOMFOG));
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	npc->NotifyGroundSkillUsing(SKID_NPC_VENOMFOG, (short)in_SKLevel, (short)npc->m_pathInfo.m_moveInfo.xPos, (short)npc->m_pathInfo.m_moveInfo.yPos, timeGetTime());
	CCharacterMgr::GetObj()->CreateSkill3(0xfd, npc->GetMapRes(), npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos, group, (char)cpSK_NPC_VENOMFOG->GetSplashRange(in_SKLevel),
		npc->GetAccountID(), cpSK_NPC_VENOMFOG->GetLifeTM(in_SKLevel) + timeGetTime(), (short)in_SKLevel, SKID_NPC_VENOMFOG, 1, 0, 0);
}

// 0x505650: the fog heals monsters and poisons the others
// OFFSET: 0x00554DA1
// FUNCTION: fn_07226
void CNPC::VENOMFOG_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID)
{  CNPC* const npc = this;
	if (npc == target)
		return;
	int damage = npc->m_characterInfo.atk1 * in_SKLevel;
	if (target->GetType() == NPC_MOB_TYPE)
	{
		int hp;
		int maxHP;
		target->GetParameterValue(VAR_HP, hp);
		target->GetParameterValue(VAR_MAXHP, maxHP);
		if (hp < maxHP && target->GetEffective(EFST_BERSERK, 0) == 0)
		{
			__int64 heal = damage;
			target->GetModifiedHealAmount(heal);
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_HEAL_HP, heal, 0, 0, MSGpar::CVar());
			PACKET_ZC_USE_SKILL_ASB6 packet;
			packet.PacketType = 0x9cb;  // 0x554e3f
			packet.SKID = SKID_AL_HEAL;
			packet.targetAID = target->GetAccountID();
			packet.srcAID = npc->GetAccountID();
			packet.result = 1;
			if (heal + hp > maxHP)
				packet.level = maxHP - hp;
			else
				packet.level = (int)heal;
			CCharacterMgr::GetObj()->SendMsg(NULL, npc, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		}
	}
	else if (target->IsTarget(npc, 0) != 0)
	{
		damage -= npc->GetModifiedTargetTotalDEF(target);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_VENOMFOG;
		msg.msgtype = 1;
		msg.srcAID = in_SkillAID;
		msg.targetAID = target->GetAccountID();
		msg.actionType = ACTION_SKILL;
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.par1 = damage;
		msg.m_Cell1 = (short)npc->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)npc->m_pathInfo.m_moveInfo.yPos;
		if (static_cast<CActor*>(npc)->SkillAttack(&msg, 100, 100, false) != 0)
		{
			static SK_NPC_VENOMFOG* cpSK_NPC_VENOMFOG = static_cast<SK_NPC_VENOMFOG*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_VENOMFOG));
			npc->SetHandicapState(HEALTH_HEAVYPOISON, target, cpSK_NPC_VENOMFOG->GetPoisonPercent(in_SKLevel), npc->GetAttackMotionTime() + 100, 0, 0, 0);
		}
	}
	CCharacterMgr::GetObj()->SendMsg(npc, target, CM_SETINVINCIBLE, 1000, SKID_NPC_VENOMFOG, 0, MSGpar::CVar());
}

// 0x4fd27b
// OFFSET: 0x005517D6
// FUNCTION: fn_07180
void CNPC::COMET(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_COMET* cpSK_NPC_COMET = static_cast<SK_NPC_COMET*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_COMET));
	NPC_COMET_Operation op(npc);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos, 9), op);
	op.final(in_SKLevel, npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos, cpSK_NPC_COMET->GetATKPercentByStep(in_SKLevel, 1),
		cpSK_NPC_COMET->GetATKPercentByStep(in_SKLevel, 2), cpSK_NPC_COMET->GetATKPercentByStep(in_SKLevel, 3),
		cpSK_NPC_COMET->GetATKPercentByStep(in_SKLevel, 4));
}

// 0x505890
// OFFSET: 0x00552F93
// FUNCTION: fn_07199
void CNPC::ICEMINE(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_ICEMINE* cpSK_NPC_ICEMINE = static_cast<SK_NPC_ICEMINE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ICEMINE));
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	npc->NotifyGroundSkillUsing(SKID_NPC_ICEMINE, (short)in_SKLevel, (short)npc->m_pathInfo.m_moveInfo.xPos, (short)npc->m_pathInfo.m_moveInfo.yPos, timeGetTime());
	CCharacterMgr::GetObj()->CreateSkill3(0xfe, npc->GetMapRes(), npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos, group, (char)cpSK_NPC_ICEMINE->GetSplashRange(in_SKLevel),
		npc->GetAccountID(), cpSK_NPC_ICEMINE->GetLifeTM(in_SKLevel) + timeGetTime(), (short)in_SKLevel, SKID_NPC_ICEMINE, 1, 0, 0);
}

// 0x50595a
// OFFSET: 0x005530C5
// FUNCTION: fn_07200
void CNPC::ICEMINE_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID)
{  CNPC* const npc = this;
	static SK_NPC_ICEMINE* cpSK_NPC_ICEMINE = static_cast<SK_NPC_ICEMINE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ICEMINE));
	if (npc == target)
		return;
	if (target->GetType() == SKILL_TYPE)
		return;
	if (target->IsTarget(npc, 0) == 0)
		return;
	SKILLATTACK_MSG msg;
	msg.msgtype = 1;
	msg.SKID = SKID_NPC_ICEMINE;
	msg.srcAID = in_SkillAID;
	msg.targetAID = target->GetAccountID();
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_Cell1 = (short)npc->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)npc->m_pathInfo.m_moveInfo.yPos;
	msg.par1 = cpSK_NPC_ICEMINE->GetATKRate(in_SKLevel) * npc->m_characterInfo.atk1;
	static_cast<CActor*>(npc)->SkillAttack(&msg, 100, 100, false);
	npc->SetHandicapState(HANDICAPSTATE_ICEEXPLO, target, 1000, 0, cpSK_NPC_ICEMINE->GetLifeTM(in_SKLevel), 0, 0);
	CCharacterMgr::GetObj()->SendMsg(npc, target, CM_SETINVINCIBLE, 3000, SKID_NPC_ICEMINE, 0, MSGpar::CVar());
}

// 0x505a97
// OFFSET: 0x005525EE
// FUNCTION: fn_07191
void CNPC::FLAMECROSS(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_FLAMECROSS* cpSK_NPC_FLAMECROSS = static_cast<SK_NPC_FLAMECROSS*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_FLAMECROSS));
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	npc->NotifyGroundSkillUsing(SKID_NPC_FLAMECROSS, (short)in_SKLevel, (short)npc->m_pathInfo.m_moveInfo.xPos, (short)npc->m_pathInfo.m_moveInfo.yPos, timeGetTime());
	std::vector<SKILL_CELL_POS> cells = cpSK_NPC_FLAMECROSS->GetSkillCells(npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos , 2);
	for (std::vector<SKILL_CELL_POS>::iterator iter = cells.begin(); iter != cells.end(); ++iter)
		CCharacterMgr::GetObj()->CreateSkill2(group, iter->xPos, iter->yPos, npc->GetMapRes(), 0xff, npc->GetAccountID(),
			cpSK_NPC_FLAMECROSS->GetLifeTM(in_SKLevel) + timeGetTime(), (short)in_SKLevel, SKID_NPC_FLAMECROSS, 1, 0, 0, -1);
}

// 0x505ba0: three cells back, away from cell (0, 0) - ASB6 never fills the first position
// OFFSET: 0x00552757
// FUNCTION: fn_07192
void CNPC::FLAMECROSS_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID)
{  CNPC* const npc = this;
	static SK_NPC_FLAMECROSS* cpSK_NPC_FLAMECROSS = static_cast<SK_NPC_FLAMECROSS*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_FLAMECROSS));
	if (npc == target)
		return;
	if (target->IsTarget(npc, 0) != 0)
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_FLAMECROSS;
		msg.srcAID = in_SkillAID;
		msg.targetAID = target->GetAccountID();
		msg.actionType = ACTION_SKILL;
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.par1 = cpSK_NPC_FLAMECROSS->GetATKRate(in_SKLevel) * npc->m_characterInfo.atk1;
		PosInfo targetPos = { 0 };
		PosInfo pos = { 0 };
		PosInfo pushed = { 0 };
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		npc->GetPushedPosition(pos, targetPos, 3, pushed);
		msg.m_Cell1 = (short)pushed.x;
		msg.m_Cell2 = (short)pushed.y;
		if (static_cast<CActor*>(npc)->SkillAttack(&msg, 100, 100, false) != 0)
			CCharacterMgr::GetObj()->SendMsg(npc, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
	}
	CCharacterMgr::GetObj()->SendMsg(npc, target, CM_SETINVINCIBLE, 1000, SKID_NPC_FLAMECROSS, 0, MSGpar::CVar());
}

// 0x5060fd
// OFFSET: 0x00554380
// FUNCTION: fn_07217
void CNPC::PULSESTRIKE2()
{  CNPC* const npc = this;
	npc->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_NPC_PULSESTRIKE2()));
}

// 0x50635c: the blade starts with the message's target; the data's fourth and fifth value count its jumps
// OFFSET: 0x005519E7
// FUNCTION: fn_07182
void CNPC::DANCINGBLADE(unsigned long in_TargetAID, int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_DANCINGBLADE* cpSK_NPC_DANCINGBLADE = static_cast<SK_NPC_DANCINGBLADE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_DANCINGBLADE));
	int jumpCount = cpSK_NPC_DANCINGBLADE->GetData(0x2719, in_SKLevel);
	npc->NotifyGroundSkillUsing(SKID_NPC_DANCINGBLADE, 1, (short)npc->m_pathInfo.m_moveInfo.xPos, (short)npc->m_pathInfo.m_moveInfo.yPos, timeGetTime());
	COMMAND_QUEUE command;
	command.commandID = USE_SKILL_IN;
	command.executionTime = npc->GetAttackMotionTime() + timeGetTime();
	command.sender = npc->GetAccountID();
	command.par1 = SKID_NPC_DANCINGBLADE_ATK;
	command.par2 = in_TargetAID;
	command.par3 = in_SKLevel;
	command.par4 = 1;
	command.par5 = jumpCount;
	static_cast<CActor*>(npc)->InsertCommand(&command);
}

// 0x50616c: the player within 7 cells of the old target who has the fewest HP
// OFFSET: 0x0055C787
// FUNCTION: fn_07269
std::pair<bool, unsigned long> CNPC::NextBladeTarget(CNPC* npc, CCharacter* in_cpTarget)  // 0x55c787: static
{
	CMapRes* mapRes = npc->GetMapRes();
	if (mapRes == NULL)
		return std::pair<bool, unsigned long>(false, 0);
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	int targetX = 0;
	int targetY = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, targetX);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, targetY);
	std::multimap<int, unsigned long> targetList;
	NEIGHBORHOOD_SECTION sections = { 0 };
	mapRes->m_sectionMgr.GetNeighborhoodSections(targetX, targetY, 7, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* target = *iter;
			if (target == NULL)
				continue;
			if (target->GetType() != PC_TYPE)
				continue;
			if (in_cpTarget == target)
				continue;
			if (!target->IsActor())
				continue;
			if (target->IsTarget(npc, 0) == 0)
				continue;
			if (target->GetState() == CHARACTER_STATE_DEAD)
				continue;
			if (target->GetEffectState() & EFFECTSTATE_SPECIALHIDING)
				continue;
			int x = 0;
			int y = 0;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			if (abs(targetX - x) > 7 || abs(targetY - y) > 7)
				continue;
			targetList.insert(std::multimap<int, unsigned long>::value_type(((CPC*)target)->m_HPAmount, target->GetAccountID()));
		}
	}
	if (targetList.empty())
		return std::pair<bool, unsigned long>(false, 0);
	return std::pair<bool, unsigned long>(true, targetList.begin()->second);
}

// 0x50642a: in_pCount is the jump's number and the number of jumps
// OFFSET: 0x00551B08
// FUNCTION: fn_07183
void CNPC::DANCINGBLADE_ATK(CCharacter* target, const SKILLATTACK_MSG& in_Msg, const int* in_pCount)
{  CNPC* const npc = this;
	static SK_NPC_DANCINGBLADE_ATK* cpSK_NPC_DANCINGBLADE_ATK = static_cast<SK_NPC_DANCINGBLADE_ATK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_DANCINGBLADE_ATK));
	SKILLATTACK_MSG msg;  // without a source, as in ASB6
	msg.SKID = SKID_NPC_DANCINGBLADE_ATK;
	msg.targetAID = in_Msg.targetAID;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_HitCount = 1;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SKILL;
	const int count = in_pCount[0];
	const int jumpCount = in_pCount[2];  // ASB7's positions have 64 bits
	static_cast<CActor*>(npc)->SkillAttack(&msg, cpSK_NPC_DANCINGBLADE_ATK->GetATKPercent(in_Msg.skLevel), 100, false);
	if (count > jumpCount)
		return;
	std::pair<bool, unsigned long> next = NextBladeTarget(npc, target);
	COMMAND_QUEUE command;
	command.commandID = USE_SKILL_IN;
	command.executionTime = timeGetTime() + 650;
	command.sender = npc->GetAccountID();
	command.par1 = SKID_NPC_DANCINGBLADE_ATK;
	if (next.first == true)
		command.par2 = next.second;
	else
		command.par2 = in_Msg.targetAID;
	command.par3 = in_Msg.skLevel;
	command.par4 = count + 1;
	command.par5 = jumpCount;
	static_cast<CActor*>(npc)->InsertCommand(&command);
}

// 0x50654f
// OFFSET: 0x00551C67
// FUNCTION: fn_07184
void CNPC::DARKPIERCING(CCharacter* target, const SKILLATTACK_MSG& in_Msg)
{  CNPC* const npc = this;
	static SK_NPC_DARKPIERCING* cpSK_NPC_DARKPIERCING = static_cast<SK_NPC_DARKPIERCING*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_DARKPIERCING));
	PACKET_ZC_USESKILL_ACK packet;
	std::fill_n((char*)&packet, sizeof(packet), 0);
	packet.PacketType = HEADER_ZC_USESKILL_ACK;
	packet.property = PROPERTY_NOTHING;
	packet.SKID = SKID_NPC_DARKPIERCING;
	packet.delayTime = 0;
	packet.targetID = target->GetAccountID();
	packet.AID = npc->GetAccountID();
	npc->MultiCast((char*)&packet, sizeof(packet));
	PosInfo targetPos = { 0 };
	target->GetParameterValue(VAR_CURXPOS, targetPos.x);
	target->GetParameterValue(VAR_CURYPOS, targetPos.y);
	MSG_TYPE1_TWODWORD skill;
	skill.data1 = in_Msg.SKID;
	skill.data2 = in_Msg.skLevel;
	static_cast<CActor*>(npc)->SplashAttack2(cpSK_NPC_DARKPIERCING->GetATKPercent(in_Msg.skLevel), targetPos, 0, 1, 14, &skill, 1, 100,
		NULL);
}

// 0x50664b
// OFFSET: 0x00553B78
// FUNCTION: fn_07209
void CNPC::MAXPAIN(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_MAXPAIN* cpSK_NPC_MAXPAIN = static_cast<SK_NPC_MAXPAIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_MAXPAIN));
	  // ASB7 0x553b78
	int percent = cpSK_NPC_MAXPAIN->GetApplyPercent(in_SKLevel);
	npc->SetEffective(EFST_MAXPAIN, 10000, percent, 0, 0, 0);
}

// 0x5066be
// OFFSET: 0x00553C0E
// FUNCTION: fn_07210
void CNPC::MAXPAIN_ATK(int in_Damage)
{  CNPC* const npc = this;
	std::vector<CActor*> actorList;  // never filled, as in ASB6
	int xPos = npc->m_pathInfo.m_moveInfo.xPos;
	int yPos = npc->m_pathInfo.m_moveInfo.yPos;
	NEIGHBORHOOD_SECTION sections = { 0 };
	npc->GetMapRes()->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, 14, &sections);
	npc->NotifyGroundSkillUsing(SKID_NPC_MAXPAIN_ATK, 1, (short)xPos, (short)yPos, timeGetTime());
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* target = *iter;
			if (target == NULL)
				continue;
			if (npc == target)
				continue;
			if (!target->IsActor())
				continue;
			if (target->IsTarget(npc, 0) == 0)
				continue;
			if (target->GetState() == CHARACTER_STATE_DEAD)
				continue;
			if (target->GetEffectState() & EFFECTSTATE_SPECIALHIDING)
				continue;
			int x = 0;
			int y = 0;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			if (abs(xPos - x) > 14 || abs(yPos - y) > 14)
				continue;
			SKILLATTACK_MSG msg;  // without levels and source, as in ASB6
			msg.msgtype = 1;
			msg.SKID = SKID_NPC_MAXPAIN_ATK;
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			msg.actionType = ACTION_SKILL;
			msg.targetAID = target->GetAccountID();
			msg.par1 = in_Damage - npc->GetModifiedTargetTotalMDEF(target);
			static_cast<CActor*>(npc)->SkillAttack(&msg, 100, 100, false);
		}
	}
}

// 0x5069b7
// OFFSET: 0x00552ABB
// FUNCTION: fn_07195
void CNPC::HELLBURNING(int in_LifeTM)
{  CNPC* const npc = this;
	static SK_NPC_HELLBURNING* cpSK_NPC_HELLBURNING = static_cast<SK_NPC_HELLBURNING*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_HELLBURNING));
	npc->NotifyGroundSkillUsing(SKID_NPC_HELLBURNING, 1, (short)npc->m_pathInfo.m_moveInfo.xPos, (short)npc->m_pathInfo.m_moveInfo.yPos, timeGetTime());
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CCharacterMgr::GetObj()->CreateSkill2(group, npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos, npc->m_mapRes, 0x100, npc->m_characterInfo.accountID,
		timeGetTime() + in_LifeTM, 1, SKID_NPC_HELLBURNING, 1, 0, 0, -1);
}

// 0x50686e
// OFFSET: 0x00552BC9
// FUNCTION: fn_07196
void CNPC::HELLBURNING_Touch(CCharacter* target)
{  CNPC* const npc = this;
	// Keep the accessor here: with no call through it the linker folds the manager's `this` away in SearchSkillTypeInfo
	// and in every function that calls it (270 functions differ from the exe).
	static SK_NPC_HELLBURNING* cpSK_NPC_HELLBURNING = static_cast<SK_NPC_HELLBURNING*>(InstanceCSkillTypeInfoMgr()->SearchSkillTypeInfo(SKID_NPC_HELLBURNING));
	int xPos = 0;
	int yPos = 0;
	target->GetParameterValue(VAR_CURXPOS, xPos);
	target->GetParameterValue(VAR_CURYPOS, yPos);
	SKILLATTACK_MSG msg;
	msg.msgtype = 0;
	msg.SKID = SKID_NPC_HELLBURNING;
	msg.srcAID = npc->GetAccountID();
	msg.targetAID = target->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	msg.m_SKLevel = 1;
	msg.skLevel = 1;
	msg.Property = (char)cpSK_NPC_HELLBURNING->GetProperty();
	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);
	int dir;
	target->GetParameterValue(VAR_CURDIR, dir);
	PosInfo pushed;
	npc->GetPushedPosition2(pos.x, pos.y, dir, 1, pushed);
	const int xPushed = pushed.x;
	msg.m_Cell1 = (short)xPushed;
	msg.m_Cell2 = (short)pushed.y;
	int percent = cpSK_NPC_HELLBURNING->GetATKPercent(1);
	if (static_cast<CActor*>(npc)->SkillAttack(&msg, percent, 100, false) != 0)
		CCharacterMgr::GetObj()->SendMsg(npc, target, CM_KNOCKBACK, xPushed, pushed.y, 0, MSGpar::CVar());
}

// 0x506a60
// OFFSET: 0x00553423
// FUNCTION: fn_07203
void CNPC::JACKFROST(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_JACKFROST* cpSK_NPC_JACKFROST = static_cast<SK_NPC_JACKFROST*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_JACKFROST));
	int percent = cpSK_NPC_JACKFROST->GetATKPercent(in_SKLevel);
	int range = cpSK_NPC_JACKFROST->GetData(0x2719, in_SKLevel);
	int xPos = npc->m_pathInfo.m_moveInfo.xPos;
	int yPos = npc->m_pathInfo.m_moveInfo.yPos;
	npc->NotifyUseSkill(SKID_NPC_JACKFROST, npc->m_characterInfo.accountID, npc->m_characterInfo.accountID, in_SKLevel, true);
	MSG_TYPE2_THREEDWORD skill;
	skill.data1 = SKID_NPC_JACKFROST;
	skill.data2 = in_SKLevel;
	skill.data3 = 0;
	npc->SplashAttack(percent, xPos, yPos, 0, range, range, npc->GetAccountID(), &skill, 100, 5);
}

// 0x506b51
// OFFSET: 0x00556126
// FUNCTION: fn_07243
void CNPC::WIDEWEB(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_WIDEWEB* cpSK_NPC_WIDEWEB = static_cast<SK_NPC_WIDEWEB*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDEWEB));
	int range = cpSK_NPC_WIDEWEB->GetApplyRange();
	int xPos = npc->m_pathInfo.m_moveInfo.xPos;
	int yPos = npc->m_pathInfo.m_moveInfo.yPos;
	npc->NotifyUseSkill(SKID_NPC_WIDEWEB, npc->m_characterInfo.accountID, npc->m_characterInfo.accountID, in_SKLevel, true);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, range),
		NPC_WIDEWEB_Operation(npc, in_SKLevel));
}

// 0x506e95
// OFFSET: 0x00555FF3
// FUNCTION: fn_07242
void CNPC::WIDESUCK(int)  // 0x555ff3: the level is not used
{  CNPC* const npc = this;
	static SK_NPC_WIDESUCK* cpSK_NPC_WIDESUCK = static_cast<SK_NPC_WIDESUCK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDESUCK));
	npc->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_NPC_WIDESUCK(
		cpSK_NPC_WIDESUCK->GetSuckCount(), cpSK_NPC_WIDESUCK->GetSuckPercent(), cpSK_NPC_WIDESUCK->GetApplyRange())));
}

// 0x506f84: in_Expire is a point in time already
// OFFSET: 0x00554902
// FUNCTION: fn_07222
void CNPC::STORMGUST2(int in_SKLevel, unsigned long in_Expire)
{  CNPC* const npc = this;
	static SK_NPC_STORMGUST2* cpSK_NPC_STORMGUST2 = static_cast<SK_NPC_STORMGUST2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_STORMGUST2));
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	npc->NotifyGroundSkillUsing(SKID_NPC_STORMGUST2, (short)in_SKLevel, (short)npc->m_pathInfo.m_moveInfo.xPos, (short)npc->m_pathInfo.m_moveInfo.yPos, timeGetTime());
	int range = cpSK_NPC_STORMGUST2->GetApplyRange(in_SKLevel);
	CCharacterMgr::GetObj()->CreateSkill3(0x86, npc->GetMapRes(), npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos, group, (char)range,
		npc->GetAccountID(), in_Expire, (short)in_SKLevel, SKID_NPC_STORMGUST2, 1, 0, 0);
}

// 0x507034
// OFFSET: 0x00554A27
// FUNCTION: fn_07223
void CNPC::STORMGUST2_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID)
{  CNPC* const npc = this;
	int bodyState = BODYSTATE_NORMAL;
	target->GetParameterValue(VAR_BODYSTATE, bodyState);
	if (bodyState == BODYSTATE_FREEZING)
		return;
	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_NPC_STORMGUST2;
	msg.targetAID = target->GetAccountID();
	msg.m_HitCount = 1;
	msg.srcAID = in_SkillAID;
	msg.m_Cell1 = (short)pos.x;
	msg.m_Cell2 = (short)pos.y;
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.par1 = npc->m_characterInfo.atk2;
	static SK_NPC_STORMGUST2* cpSK_NPC_STORMGUST2 = static_cast<SK_NPC_STORMGUST2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_STORMGUST2));
	int percent = cpSK_NPC_STORMGUST2->GetATKPercent(in_SKLevel);
	int freezingPercent = cpSK_NPC_STORMGUST2->GetFreezingPercent(in_SKLevel);
	if (static_cast<CActor*>(npc)->SkillAttack(&msg, percent, 100, false) == 0)
		return;
	if (target->IsRightProperty(PROPERTY_UNDEAD) == 0)
		npc->SetHandicapState(BODY_FREEZING, target, freezingPercent, 0, 0, 1, 0);
	CCharacterMgr::GetObj()->SendMsg(npc, target, CM_SETINVINCIBLE, 450, SKID_NPC_STORMGUST2, 0, MSGpar::CVar());
}

// 0x507488
// OFFSET: 0x005524D4
// FUNCTION: fn_07190
void CNPC::FIRESTORM(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_FIRESTORM* cpSK_NPC_FIRESTORM = static_cast<SK_NPC_FIRESTORM*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_FIRESTORM));
	int range = cpSK_NPC_FIRESTORM->GetApplyRange(in_SKLevel);
	int attackCount = cpSK_NPC_FIRESTORM->GetAttackCount(in_SKLevel);
	int percent = cpSK_NPC_FIRESTORM->GetATKPercent(in_SKLevel);
	npc->NotifyUseSkill(SKID_NPC_FIRESTORM, npc->m_characterInfo.accountID, npc->m_characterInfo.accountID, in_SKLevel, true);
	npc->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new(std::nothrow) CTask_NPC_FIRESTORM(npc, in_SKLevel, attackCount, range, percent)));
}

// 0x507774: one cell in front of the monster, for 13 seconds
// OFFSET: 0x0055452F
// FUNCTION: fn_07219
void CNPC::REVERBERATION(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_REVERBERATION* cpSK_NPC_REVERBERATION = static_cast<SK_NPC_REVERBERATION*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_REVERBERATION));
	npc->NotifyUseSkill(SKID_NPC_REVERBERATION, npc->m_characterInfo.accountID, npc->m_characterInfo.accountID, in_SKLevel, true);
	PosInfo pos;
	npc->GetForwardPosition(npc->m_pathInfo.m_moveInfo.xPos, npc->m_pathInfo.m_moveInfo.yPos, npc->m_pathInfo.m_moveInfo.dir, 1, pos);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), pos.x, pos.y, npc->m_mapRes, 0xda, npc->GetAccountID(),
		timeGetTime() + 13000, (short)in_SKLevel, SKID_NPC_REVERBERATION, 6, 0, 0, -1);
}

// 0x5078b8
// OFFSET: 0x005535F2
// FUNCTION: fn_07205
void CNPC::LEX_AETERNA(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_LEX_AETERNA* cpSK_NPC_LEX_AETERNA = static_cast<SK_NPC_LEX_AETERNA*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_LEX_AETERNA));
	npc->NotifyUseSkill(SKID_NPC_LEX_AETERNA, npc->m_characterInfo.accountID, npc->m_characterInfo.accountID, in_SKLevel, true);
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	NPC_LEX_AETERNA_Operation op(npc, in_SKLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos,
		cpSK_NPC_LEX_AETERNA->GetApplyRange(in_SKLevel)), op);
}

// 0x507a0a: around the target
// OFFSET: 0x005510D1
// FUNCTION: fn_07174
void CNPC::ARROWSTORM(int in_SKLevel, CCharacter* target)
{  CNPC* const npc = this;
	static SK_NPC_ARROWSTORM* cpSK_NPC_ARROWSTORM = static_cast<SK_NPC_ARROWSTORM*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ARROWSTORM));
	int xPos = 0;
	int yPos = 0;
	target->GetParameterValue(VAR_CURXPOS, xPos);
	target->GetParameterValue(VAR_CURYPOS, yPos);
	int range = cpSK_NPC_ARROWSTORM->GetApplyRange(in_SKLevel);
	int attackCount = cpSK_NPC_ARROWSTORM->GetAttackCount(in_SKLevel);
	int percent = cpSK_NPC_ARROWSTORM->GetATKPercent(in_SKLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(target->GetMapRes(), xPos, yPos, range),
		NPC_ARROWSTORM_Operation(npc, in_SKLevel, attackCount, percent, xPos, yPos));
}

// 0x507b85: heals the monsters around, itself too
// OFFSET: 0x005513C1
// FUNCTION: fn_07177
void CNPC::CHEAL(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_CHEAL* cpSK_NPC_CHEAL = static_cast<SK_NPC_CHEAL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_CHEAL));
	int range = cpSK_NPC_CHEAL->GetApplyRange(in_SKLevel);
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	PARAMVALUE heal = (npc->GetIntValue() + npc->m_characterInfo.clevel) / 5 * 30;
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, range),
		NPC_CHEAL_Operation(npc, heal));
}


// 0x507cf9
// OFFSET: 0x005547AD
// FUNCTION: fn_07221
void CNPC::SR_CURSEDCIRCLE(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_SR_CURSEDCIRCLE* cpSK_NPC_SR_CURSEDCIRCLE = static_cast<SK_NPC_SR_CURSEDCIRCLE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_SR_CURSEDCIRCLE));
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	int range = cpSK_NPC_SR_CURSEDCIRCLE->GetApplyRange(in_SKLevel);
	int lifeTM = cpSK_NPC_SR_CURSEDCIRCLE->GetLifeTM(in_SKLevel);
	int stonePercent = cpSK_NPC_SR_CURSEDCIRCLE->GetStonePercent(in_SKLevel);
	npc->NotifyUseSkill(SKID_NPC_SR_CURSEDCIRCLE, npc->GetAccountID(), npc->GetAccountID(), in_SKLevel, true);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, range),
		NPC_SR_CURSEDCIRCLE_Operation(npc, lifeTM, stonePercent));
	npc->SetEffective(EFST_CURSEDCIRCLE_ATKER, lifeTM, in_SKLevel, 0, 0, 0);  // 0x5548a1
}

// 0x507f8c: VAL3 is the breath's property, VAL2 the rate of the state
// OFFSET: 0x00551E76
// FUNCTION: fn_07186
void CNPC::DRAGONBREATH(int in_SKLevel, int in_xPos, int in_yPos)
{  CNPC* const npc = this;
	static SK_NPC_DRAGONBREATH* cpSK_NPC_DRAGONBREATH = static_cast<SK_NPC_DRAGONBREATH*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_DRAGONBREATH));
	int range = cpSK_NPC_DRAGONBREATH->GetApplyRange(in_SKLevel);
	int property = cpSK_NPC_DRAGONBREATH->GetATKProperty(in_SKLevel);
	int statePercent = cpSK_NPC_DRAGONBREATH->GetStatePercent(in_SKLevel);
	int percent = cpSK_NPC_DRAGONBREATH->GetATKPercent(in_SKLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), in_xPos, in_yPos, range),
		NPC_DRAGONBREATH_Operation(npc, in_xPos, in_yPos, range, property, statePercent, percent, in_SKLevel));
}

// 0x508287
// OFFSET: 0x005523A8
// FUNCTION: fn_07189
void CNPC::FATALMENACE(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_FATALMENACE* cpSK_NPC_FATALMENACE = static_cast<SK_NPC_FATALMENACE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_FATALMENACE));
	NPC_FATALMENACE_Operation op(npc);
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	const int range = cpSK_NPC_FATALMENACE->GetApplyRange(in_SKLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, range), op);
	int percent = cpSK_NPC_FATALMENACE->GetATKPercent(in_SKLevel);
	op.final(in_SKLevel, percent, cpSK_NPC_FATALMENACE->GetWarpPercent(in_SKLevel));
}

// 0x50842f
// OFFSET: 0x005536F5
// FUNCTION: fn_07206
void CNPC::MAGMA_ERUPTION(int in_SKLevel, int in_xPos, int in_yPos)
{  CNPC* const npc = this;
	static SK_NPC_MAGMA_ERUPTION* cpSK_NPC_MAGMA_ERUPTION = static_cast<SK_NPC_MAGMA_ERUPTION*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_MAGMA_ERUPTION));
	npc->NotifyGroundSkillUsing(SKID_NPC_MAGMA_ERUPTION, (short)in_SKLevel, (short)in_xPos, (short)in_yPos, timeGetTime());
	int range = cpSK_NPC_MAGMA_ERUPTION->GetApplyRange(in_SKLevel);
	int attackCount = cpSK_NPC_MAGMA_ERUPTION->GetAttackCount(in_SKLevel);
	int stunPercent = cpSK_NPC_MAGMA_ERUPTION->GetStunPercent(in_SKLevel);
	int lifeTM = (attackCount + 10) * 500;
	int percent = cpSK_NPC_MAGMA_ERUPTION->GetATKPercent(in_SKLevel);
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	if (CCharacterMgr::GetObj()->CreateSkill3(0x101, npc->GetMapRes(), in_xPos, in_yPos, group, (char)range,
		npc->GetAccountID(), timeGetTime() + lifeTM, (short)in_SKLevel, SKID_NPC_MAGMA_ERUPTION, attackCount, 0, 0) != NULL)
	{
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), in_xPos, in_yPos, range),
			NPC_MAGMA_ERUPTION_Operation(npc, in_SKLevel, in_xPos, in_yPos, percent, attackCount, stunPercent));
	}
}

// 0x508584
// OFFSET: 0x005538CD
// FUNCTION: fn_07207
void CNPC::MAGMA_ERUPTION_Touch(CCharacter* in_cpTarget, int in_SKLevel, unsigned long in_SkillAID, int in_xPos, int in_yPos)
{  CNPC* const npc = this;
	static SK_NPC_MAGMA_ERUPTION* cpSK_NPC_MAGMA_ERUPTION = static_cast<SK_NPC_MAGMA_ERUPTION*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_MAGMA_ERUPTION));
	if (npc != in_cpTarget && in_cpTarget->IsActor() && in_cpTarget->IsTarget(npc, 8) != 0)
	{
		CActor* target = static_cast<CActor*>(in_cpTarget);
		if (8 != target->GetBodyState() && target->GetEffective(EFST_MANHOLE, 0) == 0)
		{
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_MAGMA_ERUPTION_DOTDAMAGE;
			msg.srcAID = in_SkillAID;
			msg.targetAID = target->GetAccountID();
			msg.m_HitCount = 1;
			msg.actionType = ACTION_SPLASH;
			msg.m_SKLevel = -1;
			msg.skLevel = 1;
			msg.m_Cell1 = (short)in_xPos;
			msg.m_Cell2 = (short)in_yPos;
			msg.msgtype = 1;
			msg.par1 = cpSK_NPC_MAGMA_ERUPTION->GetDotDamage(in_SKLevel);
			static_cast<CActor*>(npc)->SkillAttack(&msg, 100, 100, false);
		}
	}
}

// 0x5086e8
// OFFSET: 0x00553A0F
// FUNCTION: fn_07208
void CNPC::MANDRAGORA(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_MANDRAGORA* cpSK_NPC_MANDRAGORA = static_cast<SK_NPC_MANDRAGORA*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_MANDRAGORA));
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	int range = cpSK_NPC_MANDRAGORA->GetApplyRange(in_SKLevel);
	int successPercent = cpSK_NPC_MANDRAGORA->GetSuccessPercent(in_SKLevel);
	int lifeTM = cpSK_NPC_MANDRAGORA->GetLifeTM(in_SKLevel);
	int val3 = cpSK_NPC_MANDRAGORA->GetEFSTVal3(in_SKLevel);
	int val2 = cpSK_NPC_MANDRAGORA->GetEFSTVal2(in_SKLevel);
	npc->NotifyUseSkill(SKID_NPC_MANDRAGORA, npc->GetAccountID(), npc->GetAccountID(), in_SKLevel, true);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, range),
		NPC_MANDRAGORA_Operation(npc, in_SKLevel, successPercent, lifeTM, val3, val2));
}

// 0x5087fc
// OFFSET: 0x0055419C
// FUNCTION: fn_07215
void CNPC::PSYCHIC_WAVE(int in_SKLevel, int in_xPos, int in_yPos)
{  CNPC* const npc = this;
	static SK_NPC_PSYCHIC_WAVE* cpSK_NPC_PSYCHIC_WAVE = static_cast<SK_NPC_PSYCHIC_WAVE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_PSYCHIC_WAVE));
	int attackCount = cpSK_NPC_PSYCHIC_WAVE->GetAttackCount(in_SKLevel);
	const int lifeTM = (attackCount + 10) * 500;
	npc->NotifyGroundSkillUsing(SKID_NPC_PSYCHIC_WAVE, (short)in_SKLevel, (short)in_xPos, (short)in_yPos, timeGetTime());
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_xPos, in_yPos, npc->GetMapRes(), 0xdf, npc->GetAccountID(),
		timeGetTime() + lifeTM, (short)in_SKLevel, SKID_NPC_PSYCHIC_WAVE, attackCount, 0, 0, -1);
}

// 0x5088b2
// OFFSET: 0x005542C3
// FUNCTION: fn_07216
void CNPC::PSYCHIC_WAVE_Touch(CCharacter* target, SKILLATTACK_MSG& in_Msg)
{  CNPC* const npc = this;
	static SK_NPC_PSYCHIC_WAVE* cpSK_NPC_PSYCHIC_WAVE = static_cast<SK_NPC_PSYCHIC_WAVE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_PSYCHIC_WAVE));
	if (npc == target)
		return;
	if (!target->IsActor())
		return;
	if (target->IsTarget(npc, 8) == 0)
		return;
	if (IsOn_SA_LANDPROTECTOR(target))
		return;
	int percent = cpSK_NPC_PSYCHIC_WAVE->GetATKPercent(in_Msg.skLevel);
	static_cast<CActor*>(npc)->SkillAttack(&in_Msg, percent, 100, false);
}

// 0x5089bf
// OFFSET: 0x005543E5
// FUNCTION: fn_07218
void CNPC::RAYOFGENESIS(int in_SKLevel, int in_xPos, int in_yPos)
{  CNPC* const npc = this;
	static SK_NPC_RAYOFGENESIS* cpSK_NPC_RAYOFGENESIS = static_cast<SK_NPC_RAYOFGENESIS*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_RAYOFGENESIS));
	int range = cpSK_NPC_RAYOFGENESIS->GetApplyRange(in_SKLevel);
	int attackCount = cpSK_NPC_RAYOFGENESIS->GetAttackCount(in_SKLevel);
	int statePercent = cpSK_NPC_RAYOFGENESIS->GetStatePercent(in_SKLevel);
	int percent = cpSK_NPC_RAYOFGENESIS->GetATKPercent(in_SKLevel);
	npc->NotifyGroundSkillUsing(SKID_NPC_RAYOFGENESIS, (short)in_SKLevel, (short)in_xPos, (short)in_yPos, timeGetTime());
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), in_xPos, in_yPos, range),
		NPC_RAYOFGENESIS_Operation(npc, in_SKLevel, attackCount, statePercent, in_xPos, in_yPos, percent));
}

// 0x508b5f
// OFFSET: 0x00554FF6
// FUNCTION: fn_07227
void CNPC::VENOMIMPRESS(int in_SKLevel)
{  CNPC* const npc = this;
	static SK_NPC_VENOMIMPRESS* cpSK_NPC_VENOMIMPRESS = static_cast<SK_NPC_VENOMIMPRESS*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_VENOMIMPRESS));
	int xPos = 0;
	int yPos = 0;
	npc->GetParameterValue(VAR_CURXPOS, xPos);
	npc->GetParameterValue(VAR_CURYPOS, yPos);
	int range = cpSK_NPC_VENOMIMPRESS->GetApplyRange(in_SKLevel);
	int percent = cpSK_NPC_VENOMIMPRESS->GetATKPercent(in_SKLevel);
	int lifeTM = cpSK_NPC_VENOMIMPRESS->GetLifeTM(in_SKLevel);
	int reducePercent = cpSK_NPC_VENOMIMPRESS->GetReducePercent(in_SKLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, range),
		NPC_VENOMIMPRESS_Operation(npc, in_SKLevel, lifeTM, reducePercent, xPos, yPos, percent));
}

// 0x5075fb: a hit on the monsters' reverberation, or its time is up: the players within two cells (Skill.cpp calls it too)
// OFFSET: 0x00554648
// FUNCTION: fn_07220
void CNPC::REVERBERATION_Explode(int in_SKLevel, unsigned long in_SkillAID)
{  CNPC* const npc = this;
	static SK_NPC_REVERBERATION* cpSK_NPC_REVERBERATION = static_cast<SK_NPC_REVERBERATION*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_REVERBERATION));
	CSkill* skill = (CSkill*)CCharacterMgr::GetObj()->FindCharacter(in_SkillAID, 3);
	if (skill == NULL)
		return;
	NPC_REVERBERATION_Operation op(npc);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), skill->GetxPos(), skill->GetyPos(), 2), op);
	int level = skill->m_level;
	if (op.final(level, skill->GetAccountID(), cpSK_NPC_REVERBERATION->GetATKPercent(in_SKLevel)) > 0)
	{
		CCharacterMgr::GetObj()->SendMsg(npc, in_SkillAID, CM_SKILL_UPDATEPARAMETER, 0x13, 0x8c, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(npc, in_SkillAID, CM_SKILL_EXPIRETIME, 2000, 0, 0, MSGpar::CVar());
	}
}

// 0x505550
// OFFSET: 0x00553DC4
// FUNCTION: fn_07211
void CNPC::MILLENNIUMSHIELD()
{  CNPC* const npc = this;
	npc->m_npcSkill.ResetMillenniumShield();
	int r = GetServerRandom(0, 20000) % 100;
	int count;
	if (r < 50)
		count = 2;
	else if (r < 80)
		count = 3;
	else
		count = 4;
	npc->m_npcSkill.AddMillenniumShield(count);
}
