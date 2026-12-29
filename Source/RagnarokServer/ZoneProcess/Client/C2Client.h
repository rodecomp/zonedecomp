// C2Client: one of the zone's outgoing connections (to the character and inter servers), an N3 object with its stream
// and message queue (client\C2Client.cpp, base build PDB). Decompiled: no lobby copy. Its users
// (C2CharacterServerClient, C2InterServerClient) override Process.
#pragma once
#include "C2StreamObject.h"
#include "N3Inter.h"
#include "N3Object.h"
#include "N3IPAddr.h"
#include "N3MessageQueue.h"

class C2Client : public N3Inter, public N3Object
{
protected:
	const char* const m_pName;  // +0xc, name ours
	const N3IPAddr m_ServerIPAddr;
	const int m_ServerPortNum;
	C2StreamObject m_asyncStream;
	N3MessageQueue m_MessageQueue;
	int m_DisconnectReqCnt;

public:
	// OFFSET: 0x00746FD1
	// FUNCTION: fn_21325
	N3IPAddr GetServerIPAddr() const { return m_ServerIPAddr; }
	int GetServerPortNum() { return m_ServerPortNum; }
	virtual void Process();
	bool Init(const unsigned int in_hSocket, CPacketHandler* in_cpPacketHandler);
	virtual void AddDisconnectReqCnt(const char* in_pSourceFileName, const int in_SourceLineNum);
	virtual int GetDisconnectReqCnt() const;
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

public:
	C2Client(const char* in_pName, N3IPAddr in_ServerIPAddr, int in_ServerPortNum);
	virtual ~C2Client();
};
