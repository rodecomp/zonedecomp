// CNPCSkill: the skills one monster uses (from its AI state's list in g_npcAddSkillInfo), the timers that gate them,
// and the conditions that start them.
#include "AegisChanges.h"
#include "ExpParameter.h"
#include "GameNames.h"
#include <winsock2.h>
#include <windows.h>
#include <stdlib.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include "SkillID.h"
#include "NPCSkill.h"
#include "ATTACK_PC.h"
#include "NPC.h"
#include "PC.h"
#include "ZoneProcessStuff.h"
#include "CBigMonster.h"
#include "CharacterMgr.h"
#include "FSMMgr.h"
#include "MapRes.h"
#include "NCriticalErrorLog.h"
#define g_characterMgr (*CCharacterMgr::GetObj())
#include "NeighborCache.h"
#include "SectionMgr.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneEnums.h"

int GetServerRandom(int in_Min, int in_Max);

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_USESKILL_ACK
{
	short PacketType;
	unsigned long AID;
	unsigned long targetID;
	short xPos;
	short yPos;
	unsigned short SKID;
	unsigned long property;
	unsigned long delayTime;
};

struct PACKET_ZC_DISPEL
{
	short header;
	unsigned long aid;
};
#pragma pack(pop)
}

// OFFSET: 0x0054C3E6
// FUNCTION: fn_07073
CNPCSkill::CNPCSkill()
{
}

// OFFSET: 0x0054C43A
// FUNCTION: fn_07074
CNPCSkill::~CNPCSkill()
{
}

// OFFSET: 0x0054CB5B
// FUNCTION: fn_07092
void CNPCSkill::Init()
{
	m_lastSkillTime = timeGetTime();
	m_postDelayTimer.clear();
	m_emoticon = -1;
	m_aiType = -1;
	m_chatNo = -1;
	m_fsmReleaseTime = 0;
	m_reactRangeAttack = 0;
	m_rangeAttackEnemyID = 0;
	m_reactRudeAttack = 0;
	m_rudeAttackEnemyID = 0;
	m_isSkillUsing = 0;
	m_isNoDispel = 0;
	m_myFriendID = 0;
	m_sanctuaryCnt = 0;
	m_stormGustCnt = 0;
	m_spellCastingSKID = 0;
	m_trickSkillDelayTime = 0;
	m_PlayingSkillList.clear();
	m_playingOwnerAID = 0;
	m_triggers.clear();
	for (int i = 0; i < TRIGGER_COUNT; i++)
	{
		TRIGGER_INFO trigger = { 0, false, 0 };
		m_triggers.insert(std::map<int, TRIGGER_INFO>::value_type(i, trigger));
	}
}

// OFFSET: 0x0054E74A
// FUNCTION: fn_07112
void CNPCSkill::SetTrigger(int in_Trigger, unsigned long in_AID, int in_Value)
{
	std::map<int, TRIGGER_INFO>::iterator it = m_triggers.find(in_Trigger);
	if (it == m_triggers.end())
		return;
	it->second.AID = in_AID;
	it->second.value = in_Value;
}

// OFFSET: 0x0054E719
// FUNCTION: fn_07111
void CNPCSkill::SetTriggerReact(int in_Trigger, bool in_isReact)
{
	std::map<int, TRIGGER_INFO>::iterator it = m_triggers.find(in_Trigger);
	if (it != m_triggers.end())
		it->second.isReact = in_isReact;
}

// OFFSET: 0x0054CB0F
// FUNCTION: fn_07090
unsigned long CNPCSkill::GetTriggerAID(int in_Trigger) const
{
	std::map<int, TRIGGER_INFO>::const_iterator it = m_triggers.find(in_Trigger);
	if (it == m_triggers.end())
		return 0;
	return it->second.AID;
}

// OFFSET: 0x0054CADD
// FUNCTION: fn_07089
int CNPCSkill::GetTriggerValue(int in_Trigger) const
{
	std::map<int, TRIGGER_INFO>::const_iterator it;
	it = m_triggers.find(in_Trigger);
	if (it == m_triggers.end())
		return 0;
	return it->second.value;
}

// OFFSET: 0x0054CAAB
// FUNCTION: fn_07088
bool CNPCSkill::IsTriggerReact(int in_Trigger) const
{
	std::map<int, TRIGGER_INFO>::const_iterator it;
	it = m_triggers.find(in_Trigger);
	if (it == m_triggers.end())
		return false;
	return it->second.isReact;
}

// OFFSET: 0x0054E5E6
// FUNCTION: fn_07108
void CNPCSkill::ResetTriggerValue()
{
	for (std::map<int, TRIGGER_INFO>::iterator it = m_triggers.begin(); it != m_triggers.end(); ++it)
	{
		it->second.AID = 0;
		it->second.value = 0;
	}
}

// OFFSET: 0x0054E5BC
// FUNCTION: fn_07107
void CNPCSkill::ResetTriggerReact()
{
	for (std::map<int, TRIGGER_INFO>::iterator it = m_triggers.begin(); it != m_triggers.end(); ++it)
		it->second.isReact = false;
}

// OFFSET: 0x0054CBF8
// FUNCTION: fn_07093
int CNPCSkill::IsAvailableSkill(unsigned long skill, int level) const
{
	std::map<unsigned long, unsigned long>::const_iterator it = m_postDelayTimer.find(skill);
	if (it != m_postDelayTimer.end() && it->second != 0)
		return 0;
	CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)skill);
	if (typeInfo == NULL)
		return 0;
	if (m_npc->GetEffective(EFST_STASIS, 0) != 0 && typeInfo->GetPattern() == 2)
		return 0;
	CMapRes* mapRes = m_npc->m_mapRes;
	if (mapRes != NULL && mapRes->IsPropertyBlockSkill((int)skill, m_npc->GetType()))
		return 0;
	if ((m_npc->GetHealthState() & HEALTHSTATE_SILENCE) != 0 && skill != SKID_NPC_EMOTION && skill != SKID_NPC_EMOTION_ON)
		return 0;
	if (m_npc->GetType() == NPC_ELEMENTAL_TYPE && m_npc->m_characterInfo.sp < typeInfo->GetSPCost(level))
		return 0;
	return 1;
}

