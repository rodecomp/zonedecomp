// CChangeJobADBWork: on a job change, gives a second or third job its system skill (AsyncDBWork/ChangeJobADBWork.cpp,
// base build PDB).
#pragma once
#include "NAsyncDBWork.h"

bool IsFirstJob(int job);   // PCSkill.cpp (no source)
bool IsSecondJob(int job);  // PCPacketHandler.cpp (no source)

class CChangeJobADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_JOB = 1,
		RESULT_ERROR_UNKNOWN = 2,
	};

private:
	enumResult m_Result;
	const unsigned long m_GID;
	const unsigned long m_AID;
	const int m_ChangeJob;
	const int m_JobLevel;
	int m_ADD_SYS_SKID;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const int GetChanageJob() const { return m_ChangeJob; }
	const int GetADD_SYS_SK_ID() const { return m_ADD_SYS_SKID; }
	const int GetADD_SYS_SK_DATA() const { return m_JobLevel; }
	const enumResult GetResult() const { return m_Result; }

public:
	CChangeJobADBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_ChangeJob,
		const int in_JobLevel);
	virtual ~CChangeJobADBWork();
};
