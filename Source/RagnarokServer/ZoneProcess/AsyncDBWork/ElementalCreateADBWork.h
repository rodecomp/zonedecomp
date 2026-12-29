// CElementalCreateADBWork: creates a character's elemental (AsyncDBWork/ElementalCreateADBWork.cpp, base build PDB).
// ElementalStuff's header isn't identified (the elemental code's): what the work needs of it is here.
#pragma once
#include "NAsyncDBWork.h"
#include "ElementalStuff.h"

class CElementalCreateADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_ELEMENTAL_CREATE = 2,
	};
	const unsigned long GetGID() const { return m_GID; }
	const enumResult GetResult() const { return m_Result; }
	const ElementalStuff::enumKind GetKind() const { return m_Kind; }
	const ElementalStuff::enumScale GetScale() const { return m_Scale; }
	const ElementalStuff::ESummaryData GetSummaryData() const { return m_SummaryData; }
	const int GetLifeTM() const { return m_LifeTM; }
	const int GetReduceSPAmount() const { return m_ReduceSPAmount; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Create(NODBCCtrl& in_ODBCCtrl);
public:
	CElementalCreateADBWork(const unsigned long in_AID, const unsigned long in_GID,
		const ElementalStuff::enumKind in_Kind, const ElementalStuff::enumScale in_Scale,
		const ElementalStuff::ESummaryData& in_SummaryData, const int in_LifeTM, const int in_ReduceSPAmount);
	virtual ~CElementalCreateADBWork();
	// --- end elem51 additions ---
private:
	enumResult m_Result;
	const unsigned long m_GID;
	const ElementalStuff::enumKind m_Kind;
	const ElementalStuff::enumScale m_Scale;
	const ElementalStuff::ESummaryData m_SummaryData;
	const int m_LifeTM;
	const int m_ReduceSPAmount;
	friend class NAsyncDBMgr;  // reads the results (the PDB has no friend records: assumed)
};
