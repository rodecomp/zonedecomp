// CSaveCharacterInfoADBWork: a successful save leaves m_Result as RESULT_ERROR_UNKNOWN, a failed one that isn't an
// ODBC error returns true, as in the base build.
#include "SaveCharacterInfoADBWork.h"

// OFFSET: 0x006DF6FC
// FUNCTION: fn_18498
CSaveCharacterInfoADBWork::CSaveCharacterInfoADBWork(const unsigned long in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_SAVE_CHARACTERINFO), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID)
{
	this->NAsyncDBWork::Init(in_AID);
}

CSaveCharacterInfoADBWork::~CSaveCharacterInfoADBWork()
{
}

// OFFSET: 0x006DF7AA
// FUNCTION: fn_18501
bool CSaveCharacterInfoADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	bool result = true;
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->SaveCharacterInfo(in_ODBCCtrl, m_GID, m_characterName, m_data))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		result = false;
	default:
		m_Result = RESULT_ERROR_SAVE_CHARACTERINFO;
		break;
	}
	return result;
}
