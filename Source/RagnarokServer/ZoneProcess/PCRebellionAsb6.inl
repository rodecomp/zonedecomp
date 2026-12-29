// ASB6 only (AEGIS_ASB6_LOGIC): the Rebellion's skills (2552-2572). Read from the ASB6 exe, 0x4257d1-0x428899; the function
// names are ours. Included at the end of PCThirdJob.cpp, after PCThirdJobAsb6.inc.
#include <math.h>
#include "CMyPoint.h"
#include "EFFECTIVE_INFO.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "Skill.h"
#include "Skills/SkillTypeInfoAsb6.h"

// A skill's own object and one of its values per level: ASB7 asks the skill's class, ASB6 the table. METHOD is the class's
// reader of the value KEY; some are named after what ASB6 uses the value for.
#define RL_SKILL(NAME) static SK_##NAME* cpSK_##NAME = static_cast<SK_##NAME*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_##NAME));
#define RL_VALUE(NAME, METHOD, KEY, LEVEL) cpSK_##NAME->METHOD(LEVEL)

namespace SkillStuff
{
const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}



// ASB6 0x4257d1: ten coins for zeny
// OFFSET: 0x0045E57D
// FUNCTION: fn_02771
CActor::SKILL_RETURN CPCFriendClass::RL_RICHS_COIN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_RICHS_COIN* cpSK_RL_RICHS_COIN = static_cast<const SK_RL_RICHS_COIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_RICHS_COIN));
	in_cpPC->NotifyUseSkill(SKID_RL_RICHS_COIN, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->UpdateParameterValue(VAR_MONEY, -cpSK_RL_RICHS_COIN->GetNeedZeny(in_Data.skLevel));
	in_cpPC->m_pcSkill.AddSpirits(10 - in_cpPC->m_pcSkill.GetNumOfSpirits(), 5);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x425871: the target's own defence makes the blow stronger
CActor::SKILL_RETURN CPCFriendClass::RL_MASS_SPIRAL(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_MASS_SPIRAL* cpSK_RL_MASS_SPIRAL = static_cast<const SK_RL_MASS_SPIRAL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_MASS_SPIRAL));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeItemForSkill(7663, 1);
	in_cpPC->NotifyUseSkill(SKID_RL_MASS_SPIRAL, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	int defence = (int)in_cpTarget->GetParameterValue64(VAR_ITEMDEFPOWER);
	if (defence > 500)
		defence = 500;
	int percent = defence * in_Data.skLevel + cpSK_RL_MASS_SPIRAL->GetATKPercent(in_Data.skLevel);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_RL_MASS_SPIRAL;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	if (in_cpPC->SkillAttack(&msg, percent, 100, false) != 0)
		in_cpPC->SetHandicapState(HEALTH_BLOODING, in_cpTarget, cpSK_RL_MASS_SPIRAL->GetBleedingPercent(in_Data.skLevel), 0, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB7 0x45c80c: one target, and a dispel instead of a number of states
// OFFSET: 0x0045C810
// FUNCTION: fn_02753
CActor::SKILL_RETURN CPCFriendClass::RL_BANISHING_BUSTER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	RL_SKILL(RL_BANISHING_BUSTER)
	in_cpPC->NotifyUseSkill(SKID_RL_BANISHING_BUSTER, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_RL_BANISHING_BUSTER;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_HitCount = 1;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.m_Cell1 = (short)PCPosX(in_cpPC);
	msg.m_Cell2 = (short)PCPosY(in_cpPC);
	msg.targetAID = in_cpTarget->GetAccountID();
	const int percent = cpSK_RL_BANISHING_BUSTER->GetATKPercent(in_Data.skLevel);
	if (in_cpPC->SkillAttack(&msg, percent, 100, false) != 0 && in_cpTarget->IsActor()
		&& GetServerRandom(0, 20000) % 100 < RL_VALUE(RL_BANISHING_BUSTER, GetNeedCoinCount, 0x2719, in_Data.skLevel))
	{
		bool isDispelled = false;
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			CPC* target = static_cast<CPC*>(in_cpTarget);
			if (target->GetEffective(EFST_SOULLINK, 0) != 17 && CPC::GetCategorySecondJob(target->m_characterInfo.job) != JT_LINKER)  // as Dispel: a rogue's link, a linker
			{
				target->ResetAllEffective(1);
				isDispelled = true;
			}
		}
		else if (in_cpTarget->GetType() == NPC_MOB_TYPE)
		{
			static_cast<CNpcMob*>(in_cpTarget)->ResetEffectiveByDispel();
			isDispelled = true;
		}
		if (isDispelled)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_TIME_HEALTHSTATE, 0, 0, 0, MSGpar::CVar());
		}
	}
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x425ccb: slows for VAL2 less half a second for ten points of param 0xd
// OFFSET: 0x0045CC86
// FUNCTION: fn_02756
void CPCFriendClass::RL_B_TRAP_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, int in_Level)
{
	static const SK_RL_B_TRAP* cpSK_RL_B_TRAP = static_cast<const SK_RL_B_TRAP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_B_TRAP));
	if (in_cpTarget->GetEffective(EFST_B_TRAP, 0) != 0)
		return;
	int isBoss = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, isBoss);
	if (isBoss == 1)
		return;
	if (in_cpTarget->IsTarget(in_cpPC, 0) == 0)
		return;
	int value = 0;
	in_cpTarget->GetParameterValue(VAR_STR, value);
	int lifeTM = (int)(cpSK_RL_B_TRAP->GetLifeTM(in_Level) - value / 10 * 500.0);
	lifeTM = __max(4000, lifeTM);  // 0x45cd4b
	in_cpTarget->SetEffective(752, lifeTM, 90, 0, 0, 0);
}

