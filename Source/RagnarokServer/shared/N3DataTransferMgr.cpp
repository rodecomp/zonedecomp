// N3DataTransferMgr: decompiled. Put stores a copy of the data under a new key and drops the oldest entry once it is
// more than 30 seconds old; Get and GetStr return a copy (an empty one for an unknown key).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "N3DataTransferMgr.h"
#include "N3SyncObject.h"
#include "NSystemAsb6.h"
#include <time.h>
#include <new>

namespace
{
	class lcDataTransferKeyGenerator
	{
		unsigned int m_Cnt;
public:
		lcDataTransferKeyGenerator() : m_Cnt(0) {}
		virtual ~lcDataTransferKeyGenerator() {}
		unsigned int operator()() { return m_Cnt++; }
	};

	lcDataTransferKeyGenerator InstancelcDataTransferKeyGenerator;
}

N3DataTransferMgr* N3DataTransferMgr::m_cpSelf;

// OFFSET: 0x00769230
// FUNCTION: fn_22327
N3DataTransferMgr::N3DataTransferMgr()
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x007693C1
// FUNCTION: fn_22333
N3DataTransferMgr::~N3DataTransferMgr()
{
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0076950F
// FUNCTION: fn_22338
bool N3DataTransferMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) N3DataTransferMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x00769579
// FUNCTION: fn_22339
void N3DataTransferMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00769619
// FUNCTION: fn_22341
std::string N3DataTransferMgr::GetStr(const unsigned int in_Key)
{
	N3SyncObject sync(m_CS);

	DATAMAP::const_iterator iter = m_DataMap.find(in_Key);
	if (iter != m_DataMap.end())
		return std::string(iter->second.m_data.begin(), iter->second.m_data.end());

	return std::string();
}

// OFFSET: 0x00769591
// FUNCTION: fn_22340
std::vector<unsigned char> N3DataTransferMgr::Get(const unsigned int in_Key)
{
	N3SyncObject sync(m_CS);

	DATAMAP::const_iterator iter = m_DataMap.find(in_Key);
	if (iter != m_DataMap.end())
		return iter->second.m_data;

	return std::vector<unsigned char>();
}

// OFFSET: 0x00769761
// FUNCTION: fn_22343
unsigned int N3DataTransferMgr::Put(std::string in_str)
{
	return this->Put(std::vector<unsigned char>(in_str.begin(), in_str.end()));
}

// OFFSET: 0x007696AB
// FUNCTION: fn_22342
unsigned int N3DataTransferMgr::Put(std::vector<unsigned char>& in_data)
{
	N3SyncObject sync(m_CS);

	const unsigned long now = _time32(NULL);
	const unsigned int key = InstancelcDataTransferKeyGenerator();
	m_DataMap[key] = lcData(in_data, now);

	DATAMAP::iterator iter = m_DataMap.begin();
	if (iter != m_DataMap.end() && iter->second.m_Time + 30 < now)
		m_DataMap.erase(iter);

	return key;
}
