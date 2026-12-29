// CAuctionDB: the auction house in the database, through stored procedures (decompiled; types and names from the
// base build's PDB). Its one object is CAuctionCtrl's m_AuctionDB.
#pragma once
#include "ODBC.h"
#include <map>
#include "CMemoryMgr.h"
#include "EQUIPSLOTINFO.h"

struct AUCTIONTIME
{
	short Year;
	short Month;
	short Day;
	short Hour;
};

struct DBAUCTIONINFO
{
	unsigned long AuctionID;
	unsigned long ZoneServerID;
	unsigned long AID;
	unsigned long GID;
	char SellerName[24];
	unsigned long BuyerAID;
	unsigned long BuyerGID;
	char BuyerName[24];
	unsigned long NowPrice;
	unsigned long MaxPrice;
	AUCTIONTIME EndTime;
	int AuctionType;
	char Item[40];
	unsigned long ItemLen;
};


struct AUCTIONINFO : public DBAUCTIONINFO
{
	int isBuyer;
	unsigned short ITID;
	unsigned short ItemType;
	int count;
	bool IsIdentified;
	bool IsDamaged;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
};

class CAuctionDB  // no connection of its own (pooled sessions)
{
public:
	unsigned long AddAuction(unsigned long ZoneServerID, DBAUCTIONINFO* pAuctionDB);
	int DeleteAuction(unsigned long AuctionID);
	int ChangeBuyerAuction(unsigned long AuctionID, unsigned long BuyAID, unsigned long BuyGID, char* BuyName,
		int NowPrice);
	int GetAuction(unsigned long ZoneServerID, int Type, CMemoryMgr<AUCTIONINFO>* pPool,
		std::map<unsigned long, AUCTIONINFO*>& AuctionInfo);
	int GetBuyerAuctionID(unsigned long ZoneServerID, unsigned long BuyAID, unsigned long BuyGID,
		unsigned long* AuctionIDList);
	int GetSellerAuctionID(unsigned long ZoneServerID, unsigned long SellerAID, unsigned long SellerGID,
		unsigned long* AuctionIDList);
	int GetCountSellItem(unsigned long ZoneServerID, unsigned long AID, unsigned long GID);
	int GetCountBuyItem(unsigned long ZoneServerID, unsigned long AID, unsigned long GID);
	CAuctionDB();
	virtual ~CAuctionDB();
};
