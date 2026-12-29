// CHomunSkillUpdateADBWork: saves a homunculus skill (AsyncDBWork/HomunSkillUpdateADBWork.cpp, base build PDB).
// Insert is declared in the PDB but the base build has no code for it: left out.
#pragma once
#include "NAsyncDBWork.h"

class CHomunSkillUpdateADBWork : public NAsyncDBWork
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
	int m_ID;
	int m_Level;
	int m_RemainMS;
	int m_Attr;
	int m_Data;
public:
	void Init(const int in_ID, const int in_Level, const int in_RemainMS, const int in_Attr, const int in_Data);
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
public:
	CHomunSkillUpdateADBWork(const unsigned long in_AID, const unsigned long in_GID);
	virtual ~CHomunSkillUpdateADBWork();
};
