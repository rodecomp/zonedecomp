// CElementalDeleteADBWork: deletes a character's elemental (AsyncDBWork/ElementalDeleteADBWork.cpp, base build PDB).
#pragma once
#include "NAsyncDBWork.h"

class CElementalDeleteADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_ELEMENTAL_DELETE = 2,
	};
private:
	enumResult m_Result;
	const unsigned long m_GID;
public:
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Delete(NODBCCtrl& in_ODBCCtrl);
public:
	CElementalDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID);
	virtual ~CElementalDeleteADBWork();
};
