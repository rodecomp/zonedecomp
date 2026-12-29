// CMercenaryCreateADBWork: creates a character's mercenary (AsyncDBWork/MercenaryCreateADBWork.cpp, base build PDB).
#pragma once
#include "NAsyncDBWork.h"

class CMercenaryCreateADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_MERCENARY_CREATE = 2,
	};
private:
	enumResult m_Result;
	const unsigned long m_GID;
	const unsigned long m_AID;
	const int m_Job;
	const int m_RemainLifeSECOND;
public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const int GetJob() const { return m_Job; }
	const enumResult GetResult() const { return m_Result; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Create(NODBCCtrl& in_ODBCCtrl);
public:
	CMercenaryCreateADBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_Job,
		const int in_RemainLifeSECOND);
	virtual ~CMercenaryCreateADBWork();
};
