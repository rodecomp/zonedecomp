// CHomunSkillUpdateADBWork: made by the homunculus' skill code (no source).
#include "HomunSkillUpdateADBWork.h"
#include "AegisChanges.h"

// OFFSET: 0x006D6F6A
// FUNCTION: fn_18311
CHomunSkillUpdateADBWork::CHomunSkillUpdateADBWork(const unsigned long in_AID, const unsigned long in_GID)
	: NAsyncDBWork(TYPE_HOMUNSKILL_UPDATE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D6FB5
// FUNCTION: fn_18312
CHomunSkillUpdateADBWork::~CHomunSkillUpdateADBWork()
{
}

// OFFSET: 0x006D711C
// FUNCTION: fn_18315
void CHomunSkillUpdateADBWork::Init(const int in_ID, const int in_Level, const int in_RemainMS, const int in_Attr,
	const int in_Data)
{
	m_ID = in_ID;
	m_Level = in_Level;
	m_RemainMS = in_RemainMS;
	m_Attr = in_Attr;
	m_Data = in_Data;
}

// OFFSET: 0x006D7019
// FUNCTION: fn_18314
bool CHomunSkillUpdateADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_ID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Level, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_RemainMS, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_update_skill(?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\homunskillupdateadbwork.cpp", 54, NULL);
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
