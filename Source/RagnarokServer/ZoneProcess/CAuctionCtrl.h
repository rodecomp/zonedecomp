// CAuctionCtrl (decompiled; names and types from the base build's PDB): the auction house of the zone. It keeps the
// running auctions in four maps (armor, weapon, card, etc) with a memory pool each, and mails the result to the seller
// and the buyer through the inter server.
#pragma once
#include <map>
#include "CAuctionDB.h"
#include "CDateTime.h"
#include "CMemoryMgr.h"

class CPC;
struct CommonItemInfo;

class CAuctionCtrl
{
public:
	void Init(unsigned long in_ZoneServerID, const char* in_Password, const char* in_Unused);
	void Process();
	int AddAuction(CPC* in_pc, unsigned long in_NowMoney, unsigned long in_MaxMoney, int in_Hours,
		CommonItemInfo* in_Item, char* in_ItemData, int in_ItemSize);
	int DeleteAuction(unsigned long in_AuctionID, int in_Type);
	int ChangeBuyerAuction(CPC* in_pc, unsigned long in_AuctionID, unsigned long in_AID, unsigned long in_GID,
		char* in_Name, int in_Price);
	void FindItem(unsigned long in_AID, int in_Type, int in_Page);
	void FindItemAuctionID(unsigned long in_AID, unsigned long in_AuctionID);
	void FindItemName(unsigned long in_AID, char* in_Name, int in_Page);
	// The base build uses the first argument as the auction ID and the second as the seller's GID; the third is unused.
	int AuctionAddCancel(unsigned long in_AuctionID, unsigned long in_GID, unsigned long in_Unused);
	int ReqMyInfo(int in_Page, unsigned long in_AID, unsigned long in_GID);
	int MySellStop(unsigned long in_AuctionID, unsigned long in_AID, unsigned long in_GID);
	int GetCountSellItem(unsigned long in_AID, unsigned long in_GID);
	int GetCountBuyItem(unsigned long in_AID, unsigned long in_GID);
private:
	int SendMailAuctionEnd(AUCTIONINFO* in_pAuctionInfo);
	int SendMailAuctionCanle(AUCTIONINFO* in_pAuctionInfo);
	int SendBuyerAuctionCancel(AUCTIONINFO* in_pAuctionInfo, unsigned long in_Unused);
	void TimeOver(int in_Type);
	AUCTIONINFO* GetAuctionInfo(unsigned long in_AuctionID);
	void ItemParser(int in_Type);
	int GetAuctionType(int in_ITID);
	void SendAuctionInfo(unsigned long in_AID, int in_Count, int in_Total, char* in_Buffer, int in_Len);
	void GetClientItemName(int in_ITID, char* out_Name);
public:
	CAuctionCtrl();
	virtual ~CAuctionCtrl();
private:
	int m_ZoneServerID;
	CAuctionDB m_AuctionDB;
	CDateTime m_DateTime;
	unsigned long m_lastTime;
	int m_EndChkItemType;
	std::map<unsigned long, AUCTIONINFO*> m_ArmorMap;
	std::map<unsigned long, AUCTIONINFO*> m_WeaponMap;
	std::map<unsigned long, AUCTIONINFO*> m_CardMap;
	std::map<unsigned long, AUCTIONINFO*> m_EtcMap;
	CMemoryMgr<AUCTIONINFO> m_ArmorPool;
	CMemoryMgr<AUCTIONINFO> m_WeaponPool;
	CMemoryMgr<AUCTIONINFO> m_CardPool;
	CMemoryMgr<AUCTIONINFO> m_EtcPool;
};

extern CAuctionCtrl g_AuctionCtrl;
