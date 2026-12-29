// CSaveSkillADBWork: saves a character's skills (AsyncDBWork/SaveSkillADBWork.cpp, base build PDB). Partial: what
// NAsyncDBMgr reads; its unit has no source.
#pragma once
#include "NAsyncDBWork.h"

class CSaveSkillADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
	};
private:
	const unsigned long m_AID;
	const unsigned long m_GID;
	enumResult m_Result;
public:
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetAID() const { return m_AID; }
	const enumResult GetResult() const { return m_Result; }
	virtual ~CSaveSkillADBWork();
};
