// CSkill3rdDeleteADBWork: deletes a character's third job skill (AsyncDBWork/Skill3rdDeleteADBWork.cpp, base build
// PDB).
#pragma once
#include "NAsyncDBWork.h"

class CSkill3rdDeleteADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};

	enum enumWhat  // name ours
	{
		WHAT_SKILL = 1,
		WHAT_COOLTIME = 2,
	};

private:
	enumResult m_Result;
	const unsigned long m_GID;
	const unsigned long m_AID;
	const int m_SKID;
	const int m_What;  // +0x24: the parts to delete, enumWhat

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Skill3rd_Delete(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_SKID);
	enumRETURN Skill3rd_DeleteCoolTime(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_SKID);  // 0x6dfb13, name ours

public:
	CSkill3rdDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_SKID,
		const int in_What = WHAT_SKILL | WHAT_COOLTIME);  // Skill3rd::Delete (0x484da9) has it as a parameter
	virtual ~CSkill3rdDeleteADBWork();
};
