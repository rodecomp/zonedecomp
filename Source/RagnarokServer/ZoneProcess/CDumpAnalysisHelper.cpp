// CDumpAnalysisHelper (ASB7, see the header).
#include "PC.h"  // first: winsock2.h before windows.h
#include "CDumpAnalysisHelper.h"

#include <new>
#include <psapi.h>
#include <string.h>
#include <time.h>

#pragma comment(lib, "psapi.lib")

CDumpAnalysisHelper* CDumpAnalysisHelper::m_cpSelf = NULL;

namespace
{
// 0x68d7a9 (in the scheduler identity's file there)
unsigned long GetPagefileUsage()
{
	PROCESS_MEMORY_COUNTERS counters;
	memset(&counters, 0, sizeof(counters));
	const HANDLE process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, GetCurrentProcessId());
	if (process == NULL)
		return 0;
	const BOOL result = GetProcessMemoryInfo(process, &counters, sizeof(counters));
	CloseHandle(process);
	return result ? counters.PagefileUsage : 0;
}

template <typename T> void InitRecord(T& out_Record)
{
	memset(&out_Record, 0, sizeof(out_Record));
	GetLocalTime(&out_Record.time);
}
}

// OFFSET: 0x00424A4E
// FUNCTION: fn_01129
CDumpAnalysisHelper::CDumpAnalysisHelper()
	: m_bOK(false), m_MaxPagefileUsage(0), m_ProcessTime64(0), m_ProcessThreadID(0), m_pPCVirtualTable(NULL)
{
	InitRecord(m_ClientPacket);
	InitRecord(m_ClientPacketBefore);
	InitRecord(m_CharacterServerPacket);
	InitRecord(m_CharacterServerPacketBefore);
	InitRecord(m_InterServerPacket);
	InitRecord(m_InterServerPacketBefore);
	InitRecord(m_AsyncDBWork);
	InitRecord(m_AsyncWork);
	GetLocalTime(&m_ProcessTime);
	m_bOK = true;
}

CDumpAnalysisHelper::~CDumpAnalysisHelper()
{
}

// OFFSET: 0x00424B47
// FUNCTION: fn_01134
bool CDumpAnalysisHelper::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CDumpAnalysisHelper();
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

// OFFSET: 0x00424BB7
// FUNCTION: fn_01135
void CDumpAnalysisHelper::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00424C36
// FUNCTION: fn_01138
bool CDumpAnalysisHelper::Init()
{
	CPC* const pc = new (std::nothrow) CPC;
	if (pc != NULL)
	{
		m_pPCVirtualTable = *(void**)pc;
		delete pc;
	}
	return true;
}

void CDumpAnalysisHelper::Process()
{
	static __int64 checkTime = _time64(NULL);
	m_ProcessTime64 = _time64(NULL);
	GetLocalTime(&m_ProcessTime);
	if (checkTime + 600 < m_ProcessTime64)  // sic: the mark runs ahead of the clock, so nearly every turn measures (0x424d9d)
		return;
	checkTime += 600;
	const unsigned long usage = GetPagefileUsage() >> 20;
	if (m_MaxPagefileUsage < usage)
		m_MaxPagefileUsage = usage;
}

// OFFSET: 0x00424D04
// FUNCTION: fn_01141
void CDumpAnalysisHelper::SetClientPacket(const unsigned long in_AID, const unsigned long in_GID, const int in_Header)
{
	m_ClientPacketBefore = m_ClientPacket;
	GetLocalTime(&m_ClientPacket.time);
	m_ClientPacket.header = in_Header;
	m_ClientPacket.AID = in_AID;
	m_ClientPacket.GID = in_GID;
}

// OFFSET: 0x00424BCF
// FUNCTION: fn_01136
void CDumpAnalysisHelper::SetCharacterServerPacket(const int in_Header, const int in_Size)
{
	m_CharacterServerPacketBefore = m_CharacterServerPacket;
	GetLocalTime(&m_CharacterServerPacket.time);
	m_CharacterServerPacket.header = in_Header;
	m_CharacterServerPacket.size = in_Size;
}

// OFFSET: 0x00424BFE
// FUNCTION: fn_01137
void CDumpAnalysisHelper::SetInterServerPacket(const int in_Header, const int in_Size)
{
	m_InterServerPacketBefore = m_InterServerPacket;
	GetLocalTime(&m_InterServerPacket.time);
	m_InterServerPacket.header = in_Header;
	m_InterServerPacket.size = in_Size;
}

// OFFSET: 0x00424C88
// FUNCTION: fn_01139
void CDumpAnalysisHelper::SetAsyncDBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_Type)
{
	GetLocalTime(&m_AsyncDBWork.time);
	m_AsyncDBWork.type = in_Type;
	m_AsyncDBWork.AID = in_AID;
	m_AsyncDBWork.GID = in_GID;
}

// OFFSET: 0x00424CBB
// FUNCTION: fn_01140
void CDumpAnalysisHelper::SetAsyncWork(const __int64 in_Key, const std::string& in_Name)
{
	GetLocalTime(&m_AsyncWork.time);
	m_AsyncWork.key = in_Key;
	strncpy_s(m_AsyncWork.name, sizeof(m_AsyncWork.name), in_Name.c_str(), _TRUNCATE);
}
