// CPCItemInventoryMgr (PCItemInventoryMgr.cpp, base build PDB): a character's item lists and item pools. Partial:
// the functions and members the units with source use (CPCItemInventory; NAsyncDBMgr's storage reset through CPC;
// the item lists and the factory as members, for the stand-ins), at their PDB slots and offsets; the rest comes with
// its unit.
#pragma once
#include "PCItemInventory.h"
#include "AegisBuilds.h"
#include "PCExchangeItemIV.h"
#include "PCExtraItemIV.h"
#include "PCMCStoreItemIV.h"
#include "PCStoreItemIV.h"
#include "PCCartItemIV.h"
#include "IVItItemFactory.h"
#include "InventoryType.h"
#include "PASERRET.h"
#include "EQUIPSLOTINFO.h"
#include <vector>
#include <list>
#include "PCBodyItemIV.h"
#include "PCCartItemIV.h"
#include "PCEquipedItemIV.h"
#include "PCBuyingStore.h"
#include "AegisStl.h"
#include "AsyncDBWork/NAsyncDBWork.h"
#include "Rodex/CPCTemporaryMail.h"
#include <functional>
#include <map>
#include <functional>
class CPC;
class IVItItem;
class IVItEquipItem;
class InventoryItem;
struct Request;
class CItem;
class CITP;
class CITPCashPointItem;
class CReadBufferAddapter;
class CItemDBFmtBuffer;
class CARItemPtr;
struct CommonItemInfo;
struct CZ_SELL_ITEM;
struct PACKET_CZ_REQ_OPEN_BUYING_STORE;
struct PRODUCTINFO_IN_BUYING_STORE;
namespace NEO_PACKAGEITEM { struct ProvideItem; }

// how many items the body holds: ASB7's players can buy up to 100 more places (0x4f1e73 and the other checks)

