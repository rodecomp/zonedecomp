// CSaveBodyItemADBWork: saves a character's inventory (body) items (AsyncDBWork/SaveBodyItemADBWork.cpp, base build PDB). Made and
// recycled by CObjectRecycleMgr<CSaveBodyItemADBWork> (no source), its friend (the PDB has no friend records: assumed).
#pragma once
#include "NAsyncDBWork.h"
#include "../Player/Inventory/CItemDBFmtBuffer.h"

template <class T> class CObjectRecycleMgr;

class CSaveBodyItemADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_BODYITEM = 2,
	};

private:
	enumResult m_Result;
	unsigned long m_GID;

public:
	CItemDBFmtBuffer m_ItemDBFmtBuffer;

public:
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID);

private:
	CSaveBodyItemADBWork();
	virtual ~CSaveBodyItemADBWork();
	friend class CObjectRecycleMgr<CSaveBodyItemADBWork>;
};
