// CAgitMapRes (AgitMapRes.cpp): a guild castle's map: the siege-day tables and the functions that read them (the next
// full hour, the next siege start; the v15 siege has its own tables, values checked against the base build's .data
// multimap at +0x7fc, run by OnTimer and TimerProc). Every function of the base build's unit is in source.
// Gravity's time_t is 32 bits (the base unit calls _time32, _localtime32): GetNextDDay's localtime((time_t*)&now) on a
// long reads 8 bytes with a 64-bit time_t, gets NULL and crashes once IsAgit is true.
#include "AegisChanges.h"
#include "GameNames.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "stdafx.h"
#include "AgitMapRes.h"
#include <time.h>
#include <map>
#include <string.h>
#include <new>
#include "ZoneProcessStuff.h"
#include "AgitDB.h"
#include "ZoneEnums.h"
#include "ZGuildMgr.h"
#include "NPC.h"
#include "NpcHomun.h"
#include "CharacterMgr.h"
#define g_characterMgr (*InstanceCCharacterMgr())
#include "CAgitInvestMgr.h"
#include "Instant_Map/InstantMapConfiguration.h"
#include "NpcSvr.h"
#include "CZNPC2Msg.h"
#include "ISvrIOPacketHandler.h"
#include "CharacterNameDictionary.h"

int g_Table[7] = { 2, 1, 0, 3, 2, 1, 0 };  // the days to wait for the next siege day
int g_IsDay[7] = { 1, 0, 0, 1, 0, 0, 0 };  // whether the day has a siege
int g_Next[7] = { 3, 3, 3, 0, 0, 0, 0 };  // the next siege day
int g_sHour[7] = { 19, 0, 0, 21, 0, 0, 0 };  // the siege's start hour
int SIEGE_PERIOD = 2;

int g_Table_v15[7] = { 2, 1, 0, 3, 2, 1, 0 };
int g_IsDay_v15[7] = { 1, 0, 0, 1, 0, 0, 0 };
int g_Next_v15[7] = { 3, 3, 3, 0, 0, 0, 0 };
int g_sHour_v15[7] = { 19, 0, 0, 21, 0, 0, 0 };
int SIEGE_PERIOD_V15 = 2;
int EMPELIUM_LIFETIME = SIEGE_PERIOD * 60 * 60;
int EMPELIUM_LIFETIME_V15 = SIEGE_PERIOD_V15 * 60 * 60;

// OFFSET: 0x00695FBD
// FUNCTION: fn_16617
template std::map<unsigned long, CAgitMapRes::lcChargeShoutFlagInfo>::map();

// OFFSET: 0x006961AF
// FUNCTION: fn_16621
template std::map<unsigned long, CAgitMapRes::lcChargeShoutFlagInfo>::~map();

// OFFSET: 0x006961EB
// FUNCTION: fn_16622
template std::pair<unsigned long const, CAgitMapRes::lcChargeShoutFlagInfo>::~pair();

// The base build keeps these two CMapRes virtuals in this unit.

// OFFSET: 0x00696340
// FUNCTION: fn_16626
int CMapRes::AddCharacter(int x, int y, CCharacter* character)
{
	return m_sectionMgr.AddCharacter(x, y, character);
}

// OFFSET: 0x00696671
// FUNCTION: fn_16639
std::string CMapRes::GetLoadFileName()
{
	return m_mapName;
}

#include "SiegeTimeAsb6.h"

// OFFSET: 0x00696746
// FUNCTION: fn_16641
static long GetNextDay()
{
	long now = (long)time(NULL);
	tm* t = localtime((time_t*)&now);
	now += 60 - t->tm_sec;
	now += (59 - t->tm_min) * 60;
	now += (23 - t->tm_hour) * 3600;
	return now;
}

int GetSiegeHour(int day)
{
	return g_sHour[day];
}

static long GetNextDDay()
{
	long now = (long)time(NULL);
	tm* t = localtime((time_t*)&now);
	int hour = GetSiegeHour(t->tm_wday);
	int h;
	if (g_IsDay[t->tm_wday] == 0 || t->tm_hour >= SIEGE_PERIOD + hour)
		h = GetSiegeHour(g_Next[t->tm_wday]) + (g_Table[t->tm_wday] + 1) * 24 - t->tm_hour;
	else
		h = hour - t->tm_hour;
	now += 60 - t->tm_sec;
	return now + ((h * 60 - t->tm_min) - 1) * 60;
}

int GetSiegeHour_v15(int day)
{
	return g_sHour_v15[day];
}

static long GetNextDDay_v15()
{
	long now = (long)time(NULL);
	tm* t = localtime((time_t*)&now);
	int hour = GetSiegeHour_v15(t->tm_wday);
	int h;
	if (g_IsDay_v15[t->tm_wday] == 0 || t->tm_hour >= SIEGE_PERIOD_V15 + hour)
		h = GetSiegeHour_v15(g_Next_v15[t->tm_wday]) + (g_Table_v15[t->tm_wday] + 1) * 24 - t->tm_hour;
	else
		h = hour - t->tm_hour;
	now += 60 - t->tm_sec;
	return now + ((h * 60 - t->tm_min) - 1) * 60;
}

// whether the current time is in the siege window (a siege day, from its start hour for SIEGE_PERIOD hours)
// FOLDED: fn_00608
bool CAgitMapRes::IsAgit()
{
	return true;
}

int CAgitMapRes::IsSiegeTime()
{
	time_t now = GetServerTime();
	struct tm* t = localtime(&now);
	if (g_IsDay[t->tm_wday] != 0)
	{
		int hour = GetSiegeHour(t->tm_wday);
		if (hour <= t->tm_hour && t->tm_hour < hour + SIEGE_PERIOD)
			return 1;
	}
	return 0;
}

int CAgitMapRes::IsSiegeTime_v15()
{
	time_t now = GetServerTime();
	struct tm* t = localtime(&now);
	if (g_IsDay_v15[t->tm_wday] != 0)
	{
		int hour = GetSiegeHour_v15(t->tm_wday);
		if (hour <= t->tm_hour && t->tm_hour < hour + SIEGE_PERIOD_V15)
			return 1;
	}
	return 0;
}

