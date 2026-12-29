// CPartyBookingSystemMgr: the party booking ads (loaded from the character database, inserted, updated and deleted
// through the async DB works), their index lists by map, level and job, and the characters' searches. A singleton.
// Members and names from the base build's PDB.
#pragma once
#include "PartyBookingSystem.h"
#include "ODBC.h"
#include <map>

class CPC;
class CPartyBookingSearchWork;

class CPartyBookingSystemMgr
{
public:
	struct PARTY_BOOKING_SERVER_INFO : public PARTY_BOOKING_AD_INFO
	{
		unsigned long GID;
	};

	class CPartyBookingODBC : public CODBC
	{
	public:
		SQLHDBC GetDBCHandle() { return m_hdbc; }
	};
private:
	static CPartyBookingSystemMgr* m_cpSelf;

	std::map<unsigned long, PARTY_BOOKING_SERVER_INFO> m_PartyBookingList;
	std::map<unsigned long, unsigned long> m_GIDList;
	CPartyBookingIndexListImpl m_MapIDListImpl;
	CPartyBookingIndexListImpl m_LevelListImpl;
	CPartyBookingIndexListImpl m_JobListImpl;
	std::map<unsigned long, CPartyBookingSearchWork*> m_SearchWorkList;
	CPartyBookingSystemMgr();
	virtual ~CPartyBookingSystemMgr();
public:
	static bool CreateInstance(const char* in_pFileDSN, const char* in_pPassword);
	static void DestroyInstance();
	static CPartyBookingSystemMgr* GetObj() { return m_cpSelf; }
	void Process();
private:
	bool Load(const char* in_pFileDSN, const char* in_pPassword);
	bool GetAllPartyBooking();
	void ProcessExpire();
	void Destroy();
public:
	void RequestRegister(CPC* const in_cpPlayer, const PARTY_BOOKING_DETAIL& in_Detail);
	void RequestDelete(CPC* const in_cpPlayer, bool in_bNotify);
	void RequestDelete(unsigned long in_Index);
	void RequestUpdate(CPC* const in_cpPlayer, const short* in_pJob);
	void RequestSearch(CPC* const in_cpPlayer, short in_MapID, short in_Level, short in_Job, unsigned long in_LastIndex,
		short in_ResultCount);
	void ReportInsertADBWork(bool in_bResult, unsigned long in_AID, unsigned long in_GID,
		const PARTY_BOOKING_AD_INFO& in_Info);
	void ReportDeleteADBWork(bool in_bResult, unsigned long in_AID, unsigned long in_Index);
	void ReportUpdateADBWork(bool in_bResult, unsigned long in_AID, unsigned long in_Index, const short* in_pJob);
	void CompleteInsert(unsigned long in_GID, const PARTY_BOOKING_AD_INFO& in_Info);
	void CompleteDelete(unsigned long in_Index);
	void CompleteUpdate(unsigned long in_Index, const short* in_pJob);
	void RemoveSearchWork(unsigned long in_AID);
	bool GetPartyBookingADInfo(unsigned long in_Index, PARTY_BOOKING_AD_INFO& out_Info);
private:
	const unsigned long GetIndex(unsigned long in_GID);
	void ExecuteSearch(CPC* const in_cpPlayer, CPartyBookingSearchWork* const in_cpSearchWork, short in_MapID,
		short in_Level, short in_Job, unsigned long in_LastIndex, short in_ResultCount);
	void CompareDetail(const std::vector<unsigned long>* const in_pIndexes,
		CPartyBookingSearchWork* const in_cpSearchWork, short in_MapID, short in_Level, short in_Job,
		unsigned long in_LastIndex);
	bool InsertPartyInfoToContainer(unsigned long in_GID, const PARTY_BOOKING_AD_INFO& in_Info);
};
