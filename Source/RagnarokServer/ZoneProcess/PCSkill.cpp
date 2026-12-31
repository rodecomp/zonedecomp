// CPCSkill (pcskill41, #219): a player's skills, warp memo, star places, item making, playing skills and the
// Millennium Shield / Force of Vanguard counters.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PCSkillIncludes.h"
#include "CVarLenPacketPtr.h"



// PCSkill.cpp part 1: IsFirstJob, Skill3rd::GetAttr/Update, CPCSkill ctor/dtor and Init through
// CheckAllEnableSkill. Logic from the 2005 reference, checked against the base build decompile.
#include "SKILLINFO.h"
#include "MAKABLEITEM_INFO.h"
#include "CSmeltingSystem.h"
#include "ItemLog.h"
#include "ThreadText.h"
extern CItemLog g_itemLog;
#include "AsyncDBWork/Skill3rdDeleteADBWork.h"
#include "AsyncDBWork/CLoadWarpInfoADBWork.h"
#include "AsyncDBWork/ChangeJobADBWork.h"
#include "PACKET_ZC_STARSKILL.h"
#define g_characterMgr (*CCharacterMgr::GetObj())
#include "Skills/SK_RA_RESEARCHTRAP.h"
#include "MakerRankMgr.h"
#include "NpcHomun.h"


#pragma pack(push, 1)

struct P1_SKILLINFO_PACKET  // ZC_ADD_SKILL (0x111) and ZC_SKILLINFO_UPDATE2-like (0x147)
{
	short PacketType;
	SKILLINFO data;
};


struct P1_SKILLINFO_UPDATE  // ZC_SKILLINFO_UPDATE (0x10e)
{
	short PacketType;
	unsigned short SKID;
	short level;
	short spcost;
	short attackRange;
	bool upgradable;
};

struct P1_SKILLINFO_DELETE  // ZC_SKILLINFO_DELETE (0x441)
{
	short PacketType;
	unsigned short SKID;
};

struct P1_STARPLACE  // ZC_STARPLACE (0x253)
{
	short PacketType;
	char which;
};

struct P1_SKILLINFO_LIST_HEADER  // ZC_SKILLINFO_LIST (0x10f)
{
	short PacketType;
	short PacketLength;
};
#pragma pack(pop)

namespace
{
union SKILLDATA
{
	int value;
	struct
	{
		int SKID : 16;
		int level : 8;
	};
};

union SKILLDATA_RESET
{
	struct
	{
		/* 0000 */ short SKID;
		/* 0002 */ short level;
	};
	/* 0000 */ int value;
};

// the plus attack range bonus applies to these skills (Arrow Shower, Double Strafe, Charge Arrow, Blitz Beat, Spear
// Stab-like range skills): the decompile lists 0x2f, 0x2e, 499, 0x81, 0x94
__forceinline bool P1_IsPlusAttRangeSkill(unsigned short in_SKID)
{
	switch (in_SKID)
	{
	case SKID_AC_DOUBLE:
	case SKID_AC_SHOWER:
	case SKID_HT_BLITZBEAT:
	case SKID_AC_CHARGEARROW:
	case SKID_BA_MUSICALSTRIKE:
	case SKID_DC_THROWARROW:
	case SKID_CG_ARROWVULCAN:
	case SKID_HT_POWER:
		return true;
	}
	return false;
}
}

// OFFSET: 0x006BADAD
// FUNCTION: fn_17408
inline bool IsFirstJob(int job)
{
	int pureJob = GetPureJob(job);
	if (pureJob >= 0 && pureJob <= 6)
		return true;
	if (pureJob >= 0x17 && (pureJob <= 0x19 || pureJob == JT_TAEKWON || pureJob == JT_DO_SUMMONER))  // 4218: the Doram
		return true;
	return false;
}

// OFFSET: 0x006701ED
// FUNCTION: fn_15539
inline int Skill3rd::GetAttr(int in_SKID)
{
	if (in_SKID == SKID_NV_BASIC)
		return 1;

	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(static_cast<unsigned short>(in_SKID));
	if (ti == NULL)
		return 0;

	if (ti->IsEventSkill())
		return 2;
	return 0;
}

// OFFSET: 0x00672608
// FUNCTION: fn_15611
inline void Skill3rd::Update(CPC* in_cpPlayer, CSkill3rdUpdateADBWork::enumAferAction in_AfterAction, int in_SKID, PC_SKILL_INFO* in_pInfo)
{
	CSkill3rdUpdateADBWork* work = new(std::nothrow) CSkill3rdUpdateADBWork(in_cpPlayer->GetAccountID(), in_cpPlayer->GetCharacterID(), in_AfterAction);
	if (work == NULL)
		return;

	const int attr = GetAttr(in_SKID);
	const unsigned long now = timeGetTime();
	const unsigned long endTime = in_cpPlayer->m_pcSkill.m_coolTimes.GetEndTime(in_SKID);
	int remainMS;
	if (endTime > now)
		remainMS = endTime - now;
	else
		remainMS = 0;
	work->Init(in_SKID, in_pInfo->level, in_cpPlayer->m_pcSkill.m_coolTimes.GetTotalTime(in_SKID), remainMS, attr, in_pInfo->Data);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		// only a skill still on cooldown needs saving at logout
		in_pInfo->bDBupdateWhenLogout = true;
		delete work;
		return;
	}
	in_cpPlayer->SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
}

// OFFSET: 0x00705DFA
// FUNCTION: fn_19493
CPCSkill::CPCSkill()
{
}

// OFFSET: 0x0070604D
// FUNCTION: fn_19498
CPCSkill::~CPCSkill()
{
}

// OFFSET: 0x007095ED
// FUNCTION: fn_19554
void CPCSkill::Init(bool in_bFirst)
{
	Reset(in_bFirst);
}

// OFFSET: 0x0070BC4E
// FUNCTION: fn_19588
void CPCSkill::Reset(bool in_bFirst)
{
	m_warpXPos = 0;
	m_warpYPos = 0;
	m_encoreSKID = 0;
	m_encoreSkLevel = 0;
	m_warpExpireTime = 0;
	m_warpSize = 0;
	m_plusItemWeight = 0;
	m_sanctuaryCnt = 0;
	m_stormGustCnt = 0;
	m_playSkillCount = 0;
	m_warpCount = 0;
	m_playStartedTime = 0;
	m_graffitiAID = 0;
	m_partnerAID = 0;
	m_isEncoreSkill = 0;
	m_pc = NULL;
	memset(m_talkBoxContents, 0, sizeof(m_talkBoxContents));
	memset(m_graffitiContents, 0, sizeof(m_graffitiContents));
	memset(m_fireWallCount, 0, sizeof(m_fireWallCount));
	memset(m_monsterCreatedBySkill, 0, sizeof(m_monsterCreatedBySkill));
	m_skill.erase(m_skill.begin(), m_skill.end());
	m_disposableSkill.clear();
	m_dynamicSkill.erase(m_dynamicSkill.begin(), m_dynamicSkill.end());
	m_warpInfo.erase(m_warpInfo.begin(), m_warpInfo.end());
	m_spellCastingSKID = 0;
	m_spellCastingSKLevel = 0;
	if (!in_bFirst)
		m_isSkillLoaded = 0;
	m_specialZoneList.clear();
	m_spiritsTime.clear();
	m_skillCondition = 0;
	m_abracadabraSKID = 0;
	m_plusItemWeightBySkill = 0;
	m_bCallPartner = 0;
	m_limitedSkill.erase(m_limitedSkill.begin(), m_limitedSkill.end());
	m_limitedSkill.clear();
	m_GDMasterParamList.clear();
	ResetMillenniumShield();
	m_forceOfVanguard.clear();
	m_SkillFakeTypeList.clear();
	m_charmsTime.clear();
	m_spiritsTime.clear();  // again, as in the base
	m_spiritsType = 0;
	m_playSkillGroupAID = 0;
	m_weaponMasterAID = 0;
	m_notifiedSouls = 0;
	m_soulsCheckTime = 0;
	m_soulsTime.clear();
}

// FOLDED: fn_14556
void CPCSkill::SetMyOwner(CPC* in_pc)
{
	m_pc = in_pc;
}

// the owner setters and the hire control's Init, folded into PCSkill.obj by the base build's linker (same body: store the pointer)
// FOLDED: fn_01718
void CPCClientUpdater::SetMyOwner(CPC* in_pc)
{
	m_pc = in_pc;
}

// FOLDED: fn_01718
void CPCPacketHandler::SetMyOwner(CPC* in_pc)
{
	m_pc = in_pc;
}

// OFFSET: 0x0069CC69
// FUNCTION: fn_16867
void CPCHireItemCtrl::Init(CPC* in_cpOwner)
{
	m_cpMyOwnerPC = in_cpOwner;
}

// FOLDED: fn_01712
unsigned long CPCSkill::GetWarpExpireTime()
{
	return m_warpExpireTime;
}

// OFFSET: 0x007095DF
// FUNCTION: fn_19551
int CPCSkill::GetWarpSize()
{
	return m_warpSize;
}

void CPCSkill::SetWarpXPos(short in_xPos)
{
	m_warpXPos = in_xPos;
}

void CPCSkill::SetWarpYPos(short in_yPos)
{
	m_warpYPos = in_yPos;
}

void CPCSkill::SetWarpExpireTime(unsigned long in_time)
{
	m_warpExpireTime = in_time;
}

// OFFSET: 0x007095E3
// FUNCTION: fn_19552
short CPCSkill::GetWarpXPos()
{
	return m_warpXPos;
}

// OFFSET: 0x007095E8
// FUNCTION: fn_19553
short CPCSkill::GetWarpYPos()
{
	return m_warpYPos;
}

// OFFSET: 0x0070969F
// FUNCTION: fn_19556
int CPCSkill::IsConditionalSkill(unsigned short in_SKID)
{
	return g_skillTypeInfoMgr.IsConditionalSkill(m_pc->m_characterInfo.job, in_SKID);
}

// in_Level is the disposable level and in_Type the new type (the 2013 zone's PDB has the type first): the callers
// give the type 3 and the level, and the body stores them into type (+4) and disposableLevel (+0xc)
// OFFSET: 0x0070CB3F
// FUNCTION: fn_19621
void CPCSkill::UpdateSkillType(unsigned short in_SKID, int in_Type, unsigned long in_Level)
{
	PC_SKILL_INFO* info = GetSkill(in_SKID, 0);
	if (info == NULL)
		return;

	info->type = in_Type;
	info->disposableLevel = static_cast<int>(in_Level);
}

// OFFSET: 0x00706EE8
// FUNCTION: fn_19508
int CPCSkill::AddSkill(unsigned short in_SKID, PC_SKILL_INFO* in_pInfo, SKILLINFO* in_pSkillInfo, bool in_bNotify)
{
	PC_SKILL_INFO* old = GetSkill(in_SKID, 0);
	if (in_pInfo->type == 0 && old != NULL)
	{
		if (old->type == 4)
		{
			// a skill copied over by Plagiarism (0xe1) or Reproduce (0x8ed) is replaced by the learnt one
			PC_SKILL_INFO* plagiarism = GetSkill(SKID_RG_PLAGIARISM, 0);
			if (plagiarism != NULL)
			{
				SKILLDATA data;
				data.value = plagiarism->Data;
				if (data.SKID == in_SKID && data.level > 0)
				{
					const SKILLDATA_RESET reset = { 0, 0 };
					plagiarism->Data = reset.value;
					plagiarism->bDBupdateWhenLogout = true;
				}
			}
			PC_SKILL_INFO* reproduce = GetSkill(SKID_SC_REPRODUCE, 0);
			if (reproduce != NULL)
			{
				SKILLDATA data;
				data.value = reproduce->Data;
				if (data.SKID == in_SKID && data.level > 0)
				{
					const SKILLDATA_RESET reset = { 0, 0 };
					reproduce->Data = reset.value;
					reproduce->bDBupdateWhenLogout = true;
				}
			}
		}
		else if (old->type != 1)  // 0x706fc7: a skill that equipment gives may be learnt
		{
			return 0;
		}
	}

	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti == NULL)
		return 0;
	if (!(in_pInfo->type != 0 || in_SKID == SKID_NV_BASIC || in_SKID == SKID_SR_FLASHCOMBO_ATK_STEP4 || in_SKID == SKID_SYS_FIRSTJOBLV || in_SKID == SKID_SYS_SECONDJOBLV || in_SKID == SKID_SYS_THIRDJOBLV
		|| g_skillTypeInfoMgr.IsAvailableJob(m_pc->m_characterInfo.job, in_SKID) || ti->IsEventSkill()))
		return 0;

	if (in_pInfo->type == 2)
	{
		m_disposableSkill[in_SKID] = *in_pInfo;
		if (in_SKID == SKID_AL_TELEPORT)
			m_pc->OnDisableItemMove();

		// the base sends without checking in_pSkillInfo here
		P1_SKILLINFO_PACKET packet;
		packet.PacketType = HEADER_ZC_AUTORUN_SKILL;
		memcpy_s(&packet.data, sizeof(SKILLINFO), in_pSkillInfo, sizeof(SKILLINFO));
		m_pc->Send(sizeof(packet), (char*)&packet);
		return 0;
	}

	if (old == NULL)
	{
		m_skill[in_SKID] = *in_pInfo;
		if (in_bNotify)
			Skill3rd::Update(m_pc, CSkill3rdUpdateADBWork::AFTER_ACTION_NONE, in_SKID, in_pInfo);
	}
	else
	{
		*old = *in_pInfo;
		if (in_bNotify == true)
			Skill3rd::Update(m_pc, CSkill3rdUpdateADBWork::AFTER_ACTION_NONE, in_SKID, in_pInfo);
	}

	if (in_pSkillInfo != NULL && in_SKID != SKID_SYS_FIRSTJOBLV && in_SKID != SKID_SYS_SECONDJOBLV && in_SKID != SKID_SYS_THIRDJOBLV)
	{
		P1_SKILLINFO_PACKET packet;
		packet.PacketType = HEADER_ZC_ADD_SKILL;
		memcpy_s(&packet.data, sizeof(SKILLINFO), in_pSkillInfo, sizeof(SKILLINFO));
		if (IsConditionalSkill(in_SKID) == 1)
			packet.data.upgradable = false;
		m_pc->Send(sizeof(packet), (char*)&packet);
	}

	ApplyPassiveSkill(in_SKID, static_cast<unsigned short>(in_pInfo->level));
	return 1;
}