// OFFSET: 0x0054CE58
// FUNCTION: fn_07095
int CNPCSkill::IsCondition(CNPC* npc, int condition, int value)
{
	switch (condition)
	{
	case IF_HP:
	{
		int maxHP;
		int hp;
		npc->GetParameterValue(VAR_MAXHP, maxHP);
		npc->GetParameterValue(VAR_HP, hp);
		if (maxHP == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcskill.cpp", 145, "maxHP = 0 , NPC(%s), type(%d), job = %d",
				npc->GetNamePtr(), npc->GetType(), npc->m_characterInfo.job);
			return 0;
		}
		if ((int)((float)hp / maxHP * AEGIS_F7(100.0)) > value)
			return 0;
		break;
	}
	case IF_CONDITION:
		switch (value)
		{
		case 1:
			if (npc->GetBodyState() != BODYSTATE_STONECURSE)
				return 0;
			break;
		case 2:
			if (npc->GetBodyState() != BODYSTATE_FREEZING)
				return 0;
			break;
		case 3:
			if (npc->GetBodyState() != BODYSTATE_STUN)
				return 0;
			break;
		case 4:
			if (npc->GetBodyState() != BODYSTATE_SLEEP)
				return 0;
			break;
		case 5:
			if (npc->GetBodyState() != BODYSTATE_UNDEAD)
				return 0;
			break;
		case 11:
			if (npc->GetBodyState() == BODYSTATE_NORMAL)
				return 0;
			break;
		case 6:
			if ((npc->GetHealthState() & HEALTHSTATE_POISON) == 0)
				return 0;
			break;
		case 7:
			if ((npc->GetHealthState() & HEALTHSTATE_CURSE) == 0)
				return 0;
			break;
		case 8:
			if ((npc->GetHealthState() & HEALTHSTATE_SILENCE) == 0)
				return 0;
			break;
		case 9:
			if ((npc->GetHealthState() & HEALTHSTATE_CONFUSION) == 0)
				return 0;
			break;
		case 10:
			if ((npc->GetHealthState() & HEALTHSTATE_BLIND) == 0)
				return 0;
			break;
		}
		break;
	case IF_SLAVENUM:
	{
		int v;
		npc->GetParameterValue(VAR_MYMOBCOUNT, v);
		if (v > value)
			return 0;
		break;
	}
	case IF_MAGICLOCKED:
		if (npc->m_isMagicLocked == 0)
			return 0;
		break;
	case IF_RANGEATTACKED:
		if (npc->m_isRangeAttacked == 0 || m_rangeAttackEnemyID == 0)
			return 0;
		m_reactRangeAttack = 1;
		break;
	case IF_COMRADECONDITION:
		return IsComradeCondition(npc, 1, value);
	case IF_ENEMYCOUNT:
	{
		std::list<ATTACK_PC>& attackPC = *(std::list<ATTACK_PC>*)((char*)&npc->m_npcUpdater + 8);
		int count = attackPC.size();
		if (count < value)
			return 0;
		for (std::list<ATTACK_PC>::iterator it = attackPC.begin(); it != attackPC.end(); ++it)
		{
			CCharacter* pc = g_characterMgr.FindCharacter(it->AID, 0);
			if (pc == NULL || pc->GetState() == CHARACTER_STATE_DEAD || npc->IsMyArea(pc, 3) == 0)
				count--;
		}
		if (count < value)
			return 0;
		break;
	}
	case IF_SKILLUSE:
		if (npc->m_attackedSkillID != (unsigned long)value)
			return 0;
		break;
	case IF_HIDING:
		if ((npc->GetEffectState() & EFFECTSTATE_BURROW) == 0)
			return 0;
		break;
	case IF_COMRADEHP:
		return IsComradeCondition(npc, 0, value);
	case IF_RUDEATTACK:
		if (npc->m_isRudeAttacked == 0 || m_rudeAttackEnemyID == 0)
			return 0;
		m_reactRudeAttack = 1;
		break;
	case IF_ALCHEMIST:
	{
		if (m_npc->GetMyCreatorPCAID() == 0)
			return 0;
		if (m_npc->GetState() != CHARACTER_STATE_STAND)
			return 0;
		if (m_trickSkillDelayTime != 0)
			return 0;
		int maxHP;
		int hp;
		npc->GetParameterValue(VAR_MAXHP, maxHP);
		npc->GetParameterValue(VAR_HP, hp);
		if (hp == maxHP)
			return 0;
		break;
	}
	case IF_TRICKCASTING:
		if (m_trickSkillDelayTime == 0)
			return 0;
		break;
	case IF_MASTERATTACKED:
	{
		if (m_npc->GetMyCreatorPCAID() == 0)
			return 0;
		CCharacter* creator = g_characterMgr.FindCharacter(m_npc->GetMyCreatorPCAID(), 0);
		if (creator == NULL || creator->GetState() == CHARACTER_STATE_DEAD)
			return 0;
		if (npc->m_mapRes == NULL)
			return 0;
		NEIGHBORHOOD_SECTION sections;
		sections.section[0] = NULL;
		sections.section[1] = NULL;
		sections.section[2] = NULL;
		sections.section[3] = NULL;
		npc->m_mapRes->GetNeighborhoodSections(npc->m_pathInfo.m_moveInfo.xPos,
			npc->m_pathInfo.m_moveInfo.yPos, m_npc->GetAttackRange(), &sections);
		for (int i = 0; i < 4; i++)
		{
			std::vector<CCharacter*>* list = sections.section[i];
			if (list == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
			{
				CCharacter* target = *it;
				if (target == NULL)
					continue;
				unsigned long aid = target->GetAccountID();
				if (aid == m_npc->GetMyCreatorPCAID())
					continue;
				if (creator->IsTarget(target, 0) == 0)
					continue;
				if (target->GetType() != NPC_MOB_TYPE)
					continue;
				unsigned long masterAID = ((CNPC*)target)->GetMyCreatorPCAID();
				if (m_npc == target || masterAID == m_npc->GetMyCreatorPCAID())
					continue;
				CCharacter* master = g_characterMgr.FindCharacter(masterAID, 0);
				if (master != NULL && master->IsTarget(creator, 0) == 0)
					continue;
				if (target->IsAvoidable(0, 0, 0) == 1)
					continue;
				if (m_npc->IsMyArea(target, m_npc->GetAttackRange() + InstanceCBigMonster()->GetRadius(target)) == 0)
					continue;
				int job;
				target->GetParameterValue(VAR_JOB, job);
				if (job == JT_EMPELIUM)
					continue;
				int var;
				target->GetParameterValue(VAR_CLASS, var);
				if (var == 4)
					continue;
				if (m_npc->IsDirectPath(target, 0) == 0)
					continue;
				m_npc->SetEnemyAID(aid);
				return 1;
			}
		}
		return 0;
	}
	case IF_ENEMYFIND:
	{
		if (m_npc->GetMyCreatorPCAID() == 0)
			return 0;
		CCharacter* creator = g_characterMgr.FindCharacter(m_npc->GetMyCreatorPCAID(), 0);
		if (creator == NULL || creator->GetState() == CHARACTER_STATE_DEAD)
			return 0;
		if (npc->m_mapRes == NULL)
			return 0;
		NEIGHBORHOOD_SECTION sections;
		sections.section[0] = NULL;
		sections.section[1] = NULL;
		sections.section[2] = NULL;
		sections.section[3] = NULL;
		npc->m_mapRes->GetNeighborhoodSections(npc->m_pathInfo.m_moveInfo.xPos,
			npc->m_pathInfo.m_moveInfo.yPos, m_npc->GetAttackRange(), &sections);
		for (int i = 0; i < 4; i++)
		{
			std::vector<CCharacter*>* list = sections.section[i];
			if (list == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
			{
				CCharacter* target = *it;
				if (target == NULL)
					continue;
				unsigned long aid = target->GetAccountID();
				if (aid == m_npc->GetMyCreatorPCAID())
					continue;
				if (creator->IsTarget(target, 0) == 0)
					continue;
				int type = target->GetType();
				if (type == NPC_MOB_TYPE)
				{
					unsigned long masterAID = ((CNPC*)target)->GetMyCreatorPCAID();
					if (m_npc == target || masterAID == m_npc->GetMyCreatorPCAID())
						continue;
					if (m_npc->IsMyArea(target, m_npc->GetAttackRange()) == 0)
						continue;
					if (target->IsAvoidable(0, 0, 0) != 0)
						continue;
					if (m_npc->IsDirectPath(target, 0) == 0)
						continue;
					CCharacter* master = g_characterMgr.FindCharacter(masterAID, 0);
					if (master != NULL && master->IsTarget(creator, 0) == 0)
						continue;
					int job;
					target->GetParameterValue(VAR_JOB, job);
					if (job == JT_EMPELIUM)
						continue;
					int var;
					target->GetParameterValue(VAR_CLASS, var);
					if (var == 4)
						continue;
					m_npc->SetEnemyAID(aid);
					return 1;
				}
				else if (type == PC_TYPE)
				{
					if (m_npc->IsMyArea(target, m_npc->GetAttackRange()) == 0)
						continue;
					if (target->IsAvoidable(0, 0, 0) != 0)
						continue;
					if (m_npc->IsDirectPath(target, 0) == 0)
						continue;
					m_npc->SetEnemyAID(aid);
					return 1;
				}
			}
		}
		return 0;
	}
	case IF_MASTERHP:
	{
		if (m_npc->GetMyCreatorPCAID() == 0)
			return 0;
		CCharacter* creator = g_characterMgr.FindCharacter(m_npc->GetMyCreatorPCAID(), 0);
		if (creator == NULL || creator->GetState() == CHARACTER_STATE_DEAD)
			return 0;
		if (npc->m_mapRes == NULL)
			return 0;
		NEIGHBORHOOD_SECTION sections;
		sections.section[0] = NULL;
		sections.section[1] = NULL;
		sections.section[2] = NULL;
		sections.section[3] = NULL;
		npc->m_mapRes->GetNeighborhoodSections(npc->m_pathInfo.m_moveInfo.xPos,
			npc->m_pathInfo.m_moveInfo.yPos, 9, &sections);
		for (int i = 0; i < 4; i++)
		{
			std::vector<CCharacter*>* list = sections.section[i];
			if (list == NULL)
				continue;
				for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
				{
					CCharacter* target = *it;
					if (target == NULL)
						continue;
					target->GetAccountID();
					if (creator != target && creator->IsTarget(target, 0) != 0)
						continue;
					if (target->GetType() != PC_TYPE)
						continue;
					if (npc->IsMyArea(target, 9) == 0)
						continue;
					int maxHP;
					int hp;
					target->GetParameterValue(VAR_MAXHP, maxHP);
					target->GetParameterValue(VAR_HP, hp);
					if (maxHP != 0 && hp * 100 / maxHP < value)
					{
						m_myFriendID = target->GetAccountID();
						return 1;
					}
				}
			}
		return 0;
	}
	case 17:  // 0x54d6da: so many monsters without a master around it
	{
		if (npc->m_mapRes == NULL)
			return 0;
		NEIGHBORHOOD_SECTION sections;
		sections.section[0] = NULL;
		sections.section[1] = NULL;
		sections.section[2] = NULL;
		sections.section[3] = NULL;
		npc->m_mapRes->m_sectionMgr.GetNeighborhoodSections(npc->m_pathInfo.m_moveInfo.xPos,
			npc->m_pathInfo.m_moveInfo.yPos, 3, &sections);
		int count = 0;
		for (int i = 0; i < 4; i++)
		{
			if (sections.section[i] == NULL)
				continue;
			std::vector<CCharacter*>* list = sections.section[i];
			for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
			{
				CCharacter* target = *it;
				if (target == NULL)
					continue;
				const unsigned long aid = npc->GetAccountID();
				if (aid == target->GetAccountID())
					continue;
				if (target->GetType() == NPC_MOB_TYPE && ((CNPC*)target)->GetMyCreatorPCAID() == 0)
					count++;
				if (count >= value)
					return 1;
			}
		}
		return 0;
	}
	case 18:
		if (GetTriggerAID(TRIGGER_GROUNDATTACK) == 0)
			return 0;
		SetTriggerReact(TRIGGER_GROUNDATTACK, true);
		return 1;
	case 19:
	{
		if (GetTriggerAID(TRIGGER_JOB) != 0)
		{
			SetTriggerReact(TRIGGER_JOB, true);
			return 1;
		}
		std::list<ATTACK_PC>& attackPC = *(std::list<ATTACK_PC>*)((char*)&npc->m_npcUpdater + 8);
		for (std::list<ATTACK_PC>::iterator it = attackPC.begin(); it != attackPC.end(); ++it)
		{
			CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(it->AID, 0);
			if (pc == NULL || pc->GetState() == CHARACTER_STATE_DEAD)
				continue;
			if (value == GetPureJob(((CPC*)pc)->m_characterInfo.job))
			{
				SetTrigger(TRIGGER_JOB, pc->GetAccountID(), 0);
				SetTriggerReact(TRIGGER_JOB, true);
				return 1;
			}
		}
		return 0;
	}
	case 20:
		if (npc->GetEffective(value, 0) != 0)
			return 1;
		return 0;
	case 21:
		if (GetTriggerAID(TRIGGER_HEAVYDAMAGE) == 0 || value > GetTriggerValue(TRIGGER_HEAVYDAMAGE))
			return 0;
		SetTriggerReact(TRIGGER_HEAVYDAMAGE, true);
		return 1;
	}
	return 1;
}

// OFFSET: 0x0054CCD4
// FUNCTION: fn_07094
int CNPCSkill::IsComradeCondition(CNPC* npc, int ownMob, int value)
{
	CMapRes* mapRes = npc->m_mapRes;
	if (mapRes != NULL)
	{
		if (npc->m_neighborCache.GetNum() != 0)
		{
			const int xPos = npc->m_pathInfo.m_moveInfo.xPos;
			const int yPos = npc->m_pathInfo.m_moveInfo.yPos;
			NEIGHBORHOOD_SECTION sections;
			sections.section[0] = NULL;
			sections.section[1] = NULL;
			sections.section[2] = NULL;
			sections.section[3] = NULL;
			npc->m_mapRes->GetNeighborhoodSections(xPos, yPos, 9, &sections);
			for (int i = 0; i < 4; i++)
			{
				std::vector<CCharacter*>* list = sections.section[i];
				if (list == NULL)
					continue;
				for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
				{
					CCharacter* target = *it;
					if (target != NULL && target->GetType() == NPC_MOB_TYPE)
					{
						PosInfo targetPos;
						target->GetParameterValue(VAR_CURXPOS, targetPos.x);
						target->GetParameterValue(VAR_CURYPOS, targetPos.y);
						if (target->GetAccountID() != npc->GetAccountID() && abs(xPos - targetPos.x) <= 9 && abs(yPos - targetPos.y) <= 9
							&& IsCondition((CNPC*)target, ownMob, value))
						{
							unsigned long masterAID = ((CNPC*)target)->GetMyCreatorPCAID();
							if (masterAID != 0)
							{
								CCharacter* master = CCharacterMgr::GetObj()->FindCharacter(masterAID, 0);
								if (master == NULL || master->IsTarget(npc, 0) != 0)
									continue;
							}
							m_myFriendID = target->GetAccountID();
							return 1;
						}
					}
				}
			}
		}
	}
	return 0;
}

// OFFSET: 0x0054D9AC
// FUNCTION: fn_07097
int CNPCSkill::IsSkillUsable(unsigned long state)
{
	int healthState;
	ProcessPostDelayTimer();
	ProcessFSMReleaseTime();
	if (m_npc->GetInstantVar(CInstantVar::SKILLUSEBLOCK) > 0)
		return 0;
	if (m_npc->m_fvarb_SkillUseBlock())  // m_fvarb_SkillUseBlock's count: the base build tests it for != 0
		return 0;
	if (state != 0xb && m_npc->m_neighborCache.GetNum() == 0)
		return 0;
	if (m_fsmReleaseTime == 0)
	{
		unsigned long now = timeGetTime();
		if (state == 0xb)
		{
			if (now - m_lastSkillTime < 300)
				return 0;
		}
		else if (state != 7)
		{
			if (now - m_lastSkillTime < 1000)
				return 0;
		}
		else if (m_npc->IsRechargeTime() == 0)
			return 0;
		m_lastSkillTime = now;
		if (m_npc->GetEffective(EFST_BLADESTOP, 0) != 0)
			return 0;
		m_npc->GetParameterValue(VAR_HEALTHSTATE, healthState);
		if (m_isSkillUsing == 0 && m_npc->IsAttackable())
		{
			m_emoticon = -1;
			m_aiType = -1;
			m_chatNo = -1;
			return 1;
		}
		ResetAttackedState();
	}
	return 0;
}

// OFFSET: 0x0054DAEE
// FUNCTION: fn_07099
int CNPCSkill::OnProcess()
{
	unsigned long state = m_npc->m_currentState;
	if (IsSkillUsable(state))
	{
		std::vector<NPCSKILLINFO*>* skills = g_npcAddSkillInfo.Find(m_npcJob, state);
		if (skills != NULL)
		{
			for (std::vector<NPCSKILLINFO*>::iterator it = skills->begin(); it != skills->end(); ++it)
			{
				if (!IsAvailableSkill((*it)->SKID, (*it)->level))
					continue;
				int r = GetServerRandom(0, 20000) % 1000;
				if ((*it)->rate > r && IsCondition(m_npc, (*it)->condition, (*it)->conditionValue))
				{
					m_emoticon = (*it)->emoticon;
					m_aiType = (*it)->fsm;
					m_chatNo = (*it)->chat;
					ProcessSkillPreDelayTime(*it);
					break;
				}
			}
		}
		ResetAttackedState();
	}
	m_reactRudeAttack = 0;
	m_reactRangeAttack = 0;
	ResetTriggerReact();
	m_myFriendID = 0;
	return m_npc->m_currentState != DEAD_ST;
}

// OFFSET: 0x0054DF0C
// FUNCTION: fn_07104
void CNPCSkill::ProcessSkillPreDelayTime(NPCSKILLINFO* info)
{
	if (info == NULL)
		return;
	int type = g_skillTypeInfoMgr.GetType(info->SKID);
	int level = info->level;
	int targetID = 0;
	int x = 0;
	int y = 0;
	CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(info->SKID);
	if (typeInfo == NULL)
		return;
	int range = typeInfo->GetAttackRange(info->level);
	switch (type)
	{
	case WEAPONTYPE_SHORTSWORD:
	{
		CCharacter* target;
		if (m_reactRangeAttack)
			target = CCharacterMgr::GetObj()->FindCharacter(m_rangeAttackEnemyID, 0);
		else if (m_reactRudeAttack)
			target = CCharacterMgr::GetObj()->FindCharacter(m_rudeAttackEnemyID, 0);
		else if (IsTriggerReact(0) == true)
			target = CCharacterMgr::GetObj()->FindCharacter(GetTriggerAID(0), 0);
		else if (IsTriggerReact(1) == true)
			target = CCharacterMgr::GetObj()->FindCharacter(GetTriggerAID(1), 0);
		else if (IsTriggerReact(2) == true)
			target = CCharacterMgr::GetObj()->FindCharacter(GetTriggerAID(2), 0);
		else
			target = m_npc->GetTarget();
		if (target == NULL)
			return;
		targetID = target->GetAccountID();
		if (m_npc->IsMyArea(target, range + InstanceCBigMonster()->GetRadius(m_npc)) == 0)  // base: its own radius
			return;
		target->GetParameterValue(VAR_CURXPOS, x);
		target->GetParameterValue(VAR_CURYPOS, y);
		if (m_npc->m_mapRes->IsDirectPath(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos, x, y, 0) == 0)
			return;
		if (target->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel) != 0)
			return;
		break;
	}
	case WEAPONTYPE_SPEAR:
		targetID = m_npc->GetAccountID();
		break;
	case WEAPONTYPE_CATARRH:
		if (m_myFriendID != 0
			&& (info->SKID == SKID_PR_STRECOVERY || info->SKID == SKID_TF_DETOXIFY || info->SKID == SKID_AL_HEAL || info->SKID == SKID_AM_POTIONPITCHER || info->SKID == SKID_HP_ASSUMPTIO
				|| info->SKID == SKID_NPC_ALLHEAL))
		{
			CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(m_myFriendID, 4);
			if (target != NULL)
			{
				if (m_npc->IsMyArea(target, range) == 0)
					return;
				target->GetParameterValue(VAR_CURXPOS, x);
				target->GetParameterValue(VAR_CURYPOS, y);
				if (m_npc->m_mapRes->IsDirectPath(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos, x,
						y, 0) == 0)
					return;
				targetID = target->GetAccountID();
			}
			break;
		}
		targetID = m_npc->GetAccountID();
		break;
	case WEAPONTYPE_SWORD:
	{
		x = m_npc->m_pathInfo.m_moveInfo.xPos;
		y = m_npc->m_pathInfo.m_moveInfo.yPos;
		if (!g_skillTypeInfoMgr.IsSkillCategory(info->SKID, 0) && 0x50 != info->SKID && 0x120 != info->SKID)
		{
			if (info->SKID == SKID_MG_SAFETYWALL || info->SKID == SKID_PR_SANCTUARY)
			{
				targetID = m_npc->GetAccountID();
				break;
			}
			CCharacter* target;
			if (m_reactRangeAttack)
				target = CCharacterMgr::GetObj()->FindCharacter(m_rangeAttackEnemyID, 0);
			else if (m_reactRudeAttack)
				target = CCharacterMgr::GetObj()->FindCharacter(m_rudeAttackEnemyID, 0);
			else if (IsTriggerReact(0) == true)
				target = CCharacterMgr::GetObj()->FindCharacter(GetTriggerAID(0), 0);
			else if (IsTriggerReact(1) == true)
				target = CCharacterMgr::GetObj()->FindCharacter(GetTriggerAID(1), 0);
			else if (IsTriggerReact(2) == true)
				target = CCharacterMgr::GetObj()->FindCharacter(GetTriggerAID(2), 0);
			else
				target = m_npc->GetTarget();
			if (target == NULL)
				return;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			targetID = target->GetAccountID();
			if (target->GetState() == CHARACTER_STATE_DEAD)
				return;
			if (m_npc->IsMyArea(target, range) == 0)
				return;
			if (info->SKID == SKID_WZ_ICEWALL)
			{
				x = (m_npc->m_pathInfo.m_moveInfo.xPos + x) / 2;
				y = (m_npc->m_pathInfo.m_moveInfo.yPos + y) / 2;
				if (!m_npc->m_mapRes->IsEmptyPos(m_npc->GetAccountID(), x, y))
					return;
			}
		}
		else
		{
			targetID = m_npc->GetAccountID();
			m_npc->m_mapRes->GetRandomPos(x, y, 1, 3, m_npc->GetAccountID());
			if (!m_npc->m_mapRes->IsEmptyPos(m_npc->GetAccountID(), x, y))
				return;
			if (CCharacterMgr::GetObj()->GetSkill(x, y, m_npc->m_mapRes) != NULL)
				return;
		}
		if (m_npc->m_mapRes->IsDirectPath(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos, x, y, 0) == 0)
			return;
		break;
	}
	}
	int castTime = info->castTime;
	if (castTime != 0)
	{
		int effective = m_npc->GetEffective(EFST_SLOWCAST, 0);
		if (effective != 0)
			castTime += effective * castTime / 100;
	}
	if (info->SKID != SKID_NPC_EMOTION && info->SKID != SKID_NPC_SPEEDUP)
		m_npc->m_npcUpdater.StopMove((short)m_npc->m_pathInfo.m_moveInfo.xPos, (short)m_npc->m_pathInfo.m_moveInfo.yPos, 0, false);
	StartUseSkill();
	if (castTime > 0)
	{
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.property = typeInfo->GetProperty();
		ack.SKID = info->SKID;
		ack.delayTime = castTime;
		ack.targetID = targetID;
		if (type == 2 && info->SKID != SKID_MG_FIREWALL)
			ack.targetID = 0;
		ack.xPos = (short)x;
		ack.yPos = (short)y;
		ack.AID = m_npc->GetAccountID();
		m_npc->MultiCast((char*)&ack, 24);
		if (typeInfo->IsWarningPlane() == true)
		{
#pragma pack(push, 1)
			struct PACKET_ZC_SKILL_WARNING_PLANE  // name ours
			{
				short PacketType;
				unsigned long AID;
				unsigned short SKID;
				short level;
				short xPos;
				short yPos;
				unsigned long delayTime;
			} warning;
#pragma pack(pop)
			warning.PacketType = (short)0xa41;
			warning.AID = m_npc->GetAccountID();
			warning.SKID = info->SKID;
			warning.level = (short)level;
			warning.xPos = (short)(type == 4 ? m_npc->m_pathInfo.m_moveInfo.xPos : x);
			warning.yPos = (short)(type == 4 ? m_npc->m_pathInfo.m_moveInfo.yPos : y);
			warning.delayTime = castTime;
			m_npc->MultiCast((char*)&warning, sizeof(warning));
		}
		COMMAND_QUEUE cmd;
		cmd.commandID = USE_SKILL_IN;
		cmd.executionTime = timeGetTime() + castTime;
		cmd.sender = m_npc->GetAccountID();
		cmd.par1 = info->SKID;
		cmd.par2 = targetID;
		cmd.par3 = level;
		cmd.par4 = x;
		cmd.par5 = y;
		m_npc->InsertCommand(&cmd);
		m_isNoDispel = info->noDispel;
		m_spellCastingSKID = info->SKID;
	}
	else
	{
		OnUseSkill(info->SKID, level, targetID, x, y);
	}
}

