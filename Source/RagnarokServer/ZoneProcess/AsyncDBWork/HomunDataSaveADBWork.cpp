// CHomunDataSaveADBWork: made by the homunculus code (no source). The base build has CHomunData's constructor,
// destructor and Init in this unit: defined here.
#include "HomunDataSaveADBWork.h"

// OFFSET: 0x006D6D92
// FUNCTION: fn_18303
inline HomunDataStuff::CHomunData::CHomunData()
{
}

// OFFSET: 0x006D6E22
// FUNCTION: fn_18305
HomunDataStuff::CHomunData::~CHomunData()
{
}


// OFFSET: 0x006D6DCB
// FUNCTION: fn_18304
CHomunDataSaveADBWork::CHomunDataSaveADBWork(const unsigned long in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_HOMUNDATA_SAVE), m_AID(in_AID), m_GID(in_GID), m_Result(RESULT_ERROR_UNKNOWN)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D6E7F
// FUNCTION: fn_18306
CHomunDataSaveADBWork::~CHomunDataSaveADBWork()
{
}

// OFFSET: 0x006D6F17
// FUNCTION: fn_18309
bool CHomunDataSaveADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->SaveHomunData(in_ODBCCtrl, m_GID, m_HomunData))
	{
	case RETURN_SUCCESS:
		return true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_SAVE_HOMUNDATA;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_SAVE_HOMUNDATA;
		return true;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}
}
