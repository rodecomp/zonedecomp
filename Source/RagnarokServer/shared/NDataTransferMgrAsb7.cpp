// NDataTransferMgr: decompiled (ASB7 0x75ab1f-0x75b2b2).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "NDataTransferMgrAsb7.h"
#include "NSystemAsb6.h"
#include <time.h>
#include <algorithm>
#include <new>

namespace
{
	class lcDataTransferKeyGenerator
	{
		unsigned int m_Cnt;
public:
		lcDataTransferKeyGenerator() : m_Cnt(0) {}
		virtual ~lcDataTransferKeyGenerator() {}
		unsigned int operator()()  // never 0: that is no data
		{
			if (m_Cnt == 0xffffffff)
				m_Cnt = 0;
			return ++m_Cnt;
		}
	};

	lcDataTransferKeyGenerator InstancelcDataTransferKeyGenerator;
}

NDataTransferMgr* NDataTransferMgr::m_cpSelf = NULL;

// OFFSET: 0x0075AB1F
// FUNCTION: fn_22097
NDataTransferMgr::NDataTransferMgr()
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x0075AC34
// FUNCTION: fn_22101
NDataTransferMgr::~NDataTransferMgr()
{
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0075AD7F
// FUNCTION: fn_22106
bool NDataTransferMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) NDataTransferMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0075ADE9
// FUNCTION: fn_22107
void NDataTransferMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0075AE01
// FUNCTION: fn_22108
std::vector<unsigned char> NDataTransferMgr::Get(const unsigned int in_Key)
{
	NSYSTEM::NSyncObject sync(m_CS);
	std::vector<unsigned char> data;
	std::deque<lcData>::iterator iter = std::find_if(m_DataList.begin(), m_DataList.end(),
		[in_Key](const lcData& in_Data) { return in_Key == in_Data.m_Key; });
	if (iter != m_DataList.end())
	{
		data.swap(iter->m_data);
		m_DataList.erase(iter);
	}
	return data;
}

// OFFSET: 0x0075AF3B
// FUNCTION: fn_22109
unsigned int NDataTransferMgr::Put(const unsigned char* const in_cpBegin, const unsigned char* const in_cpEnd)
{
	NSYSTEM::NSyncObject sync(m_CS);
	const unsigned long now = (unsigned long)time(NULL);
	const unsigned int key = InstancelcDataTransferKeyGenerator();
	std::vector<unsigned char> data(in_cpBegin, in_cpEnd);
	m_DataList.push_back(lcData(key, now, data));
	if (m_DataList.front().m_Time + 30 < now)
		m_DataList.pop_front();
	return key;
}
