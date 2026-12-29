// CTranscendentJobADBWork: makes a character's job transcendent (AsyncDBWork/TranscendentJobADBWork.cpp, base build
// PDB).
#pragma once
#include "NAsyncDBWork.h"

class CTranscendentJobADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};
private:
	enumResult m_Result;
	const unsigned long m_GID;
	const unsigned long m_AID;
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Transcendent(NODBCCtrl& in_ODBCCtrl, const int in_GID);
public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }
	CTranscendentJobADBWork(const unsigned long in_AID, const unsigned long in_GID);
	virtual ~CTranscendentJobADBWork();
};
