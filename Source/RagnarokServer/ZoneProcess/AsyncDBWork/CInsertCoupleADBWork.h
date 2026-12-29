// CInsertCoupleADBWork: marries two characters (AsyncDBWork/CInsertCoupleADBWork.cpp, base build PDB). Its destructor
// is inline: the base build has it only inside the scalar deleting destructor. m_WeddingTime is const in the PDB, but
// the constructor leaves it unset (ExecQuery takes the time itself): declared non-const here.
#pragma once
#include "NAsyncDBWork.h"

class CInsertCoupleADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};

public:
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetMale_GID() const { return m_MaleGID; }
	const unsigned long GetFemale_GID() const { return m_FemaleGID; }
	const SYSTEMTIME* GetWeddingTime() const { return &m_WeddingTime; }
	const enumResult GetResult() const { return m_Result; }

private:
	enumResult m_Result;
	const unsigned long m_AID;
	const unsigned long m_MaleGID;
	const unsigned long m_FemaleGID;
	SYSTEMTIME m_WeddingTime;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	CInsertCoupleADBWork(const unsigned long in_AID, const unsigned long in_MaleGID, const unsigned long in_FemaleGID);
	virtual ~CInsertCoupleADBWork()
	{
	}
};
