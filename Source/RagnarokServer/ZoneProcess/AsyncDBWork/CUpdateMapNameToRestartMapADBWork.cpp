// CUpdateMapNameToRestartMapADBWork (ASB7, see the header).
#include "stdafx.h"
#include "CUpdateMapNameToRestartMapADBWork.h"

#include "../../shared/NCriticalErrorLog.h"
#include "../../shared/NODBCSession.h"

CUpdateMapNameToRestartMapADBWork::~CUpdateMapNameToRestartMapADBWork()
{
}

void CUpdateMapNameToRestartMapADBWork::Init(const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_GID = in_GID;
}

// OFFSET: 0x006CE8F5
// FUNCTION: fn_18056
bool CUpdateMapNameToRestartMapADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{ call usp_UpdateMapNameToRestartMap(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cupdatemapnametorestartmapadbwork.cpp", 0x32, "%s", Handler.GetErrorString().c_str());
		Handler.Disconnect();
		m_Result = 1;
		return false;
	}
	m_Result = 0;
	return false;
}
