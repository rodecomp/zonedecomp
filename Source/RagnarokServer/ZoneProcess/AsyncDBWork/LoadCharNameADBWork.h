// CLoadCharNameADBWork: reads a character's name (AsyncDBWork/LoadCharNameADBWork.cpp, base build PDB).
#pragma once
#include "NAsyncDBWork.h"

class CLoadCharNameADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_NOT_EXIST = 2,
	};
	const enumResult GetResult() const { return m_Result; }
	const char* GetCharacterName() const { return m_CharacterName; }
	const unsigned long GetGID() const { return m_GID; }
	CLoadCharNameADBWork(const unsigned int in_AID, const unsigned long in_GID);
	virtual ~CLoadCharNameADBWork();
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	const unsigned long m_GID;
	enumResult m_Result;
	char m_CharacterName[25];
};
