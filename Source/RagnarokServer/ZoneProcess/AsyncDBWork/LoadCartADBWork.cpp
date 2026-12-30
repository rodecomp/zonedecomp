// CLoadCartADBWork: made by CPC's cart code (no source) through CObjectRecycleMgr. The items are stored compressed
// behind a 2-byte type (3, 4 and 5: zlib), a character without a row gets one inserted.
#include "LoadCartADBWork.h"
#include "NCriticalErrorLog.h"
#include "ZLib.h"
#include "AegisChanges.h"

// OFFSET: 0x006D7141
// FUNCTION: fn_18316
CLoadCartADBWork::CLoadCartADBWork()
	: NAsyncDBWork(TYPE_LOAD_CART), m_AID(0), m_GID(0), m_Result(RESULT_ERROR_UNKNOWN), m_Length(0), m_SKLevel(0)
{
}

// OFFSET: 0x006D7189
// FUNCTION: fn_18317
CLoadCartADBWork::~CLoadCartADBWork()
{
}

// OFFSET: 0x006D7243
// FUNCTION: fn_18320
void CLoadCartADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const int in_SKLevel)
{
	this->NAsyncDBWork::Init(in_AID);
	m_Length = 0;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_ERROR_UNKNOWN;
	m_SKLevel = in_SKLevel;
}

// OFFSET: 0x006D71F0
// FUNCTION: fn_18319
bool CLoadCartADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;
	bool isContinue = false;
	switch (this->LoadCart(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		return true;
	case RETURN_NO_DATA:
		switch (this->InsertCart(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			return true;
		default:
			isContinue = true;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_CART_INSERT;
			return isContinue;
		}
	default:
		isContinue = true;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_CART;
		break;
	}
	return isContinue;
}

// OFFSET: 0x006D732F
// FUNCTION: fn_18322
NAsyncDBWork::enumRETURN CLoadCartADBWork::LoadCart(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	m_Length = -1;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_GetItemCart(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadcartadbwork.cpp", 133, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadcartadbwork.cpp", 134, "call usp_GetItemCart(%d)", m_GID);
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
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadcartadbwork.cpp", 168,
						"cart item uncompress: error %d, AID:%d,GID:%d\n", err, m_AID, m_GID);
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
		return RETURN_ERROR_ODBC;
	}
}

// OFFSET: 0x006D7279
// FUNCTION: fn_18321
NAsyncDBWork::enumRETURN CLoadCartADBWork::InsertCart(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_InsertCartItem(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadcartadbwork.cpp", 208, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\loadcartadbwork.cpp", 209, "call usp_InsertCartItem(%d)", m_GID);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}