// the map's siege mode (property 0x20: 1 = the current siege, 0xf = the v15 one) decides which window counts
int CAgitMapRes::IsSiegeTime(CMapRes* in_pMapRes)
{
	if (in_pMapRes == NULL)
		return 0;
	int mode = in_pMapRes->IsItPossible(0x20);
	return CSiegeMgr::GetObj()->IsSiege(mode);  // ASB6: the mode is the kind
}

// whether the next siege starts within in_hour seconds' reach (type 1 = the current siege, 2 = the v15 one); 0 while
// that siege runs
// OFFSET: 0x0069731C
// FUNCTION: fn_16661
int CAgitMapRes::OpenHour_SiegeMode(short in_type, unsigned long in_hour)
{
	long now = GetServerTime();
	if (CSiegeMgr::GetObj()->IsSiege(in_type) == true)
		return 0;
	if ((unsigned long)(CSiegeMgr::GetObj()->GetNext(in_type) - now) <= in_hour)
		return 1;
	return 0;
}

// base build AgitMapRes.obj ??0CAgitMapRes@@QAE@H@Z: the members are set to what the cut stores
// OFFSET: 0x00696043
// FUNCTION: fn_16619
CAgitMapRes::CAgitMapRes(int in_mapType) : CMapRes(in_mapType)
{
	m_guildID = 0;
	m_economy = 1;
	m_defense = 1;
	m_triggerE = 0;
	m_triggerD = 0;
	m_payTime = 0;
	m_noGuardian = 0;
	m_visibleC = 0;
	memset(m_npcArray, 0, sizeof(m_npcArray));
	memset(m_guardianArray, 0, sizeof(m_guardianArray));
	memset(m_visibleG, 0, sizeof(m_visibleG));
	m_agitName[0] = 0;
	m_isPKTime = 0;
	m_isDisableSkill = 0;
	m_createCount = 0;
	m_empeliumConqueror[0] = 0;
	m_bInstantMapBlockRequest = false;
	m_siegeTimeVersion = IsItPossible(0x20);  // 0x60af23: the siege kind; InitAgit sets it again
}

// OFFSET: 0x006977E2
// FUNCTION: fn_16668
void CAgitMapRes::SetNextSaveTime()
{
	Schedule(GetServerTime() + 600, 5);
}

// OFFSET: 0x0069766E
// FUNCTION: fn_16666
void CAgitMapRes::Save(bool in_bSetNext)
{
	if (in_bSetNext == true)
		SetNextSaveTime();
	if (m_npcArray[1] == NULL)
		return;
	AGIT_DBINFO info;
	info.guildID = m_guildID;
	info.economy = m_economy;
	info.defense = m_defense;
	info.triggerE = m_triggerE;
	info.triggerD = m_triggerD;
	info.nextTime = m_incTime;
	info.payTime = 0;
	info.createTime = 0;
	int value = 0;
	NpcGetProperty(2, 0, &value, 0);
	info.visibleC = (unsigned char)value;
	m_visibleC = (unsigned char)value;
	memset(info.visibleG, 0, 8);
	for (int i = 0; i < m_noGuardian; ++i)
	{
		value = 0;
		NpcGetProperty(100 + i, 0, &value, 0);
		info.visibleG[i] = (unsigned char)value;
		m_visibleG[i] = (unsigned char)value;
	}
	InstanceCAgitDB()->Update(m_mapName, &info);
}

// OFFSET: 0x00696ACF
// FUNCTION: fn_16645
void CAgitMapRes::IncAgitEconomy(int in_n)
{
	m_economy = min(100, m_economy + in_n);
	Save(false);
}

// OFFSET: 0x00696429
// FUNCTION: fn_16628
void CAgitMapRes::DecAgitEconomy(int in_n)
{
	m_economy = (m_economy - in_n < 0) ? 0 : m_economy - in_n;
	Save(false);
}

// the last siege message sent per map
std::map<int, unsigned long> g_siegeMsg;

// OFFSET: 0x0069663D
// FUNCTION: fn_16638
int CAgitMapRes::GetLastSiegemsg(int in_mapID)
{
	std::map<int, unsigned long>::iterator it;
	it = g_siegeMsg.find(in_mapID);
	if (it != g_siegeMsg.end())
		return it->second;
	return 0;
}

// OFFSET: 0x00697DFD
// FUNCTION: fn_16671
void CAgitMapRes::UpdateLastSiegeMsg(int in_mapID, int in_msg)
{
	std::map<int, unsigned long>::iterator it;
	it = g_siegeMsg.find(in_mapID);
	if (it != g_siegeMsg.end())
		it->second = in_msg;
}

// the castle's investment tables (defined in another unit)
int g_economyTable[20] = {5000, 10000, 20000, 35000, 55000, 80000, 110000, 145000, 185000, 230000, 280000, 335000, 395000, 460000, 530000, 605000, 685000, 770000, 860000, 955000};  // linker/CIL.obj in the base build
int g_defenseTable[20] = {10000, 20000, 40000, 70000, 110000, 160000, 220000, 290000, 370000, 460000, 560000, 670000, 790000, 920000, 1060000, 1210000, 1370000, 1540000, 1720000, 1910000};
  // linker/CIL.obj in the base build

// the money one investment step costs at the given level
// OFFSET: 0x00696611
// FUNCTION: fn_16637
int CAgitMapRes::GetInvestMoney(int in_level, int in_table[], int in_trigger)
{
	if (in_level > 100)
		return 0;
	int money = in_table[(in_level - 1) / 5];
	if (in_trigger == 1)
		money <<= 2;
	return money;
}

// OFFSET: 0x006965E9
// FUNCTION: fn_16635
int CAgitMapRes::GetECondition()
{
	if (m_economy >= 100)
		return 0;
	int trigger = m_triggerE;
	if (trigger > 1)
		return 1;
	return (trigger != 0) + 2;
}

