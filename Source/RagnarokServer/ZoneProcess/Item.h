// CItem (Item.cpp, base build PDB): an item lying on a map, a CCharacter (0x400 bytes).
#pragma once
#include "AegisBuilds.h"
#include <vector>
#include <stddef.h>
#include "Character.h"
#include "ITEM_INFO.h"
#include "NeighborCache.h"
#include "ItemRandomOption/ItemRandomOption.h"

class CITP;
class CPC;
class CMapRes;

// the players that may pick the item up before the others, and since when
struct PICKUPABLE_PCLIST
{
	unsigned long AID;
	unsigned short time;
};

// how long (ms) the owners keep the item for themselves (a global of the base build)
extern int g_extensionDropTime;

class CItem : public CCharacter
{
public:
	// --- svc47 additions ---
	friend struct AegisSvc46Glue;  // NLuaMonsterAIGlueFunc.cpp reads m_name
	// --- end svc47 additions ---
	// --- svc48 additions ---
	friend struct AegisSvc48Glue;  // PCEquipedItemIV.cpp sets the pickup fields of a dropped item
	CItem();
	virtual ~CItem();
	// names ours: a dropped item's count, unique number and hire expire date
	unsigned short GetCount() const { return m_itemInfo.count; }
	__int64& UniqueID() { return m_itemInfo.unique_identity_numberV2; }
	int GetHireExpireDate() const { return m_itemInfo.hire_expire_date; }
	unsigned long& PickupTime() { return m_pickupTime; }
	const char* GetDropMonsterName() const { return m_itemInfo.DropMonsterName; }
	// names ours
	bool HasOption() const { return m_itemInfo.hasOption; }
	const ITEM_RANDOM_OPTION* GetOption() const { return m_itemInfo.option; }
	int GetDropMonsterJob() const { return m_itemInfo.dropMonsterJob; }

	// ours: the item's fields that the players' and monsters' code reads
	int GetPickableType() const { return m_pickableType; }
	unsigned long GetPickablePARTYID() const { return m_pickablePARTYID; }
	int GetUniqueLow() const { return (int)m_itemInfo.unique_identity_numberV2; }
	int GetUniqueHigh() const { return (int)(m_itemInfo.unique_identity_numberV2 >> 32); }
	virtual unsigned long GetAccountID();
	void Init(CITP* itp, ITEM_INFO* itemInfo);
	void UpdateItem(std::vector<CCharacter*>* section);
	int OnProcess();
	void CheckStateChange();
	virtual int IsMyArea(CCharacter* ch, int range);
	void NotifyUpdateInfo(CPC* pc);
	void OnDisappear();
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual int GetParameterValue(unsigned short id, int& value);
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value);
	virtual void InsertCommand(COMMAND_QUEUE* command);
	virtual void CheckCommandQueue();
	virtual void DisableCommand(unsigned long commandID);
	virtual int IsTarget(CCharacter* ch, unsigned long flag);
	void SetAccountID(unsigned long AID);
	ITEMID GetITID();
	void AddPickupablePC(unsigned long AID, unsigned long time);
	int IsPickUpable(unsigned long AID);
private:
	void InitThePCCacheInfo(int id);

	ITEM_INFO m_itemInfo;  // +0x378; ASB7 +0x728
	unsigned long m_AID;  // +0x3e0
	int m_pickableType;  // +0x3e4
	unsigned long m_pickablePARTYID;  // +0x3e8
	std::vector<PICKUPABLE_PCLIST> m_pickupList;  // +0x3ec
	unsigned long m_pickupTime;  // +0x3fc
};