// OFFSET: 0x00707182
// FUNCTION: fn_19509
void CPCSkill::AddSkillFromItemServer(unsigned short in_SKID, int in_Level, unsigned long in_Flag, int in_Count)
{
	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti != NULL)
	{
		PC_SKILL_INFO* old = GetSkill(in_SKID, 0);
		if (in_Flag != 2 && old != NULL && old->type == 4)
		{
			PC_SKILL_INFO* plagiarism = GetSkill(SKID_RG_PLAGIARISM, 0);
			if (plagiarism != NULL && plagiarism->level > 0)
			{
				SKILLDATA data;
				data.value = plagiarism->Data;
				if (in_SKID == data.SKID && data.level > 0)
				{
					DeleteSkill(data.value, 0);
					NotifySkillInfoDelete(data.SKID);
					plagiarism->bDBupdateWhenLogout = true;
					const SKILLDATA_RESET reset = { 0, 0 };
					plagiarism->Data = reset.value;
				}
			}
			PC_SKILL_INFO* reproduce = GetSkill(SKID_SC_REPRODUCE, 0);
			if (reproduce != NULL)
			{
				SKILLDATA data;
				data.value = reproduce->Data;
				if (in_SKID == data.SKID && data.level > 0)
				{
					DeleteSkill(data.value, 0);
					NotifySkillInfoDelete(data.SKID);
					reproduce->bDBupdateWhenLogout = true;
					const SKILLDATA_RESET reset = { 0, 0 };
					reproduce->Data = reset.value;
				}
			}
		}

		const int level = ti->GetMaxLevel() < in_Level ? ti->GetMaxLevel() : in_Level;
		PC_SKILL_INFO info;
		info.type = static_cast<int>(in_Flag);
		info.orgDispLevel = level;
		info.disposableLevel = level;
		info.skillUseType = static_cast<short>(in_Count);
		old = GetSkill(in_SKID, 0);
		if (old != NULL)
		{
			info.level = old->level;
			info.typeBefore = old->type;
			info.count = old->count;
			info.isInDB = old->isInDB;
			if (in_Flag == 1)
			{
				if (info.level > level)
					info.disposableLevel = info.level;
				else if (old->disposableLevel > level)
					info.disposableLevel = old->disposableLevel;
			}
		}
		if (in_Flag == 1)
		{
			info.count++;
			DYNAMIC_SKILLINFO dynamic;
			dynamic.SKID = in_SKID;
			dynamic.orgDispLevel = level;
			m_dynamicSkill.push_back(dynamic);
		}

		SKILLINFO skillInfo = { 0 };
		skillInfo.SKID = in_SKID;
		if (in_Flag == 2)
			skillInfo.level = static_cast<short>(info.disposableLevel);
		else if (in_Flag == 1 && info.typeBefore == 2)
			skillInfo.level = static_cast<short>(level);
		else if (old != NULL && old->level != 0)
			skillInfo.level = static_cast<short>(old->level > in_Level ? old->level : in_Level);
		else
			skillInfo.level = static_cast<short>(in_Level);
		skillInfo.spcost = static_cast<short>(ti->GetSPCost(skillInfo.level));
		skillInfo.upgradable = false;
		int type = in_Count;
		if (type == -1)
			type = ti->GetType();
		skillInfo.type = type;
		memcpy_s(skillInfo.skillName, sizeof(skillInfo.skillName), ti->GetName(), sizeof(skillInfo.skillName));
		skillInfo.attackRange = static_cast<short>(ti->GetAttackRange(skillInfo.level));
		if (P1_IsPlusAttRangeSkill(in_SKID))
			skillInfo.attackRange += static_cast<short>(m_pc->m_characterInfo.plusAttRange);

		if (in_Flag == 1)
			AddSkill(in_SKID, &info, &skillInfo, false);
		else
			AddSkill(in_SKID, &info, &skillInfo, true);

		const unsigned long endTime = m_coolTimes.GetEndTime(in_SKID);
		if (endTime != 0)
		{
#pragma pack(push, 1)
			struct
			{
				short PacketType;
				unsigned short SKID;
				int remainMS;
				int totalMS;
			} packet;
#pragma pack(pop)
			packet.PacketType = 0xa3a;
			packet.SKID = in_SKID;
			packet.remainMS = (int)(endTime - timeGetTime());
			packet.totalMS = m_coolTimes.GetTotalTime(in_SKID);
			m_pc->Send(sizeof(packet), (char*)&packet);
		}
	}
}

// OFFSET: 0x007074C9
// FUNCTION: fn_19510
void CPCSkill::AddSkillFromNPCEvent(unsigned short in_SKID, int in_Level, int in_bNotify)
{
	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti != NULL)
	{
		PC_SKILL_INFO info;
		info.level = in_Level;
		info.type = in_bNotify;  // the third argument is the skill's type, as in the 2005 reference

		// every field is written (no memset); the name is copied with memcpy_s as in NotifyAllSkillInfo
		SKILLINFO skillInfo;
		memcpy_s(skillInfo.skillName, sizeof(skillInfo.skillName), ti->GetName(), sizeof(skillInfo.skillName));
		skillInfo.SKID = in_SKID;
		skillInfo.level = static_cast<short>(in_Level);
		skillInfo.spcost = static_cast<short>(ti->GetSPCost(skillInfo.level));
		skillInfo.type = ti->GetType();
		skillInfo.upgradable = false;
		skillInfo.attackRange = static_cast<short>(ti->GetAttackRange(skillInfo.level));
		if (P1_IsPlusAttRangeSkill(in_SKID))
			skillInfo.attackRange += static_cast<short>(m_pc->m_characterInfo.plusAttRange);

		AddSkill(in_SKID, &info, &skillInfo, true);
	}
}

// OFFSET: 0x00708204
// FUNCTION: fn_19524
void CPCSkill::DeleteSkill(unsigned short in_SKID, int in_bNotify)
{
	std::map<unsigned short, PC_SKILL_INFO>::iterator it;
	if (in_bNotify)
	{
		std::map<unsigned short, PC_SKILL_INFO>::iterator dit = m_disposableSkill.find(in_SKID);
		if (dit != m_disposableSkill.end())
		{
			m_disposableSkill.erase(dit);
			m_pc->OnEnableItemMove(1);
		}
		return;
	}

	it = m_skill.find(in_SKID);
	if (it == m_skill.end())
		return;

	PC_SKILL_INFO& info = it->second;
	switch (info.type)
	{
	case 1:
	case 2:
		info.count--;
		if (g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID) == NULL)
			return;

		if (info.count <= 0)
		{
			if (info.level == 0 && !g_skillTypeInfoMgr.IsAvailableJob(m_pc->m_characterInfo.job, in_SKID))
				m_skill.erase(it);
			else
				info.type = 0;
		}
		else if (info.type == 2)
		{
			info.type = info.typeBefore;
		}
		break;
	case 3:
		info.type = 0;
		break;
	case 4:
		m_skill.erase(it);
		break;
	default:
		m_skill.erase(it);
		if (in_SKID == SKID_ALL_INCCARRY)
			UpdatePlusItemWeightBySkill();
		break;
	}
}

// OFFSET: 0x0070AC27
// FUNCTION: fn_19574
void CPCSkill::LoadWarpInfo()
{
	CLoadWarpInfoADBWork* work = new(std::nothrow) CLoadWarpInfoADBWork(m_pc->GetAccountID(), m_pc->GetCharacterID(), 0);
	if (work == NULL)
		return;
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		delete work;
}

// OFFSET: 0x0070C85F
// FUNCTION: fn_19611
void CPCSkill::SetWarpInfo(const WARPPORTAL_INFO& in_Info)
{
	m_warpInfo.clear();
	for (int i = 0; i < 3; ++i)
	{
		if (in_Info.mapName[i] == NULL || in_Info.xPos[i] == 0 || in_Info.yPos[i] == 0)
			continue;

		WARP_POSITION pos;
		pos.xPos = in_Info.xPos[i];
		pos.yPos = in_Info.yPos[i];
		memcpy_s(pos.mapName, sizeof(pos.mapName), in_Info.mapName[i], sizeof(pos.mapName));
		m_warpInfo.push_back(pos);
	}
}

// OFFSET: 0x007095C5
// FUNCTION: fn_19550
int CPCSkill::GetWarpInfoXpos(char in_Index)
{
	return m_warpInfo[in_Index].xPos;
}

// OFFSET: 0x0070ABB5
// FUNCTION: fn_19573
void CPCSkill::LoadStarPlaceInfo()
{
	CLoadWarpInfoADBWork* work = new(std::nothrow) CLoadWarpInfoADBWork(m_pc->GetAccountID(), m_pc->GetCharacterID(), 1);
	if (work == NULL)
		return;
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		delete work;
}

// OFFSET: 0x0070C7CA
// FUNCTION: fn_19609
void CPCSkill::SetStarPlaceInfo(const WARPPORTAL_INFO& in_Info)
{
	m_warpInfo.clear();
	for (int i = 0; i < 3; ++i)
	{
		WARP_POSITION pos;
		pos.xPos = in_Info.xPos[i];
		pos.yPos = in_Info.yPos[i];
		memcpy_s(pos.mapName, sizeof(pos.mapName), in_Info.mapName[i], sizeof(pos.mapName));
		m_warpInfo.push_back(pos);
	}
}

// OFFSET: 0x007094AF
// FUNCTION: fn_19549
int CPCSkill::GetWarpInfo(WARPPORTAL_INFO* out_pInfo)
{
	memset(out_pInfo, 0, sizeof(WARPPORTAL_INFO));
	int count = 0;
	std::deque<WARP_POSITION>::iterator it;
	for (it = m_warpInfo.begin(); it != m_warpInfo.end() && count < 3; ++it, ++count)
	{
		memcpy_s(out_pInfo->mapName[count], sizeof(out_pInfo->mapName[count]), it->mapName, sizeof(out_pInfo->mapName[count]));
		out_pInfo->xPos[count] = it->xPos;
		out_pInfo->yPos[count] = it->yPos;
	}
	return count;
}

// OFFSET: 0x0070C244
// FUNCTION: fn_19598
int CPCSkill::SearchWarpList(char* in_mapName, short& out_x, short& out_y, int in_Index)
{
	int i = 0;
	std::deque<WARP_POSITION>::iterator it;
	for (it = m_warpInfo.begin(); it != m_warpInfo.end() && i < in_Index; ++it, ++i)
	{
		if (strncmp((*it).mapName, in_mapName, 16) == 0)
		{
			out_x = it->xPos;
			out_y = it->yPos;
			return 1;
		}
	}

	out_x = 0;
	out_y = 0;
	return 0;
}

// OFFSET: 0x0070CEF9
// FUNCTION: fn_19625
void CPCSkill::UpdateWarpList(char* in_mapName, short in_x, short in_y)
{
	std::deque<WARP_POSITION>::iterator it;
	for (it = m_warpInfo.begin(); it != m_warpInfo.end(); ++it)
	{
		if (strncmp((*it).mapName, in_mapName, 16) == 0)
		{
			it->xPos = in_x;
			it->yPos = in_y;
		}
	}
}

// OFFSET: 0x0070CC64
// FUNCTION: fn_19624
void CPCSkill::UpdateStarPlace(char* in_mapName, short in_Index)
{
	if (in_Index == 100)
	{
		// forget all three places
		for (int i = 0; i < 3; ++i)
		{
			if (m_warpInfo.size() < static_cast<unsigned int>(i + 1))
				continue;
			memcpy_s(m_warpInfo[i].mapName, 16, in_mapName, 16);
			m_warpInfo[i].xPos = 0;
			m_warpInfo[i].yPos = 0;
		}
	}
	else if (in_Index >= 200)
	{
		if (300 == in_Index)  // the names only
		{
			for (int i = 0; i < 3; ++i)
			{
				if (m_warpInfo.size() < static_cast<unsigned int>(i + 1))
					continue;
				memcpy_s(m_warpInfo[i].mapName, 16, in_mapName, 16);
			}
			return;
		}
		if (400 == in_Index)  // the monsters only
		{
			for (int i = 0; i < 3; ++i)
			{
				if (m_warpInfo.size() < static_cast<unsigned int>(i + 1))
					continue;
				m_warpInfo[i].xPos = 0;
				m_warpInfo[i].yPos = 0;
			}
			return;
		}
		// 200..202: the player feels the place; it is saved if still free
		if (in_Index > 202)
			return;
		if (m_warpInfo.size() < static_cast<unsigned int>(in_Index - 199))
			return;

		PACKET_ZC_STARSKILL packet;  // the base leaves monsterID unset
		packet.PacketType = HEADER_ZC_STARSKILL;
		packet.star = static_cast<unsigned char>(in_Index - 200);
		if (strcmp(m_warpInfo[in_Index - 200].mapName, "") != 0 && m_warpInfo[in_Index - 200].mapName != NULL)
		{
			memcpy_s(packet.mapName, sizeof(packet.mapName), m_warpInfo[in_Index - 200].mapName, 16);
			packet.result = 1;
			m_pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		}
		else
		{
			memcpy_s(packet.mapName, sizeof(packet.mapName), in_mapName, 16);
			memcpy_s(m_warpInfo[in_Index - 200].mapName, 16, in_mapName, 16);
			packet.result = 0;
			m_pc->OnShowEffect(0x1b0);
			m_pc->OnShowEffect(0x21f);
			m_pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		}
	}
	else
	{
		// 0..2: tell the player which map is their sun, moon or star place
		if (in_Index > 2 || in_Index < 0)
			return;
		if (m_warpInfo.size() < static_cast<unsigned int>(in_Index + 1))
			return;

		PACKET_ZC_STARSKILL packet;
		packet.PacketType = HEADER_ZC_STARSKILL;
		packet.star = static_cast<unsigned char>(in_Index);
		if (strcmp(m_warpInfo[in_Index].mapName, "") != 0 && m_warpInfo[in_Index].mapName != NULL)
		{
			memcpy_s(packet.mapName, sizeof(packet.mapName), m_warpInfo[in_Index].mapName, 16);
			packet.result = 1;
			m_pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		}
		else
		{
			P1_STARPLACE starPlace;
			starPlace.PacketType = HEADER_ZC_STARPLACE;
			starPlace.which = static_cast<char>(in_Index);
			m_pc->Send(sizeof(starPlace), reinterpret_cast<const char*>(&starPlace));
		}
	}
}

// OFFSET: 0x00709217
// FUNCTION: fn_19541
PC_SKILL_INFO* CPCSkill::GetSkill(unsigned short in_SKID, int in_bTotal)
{
	std::map<unsigned short, PC_SKILL_INFO>::iterator it;
	if (!in_bTotal)
	{
		std::map<unsigned short, PC_SKILL_INFO>::iterator dit = m_disposableSkill.find(in_SKID);
		if (dit != m_disposableSkill.end())
			return &dit->second;
	}

	it = m_skill.find(in_SKID);
	if (it != m_skill.end())
		return (PC_SKILL_INFO*)&it->second;
	return NULL;
}

// OFFSET: 0x00709268
// FUNCTION: fn_19542
short CPCSkill::GetSkillLevel(unsigned short in_SKID, int in_bTotal)
{
	std::map<unsigned short, PC_SKILL_INFO>::iterator it;
	if (!in_bTotal)
	{
		std::map<unsigned short, PC_SKILL_INFO>::iterator dit = m_disposableSkill.find(in_SKID);
		if (dit != m_disposableSkill.end())
			return static_cast<short>(dit->second.disposableLevel);
	}

	it = m_skill.find(in_SKID);
	if (it != m_skill.end())
	{
		if (it->second.type == 0)
			return static_cast<short>(it->second.level);
		if (!in_bTotal)
		{
			if (it->second.type == 4)
				return static_cast<short>(max(it->second.imitationLevel, it->second.level));
			return static_cast<short>(max(it->second.disposableLevel, it->second.level));
		}
		return static_cast<short>(it->second.level);
	}
	return 0;
}

// OFFSET: 0x007098C9
// FUNCTION: fn_19560
int CPCSkill::IsFirstSkill(unsigned short in_SKID)
{
	return IsFirstSkill(in_SKID, m_pc->m_characterInfo.job);
}

