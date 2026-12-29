// CInstantMapCtrl (InstantMapCtrl.cpp, base build PDB): one instant map's control: asks for its map to be loaded,
// answers the inter server, destroys it. It is a state machine: m_ProcFunc is the current step (ProcCreate,
// ProcOperation, ProcDestroy), Process() hands it the next queued message. Its messages (N3Object::CInstantMapCtrl,
// 101) are 0x650000 (timer), 0x650001 (load the map), 0x650002 (destroy), 0x650003 to 0x650007 (the destroy's steps),
// 0x650008 (map loaded), 0x650009 (first script event done); the worker thread answers with 0x640002.
// ASB6 has one more destroy step at 0x650003 and the later numbers one higher.
#pragma once
#include <string>
#include "N3Inter.h"
#include "N3Object.h"
#include "N3MessageQueue.h"

class CInstantMapRes;
class CIMWTWork;

class CInstantMapCtrl : public N3Object, public N3Inter
{
public:

	int m_mapID;  // +0xc
	std::string m_mapName;  // +0x10
	int m_mapType;  // +0x2c
	int m_PartyID;  // ASB7 +0x2c (the map type is at +0x28), name ours: the party the map was made for
	unsigned int m_hRequester;  // +0x30
	CInstantMapRes* m_cpInstantMapRes;  // +0x34
private:
	typedef void (CInstantMapCtrl::*ProcFunc)(int, int, int);
	void ProcCreate(int in_Msg, int in_wParam, int in_lParam);
	void ProcCreate_MSG_REQUEST_MAPLOADING();
	void ProcCreate_WorkerThread_MSG_RESPONSE_WORK(const CIMWTWork* in_cpWork);
	void ProcDestroy(int in_Msg, int in_wParam, int in_lParam);
	void ProcOperation(int in_Msg, int in_wParam, int in_lParam);
public:
	bool isOK() const { return m_bOK; }
	int GetProcessStep() const { return m_State; }
	void Process();
	// FOLDED: fn_20831
	const std::string GetMapName() const { return m_mapName; }
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
	CInstantMapCtrl(unsigned int in_hRequester, int in_mapID, std::string in_mapName, int in_mapType, int in_PartyID);  // 0x739890
	bool IsPartyMap(const int in_PartyID, const char* in_mapName) const;  // 0x739a4c, name ours
	virtual ~CInstantMapCtrl();
private:

	N3MessageQueue m_MessageQueue;  // +0x38
	bool m_bOK;  // +0x74
	unsigned long m_createTime;  // +0x78: when the map was registered (_time32), 0 until then and after the timeout; base compares it unsigned
	int m_State;  // +0x7c
	ProcFunc m_ProcFunc;  // +0x80
};
