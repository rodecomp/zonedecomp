// CPCMCStoreItemIV (PCMCStoreItemIV.cpp, base build PDB): a vending (merchant) store's items, each with its price
// and its store search ID (SSI_ID) by inventory index; CPCItemInventoryMgr's m_mcStoreItem.
#pragma once
#include "AegisChanges.h"
#include <map>
#include <string>
#include "PCItemInventory.h"

struct MCSTORE_ITEMEXTRA_INFO
{
	int price;
	unsigned long SSI_ID;
};

class CPCMCStoreItemIV : public CPCItemInventory
{
public:
	CPCMCStoreItemIV();
	virtual ~CPCMCStoreItemIV();
	virtual void Init();
	virtual IVItItem* Add(CARItemPtr item, int par1, int isIndexChangable);
	virtual int Delete(short index);
	virtual int Delete(short index, short count);
	virtual CARItemPtr Remove(short index, short count);
	int GetPrice(short index);
	const char* GetMCStoreName() { return m_MCStoreName; }
	int IsMCStoreOpen() { return m_isMCStoreOpen; }
	void SetMCStoreName(const std::string in_Name);
	virtual void Reset();
	const unsigned long GetSSI_ID(const short index);

protected:
	void DeleteExtraInfo(short index);

private:
	std::map<short, MCSTORE_ITEMEXTRA_INFO> m_extraInfo;  // +0x20
	char m_MCStoreName[128];  // +0x30
	int m_isMCStoreOpen;  // +0xb0
	unsigned long m_dwUniqueID;  // +0xb4
};
