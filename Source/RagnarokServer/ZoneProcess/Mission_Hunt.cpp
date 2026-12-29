// LTCG passes CHuntInfo's `this` in eax (SetMission's mob, quest and hunt IDs in ecx, edx and esi),
// CPCHuntMissionMgr's constructor `this` on the stack (CPCQuestEvent's member) and Reset's in esi.
#include "Mission_Hunt.h"
#include "CRecycleQuestEventObjectMgr.h"
#include <new>

// OFFSET: 0x006BE8D8
// FUNCTION: fn_17534
CHuntInfo::CHuntInfo()
{
	m_questID = 0;
	m_huntCount = 0;
	m_maxCount = 0;
	m_huntIdent = 0;
	m_mobGID = 0;
}

// OFFSET: 0x006BE8F4
// FUNCTION: fn_17535
CHuntInfo::~CHuntInfo()
{
	m_questID = 0;
	m_huntCount = 0;
	m_maxCount = 0;
	m_huntIdent = 0;
	m_mobGID = 0;
}

// OFFSET: 0x006BE96A
// FUNCTION: fn_17541
bool CHuntInfo::SetMission(QUEST_HUNT_IDENT_U in_huntIdent, unsigned int in_questID, unsigned long in_mobGID, int in_maxCount,
	int in_count)
{
	if (in_mobGID < 1 || in_questID < 1 || in_huntIdent < 1)
		return false;

	m_questID = in_questID;
	m_mobGID = in_mobGID;
	m_huntCount = in_count;
	m_huntIdent = in_huntIdent;
	m_maxCount = in_maxCount;
	return true;
}

// OFFSET: 0x006BE9BA
// FUNCTION: fn_17542
bool CHuntInfo::SetMissionEx(__int64 in_huntIdent, unsigned int in_questID, unsigned long in_mobGID,
	int in_minLevel, int in_maxLevel, unsigned int in_flag, int in_maxCount, int in_count)
{
	if (in_questID < 1 || in_huntIdent < 1)
		return false;
	if (in_mobGID != 0 && (in_flag != 0 || in_minLevel != 0 || in_maxLevel != 0))
		return false;

	m_questID = in_questID;
	m_huntIdent = in_huntIdent;
	m_mobGID = in_mobGID;
	m_huntCount = in_count;
	m_minLevel = in_minLevel;
	m_maxLevel = in_maxLevel;
	m_flag = in_flag;
	m_maxCount = in_maxCount;
	return true;
}

// OFFSET: 0x006BE93C
// FUNCTION: fn_17538
int CHuntInfo::GetCount()
{
	return m_huntCount;
}

// OFFSET: 0x006BE952
// FUNCTION: fn_17540
int CHuntInfo::PlusOneCount()
{
	if (m_maxCount > m_huntCount)
		++m_huntCount;
	return m_huntCount;
}

// OFFSET: 0x006BE930
// FUNCTION: fn_17537
bool CHuntInfo::GetCompleteHunting()
{
	if (m_maxCount <= m_huntCount)
		return true;
	return false;
}

// OFFSET: 0x00705625
// FUNCTION: fn_19472
CPCHuntMissionMgr::CPCHuntMissionMgr()
{
	m_map.clear();
}

// OFFSET: 0x0070565C
// FUNCTION: fn_19473
CPCHuntMissionMgr::~CPCHuntMissionMgr()
{
	this->Reset();
}

// OFFSET: 0x0070573D
// FUNCTION: fn_19476
void CPCHuntMissionMgr::Reset()
{
	for (std::map<QUEST_HUNT_IDENT_U, CHuntInfo*>::iterator iter = m_map.begin(); iter != m_map.end(); ++iter)
	{
		CRecycleQuestEventObjectMgr::GetObj()->FreeHuntInfo(iter->second);
	}
	m_map.clear();
}

// OFFSET: 0x007056D7
// FUNCTION: fn_19475
CHuntInfo* CPCHuntMissionMgr::Get(QUEST_HUNT_IDENT_U in_questID)
{
	CHuntInfo* info = NULL;
	std::map<QUEST_HUNT_IDENT_U, CHuntInfo*>::const_iterator iter = m_map.find(in_questID);
	if (iter != m_map.end())
	{
		info = iter->second;
	}
	else
	{
		info = CRecycleQuestEventObjectMgr::GetObj()->AllocHuntInfo();
		m_map.insert(std::make_pair(in_questID, info));
	}
	return info;
}

