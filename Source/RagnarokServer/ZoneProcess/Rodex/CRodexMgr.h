// CRoDexMgr: the mail system RODEX (ASB7, crodexmgr.cpp; the object at 0x976848, made by 0x431950). A character's mails
// are in the character database, an account's in the global one. ASB7 only. The class name is the target's, functions
// and members without one of their own are ours. The packet structures are in PCPacketHandlerRodexAsb7.inc,
// CRodexMgr.cpp and here.
#pragma once
#include "../AegisBuilds.h"

#include "../AsyncDBWork/RodexADBWorks.h"
#include "../../shared/N3RecycleObject.h"
#include "../CStoreAssistant.h"
#include <memory>
#include <string>
#include <vector>

class CPC;
class IVItItem;

namespace RODEX_SYSTEM
{
#pragma pack(push, 1)
struct PACKET_ZC_RODEX_RESULT  // 0x9f2 the zeny, 0x9f4 the items; names ours
{
	short PacketType;
	__int64 id;
	unsigned char type;
	char result;
};
struct PACKET_ZC_RODEX_WRITE_RESULT  // 0x9ed
{
	short PacketType;
	char result;  // 0: sent
};
#pragma pack(pop)

// the mail a player's NPC conversation puts together (script SetRoDex, AddItemInRoDex, SendRoDex)
class NpcMailDetail : public N3RecycleObject  // 0x68 bytes, virtual table 0x816068
{
public:
	struct ITEM  // 0x18 bytes
	{
		char refiningLevel;  // the target sends the item without it
		short count;
		int ITID;
		int slot[4];
	};
	enum { MAX_ITEM = 5 };

	// OFFSET: 0x00430357
	// FUNCTION: fn_01543
	NpcMailDetail() {}  // 0x430357
	// OFFSET: 0x0043056B
	// FUNCTION: fn_01551
	virtual ~NpcMailDetail() {}
	virtual void Init();  // 0x431efa

	std::string sender;  // +0x4
	std::string title;  // +0x1c
	std::string body;  // +0x34
	__int64 zeny;  // +0x50
	int mapID;  // +0x58
	std::vector<ITEM> items;  // +0x5c
};

class CRoDexMgr  // 0x44 bytes, virtual table 0x81607c
{
public:
	static bool CreateInstance();  // 0x431950
	static void DestroyInstance();  // 0x431b98
	static CRoDexMgr* GetObj() { return m_cpSelf; }

	bool IsUseGlobalDB() const { return m_isUseGlobalDB; }
	bool IsAttachAllowed() const { return m_isAttachAllowed; }

	// the window
	void Open(CPC* in_pPC, const __int64 in_ID, const __int64 in_ReturnedID, const __int64 in_AccountID);  // 0x43224e
	void RequestMailList(CPC* in_pPC, const __int64 in_ID, const __int64 in_ReturnedID, const __int64 in_AccountID);  // 0x432666
	void OnMailList(const unsigned long in_AID, const std::vector<CGetAllRoDex::MAIL>& in_List);  // 0x431c5a
	void OnMailListFailed(const unsigned long in_AID);  // 0x431bb0
	void Read(CPC* in_pPC, const int in_Type, const __int64 in_MailID);  // 0x43235c
	void SendMail(CPC* in_pPC, const unsigned char in_Type, const __int64 in_MailID, const char* in_Body,
		const __int64 in_Zeny, const std::vector<READ_MAIL_ITEM>& in_Items);  // 0x432450
	void Delete(CPC* in_pPC, const int in_Type, const __int64 in_MailID);  // 0x4319af
	void SendDeleted(const unsigned long in_AID, const unsigned char in_Type, const __int64 in_MailID);  // 0x431af5
	void RequestUnread(const unsigned long in_AID, const unsigned long in_GID);  // 0x431dcd
	void RequestUnreadGlobal(const unsigned long in_AID);  // 0x431e41
	void OnUnread(const unsigned long in_AID, const int in_Count);  // 0x431d13
	void OnUnreadGlobal(const unsigned long in_AID, const int in_Count);  // 0x431d70