// ASB6 0x425d90: a player has one of these traps, the new one ends the old one
// OFFSET: 0x0045CA07
// FUNCTION: fn_02754
CActor::SKILL_RETURN CPCFriendClass::RL_B_TRAP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_B_TRAP* cpSK_RL_B_TRAP = static_cast<const SK_RL_B_TRAP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_B_TRAP));
	in_cpPC->NotifyUseSkill(SKID_RL_B_TRAP, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeItemForSkill(7940, 1);
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill3(0x104, in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, group, (char)cpSK_RL_B_TRAP->GetSplashRange(in_Data.skLevel), in_cpPC->GetAccountID(),
		timeGetTime() + 10000, (short)in_Data.skLevel, SKID_RL_B_TRAP, 1, 0, 0);
	if (skill != NULL)
	{
		const unsigned long oldAID = in_cpPC->GetInstantVar(CInstantVar::B_TRAP_INSTALLED_AID);
		if (oldAID != 0)
			CCharacterMgr::GetObj()->SendMsg(in_cpPC, oldAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		in_cpPC->SetInstantVar(CInstantVar::B_TRAP_INSTALLED_AID, skill->GetAccountID());
		return CActor::SKILL_RETURN_SUCCESS;
	}
	return CActor::SKILL_RETURN_FAIL;
}

namespace
{
// ASB6 0x42851c, 0x425ef7
struct RL_B_TRAP_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	explicit RL_B_TRAP_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_B_TRAP;
		msg.actionType = ACTION_SPLASH;
		msg.msgtype = 1;
		msg.m_SKLevel = 1;
		msg.skLevel = 1;
		msg.m_HitCount = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			msg.targetAID = target->GetAccountID();
			int hp = 0;
			target->GetParameterValue(VAR_HP, hp);
			msg.par1 = m_cpPC->GetDexValue() * 10 + hp * in_SKLevel * 3 / 100;
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false) != 0)
				target->ResetEffective(EFST_B_TRAP, 0);
		}
	}
};

// ASB6 0x425fd1: the trap bursts
void BTrapExplosion(int in_xPos, int in_yPos, CPC* in_cpPC, int in_SKLevel)
{
	static const SK_RL_B_TRAP* cpSK_RL_B_TRAP = static_cast<const SK_RL_B_TRAP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_B_TRAP));
	RL_B_TRAP_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_xPos, in_yPos,
		cpSK_RL_B_TRAP->GetSplashRange(in_SKLevel)), op);
	op.final(in_SKLevel, in_xPos, in_yPos);
}
}  // namespace

// ASB6 0x4260a2: fires the player's traps and mines
// OFFSET: 0x0045D8B3
// FUNCTION: fn_02764
CActor::SKILL_RETURN CPCFriendClass::RL_FLICKER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_FLICKER* cpSK_RL_FLICKER = static_cast<const SK_RL_FLICKER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_FLICKER));
	in_cpPC->NotifyUseSkill(SKID_RL_FLICKER, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSpirits(cpSK_RL_FLICKER->GetNeedCoinCount(in_Data.skLevel));  // 0x45d91c
	const std::vector<CCharacter*> characterList = SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_RL_FLICKER->GetApplyRange(in_Data.skLevel));
	for (std::vector<CCharacter*>::const_iterator iter = characterList.begin(); iter != characterList.end(); ++iter)
	{
		CCharacter* character = *iter;
		if (character->GetType() != SKILL_TYPE)
		{
			if (character->IsActor())
			{
				CActor* actor = static_cast<CActor*>(character);
				if (in_cpPC->GetAccountID() == actor->GetEffective(EFST_H_MINE, 0))
					actor->EndEffective(
						8 | 4,
						756, timeGetTime(),
						0, 0,
						2);
			}
		}
		else
		{
			CSkill* skill = static_cast<CSkill*>(*iter);
			const unsigned long AID = in_cpPC->GetAccountID();
			if (skill->GetCreatorAID() == AID)
			{
				int xPos = 0;
				int yPos = 0;
				skill->GetParameterValue(VAR_CURXPOS, xPos);
				skill->GetParameterValue(VAR_CURYPOS, yPos);
				if (skill->m_jobByte == 0x104)
				{
					in_cpPC->NotifyUseSkill(2573, skill->GetAccountID(), skill->GetAccountID(), 1, true);
					BTrapExplosion(xPos, yPos, in_cpPC, skill->m_level);
					CCharacterMgr::GetObj()->SendMsg(in_cpPC, skill, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
				}
			}
		}
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// ASB6 0x4262a7: weapon, armor, helmet, shield
std::vector<int> GetBreakEquipList()
{
	std::vector<int> equipList;
	equipList.push_back(2);
	equipList.push_back(0x10);
	equipList.push_back(0x100);
	equipList.push_back(0x20);
	return equipList;
}

// ASB6 0x42851c, 0x426328: may break in_BreakCount parts of the target's equipment
struct RL_S_STORM_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	explicit RL_S_STORM_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent  ) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_S_STORM;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_HitCount = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
			{
				int targetLevel = 0;
				int targetAgi = 0;
				int dex = 0;
				target->GetParameterValue(VAR_CLEVEL, targetLevel);
				target->GetParameterValue(VAR_AGI, targetAgi);
				m_cpPC->GetParameterValue(VAR_DEX, dex);
				const int base = in_SKLevel * 5;
				const int dexBonus = (dex - 100) / 4;
				const int agiBonus = (targetAgi - 100) / 4;
				const int percent = max(0, dexBonus) - max(0, agiBonus) - targetLevel / 10 + base;
				if (GetServerRandom(0, 20000) % 100 < max(base, percent))
				{
					CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_EQUIPMENT, 0x100, 0, 0, MSGpar::CVar());  // 0x45f5cc: the helmet only
				}
			}
		}
	}
};
}  // namespace

