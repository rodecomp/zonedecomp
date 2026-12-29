// CItemLog (ItemLog.cpp, base build PDB): the items and zeny that change hands, logged to the database through a
// stored procedure with bound parameters.
#pragma once
#include "DatabaseLog.h"
#include "EQUIPSLOTINFO.h"

class CPC;
class CCharacter;
class IVItItem;
class CITP;
struct CommonItemInfo;

// the logged actions (base build PDB, an anonymous enum)
enum
{
	ITEMLOG_THROWITEM = 0,
	ITEMLOG_PICKUPITEM = 1,
	ITEMLOG_USEITEM = 2,
	ITEMLOG_EXECEXCHANGEITEM = 3,
	ITEMLOG_PURCHASEITEMFROMMCSTORE = 4,
	ITEMLOG_PURCHASEITEM = 5,
	ITEMLOG_SELLITEM = 6,
	ITEMLOG_MVP = 7,
	ITEMLOG_STEAL = 8,
	ITEMLOG_UPDATEBODYITEM_PLUS = 9,
	ITEMLOG_UPDATEBODYITEM_SUB = 10,
	ITEMLOG_NPC_SETITEM = 11,
	ITEMLOG_MOBILE_EVENT = 12,
	ITEMLOG_GM_CREATEITEM = 13,
	ITEMLOG_ITEM_CREATEITEM = 14,
	ITEMLOG_BS_CREATEITEM = 15,
	ITEMLOG_QUEST_ITEMPLUS = 16,
	ITEMLOG_QUEST_ITEMSUB = 17,
	ITEMLOG_QUEST_CHANGEMONEY = 18,
	ITEMLOG_MOVEITEM_BODY_STORE = 19,
	ITEMLOG_MOVEITEM_BODY_CART = 20,
	ITEMLOG_MOVEITEM_STORE_BODY = 21,
	ITEMLOG_MOVEITEM_STORE_CART = 22,
	ITEMLOG_MOVEITEM_CART_BODY = 23,
	ITEMLOG_MOVEITEM_CART_STORE = 24,
	ITEMLOG_MAIL_SEND = 25,
	ITEMLOG_AUCTION_END = 26,
	ITEMLOG_MAIL_RECEIVE = 27,
	ITEMLOG_MAIL_AUTO_DELETE = 28,
	ITEMLOG_AUCTION_START = 29,
	ITEMLOG_AUCTION_SELLER_CANCLE = 30,
	ITEMLOG_AUCTION_BUYER_ADD = 31,
	ITEMLOG_AUCTION_BUYER_CANCLE = 32,
	ITEMLOG_MAIL_RETURN = 33,
	ITEMLOG_DELETE_ERROR = 34,
	ITEMLOG_CASH_BUY_ITEM = 35,
	ITEMLOG_CASH_CREATEITEM = 36,
	ITEMLOG_CASH_AUTO_DELETE = 37,
	ITEMLOG_CASH_MOBILE = 38,
	ITEMLOG_CASH_BILLING_SERVER = 39,
	ITEMLOG_CASH_REAL_MOBILE = 40,
	ITEMLOG_TRADE_ITEM_BUYING_STORE = 41,
	ITEMLOG_GETITEM2 = 42,
	ITEMLOG_CLIENT_MODIFY = 43,
	ITEMLOG_MERGEITEM = 44,
	ITEMLOG_RESULT_MERGEDITEM = 45,
	ITEMLOG_RENT_ITEM = 46,
	ITEMLOG_SELLITEM2 = 47,
	// the store assistants' (0x42abdc, 0x42baeb, 0x4f3dd3); names ours
	ITEMLOG_ASSISTANT_TAKE = 0x3c,  // an item goes to a vending assistant
	ITEMLOG_ASSISTANT_VENDING = 0x3d,
	ITEMLOG_STORE_TAX = 0x41,  // the players' stores too
	ITEMLOG_ASSISTANT_BUYING = 0x43,
};

#include "ItemRandomOption/ItemRandomOption.h"

struct SITEMLOG_USERINFO
{
	int m_nAccountID;
	char m_szAccount[24];
	unsigned long m_dwCharID;
	char m_szCharName[24];
	int m_nJob;
	short m_nLevel;  // bound as an int
};

struct SITEMLOG
{
	int m_nVersion;
	int m_nServerID;
	int m_ActionType;
	char m_szIP[20];
	int m_nEventPosX;
	int m_nEventPosY;
	SITEMLOG_USERINFO m_srcUserInfo;
	SITEMLOG_USERINFO m_desUserInfo;
	unsigned long m_dwItemSerialcode;
	char m_szItemName[24];
	unsigned long m_dwITID;
	unsigned long m_dwItemCount;
	char m_szMapName[25];
	unsigned long m_dwPrice;
	EQUIPSLOTINFO m_equipSlotInfo;
	int m_nRefingLevel;
	unsigned long m_dwAuctionID;
	unsigned long m_dwRemainZeny;
	unsigned long m_dwDestRemainZeny;
	__int64 m_NP_ItemSerialNum;
	long m_NP_ItemHireExpireDate;
	int m_NP_bCashItem;
	__int64 m_Identity;
	ITEM_RANDOM_OPTION m_RandomOption[5];  // +0x128 in the target's
};

void ItemLog_SetUserInfo(SITEMLOG_USERINFO* out_pUserInfo, CCharacter* in_cpCharacter);

// ASB6 has no CItemLog: the ADL (AdvancedDBLog/) writes these records
class CItemLog
{
public:
	void AddMailAuctionLog(unsigned long AuctionID, int type, unsigned long srcAID, unsigned long srcGID,
		char* srcCharName, unsigned long desAID, unsigned long desGID, char* desCharName, CommonItemInfo* item,
		int Money);
	void AddMailSendLog(unsigned long MailID, int type, CPC* src, unsigned long desAID, unsigned long desGID,
		char* desCharName, CommonItemInfo* item, int Money);
	void AddMailReceiveLog(int type, CPC* des, unsigned long srcAID, unsigned long srcGID, char* srcCharName,
		CommonItemInfo* item, int Money);
	void AddItemLogOnMoney(int type, CPC* src, CCharacter* des, int par1, int par2, unsigned long AuctionID,
		const __int64 in_Identity);
	void AddCITPLog(int type, CPC* src, CPC* des, CITP* itp, int par1, int par2);
};

#include "AdvancedDBLog/LogDBWorks.h"
