// CReassemblyPacketMgr and the check it sets up for every player (ASB7 0x70e5f7-0x70f276): from time to time the zone sends
// one of 84 packets of 2 bytes (0x85a-0x883, 0x917-0x940), which the client answers with the packet of the same place in the
// second table (0x884-0x8ad, 0x941-0x96a). Without an answer three packets in a row, or with a wrong one, the client is
// closed. ASB7 only. The names of the manager and the task are Gravity's (RTTI, startup), the others ours.
#pragma once
#include "AegisBuilds.h"

#include <windows.h>

class CPC;

class CReassemblyPacketMgr  // 0xc bytes, no vtable
{
public:
	static bool CreateInstance();  // 0x70f1a4
	static void DestroyInstance();  // 0x70f20e
	static CReassemblyPacketMgr* GetObj() { return m_cpSelf; }

	DWORD GetPeriod() const { return m_Period; }
	DWORD GetResendTime() const { return m_ResendTime; }

private:
	CReassemblyPacketMgr();  // 0x70f11e
	bool LoadConfig();

private:
	static CReassemblyPacketMgr* m_cpSelf;  // 0x97f87c

	bool m_bOK;  // +0x0
	DWORD m_Period;  // +0x4, ms between two checks: RO.inf [ReassemblyPacket] "Auth Period Second", at least 600 s
	DWORD m_ResendTime;  // +0x8, ms to wait for an answer: a tenth of the period, at most 30 s
};

// CPC +0x988
class CReassemblyPacketAuth
{
public:
	CReassemblyPacketAuth();
	~CReassemblyPacketAuth();

	bool Start(CPC* in_pPC);  // 0x70f073
	void Stop(CPC* in_pPC);  // 0x70f10d

	int m_AnswerPacketID;  // +0x0
	int m_SentPacketID;  // +0x4
	int m_SendCount;  // +0x8, 0: nothing to answer
	DWORD m_LastTime;  // +0xc, of the last check
};

// CPC +0x97c: the numbers a client's packet headers are changed with (0x51b8b7). This server starts it with zeros, so it
// changes nothing here. Names ours.
class CPacketHeaderKey
{
public:
	CPacketHeaderKey();  // 0x70e52d
	~CPacketHeaderKey();
	void Init(const unsigned int in_Value, const unsigned int in_Multiply, const unsigned int in_Add);  // 0x70e54c
	unsigned short Get() const;  // 0x70e53a
	void Next();  // 0x70e564

private:
	unsigned int m_Value;
	unsigned int m_Multiply;
	unsigned int m_Add;
};