// ASB6 0x42657f
// OFFSET: 0x0045EAC6
// FUNCTION: fn_02775
CActor::SKILL_RETURN CPCFriendClass::RL_S_STORM(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_S_STORM* cpSK_RL_S_STORM = static_cast<const SK_RL_S_STORM*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_S_STORM));
	in_cpPC->NotifyUseSkill(SKID_RL_S_STORM, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	RL_S_STORM_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), xPos, yPos, RL_VALUE(RL_S_STORM, GetNeedCoinCount, 0x2719, in_Data.skLevel)), op);
	op.final(in_Data.skLevel, in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_RL_S_STORM->GetATKPercent(in_Data.skLevel));
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x426762
// OFFSET: 0x0045CFEC
// FUNCTION: fn_02759
CActor::SKILL_RETURN CPCFriendClass::RL_E_CHAIN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_E_CHAIN* cpSK_RL_E_CHAIN = static_cast<const SK_RL_E_CHAIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_E_CHAIN));
	in_cpPC->NotifyUseSkill(SKID_RL_E_CHAIN, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSpirits((short)cpSK_RL_E_CHAIN->GetNeedCoinCount(in_Data.skLevel));
	in_cpPC->SetEffective(EFST_E_CHAIN, cpSK_RL_E_CHAIN->GetLifeTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// ASB6 0x42680e, 0x426866: the target and everybody with the player's marker
struct RL_QD_SHOT_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	explicit RL_QD_SHOT_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor
			&& m_cpPC->GetAccountID() == in_cpActor->GetEffective(EFST_C_MARKER, 0))
			m_List.push_back(in_cpActor);
	}
	void final(const unsigned long in_TargetAID, int in_HitCount) const
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_TargetAID, 4);
		if (target != NULL && target->IsActor()
			&& m_List.end() == std::find(m_List.begin(), m_List.end(), target))
			m_List.push_back(static_cast<CActor*>(target));
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_QD_SHOT;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 0;
		msg.m_SKLevel = 1;
		msg.skLevel = 1;
		msg.m_HitCount = (short)in_HitCount;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false);
		}
	}
};
}  // namespace

// ASB6 0x4268ed: state 754 holds the target
// OFFSET: 0x0045E3CB
// FUNCTION: fn_02770
CActor::SKILL_RETURN CPCFriendClass::RL_QD_SHOT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_QD_SHOT* cpSK_RL_QD_SHOT = static_cast<const SK_RL_QD_SHOT*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_QD_SHOT));
	const unsigned long targetAID = in_cpPC->GetEffective(754, 0);
	in_cpPC->NotifyUseSkill(SKID_RL_QD_SHOT, targetAID, in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ResetEffective(754, 0);
	int hitCount = (int)(in_cpPC->m_characterInfo.joblevel / 20.0 + 1.0);
	IVItItem* arrow = in_cpPC->m_pcitemInventoryMgr.GetEquipedArrow();
	hitCount = __min(hitCount, (arrow != NULL ? arrow->GetCount() : 1));
	RL_QD_SHOT_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_RL_QD_SHOT->GetSplashRange(in_Data.skLevel)), op);
	op.final(targetAID, hitCount);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(hitCount));
	return CActor::SKILL_RETURN_SUCCESS;
}

#pragma pack(push, 1)
struct PACKET_ZC_C_MARKERINFO
{
	short PacketType;  // 0x9c1
	unsigned long AID;
	short xPos;
	short yPos;
};
#pragma pack(pop)

