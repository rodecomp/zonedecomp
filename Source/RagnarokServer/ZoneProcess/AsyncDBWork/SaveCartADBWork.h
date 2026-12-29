// CSaveCartADBWork: saves a character's cart items (AsyncDBWork/SaveCartADBWork.cpp, base build PDB). Made and
// recycled by CObjectRecycleMgr<CSaveCartADBWork> (no source), its friend (the PDB has no friend records: assumed).
#pragma once
#include "NAsyncDBWork.h"
#include "../Player/Inventory/CItemDBFmtBuffer.h"

template <class T> class CObjectRecycleMgr;

class CSaveCartADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_CART = 2,
	};

private:
	enumResult m_Result;
	unsigned long m_GID;
	unsigned long m_AID;

public:
	CItemDBFmtBuffer m_ItemDBFmtBuffer;

public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID);

private:
	CSaveCartADBWork();
	virtual ~CSaveCartADBWork();
	friend class CObjectRecycleMgr<CSaveCartADBWork>;
};