// OFFSET: 0x0054DD0F
// FUNCTION: fn_07101
void CNPCSkill::OnUseSkill(unsigned short skill, int a, int b, int c, int d)
{
	m_spellCastingSKID = 0;
	if (m_emoticon != -1)
	{
		m_npc->OnEmotion(m_emoticon);
		m_emoticon = -1;
	}
	if (m_chatNo != -1)
	{
		unsigned long flag;
		const char* chat = g_npcAddSkillInfo.GetNPCChat(m_chatNo, flag);
		if (chat != NULL)
			m_npc->Chat(chat, flag);
		m_chatNo = -1;
	}
	if (g_skillTypeInfoMgr.GetSKClass(skill) == 1)
	{
		CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
		if (typeInfo == NULL || typeInfo->GetType() == SKILLTYPE_TOGROUND)
			return;
		g_skillTypeInfoMgr.SendMsg(m_npc, skill, SM_USE_SKILL, a, b, c, MSGpar::CVar());
	}
	else if (m_npc->GetType() == NPC_MERSOL_TYPE || m_npc->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
		if (typeInfo != NULL)
		{
			int spCost = typeInfo->GetSPCost(a);
			if (typeInfo->GetType() == SKILLTYPE_TOGROUND)
			{
				__int64 pos[2];
				pos[0] = c;
				pos[1] = d;
				g_skillTypeInfoMgr.SendMsg(m_npc, skill, SM_USE_SKILL, a, spCost, (int)pos, MSGpar::CVar());
			}
			else
				g_skillTypeInfoMgr.SendMsg(m_npc, skill, SM_USE_SKILL, a, b, spCost, MSGpar::CVar());
		}
	}
	else
	{
		MSG_TYPE1_TWODWORD pos;
		pos.data1 = c;
		pos.data2 = d;
		g_skillTypeInfoMgr.SendMsg(m_npc, skill, SM_USE_SKILL, a, b, (int)&pos, MSGpar::CVar());
	}
	EndUseSkill(skill);
	if (m_aiType != -1)
	{
		m_npc->m_npcType = (unsigned char)m_aiType;
		m_npc->m_npcStateUpdater.SetFSM(g_fsmMgr.GetFSM(m_aiType));
		m_npc->SetCurrentFSMState(0);
	}
}