// ASB6 0x426b00: the one who set the crimson marker and the party see the target on the small map
// OFFSET: 0x0045EC41
// FUNCTION: fn_02776
void CPCFriendClass::Send_ZC_C_MARKERINFO(CPC* in_cpPC, CCharacter* in_cpTarget)
{
	PACKET_ZC_C_MARKERINFO packet = { 0 };
	packet.PacketType = 0x9c1;
	packet.AID = in_cpTarget->GetAccountID();
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	packet.xPos = (short)xPos;
	packet.yPos = (short)yPos;
	in_cpPC->Send(sizeof(packet), (char*)&packet);
	for (std::list<unsigned long>::const_iterator it = in_cpPC->m_groupMember.begin(); it != in_cpPC->m_groupMember.end(); ++it)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member != NULL)
			member->Send(sizeof(packet), (char*)&packet);
	}
}

// ASB6 0x426bbe
// OFFSET: 0x0045CDA0
// FUNCTION: fn_02757
CActor::SKILL_RETURN CPCFriendClass::RL_C_MARKER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_C_MARKER* cpSK_RL_C_MARKER = static_cast<const SK_RL_C_MARKER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_C_MARKER));
	in_cpPC->NotifyUseSkill(SKID_RL_C_MARKER, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSpirits((short)cpSK_RL_C_MARKER->GetNeedCoinCount(in_Data.skLevel));
	in_cpTarget->SetEffective(EFST_C_MARKER, cpSK_RL_C_MARKER->GetLifeTM(in_Data.skLevel), in_cpPC->GetAccountID(),
		cpSK_RL_C_MARKER->GetReduceAvoidance(in_Data.skLevel), 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// ASB6 0x42851c, 0x426c7d
struct RL_FIREDANCE_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	explicit RL_FIREDANCE_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor && ((in_cpActor)->GetType() == SKILL_TYPE  	? SKID_WZ_ICEWALL == reinterpret_cast<CSkill*>(in_cpActor)->GetSKID() : (in_cpActor)->IsActor() != 0))
			m_List.push_back(in_cpActor);
	}
	void final(int in_xPos, int in_yPos, int in_SKLevel) const
	{
		if (m_List.empty())
			return;
		RL_SKILL(RL_FIREDANCE)
		const short desperadoLevel = m_cpPC->m_pcSkill.GetSkillLevel(SKID_GS_DESPERADO, 0);
		int percent = cpSK_RL_FIREDANCE->GetATKPercent(in_SKLevel)
			+ desperadoLevel * RL_VALUE(RL_FIREDANCE, GetNeedCoinCount, 0x272c, in_SKLevel);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_FIREDANCE;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};
}  // namespace

// ASB6 0x426d05
// OFFSET: 0x0045D217
// FUNCTION: fn_02761
CActor::SKILL_RETURN CPCFriendClass::RL_FIREDANCE(CPC* in_cpPC , CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_FIREDANCE* cpSK_RL_FIREDANCE = static_cast<const SK_RL_FIREDANCE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_FIREDANCE));
	in_cpPC->NotifyUseSkill(SKID_RL_FIREDANCE, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	RL_FIREDANCE_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::AsActors(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_RL_FIREDANCE->GetSplashRange(in_Data.skLevel))), op);
	op.final(in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, in_Data.skLevel);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(cpSK_RL_FIREDANCE->GetNeedBulletCount(in_Data.skLevel)));
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x426e98
// OFFSET: 0x0045DECC
// FUNCTION: fn_02767
CActor::SKILL_RETURN CPCFriendClass::RL_H_MINE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_H_MINE* cpSK_RL_H_MINE = static_cast<const SK_RL_H_MINE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_H_MINE));
	if (in_cpPC->ConsumeItemForSkill(7664, 1) == 0)
		return CActor::SKILL_RETURN_FAIL;
	const int sp = in_cpPC->GetSP();
	if (sp - in_Data.spCost > 0)
	{
		in_cpPC->NotifyUseSkill(SKID_RL_H_MINE, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
		in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
		int percent = cpSK_RL_H_MINE->GetATKPercent(in_Data.skLevel);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_H_MINE;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.m_HitCount = 1;
		msg.actionType = ACTION_SKILL;
		msg.srcAID = in_cpPC->GetAccountID();
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
		if (in_cpPC->SkillAttack(&msg, percent, 100, false) != 0)
		{
			in_cpTarget->SetEffective(EFST_H_MINE, 50000, in_cpPC->GetAccountID(), in_Data.skLevel, 0, 0);
			return CActor::SKILL_RETURN_SUCCESS;
		}
	}
	return CActor::SKILL_RETURN_FAIL;
}

