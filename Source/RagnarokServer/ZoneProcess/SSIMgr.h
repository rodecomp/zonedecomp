// CSSIMgr: the store search's singleton (SSIMgr.cpp, no source yet; members as the base build's PDB declares them):
// the search store item list and the queue of searches, run by Proc.
#pragma once

#include "SSIList.h"
#include "SSIReqList.h"
#include "StoreSearch2.h"  // what ASB6 runs instead of CSSIMgr

class CSSIMgr
{
public:
	void CreateDummyList();
	void TestDelete();
	void TestInsert();
	void InsertDummyList();
	static bool CreateInstance();
	static void DestoryInstance();
	static CSSIMgr* GetObj() { return m_pSelf; }
	void Proc();

	CSSIList m_SSIList;
	CSSIReqList m_SSIRequest;

private:
	friend class CPCBuyingStore;
	friend class CPC;  // ClearSearchStoreInfo drops the searcher's search
	friend class CPCMCStoreItemIV;
	friend class CPCItemInventoryMgr;  // inv40: the vending store's search entries
	// --- pkt36 additions ---
	friend class CPCPacketHandler;
	// --- end pkt36 additions ---
	// --- procmgr64 additions ---
	friend class CProcessMgr;  // ThreadFunction calls m_pSelf->Proc() each turn
	// --- end procmgr64 additions ---
	friend struct AegisSsi13SSIMgrAccess;  // not Gravity's: the stand-ins for CSSIMgr's other users
	static CSSIMgr* m_pSelf;

	CSSIMgr();
	virtual ~CSSIMgr();
};