// OFFSET: 0x007098ED
// FUNCTION: fn_19561
bool CPCSkill::IsFirstSkill(const int in_SKID, const int in_Job)
{
	if (in_SKID > 1 && in_SKID < 54)
	{
		// the first job skills, except those a second job learns in its own tree
		switch (CPC::GetCategorySecondJob(in_Job))
		{
		case JT_PRIEST:
			if (in_SKID == SKID_MG_SRECOVERY || in_SKID == SKID_MG_SAFETYWALL)
				return false;
			break;
		case JT_CRUSADER:
			if (in_SKID == SKID_AL_CURE || in_SKID == SKID_AL_HEAL || in_SKID == SKID_AL_DP)
				return false;
			break;
		case JT_ROGUE:
			if (in_SKID == SKID_SM_SWORD || in_SKID == SKID_AC_VULTURE || in_SKID == SKID_AC_DOUBLE)
				return false;
			break;
		case JT_ALCHEMIST:
			if (in_SKID == SKID_SM_SWORD)
				return false;
			break;
		}
		return true;
	}
	if ((in_SKID >= 0x19b && in_SKID <= 0x1aa) || in_SKID == SKID_TK_MISSION || (in_SKID >= 500 && in_SKID <= 544))
		return true;
	if (in_SKID >= 0x221 && in_SKID <= 0x23b)
	{
		if (in_SKID != SKID_MB_WHITEPOTION && in_SKID != SKID_MB_MENTAL)
			return true;
	}
	else if (in_SKID >= 5018 && in_SKID <= 5058)

	{
		CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(static_cast<unsigned short>(in_SKID));
		if (ti != NULL && ti->IsEventSkill())
			return false;
		return true;
	}
	return false;
}

// OFFSET: 0x00709CCB
// FUNCTION: fn_19567
bool CPCSkill::IsSecondSkill(const int in_SKID, const int in_Job)
{
	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(static_cast<unsigned short>(in_SKID));
	if (ti != NULL && ti->IsEventSkill())
		return false;

	switch (CPC::GetCategorySecondJob(in_Job))
	{
	case JT_DO_SUMMONER:
	case JT_DO_SUMMONER_B:  // 0x709d65: the young Doram too
		return false;
	case JT_GUNSLINGER_B:
	case JT_GUNSLINGER:
		if (in_SKID >= 0x9f8 && in_SKID <= 0xa0d)
			return true;
		return false;
	case JT_PRIEST:
		if (in_SKID == SKID_MG_SRECOVERY || in_SKID == SKID_MG_SAFETYWALL)
			return true;
		break;
	case JT_CRUSADER:
		if (in_SKID == SKID_AL_CURE || in_SKID == SKID_AL_HEAL || in_SKID == SKID_AL_DP)
			return true;
		break;
	case JT_ROGUE:
		if (in_SKID == SKID_SM_SWORD || in_SKID == SKID_AC_VULTURE || in_SKID == SKID_AC_DOUBLE)
			return true;
		break;
	case JT_ALCHEMIST:
		if (in_SKID == SKID_SM_SWORD)
			return true;
		break;
	case JT_NINJA_B:
	case JT_NINJA:
		if (in_SKID >= 0xbb9 && in_SKID <= 0xbd5)
			return true;
		return false;
	case JT_TAEKWON_B:
	case JT_TAEKWON:
		if ((in_SKID >= 0x19b && in_SKID <= 0x1aa) || in_SKID == SKID_TK_MISSION)
			return false;
		break;
	case JT_STAR_B:
	case JT_LINKER_B:
	case JT_STAR:
	case JT_LINKER:
		if (in_SKID >= 0x1ab && in_SKID <= 0x1d8)
			return true;
		if (in_SKID == SKID_SL_HIGH)
			return true;
		if (in_SKID >= 0x23c && in_SKID <= 0x23f)
			return true;
		return false;
	default:
		break;
	}

	if (IsThirdSkill(static_cast<unsigned short>(in_SKID)))
		return false;
	if (IsFourthSkill(static_cast<unsigned short>(in_SKID)))
		return false;
	if ((in_SKID >= 0x36 && in_SKID <= 0x8d) || (in_SKID >= 0xd2 && in_SKID < 0x150e))
		return true;
	return false;
}

// OFFSET: 0x00709CA7
// FUNCTION: fn_19566
int CPCSkill::IsSecondSkill(unsigned short in_SKID)
{
	return IsSecondSkill(in_SKID, m_pc->m_characterInfo.job);
}

// OFFSET: 0x007099DE
// FUNCTION: fn_19562
int CPCSkill::IsFourthSkill(unsigned short in_SKID)
{
	return g_skillTypeInfoMgr.IsFourthSkill(in_SKID);
}

// OFFSET: 0x00709EA8
// FUNCTION: fn_19569
int CPCSkill::IsThirdSkill(unsigned short in_SKID)
{
	return g_skillTypeInfoMgr.IsThirdSkill(in_SKID);
}

// OFFSET: 0x007093DB
// FUNCTION: fn_19546
int CPCSkill::GetTotalFirstJobSkillLevel()
{
	int total = 0;
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		if (IsFirstSkill(it->first))
			total += it->second.level;
	}
	return total;
}

// OFFSET: 0x00709422
// FUNCTION: fn_19547
int CPCSkill::GetTotalSecondJobSkillLevel()
{
	int total = 0;
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		if (IsSecondSkill(it->first))
			total += it->second.level;
	}
	return total;
}

// OFFSET: 0x00709469
// FUNCTION: fn_19548
int CPCSkill::GetTotalThirdJobSkillLevel()
{
	int total = 0;
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		if (IsThirdSkill(it->first))
			total += it->second.level;
	}
	return total;
}

// 0x429e8d, name ours: OnResetSkill3rdAfter adds it as the fourth one
// FOLDED: fn_01346
int CPCSkill::GetTotalNextJobSkillLevel()
{
	return 0;
}

// OFFSET: 0x0070BE9E
// FUNCTION: fn_19590
void CPCSkill::ResetFirstJobSkillLevel()
{
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		if (!IsFirstSkill(it->first))
			continue;

		if (g_skillTypeInfoMgr.GetType(it->first) == 0)
			g_skillTypeInfoMgr.SendMsg(m_pc, it->first, SM_RESET_SKILL, it->second.level, 0, 0, MSGpar::CVar());
		it->second.level = 0;
		ApplyPassiveSkill(it->first, (unsigned short)it->second.level);
		ApplyPassiveSkillByReset(it->first);
	}
}

// OFFSET: 0x00709E89
// FUNCTION: fn_19568
static bool IsPassiveTakenBack(int in_SKID)  // 0x709e89, name ours
{
	switch (in_SKID)
	{
	case SKID_PR_MACEMASTERY:
	case SKID_RG_PLAGIARISM:
	case SKID_SA_AUTOSPELL:
		return true;
	}
	return false;
}

// OFFSET: 0x0070BF8C
// FUNCTION: fn_19594
void CPCSkill::ResetSecondJobSkillLevel()
{
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		if (!IsSecondSkill(it->first))
			continue;

		if (IsPassiveTakenBack(it->first) == true)
			g_skillTypeInfoMgr.SendMsg(m_pc, it->first, SM_RESET_SKILL, it->second.level, 0, 0, MSGpar::CVar());
		else
		if (g_skillTypeInfoMgr.IsSkillCategory(it->first, 3) == 0)
			it->second.level = 0;
		else
			g_skillTypeInfoMgr.SendMsg(m_pc, it->first, SM_USE_SKILL, 0, 0, 0, MSGpar::CVar());
		ApplyPassiveSkill(it->first, 0);
		it->second.level = 0;
		ApplyPassiveSkillByReset(it->first);
	}
}

// OFFSET: 0x0070C1A3
// FUNCTION: fn_19597
void CPCSkill::ResetThirdJobSkillLevel()
{
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		if (!IsThirdSkill(it->first))
			continue;

		it->second.level = 0;
		const unsigned short& SKID = it->first;
		if (g_skillTypeInfoMgr.GetType(SKID) == 0 || SKID == SKID_SC_REPRODUCE)
			g_skillTypeInfoMgr.SendMsg(m_pc, SKID, SM_RESET_SKILL, it->second.level, 0, 0, MSGpar::CVar());
		ApplyPassiveSkill(SKID, static_cast<unsigned short>(it->second.level));
		ApplyPassiveSkillByReset(it->first);
	}
}

// OFFSET: 0x0070938A
// FUNCTION: fn_19544
int CPCSkill::GetSkillType(unsigned short in_SKID)
{
	std::map<unsigned short, PC_SKILL_INFO>::iterator it;
	std::map<unsigned short, PC_SKILL_INFO>::iterator dit = m_disposableSkill.find(in_SKID);
	if (dit != m_disposableSkill.end())
		return dit->second.type;

	it = m_skill.find(in_SKID);
	if (it != m_skill.end())
		return it->second.type;
	return -1;
}

// OFFSET: 0x007092EB
// FUNCTION: fn_19543
short CPCSkill::GetSkillRange(unsigned short in_SKID, short in_Level)
{
	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti != NULL)
	{
		unsigned short referSKID = ti->GetReferSKRNG();
		if (referSKID != 0)
			return g_skillTypeInfoMgr.GetAttackRange(referSKID, GetSkillLevel(referSKID, 0));

		short range = ti->GetAttackRange(in_Level);
		const int flag = ti->GetFlag();
		if (flag & 0x20)
			range += static_cast<short>(m_pc->m_characterInfo.plusAttRange);
		if (flag & 0x80)
			range += static_cast<short>(SK_RA_RESEARCHTRAP::GetTrapPlusRange(GetSkillLevel(SKID_RA_RESEARCHTRAP, 0)));
		return range;
	}
	return 0;
}

// OFFSET: 0x00707DCC
// FUNCTION: fn_19517
void CPCSkill::ApplyPassiveSkill(unsigned short in_SKID, unsigned short in_Level)
{
	if (in_Level >= 1 && g_skillTypeInfoMgr.GetType(in_SKID) == 0)
		g_skillTypeInfoMgr.SendMsg(m_pc, in_SKID, SM_USE_SKILL, in_Level, 0, 0, MSGpar::CVar());

	switch (in_SKID)
	{
	case SKID_AL_WARP:
		LoadWarpInfo();
		break;
	case SKID_RG_PLAGIARISM:
	{
		PC_SKILL_INFO* plagiarism = GetSkill(SKID_RG_PLAGIARISM, 0);
		if (plagiarism == NULL)
			break;
		SKILLDATA data;
		data.value = plagiarism->Data;
		if (in_Level > 0)
		{
			if (data.SKID == 0)
				break;
			if (data.level == 0)
				break;
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_SKILL_ADDIMITATION3rd, data.SKID, data.level, 0xe1, MSGpar::CVar());
		}
		else
		{
			PC_SKILL_INFO* copiedSkill = GetSkill(static_cast<unsigned short>(data.value), 0);
			if (copiedSkill == NULL || copiedSkill->type != 4)
				break;
			DeleteSkill(static_cast<unsigned short>(data.value), 0);
			NotifySkillInfoDelete(data.SKID);
			const SKILLDATA_RESET reset = { 0, 0 };
			plagiarism->Data = reset.value;
			plagiarism->bDBupdateWhenLogout = true;
		}
		break;
	}
	case SKID_SG_FEEL:
	case SKID_TK_MISSION:
	case SKID_MB_MISSION:
	case SKID_DA_ZENYRANK:
		LoadStarPlaceInfo();
		break;
	case SKID_SG_FUSION:
		m_pc->ResetEffectState(EFFECTSTATE_STAR2);
		break;
	case SKID_ALL_INCCARRY:
		UpdatePlusItemWeightBySkill();
		break;
	default:
		break;
	}
}

// OFFSET: 0x0070B752
// FUNCTION: fn_19581
void CPCSkill::NotifySkillInfo(unsigned short in_SKID, bool in_bAdd, int in_Level)
{
	PC_SKILL_INFO* skill = GetSkill(in_SKID, 1);
	if (skill == NULL)
		return;
	if (in_Level != 0 && skill->level < 1)
		return;

	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti == NULL)
		return;

	P1_SKILLINFO_UPDATE packet;
	packet.PacketType = HEADER_ZC_SKILLINFO_UPDATE;
	packet.SKID = in_SKID;
	const unsigned short level = static_cast<unsigned short>(skill->level);
	packet.level = level;
	packet.spcost = ti->GetSPCost(level);
	packet.attackRange = GetSkillRange(in_SKID, static_cast<short>(skill->level));
	if (P1_IsPlusAttRangeSkill(in_SKID))
	{
		const CharacterInfo* info = m_pc->GetCharacterInfo();
		packet.attackRange += static_cast<short>(info->plusAttRange);
	}

	if (!in_bAdd)
		packet.upgradable = ti->IsNextLevelUpgradable(static_cast<short>(skill->level), (char)m_pc->m_characterInfo.job);
	else
		packet.upgradable = true;

	m_pc->Send(sizeof(packet), (const char*)&packet);
	ApplyPassiveSkill(in_SKID, static_cast<unsigned short>(skill->level));
}

// OFFSET: 0x0070B878
// FUNCTION: fn_19582
void CPCSkill::NotifySkillInfoDelete(int in_SKID) const
{
	P1_SKILLINFO_DELETE packet = { 0 };
	packet.PacketType = HEADER_ZC_SKILLINFO_DELETE;
	packet.SKID = static_cast<unsigned short>(in_SKID);
	CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// SendSkillSelectList @ the base: every caller passes WHY_SC_AUTOSHADOWSPELL (LTCG folded it to 1); returns the list
// size whether or not the packet went out.
// OFFSET: 0x0070C3A5
// FUNCTION: fn_19600
int CPCSkill::SendSkillSelectList(const std::vector<int>& in_List, PACKET_ZC_SKILL_SELECT_REQUEST::enumWHY in_Why)
{
	std::vector<unsigned char> buffer;
	buffer.reserve(sizeof(PACKET_ZC_SKILL_SELECT_REQUEST) + in_List.size() * sizeof(unsigned short));
	buffer.assign(sizeof(PACKET_ZC_SKILL_SELECT_REQUEST), 0);

	int count = 0;
	for (std::vector<int>::const_iterator it = in_List.begin(); it != in_List.end(); ++it)
	{
		unsigned short SKID = static_cast<unsigned short>(*it);
		buffer.insert(buffer.end(), reinterpret_cast<unsigned char*>(&SKID), reinterpret_cast<unsigned char*>(&SKID) + sizeof(SKID));
		++count;
	}

	if (buffer.size() > 4)
	{
		PACKET_ZC_SKILL_SELECT_REQUEST* packet = reinterpret_cast<PACKET_ZC_SKILL_SELECT_REQUEST*>(&buffer[0]);
		packet->PacketType = HEADER_ZC_SKILL_SELECT_REQUEST;
		packet->PacketLength = static_cast<short>(buffer.size());
		packet->why = PACKET_ZC_SKILL_SELECT_REQUEST::WHY_SC_AUTOSHADOWSPELL;  // ASB7 0x70c444: always 1
		CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_SEND_PACKET, static_cast<unsigned short>(packet->PacketLength), (int)&buffer[0], 0, MSGpar::CVar());
	}
	return count;
}

