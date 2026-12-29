// CSaveBodyItemADBWork: made by CPC (no source) through CObjectRecycleMgr, which fills the item buffer.
#include "SaveBodyItemADBWork.h"

// OFFSET: 0x006DF467
// FUNCTION: fn_18488
CSaveBodyItemADBWork::CSaveBodyItemADBWork()
	: NAsyncDBWork(TYPE_SAVE_BODYITEM), m_Result(RESULT_ERROR_UNKNOWN), m_GID(0), m_ItemDBFmtBuffer(ITEM_DB_BUFFER_SIZE)
{
}

// OFFSET: 0x006DF4AD
// FUNCTION: fn_18489
CSaveBodyItemADBWork::~CSaveBodyItemADBWork()
{
}

// OFFSET: 0x006DF583
// FUNCTION: fn_18492
void CSaveBodyItemADBWork::Init(const unsigned long in_AID, const unsigned long in_GID)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_Result = RESULT_ERROR_UNKNOWN;
	m_ItemDBFmtBuffer.Init();
}

// OFFSET: 0x006DF534
// FUNCTION: fn_18491
bool CSaveBodyItemADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->SaveBodyItem(in_ODBCCtrl, m_GID, m_ItemDBFmtBuffer.GetDataPtr(), m_ItemDBFmtBuffer.GetSize()))
	{
	case RETURN_SUCCESS:
		return true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_SAVE_BODYITEM;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_SAVE_BODYITEM;
		return true;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}
}
