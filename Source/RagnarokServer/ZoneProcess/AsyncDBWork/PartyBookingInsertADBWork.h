// CPartyBookingInsertADBWork: inserts a party booking ad (AsyncDBWork/PartyBookingInsertADBWork.cpp, base build PDB).
// Its destructor is inline: the base build has it only inside the scalar deleting destructor.
#pragma once
#include "NAsyncDBWork.h"
#include "PartyBookingSystem.h"

class CPartyBookingInsertADBWork : public NAsyncDBWork
{
public:
	unsigned long m_AID;
	unsigned long m_GID;
	PARTY_BOOKING_AD_INFO m_PartyBookingInfo;
	bool m_Result;
	CPartyBookingInsertADBWork();
	virtual ~CPartyBookingInsertADBWork()
	{
	}
	void Init(const unsigned long in_AID, const unsigned long in_GID, const char* in_CharName,
		const PARTY_BOOKING_DETAIL& in_Detail);
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
public:
	friend class NAsyncDBMgr;  // reads the results (the PDB has no friend records: assumed)
};
