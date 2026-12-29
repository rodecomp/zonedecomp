// CSaveCharacterInfoADBWork: saves a character's info (AsyncDBWork/SaveCharacterInfoADBWork.cpp, base build PDB).
// Its caller fills m_data and m_characterName.
#pragma once
#include "NAsyncDBWork.h"

class CSaveCharacterInfoADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_CHARACTERINFO = 2,
	};

public:
	enumResult m_Result;
	const unsigned long m_GID;
	CHARINFO_TO_CHARACTERDB m_data;
	char m_characterName[24];

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	CSaveCharacterInfoADBWork(const unsigned long in_AID, const unsigned long in_GID);
	virtual ~CSaveCharacterInfoADBWork();
};