// OFFSET: 0x006965C8
// FUNCTION: fn_16634
int CAgitMapRes::GetDCondition()
{
	if (m_defense >= 100)
		return 0;
	int trigger = m_triggerD;
	if (trigger > 1)
		return 1;
	return (trigger != 0) + 2;
}

// OFFSET: 0x00696D24
// FUNCTION: fn_16649
void CAgitMapRes::InvestEconomy()
{
	if (GetECondition() != 0)
		++m_triggerE;
}

// OFFSET: 0x00696D10
// FUNCTION: fn_16648
void CAgitMapRes::InvestDefense()
{
	if (GetDCondition() != 0)
		++m_triggerD;
}

// OFFSET: 0x00696923
// FUNCTION: fn_16643
CAgitMapRes::PROPERTY CAgitMapRes::GetProperty(int key)
{
	switch (key)
	{
	case 0:
		return PROPERTY(m_economy, 0);
	case 1:
		return PROPERTY(GetECondition(), 0);
	case 2:
		return PROPERTY(GetInvestMoney(m_economy, g_economyTable, m_triggerE), 0);
	case 3:
		return PROPERTY(m_triggerE, 0);
	case 4:
		return PROPERTY(m_defense, 0);
	case 5:
		return PROPERTY(GetDCondition(), 0);
	case 6:
		return PROPERTY(GetInvestMoney(m_defense, g_defenseTable, m_triggerD), 0);
	case 7:
		return PROPERTY(m_triggerD, 0);
	case 8:
		return PROPERTY(m_guildID, 0);
	case 9:
		return PROPERTY((int)m_agitName, 1);
	case 10:
	{
		CGuild* guild = g_ZGuildMgr.SearchGuild(m_guildID);
		if (guild == NULL)
			return PROPERTY((int)"", 1);
		return PROPERTY((int)guild->GetGuildName(), 1);
	}
	case 11:
	{
		CGuild* guild = g_ZGuildMgr.SearchGuild(m_guildID);
		if (guild == NULL)
			return PROPERTY((int)"", 1);
		return PROPERTY((int)CCharacterNameDictionary::GetObj()->GetActorName(guild->GetMasterGID()), 1);  // 0x696a1c
	}
	case 12:
		return PROPERTY(g_ZGuildMgr.GetGuildSkillLevel(m_guildID, 0x2711), 0);
	case 13:
		return PROPERTY(g_ZGuildMgr.GetGuildSkillLevel(m_guildID, 0x2712), 0);
	case 15:
		return PROPERTY(0, m_isDisableSkill);
	case 16:
		return PROPERTY((int)m_empeliumConqueror, 1);
	}
	return PROPERTY(0, 0);
}

// OFFSET: 0x006966A3
// FUNCTION: fn_16640
CNPC* CAgitMapRes::GetNPC(int in_id)  // 0x6966a3: a wrong job is reported, the NPC is returned all the same
{
	if (in_id < 100)
	{
		if (in_id < 3)
		{
			CNPC* npc = m_npcArray[in_id];
			if (npc != NULL)
			{
				const int job = npc->m_characterInfo.job;
				if (job != JT_1_M_JOBTESTER && job != JT_EMPELIUM && job != JT_4_F_KAFRA1)
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\agitmapres.cpp", 0x369, "[AGIT] This isn't a AGIT NPC JOB TYPE, NpcJobType(%d), no(%d)",
						job, in_id);
				return npc;
			}
		}
		return NULL;
	}
	in_id -= 100;
	if (in_id < 8)
	{
		CNPC* guardian = m_guardianArray[in_id];
		if (guardian != NULL)
		{
			const int job = guardian->m_characterInfo.job;
			if (job != JT_ARCHER_GUARDIAN && job != JT_KNIGHT_GUARDIAN && job != JT_SOLDIER_GUARDIAN)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\agitmapres.cpp", 0x37a, "[AGIT] This isn't a GUARDIAN JOB TYPE, NpcJobType(%d), no(%d)",
					job, in_id);
			return guardian;
		}
	}
	return NULL;
}

// OFFSET: 0x00696EBA
// FUNCTION: fn_16655
int CAgitMapRes::NpcGetProperty(int npc, int key, int* value, int* type)
{
	CNPC* p = GetNPC(npc);
	if (p == 0)
		return 0;
	if (type)
		*type = 0;
	switch (key)
	{
	case 0:
		if (p->GetType() == NPC_MOB_TYPE)
			*value = (p->m_currentState != DEAD_ST);
		else
			*value = (p->IsEnable() == 1);
		break;
	case 1:
		*value = p->m_characterInfo.maxhp;
		break;
	case 2:
		*value = p->m_characterInfo.hp;
		break;
	case 3:
		*value = p->m_characterInfo.maxhp / 3;
		break;
	case 4:
		*value = p->m_characterInfo.sp;
		break;
	case 5:
		if (type)
			*type = 1;
		*value = reinterpret_cast<int>(p->m_characterInfo.accountName);
		break;
	}
	return 1;
}

