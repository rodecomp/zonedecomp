// CHuntingList: CTimeList's code for a map<int, int> (TimeList.cpp): the base build's ICF keeps this unit's copies of
// DeleteHuntingList and ClearHuntingList under CTimeList's names, and CTimeList's copy of WriteBinary.
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "HuntingList.h"
#include <stdio.h>
#include <string.h>

// OFFSET: 0x00682BEE
// FUNCTION: fn_16073
CHuntingList::CHuntingList()
{
}

// OFFSET: 0x00682C19
// FUNCTION: fn_16074
CHuntingList::~CHuntingList()
{
}

// OFFSET: 0x00682EAB
// FUNCTION: fn_16082
bool CHuntingList::IsHuntingListFull()
{
	if (m_mob2Count.size() >= MAX_HUNTINGLIST)
		return true;
	return false;
}

// OFFSET: 0x00682E66
// FUNCTION: fn_16081
int CHuntingList::FindHuntingList(int mobID)
{
	std::map<int, int>::const_iterator iter = m_mob2Count.find(mobID);
	if (iter != m_mob2Count.end())
		return m_mob2Count[mobID];
	return -1;
}

// OFFSET: 0x00682C87
// FUNCTION: fn_16076
int CHuntingList::AddHuntingList(int mobID)
{
	if (m_mob2Count.size() >= MAX_HUNTINGLIST)
		return 1;

	std::map<int, int>::const_iterator iter = m_mob2Count.find(mobID);
	if (iter != m_mob2Count.end())
		return 2;

	m_mob2Count[mobID] = 0;
	return 0;
}

// OFFSET: 0x00682D08
// FUNCTION: fn_16078
bool CHuntingList::DeleteHuntingList(int mobID)
{
	std::map<int, int>::const_iterator iter = m_mob2Count.find(mobID);
	if (iter != m_mob2Count.end())
	{
		m_mob2Count.erase(mobID);
		return true;
	}
	return false;
}

// OFFSET: 0x00682F67
// FUNCTION: fn_16085
bool CHuntingList::SetHuntingList(int mobID, int count)
{
	std::map<int, int>::const_iterator iter = m_mob2Count.find(mobID);
	if (iter != m_mob2Count.end())
	{
		m_mob2Count[mobID] = count;
		return true;
	}
	return false;
}

// OFFSET: 0x0047818F
// FUNCTION: fn_03459
void CHuntingList::ClearHuntingList()
{
	m_mob2Count.clear();
}

// OFFSET: 0x00682EFA
// FUNCTION: fn_16084
int CHuntingList::ReadBinary(unsigned char* buf, int len)
{
	if (buf == NULL || len < 0)
		return 1;

	while (len >= 8)
	{
		int mobID;
		int count;
		memcpy(&mobID, buf, 4);
		memcpy(&count, buf + 4, 4);
		buf += 8;
		len -= 8;
		m_mob2Count[mobID] = count;
	}
	return 0;
}

// OFFSET: 0x00682FBD
// FUNCTION: fn_16087
int CHuntingList::WriteBinary(unsigned char* buf, int& len)
{
	if (buf == NULL)
		return 1;

	len = m_mob2Count.size() * 8;
	for (std::map<int, int>::iterator iter = m_mob2Count.begin(); iter != m_mob2Count.end(); ++iter)
	{
		int mobID = iter->first;
		int count = iter->second;
		memcpy(buf, &mobID, 4);
		memcpy(buf + 4, &count, 4);
		buf += 8;
	}
	return 0;
}

// OFFSET: 0x00682EB4
// FUNCTION: fn_16083
bool CHuntingList::PlusOneCount(int mobID)
{
	std::map<int, int>::const_iterator iter = m_mob2Count.find(mobID);
	if (iter != m_mob2Count.end())
	{
		++m_mob2Count[mobID];
		return true;
	}
	return false;
}

// OFFSET: 0x00682DCB
// FUNCTION: fn_16080
void CHuntingList::DisplayHuntingList(std::string& out)
{
	for (std::map<int, int>::iterator iter = m_mob2Count.begin(); iter != m_mob2Count.end(); ++iter)
	{
		const int mob = iter->first;
		const int count = iter->second;
		const char* monsterName = g_monParameter.GetMonsterName(mob);
		if (monsterName == NULL)
			continue;
		char buf[711];
		sprintf_s(buf, sizeof(buf), "%s : %d, ", monsterName, count);
		out += buf;
	}
}

// OFFSET: 0x00682D42
// FUNCTION: fn_16079
void CHuntingList::DisplayHuntingList2(std::string& out)
{
	for (std::map<int, int>::iterator iter = m_mob2Count.begin(); iter != m_mob2Count.end(); ++iter)
	{
		char buf[351];
		sprintf_s(buf, sizeof(buf), "%d : %d, ", iter->first, iter->second);
		out += buf;
	}
}

// OFFSET: 0x00682FB0
// FUNCTION: fn_16086
int CHuntingList::UseHuntingList()
{
	int remain = MAX_HUNTINGLIST - m_mob2Count.size();
	if (remain < 0)
		return -1;
	return remain;
}

// OFFSET: 0x00682CDA
// FUNCTION: fn_16077
int CHuntingList::CheckHuntingList(int mobID)
{
	std::map<int, int>::const_iterator iter = m_mob2Count.find(mobID);
	return iter != m_mob2Count.end();
}
