// CLoadStoreADBWork: made by CPC's storage code (no source) through CObjectRecycleMgr. The items are stored
// compressed behind a 2-byte type (3 and 4: zlib), an account without a row gets one inserted.
#include "LoadStoreADBWork.h"
#include "AegisBuilds.h"
#include "NCriticalErrorLog.h"
#include "ZLib.h"
#include "AegisChanges.h"

// OFFSET: 0x006D773C
// FUNCTION: fn_18327
CLoadStoreADBWork::CLoadStoreADBWork()
	: NAsyncDBWork(TYPE_LOAD_STORE), m_AID(0), m_GID(0), m_Result(RESULT_ERROR_UNKNOWN), m_Length(0)
{
	m_storeNumber = 1;
}

// OFFSET: 0x006D7790
// FUNCTION: fn_18328
CLoadStoreADBWork::~CLoadStoreADBWork()
{
}

// OFFSET: 0x006D785C
// FUNCTION: fn_18331
void CLoadStoreADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const int in_StoreNumber,
	const std::string in_StoreName)
{
	this->NAsyncDBWork::Init(in_AID);
	m_Length = 0;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_ERROR_UNKNOWN;
	m_storeNumber = in_StoreNumber;
	m_storeName = in_StoreName;
}

// OFFSET: 0x006D7809
// FUNCTION: fn_18330
bool CLoadStoreADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	bool isContinue = false;
	switch (this->LoadStore(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		return true;
	case RETURN_NO_DATA:
		switch (this->InsertStore(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			return true;
		default:
			isContinue = true;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_STORE_INSERT;
			return isContinue;
		}
	default:
		isContinue = true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_STORE;
		break;
	}
	return isContinue;
}

// OFFSET: 0x006D796A
// FUNCTION: fn_18333
NAsyncDBWork::enumRETURN CLoadStoreADBWork::LoadStore(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	m_Length = -1;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_AID, 0, &cbInt);

	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_storeNumber, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_getstore(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadstoreadbwork.cpp", 229, NULL);
		return RETURN_ERROR_ODBC;
	}

	unsigned char Buffer[ITEM_DB_BUFFER_SIZE] = { 0 };
	SQLINTEGER cbBuffer = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, Buffer, sizeof(Buffer), &cbBuffer);

	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		{
			if (cbBuffer == SQL_NULL_DATA)
			{
				*reinterpret_cast<int*>(m_Data) = ITEM_DB_VERSION;
				m_Length = 2;
				return RETURN_SUCCESS;
			}

			short Type = *reinterpret_cast<short*>(&Buffer[0]);
			if (cbBuffer > 2 && (Type >= 3 && Type <= 6))
			{
				CZLib zlib;
				unsigned long DataLength = sizeof(m_Data) - 2;
				int err = zlib.Uncompress(&m_Data[2], &DataLength, &Buffer[2], cbBuffer - 2);
				if (err != Z_OK)
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadstoreadbwork.cpp", 260,
						"stored item uncompress: error %d, AID:%d,GID:%d\n", err, m_AID, m_GID);
					return RETURN_ERROR;
				}
				*reinterpret_cast<short*>(&m_Data[0]) = Type;
				m_Length = DataLength + 2;
				return RETURN_SUCCESS;
			}

			m_Length = cbBuffer;
			memcpy_s(m_Data, sizeof(m_Data), Buffer, cbBuffer);
			return RETURN_SUCCESS;
		}
	case SQL_NO_DATA:
		m_Length = 0;
		return RETURN_NO_DATA;
	default:
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadstoreadbwork.cpp", 283, NULL);
		return RETURN_ERROR_ODBC;
	}
}

// OFFSET: 0x006D78B4
// FUNCTION: fn_18332
NAsyncDBWork::enumRETURN CLoadStoreADBWork::InsertStore(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_AID, 0, &cbInt);

	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_storeNumber, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_insertstore(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadstoreadbwork.cpp", 309, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}