// ASB6 0x427057: with holy bullets only; takes all the coins
// OFFSET: 0x0045E1C4
// FUNCTION: fn_02769
CActor::SKILL_RETURN CPCFriendClass::RL_P_ALTER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_P_ALTER* cpSK_RL_P_ALTER = static_cast<const SK_RL_P_ALTER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_P_ALTER));
	if (in_cpPC->GetEffective(EFST_GS_MADNESSCANCEL, 0) != 0 || in_cpPC->GetEffective(EFST_HEAT_BARREL, 0) != 0)
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	if (in_cpPC->GetSP() - in_Data.spCost <= 0)
		return CActor::SKILL_RETURN_FAIL;
	IVItItem* arrow = in_cpPC->m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow == NULL)
		return CActor::SKILL_RETURN_FAIL;
	CITP* itp = g_itpMgr.GetITP(arrow->GetID());
	if (itp == NULL || 16 != itp->GetType() || itp->GetProperty() % 20 != 6)
		return CActor::SKILL_RETURN_FAIL;
	const unsigned short coinCount = in_cpPC->m_pcSkill.GetNumOfSpirits();
	const int skLevel = in_Data.skLevel;
	in_cpPC->NotifyUseSkill(SKID_RL_P_ALTER, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSpirits(coinCount);
	// the attack only; the protection against the undead became the states of Kyrie Eleison (19) and 49
	in_cpPC->SetEffective(EFST_P_ALTER, cpSK_RL_P_ALTER->GetLifeTM(in_Data.skLevel), ((short)coinCount + skLevel) * 10, 0, 0, 0);
	in_cpPC->SetEffective(EFST_KYRIE, cpSK_RL_P_ALTER->GetLifeTM(in_Data.skLevel), cpSK_RL_P_ALTER->GetVAL3(in_Data.skLevel) + 1, 0, 0, 0);
	in_cpPC->SetEffective(EFST_BARRIER, cpSK_RL_P_ALTER->GetLifeTM(in_Data.skLevel), in_cpPC->GetMaxHP() * cpSK_RL_P_ALTER->GetVAL2(in_Data.skLevel) / 100, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB7 0x45d0d9: only jumps to the cell; the state 976 lasts two seconds
// OFFSET: 0x0045D0D9
// FUNCTION: fn_02760
CActor::SKILL_RETURN CPCFriendClass::RL_FALLEN_ANGEL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data, int in_Dir)
{
	RL_SKILL(RL_FALLEN_ANGEL)
	if (!in_cpPC->GetMapRes()->IsDirectPath2(PCPosX(in_cpPC), PCPosY(in_cpPC), in_Data.xPos, in_Data.yPos, 1))
	{
		in_cpPC->SkillUseAck(SKID_RL_FALLEN_ANGEL, 0, false, USESKILL_FAIL_POS);
		return CActor::SKILL_RETURN_FAIL;
	}
	in_cpPC->m_pcSkill.MinusSpirits((short)RL_VALUE(RL_FALLEN_ANGEL, GetNeedCoinCount, 0x2719, in_Data.skLevel));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	if ((unsigned int)in_Dir <= 7)
	{
		in_cpPC->OnMoveFast(in_Data.xPos, in_Data.yPos, in_Dir);
		in_cpPC->SetEffective(EFST_FALLEN_ANGEL, 2000, RL_VALUE(RL_FALLEN_ANGEL, GetVAL2, 0x271a, in_Data.skLevel), 0, 0, 0);
		return CActor::SKILL_RETURN_SUCCESS;
	}
	in_cpPC->AddErrorCnt("PCUpperExtended_Rebellion.cpp", 1544, 4, timeGetTime());
	return CActor::SKILL_RETURN_FAIL;
}

namespace
{
// ASB6 0x42851c, 0x4272c6: pushes; who is stopped by an obstacle gets a second blow
struct RL_R_TRIP_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	explicit RL_R_TRIP_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor)
			m_List.push_back(in_cpActor);
	}
	virtual ~RL_R_TRIP_Operation() {}
	void final(int in_SKLevel, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			static const SK_RL_R_TRIP* cpSK_RL_R_TRIP = static_cast<const SK_RL_R_TRIP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_R_TRIP));
			CActor* target = *iter;
			int percent = cpSK_RL_R_TRIP->GetATKPercent(in_SKLevel);
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_RL_R_TRIP;
			msg.srcAID = m_cpPC->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 1;
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_Cell1 = (short)in_xPos;
			msg.m_Cell2 = (short)in_yPos;
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false) == 0)
				continue;
			if (!target->IsPushable(1))
				continue;
			{
				PosInfo from;
				m_cpPC->GetParameterValue(VAR_CURXPOS, from.x);
				m_cpPC->GetParameterValue(VAR_CURYPOS, from.y);
				PosInfo to;
				target->GetParameterValue(VAR_CURXPOS, to.x);
				target->GetParameterValue(VAR_CURYPOS, to.y);
				PosInfo pushed;
				// 0x45f600: the second hit comes when the push was stopped on its way
				const bool isPushed = m_cpPC->GetPushedPosition(from, to, cpSK_RL_R_TRIP->GetPushDistance(in_SKLevel), pushed);
				CCharacterMgr::GetObj()->SendMsg(m_cpPC, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
				if (!isPushed)
				{
					COMMAND_QUEUE command;
					command.commandID = USE_AUTOSPELL_IN;
					command.sender = m_cpPC->GetAccountID();
					command.executionTime = m_cpPC->GetAttackMotionTime() + timeGetTime();
					command.par1 = SKID_RL_R_TRIP_PLUSATK;
					command.par2 = target->GetAccountID();
					command.par3 = in_SKLevel;
					static_cast<CActor*>(m_cpPC)->InsertCommand(&command);
				}
			}
		}
	}
};
}  // namespace

