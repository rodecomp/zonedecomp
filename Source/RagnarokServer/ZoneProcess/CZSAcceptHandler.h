// CZSAcceptHandler: accepts the zone's client connections into a pool of streams (ZSAcceptHandler.cpp, base build
// PDB), one global (g_zsAcceptHandler). Members at their PDB offsets (0x2c bytes); FreeStream and GetAcceptable are
// inlined by the base build's LTCG into CCharacterMgr (here: inline).
#pragma once
#include <windows.h>
#include "../NetLib/Acceptor.h"
#include "../NetLib/MemoryMgr.h"

class CAsyncStream;

class CZSAcceptHandler : public CAcceptHandler
{
public:
	// --- isvr63 additions ---
	friend class CISvrIOPacketHandler;
	// --- end isvr63 additions ---
	// --- isvr65 additions ---
	friend void DisconnectAll();
	virtual BOOL OnConnect(SOCKET s, DWORD ip);
	CZSAcceptHandler();
	virtual ~CZSAcceptHandler();
	void SetAccpetable(int in_Acceptable) { m_acceptable = in_Acceptable; }  // (the PDB spells it so)
	int GetAcceptable() { return m_acceptable; }
private:
	friend class CHSvrIOPacketHandler;
	int m_acceptable;  // +0x28
};

extern CZSAcceptHandler g_zsAcceptHandler;
