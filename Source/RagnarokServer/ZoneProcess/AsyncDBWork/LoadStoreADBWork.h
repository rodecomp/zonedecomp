// CLoadStoreADBWork: reads an account's storage items (AsyncDBWork/LoadStoreADBWork.cpp, base build PDB). Made and
// recycled by CObjectRecycleMgr<CLoadStoreADBWork> (no source), its friend (the PDB has no friend records: assumed).
#pragma once
#include "../AegisBuilds.h"
#include "NAsyncDBWork.h"
#include <string>

template <class T> class CObjectRecycleMgr;

class CLoadStoreADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_LOAD_STORE = 2,
		RESULT_ERROR_LOAD_STORE_INSERT = 3,
	};

public:
	unsigned long m_AID;
	unsigned long m_GID;
	enumResult m_Result;
	int m_storeNumber;  // +0x20: which of the account's storages, and its name for the list (names ours)
	std::string m_storeName;  // +0x24
	unsigned char m_Data[ITEM_DB_BUFFER_SIZE];
	int m_Length;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadStore(NODBCCtrl& in_ODBCCtrl);
	enumRETURN InsertStore(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const int in_StoreNumber,
		const std::string in_StoreName);
	int GetStoreNumber() const { return m_storeNumber; }
	std::string GetStoreName() const { return m_storeName; }

private:
	CLoadStoreADBWork();
	virtual ~CLoadStoreADBWork();
	friend class CObjectRecycleMgr<CLoadStoreADBWork>;
	friend class NAsyncDBMgr;  // reads the results (the PDB has no friend records: assumed)
};
