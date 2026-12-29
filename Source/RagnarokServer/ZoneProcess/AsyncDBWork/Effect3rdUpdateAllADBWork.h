// CEffect3rdUpdateAllADBWork: saves all of a character's third job effects (AsyncDBWork/Effect3rdUpdateAllADBWork.cpp,
// base build PDB). Its caller fills m_List.
#pragma once
#include "NAsyncDBWork.h"

class CEffect3rdUpdateAllADBWork : public NAsyncDBWork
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
public:
	std::vector<Effect3rd::tagEffect3rdDBFmt> m_List;
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }
	CEffect3rdUpdateAllADBWork(const unsigned long in_AID, const unsigned long in_GID);
	virtual ~CEffect3rdUpdateAllADBWork();
};
