// CCashItemShopLogRecord: a cash item shop purchase's log record (the player, the shop NPC, the item, the cash),
// filled and inserted by CCashItemShopDB::Log. Members and names from the base build's PDB.
#pragma once
#include "EQUIPSLOTINFO.h"
#include <string>

class CPC;
class CNPC;
class IVItItem;

class CCashItemShopLogRecord
{
public:
	enum enumACTION
	{
		ACTION_NONE = 0,
		ACTION_BUY = 1,
		ACTION_BUY_COUNT = 2,
	};

	enum
	{
		MAXBYTES_IPADDRESS = 20,
	};

protected:
	enumACTION m_Action;
	int m_ServerID;
	char m_MapName[16];
	int m_AccountID;
	char m_AccountName[24];
	unsigned long m_CharacterID;
	char m_CharacterName[24];
	char m_AcceptIPaddr[MAXBYTES_IPADDRESS];
	int m_PosX;
	int m_PosY;
	unsigned long m_ItemID;
	char m_ItemName[24];
	unsigned long m_ItemCount;
	__int64 m_ItemSerial;
	EQUIPSLOTINFO m_ItemSlotInfo;
	int m_RefingLevel;
	char m_NPCName[51];
	int m_ItemCashPrice;
	int m_ViewCash;
	int m_BeforeCash;
	int m_AfterCash;

protected:
	void AlwaysDestIncNULLstrncpy(char* out_pDest, const char* in_pSrc, int in_DestSize);
	void SetPlayerIdentity(CPC* in_cpPlayer);
	void SetShopIdentity(CNPC* in_cpShopNPC);
	void SetItemIdentity(IVItItem* in_cpItem);
	void SetCashIdentity(int in_ItemCashPrice, int in_ViewCash, int in_BeforeCash, int in_AfterCash);
	std::string GetStringFromat();

public:
	CCashItemShopLogRecord();
	virtual ~CCashItemShopLogRecord();

	friend class CCashItemShopDB;
};
