// CMercenaryDeleteADBWork: deletes a character's mercenary (AsyncDBWork/MercenaryDeleteADBWork.cpp, base build PDB).
#pragma once
#include "NAsyncDBWork.h"

class CMercenaryDeleteADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_MERCENARY_DELETE = 2,
	};
private:
	enumResult m_Result;
	const unsigned long m_GID;
	const unsigned long m_AID;
	const int m_reason;
public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }
	const int GetReason() const { return m_reason; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Delete(NODBCCtrl& in_ODBCCtrl);
public:
	CMercenaryDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_reason);
	virtual ~CMercenaryDeleteADBWork();
};
