// CDeleteCoupleADBWork: deletes a character's couple (AsyncDBWork/CDeleteCoupleADBWork.cpp, base build PDB). Its
// destructor is inline: the base build has it only inside the scalar deleting destructor.
#pragma once
#include "NAsyncDBWork.h"

class CDeleteCoupleADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};

public:
	const enumResult GetResult() const { return m_Result; }
	const unsigned long GetGID() const { return m_GID; }

private:
	enumResult m_Result;
	const unsigned long m_GID;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	CDeleteCoupleADBWork(const unsigned long in_AID, const unsigned long in_GID);
	virtual ~CDeleteCoupleADBWork()
	{
	}
};
