// CChangeJobADBWork: a first job needs nothing; a second job gets system skill 10100, a third job (4054-4112) 10101,
// its data the job level. Any other job returns true with RESULT_ERROR_JOB, as in the base build.
// Not matched: the base build copies the job (movzx) before its third-job range check, which it makes in 16 bits (an
// inline function of Gravity's, probably, that LTCG inlined), and keeps the RESULT_ERROR_JOB block last.
#include "ChangeJobADBWork.h"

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
	const int job = m_ChangeJob;
	m_Result = RESULT_ERROR_UNKNOWN;

	if (!IsFirstJob(job))
	{
		if (IsSecondJob(job))
			m_ADD_SYS_SKID = 10100;
		else if ((unsigned short)((unsigned short)job - 4054) <= 4112 - 4054 || (unsigned int)(job - 4239) <= 3)
			m_ADD_SYS_SKID = 10101;
		else
		{
			m_Result = RESULT_ERROR_JOB;
			return true;
		}

		switch (this->Skill3rd_Update(in_ODBCCtrl, m_GID, m_ADD_SYS_SKID, 0, 0, m_JobLevel))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}

	m_Result = RESULT_SUCCESS;
	return true;
}