// OFFSET: 0x0070B2FA
// FUNCTION: fn_19577
void CPCSkill::NotifyAllSkillInfo()
{
	CVarLenPacketPtr<P1_SKILLINFO_LIST_HEADER, 0x2500> packet;
	const short& job = m_pc->m_characterInfo.job;

	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		int SKID = it->first;
		if (SKID == SKID_SYS_FIRSTJOBLV || SKID == SKID_SYS_SECONDJOBLV)
			continue;
		if (SKID == SKID_SYS_THIRDJOBLV)
			continue;

		CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
		if (ti == NULL)
			continue;

		const PC_SKILL_INFO& info = it->second;
		SKILLINFO skillInfo = {0};
		memcpy_s(skillInfo.skillName, sizeof(skillInfo.skillName), ti->GetName(), sizeof(skillInfo.skillName));
		skillInfo.SKID = SKID;
		skillInfo.level = info.level;
		if (info.type == 1)
			skillInfo.level = info.orgDispLevel;  // 0x70b3b6
		if (info.type == 4)
			skillInfo.level = info.imitationLevel;
		skillInfo.spcost = ti->GetSPCost(skillInfo.level);
		skillInfo.type = ti->GetType();
		skillInfo.attackRange = GetSkillRange(skillInfo.SKID, skillInfo.level);
		skillInfo.upgradable = false;
		if (P1_IsPlusAttRangeSkill(skillInfo.SKID))
			skillInfo.attackRange += m_pc->m_characterInfo.plusAttRange;

		if (info.type == SKILLTYPE_PASSIVE)
		{
			if (IsConditionalSkill(skillInfo.SKID))
			{
				if (IsEnableSkill(skillInfo.SKID, job))
					skillInfo.upgradable = ti->IsNextLevelUpgradable(skillInfo.level, (char)job);
			}
			else
				skillInfo.upgradable = ti->IsNextLevelUpgradable(skillInfo.level, (char)job);
		}

		packet.add((unsigned char*)&skillInfo, sizeof(skillInfo));
	}

	const int size = packet.size();
	if ((unsigned int)size > sizeof(P1_SKILLINFO_LIST_HEADER))
	{
		packet->PacketType = HEADER_ZC_SKILLINFO_LIST;
		packet->PacketLength = (short)size;
		m_pc->Send(size, (const char*)packet);
	}
}

// OFFSET: 0x007096C1
// FUNCTION: fn_19557
int CPCSkill::IsEnableSkill(unsigned short in_SKID, short in_Level)
{
	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti == NULL)
		return 0;

	int jobLevel;
	m_pc->GetParameterValue(VAR_JOBLEVEL, jobLevel);

	std::map<unsigned short, int>* tree = g_skillTypeInfoMgr.GetLowerSkillTreeInfo(in_Level, in_SKID);
	if (tree == NULL)
		return 0;

	int needJobLevel = ti->GetAvailableJobLevel();
	int validJob = ti->GetAvailableJobLevel_ValidJob();
	if (needJobLevel != 0)
	{
		const int job = in_Level;
		if (validJob == job)
		{
			if (jobLevel < needJobLevel)
				return 0;
		}
		else
		{
			int myTier = 0;
			if (in_Level > 4251 && in_Level < 4300)
				myTier = 4;
			else if (static_cast<unsigned short>(in_Level - 0xfd6) <= 0x3a)
				myTier = 3;
			else if (IsSecondJob(job))
				myTier = 2;
			else if (IsFirstJob(job))
				myTier = 1;
			else if (static_cast<unsigned int>(job - 4239) <= 3)
				myTier = 3;

			int reqTier = 0;
			if (validJob > 4251 && validJob < 4300)
				reqTier = 4;
			else if (static_cast<unsigned short>(validJob - 0xfd6) <= 0x3a)
				reqTier = 3;
			else if (IsSecondJob(validJob))
				reqTier = 2;
			else if (IsFirstJob(validJob))
				reqTier = 1;
			else if (static_cast<unsigned int>(validJob - 4239) <= 3)
				reqTier = 3;

			if (myTier <= reqTier)
				return 0;
			if (reqTier == 3)
			{
				PC_SKILL_INFO* lastJobLevel = GetSkill(SKID_SYS_THIRDJOBLV, 0);
				if (lastJobLevel != NULL && lastJobLevel->Data < needJobLevel)
					return 0;
			}
			else if (reqTier == 2)
			{
				PC_SKILL_INFO* lastJobLevel = GetSkill(SKID_SYS_SECONDJOBLV, 0);
				if (lastJobLevel != NULL && lastJobLevel->Data < needJobLevel)
					return 0;
			}
			else if (reqTier == 1)
			{
				PC_SKILL_INFO* lastJobLevel = GetSkill(SKID_SYS_FIRSTJOBLV, 0);
				if (lastJobLevel != NULL && lastJobLevel->Data < needJobLevel)
					return 0;
			}
		}
	}

	for (std::map<unsigned short, int>::iterator it = tree->begin(); it != tree->end(); ++it)
	{
		if (GetSkillLevel(it->first, 1) < it->second)
			return 0;
	}
	return 1;
}

// OFFSET: 0x00707FBC
// FUNCTION: fn_19520
void CPCSkill::CheckAllEnableSkill()
{
	for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		if (GetSkillLevel(it->first, 0) == 0 && IsEnableSkill(it->first, m_pc->m_characterInfo.job))
			UpdateAvailableInfo(it->first, true);
	}
}

// CPCSkill part 2: the third-job skill DB load and save, skill level-up, warp memory, item weight,
// shop discount and over-charge, and the blacksmith making checks.

#include "MakerRankMgr.h"
#include "ITPMgr.h"
#include "ZoneProcessStuff.h"

bool IsFirstJob(int job);   // PCSkill.cpp (no source)
bool IsSecondJob(int job);  // PCPacketHandler.cpp (no source)

namespace Skill3rd
{
void Delete(int in_AID, int in_GID, int in_SKID);
}


#pragma pack(push, 1)
struct PCSKILL41_P2_PKT_ACK_REMEMBER_WARPPOINT  // 0x11e, 3 bytes
{
	short PacketType;
	unsigned char errorCode;
};

struct PCSKILL77_P2_PKT_SKILL_POSTDELAY_LIST  // 0x43e header, then SKILL_POSTDELAY entries
{
	short PacketType;
	short PacketLength;
};

struct PCSKILL77_P2_SKILL_POSTDELAY  // 6 bytes
{
	unsigned short SKID;
	unsigned long DelayTM;
};
#pragma pack(pop)

// OFFSET: 0x0070A5AB
// FUNCTION: fn_19572
bool CPCSkill::LoadSkill3rd_Parse(std::vector<CLogonPermitADBWork::CSkill3rdData::tagSkill>& in_List)
{
	if (in_List.empty())
		return false;

	CPC* const pc = m_pc;
	const short category = (short)CPC::GetCategorySecondJob(pc->m_characterInfo.job);
	const int AID = m_pc->GetAccountID();
	const int GID = m_pc->GetCharacterID();

	for (std::vector<CLogonPermitADBWork::CSkill3rdData::tagSkill>::iterator it = in_List.begin(); it != in_List.end(); ++it)
	{
		PC_SKILL_INFO info;
		info.level = it->Level;
		info.isInDB = true;
		info.Data = it->Data;
		info.type = 0;

		switch (it->ID)
		{
		case SKID_NV_TRICKDEAD:
			if (category != 0)
			{
				Skill3rd::Delete(AID, GID, it->ID, 3);
				continue;
			}
			break;
		case SKID_SM_MOVINGRECOVERY:
			if (category != 1 && category != 7 && category != 0xe)
			{
				Skill3rd::Delete(AID, GID, it->ID, 3);
				continue;
			}
			break;
		case SKID_WE_CALLALLFAMILY:
		case SKID_WE_ONEFOREVER:
		case SKID_WE_CHEERUP:
		case SKID_WE_BABY:
		case SKID_WE_CALLPARENT:
		case SKID_WE_CALLBABY:
			if (m_pc->m_familyInfo.familyIndex == 0)
				continue;
			if (info.level < 1)
				info.level = 1;
			break;
		}
		AddSkill((unsigned short)it->ID, &info, NULL, false);
	}

	int sppoint;
	m_pc->GetParameterValue(VAR_SPPOINT, sppoint);
	int skillPointTotal;
	m_pc->GetParameterValue(VAR_JOBLEVEL, skillPointTotal);

	if (category == 0xfce && (*CMakerRankMgr::GetObj()).GetMakerPower(m_pc->m_characterInfo.characterID, 2) == 1 && m_pc->m_characterInfo.clevel >= 0x5a)
	{
		AddSkillFromItemServer(SKID_TK_RUN, 10, 1, -1);
		AddSkillFromItemServer(SKID_TK_READYSTORM, 1, 1, -1);
		AddSkillFromItemServer(SKID_TK_STORMKICK, 7, 1, -1);
		AddSkillFromItemServer(SKID_TK_READYDOWN, 1, 1, -1);
		AddSkillFromItemServer(SKID_TK_DOWNKICK, 7, 1, -1);
		AddSkillFromItemServer(SKID_TK_READYTURN, 1, 1, -1);
		AddSkillFromItemServer(SKID_TK_TURNKICK, 7, 1, -1);
		AddSkillFromItemServer(SKID_TK_READYCOUNTER, 1, 1, -1);
		AddSkillFromItemServer(SKID_TK_COUNTER, 7, 1, -1);
		AddSkillFromItemServer(SKID_TK_DODGE, 1, 1, -1);
		AddSkillFromItemServer(SKID_TK_JUMPKICK, 7, 1, -1);
		AddSkillFromItemServer(SKID_TK_HPTIME, 10, 1, -1);
		AddSkillFromItemServer(SKID_TK_SPTIME, 10, 1, -1);
		AddSkillFromItemServer(SKID_TK_POWER, 5, 1, -1);
		AddSkillFromItemServer(SKID_TK_SEVENWIND, 7, 1, -1);
		AddSkillFromItemServer(SKID_TK_HIGHJUMP, 5, 1, -1);
		AddSkillFromItemServer(SKID_TK_MISSION, 1, 1, -1);
	}

	switch (category)
	{
	case 4:
		if (GetSkill(SKID_AL_TELEPORT, 0) == NULL)
		{
			const int n = skillPointTotal - sppoint - GetTotalFirstJobSkillLevel() - 1;
			PC_SKILL_INFO info;
			info.type = 0;
			info.level = 0;
			if ((unsigned int)n <= 2)
				info.level = n;
			AddSkill(SKID_AL_TELEPORT, &info, NULL, true);
		}
		break;
	case 5:
	case 10:
		if (GetSkill(SKID_MC_IDENTIFY, 0) == NULL)
		{
			PC_SKILL_INFO info;
			info.type = 0;
			info.level = 0;
			AddSkill(SKID_MC_IDENTIFY, &info, NULL, true);
		}
		break;
	case 8:
	case 15:
		if (GetSkill(SKID_AL_TELEPORT, 0) == NULL)
		{
			PC_SKILL_INFO info;
			info.type = 0;
			info.level = 0;
			if (GetSkillLevel(SKID_AL_RUWACH, 0) >= 1)
				info.level = 2;
			AddSkill(SKID_AL_TELEPORT, &info, NULL, true);
		}
		break;
	case 0x17:
	case 0x105e:
		if (GetSkill(SKID_NV_BASIC, 0) == NULL)
		{
			PC_SKILL_INFO info;
			info.type = 0;
			info.level = 9;
			AddSkill(SKID_NV_BASIC, &info, NULL, true);
		}
		break;
	}

	if (m_pc->m_familyInfo.familyIndex != 0)
	{
		if (m_pc->m_familyInfo.baby == m_pc->GetCharacterID())
		{
			if (GetSkill(SKID_WE_CALLPARENT, 0) == NULL)
				AddSkillFromNPCEvent(0x199, 1, 0);
			if (GetSkill(SKID_WE_BABY, 0) == NULL)
				AddSkillFromNPCEvent(0x198, 1, 0);
			if (GetSkill(SKID_WE_CHEERUP, 0) == NULL)
				AddSkillFromNPCEvent(5065, 1, 0);
		}
		else
		{
			if (GetSkill(SKID_WE_CALLBABY, 0) == NULL)
				AddSkillFromNPCEvent(0x19a, 1, 0);
		}
	}

	// 0x70aa55: a Summoner always has this one
	if (GetPureJob(pc->m_characterInfo.job) == JT_DO_SUMMONER && GetSkill(SKID_SR_FLASHCOMBO_ATK_STEP4, 0) == NULL)
	{
		PC_SKILL_INFO info;
		info.level = 1;
		info.type = 0;
		AddSkill(SKID_SR_FLASHCOMBO_ATK_STEP4, &info, NULL, true);
	}
	std::map<unsigned short, std::map<unsigned short, int> >* available = g_skillTypeInfoMgr.GetAllAvailableSkill(pc->m_characterInfo.job);
	if (available != NULL)
	{
		for (std::map<unsigned short, std::map<unsigned short, int> >::iterator it = available->begin(); it != available->end(); ++it)
		{
			const unsigned short SKID = it->first;
			if (GetSkill(SKID, 0) != NULL)
				continue;
			PC_SKILL_INFO info;
			info.level = 0;
			info.type = 0;
			AddSkill(SKID, &info, NULL, true);
		}
	}

	PC_SKILL_INFO* stored = GetSkill(SKID_SC_REPRODUCE, 0);
	if (stored != NULL)
	{
		SKILLDATA data;
		data.value = stored->Data;
		if (data.SKID != 0 && data.level != 0)
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_SKILL_ADDIMITATION3rd, data.SKID, data.level | 0xff00, 0x8ed, MSGpar::CVar());
	}

	if (!LoadSkill3rd_Correction())
		return false;

	NotifyAllSkillInfo();
	return true;
}

// OFFSET: 0x007098A8
// FUNCTION: fn_19559
static bool IsFirstJobNotNovice(int in_Job)
{
	const int job = GetPureJob(in_Job);
	if (job == JT_NOVICE || job == JT_NOVICE_H)
		return false;
	return IsFirstJob(in_Job);
}

// INLINED
inline bool IsStarEmperorOrSoulReaper(short in_Job)
{
	switch (in_Job)
	{
	case JT_STAR_EMPEROR:
	case JT_SOUL_REAPER:
	case JT_STAR_EMPEROR_B:
	case JT_SOUL_REAPER_B:
		return true;
	}
	return false;
}