// OFFSET: 0x00696F6C
// FUNCTION: fn_16656
int CAgitMapRes::NpcSetProperty(int npc, int key, int value)
{
	CNPC* p = GetNPC(npc);
	if (p == 0)
		return 0;
	switch (key)
	{
	case 0:
	{
		if (value == 1)
		{
			if (p->GetType() == NPC_MOB_TYPE)
			{
				p->Revival();
				p->UpdateParameterValue(VAR_GDID, m_guildID);
				p->OnChangeDefense(m_defense, 1);
			}
			else
				p->Enable();
		}
		else if (p->GetType() == NPC_MOB_TYPE)
			g_characterMgr.SendMsg(NULL, p, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
		else
			p->Disable();
		return 1;
	}
	case 2:
		p->UpdateParameterValue(VAR_HP, value);
		break;
	case 4:
		p->UpdateParameterValue(VAR_SP, value);
		break;
	}
	return 1;
}

extern unsigned long g_agitExpelGuildTime;
  // ZoneProcess2nd.cpp; kept out of this unit so it stays a data reference

// OFFSET: 0x00696AF4
// FUNCTION: fn_16646
void CAgitMapRes::InitAgit(const AGIT_DBINFO& in_info)
{
	memcpy_s(m_agitName, 0x18, in_info.agitName, 0x18);
	m_guildID = in_info.guildID;
	m_economy = in_info.economy;
	m_economy = m_economy < 1 ? 1 : m_economy;
	m_economy = m_economy < 100 ? m_economy : 100;
	m_defense = in_info.defense;
	m_defense = m_defense < 1 ? 1 : m_defense;
	m_defense = m_defense < 100 ? m_defense : 100;
	if (m_guildID != 0)
	{
		m_triggerE = in_info.triggerE;
		m_triggerD = in_info.triggerD;
		m_incTime = in_info.nextTime;
		m_payTime = in_info.payTime;
		m_visibleC = in_info.visibleC;
		memcpy_s(m_visibleG, 8, in_info.visibleG, 8);
		Schedule(m_incTime, 1);
		Schedule(m_payTime, 2);
	}
	else
	{
		m_triggerE = 0;
		m_triggerD = 0;
		m_incTime = 0;
		m_payTime = 0;
		m_visibleC = 0;
		memcpy_s(m_visibleG, 8, in_info.visibleG, 8);
	}
	SetNextSaveTime();
	if (m_guildID != 0)
		g_ZGuildMgr.AddAgitGuild(m_guildID);
	g_siegeMsg.insert(std::make_pair(m_mapID, 0));
	m_siegeTimeVersion = IsItPossible(0x20);
	if (CSiegeMgr::GetObj()->IsExist(m_siegeTimeVersion) == true)  // 0x696c40: a castle without siege hours has no such task
		Schedule(CSiegeMgr::GetObj()->GetNext(m_siegeTimeVersion) - g_agitExpelGuildTime * 60, 9);
	InstanceCAgitInvestMgr()->SetSchedule(this);
}

struct GUILDMPOSITION;
struct FLAG_INFO
{
	int GDID;
	char agitName[24];
	std::vector<CNPC*> vt;
};

// OFFSET: 0x006977FB
// FUNCTION: fn_16669
int CAgitMapRes::SetProperty(int in_key, int in_value)
{
	switch (in_key)
	{
	case 0:
		m_economy = in_value;
		break;
	case 4:
		m_defense = in_value;
		break;
	case 8:
	{
		g_ZGuildMgr.OnChangeAgitGuild(m_mapName, (unsigned long)m_guildID, in_value);
		const int old = m_guildID;
		m_guildID = in_value;
		OnChangeOwner(old);
		break;
	}
	case 0xe:
	{
		// 0x69782f: the flags of every castle of this guild, in the towns too. The callers cut the number to 16 bits
		// (0x69bb7d), so that a guild above 32767 has none
		for (const std::pair<const std::string, FLAG_INFO*>& entry : m_agitTable)
		{
			FLAG_INFO* const info = entry.second;
			if (in_value == info->GDID)
			{
				for (CNPC* const flag : info->vt)
					flag->OnChangeGuildID();
			}
		}
		for (int i = 0; i < m_noGuardian; ++i)
			m_guardianArray[i]->OnChangeGuildID();
		break;
	}
	}
	return 1;
}

// OFFSET: 0x00696E3F
// FUNCTION: fn_16654
int CAgitMapRes::Method(int in_key, int in_a, int in_b)
{
	switch (in_key)
	{
	case 0:
		InvestEconomy();
		break;
	case 1:
		InvestDefense();
		break;
	case 2:
		m_payTime = GetServerTime() + 0xd2f00;
		Schedule(m_payTime, 2);
		break;
	case 3:
		if (CSiegeMgr::GetObj()->IsSiege(m_siegeTimeVersion) == true)
			Flush(in_a);  // base: the first value
		break;
	case 4:
		OnChangeDefense(0);
		break;
	}
	return 1;
}

// OFFSET: 0x00696531
// FUNCTION: fn_16632
void CAgitMapRes::Flush(int in_flag)
{
	g_characterMgr.Flush(m_mapID, m_guildID, in_flag);
	m_isDisableSkill = 0;
}

// OFFSET: 0x0069702D
// FUNCTION: fn_16657
void CAgitMapRes::OnChangeDefense(int in_flag)
{
	for (int i = 0; i < m_noGuardian; ++i)
		m_guardianArray[i]->OnChangeDefense(m_defense, in_flag);
	CNPC* pNpc = m_npcArray[1];
	if (pNpc != 0)
		pNpc->OnChangeDefense(m_defense, in_flag);
}

// OFFSET: 0x00697080
// FUNCTION: fn_16658
void CAgitMapRes::OnChangeOwner(int in_oldOwner)
{
	(void)in_oldOwner;
	m_timerQ.clear();
	InstanceCAgitInvestMgr()->SetSchedule(this);
	ClearGuildFlags();
	Flush(0);
	Schedule(GetServerTime() + 7, 6);

	m_isDisableSkill = 1;
	for (int i = 0; i < m_noGuardian; ++i)
	{
		m_guardianArray[i]->ResetATKPercentInfo(0x2713);
		m_guardianArray[i]->ResetEffective(EFST_ATTHASTE_INFINITY, 0);
		m_guardianArray[i]->UpdateParameterValue(VAR_GDID, m_guildID);
	}
	for (int i = 0; i < 3; ++i)
	{
		if (m_npcArray[i] != NULL)
			m_npcArray[i]->UpdateParameterValue(VAR_GDID, m_guildID);
	}
	for (std::vector<CNPC*>::iterator it = m_flagNpc.begin(); it != m_flagNpc.end(); ++it)
		(*it)->UpdateParameterValue(VAR_GDID, m_guildID);

	m_economy = m_economy - 5 < 1 ? 1 : m_economy - 5;
	m_defense = m_defense - 5 < 1 ? 1 : m_defense - 5;
	m_triggerE = 0;
	m_triggerD = 0;
	NpcSetProperty(2, 0, 0);

	if (m_guildID == 0)
	{
		for (int i = 0; i < m_noGuardian; ++i)
			m_guardianArray[i]->Revival();
		if (m_npcArray[1] != 0)
			m_npcArray[1]->Revival();
		m_payTime = 0;
		m_incTime = 0;
		m_createCount = 0;
	}
	else
	{
		m_payTime = 0;
		m_incTime = GetNextDay();
		Schedule(m_incTime, 1);
	}
	Schedule(CSiegeMgr::GetObj()->GetNext(m_siegeTimeVersion), 3);
	OnChangeDefense(1);
	Save(true);
}

// OFFSET: 0x0069634F
// FUNCTION: fn_16627
void CAgitMapRes::ChangeOwner(unsigned long in_GDID)
{
	CCharacter* pCh = g_characterMgr.FastFindCharacter(in_GDID);
	if (pCh == 0)
		return;
	int type = pCh->GetType();
	CPC* pOwner;
	switch (type)
	{
	case 0:
		pOwner = reinterpret_cast<CPC*>(pCh);
		break;
	case 5:
	{
		// ASB6 0x60b80f: a monster that a homunculus owns (CNPC +0x790) stands for that homunculus's owner
		int ownerAID = (int)static_cast<CNPC*>(pCh)->m_myParentAID;
		CCharacter* homun = ownerAID == 0 ? 0 : g_characterMgr.FindCharacter(ownerAID, 8);
		if (homun == 0)
			return;
		pOwner = static_cast<CNpcHomun*>(homun)->GetOwner();
		break;
	}
	case 8:
		pOwner = static_cast<CNpcHomun*>(pCh)->GetOwner();
		break;
	default:
		return;
	}
	if (pOwner == 0)
		return;
	char* pDest = m_empeliumConqueror;
	const char* pName = pOwner->m_characterInfo.characterName;
	*pDest = 0;
	if (pName != 0)
		memcpy(pDest, pName, 0x18);
	int newGDID = 0;
	pOwner->GetParameterValue(VAR_GDID, newGDID);
	if (newGDID != 0 && m_guildID != newGDID)
	{
		g_ZGuildMgr.OnChangeAgitGuild(m_mapName, (unsigned long)m_guildID, newGDID);
		const int old = m_guildID;
		m_guildID = newGDID;
		OnChangeOwner(old);
	}
}

// OFFSET: 0x00696D38
// FUNCTION: fn_16650
bool CAgitMapRes::IsAigitMapInit(unsigned long in_GDID)
{
	unsigned long hour = *(volatile unsigned long*)&g_agitExpelGuildTime * 60;
	if (OpenHour_SiegeMode((short)m_siegeTimeVersion, hour) == 1)
	{
		CCharacter* pCh = g_characterMgr.FindCharacter(in_GDID, 0);
		if (pCh == 0)
			return false;
		in_GDID = 0;
		int& newGDID = (int&)in_GDID;
		pCh->GetParameterValue(VAR_GDID, newGDID);
		if (GetGDID() != (unsigned long)newGDID)
		{
			CGuild* guild = g_ZGuildMgr.SearchGuild(GetGDID());
			if (guild == 0)
				return false;
			if (guild->FindAllyGuild(newGDID) == 0)
				return false;
		}
	}
	return true;
}

std::map<std::string, FLAG_INFO*> CAgitMapRes::m_agitTable;

// OFFSET: 0x00696C80
// FUNCTION: fn_16647
void CAgitMapRes::InsertTable(const char* in_MapName, int in_GuildID, const char* in_AgitName)
{
	FLAG_INFO* info = new (std::nothrow) FLAG_INFO;
	if (info != 0)
	{
		info->GDID = in_GuildID;
		memcpy_s(info->agitName, sizeof(info->agitName), in_AgitName, sizeof(info->agitName));
		m_agitTable[in_MapName] = info;
	}
}

// OFFSET: 0x0069735A
// FUNCTION: fn_16662
bool CAgitMapRes::RegisterFlag(const char* mapName, CNPC* npc)
{
	std::map<std::string, FLAG_INFO*>::iterator it = m_agitTable.find(mapName);
	if (it != m_agitTable.end())
	{
		FLAG_INFO* info = it->second;
		info->vt.push_back(npc);
		npc->UpdateParameterValue(VAR_GDID, info->GDID);
		return true;
	}
	return false;
}

// OFFSET: 0x0069725E
// FUNCTION: fn_16659
void CAgitMapRes::OnNotifyFromInter(const char* in_mapName, int in_GDID)
{
	std::map<std::string, FLAG_INFO*>::iterator it = m_agitTable.find(in_mapName);
	if (it == m_agitTable.end())
		return;
	FLAG_INFO* info = it->second;
	info->GDID = in_GDID;
	std::vector<CNPC*>& flags = info->vt;
	for (std::vector<CNPC*>::iterator n = flags.begin(); n != flags.end(); ++n)
		(*n)->UpdateParameterValue(VAR_GDID, info->GDID);
}

// OFFSET: 0x0069678E
// FUNCTION: fn_16642
int CAgitMapRes::GetProPertyByMapName(char* mapName, int key, int& type)
{
	if (mapName != NULL)
	{
		type = 0;
		switch (key)
		{
		case 8:
		{
			std::map<std::string, FLAG_INFO*>::iterator it = m_agitTable.find(mapName);
			if (it != m_agitTable.end())
				return it->second->GDID;
			break;
		}
		case 9:
		{
			type = 1;
			std::map<std::string, FLAG_INFO*>::iterator it = m_agitTable.find(mapName);
			if (it != m_agitTable.end())
				return (int)it->second->agitName;
			return (int)"";  // base: an empty text, not a null pointer
		}
		case 10:
		{
			type = 1;
			std::map<std::string, FLAG_INFO*>::iterator it = m_agitTable.find(mapName);
			if (it != m_agitTable.end())
			{
				CGuild* guild = g_ZGuildMgr.SearchGuild(it->second->GDID);
				if (guild != 0)
					return (int)guild->GetGuildName();
			}
			return (int)"";
		}
		case 11:
		{
			type = 1;
			std::map<std::string, FLAG_INFO*>::iterator it = m_agitTable.find(mapName);
			if (it != m_agitTable.end())
			{
				CGuild* guild = g_ZGuildMgr.SearchGuild(it->second->GDID);
				if (guild != 0)
					return (int)CCharacterNameDictionary::GetObj()->GetActorName(guild->GetMasterGID());  // 0x69682b: a null pointer if it isn't there
			}
			return (int)"";
		}
		}
	}
	return 0;
}

// OFFSET: 0x00697625
// FUNCTION: fn_16664
void CAgitMapRes::RegisterNPC(CNPC* npc)
{
	if (static_cast<unsigned short>(npc->m_characterInfo.job) != 0x2d2)
		return;
	m_flagNpc.push_back(npc);
	npc->UpdateParameterValue(VAR_GDID, m_guildID);
}

// Parses "SUN19MON21" style text: 5 chars per entry (3-letter day, 2-digit hour). Both siege variants share the shape.
static const char* const g_siegeDayNames[7] = { "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT" };

// inlined into both SetSiegeTime and SetSiegeTime_v15 in the base build (no ParseSiegeTime there)
static __forceinline bool ParseSiegeTime(const char* str, int period, int* table, int* isDay, int* next, int* sHour, int* siegePeriod, int* empeliumLife)
{
	int n = (int)(strlen(str) / 5);
	if (n < 1 || n > 7)
		return false;
	int days[7];
	char tmp[3] = { 0 };
	int hours[7] = { 0 };
	for (int i = 0; i < n; ++i)
		days[i] = -1;
	for (int d = 0; d < 7; ++d)
	{
		const char* p = str;
		for (int i = 0; i < n; ++i, p += 5)
		{
			if (memcmp(p, g_siegeDayNames[d], 3) == 0)
			{
				days[i] = d;
				tmp[0] = p[3];
				tmp[1] = p[4];
				hours[i] = atoi(tmp);
			}
		}
	}
	for (int i = 0; i < n; ++i)
	{
		if (days[i] == -1 || hours[i] < 0 || hours[i] >= 24)
			return false;
	}
	memset(sHour, 0, 7 * sizeof(int));
	for (int i = 0; i < n; ++i)
		sHour[days[i]] = hours[i];
	memset(isDay, 0, 7 * sizeof(int));
	for (int i = 0; i < n; ++i)
		isDay[days[i]] = 1;
	int pos = days[0];
	for (int i = 0; i < n; ++i)
	{
		int nextDay;
		if (i != n - 1)
			nextDay = days[i + 1];
		else
			nextDay = days[0];
		int gap = nextDay - days[i];
		if (gap <= 0)
			gap += 7;
		if (gap > 0)
		{
			do
			{
				--gap;
				next[pos] = nextDay;
				table[pos] = gap;
				pos = (pos + 1) % 7;
			} while (gap > 0);
		}
	}
	*siegePeriod = period;
	*empeliumLife = period * 3600;
	return true;
}


bool CAgitMapRes::SetSiegeTime(const char* str, int period)
{
	return CSiegeMgr::GetObj()->Set(1, str, period);
}

bool CAgitMapRes::SetSiegeTime_v15(const char* str, int period)
{
	return CSiegeMgr::GetObj()->Set(2, str, period);
}

// OFFSET: 0x006973D1
// FUNCTION: fn_16663
int CAgitMapRes::RegisterNPC(int type, CNPC* npc, int* isRegistered)
{
	*isRegistered = 1;
	switch (type)
	{
	case 0:
	{
		if (m_noGuardian >= 8)
			return 0;
		npc->UpdateParameterValue(VAR_GDID, m_guildID);
		const int job = npc->m_characterInfo.job;
		if (job != JT_ARCHER_GUARDIAN && job != JT_KNIGHT_GUARDIAN && job != JT_SOLDIER_GUARDIAN)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\agitmapres.cpp", 918, "[AGIT] This isn't a GUARDIAN JOB TYPE, NpcJobType(%d), noGuradian(%d)", job, m_noGuardian);
		m_guardianArray[m_noGuardian] = npc;
		npc->OnChangeDefense(m_defense, 1);
		if (m_visibleG[m_noGuardian] == 0)
			*isRegistered = 0;
		++m_noGuardian;
		return 1;
	}
	case 1:
		if (m_npcArray[0] != 0)
			return 0;
		m_npcArray[0] = npc;
		break;
	case 2:
		if (m_npcArray[1] != 0)
			return 0;
		m_npcArray[1] = npc;
		npc->OnChangeDefense(m_defense, 1);
		if (m_guildID == 0)
		{
			if (CSiegeMgr::GetObj()->IsExist(m_siegeTimeVersion) == true)
				*isRegistered = 1;
			else
				*isRegistered = 0;
			break;
		}
		if (CSiegeMgr::GetObj()->IsSiege(m_siegeTimeVersion) == true)
		{
			m_createCount = 1;
			*isRegistered = 1;
			Schedule(CSiegeMgr::GetObj()->GetNext(m_siegeTimeVersion) + CSiegeMgr::GetObj()->GetSeconds(m_siegeTimeVersion), 4);
			m_isPKTime = 1;
		}
		else
		{
			m_createCount = 0;
			*isRegistered = 0;
			if (CSiegeMgr::GetObj()->IsExist(m_siegeTimeVersion) == true)
			{
				Schedule(CSiegeMgr::GetObj()->GetNext(m_siegeTimeVersion), 3);
				const int life = CInstantMapConfiguration::GetObj()->GetExpectMaximumLifeMinute();
				Schedule(CSiegeMgr::GetObj()->GetNext(m_siegeTimeVersion) - life, 7);
			}
		}
		break;
	case 3:
		if (m_npcArray[2] != 0)
			return 0;
		m_npcArray[2] = npc;
		if (m_visibleC == 0)
			NpcSetProperty(2, 0, 0);
		break;
	case 4:
		m_treasureNpc.push_back(npc);
		*isRegistered = 0;
		return 1;
	default:
		break;
	}
	npc->UpdateParameterValue(VAR_GDID, m_guildID);
	return 1;
}

// the other guilds' members are sent out of the castle map, then the flag at +0x810 is cleared
// OFFSET: 0x00696511
// FUNCTION: fn_16631
void CAgitMapRes::ExpelOtherGuild()
{
	CCharacterMgr::GetObj()->ExpelOtherGuild(m_mapID, m_guildID);
	m_isDisableSkill = 0;
}

// the count at +0x788 divided by 5, plus 4
// OFFSET: 0x00696ABF
// FUNCTION: fn_16644
int CAgitMapRes::GetTreasureBoxCount()
{
	return m_economy / 5 + 4;
}

// the treasure boxes (a vector of CNPC* at +0x7ec) come back one by one, as many as GetTreasureBoxCount says
// OFFSET: 0x00696E10
// FUNCTION: fn_16653
void CAgitMapRes::MakeTreasure()
{
	int count = GetTreasureBoxCount();
	std::vector<CNPC*>::iterator it = m_treasureNpc.begin();
	while (it != m_treasureNpc.end() && count > 0)
	{
		(*it)->Revival();
		--count;
		++it;
	}
}

// CMapRes's virtuals the castle overrides, and the timer that runs its scheduled messages
// (base build AgitMapRes.obj; GetGDID reads the owner guild at +0x76c, Load and Reset are CMapRes's)
// OFFSET: 0x0069660A
// FUNCTION: fn_16636
unsigned long CAgitMapRes::GetGDID()
{
	return m_guildID;
}

// OFFSET: 0x00696E07
// FUNCTION: fn_16652
int CAgitMapRes::Load(const char* fName, int mapID, int mapType)
{
	return CMapRes::Load(fName, mapID, mapType);
}

// OFFSET: 0x00697669
// FUNCTION: fn_16665
void CAgitMapRes::Reset()
{
	CMapRes::Reset();
}

typedef std::multimap<long, int> AgitSchedule;
  // m_timerQ: time -> message (Schedule, PCPacketHandler.cpp)

// every message whose time has passed, in time order, each erased once handled
// OFFSET: 0x006972CF
// FUNCTION: fn_16660
void CAgitMapRes::OnTimer()
{
	long now = GetServerTime();
	AgitSchedule::iterator it = m_timerQ.begin();
	while (it != m_timerQ.end())
	{
		if (now <= it->first)
			break;
		TimerProc(it->first, it->second);
		it = m_timerQ.erase(it);
	}
}

// one scheduled message (message 0x25 tells the castle's guardian of a siege or investment event, par1 the event): 0 flush, 1 the daily turn (economy and defense investments, treasure), 2 the economy
// method, 3 a siege starts, 4 it ends, 5 save, 6 the owner changed, 7/8 instant maps disallowed/allowed around a
// siege, 9 the other guilds expelled, 10-13 the investment states, 14 their schedule renewed
// OFFSET: 0x00697909
// FUNCTION: fn_16670
void CAgitMapRes::TimerProc(long in_time, unsigned long in_msg)
{
	int value = 0;
	CZNPC2Msg msg;
	switch (in_msg)
	{
	case 14:
		if (m_npcArray[0] == 0)
			break;
		{
			AgitSchedule::const_iterator it = m_timerQ.begin();
			while (it != m_timerQ.end())
			{
				switch (it->second)
				{
				case 10:
				case 11:
				case 12:
				case 13:
					it = m_timerQ.erase(it);
					break;
				default:
					++it;
					break;
				}
			}
		}
		InstanceCAgitInvestMgr()->SetSchedule(this);
		break;
	case 10:
		if (m_npcArray[0] != NULL)
		{
			InstanceCAgitInvestMgr()->SetAgitInvestMsg(0);
			msg.SetMsgID(ZNPC2MSG_CALLEVENT);
			msg.par1 = 13;
			g_npcSvr.SendMsg(0, m_npcArray[0]->GetAccountID(), &msg);
			Schedule(InstanceCAgitInvestMgr()->GetNextTM(0), 10);
		}
		break;
	case 11:
		if (m_npcArray[0] != NULL)
		{
			InstanceCAgitInvestMgr()->SetAgitInvestMsg(1);
			msg.SetMsgID(ZNPC2MSG_CALLEVENT);
			msg.par1 = 13;
			g_npcSvr.SendMsg(0, m_npcArray[0]->GetAccountID(), &msg);
			Schedule(InstanceCAgitInvestMgr()->GetNextTM(1), 11);
		}
		break;
	case 12:
		if (m_npcArray[0] != NULL)
		{
			InstanceCAgitInvestMgr()->SetAgitInvestMsg(2);
			msg.SetMsgID(ZNPC2MSG_CALLEVENT);
			msg.par1 = 13;
			g_npcSvr.SendMsg(0, m_npcArray[0]->GetAccountID(), &msg);
			Schedule(InstanceCAgitInvestMgr()->GetNextTM(2), 12);
		}
		break;
	case 13:
		if (m_npcArray[0] != NULL)
		{
			InstanceCAgitInvestMgr()->SetAgitInvestMsg(3);
			msg.SetMsgID(ZNPC2MSG_CALLEVENT);
			msg.par1 = 13;
			g_npcSvr.SendMsg(0, m_npcArray[0]->GetAccountID(), &msg);
			Schedule(InstanceCAgitInvestMgr()->GetNextTM(3), 13);
		}
		break;
	case 9:
		ExpelOtherGuild();
		break;
	case 7:
		if (m_bInstantMapBlockRequest == false && CInstantMapConfiguration::GetObj()->IsAllow() == true)
		{
			m_bInstantMapBlockRequest = true;
			InstantMap::Send_PACKET_ZI_INSTANTMAP_ALLOW(false, PACKET_ZI_INSTANTMAP_ALLOW::WHY_AGITWAR_START);
		}
		break;
	case 8:
		if (m_bInstantMapBlockRequest == true && CInstantMapConfiguration::GetObj()->IsAllow() == true)
		{
			m_bInstantMapBlockRequest = false;
			InstantMap::Send_PACKET_ZI_INSTANTMAP_ALLOW(true, PACKET_ZI_INSTANTMAP_ALLOW::WHY_AGITWAR_END);
		}
		break;
	case 0:
		Flush(0);
		break;
	case 1:
		if (m_guildID == 0)
			break;
		m_incTime = GetNextDay();
		Schedule(m_incTime, 1);
		if (m_triggerE != 0)
		{
			m_economy += m_triggerE;
			m_triggerE = 0;
			if (g_ZGuildMgr.GetGuildSkillLevel(m_guildID, 0x271e) >= 1
				&& GetServerRandom(0, 20000) % 100 < 50)
				++m_economy;
			if (m_economy > 100)
				m_economy = 100;
		}
		if (m_triggerD != 0)
		{
			m_defense += m_triggerD;
			m_triggerD = 0;
			if (m_defense > 100)
				m_defense = 100;
			else
				OnChangeDefense(0);
		}
		MakeTreasure();
		break;
	case 2:
		if (m_guildID == 0)
			break;
		NpcGetProperty(2, 0, &value, 0);
		if (value != 0)
			Method(2, 0, 0);
		break;
	case 3:
		if (m_guildID == 0)
			break;
		if (m_createCount == 0)
		{
			Flush(0);
			m_isPKTime = 1;
			UpdateLastSiegeMsg(m_mapID, 1);
			if (m_npcArray[0] != NULL)
			{
				msg.SetMsgID(ZNPC2MSG_CALLEVENT);
				msg.par1 = 7;
				g_npcSvr.SendMsg(0, m_npcArray[0]->GetAccountID(), &msg);
			}
		}
		++m_createCount;
		NpcGetProperty(1, 0, &value, 0);
		if (value == 0)
		{
			NpcSetProperty(1, 0, 1);
			if (m_npcArray[1] != NULL)
				m_npcArray[1]->OnChangeDefense(m_defense, 1);
		}
		Schedule(in_time + CSiegeMgr::GetObj()->GetSeconds(m_siegeTimeVersion), 4);
		break;
	case 4:
		m_createCount = 0;
		m_isPKTime = 0;
		UpdateLastSiegeMsg(m_mapID, 0);
		if (m_npcArray[0] != NULL)
		{
			msg.SetMsgID(ZNPC2MSG_CALLEVENT);
			msg.par1 = 7;
			g_npcSvr.SendMsg(0, m_npcArray[0]->GetAccountID(), &msg);
		}
		NpcGetProperty(1, 0, &value, 0);
		if (value == 1)
			NpcSetProperty(1, 0, 0);
		{
			const long next = CSiegeMgr::GetObj()->GetNext(m_siegeTimeVersion);
			Schedule(next, 3);
			Schedule(next - g_agitExpelGuildTime * 60, 9);
			Schedule((long)time(NULL) + 120, 8);
		}
		break;
	case 5:
		Save(true);
		break;
	case 6:
		UpdateLastSiegeMsg(m_mapID, 2);
		if (m_npcArray[0] != NULL)
		{
			msg.SetMsgID(ZNPC2MSG_CALLEVENT);
			msg.par1 = 7;
			g_npcSvr.SendMsg(0, m_npcArray[0]->GetAccountID(), &msg);
		}
		break;
	}
}

// OFFSET: 0x0069655A
// FUNCTION: fn_16633
CAgitMapRes::lcChargeShoutFlagInfo CAgitMapRes::GetGuildFlag(unsigned long in_GDID) const
{
	std::map<unsigned long, lcChargeShoutFlagInfo>::const_iterator it = m_guildFlags.find(in_GDID);
	if (it == m_guildFlags.end())
		return lcChargeShoutFlagInfo(0, 0, 0);
	return it->second;
}

// OFFSET: 0x00697777
// FUNCTION: fn_16667
void CAgitMapRes::AddGuildFlag(unsigned long in_GDID, unsigned long in_AID, int in_xPos, int in_yPos)
{
	const lcChargeShoutFlagInfo& flag = lcChargeShoutFlagInfo(in_AID, in_xPos, in_yPos);
	m_guildFlags.insert(std::map<unsigned long, lcChargeShoutFlagInfo>::value_type(in_GDID, flag));
}

// OFFSET: 0x006964CF
// FUNCTION: fn_16630
void CAgitMapRes::RemoveGuildFlag(unsigned long in_GDID, unsigned long in_AID)
{
	std::map<unsigned long, lcChargeShoutFlagInfo>::iterator it = m_guildFlags.find(in_GDID);
	if (it != m_guildFlags.end() && in_AID == it->second.AID)
		m_guildFlags.erase(it);
}

// OFFSET: 0x0069644C
// FUNCTION: fn_16629
void CAgitMapRes::ClearGuildFlags()
{
	std::map<unsigned long, lcChargeShoutFlagInfo>::iterator it = m_guildFlags.begin();
	while (it != m_guildFlags.end())
	{
		lcChargeShoutFlagInfo guildFlag = it->second;
		it = m_guildFlags.erase(it);
		CCharacter* flag = CCharacterMgr::GetObj()->FindCharacter(guildFlag.AID, 1);
		if (flag != NULL)
			CCharacterMgr::GetObj()->SendMsg(NULL, flag, CM_DISAPPEAR, 2, 0, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x00696229
// FUNCTION: fn_16623
CAgitMapRes::~CAgitMapRes()
{
	CAgitMapRes::Reset();
}


// OFFSET: 0x00696DBD
// FUNCTION: fn_16651
bool CAgitMapRes::IsBeforeSiege()
{
	if (CSiegeMgr::GetObj()->IsSiege(m_siegeTimeVersion) != true)
	{
		const int now = GetServerTime();
		const int remain = CSiegeMgr::GetObj()->GetNext(m_siegeTimeVersion) - now;
		if (remain <= CGVar::GetObj()->GetBeforeSiegeBlockMoveTime() * 60)
			return true;
	}
	return false;
}
