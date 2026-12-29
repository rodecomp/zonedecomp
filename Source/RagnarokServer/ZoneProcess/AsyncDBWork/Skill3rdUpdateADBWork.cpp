// CSkill3rdUpdateADBWork: made by Skill3rd::Update (PCSkill.cpp, no source), which LTCG gives the constructor's
// `this` on the stack and the AID in edi, and Init's `this` in eax and the skill ID in ecx.
#include "Skill3rdUpdateADBWork.h"

// OFFSET: 0x006DFD3F
// FUNCTION: fn_18518
CSkill3rdUpdateADBWork::CSkill3rdUpdateADBWork(const unsigned long in_AID, const unsigned long in_GID,
	enumAferAction in_AfterAction)
	: NAsyncDBWork(TYPE_SKILL3RD_UPDATE), m_Result(RESULT_ERROR_UNKNOWN), m_AfterAction(in_AfterAction), m_GID(in_GID),
	  m_AID(in_AID)
{
	this->NAsyncDBWork::Init(in_AID);
}

// OFFSET: 0x006DFD90
// FUNCTION: fn_18519
CSkill3rdUpdateADBWork::~CSkill3rdUpdateADBWork()
{
}

// OFFSET: 0x006DFE55
// FUNCTION: fn_18522
void CSkill3rdUpdateADBWork::Init(const int in_ID, const int in_Level, const int in_TotalMS, const int in_RemainMS,
	const int in_Attr, const int in_Data)
{
	m_ID = in_ID;
	m_Level = in_Level;
	m_TotalMS = in_TotalMS;
	m_RemainMS = in_RemainMS;
	m_Attr = in_Attr;
	m_Data = in_Data;
}

// OFFSET: 0x006DFDF4
// FUNCTION: fn_18521
bool CSkill3rdUpdateADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_ERROR_UNKNOWN;
	switch (this->Skill3rd_Update(in_ODBCCtrl, m_GID, m_ID, m_Level, m_Attr, m_Data))
	{
	case RETURN_SUCCESS:
		m_Result = RESULT_SUCCESS;
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	default:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}

	if (m_RemainMS > 0)
	{
		switch (this->Skill3rd_UpdateCoolTime(in_ODBCCtrl, m_GID, m_ID, m_RemainMS, m_TotalMS))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}

	return true;
}