// OFFSET: 0x0054E781
// FUNCTION: fn_07113
void CNPCSkill::StartUseSkill()
{
	m_npc->m_isFSMDependent = 0;
	m_isSkillUsing = 1;
}

// OFFSET: 0x0054C6D1
// FUNCTION: fn_07082
void CNPCSkill::EndUseSkill(unsigned short skill)
{
	m_spellCastingSKID = 0;
	SetPostDelayTimer(skill);
	if (m_fsmReleaseTime == 0)
	{
		m_npc->m_isFSMDependent = 1;
		m_isSkillUsing = 0;
		m_isNoDispel = 0;
	}
	m_npc->m_npcStateUpdater.m_npcStateInfo.reChargeTime = timeGetTime();
}

// the monster skills whose casting nothing but a forced cancel stops (0x4fa43f, 0x4fa498; names ours)
// OFFSET: 0x0054CA47
// FUNCTION: fn_07086
static std::set<int> GetNoCancelSkillTable()
{
	std::set<int> table;
	table.insert(SKID_NPC_DANCINGBLADE_ATK);
	return table;
}

// OFFSET: 0x0054D91C
// FUNCTION: fn_07096
static bool IsNoCancelSkill(int in_SKID)
{
	static const std::set<int> table = GetNoCancelSkillTable();
	return table.find(in_SKID) != table.end();
}

