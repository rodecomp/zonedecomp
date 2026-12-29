// LTCG passes `this` on the stack to the constructor, FindTimeList, AddTimeList and SetTimeList, in eax to
// IsTimeListFull, in ecx with the length in eax to ReadBinary, in esi with the buffer in eax to WriteBinary, and in
// ebx to DisplayTimeList.
#define _USE_32BIT_TIME_T  // the zone's time_t is 32 bits (time() calls _time32)
#include "TimeList.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

// OFFSET: 0x00683092
// FUNCTION: fn_16089
CTimeList::CTimeList()
{
}

// OFFSET: 0x006830BD
// FUNCTION: fn_16090
CTimeList::~CTimeList()
{
}

// OFFSET: 0x00683279
// FUNCTION: fn_16095
bool CTimeList::IsTimeListFull()
{
	if (m_index2Time.size() >= MAX_TIMELIST)
		return true;
	return false;
}

// OFFSET: 0x00683223
// FUNCTION: fn_16094
long CTimeList::FindTimeList(int index)
{
	std::map<int, long>::const_iterator iter = m_index2Time.find(index);
	if (iter != m_index2Time.end())
	{
		const long& startTime = m_index2Time[index];
		const long elapsed = time(NULL) - startTime;
		return elapsed > 0 ? elapsed : 0;
	}
	return -1;
}

// OFFSET: 0x0068312B
// FUNCTION: fn_16092
int CTimeList::AddTimeList(int index)
{
	if (m_index2Time.size() >= MAX_TIMELIST)
		return 1;

	if (m_index2Time.find(index) != m_index2Time.end())
		return 2;

	long& startTime = m_index2Time[index];
	startTime = time(NULL);
	return 0;
}

// FOLDED: fn_16078
bool CTimeList::DeleteTimeList(int index)
{
	std::map<int, long>::const_iterator iter = m_index2Time.find(index);
	if (iter != m_index2Time.end())
	{
		m_index2Time.erase(index);
		return true;
	}
	return false;
}

// OFFSET: 0x006832EF
// FUNCTION: fn_16097
bool CTimeList::SetTimeList(int index, int time)
{
	std::map<int, long>::const_iterator iter = m_index2Time.find(index);
	if (iter != m_index2Time.end())
	{
		m_index2Time[index] += time;
		return true;
	}
	return false;
}

// FOLDED: fn_03459
void CTimeList::ClearTimeList()
{
	m_index2Time.clear();
}

// OFFSET: 0x00683282
// FUNCTION: fn_16096
int CTimeList::ReadBinary(unsigned char* buf, int len)
{
	if (buf == NULL || len < 0)
		return 1;

	while (len >= 8)
	{
		int index;
		long time;
		memcpy(&index, buf, 4);
		memcpy(&time, buf + 4, 4);
		buf += 8;
		len -= 8;
		m_index2Time[index] = time;
	}
	return 0;
}

// FOLDED: fn_16087
int CTimeList::WriteBinary(unsigned char* buf, int& len)
{
	if (buf == NULL)
		return 1;

	len = m_index2Time.size() * 8;
	for (std::map<int, long>::iterator iter = m_index2Time.begin(); iter != m_index2Time.end(); ++iter)
	{
		int index = iter->first;
		long time = iter->second;
		memcpy(buf, &index, 4);
		memcpy(buf + 4, &time, 4);
		buf += 8;
	}
	return 0;
}

// OFFSET: 0x00683185
// FUNCTION: fn_16093
void CTimeList::DisplayTimeList(std::string& out)
{
	for (std::map<int, long>::iterator iter = m_index2Time.begin(); iter != m_index2Time.end(); ++iter)
	{
		int index = iter->first;
		char buf[1751];
		sprintf_s(buf, sizeof(buf), "%d : %d, ", index, time(NULL) - iter->second);
		out += buf;
	}
}
