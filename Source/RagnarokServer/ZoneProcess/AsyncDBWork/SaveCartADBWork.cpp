// CSaveCartADBWork: made by CPC (no source) through CObjectRecycleMgr, which fills the item buffer.
#include "SaveCartADBWork.h"

// OFFSET: 0x006DF5A9
// FUNCTION: fn_18493
CSaveCartADBWork::CSaveCartADBWork()
	: NAsyncDBWork(TYPE_SAVE_CART), m_Result(RESULT_ERROR_UNKNOWN), m_GID(0), m_AID(0), m_ItemDBFmtBuffer(ITEM_DB_BUFFER_SIZE)
{
}

// OFFSET: 0x006DF5F2
// FUNCTION: fn_18494
CSaveCartADBWork::~CSaveCartADBWork()
{
}

// OFFSET: 0x006DF6D0
// FUNCTION: fn_18497
void CSaveCartADBWork::Init(const unsigned long in_AID, const unsigned long in_GID)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_AID = in_AID;
	m_Result = RESULT_ERROR_UNKNOWN;
	m_ItemDBFmtBuffer.Init();
}

// OFFSET: 0x006DF679
// FUNCTION: fn_18496
bool CSaveCartADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	switch (this->SaveCartItem(in_ODBCCtrl, m_GID, m_ItemDBFmtBuffer.GetDataPtr(), m_ItemDBFmtBuffer.GetSize()))
	{
	case RETURN_SUCCESS:
		return true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_SAVE_CART;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_SAVE_CART;
		return true;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}
}