// OFFSET: 0x0054C551
// FUNCTION: fn_07078
void CNPCSkill::CancelSkill(int force)
{
	COMMAND_QUEUE* cmd = m_npc->SearchCommand(USE_SKILL_IN);
	if (cmd == NULL)
		return;
	if (m_npc->GetType() == NPC_MERSOL_TYPE && force == 0)
	{
		CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)cmd->par1);
		if (typeInfo == NULL)
			return;
		if (typeInfo->IsKeptByCancel())
			return;
	}
	if (force == 0 && IsNoCancelSkill(cmd->par1) == true)
		return;
	if (m_isNoDispel != 0 && force == 0)
		return;
	m_npc->DisableCommand(USE_SKILL_IN);
	EndUseSkill((unsigned short)cmd->par1);
	PACKET_ZC_DISPEL packet;
	packet.header = 0x1b9;
	packet.aid = m_npc->GetAccountID();
	m_npc->MultiCast((char*)&packet, 6);
}

// OFFSET: 0x0054CA91
// FUNCTION: fn_07087
int CNPCSkill::GetPostDelayTime(unsigned long skill)
{
	NPCSKILLINFO* info = GetNPCSkillInfo(skill);
	if (info != NULL)
		return info->delay;
	return 0;
}

// OFFSET: 0x0054CB41
// FUNCTION: fn_07091
int CNPCSkill::GetSkillLevel(unsigned long skill)
{
	NPCSKILLINFO* info = GetNPCSkillInfo(skill);
	if (info != NULL)
		return info->level;
	return 0;
}