class CPCItemInventoryMgr
{
public:
	void GetBodyItemDBFormat(CItemDBFmtBuffer&);
	void GetCartItemDBFormat(CItemDBFmtBuffer&);
	void GetStoreItemDBFormat(CItemDBFmtBuffer&);
	void StoreItemReset()  // inline in the original
	{
		if (IsStoreOpen())
			m_storeItem.Reset();
	}
	std::string GetStoreName();  // 0x43b3b3, name ours
	CPCItemInventoryMgr();
	void CloseRefiningUI();  // 0x4f2fde, name ours
	virtual ~CPCItemInventoryMgr();
	void Init();
	void Reset();
	void SetMyOwner(CPC*);
	void OnMediatorRequest(Request*);
	void OnDispatchClientRequest(Request*);
	IVItItem* Add(CARItemPtr, unsigned long, WEARLOCATION, int, int);
	CARItemPtr Remove(unsigned long, short, short);
	void NotifyPickUpToParty(IVItItem*);
	static int DBValueParser(CommonItemInfo*, char*, int);
private:
	static int DBValueParserV4(CommonItemInfo*, char*, int);
	static int DBValueParserV4_INVENTORYITEMTYPE_NORMALITEM(unsigned short, CommonItemInfo*, char*);
	static int DBValueParserV4_INVENTORYITEMTYPE_NORMALARROWITEM(unsigned short, CommonItemInfo*, char*);
	static int DBValueParserV4_INVENTORYITEMTYPE_EQUIPITEM(unsigned short, CommonItemInfo*, char*);
	static int DBValueParserV4_INVENTORYITEMTYPE_CASHPOINTITEM(unsigned short, CommonItemInfo*, char*);
public:
	PASERRET::enumError Parse(Request*, bool, bool, bool);
private:
	PASERRET::enumError ParseV4(Request*, bool, bool, bool);
	PASERRET ParseV4_INVENTORYITEMTYPE_NORMALITEM(ITEMID, int, int, CReadBufferAddapter&, bool);
	PASERRET ParseV4_INVENTORYITEMTYPE_NORMALARROWITEM(ITEMID, int, int, CReadBufferAddapter&, bool);
	PASERRET ParseV4_INVENTORYITEMTYPE_EQUIPITEM(ITEMID, int, int, CReadBufferAddapter&, bool);
	PASERRET ParseV4_INVENTORYITEMTYPE_QUESTITEM(ITEMID, int, int, CReadBufferAddapter&, bool);
	PASERRET ParseV4_INVENTORYITEMTYPE_CASHPOINTITEM(ITEMID, int, int, CReadBufferAddapter&, bool);
	IVItItem* GetThrowItem(short, short, int);
public:
	void HireItemCheckAdd(enumInventoryType, IVItItem*);
	unsigned long GetEquipLocationbyIndex(int);
	ITEMID GetEquipITIDbyIndex(int);  // ASB6 0x4a8676, name ours
	void ChangeMaterial(std::vector<std::pair<int, int>, std::allocator<std::pair<int, int> > > const&);
	void GN_MIX_COOKING_operation(int);
	void GN_MAKEBOMB_operation(int);
	void GN_S_PHARMACY_operation(int);
	int Save(Request*);
	void MoveItem(unsigned char, short, int);
	const std::vector<int> SearchItemByID(unsigned long, const std::vector<int>&);
	IVItItem* SearchItemByID(unsigned long, ITEMID);
	IVItItem* SearchItemByUniqueIdentityNum(enumInventoryType, __int64);
	IVItItem* SearchItem(unsigned long, short);
	int DeleteItem(unsigned long, short, short);
	void DeleteAllBodyItem();
	void NotifyItemInfo(unsigned long);
	void NotifyEquipItemInfo(int index, bool isDamaged, short refiningLevel, const EQUIPSLOTINFO& slot, const ITEM_RANDOM_OPTIONS& randomOption);  // 0x4f9632, name ours
	void RefreshItemWeight();
	bool ParseDBFmtBodyItemData(int, const unsigned char*);
	bool IsBodyItemEmpty();
	void OnHireItemReturn(short);
	CItem* OnThrowItem(short, short, int);
	void OnUseItem(short, unsigned long);
	void OnWearItem(short, WEARLOCATION);
	void OnPickUpItem(unsigned long);
	void OnTakeOffEquip(short);
	short GetStatusValueOfEquipedItem(unsigned long);
	int GetBodyItemWeight();
	int GetExchangeItemWeight();
	int GetBodyItemCount(ITEMID, int&);
	int GetJustBodyItemCount(ITEMID, int&);
	int GetJustEquipItemCount(ITEMID, int&);
	bool IsHaveBodyItem(ITEMID, bool);
	void OnSetBodyItem(int, int, int);
	enum { BODYITEM_TOO_HEAVY = 1, BODYITEM_NO_PLACE = 2, BODYITEM_TOO_MANY = 4 };  // names ours
	int IsAddableMoreItemToBody(ITEMID, short, CPC*);
	void OnExecExchangeItem(int, __int64);  // 0x4f9819
	void CancelExchangeItem();
	void TakeOffEquip(unsigned long);
	void TakeOffAllEquip();
	void CheckArrow();  // name ours
	int GetBodyItemWeightByPercent();
	CITP* GetITPEquipedWeapon();
	short GetEquipedWeaponType();
	CITP* GetITPEquipedArmor();
	int GetPlusPowerOfItem(unsigned long);
	IVItItem* UpdateBodyItemCount(ITEMID, int, unsigned short, bool);
	int GetAttackDistance();
	IVItItem* GetEquipedArrow();
	int OnNotifyItemIdentifyList();
	int OnNotifyMakingArrowList();
	int OnNotifyMakingElementalList();
	int OnNotifyCookingList();
	int OnNotifyRepairItemList(CPC*);
	void IdentifyItem(short);
	IVItEquipItem* GetEquipedItem(unsigned long);
	void ReqItemCompositionList(short);
	void ReqItemComposition(short, short);
	void ReqMakeArrow(const int);
	void ReqMakeItem(short, ITEMID);
	void DeadPenaltyInEquip(int);
	int CheckMaxItemCount(int, int);
	int isAddBodyItem(int, int);
	bool isAddBodyCashItem(int, int);
	bool IsMaxWeight(int, int);
	int OnNotifyWeaponItemList();
	int IsInventoryRemainCount(int, int);
	IVItItem* OnGetItemSocket(int, int*);
	IVItItem* OnGetNonSlotItemSocket(ITEMID, int*, unsigned char);
	bool ParseDBFmtCartItemData(int, const unsigned char*);
	void NotifyStoreItemCountInfo(int in_Type = 2);  // 8: the guild storage
	void ParseDBFmtGuildStoreItemData(int in_Length, const unsigned char* in_pData);  // name ours
	void CloseStore();
	int IsStoreOpen();
	bool IsBuyingStoreOpen() { return m_BuyingStore.IsStoreOpen(); }
	void ParseDBFmtStoreItemData(int, const unsigned char*, int, const std::string);
	void NotifyAckAddItemToCart(unsigned char, IVItItem*);
	void NotifyCartItemCountInfo();
	void CloseCart();
	void OnReqOpenMCStore2(int, char*);
	void NotifyItemInfoInMCStore(unsigned long);
	void PurchaseItemFromMCStore(unsigned long, int, char*, unsigned long);
	void NotifyMCStore(unsigned long);
	void CancelMCStore();
	void NotifyMYMCStoreItemInfo();
	int IsMCStoreOpen();
	void NotifyMySellableItem();
	void PurchaseItemR2(int, const char*);
	void SellItem(std::vector<CZ_SELL_ITEM, std::allocator<CZ_SELL_ITEM> > const&, float);
	void OnExchangeItem(int);
	// ours, for the code that all zones share: the pointers count, so that nobody frees an item
	CARItemPtr AllocInventoryItem(ITEMID ITID, short count) { return CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, count); }
	void FreeInventoryItem(IVItItem*) {}
	void UpgradeRefiningLevel(unsigned long, int);
	void DestoryItemOnRefining(unsigned long);
	void NotifyAckAddItemToBody(unsigned long, IVItItem*);
	void InsertEmpeliumItem(ITEMID);
	int GetEmpeliumItem();
	int SendPetEggList();
	void ConvertPetEggToPet(short);
	int ConvertPetToPetEgg(int, int);
	IVItItem* SearchPet(int);
	int GetDamagedItemNum();
	void RepairDamagedItem();
	void RandomDivision(CItem*);
	int GetCountItemOfMyGID(unsigned long);
	int RemoveItemOfMyGID(unsigned long, int);
	// PCItemInventoryMgrNpcAsb7.inc, names ours
	int GetCountItemOfMyGID(unsigned long in_ITID, unsigned long in_GID);  // 0x4f5440
	struct CZ_MARKET_ITEM
	{
		int ITID;
		int count;
	};
	void PurchaseMarketItem(const std::vector<CZ_MARKET_ITEM>& in_items);
	bool SeparateCard(unsigned long in_location, int in_slot);
	int ConsumePackageItem(int ITID, int type, unsigned long in_AID);  // PCItemInventoryMgrP6.inc
	bool MergeCard(unsigned long in_location, int in_slot, int in_ITID);
	// PCItemInventoryMgrRefiningAsb7.inc, name ours: packet 0xaa3
	void RefineItem(const unsigned short in_index, const int in_materialITID, const bool in_isUseBlessing);
	void CreateItemOfMyGID(unsigned long, int, unsigned long);
	IVItEquipItem* ConvertPet(IVItItem*);
	int PutMailBinaryItem(char*, int);
	IVItItem* BuyCashPointItem(ITEMID);
	int GetBlacksmithPlusAttackPower(int);
	bool GetBlacksmithWeaponProperty(int, int&);
	void SetItemPartyInMap(int, int, int);
	void DownGradeRefiningLevel(unsigned long, int);
	short GetEquipeditemLocation(short);
	bool IsUnPackItem(std::vector<NEO_PACKAGEITEM::ProvideItem, std::allocator<NEO_PACKAGEITEM::ProvideItem> > const&);
	// INLINED
	short GetBodyItemExtendSize() const { return m_BodyItemExtendSize; }
	const bool IsOpenBuyingStore() { return m_BuyingStore.IsStoreOpen(); }
	bool IsPossibleTradeItem(ITEMID);
	void CancelBuyingStore();
	void CloseBuyingStore();
	void SendMyItemListBuyingStore();
	void MutiCast_NotifyBuyingStoreEntry();
	void NotifyDisappearBuyingStoreEntry();
	void NotifyByingStoreEntry(unsigned long);
	void SendFailedOpenBuyingStore(int, int);
	void SendtoSeller_FailedTradeBuyingStore(int, ITEMID);
	void SendtoBuyer_FailedTradeBuyingStore(int);
	void NotifyItemInfoInBuyingStore(unsigned long);
	void OpenBuyingStore(const PACKET_CZ_REQ_OPEN_BUYING_STORE*, std::vector<const PRODUCTINFO_IN_BUYING_STORE*, std::allocator<const PRODUCTINFO_IN_BUYING_STORE*> >&);
	void ReqTradeBuyingStore(const char*, int);
	int GetBodyItemSize();
	void SendMergeItemOpen();
	void MergeItem(std::vector<short, std::allocator<short> > const&);
	void OnInventoryTab(const int in_Index, bool in_bPlace);
