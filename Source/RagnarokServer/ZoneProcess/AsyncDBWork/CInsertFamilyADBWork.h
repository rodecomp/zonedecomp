// CInsertFamilyADBWork: adopts a baby character (AsyncDBWork/CInsertFamilyADBWork.cpp, base build PDB). Its
// destructor is inline: the base build has it only inside the scalar deleting destructor. m_Time is const in the PDB,
// but the constructor leaves it unset (ExecQuery takes the time itself): declared non-const here.
#pragma once
#include "NAsyncDBWork.h"

class CInsertFamilyADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};

public:
	const unsigned long GetFatherGID() const { return m_FatherGID; }
	const unsigned long GetMotherGID() const { return m_MotherGID; }
	const unsigned long GetBabyGID() const { return m_BabyGID; }
	const enumResult GetResult() const { return m_Result; }
	const int GetIndex() const { return m_Index; }

private:
	enumResult m_Result;
	const unsigned long m_FatherGID;
	const unsigned long m_MotherGID;
	const unsigned long m_BabyGID;
	SYSTEMTIME m_Time;
	int m_Index;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	CInsertFamilyADBWork(const unsigned long in_AID, const unsigned long in_FatherGID, const unsigned long in_MotherGID,
		const unsigned long in_BabyGID);
	virtual ~CInsertFamilyADBWork()
	{
	}
};
