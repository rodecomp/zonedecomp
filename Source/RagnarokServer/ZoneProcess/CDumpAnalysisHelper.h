// CDumpAnalysisHelper: what the zone did last, for reading a crash dump (ASB7, object 0x9767f0, 0x424a4e-0x424e17;
// class name from RTTI, the rest ours, offsets ASB7's). The exception handler writes it to StackDump.txt. ASB7 only.
#pragma once
#include "AegisBuilds.h"

#include <windows.h>
#include <string>

class CDumpAnalysisHelper
{
public:
	struct CLIENT_PACKET
	{
		SYSTEMTIME time;
		unsigned long AID;
		unsigned long GID;
		int header;

		CLIENT_PACKET();
	};
	struct SERVER_PACKET
	{
		SYSTEMTIME time;
		int header;
		int size;

		// INLINED
		SERVER_PACKET() : header(0), size(0) { GetLocalTime(&time); }
	};
	struct ASYNC_DB_WORK
	{
		SYSTEMTIME time;
		int type;
		unsigned long AID;
		unsigned long GID;  // always 0

		ASYNC_DB_WORK();
	};
	struct ASYNC_WORK
	{
		SYSTEMTIME time;
		__int64 key;
		char name[0x40];

		ASYNC_WORK();
	};

	static bool CreateInstance();  // 0x424b47
	static void DestroyInstance();  // 0x424bb7
	static CDumpAnalysisHelper* GetObj() { return m_cpSelf; }

	bool Init();  // 0x424c36: CPC's function table
	void Process();  // 0x424d39: every turn, the memory too
	void SetClientPacket(const unsigned long in_AID, const unsigned long in_GID, const int in_Header);  // 0x424d04
	void SetCharacterServerPacket(const int in_Header, const int in_Size);  // 0x424bcf
	void SetInterServerPacket(const int in_Header, const int in_Size);  // 0x424bfe
	void SetAsyncDBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_Type);  // 0x424c88
	void SetAsyncWork(const __int64 in_Key, const std::string& in_Name);  // 0x424cbb
	void SetProcessThreadID(const unsigned long in_ThreadID) { m_ProcessThreadID = in_ThreadID; }
	bool IsPCVirtualTable(const void* in_pPC) const { return m_pPCVirtualTable == *(void* const*)in_pPC; }

	CLIENT_PACKET m_ClientPacket;  // +8
	CLIENT_PACKET m_ClientPacketBefore;
	SERVER_PACKET m_CharacterServerPacket;  // +0x40
	SERVER_PACKET m_CharacterServerPacketBefore;
	SERVER_PACKET m_InterServerPacket;  // +0x70
	SERVER_PACKET m_InterServerPacketBefore;
	ASYNC_DB_WORK m_AsyncDBWork;  // +0xa0
	ASYNC_WORK m_AsyncWork;  // +0xc0

private:
	CDumpAnalysisHelper();
	virtual ~CDumpAnalysisHelper();

	static CDumpAnalysisHelper* m_cpSelf;

	bool m_bOK;  // +0x118
	unsigned long m_MaxPagefileUsage;  // +0x11c, MB
	SYSTEMTIME m_ProcessTime;  // +0x120
	__int64 m_ProcessTime64;  // +0x130
	unsigned long m_ProcessThreadID;  // +0x138
	void* m_pPCVirtualTable;  // +0x13c
};