	// taking what a mail brings
	void GetZeny(CPC* in_pPC, const unsigned char in_Type, const __int64 in_MailID);  // 0x4313be
	void RemoveZeny(CPC* in_pPC, const unsigned char in_Type, const __int64 in_MailID, const __int64 in_Zeny);  // 0x43155e
	void GiveZeny(CPC* in_pPC, const __int64 in_MailID, const __int64 in_Zeny, const unsigned char in_Type);  // 0x4316b8
	void GetItem(CPC* in_pPC, const __int64 in_MailID, const unsigned char in_Type);  // 0x430f50
	void OnBringItem(CPC* in_pPC, const CCharDBBringItemFromMail* in_pWork);  // 0x4310a1
	void OnItemsRead(CPC* in_pPC, const __int64 in_MailID, const unsigned short in_Length, const unsigned char* in_pItems,
		const unsigned char in_Type);  // 0x4311d8
	void OnItemsRemoved(CPC* in_pPC, const __int64 in_MailID, const unsigned char in_Type);  // 0x43135e
	void GetAccountItem(CPC* in_pPC, const __int64 in_MailID);  // 0x430c02
	void OnAccountItemRead(CPC* in_pPC, const __int64 in_MailID, const int in_ITID, const unsigned short in_Count);  // 0x430d3f
	void RequestRemoveItem(CPC* in_pPC, const __int64 in_MailID);  // 0x430e85
	void GiveAccountItem(CPC* in_pPC, const __int64 in_MailID, const int in_ITID, const unsigned short in_Count,
		const char* in_SenderName);  // 0x430b46

	// writing a mail
	void AddItem(CPC* in_pPC, const unsigned short in_Index, const short in_Count);  // 0x43085d
	void RemoveItem(CPC* in_pPC, const unsigned short in_Index, const short in_Count);  // 0x43253e
	void CheckReceiver(CPC* in_pPC, const char* in_Name);  // 0x4317ab
	void SendReceiver(CPC* in_pPC, const unsigned long in_GID, const char* in_Name, const short in_Job, const short in_Level);  // 0x43186a
	void Send(CPC* in_pPC, const char* in_Receiver, const __int64 in_Zeny, const char* in_Sender, const char* in_Title,
		const char* in_Body, const __int64 in_Fee, const unsigned long in_ReceiverGID);  // 0x43270c

	// an NPC's mail
	NpcMailDetail* NewNpcMail(const char* in_Sender, const char* in_Title, const char* in_Body, const __int64 in_Zeny,
		const int in_MapID);  // 0x4321e4
	void AddNpcMailItem(NpcMailDetail* in_pMail, const int in_ITID, const short in_Count, const int* in_Slot,
		const char in_RefiningLevel);  // 0x431f3c
	void SendNpcMail(NpcMailDetail* in_pMail, const unsigned long in_GID, const char* in_Name);  // 0x431fb7: the mail is gone after it

	// the zone's own mails
	// 0x432b24: a mail from the zone to a player, with in_Count of an item (in_ITID 0: none). An equipment or cash point
	// item gets a new unique number and comes alone whatever in_Count says. Without a mail if the item can't be made.
	void SendSystemMail(CPC* in_pPC, const char* in_Sender, const char* in_Title, const char* in_Body, int in_ITID, int in_Count);

	// 0x432cf4: a mail with a text only, to a player who needn't be here
	void SendMail(const char* in_Sender, const char* in_Title, const char* in_Body, int in_GID, const char* in_Name, int in_MapID);

	// The store assistants' mails (CStoreAssistant.h). in_bForced: an operator dismissed the assistant.
	// 0x432d78: the zeny a buying assistant has left
	void SendAssistantZenyBack(int in_AssistantAID, int in_GID, int in_MapID, bool in_bForced, __int64 in_Zeny);
	// 0x432f49: the items a vending assistant has left, five to a mail
	void SendAssistantItemsBack(int in_AssistantAID, int in_GID, int in_MapID, bool in_bForced,
		std::vector<CARItemPtr> in_List);
	// 0x4336fe: bought items, five to a mail; in_bTax: the receiver has paid the tax
	void SendAssistantItems(int in_AssistantAID, int in_GID, int in_MapID, std::vector<STORE_ASSISTANT_ITEM> in_List,
		bool in_bTax);
	// 0x4332c6: the zeny for sold items; in_bTax: less the tax
	void SendAssistantSales(int in_AssistantAID, int in_GID, int in_MapID, std::vector<STORE_ASSISTANT_ITEM> in_List,
		bool in_bTax);

private:
	// OFFSET: 0x00430244
	// FUNCTION: fn_01540
	CRoDexMgr() : m_NpcMailPool(100), m_isUseGlobalDB(false), m_isAttachAllowed(true), m_bOK(true) {}  // 0x430244
	virtual ~CRoDexMgr();
	bool Init();  // 0x431eb2

	N3RecycleObjectPool<NpcMailDetail> m_NpcMailPool;  // +0x4
	bool m_isUseGlobalDB;  // +0x40
	bool m_isAttachAllowed;  // +0x41
	bool m_bOK;  // +0x42
	static CRoDexMgr* m_cpSelf;  // 0x976848
};
}