// OFFSET: 0x0054CA05
// FUNCTION: fn_07085
NPCSKILLINFO* CNPCSkill::GetNPCSkillInfo(unsigned long skill)
{
	std::vector<NPCSKILLINFO*>* skills = g_npcAddSkillInfo.Find(m_npcJob, m_npc->m_currentState);
	if (skills != NULL)
	{
		for (std::vector<NPCSKILLINFO*>::iterator it = skills->begin(); it != skills->end(); ++it)
		{
			if ((*it)->SKID == skill)
				return *it;
		}
	}
	return NULL;
}

// OFFSET: 0x0054E69D
// FUNCTION: fn_07110
void CNPCSkill::SetPostDelayTimer(unsigned long skill)
{
	std::map<unsigned long, unsigned long>::iterator it = m_postDelayTimer.find(skill);
	unsigned long now = timeGetTime();
	if (it == m_postDelayTimer.end())
	{
		m_postDelayTimer.insert(std::make_pair(skill, GetPostDelayTime(skill) + now));
		return;
	}
	it->second = GetPostDelayTime(skill) + now;
}

// OFFSET: 0x0054DED1
// FUNCTION: fn_07103
void CNPCSkill::ProcessPostDelayTimer()
{
	unsigned long now = timeGetTime();
	for (std::map<unsigned long, unsigned long>::iterator it = m_postDelayTimer.begin(); it != m_postDelayTimer.end(); ++it)
	{
		if (now >= it->second)
			it->second = 0;
	}
}