private:
	int GetExchangeItemSize();
	void NotifyAckAddItemToStore(IVItItem*);
	void NotifySoldedResultOnMCStore(short, short);
	IVItEquipItem* ConvertPetEgg(IVItItem*);
	bool IsEnable_UseItem(ITEMID);
	static bool Check_PetNameModified(int, EQUIPSLOTINFO*);
	void OnUsePackageItem(int, int, int, unsigned long, IVItItem* const);
	bool OnUseIUtemCashPointItem(int, CITPCashPointItem* const);
public:
	// OFFSET: 0x006BAE77
	// FUNCTION: fn_17411
	void SetStoreName(const std::string in_Name) { m_storeItem.SetStoreName(in_Name); }
	std::list<ITEMID> m_tempItemInventory;  // +0x4
	CPCBodyItemIV m_bodyItem;  // +0xc
	CPCCartItemIV m_cartItem;  // +0x2c
	CPCStoreItemIV m_storeItem;  // +0x4c
	CPCExchangeItemIV m_exchangeItem;  // +0x88
	// the mail system RODEX; PCItemInventoryMgrMailAsb7.inc. The old mail's list is gone
	CPCTemporaryWriteMail m_writeMail;  // +0xa8, name ours
	CPCTemporaryReadMail m_readMail;  // +0xbc, name ours
	CPCExtraItemIV m_AuctionItem;  // +0xd8
	CPCEquipedItemIV m_equipedItem;  // +0xf8
	CPCMCStoreItemIV m_mcStoreItem;  // +0x190
	CPC* m_owner;  // +0x23c
	int m_bodyItemParsing;  // +0x240
	unsigned long m_MCStoreUniqueID;  // +0x244
	CPCBuyingStore m_BuyingStore;  // +0x248
	// the second set of equipment ("switch equip"); PCItemInventoryMgrSwapAsb7.inc; names ours
	std::map<unsigned long, unsigned short> m_swapEquip;  // +0x2b8: wear position -> index in m_bodyItem
	bool m_isSwapEquipChanged;  // +0x2c0: so the save writes it
	unsigned long m_swapEquipTime;  // +0x2c4: the last swap of the whole set, at most one in 10 seconds
	short m_BodyItemExtendSize;  // +0x2c8: bought inventory places, 0..100, on top of the 100

	bool SetExtendBodyItemSize(short in_Size);  // 0x503905
	void ForEachItem(const int in_inventoryType, std::function<void(CARItemPtr)> in_Func);  // 0x504977, name ours
	void ParseSwapEquipItem(const std::vector<NAsyncDBWork::tagSwapEquipItem>& in_List);  // 0x503982: from the logon
	void GetBodyItemList(std::vector<unsigned char>& out_NormalList, std::vector<unsigned char>& out_EquipList);  // 0x4f5776, name ours
	void UpdateAchievementOnStoreOpen();  // 0x4f3667, name ours
	void SendSwapEquipList();  // 0x503799: packet 0xa9b, nothing when the set is empty
	// 0x4f28ef; in_isChanged: the save has to write it. Gives back the positions it took from other items
	std::map<unsigned long, unsigned short> AddSwapEquip(const WEARLOCATION in_location, const unsigned short in_index,
		const bool in_isChanged, const bool in_isNotify);
	bool IsSwapEquipLocation(const WEARLOCATION in_location);  // 0x4f62e4, name ours
	std::map<unsigned long, unsigned short> GetSwapEquips(const WEARLOCATION in_location);  // 0x4f5aac, name ours
	void RemoveSwapEquip(const int in_index);  // 0x50191e
	void ResetSwapEquip();  // 0x50179a
	bool IsSwapEquipItem(unsigned short in_index, bool in_isNotify);  // 0x4f6290; in_isNotify: message 0xbc7
	bool IsSwapEquipable(WEARLOCATION in_location, IVItItem* in_item, CITP* in_itp);  // 0x5003fa
	std::vector<std::pair<unsigned long, unsigned short> > GetEquipedItems(const WEARLOCATION in_location);  // 0x722246
	int SwapAllEquip();  // 0x4f456d
	// PCStoreAssistantAsb7.cpp, names ours; both give a StoreAssistant::enumResult
	int OpenAssistantBuying(const short in_xPos, const short in_yPos, std::string in_StoreName, const __int64 in_Zeny,
		const std::vector<struct STORE_ASSISTANT_WANTED>& in_List);  // 0x4f3b59
	int OpenAssistantVending(const short in_xPos, const short in_yPos, std::string in_StoreName,
		const std::vector<struct STORE_ASSISTANT_OFFER>& in_List);  // 0x4f3dd3
	void GetAssistantVendingItems(std::vector<unsigned short>& out_List);  // 0x4f5977
	void EndItemEffectAt(const WEARLOCATION& in_location);  // 0x4fc12a, name ours
	void StartItemEffectAt(const WEARLOCATION& in_location);  // 0x4fc101, name ours
	void SwapEquip(const unsigned short in_index);  // 0x5039e3
	void GetSwapEquipDBFormat(std::vector<NAsyncDBWork::tagSwapEquipItem>& out_List);  // 0x4f5a43

	bool LoadMailItem(int in_Length, const unsigned char* in_pData);  // 0x4ff642, name ours
	// the two item lists of the mails; names ours
	void ResetReadMail();  // 0x4f43a5
	CPCTemporaryReadMail::enumCHECK CheckReadMail() const;  // 0x4f5d80
	void MoveReadMailToBody(const __int64 in_mailID);  // 0x4f2c39
	int AddWriteMail(const unsigned short in_index, const unsigned short in_count, const short in_has, const int in_weight);  // 0x4f2c5c, CPCTemporaryWriteMail::enumADD
	bool RemoveWriteMail(const unsigned short in_index, const unsigned short in_count, const int in_weight);  // 0x5019bd
	std::vector<CARItemPtr> TakeWriteMail();
	bool IsValidWriteMail() const;  // 0x4f5e86
	void ClearWriteMail();  // 0x4f3008
	void OnWriteMailSent();  // 0x4f3a3f, name ours
	// 0x4f2737, name ours
	void AddCashPointItems(const ITEMID in_ITID, const int in_count, const char* in_senderName, const int in_logType);
};

void PurchaseMarketItem(CPC* in_cpPlayer, const std::vector<CPCItemInventoryMgr::CZ_MARKET_ITEM>& in_items);
std::vector<char> GetMarkingName(const char* name, bool mask);
