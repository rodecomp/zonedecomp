#include "ChangeJobADBWork.h"
#include "ExpParameter.h"

// INLINED
static inline bool IsStarEmperorOrSoulReaper(int job)
{
	return job >= JT_STAR_EMPEROR && job <= JT_SOUL_REAPER_B;
}

// OFFSET: 0x006D5E3F
// FUNCTION: fn_18269
CChangeJobADBWork::CChangeJobADBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_ChangeJob,
	const int in_JobLevel)
	: NAsyncDBWork(TYPE_JOB_CHANGE), m_Result(RESULT_ERROR_UNKNOWN), m_GID(in_GID), m_AID(in_AID),
	  m_ChangeJob(in_ChangeJob), m_JobLevel(in_JobLevel), m_ADD_SYS_SKID(-1)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006D5E9A
// FUNCTION: fn_18270
CChangeJobADBWork::~CChangeJobADBWork()
{
}

// OFFSET: 0x006D5EFE
// FUNCTION: fn_18272
bool CChangeJobADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;

	if (IsFirstJob(m_ChangeJob))
	{
		m_Result = RESULT_SUCCESS;
		return true;
	}
	else if (IsSecondJob(m_ChangeJob))
	{
		m_ADD_SYS_SKID = 10100;
		switch (this->Skill3rd_Update(in_ODBCCtrl, m_GID, m_ADD_SYS_SKID, 0, 0, m_JobLevel))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			return true;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}
	else if (IsThirdJob(m_ChangeJob))
	{
		m_ADD_SYS_SKID = 10101;
		switch (this->Skill3rd_Update(in_ODBCCtrl, m_GID, m_ADD_SYS_SKID, 0, 0, m_JobLevel))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			return true;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}
	else if (IsStarEmperorOrSoulReaper(m_ChangeJob))
	{
		m_ADD_SYS_SKID = 10101;
		switch (this->Skill3rd_Update(in_ODBCCtrl, m_GID, m_ADD_SYS_SKID, 0, 0, m_JobLevel))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			return true;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}

	m_Result = RESULT_ERROR_JOB;
	return true;
}