// ASB6 0x4275d8
// OFFSET: 0x0045E659
// FUNCTION: fn_02772
CActor::SKILL_RETURN CPCFriendClass::RL_R_TRIP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_R_TRIP* cpSK_RL_R_TRIP = static_cast<const SK_RL_R_TRIP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_R_TRIP));
	in_cpPC->NotifyUseSkill(SKID_RL_R_TRIP, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	int xPos = 0;
	int yPos = 0;
	in_cpPC->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpPC->GetParameterValue(VAR_CURYPOS, yPos);
	RL_R_TRIP_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), xPos, yPos, cpSK_RL_R_TRIP->GetSplashRange(in_Data.skLevel)), op);
	op.final(in_Data.skLevel, xPos, yPos);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(5));
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x42776a
// OFFSET: 0x0045E7C8
// FUNCTION: fn_02773
CActor::SKILL_RETURN CPCFriendClass::RL_R_TRIP_PLUSATK(CPC* in_cpPC , const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static const SK_RL_R_TRIP_PLUSATK* cpSK_RL_R_TRIP_PLUSATK = static_cast<const SK_RL_R_TRIP_PLUSATK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_R_TRIP_PLUSATK));
	int percent = cpSK_RL_R_TRIP_PLUSATK->GetATKPercent(in_Data.skLevel);
	in_Msg.m_SKLevel = -1;
	in_Msg.actionType = ACTION_SPLASH;
	return in_cpPC->SkillAttack(&in_Msg, percent, 100, false) != 0 ? CActor::SKILL_RETURN_SUCCESS
		: CActor::SKILL_RETURN_FAIL;
}

namespace
{
// ASB6 0x4277ec, 0x42783f: everybody with the player's marker, who share the damage
struct RL_D_TAIL_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	explicit RL_D_TAIL_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor
			&& m_cpPC->GetAccountID() == in_cpActor->GetEffective(EFST_C_MARKER, 0))
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const
	{
		static const SK_RL_D_TAIL* cpSK_RL_D_TAIL = static_cast<const SK_RL_D_TAIL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_D_TAIL));
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_D_TAIL;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		int percent = cpSK_RL_D_TAIL->GetATKPercent(in_SKLevel);  // each the whole
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};
}  // namespace

// ASB6 0x427933
// OFFSET: 0x0045CEA9
// FUNCTION: fn_02758
CActor::SKILL_RETURN CPCFriendClass::RL_D_TAIL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_D_TAIL* cpSK_RL_D_TAIL = static_cast<const SK_RL_D_TAIL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_D_TAIL));
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	if (in_Data.spCost > 0)  // 0x45cf08: free when it costs no SP
	in_cpPC->ConsumeItemForSkill(7665, 1);
	RL_D_TAIL_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_RL_D_TAIL->GetApplyRange(in_Data.skLevel)), op);
	op.final(in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x427a7a: three rows; par1 is the direction, instant variable 100 says that they destroy traps
// OFFSET: 0x0045D371
// FUNCTION: fn_02762
CActor::SKILL_RETURN CPCFriendClass::RL_FIRE_RAIN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_FIRE_RAIN* cpSK_RL_FIRE_RAIN = static_cast<const SK_RL_FIRE_RAIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_FIRE_RAIN));
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(10));
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	int xPos = in_cpPC->m_pathInfo.m_moveInfo.xPos;
	int yPos = in_cpPC->m_pathInfo.m_moveInfo.yPos;
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CMyPoint from;
	from.m_x = xPos;
	from.m_y = yPos;
	CMyPoint to;
	to.m_x = in_Data.xPos;
	to.m_y = in_Data.yPos;
	int direction = cpSK_RL_FIRE_RAIN->GetDirection(from, to);
	int percent = RL_VALUE(RL_FIRE_RAIN, GetNeedCoinCount, 0x2719, in_Data.skLevel);
	bool isDestroy = false;
	if (GetServerRandom(0, 20000) % 100 < percent)
		isDestroy = true;
	int created = 0;
	switch (direction)
	{
	case 0:
		for (int i = -1; i <= 1; ++i)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, in_Data.xPos + i, in_Data.yPos, in_cpPC->GetMapRes(), 0x105,
				in_cpPC->GetAccountID(), timeGetTime() + 10000, (short)in_Data.skLevel, SKID_RL_FIRE_RAIN, 0, 0, 0, -1);
			if (skill != NULL)
				++created;
			if (skill != NULL)
				skill->SetInstantVar(CInstantVar::DESTROY_SKILL_OBJ_BY_RL_FIRERAIN, isDestroy);
		}
		break;
	case 2:
		for (int i = -1; i <= 1; ++i)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, in_Data.xPos, in_Data.yPos + i, in_cpPC->GetMapRes(), 0x105,
				in_cpPC->GetAccountID(), timeGetTime() + 10000, (short)in_Data.skLevel, SKID_RL_FIRE_RAIN, 2, 0, 0, -1);
			if (skill != NULL)
				++created;
			if (skill != NULL)
				skill->SetInstantVar(CInstantVar::DESTROY_SKILL_OBJ_BY_RL_FIRERAIN, isDestroy);
		}
		break;
	case 4:
		for (int i = -1; i <= 1; ++i)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, in_Data.xPos + i, in_Data.yPos, in_cpPC->GetMapRes(), 0x105,
				in_cpPC->GetAccountID(), timeGetTime() + 10000, (short)in_Data.skLevel, SKID_RL_FIRE_RAIN, 4, 0, 0, -1);
			if (skill != NULL)
				++created;
			if (skill != NULL)
				skill->SetInstantVar(CInstantVar::DESTROY_SKILL_OBJ_BY_RL_FIRERAIN, isDestroy);
		}
		break;
	case 6:
		for (int i = -1; i <= 1; ++i)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, in_Data.xPos, in_Data.yPos + i, in_cpPC->GetMapRes(), 0x105,
				in_cpPC->GetAccountID(), timeGetTime() + 10000, (short)in_Data.skLevel, SKID_RL_FIRE_RAIN, 6, 0, 0, -1);
			if (skill != NULL)
				++created;
			if (skill != NULL)
				skill->SetInstantVar(CInstantVar::DESTROY_SKILL_OBJ_BY_RL_FIRERAIN, isDestroy);
		}
		break;
	}
	if (created > 0)  // 0x45d733
	in_cpPC->m_fvarb_WearTakeOff_Forbid.Set(SKID_RL_FIRE_RAIN);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x427da0
