// CPartyBookingUpdateADBWork: updates a party booking ad's wanted jobs (AsyncDBWork/PartyBookingUpdateADBWork.cpp,
// base build PDB). Its destructor is inline: the base build has it only inside the scalar deleting destructor.
#pragma once
#include "NAsyncDBWork.h"

class CPartyBookingUpdateADBWork : public NAsyncDBWork
{
public:
	unsigned long m_AID;
	unsigned long m_GID;
	unsigned long m_Index;
	short m_Job[6];
	bool m_Result;
	CPartyBookingUpdateADBWork();
	virtual ~CPartyBookingUpdateADBWork()
	{
	}
	void Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_Index,
		const short* in_Job);
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
public:
	friend class NAsyncDBMgr;  // reads the results (the PDB has no friend records: assumed)
};
