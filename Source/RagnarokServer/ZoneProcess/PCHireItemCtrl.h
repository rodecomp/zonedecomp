// CPCHireItemCtrl: a player's items with a hire (rental) expiry date: each is checked when its time comes, a warning
// goes to the client in the last two minutes and the item is taken away at the date (PCHireItemCtrl.cpp, base build
// PDB). CPC's member (m_HireItemCtrl, 24 bytes); the owner is set by CPC's code, which has no source.
#pragma once
#include <map>
#include "InventoryType.h"

class CPC;
class IVItItem;

class CPCHireItemCtrl
{
	// --- pc36 additions ---
public:
	// --- end pc36 additions ---
	// --- pc33 additions ---
	friend class CPC;
	// --- end pc33 additions ---
	class CRequest
	{
	public:
		enumInventoryType m_InventoryType;
		unsigned long m_RequestCheckTime;
		int m_ErrorCount;
	};
private:
	std::map<__int64, CRequest> m_ReqContainer;
	CPC* m_cpMyOwnerPC;  // +0x14
	bool RequestProcess(const __int64 in_UniqueID, CRequest& io_Request);
	unsigned long GetNexCheckTime(const long in_CurDate, const unsigned long in_CurTime,
		const IVItItem* const in_cpItem) const;
protected:
	void Init(CPC* in_cpOwner);
	void Reset();
	void Process();
public:
	void RequestAdd(const enumInventoryType in_InventoryType, IVItItem* in_cpItem);
	CPCHireItemCtrl();
	virtual ~CPCHireItemCtrl();
};
