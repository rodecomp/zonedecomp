// C2StreamObject: the zone's CAsyncStream for its outgoing connections (C2Client's), counting its pending IOCP
// operations and posting MSG_DISCONNECT to its client when closed (client\C2StreamObject.cpp, base build PDB).
// Decompiled: no lobby copy.
#pragma once
#include "../../NetLib/AsyncStream.h"

class C2StreamObject : public CAsyncStream
{
public:
	enum
	{
		MSG_DISCONNECT = 0,
	};

private:
	const char* const m_pName;  // the connection's name in the log (+0x50d4 in the target)
	long m_IOCPoperationCnt;
	CRITICAL_SECTION m_CS;
	const unsigned int m_hClient;

public:
	long GetIOCPoperationCnt() { return m_IOCPoperationCnt; }
	virtual bool Open(SOCKET socket);
	virtual BOOL Close(const char* in_File, const int in_Line, const bool in_bGraceful);
	virtual void Init(CPacketHandler* handler);
	virtual void OnComplete(BOOL result, DWORD transferSize, CAsyncOperation* op);

protected:
	virtual BOOL SendDataInQueue(int size);
	virtual BOOL OnRecvCompletion(long len);

public:
	C2StreamObject(const char* in_pName, const unsigned int in_hClient, int recvSize, int sendSize);
	virtual ~C2StreamObject();
};
