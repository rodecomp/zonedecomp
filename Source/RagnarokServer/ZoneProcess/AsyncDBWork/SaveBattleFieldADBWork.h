// CSaveBattleFieldADBWork: saves a character's battlefield camp and position (AsyncDBWork/SaveBattleFieldADBWork.cpp,
// base build PDB).
#pragma once
#include "NAsyncDBWork.h"

class CSaveBattleFieldADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_BATTLEFIELD = 2,
	};
private:
	const unsigned long m_AID;
	const unsigned long m_GID;
	enumResult m_Result;
	const char m_campID;
	const short m_x;
	const short m_y;
public:
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetAID() const { return m_AID; }
	const enumResult GetResult() const { return m_Result; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN SaveBattleFieldInfo(NODBCCtrl& in_ODBCCtrl);
public:
	CSaveBattleFieldADBWork(const unsigned long in_AID, const unsigned long in_GID, const char in_campID,
		const short in_x, const short in_y);
	virtual ~CSaveBattleFieldADBWork();
};
