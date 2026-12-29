// CLoadCartADBWork: reads a character's cart items (AsyncDBWork/LoadCartADBWork.cpp, base build PDB). Made and
// recycled by CObjectRecycleMgr<CLoadCartADBWork> (no source), its friend (the PDB has no friend records: assumed).
#pragma once
#include "NAsyncDBWork.h"

template <class T> class CObjectRecycleMgr;

class CLoadCartADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_LOAD_CART = 2,
		RESULT_ERROR_LOAD_CART_INSERT = 3,
	};

public:
	unsigned long m_AID;
	unsigned long m_GID;
	enumResult m_Result;
	unsigned char m_Data[ITEM_DB_BUFFER_SIZE];
	int m_Length;
	int m_SKLevel;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadCart(NODBCCtrl& in_ODBCCtrl);
	enumRETURN InsertCart(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const int in_SKLevel);

private:
	CLoadCartADBWork();
	virtual ~CLoadCartADBWork();
	friend class CObjectRecycleMgr<CLoadCartADBWork>;
	friend class NAsyncDBMgr;  // reads the results (the PDB has no friend records: assumed)
};