// OFFSET: 0x0054DEA2
// FUNCTION: fn_07102
void CNPCSkill::ProcessFSMReleaseTime()
{
	if (m_fsmReleaseTime != 0 && m_fsmReleaseTime < timeGetTime())
	{
		m_npc->m_isFSMDependent = 1;
		m_isSkillUsing = 0;
		m_isNoDispel = 0;
		m_fsmReleaseTime = 0;
	}
}

// OFFSET: 0x0054E56C
// FUNCTION: fn_07105
void CNPCSkill::ResetAttackedState()
{
	m_npc->SetRudeAttacked(false, 0);
	m_npc->SetRangedAttacked(false, 0);
	m_npc->m_attackedSkillID = 0;
	m_npc->m_isMagicLocked = 0;
	ResetTriggerValue();
}

// OFFSET: 0x0054C715
// FUNCTION: fn_07083
void CNPCSkill::ForceUseSkill(unsigned short skill, int aid, int delay, int chatNo)
{
	CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
	if (typeInfo == NULL)
		return;
	CancelSkill(1);
	m_lastSkillTime = timeGetTime();
	m_emoticon = -1;
	m_aiType = -1;
	m_chatNo = chatNo == 0 ? -1 : chatNo;
	m_isNoDispel = 1;
	unsigned long id = m_npc->GetAccountID();
	int x = m_npc->m_pathInfo.m_moveInfo.xPos;
	int y = m_npc->m_pathInfo.m_moveInfo.yPos;
	m_npc->m_npcUpdater.StopMove((short)x, (short)y, 0, false);
	StartUseSkill();
	if (delay > 0)
	{
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.property = typeInfo->GetProperty();
		ack.SKID = skill;
		ack.delayTime = delay;
		ack.targetID = id;
		ack.xPos = (short)x;
		ack.yPos = (short)y;
		ack.AID = id;
		m_npc->MultiCast((char*)&ack, 24);
		COMMAND_QUEUE cmd;
		cmd.commandID = USE_SKILL_IN;
		cmd.executionTime = timeGetTime() + delay;
		cmd.sender = id;
		cmd.par1 = skill;
		cmd.par2 = id;
		cmd.par3 = aid;
		cmd.par4 = x;
		cmd.par5 = y;
		m_npc->InsertCommand(&cmd);
		m_spellCastingSKID = skill;
	}
	else
	{
		OnUseSkill(skill, aid, id, x, y);
	}
}

// OFFSET: 0x0054C88A
// FUNCTION: fn_07084
void CNPCSkill::ForceUseSkill(unsigned long aid, unsigned short skill, int level, int delay, int chatNo)
{
	CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
	if (typeInfo == NULL)
		return;
	CancelSkill(1);
	m_lastSkillTime = timeGetTime();
	m_emoticon = -1;
	m_aiType = -1;
	m_chatNo = chatNo == 0 ? -1 : chatNo;
	m_isNoDispel = 1;
	unsigned long id = m_npc->GetAccountID();
	int x = m_npc->m_pathInfo.m_moveInfo.xPos;
	int y = m_npc->m_pathInfo.m_moveInfo.yPos;
	m_npc->m_npcUpdater.StopMove((short)x, (short)y, 0, false);
	StartUseSkill();
	if (delay > 0)
	{
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.property = typeInfo->GetProperty();
		ack.SKID = skill;
		ack.delayTime = delay;
		ack.targetID = aid;
		ack.xPos = (short)x;
		ack.yPos = (short)y;
		ack.AID = id;
		m_npc->MultiCast((char*)&ack, 24);
		COMMAND_QUEUE cmd;
		cmd.commandID = USE_SKILL_IN;
		cmd.executionTime = timeGetTime() + delay;
		cmd.sender = id;
		cmd.par1 = skill;
		cmd.par2 = aid;
		cmd.par3 = level;
		cmd.par4 = x;
		cmd.par5 = y;
		m_npc->InsertCommand(&cmd);
		m_spellCastingSKID = skill;
	}
	else
	{
		OnUseSkill(skill, level, aid, x, y);
	}
}

