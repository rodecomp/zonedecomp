#define _USE_32BIT_TIME_T
#include "AegisChanges.h"
#include "ItemLog.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "NCriticalErrorLog.h"
#include <time.h>

// OFFSET: 0x0040CEC7
// FUNCTION: fn_00504
void CPetLogDB::Init()
{
	m_GID = 0;
	m_LogType = 0;
	SecureZeroMemory(&m_Property, sizeof(m_Property));
	SecureZeroMemory(m_MapName, sizeof(m_MapName));
}

// OFFSET: 0x0040CE3E
// FUNCTION: fn_00503
void CPetLogDB::SetPetLog(const unsigned long in_GID, const PET_PROPERTY in_Property, const char* in_pMapName,
	const int in_LogType)
{
	m_Key = static_cast<int>(time(NULL));
	memcpy_s(&m_Property, sizeof(m_Property), &in_Property, sizeof(in_Property));
	m_GID = in_GID;
	m_LogType = in_LogType;
	_snprintf_s(m_MapName, sizeof(m_MapName), _TRUNCATE, "%s", in_pMapName);
}

// OFFSET: 0x0040CEEE
// FUNCTION: fn_00505
int CPetLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	SQLINTEGER cbLong = sizeof(int);
	handler.BindParameter(1, SQL_C_LONG, SQL_INTEGER, 0, &m_GID, 0, &cbLong);
	handler.BindParameter(2, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.dbkey, 0, &cbLong);
	handler.BindParameter(3, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Property.name), m_Property.name, 0, &cbString);
	handler.BindParameter(4, SQL_C_TINYINT, SQL_INTEGER, 0, &m_Property.modified, 0, &cbLong);
	handler.BindParameter(5, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.spriteType, 0, &cbLong);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.level, 0, &cbLong);
	handler.BindParameter(7, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.fullness, 0, &cbLong);
	handler.BindParameter(8, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.relationship, 0, &cbLong);
	handler.BindParameter(9, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.accessary, 0, &cbLong);
	handler.BindParameter(10, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_MapName), m_MapName, 0, &cbString);
	handler.BindParameter(11, SQL_C_LONG, SQL_INTEGER, 0, &m_LogType, 0, &cbLong);
	handler.BindParameter(12, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, &cbLong);

	SQLRETURN ret = handler.ExecDirect("{call AddPetLog_2( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\adl(advanced database log)\\cpetlogdb.cpp", 0x60, "%s", handler.GetErrorString().c_str());
		return RESULT_FAIL;
	}
	return RESULT_OK;
}