// OFFSET: 0x00709FCA
// FUNCTION: fn_19571
bool CPCSkill::LoadSkill3rd_Correction()
{
	if ((unsigned short)(m_pc->m_characterInfo.job - 0xfd6) <= 0x3a)
	{
		PC_SKILL_INFO* firstJobLv = GetSkill(SKID_SYS_FIRSTJOBLV, 0);
		PC_SKILL_INFO* secondJobLv = GetSkill(SKID_SYS_SECONDJOBLV, 0);
		if (firstJobLv != NULL && secondJobLv != NULL)
		{
			const int total = GetTotalFirstJobSkillLevel() + GetTotalSecondJobSkillLevel() + GetTotalThirdJobSkillLevel();
			const int maxPoint = (firstJobLv->Data - 1) + (secondJobLv->Data - 1) + (m_pc->m_characterInfo.joblevel - 1);
			if (maxPoint >= total)
			{
				if (m_pc->m_characterInfo.sppoint != maxPoint - total)
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd3d,
						"sk point mismatch GID(%d) FirstJobSKlv(%d),SecondJobSKlv(%d),ThirdJobSKlv(%d),FirstJobLv(%d),SecondJobLv(%d),JobLv(%d) mysppoint(%d)",
						m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), GetTotalSecondJobSkillLevel(), GetTotalThirdJobSkillLevel(), firstJobLv->Data, secondJobLv->Data, m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.sppoint);
					m_pc->m_characterInfo.sppoint = (short)(maxPoint - total);
					if (m_pc->m_characterInfo.sppoint < 0)
						m_pc->m_characterInfo.sppoint = 0;
				}
			}
			else
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd4d,
					"sk point mismatch GID(%d) FirstJobSKlv(%d),SecondJobSKlv(%d),ThirdJobSKlv(%d),FirstJobLv(%d),SecondJobLv(%d),JobLv(%d)",
					m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), GetTotalSecondJobSkillLevel(), GetTotalThirdJobSkillLevel(), firstJobLv->Data, secondJobLv->Data, m_pc->m_characterInfo.joblevel);
				return false;
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd5a, "error found");
			return false;
		}
	}
	else if (IsSecondJob(m_pc->m_characterInfo.job))
	{
		PC_SKILL_INFO* firstJobLv = GetSkill(SKID_SYS_FIRSTJOBLV, 0);
		if (firstJobLv != NULL)
		{
			const int total = GetTotalFirstJobSkillLevel() + GetTotalSecondJobSkillLevel();
			const int jobLv = m_pc->m_characterInfo.joblevel;
			const int firstLv = firstJobLv->Data;
			const int maxPoint = firstLv - 2 + jobLv;
			if (maxPoint >= total)
			{
				if (m_pc->m_characterInfo.sppoint != maxPoint - total)
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd68,
						"sk point mismatch GID(%d) FirstJobSKlv(%d),SecondJobSKlv(%d),FirstJobLv(%d),JobLv(%d) mysppoint(%d)",
						m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), GetTotalSecondJobSkillLevel(), firstLv, jobLv, m_pc->m_characterInfo.sppoint);
					m_pc->m_characterInfo.sppoint = (short)(maxPoint - total);
					if (m_pc->m_characterInfo.sppoint < 0)
						m_pc->m_characterInfo.sppoint = 0;
				}
			}
			else
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd75,
					"sk point mismatch GID(%d) FirstJobSKlv(%d),SecondJobSKlv(%d),FirstJobLv(%d),JobLv(%d)",
					m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), GetTotalSecondJobSkillLevel(), firstLv, jobLv);
				return false;
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd7f, "error found");
			return false;
		}
	}
	else if (IsFirstJobNotNovice(m_pc->m_characterInfo.job))
	{
		const int total = GetTotalFirstJobSkillLevel();
		const int jobLv = m_pc->m_characterInfo.joblevel;
		const int maxPoint = jobLv - 1;
		if (maxPoint >= total)
		{
			if (m_pc->m_characterInfo.sppoint != maxPoint - total)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd8d,
					"sk point mismatch GID(%d) FirstJobSKlv(%d),JobLv(%d),mysppoint(%d)",
					m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), jobLv, m_pc->m_characterInfo.sppoint);
				m_pc->m_characterInfo.sppoint = (short)(maxPoint - total);
				if (m_pc->m_characterInfo.sppoint < 0)
					m_pc->m_characterInfo.sppoint = 0;
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xd9a,
				"sk point mismatch GID(%d) FirstJobSKlv(%d),JobLv(%d)",
				m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), jobLv);
			return false;
		}
	}
	else if (IsStarEmperorOrSoulReaper(m_pc->m_characterInfo.job))
	{
		PC_SKILL_INFO* firstJobLv = GetSkill(SKID_SYS_FIRSTJOBLV, 0);
		PC_SKILL_INFO* secondJobLv = GetSkill(SKID_SYS_SECONDJOBLV, 0);
		if (firstJobLv != NULL && secondJobLv != NULL)
		{
			const int total = GetTotalFirstJobSkillLevel() + GetTotalSecondJobSkillLevel() + GetTotalThirdJobSkillLevel();
			const int maxPoint = (firstJobLv->Data - 1) + (secondJobLv->Data - 1) + (m_pc->m_characterInfo.joblevel - 1);
			if (maxPoint < total)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xdb1,
					"sk point mismatch GID(%d) FirstJobSKlv(%d),SecondJobSKlv(%d),ThirdJobSKlv(%d),FirstJobLv(%d),SecondJobLv(%d),JobLv(%d)",
					m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), GetTotalSecondJobSkillLevel(), GetTotalThirdJobSkillLevel(), firstJobLv->Data, secondJobLv->Data, m_pc->m_characterInfo.joblevel);
				return false;
			}
			if (m_pc->m_characterInfo.sppoint != maxPoint - total)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xdbf,
						"2ndUpperExtended sk point mismatch GID(%d) FirstJobSKlv(%d),SecondJobSKlv(%d),ThirdJobSKlv(%d),FirstJobLv(%d),SecondJobLv(%d),JobLv(%d) mysppoint(%d)",
						m_pc->GetCharacterID(), GetTotalFirstJobSkillLevel(), GetTotalSecondJobSkillLevel(), GetTotalThirdJobSkillLevel(), firstJobLv->Data, secondJobLv->Data, m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.sppoint);
				m_pc->m_characterInfo.sppoint = (short)(maxPoint - total);
				if (m_pc->m_characterInfo.sppoint < 0)
					m_pc->m_characterInfo.sppoint = 0;
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xda9, "error found");
			return false;
		}
	}
	else
	{
		PC_SKILL_INFO* basic = GetSkill(SKID_NV_BASIC, 0);
		if (basic != NULL)
		{
			const int total = basic->level;
			const int jobLv = m_pc->m_characterInfo.joblevel;
			const int maxPoint = jobLv - 1;
			if (maxPoint >= total)
			{
				if (m_pc->m_characterInfo.sppoint != maxPoint - total)
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xddb,
						"sk point mismatch GID(%d) BASIC SKILL (%d),JobLv(%d),mysppoint(%d)",
						m_pc->GetCharacterID(), total, jobLv, m_pc->m_characterInfo.sppoint);
					m_pc->m_characterInfo.sppoint = (short)(maxPoint - total);
					if (m_pc->m_characterInfo.sppoint < 0)
						m_pc->m_characterInfo.sppoint = 0;
				}
			}
			else
			{
				basic->level = 0;
				m_pc->m_characterInfo.sppoint = (short)(m_pc->m_characterInfo.joblevel - 1);
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xdea,
					"sk point mismatch GID(%d) BASIC SKILL (%d),JobLv(%d)",
					m_pc->GetCharacterID(), basic->level, m_pc->m_characterInfo.joblevel);
			}
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0xdf4, "error found");
			return false;
		}
	}

	return true;
}

#include "PCSkillCoolTimeAsb7.inl"
void CPCSkill::NotifyPostDelaySkillList()
{
	NotifyCoolTimeList();
}

bool CPCSkill::LoadSkill3rd(std::vector<CLogonPermitADBWork::CSkill3rdData::tagSkill>& in_List)
{
	if (in_List.empty())
	{
		m_pc->m_isValid = 0;
		m_pc->AddErrorCnt("PCSkill.cpp", 0x917, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("PCSkill.cpp", 0x918, "Parse Error Skill (GID=%d)", m_pc->GetCharacterID());
		return false;
	}

	if (!LoadSkill3rd_Parse(in_List))
	{
		m_pc->m_isValid = 0;
		m_pc->AddErrorCnt("PCSkill.cpp", 0x91e, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("PCSkill.cpp", 0x91f, "Parse Error Skill (GID=%d)", m_pc->GetCharacterID());
		return false;
	}

	m_isSkillLoaded = 1;
	return true;
}


// OFFSET: 0x0070D0DA
// FUNCTION: fn_19628
void CPCSkill::UpgradSkill3rdLevelAfter(int in_SKID)
{
	PC_SKILL_INFO* info = GetSkill(in_SKID, 1);
	if (info == NULL)
		return;
	m_pc->m_pcitemInventoryMgr.m_equipedItem.EndAllItemEffects();  // 0x70d10c

	++info->level;
	NotifySkillInfo(in_SKID, false, 0);

	switch (in_SKID)
	{
	case SKID_RA_RESEARCHTRAP:
		for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
		{
			const unsigned short SKID = it->first;
			CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
			if (typeInfo != NULL && (typeInfo->GetFlag() & 0x80))
				NotifySkillInfo(SKID, false, 1);
		}
		break;
	case SKID_WL_RADIUS:
		for (std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
		{
			const unsigned short SKID = it->first;
			CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
			if (typeInfo != NULL && (typeInfo->GetFlag() & 0x20))
				NotifySkillInfo(SKID, false, 1);
		}
		break;
	case SKID_NJ_SHADOWJUMP:
		NotifySkillInfo(0x212, false, 1);
		break;
	case SKID_GS_SNAKEEYE:
		NotifySkillInfo(0x203, false, 1);
		NotifySkillInfo(0x200, false, 1);
		NotifySkillInfo(0x202, false, 1);
		NotifySkillInfo(0x207, false, 1);
		NotifySkillInfo(0x208, false, 1);
		NotifySkillInfo(0x209, false, 1);
		break;
	case SKID_AC_VULTURE:
		NotifySkillInfo(0x2f, false, 1);
		NotifySkillInfo(0x2e, false, 1);
		NotifySkillInfo(0x1f3, false, 1);
		NotifySkillInfo(0x81, false, 1);
		NotifySkillInfo(0x94, false, 1);
		NotifySkillInfo(0x8b9, false, 1);
		NotifySkillInfo(0x8bc, false, 1);
		NotifySkillInfo(0x8c4, false, 1);
		NotifySkillInfo(0x144, false, 1);
		NotifySkillInfo(0x13c, false, 1);
		NotifySkillInfo(0x18a, false, 1);
		break;
	}

	m_pc->UpdateParameterValue(VAR_SPPOINT, -1);
	int sppoint = 0;
	m_pc->GetParameterValue(VAR_SPPOINT, sppoint);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CSkillLogDB"));
	CSkillLogDB* skillLogDB = static_cast<CSkillLogDB*>(logWork.get());
	if (skillLogDB != NULL)
	{
		skillLogDB->SetSkillLog(m_pc, in_SKID, info->level, sppoint);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	CheckAllEnableSkill();
	UpdateAchievement(m_pc, ACHEVENT_SKILL_LEVEL_UP, 1, in_SKID, info->level);  // 0x70d3bf
	m_pc->m_pcitemInventoryMgr.m_equipedItem.StartAllItemEffects();
}

// OFFSET: 0x0070D03A
// FUNCTION: fn_19627
void CPCSkill::UpgradSkill3rdLevel(int in_SKID)
{
	PC_SKILL_INFO* info = GetSkill(in_SKID, 1);
	if (info == NULL)
		return;

	const short& job = m_pc->m_characterInfo.job;
	if (IsConditionalSkill(in_SKID) && !IsEnableSkill(in_SKID, job))
		return;

	int sppoint;
	m_pc->GetParameterValue(VAR_SPPOINT, sppoint);
	if (g_skillTypeInfoMgr.IsNextLevelUpgradable(in_SKID, (short)info->level, job) && sppoint > 0)
	{
		const int oldLevel = info->level;
		info->level = oldLevel + 1;
		Skill3rd::Update(m_pc, CSkill3rdUpdateADBWork::AFTER_ACTION_LEVELUP, in_SKID, info);
		info->level = oldLevel;
	}
}

// OFFSET: 0x0070C978
// FUNCTION: fn_19616
void CPCSkill::UpdateAvailableInfo(unsigned short in_SKID, bool in_bAvailable)
{
	if (GetSkill(in_SKID, 1) != NULL)
		NotifySkillInfo(in_SKID, in_bAvailable, 0);
}

void CPCSkill::SetWarpSize(int size)
{
	m_warpSize = size;
}

// OFFSET: 0x0070BA55
// FUNCTION: fn_19585
bool CPCSkill::PreAddSkillFromItemServer(unsigned short in_SKID, int in_Level, unsigned long in_Flag, int in_Index, int in_Count)
{
	enum { IVAR_ASSISTANT_EXPIRY = 0x7d };
	if (SKID_ALL_ASSISTANT_VENDING == in_SKID || SKID_ALL_ASSISTANT_BUYING == in_SKID)
	{
		IVItItem* const item = m_pc->m_pcitemInventoryMgr.SearchItem(0, in_Index);
		if (item == NULL)
			return false;
		m_pc->SetInstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY, item->GetHireExpireDate());
	}
	return true;
}

// OFFSET: 0x0070BAAB
// FUNCTION: fn_19586
void CPCSkill::PushWarpPosition(short x, short y, char* mapName)
{
	PCSKILL41_P2_PKT_ACK_REMEMBER_WARPPOINT packet;
	const int maxCount = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_AL_WARP, SM_GETINFO_SKILL, GetSkillLevel(SKID_AL_WARP, 0), 0, 0 , MSGpar::CVar());
	packet.PacketType = HEADER_ZC_ACK_REMEMBER_WARPPOINT;
	if (maxCount <= 0)
	{
		packet.errorCode = 1;
	}
	else
	{
		short oldX;
		short oldY;
		if (SearchWarpList(mapName, oldX, oldY, maxCount))
		{
			UpdateWarpList(mapName, x, y);
			packet.errorCode = 0;
		}
		else
		{
			if (m_warpInfo.size() >= (unsigned int)maxCount)
				m_warpInfo.pop_back();
			WARP_POSITION pos;
			pos.xPos = x;
			pos.yPos = y;
			memcpy_s(pos.mapName, sizeof(pos.mapName), mapName, 0x10);
			m_warpInfo.push_front(pos);
			packet.errorCode = 0;
		}
	}

	CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// FOLDED: fn_03625
void CPCSkill::SetPlusItemWeight(int weight)
{
	m_plusItemWeight = weight;
}

// OFFSET: 0x007090EC
// FUNCTION: fn_19539
int CPCSkill::GetPlusItemWeight()
{
	return m_pc->m_fvars_MaxItemWeight_INC_Amount() + m_plusItemWeightBySkill + m_plusItemWeight;
}

// OFFSET: 0x007086C6
// FUNCTION: fn_19529
int CPCSkill::GetDiscountPercent()
{
	const int discount = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_MC_DISCOUNT, SM_GETINFO_SKILL, GetSkillLevel(SKID_MC_DISCOUNT, 0), 0, 0, MSGpar::CVar());
	const int compulsion = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_RG_COMPULSION, SM_GETINFO_SKILL, GetSkillLevel(SKID_RG_COMPULSION, 0), 0, 0, MSGpar::CVar());
	return (discount <= compulsion) ? discount : compulsion;
}

// OFFSET: 0x00708AF9
// FUNCTION: fn_19535
int CPCSkill::GetOverChargePercent()
{
	return g_skillTypeInfoMgr.SendMsg(m_pc, SKID_MC_OVERCHARGE, SM_GETINFO_SKILL, GetSkillLevel(SKID_MC_OVERCHARGE, 0), 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00709B65
// FUNCTION: fn_19564
int CPCSkill::IsMakableItemBySkill(ITEMID ITID)
{
	switch ((int)ITID)
	{
	case 998:
		if (GetSkillLevel(SKID_BS_IRON, 0) >= 1) return 1;
		break;
	case 999:
		if (GetSkillLevel(SKID_BS_STEEL, 0) >= 1) return 1;
		break;
	case 1000:
		if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_BLACKSMITH) return 1;
		// fall through
	case 994:
	case 995:
	case 996:
	case 997:
		if (GetSkillLevel(SKID_BS_ENCHANTEDSTONE, 0) >= 1) return 1;
		break;
	default:  // 0x709bd9: a weapon needs its smith skill at the level mkWeapon.lua gives
	{
		if (ITID == 0)
			break;
		const int level = CSmeltingSystem::GetObj()->GetLevel(ITID);
		const int skill = CSmeltingSystem::GetObj()->GetSkill(ITID);
		if (level != 0 && skill != 0 && GetSkillLevel((unsigned short)skill, 0) >= level) return 1;
		break;
	}
	}
	return 0;
}

// the player has at least this many of the item (2005 asks for the number through a reference)
#define HAS_ITEM(itid, number) m_pc->GetItemCount(itid) >= number
// OFFSET: 0x007099F5
// FUNCTION: fn_19563
int CPCSkill::IsMakableItemByItem(ITEMID ITID)
{
	if (g_itpMgr.GetITP(ITID) == NULL)
		return 0;

	switch ((int)ITID)
	{
	case 523:  if (HAS_ITEM(713, 1)) return 1; break;
	case 998:  if (HAS_ITEM(1002, 1)) return 1; break;
	case 999:  if (HAS_ITEM(998, 5) && HAS_ITEM(1003, 1)) return 1; break;
	case 1000: if (HAS_ITEM(1001, 10)) return 1; break;
	case 994:  if (HAS_ITEM(990, 10)) return 1; break;
	case 995:  if (HAS_ITEM(991, 10)) return 1; break;
	case 996:  if (HAS_ITEM(992, 10)) return 1; break;
	case 997:  if (HAS_ITEM(993, 10)) return 1; break;
	default:  // 0x709aa8: a weapon's materials are in mkWeapon.lua
	{
		const std::vector<CSmeltingSystem::lcMaterial> materials = CSmeltingSystem::GetObj()->GetMaterials(ITID);
		if (materials.size() != 0)
		{
		for (std::vector<CSmeltingSystem::lcMaterial>::const_iterator it = materials.begin(); it != materials.end(); ++it)
		{
			if (m_pc->GetItemCount(it->ITID) < (unsigned short)it->Count)
				return 0;
		}
		return 1;
		}
		if (AM_IsMakableItemByItem(ITID))
			return 1;
		break;
	}
	}
	return 0;
}

// OFFSET: 0x00708B21
// FUNCTION: fn_19536
int CPCSkill::GetPassiveSkillPlusAttackPower(CITP* in_cpWeapon, CCharacter* in_cpTarget, int in_SKID)
{
	int result = 0;
	short type = 0;
	if (in_cpWeapon)
		type = in_cpWeapon->GetClass();

	switch (type) {
	case WEAPONTYPE_SWORD:
		result = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_AM_AXEMASTERY, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_AM_AXEMASTERY, 0), 0, 0 , MSGpar::CVar());
		// fall through: two-handed swords also get the sword mastery
	case WEAPONTYPE_SHORTSWORD:
		result += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_SM_SWORD, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_SM_SWORD, 0), 0, 0 , MSGpar::CVar());
		result += m_pc->GetEffective(EFST_GN_TRAINING_SWORD, 1);
		break;
	case WEAPONTYPE_SPEAR:
	case WEAPONTYPE_TWOHANDSPEAR:
		if (DragonStuff::IsMount(m_pc->GetEffectState(), DragonStuff::KINDMASK_ALL))
			result = GetSkillLevel(SKID_KN_SPEARMASTERY, 0) * 10;
		else
		if (m_pc->GetEffectState() & EFFECTSTATE_CHICKEN)
			result = GetSkillLevel(SKID_KN_SPEARMASTERY, 0) * 5;
		else
			result = GetSkillLevel(SKID_KN_SPEARMASTERY, 0) * 4;
		break;
	case WEAPONTYPE_TWOHANDSWORD:
		result = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_SM_TWOHAND, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_SM_TWOHAND, 0), 0, 0 , MSGpar::CVar());
		break;
	case WEAPONTYPE_MACE:
	case WEAPONTYPE_TWOHANDMACE:
		result = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_PR_MACEMASTERY, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_PR_MACEMASTERY, 0), 0, 0 , MSGpar::CVar());
		result += SK_NC_TRAININGAXE::GetPlusATKamount(m_pc, type);
		break;
	case WEAPONTYPE_CATARRH:
		result = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_AS_KATAR, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_AS_KATAR, 0), 0, 0 , MSGpar::CVar());
		break;
	case WEAPONTYPE_BOOK:
		result = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_SA_ADVANCEDBOOK, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_SA_ADVANCEDBOOK, 0), 0, 0 , MSGpar::CVar());
		break;
	case WEAPONTYPE_NONE:
		result = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_TK_RUN, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_TK_RUN, 0), 0, 0 , MSGpar::CVar());
		// fall through: a bare hand also gets the 0x103 bonus
	case WEAPONTYPE_KNUKLE:
		result += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_MO_IRONHAND, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_MO_IRONHAND, 0), 0, 0 , MSGpar::CVar());
		break;
	case WEAPONTYPE_AXE:
	case WEAPONTYPE_TWOHANDAXE:
		result = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_AM_AXEMASTERY, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_AM_AXEMASTERY, 0), 0, 0 , MSGpar::CVar());
		result += SK_NC_TRAININGAXE::GetPlusATKamount(m_pc, type);
		break;
	}
	result += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_BS_WEAPONRESEARCH, SM_GETINFO_SKILL, m_pc->m_pcSkill.GetSkillLevel(SKID_BS_WEAPONRESEARCH, 0), 0, 0, MSGpar::CVar());
	if (0 < m_pc->m_pcSkill.GetSkillLevel(SKID_BS_HILTBINDING, 0))
		result += 4;

	switch (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job)) {
	case JT_HUNTER:
	{
		int race;
		in_cpTarget->GetParameterValue(VAR_RACE, race);
		if (race == RACETYPE_ANIMAL || race == RACETYPE_INSECT) {
			result += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_HT_BEASTBANE, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_HT_BEASTBANE, 0), 0, 0 , MSGpar::CVar());
			if (m_pc->GetEffective(EFST_SOULLINK, 0) == 0xb) {
				int str;
				m_pc->GetParameterValue(VAR_STR, str);
				result += str;
			}
		}
		break;
	}
	case JT_ACOLYTE:
	case JT_PRIEST:
	case JT_CRUSADER:
	case JT_SUPERNOVICE:
	case JT_SUPERNOVICE2:
	{
		int race;
		in_cpTarget->GetParameterValue(VAR_RACE, race);
		if (in_cpTarget->IsRightProperty(PROPERTY_UNDEAD) || race == RACETYPE_DEVIL)
			result += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_AL_DEMONBANE, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_AL_DEMONBANE, 0), 0, 0 , MSGpar::CVar());
		break;
	}
	case JT_MONK:
	{
		int race;
		in_cpTarget->GetParameterValue(VAR_RACE, race);
		if (in_cpTarget->IsRightProperty(PROPERTY_UNDEAD) || race == RACETYPE_DEVIL)
			result += g_skillTypeInfoMgr.SendMsg(m_pc, SKID_AL_DEMONBANE, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_AL_DEMONBANE, 0), 0, 0 , MSGpar::CVar());
		break;
	}
	}

	switch (m_pc->GetCategoryThirdJob()) {
	case JT_RANGER:
	{
		int race;
		in_cpTarget->GetParameterValue(VAR_RACE, race);
		if (race == RACETYPE_ANIMAL || race == RACETYPE_PLANT || race == RACETYPE_FISHS) {
			int level = GetSkillLevel(SKID_RA_RANGERMAIN, 0);
			if (level > 0) {
				int value = 0;
				g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RA_RANGERMAIN, 0x2719, level, value);
				result += value;
			}
		}
		switch (in_SKID) {
		case SKID_RA_WUGDASH:
		case SKID_RA_WUGSTRIKE:
		case SKID_RA_WUGBITE:
		{
			int level = GetSkillLevel(SKID_RA_TOOTHOFWUG, 0);
			if (level > 0) {
				int value = 0;
				if (g_skillTypeInfoMgr.GetSkillTypeInfo2_SkillData(SKID_RA_TOOTHOFWUG, 0x2719, level, value))
					result += value;
			}
			break;
		}
		}
		break;
	}
	case JT_GENETIC:
		result += m_pc->GetEffective(EFST_GN_CARTBOOST, 2);
		break;
	case JT_MECHANIC:
	{
		if (m_pc->GetEffectState() & EFFECTSTATE_MADOGEAR)
			result += SK_NC_MADOLICENCE::GetPlusATKamount(GetSkillLevel(SKID_NC_MADOLICENCE, 0));
		int level = GetSkillLevel(SKID_NC_RESEARCHFE, 0);
		if (level > 0 && (in_cpTarget->IsRightProperty(PROPERTY_FIRE) || in_cpTarget->IsRightProperty(PROPERTY_GROUND)))
			result += SK_NC_RESEARCHFE::GetPlusATKamountByFIREorGROUND(level);
		break;
	}
	}

	return result;
}

