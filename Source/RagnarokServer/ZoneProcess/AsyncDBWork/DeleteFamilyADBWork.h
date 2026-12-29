// CDeleteFamilyADBWork: deletes a baby's family (AsyncDBWork/DeleteFamilyADBWork.cpp, base build PDB). Partial: what
// NAsyncDBMgr reads; its unit has no source.
#pragma once
#include "NAsyncDBWork.h"

class CDeleteFamilyADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
	};

private:
	enumResult m_Result;
	const unsigned long m_BabyGID;

public:
	const enumResult GetResult() const { return m_Result; }
	const unsigned long GetBabyGID() const { return m_BabyGID; }

public:
	virtual ~CDeleteFamilyADBWork();
};
