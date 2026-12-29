// CSkill3rdResetADBWork: deletes all of a character's third job skills (AsyncDBWork/Skill3rdResetADBWork.cpp, base
// build PDB).
#pragma once
#include "NAsyncDBWork.h"

class CSkill3rdResetADBWork : public NAsyncDBWork
{
public:
	enum enumAfterAction
	{
		AFTER_ACTION_NONE = 0,
		AFTER_ACTION_RESET = 1,
	};

	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};

private:
	enumResult m_Result;
	const unsigned long m_AID;
	const unsigned long m_GID;
	const enumAfterAction m_AfterAction;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Skill3rd_Delete(NODBCCtrl& in_ODBCCtrl, const int in_GID);

public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumAfterAction GetAfterAction() const { return m_AfterAction; }
	const enumResult GetResult() const { return m_Result; }

public:
	CSkill3rdResetADBWork(const unsigned long in_AID, const unsigned long in_GID, const enumAfterAction in_AfterAction);
	virtual ~CSkill3rdResetADBWork();
};