// OFFSET: 0x00708FF7
// FUNCTION: fn_19538
int CPCSkill::GetPassiveSkillPlusMeleeAttackPowerbyPercent(CITP* in_cpWeapon, CCharacter* in_cpTarget, int in_SKID)
{
	int percent = 100;
	if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) != JT_STAR)
	{
		percent = GetPassiveSkillPlusAttackPowerbyPercent(in_cpWeapon, in_cpTarget, in_SKID);
	}
	else
	{
		int value;
		in_cpTarget->GetParameterValue(VAR_JOB, value);
		if (m_pc->GetEffective(EFST_SKE, 0))
			percent = 100 + g_skillTypeInfoMgr.SendMsg(m_pc, SKID_SG_STAR_ANGER, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_SG_STAR_ANGER, 0), 0, 0, MSGpar::CVar());
		else if (value != 0)
		{
			if (m_warpInfo[2].xPos == value)
				percent = 100 + g_skillTypeInfoMgr.SendMsg(m_pc, SKID_SG_STAR_ANGER, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_SG_STAR_ANGER, 0), 0, 0, MSGpar::CVar());
			else if (m_warpInfo[1].xPos == value)
				percent = 100 + g_skillTypeInfoMgr.SendMsg(m_pc, SKID_SG_MOON_ANGER, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_SG_MOON_ANGER, 0), 0, 0, MSGpar::CVar());
			else if (m_warpInfo[0].xPos == value)
				percent = 100 + g_skillTypeInfoMgr.SendMsg(m_pc, SKID_SG_SUN_ANGER, SM_GET_PLUSATTPOWER, GetSkillLevel(SKID_SG_SUN_ANGER, 0), 0, 0, MSGpar::CVar());
		}
	}
	return percent;
}

// OFFSET: 0x00708FF1
// FUNCTION: fn_19537
int CPCSkill::GetPassiveSkillPlusAttackPowerbyPercent(CITP* in_cpWeapon, CCharacter* in_cpTarget, int in_SKID)
{
	return 100;
}

// CPCSkill part 3: item making, talk-box contents, fire wall, playing skills, limited and post-delay skills,
// guild master skills, Millennium Shield, Force of Vanguard, monsters made by skills and fake skill types.
// Included by PCSkill.cpp after PCSkillIncludes.h.

#include "ITPMgr.h"
#include "ITP.h"
#include "MAKABLEITEM_INFO.h"
#include "SkillTypeInfo2.h"
#include "Skills/SK_ALL_MAPMOVE.h"


#pragma pack(push, 1)
struct PCSKILL41_PKT_NOTIFY_VANISH  // 0x120, 6 bytes
{
	short PacketType;
	unsigned long AID;
};

struct PCSKILL41_PKT_SKILL_POSTDELAY  // 0x43d, 8 bytes
{
	short PacketType;
	unsigned short SKID;
	unsigned long DelayTM;
};

struct PCSKILL41_PKT_SPIRITS  // 0x440, 10 bytes
{
	short PacketType;
	unsigned long AID;
	short num;
	short state;
};

struct PCSKILL41_PKT_SKILLINFO_UPDATE2  // 0x7e1, 15 bytes
{
	short PacketType;
	unsigned short SKID;
	int type;
	short level;
	short spcost;
	short attackRange;
	char upgradable;
};
#pragma pack(pop)

// --- talk box and graffiti contents ---

// OFFSET: 0x0070C4C4
// FUNCTION: fn_19602
void CPCSkill::SetContents(unsigned short in_SKID, char* in_Contents)
{
	if (in_Contents == NULL)
		return;

	switch (in_SKID)
	{
	case SKID_HT_TALKIEBOX:
		memcpy_s(m_talkBoxContents, sizeof(m_talkBoxContents), in_Contents, 80);
		break;
	case SKID_RG_GRAFFITI:
		memcpy_s(m_graffitiContents, sizeof(m_graffitiContents), in_Contents, 80);
		break;
	}
}

// OFFSET: 0x007093D7
// FUNCTION: fn_19545
char* CPCSkill::GetTalkBoxcontents()
{
	return m_talkBoxContents;
}

// OFFSET: 0x007086A5
// FUNCTION: fn_19528
char* CPCSkill::GetContents(unsigned short in_SKID)
{
	switch (in_SKID)
	{
	case SKID_HT_TALKIEBOX:
		return m_talkBoxContents;
	case SKID_RG_GRAFFITI:
		return m_graffitiContents;
	default:
		return NULL;
	}
}

// --- fire wall ---

// OFFSET: 0x0070C4F6
// FUNCTION: fn_19603
void CPCSkill::SetFireWallCount(int in_Index, int in_Count)
{
	if ((unsigned int)in_Index <= 2)
		m_fireWallCount[in_Index] += in_Count;
}

// OFFSET: 0x00708721
// FUNCTION: fn_19530
int CPCSkill::GetFireWallIndex()
{
	for (int i = 0; i < 3; ++i)
	{
		if (m_fireWallCount[i] == 0)
			return i;
	}
	return -1;
}

// --- playing skills (ensemble performances) ---

// OFFSET: 0x00706EB3
// FUNCTION: fn_19507
void CPCSkill::AddPlayingSkill(unsigned long in_AID, int in_dx, int in_dy)
{
	PLAY_SKILLINFO info;
	info.skAID = in_AID;
	info.deltaPos.x = in_dx;
	info.deltaPos.y = in_dy;
	m_playSkillList.push_back(info);
	++m_playSkillCount;
}

// OFFSET: 0x00708112
// FUNCTION: fn_19523
void CPCSkill::DeletePlayingSkill(unsigned long in_AID)
{
	for (std::vector<PLAY_SKILLINFO>::iterator it = m_playSkillList.begin(); it != m_playSkillList.end(); ++it)
	{
		if (it->skAID == in_AID)
		{
			m_playSkillList.erase(it);
			--m_playSkillCount;
			break;
		}
	}

	if (m_playSkillCount != 0)
		return;

	m_playSkillList.clear();
	m_pc->ResetEffective(EFST_BDPLAYING, 0);
	m_pc->ResetEffective(EFST_SG_WARM, 0);
	m_pc->ResetEffective(EFST_SG_SUN_WARM, 0);
	m_pc->ResetEffective(EFST_SG_MOON_WARM, 0);
	m_pc->ResetEffective(EFST_SG_STAR_WARM, 0);
	m_pc->ResetEffective(EFST_DAURA, 0);
	g_characterMgr.SendMsg(NULL, GetPartnerAID(), CM_PLAYSKILL_CANCEL, 0, 0, 0 , MSGpar::CVar());
	m_partnerAID = 0;
	m_playSkillGroupAID = 0;
}

// OFFSET: 0x0070857D
// FUNCTION: fn_19526
void CPCSkill::DestroyPlayingSkill()
{
	for (std::vector<PLAY_SKILLINFO>::iterator it = m_playSkillList.begin(); it != m_playSkillList.end(); ++it)
		g_characterMgr.SendMsg(NULL, it->skAID, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());

	m_playSkillGroupAID = 0;
	m_playSkillList.clear();
	m_playSkillCount = 0;
	m_pc->ResetEffective(EFST_BDPLAYING, 0);
	m_pc->ResetEffective(EFST_SG_WARM, 0);
	m_pc->ResetEffective(EFST_SG_SUN_WARM, 0);
	m_pc->ResetEffective(EFST_SG_MOON_WARM, 0);
	m_pc->ResetEffective(EFST_SG_STAR_WARM, 0);
	m_pc->ResetEffective(EFST_LONGING, 0);
	m_pc->ResetEffective(EFST_DAURA, 0);
	m_partnerAID = 0;
}

