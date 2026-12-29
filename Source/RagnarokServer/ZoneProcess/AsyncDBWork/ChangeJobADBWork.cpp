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
	m_Result = RESULT_ERROR_UNKNOWN;

	if (!IsFirstJob(m_ChangeJob))
	{
		int addSysSkid;
		if (IsSecondJob(m_ChangeJob))
			addSysSkid = 10100;
		else if (((unsigned short)m_ChangeJob >= 4054 && (unsigned short)m_ChangeJob <= 4112) || (m_ChangeJob >= 4239 && m_ChangeJob <= 4242))
			addSysSkid = 10101;
		else
		{
			m_Result = RESULT_ERROR_JOB;
			return true;
		}

		m_ADD_SYS_SKID = addSysSkid;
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
