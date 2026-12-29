// CSaveStoreADBWork: made by CPC's storage code (no source) through CObjectRecycleMgr, which fills the item buffer.
#include "SaveStoreADBWork.h"

// OFFSET: 0x006DF7E7
// FUNCTION: fn_18502
CSaveStoreADBWork::CSaveStoreADBWork()
	: NAsyncDBWork(TYPE_SAVE_STORE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(0), m_AID(0), m_ItemDBFmtBuffer(ITEM_DB_BUFFER_SIZE)
{
	m_storeNumber = 1;  // 0x64fee9
}

// OFFSET: 0x006DF835
// FUNCTION: fn_18503
CSaveStoreADBWork::~CSaveStoreADBWork()
{
}

// OFFSET: 0x006DF914
// FUNCTION: fn_18506
void CSaveStoreADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const bool in_bAfterCloseStore,
	const int in_StoreNumber)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_AID = in_AID;
	m_bAfterCloseStore = in_bAfterCloseStore;
	m_Result = RESULT_ERROR_UNKNOWN;
	m_storeNumber = in_StoreNumber;
	m_ItemDBFmtBuffer.Init();
}

// OFFSET: 0x006DF8BC
// FUNCTION: fn_18505
bool CSaveStoreADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	const int storeNumber = m_storeNumber;
	switch (this->SaveStoreItem(in_ODBCCtrl, m_AID, m_ItemDBFmtBuffer.GetDataPtr(), m_ItemDBFmtBuffer.GetSize(),
		storeNumber))
	{
	case RETURN_SUCCESS:
		m_Result = RESULT_SUCCESS;
		return true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_SAVE_STORE;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_SAVE_STORE;
		return true;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}
}