// OFFSET: 0x0070C63C
// FUNCTION: fn_19606
void CPCSkill::SetPosPlayingSkill(int in_x, int in_y)
{
	for (std::vector<PLAY_SKILLINFO>::iterator it = m_playSkillList.begin(); it != m_playSkillList.end(); ++it)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(it->skAID, SKILL_TYPE);
		if (ch != NULL)
			ch->OnMsg(NULL, ch, CM_MOVE_STOP, it->deltaPos.x + in_x, it->deltaPos.y + in_y, 1, MSGpar::CVar());
	}
	if (m_playSkillGroupAID != 0)
	{
		CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(m_playSkillGroupAID, SKILL_TYPE);
		if (owner != NULL)
			owner->OnMsg(NULL, owner, CM_MOVE_STOP, in_x, in_y, 1, MSGpar::CVar());
	}
}

// OFFSET: 0x00708655
// FUNCTION: fn_19527
void CPCSkill::DisappearPlayingSkill()
{
	PCSKILL41_PKT_NOTIFY_VANISH packet;
	packet.PacketType = HEADER_ZC_SKILL_DISAPPEAR;

	for (std::vector<PLAY_SKILLINFO>::iterator it = m_playSkillList.begin(); it != m_playSkillList.end(); ++it)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(it->skAID, SKILL_TYPE);
		if (ch != NULL)
		{
			packet.AID = it->skAID;
			ch->MultiCast((char*)&packet, sizeof(packet));
		}
	}
}

// --- limited and post-delay skills ---

// OFFSET: 0x0070C50F
// FUNCTION: fn_19604
void CPCSkill::SetLimitedSkill(unsigned long in_SKID, int in_Num)
{
	std::map<unsigned long, int>::iterator it = m_limitedSkill.find(in_SKID);
	if (it != m_limitedSkill.end())
	{
		it->second += in_Num;
		if (it->second < 0)
			it->second = 0;
	}
	else
	{
		m_limitedSkill.insert(std::make_pair(in_SKID, in_Num));
	}
}

// OFFSET: 0x00708AA1
// FUNCTION: fn_19533
int CPCSkill::GetLimitedSkillNum(unsigned long in_SKID)
{
	std::map<unsigned long, int>::iterator it = m_limitedSkill.find(in_SKID);
	if (it != m_limitedSkill.end())
		return it->second;
	return 0;
}

// OFFSET: 0x0070C6C9
// FUNCTION: fn_19607
void CPCSkill::SetPostdelaySkill(unsigned long in_SKID, unsigned long in_Delay)
{
	SKILL_COOLTIME coolTime;
	coolTime.RemainMS = in_Delay + timeGetTime();
	coolTime.TotalMS = in_Delay;
	const int skid = in_SKID;
	m_coolTimes.m_list[skid] = coolTime;

	PCSKILL41_PKT_SKILL_POSTDELAY packet;
	packet.PacketType = HEADER_ZC_SKILL_POSTDELAY;
	packet.SKID = (unsigned short)in_SKID;
	packet.DelayTM = in_Delay;
	m_pc->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00709884
// FUNCTION: fn_19558
int CPCSkill::IsEndPostdelaySkill(unsigned long in_SKID)
{
	return timeGetTime() >= m_coolTimes.GetEndTime(in_SKID);
}

// --- skills granted by items ---

// 0x7082fd: the client hears of the change too
// OFFSET: 0x007082FD
// FUNCTION: fn_19525
void CPCSkill::DeleteSkillFromItemServer(unsigned short in_SKID, int in_Level)
{
	int best = 0;
	bool isFound = false;
	std::vector<DYNAMIC_SKILLINFO>::iterator d = m_dynamicSkill.begin();
	while (d != m_dynamicSkill.end())
	{
		if (in_SKID == d->SKID)
		{
			if (!isFound)
				isFound = true;
			if (in_Level == d->orgDispLevel)
			{
				d = m_dynamicSkill.erase(d);
				continue;
			}
			if (best < d->orgDispLevel)
				best = d->orgDispLevel;
		}
		++d;
	}

	std::map<unsigned short, PC_SKILL_INFO>::iterator it = m_skill.find(in_SKID);
	if (m_skill.end() == it)
	{
		if (isFound == true)
			NotifySkillInfoDelete(in_SKID);
		return;
	}
	PC_SKILL_INFO& skill = it->second;
	if (skill.type != 1)
		return;
	skill.count--;
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 0x1848, "not found skilltypeinfo GID(%d) SKID(%d)",
			m_pc->GetCharacterID(), in_SKID);
		return;
	}

	if (best > 0)
	{
		skill.disposableLevel = best;
		PCSKILL41_PKT_SKILLINFO_UPDATE2 packet = { 0 };
		packet.PacketType = HEADER_ZC_SKILLINFO_UPDATE2;
		packet.SKID = in_SKID;
		packet.type = -1 == skill.skillUseType ? info->GetType() : skill.skillUseType;
		packet.level = (short)skill.disposableLevel;
		packet.spcost = info->GetSPCost(in_Level);
		packet.attackRange = info->GetAttackRange(in_Level);
		packet.upgradable = 0;
		m_pc->Send(sizeof(packet), (char*)&packet);
	}
	else
	{
		if (skill.count > 0)
			return;
		if (skill.level == 0 && !g_skillTypeInfoMgr.IsAvailableJob(m_pc->m_characterInfo.job, in_SKID))
		{
			if (skill.isInDB)
				Skill3rd::Delete(m_pc->GetAccountID(), m_pc->GetCharacterID(), in_SKID, CSkill3rdDeleteADBWork::WHAT_SKILL);  // 0x7084b9
			m_skill.erase(it);
			NotifySkillInfoDelete(in_SKID);
		}
		else
		{
			const int level = skill.level;
			skill.type = 0;
			skill.disposableLevel = 0;
			PCSKILL41_PKT_SKILLINFO_UPDATE2 packet = { 0 };
			packet.PacketType = HEADER_ZC_SKILLINFO_UPDATE2;
			packet.SKID = in_SKID;
			packet.type = -1 == skill.skillUseType ? info->GetType() : skill.skillUseType;
			packet.level = (short)level;
			packet.spcost = info->GetSPCost((unsigned short)level);
			packet.attackRange = info->GetAttackRange(level);
			packet.upgradable = info->IsNextLevelUpgradable((unsigned short)level, (unsigned char)m_pc->m_characterInfo.job);
			m_pc->Send(sizeof(packet), (const char*)&packet);
		}
	}
}

// --- guild master skills ---

// OFFSET: 0x0070C573
// FUNCTION: fn_19605
void CPCSkill::SetMasterSkill(CZGuildInfo* in_guild)
{
	// the four guild master skills (GD_APPROVAL.. 0x2716-0x2719); the base reads in_guild without a NULL check
	static const unsigned short masterSkill[4] = { 0x2716, 0x2717, 0x2718, 0x2719 };
	for (int i = 0; i < 4; ++i)
	{
		int level = in_guild->GetSkillLevel(masterSkill[i]);
		if (level < 1)
			continue;

		PARAMETER param;
		param.varType = g_skillTypeInfoMgr.SendMsg(NULL, masterSkill[i], SM_GETINFO_SKILL, level, 0, 0 , MSGpar::CVar());
		param.amount = g_skillTypeInfoMgr.SendMsg(NULL, masterSkill[i], SM_GETINFO_SKILL1, level, 0, 0 , MSGpar::CVar());

		std::map<unsigned short, PARAMETER>::iterator it = m_GDMasterParamList.find(masterSkill[i]);
		if (it != m_GDMasterParamList.end())
		{
			if (it->second.amount < param.amount)
				it->second.amount = param.amount;
		}
		else
			m_GDMasterParamList.insert(std::pair< unsigned short, PARAMETER>(masterSkill[i], param));
	}
}

// OFFSET: 0x00707D7D
// FUNCTION: fn_19516
void CPCSkill::ApplyGDPassiveSkill(CPC* in_cpMaster)
{
	for (std::map<unsigned short, PARAMETER>::iterator it = m_GDMasterParamList.begin(); it != m_GDMasterParamList.end(); ++it)
	{
		const PARAMETER& param = it->second;
		in_cpMaster->OnChangeStatusAmount(it->first, (unsigned short)param.varType, 0x5dc, param.amount);
	}
}

// OFFSET: 0x00708A5D
// FUNCTION: fn_19532
int CPCSkill::GetLimitNumByCannibalize(int in_Level)
{
	switch (in_Level)
	{
	case 0x45e: return 3;
	case 0x613: return 2;
	case 0x627: return 3;
	case 0x62b: return 4;
	case 0x635: return 5;
	case 0x636: return 1;
	default: return 0;
	}
}

// OFFSET: 0x00707F2A
// FUNCTION: fn_19518
void CPCSkill::ApplyPassiveSkillByReset(unsigned short in_SKID)
{
	switch (in_SKID)
	{
	case SKID_AL_DP:
	case SKID_MC_INCCARRY:
	case SKID_AC_OWL:
	case SKID_AC_VULTURE:
	case SKID_TF_MISS:
	case SKID_BS_WEAPONRESEARCH:
	case SKID_MO_DODGE:
	case SKID_SG_KNOWLEDGE:
		g_skillTypeInfoMgr.SendMsg(m_pc, in_SKID, SM_USE_SKILL, 0, 0, 0, MSGpar::CVar());
		break;
	}
}

// OFFSET: 0x0070CADE
// FUNCTION: fn_19620
void CPCSkill::UpdatePlusItemWeightBySkill()
{
	m_plusItemWeightBySkill = 0;

	const int level = this->GetSkillLevel(SKID_ALL_INCCARRY, 0);
	if (level > 0)
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ALL_INCCARRY);
		if (info != NULL)
			m_plusItemWeightBySkill += static_cast<CSkillTypeInfo2*>(info)->GetData(0x2719, level);
	}

	m_pc->m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, m_pc->GetBodyMaxItemWeight());
}

// --- Millennium Shield ---

// 0x70bf42
// OFFSET: 0x0070BF42
// FUNCTION: fn_19592
void CPCSkill::ResetGDMasterParamList()
{
	m_GDMasterParamList.clear();
}

// OFFSET: 0x0070BF4D
// FUNCTION: fn_19593
void CPCSkill::ResetMillenniumShield()
{
	if (m_millenniumShieldList.empty())
		return;

	m_millenniumShieldList.clear();
	if (m_pc != NULL)
	{
		const bool sendable = m_pc->IsSendable() != 0;
		this->NotifyMillenniumShieldCount(sendable);
	}
}

// OFFSET: 0x00706E67
// FUNCTION: fn_19506
void CPCSkill::AddMillenniumShield(int in_Num, int in_Time)
{
	for (int i = 0; i < in_Num; ++i)
	{
		MILLENNIUMSHIELD shield;
		shield.hp = 1000;
		shield.time = timeGetTime() + in_Time;
		m_millenniumShieldList.push_back(shield);
	}
	this->NotifyMillenniumShieldCount(true);
}

// OFFSET: 0x0070C9F4
// FUNCTION: fn_19618
void CPCSkill::UpdateMillenniumShield()
{
	std::list<MILLENNIUMSHIELD>::iterator it = m_millenniumShieldList.begin();
	bool erased = false;
	unsigned long now = timeGetTime();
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
		this->NotifyMillenniumShieldCount(true);
}

// OFFSET: 0x0070B565
// FUNCTION: fn_19579
void CPCSkill::NotifyMillenniumShieldCount(bool in_bAdd)
{
	if (m_pc == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\player\\skill\\cpcskill.cpp", 6497, "NULL == m_pc");
		return;
	}

	if (!in_bAdd)
		return;

	PCSKILL41_PKT_SPIRITS packet;
	packet.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
	packet.AID = m_pc->GetAccountID();
	packet.num = (short)m_millenniumShieldList.size();
	packet.state = 0;
	m_pc->Send(sizeof(packet), (const char*)&packet);
	m_pc->MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x00708027
// FUNCTION: fn_19521
bool CPCSkill::DamageToMillenniumShield(int in_Damage)
{
	if (m_millenniumShieldList.empty())
		return false;

	std::list<MILLENNIUMSHIELD>::iterator shield = m_millenniumShieldList.begin();
	if ((shield->hp -= in_Damage) < 0)
	{
		m_millenniumShieldList.erase(shield);
		this->NotifyMillenniumShieldCount(true);
		m_pc->SetHandicapState(BODY_STUN, m_pc, 1000, 0, 1000, 0, 0);
	}
	return true;
}

// --- Force of Vanguard ---

// OFFSET: 0x0070BF2C
// FUNCTION: fn_19591
void CPCSkill::ResetForceOfVanguard()
{
	m_forceOfVanguard.clear();
	this->NotifyForceOfVanguardCount();
}

// OFFSET: 0x0070639E
// FUNCTION: fn_19504
int CPCSkill::AM_ManufactureItem(const int in_ITID, unsigned long type, int in_Count, MAKABLEITEM_INFO* in_pInfo)
{
	CITP* const itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL)
		return 0;

	int jobLevel;
	m_pc->GetParameterValue(VAR_JOBLEVEL, jobLevel);
	int rate = (GetSkillLevel(SKID_AM_PHARMACY, 0) * 6 + GetSkillLevel(SKID_AM_LEARNINGPOTION, 0)) * 5
		+ m_pc->GetIntValue() / 2 + m_pc->GetDexValue() + m_pc->GetLukValue() + jobLevel * 2;

	CNpcHomun* const homun = m_pc->m_pcBattle.GetMyHomun();
	if (homun != NULL)
		rate += g_skillTypeInfoMgr.SendMsg(NULL, SKID_HVAN_INSTRUCT, SM_GETINFO_SKILL2, homun->GetSKLevel(0x1f4f), 0, 0, MSGpar::CVar());

	struct MATERIAL
	{
		ITEMID ITID;
		unsigned short count;
	};
	struct RECIPE
	{
		ITEMID ITID;
		unsigned short kinds;
		MATERIAL material[4];
	};
	RECIPE recipes[20] = {
		{ 0x1f5, 2, { { 0x1fb, 1 }, { 0x445, 1 } } },
		{ 0x1f7, 2, { { 0x1fc, 1 }, { 0x445, 1 } } },
		{ 0x1f8, 2, { { 0x1fd, 1 }, { 0x445, 1 } } },
		{ 0x1f9, 3, { { 0x1fe, 1 }, { 0x38f, 1 }, { 0x445, 1 } } },
		{ 0x221, 3, { { 0x1f5, 1 }, { 0x444, 1 }, { 0x3b8, 1 } } },
		{ 0x222, 3, { { 0x1f7, 1 }, { 0x444, 1 }, { 0x3f9, 1 } } },
		{ 0x223, 3, { { 0x1f8, 1 }, { 0x444, 1 }, { 0x425, 1 } } },
		{ 0x3ca, 4, { { 0x389, 5 }, { 0x2c9, 1 }, { 0x1b79, 5 }, { 0x444, 1 } } },
		{ 0x1bdf, 3, { { 0x3ca, 1 }, { 0x423, 1 }, { 0x2c9, 1 } } },
		{ 0x1be0, 2, { { 0x3a1, 1 }, { 0x2c9, 1 } } },
		{ 0x1be1, 2, { { 0x408, 2 }, { 0x2c9, 1 } } },
		{ 0x1be2, 3, { { 0x41b, 1 }, { 0x41a, 1 }, { 0x2c9, 1 } } },
		{ 0x1be3, 4, { { 0x3ca, 1 }, { 0x414, 1 }, { 0x3b6, 1 }, { 0x2c9, 1 } } },
		{ 0x25d, 3, { { 0x2c4, 1 }, { 0x3ca, 1 }, { 0x2c9, 1 } } },
		{ 0x25e, 3, { { 0x2c0, 1 }, { 0x206, 1 }, { 0x2c9, 1 } } },
		{ 0x1be6, 3, { { 0x1be4, 1 }, { 0x1be5, 1 }, { 0x1be7, 1 } } },
		{ 0x2f56, 3, { { 0x3f4, 2 }, { 0x2cc, 1 }, { 0x445, 1 } } },
		{ 0x2f57, 3, { { 0x3b6, 3 }, { 0x2cd, 1 }, { 0x445, 1 } } },
		{ 0x2f58, 3, { { 0x1bd6, 2 }, { 0x2cb, 1 }, { 0x445, 1 } } },
		{ 0x2f59, 3, { { 0x421, 3 }, { 0x2cd, 1 }, { 0x445, 1 } } },
	};

	for (int i = 0; i < 20; ++i)
	{
		if (in_ITID != recipes[i].ITID)
			continue;
		int k;
		for (k = 0; k < recipes[i].kinds; ++k)
		{
			const MATERIAL& material = recipes[i].material[k];
			if (m_pc->GetItemCount(material.ITID) < material.count * in_Count)
				return 0;
		}
		for (k = 0; k < recipes[i].kinds; ++k)
			m_pc->ConsumeItem(recipes[i].material[k].ITID, recipes[i].material[k].count * in_Count, NULL, 0);
		break;
	}

	switch (in_ITID)
	{
	case 0x1f5:
	case 0x1f7:
	case 0x1f8:
		rate += 200 + GetServerRandom(1, 100);
		break;
	case 0x222:
		rate -= GetServerRandom(1, 50);
		break;
	case 0x223:
	case 0x1be3:
		rate -= GetServerRandom(1, 100);
		break;
	case 0x3ca:
		rate += 100 + GetServerRandom(1, 100);
		break;
	case 0x1bdf:
	case 0x1be0:
	case 0x1be1:
	case 0x1be2:
		rate += GetServerRandom(1, 100);
		break;
	}

	int success = 0;
	int bonus = 0;
	for (int n = 0; n < in_Count; ++n)
	{
		if (rate > GetServerRandom(0, 20000) % 1000)
		{
			++success;
			if (in_ITID >= 0x221 && in_ITID <= 0x223)
			{
				++m_pc->m_makerAMPoint;
				if (in_Count == 200)
				{
					if (m_pc->m_makerAMPoint == 3)
						bonus += 1;
					else if (m_pc->m_makerAMPoint == 5)
						bonus += 3;
					else if (m_pc->m_makerAMPoint == 7)
						bonus += 10;
					else if (m_pc->m_makerAMPoint == 10)
					{
						bonus += 50;
						m_pc->m_makerAMPoint = 0;
					}
				}
				else
				{
					CMakerRankMgr::GetObj()->UpdateMakerRank(m_pc, ALCHEMIST_VERSION, m_pc->m_makerAMPoint);
					if (m_pc->m_makerAMPoint == 10)
						m_pc->m_makerAMPoint = 0;
				}
			}
		}
		else if (in_ITID >= 0x221 && in_ITID <= 0x223)
		{
			m_pc->m_makerAMPoint = 0;
		}
	}

	if (success > 0)
	{
		if (in_Count == 200 && bonus > 0)
			CMakerRankMgr::GetObj()->UpdateMakerRank(m_pc, ALCHEMIST_VERSION, bonus + 100);
		g_characterMgr.SendMsg(NULL, m_pc, CM_CREATE_ITEMOFMYGID, in_ITID, success, 0, MSGpar::CVar());
		return 1;
	}
	return 0;
}

