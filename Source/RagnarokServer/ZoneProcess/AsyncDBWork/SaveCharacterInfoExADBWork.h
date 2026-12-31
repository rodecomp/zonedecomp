// CSaveCharacterInfoExADBWork: saves the title and the bought inventory places of a player (ASB7 0x6ce747-0x6ce828). ASB7
// only. The class name is Gravity's (RTTI), the members' are ours, and so is the file's.
#pragma once
#include "NAsyncDBWork.h"

class CSaveCharacterInfoExADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 1,
		RESULT_ERROR = 2
	};

	// OFFSET: 0x006CE747
	// FUNCTION: fn_18048
	CSaveCharacterInfoExADBWork(const unsigned long in_AID, const unsigned long in_GID)  // 0x6ce747
		: NAsyncDBWork(TYPE_SAVE_CHARACTERINFO_EX), m_Result(RESULT_SUCCESS), m_GID(in_GID)
	{
		this->NAsyncDBWork::Init(in_AID);
	}
	virtual ~CSaveCharacterInfoExADBWork();

private:
	// OFFSET: 0x006CE7F2
	// FUNCTION: fn_18051
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl)  // 0x6ce7f2
	{
		bool result = true;
		m_Result = RESULT_SUCCESS;
		switch (this->SaveCharacterInfoEx2(in_ODBCCtrl, m_GID, m_Info))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			result = false;
		default:
			m_Result = RESULT_ERROR;
			break;
		}
		return result;
	}

private:
	enumResult m_Result;  // +0x14
	const unsigned long m_GID;  // +0x18

public:
	CHARINFO_EX2 m_Info;  // +0x1c
};

// OFFSET: 0x006CE78E
// FUNCTION: fn_18049
CSaveCharacterInfoExADBWork::~CSaveCharacterInfoExADBWork()
{
}