// OFFSET: 0x0045D794
// FUNCTION: fn_02763
void CPCFriendClass::RL_FIRE_RAIN_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, int in_Level)
{
	static const SK_RL_FIRE_RAIN* cpSK_RL_FIRE_RAIN = static_cast<const SK_RL_FIRE_RAIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_FIRE_RAIN));
	if (in_cpTarget->IsTarget(in_cpPC, 0) == 0)
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_RL_FIRE_RAIN;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = (short)in_Level;
	msg.skLevel = (short)in_Level;
	msg.actionType = ACTION_SPLASH;
	msg.m_HitCount = 1;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	int percent = cpSK_RL_FIRE_RAIN->GetATKPercent(in_Level);
	in_cpPC->SkillAttack(&msg, percent, 100, false);
	CCharacterMgr::GetObj()->SendMsg(in_cpPC, in_cpTarget, CM_SETINVINCIBLE, 1000, SKID_RL_FIRE_RAIN, 0, MSGpar::CVar());
}

// ASB6 0x427ebc: takes all the coins
// OFFSET: 0x0045DD7B
// FUNCTION: fn_02766
CActor::SKILL_RETURN CPCFriendClass::RL_HEAT_BARREL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_HEAT_BARREL* cpSK_RL_HEAT_BARREL = static_cast<const SK_RL_HEAT_BARREL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_HEAT_BARREL));
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	if (in_cpPC->GetEffective(EFST_GS_MADNESSCANCEL, 0) != 0 || in_cpPC->GetEffective(EFST_P_ALTER, 0) != 0)
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	int coinCount = in_cpPC->m_pcSkill.GetNumOfSpirits();
	in_cpPC->m_pcSkill.MinusSpirits((short)coinCount);
	int plusATK = cpSK_RL_HEAT_BARREL->GetPlusATKPerCoin(in_Data.skLevel) * coinCount;
	int packed = MAKELONG(cpSK_RL_HEAT_BARREL->GetPlusASPDPercent(in_Data.skLevel), coinCount * 50);
	in_cpPC->SetEffective(EFST_HEAT_BARREL, cpSK_RL_HEAT_BARREL->GetLifeTM(in_Data.skLevel), in_Data.skLevel, plusATK, packed, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x427fbb
// OFFSET: 0x0045C67C
// FUNCTION: fn_02752
CActor::SKILL_RETURN CPCFriendClass::RL_AM_BLAST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_AM_BLAST* cpSK_RL_AM_BLAST = static_cast<const SK_RL_AM_BLAST*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_AM_BLAST));
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	int percent = cpSK_RL_AM_BLAST->GetATKPercent(in_Data.skLevel);
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_Data.SKID;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.actionType = ACTION_SKILL;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	if (in_cpPC->SkillAttack(&msg, percent, 100, false) != 0)
	{
		int successPercent = RL_VALUE(RL_AM_BLAST, GetNeedCoinCount, 0x2719, in_Data.skLevel);
		if (GetServerRandom(0, 20000) % 100 < successPercent)
		{
			const int reduceDEF = RL_VALUE(RL_AM_BLAST, GetReduceDEFPercent, 0x272c, in_Data.skLevel);
			in_cpTarget->SetEffective(EFST_ANTI_M_BLAST, RL_VALUE(RL_AM_BLAST, GetLifeTM, 0x271a, in_Data.skLevel), 1,
				reduceDEF, 0, 0);
		}
	}
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x428188: the bullet's weight and the target's size count; beyond two cells the shot gets less sure
// OFFSET: 0x0045E867
// FUNCTION: fn_02774
CActor::SKILL_RETURN CPCFriendClass::RL_SLUGSHOT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RL_SLUGSHOT* cpSK_RL_SLUGSHOT = static_cast<const SK_RL_SLUGSHOT*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_SLUGSHOT));
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeItem(25187, 1, NULL, 0);  // the slug itself, no bullet and no coins
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	int dx = in_cpPC->m_pathInfo.m_moveInfo.xPos - xPos;
	int dy = in_cpPC->m_pathInfo.m_moveInfo.yPos - yPos;
	int distance = (int)sqrt((float)(dx * dx + dy * dy));
	int hitPercent = 100;
	if (distance > 2)
		hitPercent = 100 - cpSK_RL_SLUGSHOT->GetReduceHitPercent(in_Data.skLevel) * __max(1, distance - 2);
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_Data.SKID;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	int percent;
	if (in_cpTarget->GetType() == PC_TYPE)
		percent = cpSK_RL_SLUGSHOT->GetATKPercent(in_Data.skLevel);
	else
		percent = RL_VALUE(RL_SLUGSHOT, GetNeedCoinCount, 0x2719, in_Data.skLevel);
	percent *= in_cpTarget->GetScale() + 2;
	if (in_cpPC->SkillAttack(&msg, percent, hitPercent, false) != 0)
	{
		PosInfo targetPos;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, targetPos.x);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, targetPos.y);
		PosInfo pcPos;
		PosInfo pos;
		pcPos.x = in_cpPC->m_pathInfo.m_moveInfo.xPos;
		pcPos.y = in_cpPC->m_pathInfo.m_moveInfo.yPos;
		in_cpPC->GetPushedPosition(pcPos, targetPos, 6, pos);
		CCharacterMgr::GetObj()->SendMsg(in_cpPC, in_cpTarget, CM_KNOCKBACK, pos.x, pos.y, 0, MSGpar::CVar());
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// ASB6 0x42851c, 0x42854c
struct RL_HAMMER_OF_GOD_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	explicit RL_HAMMER_OF_GOD_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_ATKPercent, int in_StunTM) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_HAMMER_OF_GOD;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			int xPos = 0;
			int yPos = 0;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				m_cpPC->SetHandicapState(BODY_STUN, target, 1000, m_cpPC->GetAttackMotionTime() + 10, in_StunTM, 1, 1);
		}
	}
};
}  // namespace