// OFFSET: 0x0054C523
// FUNCTION: fn_07077
void CNPCSkill::AddPlayingSkill(unsigned long aid, int skill, int dx, int dy)
{
	m_PlayingSkillList.push_back(PlayingSkillInfo(aid, skill, dx, dy));
}

// OFFSET: 0x0054C64C
// FUNCTION: fn_07080
void CNPCSkill::DeletePlayingSkill(int aid)
{
	std::vector<PlayingSkillInfo>::iterator it = std::find(m_PlayingSkillList.begin(), m_PlayingSkillList.end(), aid);
	if (m_PlayingSkillList.end() != it)
		m_PlayingSkillList.erase(it);
	if (m_PlayingSkillList.empty())
		m_playingOwnerAID = 0;
}

// OFFSET: 0x0054E614
// FUNCTION: fn_07109
void CNPCSkill::SetPosPlayingSkill(short x, short y)
{
	for (std::vector<PlayingSkillInfo>::iterator it = m_PlayingSkillList.begin(); it != m_PlayingSkillList.end(); ++it)
	{
		CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(it->AID, 3);
		if (character != NULL)
			character->OnMsg(NULL, character, CM_MOVE_STOP, x + it->DeltaPosX, y + it->DeltaPosY, 1, MSGpar::CVar());
	}
	if (m_playingOwnerAID != 0)
	{
		CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(m_playingOwnerAID, 3);
		if (character != NULL)
			character->OnMsg(NULL, character, CM_MOVE_STOP, x, y, 1, MSGpar::CVar());
	}
}

// OFFSET: 0x0054C68E
// FUNCTION: fn_07081
void CNPCSkill::DestroyPlayingSkill()
{
	for (std::vector<PlayingSkillInfo>::iterator it = m_PlayingSkillList.begin(); it != m_PlayingSkillList.end(); ++it)
	{
		CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(it->AID, 3);
		if (character != NULL)
			character->OnMsg(NULL, character, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
	}
	m_PlayingSkillList.clear();
	m_playingOwnerAID = 0;
}

// OFFSET: 0x0054DBC0
// FUNCTION: fn_07100
void CNPCSkill::OnUseGroundSkill(int skill, int in_xPos, int in_yPos, int a, int b)
{
	CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)skill);
	if (typeInfo != NULL && typeInfo->GetType() == 2)
	{
		int skClass = g_skillTypeInfoMgr.GetSKClass(skill);
		if (skClass == 1 || skClass == 3)
		{
			m_spellCastingSKID = 0;
			if (m_emoticon != -1)
			{
				m_npc->OnEmotion(m_emoticon);
				m_emoticon = -1;
			}
			if (m_chatNo != -1)
			{
				unsigned long flag;
				const char* chat = g_npcAddSkillInfo.GetNPCChat(m_chatNo, flag);
				if (chat != NULL)
					m_npc->Chat(chat, flag);
				m_chatNo = -1;
			}
			MSG_TYPE1_TWODWORD pos;
			pos.data1 = in_xPos;
			pos.data2 = in_yPos;
			g_skillTypeInfoMgr.SendMsg(m_npc, skill, SM_USE_SKILL, a, b, (int)&pos, MSGpar::CVar());
			EndUseSkill((unsigned short)skill);
			if (m_aiType != -1)
			{
				m_npc->m_npcType = (unsigned char)m_aiType;
				m_npc->m_npcStateUpdater.SetFSM(g_fsmMgr.GetFSM(m_aiType));
				m_npc->SetCurrentFSMState(0);
			}
		}
		else
			m_npc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcskill.cpp", 1288, 4, timeGetTime());
	}
	else
		m_npc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcskill.cpp", 1280, 4, timeGetTime());
}

// ASB6 0x4fab60
// OFFSET: 0x0054E5A1
// FUNCTION: fn_07106
void CNPCSkill::ResetMillenniumShield()
{
	if (m_millenniumShieldList.empty())
		return;
	m_millenniumShieldList.clear();
	NotifyMillenniumShieldCount();
}

// ASB6 0x4fab78
// OFFSET: 0x0054C4DB
// FUNCTION: fn_07076
void CNPCSkill::AddMillenniumShield(int in_Num)
{
	for (int i = 0; i < in_Num; ++i)
	{
		MILLENNIUMSHIELD shield;
		shield.hp = 1000;
		shield.time = timeGetTime() + 180000;
		m_millenniumShieldList.push_back(shield);
	}
	NotifyMillenniumShieldCount();
}

// ASB6 0x4fabe7, called by CNPCUpdater::CheckState
// OFFSET: 0x0054E793
// FUNCTION: fn_07114
void CNPCSkill::UpdateMillenniumShield()
{
	bool erased = false;
	unsigned long now = timeGetTime();
	std::list<MILLENNIUMSHIELD>::iterator it = m_millenniumShieldList.begin();
	while (it != m_millenniumShieldList.end())
	{
		if (it->time < now)
		{
			it = m_millenniumShieldList.erase(it);
			erased = true;
		}
		else
		{
			++it;
		}
	}
	if (erased == true)
		NotifyMillenniumShieldCount();
}

// ASB6 0x4fac35
// OFFSET: 0x0054DA9C
// FUNCTION: fn_07098
void CNPCSkill::NotifyMillenniumShieldCount()
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;  // ZC_MILLENNIUMSHIELD
		unsigned long AID;
		short num;
		short state;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
	packet.AID = m_npc->GetAccountID();
	packet.num = (short)m_millenniumShieldList.size();
	packet.state = 0;
	m_npc->MultiCast((char*)&packet, sizeof(packet));
}

// ASB6 0x4fac81: true (no damage is left) while there is a shield
// OFFSET: 0x0054C5FD
// FUNCTION: fn_07079
bool CNPCSkill::DamageToMillenniumShield(int in_Damage)
{
	if (m_millenniumShieldList.empty())
		return false;
	std::list<MILLENNIUMSHIELD>::iterator shield = m_millenniumShieldList.begin();
	if ((shield->hp -= in_Damage) < 0)
	{
		m_millenniumShieldList.erase(shield);
		NotifyMillenniumShieldCount();
		m_npc->SetHandicapState(BODY_STUN, m_npc, 1000, 0, 1000, 0, 0);
	}
	return true;
}

