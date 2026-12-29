// CSaveStoreADBWork: saves an account's storage items (AsyncDBWork/SaveStoreADBWork.cpp, base build PDB). Made and
// recycled by CObjectRecycleMgr<CSaveStoreADBWork> (no source), its friend (the PDB has no friend records: assumed).
#pragma once
#include "../AegisBuilds.h"
#include "NAsyncDBWork.h"
#include "../Player/Inventory/CItemDBFmtBuffer.h"

template <class T> class CObjectRecycleMgr;

class CSaveStoreADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_STORE = 2,
	};

private:
	enumResult m_Result;
	unsigned long m_GID;
	unsigned long m_AID;
	bool m_bAfterCloseStore;
	int m_storeNumber;  // +0x24: which of the account's storages (name ours)

public:
	CItemDBFmtBuffer m_ItemDBFmtBuffer;

public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }
	bool IsCloseStore() const { return m_bAfterCloseStore; }

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const bool in_bAfterCloseStore,
		const int in_StoreNumber);

private:
	CSaveStoreADBWork();
	virtual ~CSaveStoreADBWork();
	friend class CObjectRecycleMgr<CSaveStoreADBWork>;
};