// ASB6 0x42861b: without the player's marker it falls up to eight cells beside the target; takes all the coins
CActor::SKILL_RETURN CPCFriendClass::RL_HAMMER_OF_GOD(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RL_HAMMER_OF_GOD* cpSK_RL_HAMMER_OF_GOD = static_cast<SK_RL_HAMMER_OF_GOD*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_HAMMER_OF_GOD));
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	const int dx = in_cpPC->m_pathInfo.m_moveInfo.xPos - xPos;
	const int dy = in_cpPC->m_pathInfo.m_moveInfo.yPos - yPos;
	const double distance = sqrt((double)(dy * dy + dx * dx));
	const double range = cpSK_RL_HAMMER_OF_GOD->GetAttackRange(in_Data.skLevel) + 1;
	if (distance > range)
	{
		in_cpPC->SkillUseAck(SKID_RL_HAMMER_OF_GOD, 0, false, USESKILL_FAIL_POS);
		return (CActor::SKILL_RETURN)5;
	}
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const unsigned short coinCount = in_cpPC->m_pcSkill.GetNumOfSpirits();
	const int coins = (short)coinCount;
	in_cpPC->m_pcSkill.MinusSpirits(coinCount);
	int plusPercent;  // for each coin
	if (in_cpTarget->GetEffective(EFST_C_MARKER, 0) != in_cpPC->GetAccountID())
	{
		const int x = xPos - 7 + GetServerRandom(0, 20000) % 15;
		const int y = yPos - 7 + GetServerRandom(0, 20000) % 15;
		int pcX = 0;
		int pcY = 0;
		in_cpPC->GetParameterValue(VAR_CURXPOS, pcX);
		in_cpPC->GetParameterValue(VAR_CURYPOS, pcY);
		if (in_cpPC->GetMapRes()->IsDirectPath2(pcX, pcY, x, y, 1))
		{
			xPos = x;
			yPos = y;
		}
		plusPercent = cpSK_RL_HAMMER_OF_GOD->GetVAL4(in_Data.skLevel);
	}
	else
		plusPercent = cpSK_RL_HAMMER_OF_GOD->GetVAL1(in_Data.skLevel);
	const int percent = plusPercent * coins + cpSK_RL_HAMMER_OF_GOD->GetATKPercent(in_Data.skLevel);
	in_cpPC->NotifyGroundSkillUsing(SKID_RL_HAMMER_OF_GOD, (short)in_Data.skLevel, (short)xPos, (short)yPos, timeGetTime());
	RL_HAMMER_OF_GOD_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), xPos, yPos, cpSK_RL_HAMMER_OF_GOD->GetSplashRange(in_Data.skLevel)), op);
	op.final(in_Data.skLevel, percent, cpSK_RL_HAMMER_OF_GOD->GetStunTM(in_Data.skLevel));
	return CActor::SKILL_RETURN_SUCCESS;
}
