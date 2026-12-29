// CLoadWarpInfoADBWork: made by CPC (no source). A character without a row gets one inserted. The queries are
// file-local functions in an anonymous namespace.
#include "CLoadWarpInfoADBWork.h"
#include "AegisChanges.h"

namespace
{
	// OFFSET: 0x006D642E
	// FUNCTION: fn_18282
	SQLRETURN InsertWarpInfo(NODBCCtrl& in_ODBCCtrl, int in_GID)
	{
		NODBCHandler Handler(in_ODBCCtrl);
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, NULL);

		SQLRETURN ret = Handler.ExecDirect("{call InsertWarpInfo(?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cloadwarpinfoadbwork.cpp", 29, NULL);
		return ret;
	}

	// OFFSET: 0x006D64B9
	// FUNCTION: fn_18283
	SQLRETURN LoadWarpInfo(NODBCCtrl& in_ODBCCtrl, int in_GID, const WARPPORTAL_INFO& out_WarpInfo)
	{
		SQLINTEGER cbShort = 0;
		SQLINTEGER cbStr = SQL_NTS;
		NODBCHandler Handler(in_ODBCCtrl);
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, NULL);

		SQLRETURN ret = Handler.ExecDirect("{call usp_GetWarpInfo(?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cloadwarpinfoadbwork.cpp", 51, NULL);
			return ret;
		}

		Handler.BindCol(1, SQL_C_CHAR, (SQLPOINTER)out_WarpInfo.mapName[0], 16, &cbStr);
		Handler.BindCol(2, SQL_C_SSHORT, (SQLPOINTER)&out_WarpInfo.xPos[0], 0, &cbShort);
		Handler.BindCol(3, SQL_C_SSHORT, (SQLPOINTER)&out_WarpInfo.yPos[0], 0, &cbShort);
		Handler.BindCol(4, SQL_C_CHAR, (SQLPOINTER)out_WarpInfo.mapName[1], 16, &cbStr);
		Handler.BindCol(5, SQL_C_SSHORT, (SQLPOINTER)&out_WarpInfo.xPos[1], 0, &cbShort);
		Handler.BindCol(6, SQL_C_SSHORT, (SQLPOINTER)&out_WarpInfo.yPos[1], 0, &cbShort);
		Handler.BindCol(7, SQL_C_CHAR, (SQLPOINTER)out_WarpInfo.mapName[2], 16, &cbStr);
		Handler.BindCol(8, SQL_C_SSHORT, (SQLPOINTER)&out_WarpInfo.xPos[2], 0, &cbShort);
		Handler.BindCol(9, SQL_C_SSHORT, (SQLPOINTER)&out_WarpInfo.yPos[2], 0, &cbShort);
		return Handler.Fetch();
	}
}

// OFFSET: 0x006D6327
// FUNCTION: fn_18279
CLoadWarpInfoADBWork::CLoadWarpInfoADBWork(const unsigned long in_AID, const unsigned long in_GID,
	const int in_LoadType)
	: NAsyncDBWork(TYPE_LOAD_WARPINFO), m_Result(RESULT_ERROR_UNKNOWN), m_LoadType(in_LoadType), m_GID(in_GID)
{
	this->NAsyncDBWork::Init(in_AID);
	SecureZeroMemory(&m_WarpInfo, sizeof(m_WarpInfo));
}

// OFFSET: 0x006D63DA
// FUNCTION: fn_18281
bool CLoadWarpInfoADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	switch (LoadWarpInfo(in_ODBCCtrl, m_GID, m_WarpInfo))
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		break;
	case SQL_NO_DATA:
		switch (InsertWarpInfo(in_ODBCCtrl, m_GID))
		{
		case SQL_SUCCESS:
		case SQL_SUCCESS_WITH_INFO:
		case SQL_NO_DATA:
			break;
		default:
			return false;
		}
		break;
	default:
		return false;
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
