// CPartyBookingDeleteADBWork: deletes a party booking ad (AsyncDBWork/PartyBookingDeleteADBWork.cpp, base build PDB).
// Its destructor is inline: the base build has it only inside the scalar deleting destructor.
#pragma once
#include "NAsyncDBWork.h"

class CPartyBookingDeleteADBWork : public NAsyncDBWork
{
public:
	unsigned long m_AID;
	unsigned long m_GID;
	unsigned long m_Index;
	bool m_Result;
	CPartyBookingDeleteADBWork();
	virtual ~CPartyBookingDeleteADBWork()
	{
	}
	void Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_Index);
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
public:
	friend class NAsyncDBMgr;  // reads the results (the PDB has no friend records: assumed)
};
