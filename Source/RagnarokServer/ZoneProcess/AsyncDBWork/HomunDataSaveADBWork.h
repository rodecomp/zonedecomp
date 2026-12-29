// CHomunDataSaveADBWork: saves a homunculus' data (AsyncDBWork/HomunDataSaveADBWork.cpp, base build PDB). Its caller
// fills m_HomunData.
#pragma once
#include "NAsyncDBWork.h"

class CHomunDataSaveADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_HOMUNDATA = 2,
	};
private:
	const unsigned long m_AID;
	const unsigned long m_GID;
	enumResult m_Result;
public:
	HomunDataStuff::CHomunData m_HomunData;
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetAID() const { return m_AID; }
	const enumResult GetResult() const { return m_Result; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
public:
	CHomunDataSaveADBWork(const unsigned long in_AID, const unsigned long in_GID);
	virtual ~CHomunDataSaveADBWork();
};