// OFFSET: 0x00706DF6
// FUNCTION: fn_19505
void CPCSkill::AddForceOfVanguard(unsigned short in_SKID)
{
	// in_SKID is used as the number of rages to add (the base build loops over it).
	short maxCount = (short)m_pc->GetEffective(EFST_FORCEOFVANGUARD, 0);
	bool added = false;

	for (int i = 0; i < in_SKID; ++i)
	{
		if (m_forceOfVanguard.size() < (unsigned int)maxCount)
		{
			m_forceOfVanguard.push_back(timeGetTime() + 300000);
			added = true;
		}
	}

	if (added)
		this->NotifyForceOfVanguardCount();
}

// OFFSET: 0x0070C9A0
// FUNCTION: fn_19617
void CPCSkill::UpdateForceOfVanguard()
{
	unsigned long now = timeGetTime();
	char erased = 0;

	std::list<unsigned long>::iterator it = m_forceOfVanguard.begin();
	while (it != m_forceOfVanguard.end())
	{
		if (*it < now)
		{
			it = m_forceOfVanguard.erase(it);
			erased = 1;
		}
		else
		{
			++it;
		}
	}

	if (erased == 1)
		this->NotifyForceOfVanguardCount();
}

// OFFSET: 0x0070B4F5
// FUNCTION: fn_19578
void CPCSkill::NotifyForceOfVanguardCount()
{
	if (m_pc == NULL)
		return;

	PCSKILL41_PKT_SPIRITS packet;
	packet.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
	packet.AID = m_pc->GetAccountID();
	packet.num = (short)m_forceOfVanguard.size();
	packet.state = 0;
	m_pc->Send(sizeof(packet), (const char*)&packet);
	m_pc->MultiCast((char*)&packet, sizeof(packet));
}

// --- monsters made by skills ---

// OFFSET: 0x00708AD6
// FUNCTION: fn_19534
MONSTER_CREATED_BYSKILL* CPCSkill::GetMonsterCreatedBySkill(unsigned short in_SKID)
{
	for (int i = 0; i < 3; ++i)
	{
		if (m_monsterCreatedBySkill[i].SKID == in_SKID)
			return &m_monsterCreatedBySkill[i];
	}
	return NULL;
}

// OFFSET: 0x0070CA56
// FUNCTION: fn_19619
int CPCSkill::UpdateMonsterCreatedBySkill(unsigned short in_SKID, int in_MonsterJob, int in_Count)
{
	MONSTER_CREATED_BYSKILL* slot = this->GetMonsterCreatedBySkill(in_SKID);
	if (slot != NULL)
	{
		slot->monsterJob = in_MonsterJob;
		slot->count += static_cast<short>(in_Count);
	}
	else
	{
		// the base searches the free slot inline (not through GetMonsterCreatedBySkill(0))
		for (int i = 0; i < 3; ++i)
		{
			if (m_monsterCreatedBySkill[i].SKID == 0)
			{
				m_monsterCreatedBySkill[i].SKID = in_SKID;
				m_monsterCreatedBySkill[i].monsterJob = in_MonsterJob;
				m_monsterCreatedBySkill[i].count += static_cast<short>(in_Count);
				slot = &m_monsterCreatedBySkill[i];
				break;
			}
		}
	}

	if (slot == NULL)
		return 0;
	if (slot->count == 0)
	{
		slot->SKID = 0;
		slot->monsterJob = 0;
	}
	return slot->count;
}

// --- fake skill types ---

// OFFSET: 0x0070B8AF
// FUNCTION: fn_19583
void CPCSkill::NotifySkillInfo_FakeType(unsigned short in_SKID, int in_Type)
{
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (info == NULL)
		return;
	PC_SKILL_INFO* skill = this->GetSkill(in_SKID, 0);
	if (skill == NULL)
		return;

	const int job = m_pc->m_characterInfo.job;
	int checkedJob = job;
	// 0x70b908: an imitated skill shows the level it was imitated at
	const int fakeLevel = skill->type == 4 ? skill->imitationLevel : skill->level;
	PCSKILL41_PKT_SKILLINFO_UPDATE2 packet;
	packet.PacketType = HEADER_ZC_SKILLINFO_UPDATE2;
	packet.SKID = in_SKID;
	packet.type = in_Type;
	packet.level = (short)fakeLevel;
	packet.spcost = info->GetSPCost((short)fakeLevel);
	packet.attackRange = info->GetAttackRange(fakeLevel);
	packet.upgradable = 0;
	if (skill->type == 0)
	{
		if (this->IsConditionalSkill(in_SKID) == 1 && this->IsEnableSkill(in_SKID, (short)checkedJob) == 1)
			packet.upgradable = info->IsNextLevelUpgradable((short)fakeLevel, (char)checkedJob);
		else
			packet.upgradable = info->IsNextLevelUpgradable((short)fakeLevel, (char)job);  // 0x70b980: asked in every case
	}
#undef fakeLevel
	m_pc->Send(sizeof(packet), (const char*)&packet);
	m_SkillFakeTypeList.push_back(in_SKID);
}

// OFFSET: 0x0070C041
// FUNCTION: fn_19595
void CPCSkill::ResetSkillFakeTypeList()
{


	if (m_SkillFakeTypeList.empty())
		return;
	const int job = m_pc->m_characterInfo.job;
	int checkedJob = job;
	for (std::vector<unsigned short>::iterator it = m_SkillFakeTypeList.begin(); it != m_SkillFakeTypeList.end(); ++it)
	{
		unsigned short skid = *it;
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skid);
		if (info == NULL)
			continue;
		PC_SKILL_INFO* skill = this->GetSkill(skid, 0);
		if (skill == NULL)
			continue;
		const int skillLevel = skill->type == 4 ? skill->imitationLevel : skill->level;
		PCSKILL41_PKT_SKILLINFO_UPDATE2 packet = { 0 };
		packet.PacketType = HEADER_ZC_SKILLINFO_UPDATE2;
		packet.SKID = skid;
		packet.type = info->GetType();
		packet.level = (short)skillLevel;
		packet.spcost = info->GetSPCost((short)skillLevel);
		packet.attackRange = info->GetAttackRange(skillLevel);
		packet.upgradable = 0;
		if (skill->type == SKILLTYPE_PASSIVE)
		{
			if (this->IsConditionalSkill(skid) == 1 && this->IsEnableSkill(skid, (short)checkedJob) == 1)
				packet.upgradable = info->IsNextLevelUpgradable((short)skillLevel, (char)checkedJob);
			else
				packet.upgradable = info->IsNextLevelUpgradable((short)skillLevel, (char)job);
		}

		m_pc->Send(sizeof(packet), (const char*)&packet);
	}
	m_SkillFakeTypeList.clear();
}

// ManufactureItem @ 004b3233: the blacksmith forge/refine-ore roll. rate = luk + dex + 1..100 + job level*2,
// weapon bonuses on top; ores and weapons consume their materials then roll GetServerRandom(0,20000)%1000 < rate.
// OFFSET: 0x0070ACA2
// FUNCTION: fn_19575
int CPCSkill::ManufactureItem(ITEMID in_ITID, unsigned long in_Count, MAKABLEITEM_INFO* in_pInfo)
{
	CITP* itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL)
		return 0;

	int jobLevel;
	m_pc->GetParameterValue(VAR_JOBLEVEL, jobLevel);
	int rate = m_pc->GetDexValue() + m_pc->GetLukValue() + GetServerRandom(1, 100) + jobLevel * 2;
	int level = itp->GetItemLevel();
	int cls = itp->GetClass();
	if (itp->IsWeapon())
	{
		rate += GetSkillLevel(SKID_BS_WEAPONRESEARCH, 0) * 10;
		if (level < 4 && level != 0)
			rate += 4 / level * 100;
		if (cls == 1)
			rate += GetSkillLevel(SKID_BS_DAGGER, 0) * 50;
		else if (cls == 2)
			rate += GetSkillLevel(SKID_BS_SWORD, 0) * 50;
		else if (cls == 3)
			rate += GetSkillLevel(SKID_BS_TWOHANDSWORD, 0) * 50;
		else if (cls == 4 || cls == 5)
			rate += GetSkillLevel(SKID_BS_SPEAR, 0) * 50;
		else if (cls == 6 || cls == 7)
			rate += GetSkillLevel(SKID_BS_AXE, 0) * 50;
		else if (cls == 8 || cls == 9)
			rate += GetSkillLevel(SKID_BS_MACE, 0) * 50;
		else if (cls == 12)
			rate += GetSkillLevel(SKID_BS_KNUCKLE, 0) * 50;

		int star[4][2] = {
			{ 989, 100 },
			{ 988, 50 },
			{ 987, 25 },
			{ 986, 0 },
		};
		int i;
		for (i = 0; i < 4; i++)
		{
			if (HAS_ITEM(star[i][0], 1))
			{
				rate += star[i][1];
				break;
			}
		}
		for (i = 0; i < 3; i++)
		{
			switch (in_pInfo->material_ID[i])
			{
			case 994:
			case 995:
			case 996:
			case 997:
				rate -= 250;
				break;
			case 1000:
				rate -= 150;
				break;
			}
		}
	}

	switch (in_ITID)
	{
	case 523:
		m_pc->ConsumeItemForSkill(713, 1);
		CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
		return 1;
	case 998:
		m_pc->ConsumeItemForSkill(1002, 1);
		if (GetServerRandom(0, 20000) % 1000 < (GetSkillLevel(SKID_BS_IRON, 0) + 8) * 50 + rate)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
			return 1;
		}
		break;
	case 999:
		m_pc->ConsumeItemForSkill(998, 5);
		m_pc->ConsumeItemForSkill(1003, 1);
		if (GetServerRandom(0, 20000) % 1000 < (GetSkillLevel(SKID_BS_STEEL, 0) + 6) * 50 + rate)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
			return 1;
		}
		break;
	case 1000:
		m_pc->ConsumeItemForSkill(1001, 10);
		CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
		return 1;
	case 994:
		m_pc->ConsumeItemForSkill(990, 10);
		if (GetServerRandom(0, 20000) % 1000 < (GetSkillLevel(SKID_BS_ENCHANTEDSTONE, 0) + 2) * 50 + rate)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
			return 1;
		}
		break;
	case 995:
		m_pc->ConsumeItemForSkill(991, 10);
		if (GetServerRandom(0, 20000) % 1000 < (GetSkillLevel(SKID_BS_ENCHANTEDSTONE, 0) + 2) * 50 + rate)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
			return 1;
		}
		break;
	case 996:
		m_pc->ConsumeItemForSkill(992, 10);
		if (GetServerRandom(0, 20000) % 1000 < (GetSkillLevel(SKID_BS_ENCHANTEDSTONE, 0) + 2) * 50 + rate)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
			return 1;
		}
		break;
	case 997:
		m_pc->ConsumeItemForSkill(993, 10);
		if (GetServerRandom(0, 20000) % 1000 < (GetSkillLevel(SKID_BS_ENCHANTEDSTONE, 0) + 2) * 50 + rate)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 0, 1 , MSGpar::CVar());
			return 1;
		}
		break;
	default:
	{
		const std::vector<CSmeltingSystem::lcMaterial> materials = CSmeltingSystem::GetObj()->GetMaterials(in_ITID);
		const int stuffKind = static_cast<int>(materials.size());
		if (stuffKind != 0)
		{
			std::string log = ThreadText("{\"targetITID\": %d, \"stuffKind\": %d, \"stuffs\": [ ", in_ITID, stuffKind);
			for (std::vector<CSmeltingSystem::lcMaterial>::const_iterator iter = materials.begin(); iter != materials.end(); ++iter)
			{
				if (materials.begin() != iter)
					log += ", ";
				m_pc->ConsumeItemForSkill(iter->ITID, (unsigned short)iter->Count);
				log += ThreadText("{\"stuffITID\": %d, \"count\": %d}", iter->ITID, (unsigned short)iter->Count);
			}
			log += " ] }";
			CAdvancedDBLogMgr::GetObj()->AddItemLog(0x4c, m_pc, NULL, NULL, 0, 0, 0, 0, log, 0);
			if (GetServerRandom(0, 20000) % 1000 < rate)
			{
				CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_ADD_ITEM, in_ITID, 1, (int)in_pInfo , MSGpar::CVar());
				return 1;
			}
			return 0;
		}
		if (AM_ManufactureItem(in_ITID, in_Count, 1, NULL))
			return 1;
		break;
	}
	}
	return 0;
}

