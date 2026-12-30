// The database works of the mail system RODEX (ASB7): each class is one stored procedure, taken from the pool of its
// name (CAsyncWorkRecycleObjectPoolMgr::Create). The class names are the target's (RTTI and the source files' names in
// its log), members are ours, the offsets ASB7's. ASB7 only.
#pragma once
#include "AegisBuilds.h"

#include "NAsyncWork.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "IVItItem.h"
#include "Player/Inventory/CItemDBFmtBuffer.h"
#include <string>
#include <vector>

class CPC;

namespace RODEX_SYSTEM
{
// whose mail: a character's (character database), an account's (global database), or one that came back to its sender
enum enumMAILTYPE { MAIL_NORMAL = 0, MAIL_ACCOUNT = 1, MAIL_RETURNED = 2 };

#pragma pack(push, 1)
struct READ_MAIL_ITEM  // 0x3b bytes: an item in packet 0x9eb
{
	short count;
	int ITID;
	bool isIdentified;
	bool isDamaged;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
	int reserved;  // +0x19: 0
	unsigned char type;  // CITP::GetType
	short viewID;
	short bindOnEquip;  // 1: binds when worn, 2: bound
	ITEM_RANDOM_OPTIONS randomOption;
};
#pragma pack(pop)
}

// 0x6c5875-0x6c5d70: step 1 reads a mail's items (Usp_GetItemFromRoDex), step 2 takes them from it
// (Usp_DeleteItemFromRoDex)
class CCharDBBringItemFromMail : public NAsyncWork
{
public:
	enum { STEP_READ = 1, STEP_DELETE = 2 };  // names ours

	// OFFSET: 0x006C56CF
	// FUNCTION: fn_17805
	CCharDBBringItemFromMail()
		: NAsyncWork(WORKNAME::CharDBBringItemFromMail), m_Step(0), m_Result(1), m_AID(0), m_GID(0), m_MailID(0),
		m_isReturn(false), m_WaitID(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CCharDBBringItemFromMail() {}
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID, const int in_Step,
		const bool in_isReturn);

	int GetStep() const { return m_Step; }
	int GetResult() const { return m_Result; }
	__int64 GetMailID() const { return m_MailID; }
	bool IsReturn() const { return m_isReturn; }
	const unsigned char* GetItems() const { return m_Items; }
	unsigned short GetItemLength() const { return (unsigned short)m_ItemLength; }
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	bool Read();  // 0x6c5a30
	bool Delete();  // 0x6c594b

	int m_Step;  // +0x28
	int m_Result;  // +0x2c: 0 done
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;  // +0x38
	bool m_isReturn;
	unsigned char m_Items[500];  // +0x41: the version, then the items
	SQLINTEGER m_ItemLength;  // +0x238
	unsigned int m_WaitID;  // the player's effect 0x120 waits for this answer
};

class CCharDBCheckReceiveCharName : public NAsyncWork  // Usp_CheckReceiveCharName, 0x6c5e9e
{
public:
	// OFFSET: 0x006C5D71
	// FUNCTION: fn_17819
	CCharDBCheckReceiveCharName()
		: NAsyncWork(WORKNAME::CharDBCheckReceiveCharName), m_Result(1), m_AID(0), m_ReceiverGID(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CCharDBCheckReceiveCharName() {}
	void Init(const unsigned long in_AID, const char* in_Name);

private:
	int m_Result;
	unsigned long m_AID;
	char m_Name[0x18];
	short m_Job;  // +0x48
	short m_Level;
	int m_ReceiverGID;
};

class CCharDBDeleteReturnRoDex : public NAsyncWork  // Usp_DeleteReturnRoDex, 0x6c60d6
{
public:
	// OFFSET: 0x006C5FC4
	// FUNCTION: fn_17825
	CCharDBDeleteReturnRoDex()
		: NAsyncWork(WORKNAME::CharDBDeleteReturnRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CCharDBDeleteReturnRoDex() {}
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID);

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;  // +0x38
};

// 0x6c619e-0x6c71ae: the headers of all mails after the given numbers, of the three kinds
class CGetAllRoDex : public NAsyncWork
{
public:
	enum { FLAG_ZENY = 4, FLAG_ITEM = 2, FLAG_NPC = 8 };  // FLAG_NPC: name inferred, column 7 is 0 (a mail of the zone)
	struct MAIL  // 0x50 bytes
	{
		unsigned char type;
		__int64 id;
		unsigned char flags;
		bool isRead;
		std::string sender;
		std::string title;
		int expireSecs;  // +0x44
		int value;  // +0x48: an account's mail only
	};

	// OFFSET: 0x006C6328
	// FUNCTION: fn_17835
	CGetAllRoDex()
		: NAsyncWork(WORKNAME::GetAllRoDex), m_Result(1), m_AID(0), m_GID(0), m_ID(0), m_ReturnedID(0), m_AccountID(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CGetAllRoDex();
	void Init(const unsigned long in_AID, const unsigned long in_GID, const __int64 in_ID, const __int64 in_ReturnedID,
		const __int64 in_AccountID);

private:
	// true and result 1: the statement or a row failed
	bool ReadCharacterMail();  // 0x6c6660, Usp_GetAllRoDex
	bool ReadReturnedMail();  // 0x6c6a32, Usp_GetAllReturnRodex
	bool ReadAccountMail();  // 0x6c6e08, Usp_GetAllRoDex2

	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_ID;  // +0x38
	__int64 m_ReturnedID;
	__int64 m_AccountID;
	std::vector<MAIL> m_List;  // +0x50
};

// usp_GetCntUnReadRoDex: how many mails are not read, of a character (0x6c72ae) or of an account (0x6c9307)
class CCharDBGetCntUnRead : public NAsyncWork
{
public:
	// OFFSET: 0x006C71AF
	// FUNCTION: fn_17851
	CCharDBGetCntUnRead()
		: NAsyncWork(WORKNAME::CharDBGetCntUnReadRodex), m_Result(1), m_AID(0), m_GID(0), m_Count(0) {}
	// INLINED
	virtual ~CCharDBGetCntUnRead() {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	void Init(const unsigned long in_AID, const unsigned long in_GID);

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	int m_Count;
};

class CGlobalDBGetCntUnRead : public NAsyncWork
{
public:
	// OFFSET: 0x006C9213
	// FUNCTION: fn_17913
	CGlobalDBGetCntUnRead() : NAsyncWork(WORKNAME::GlobalDBGetCntUnReadRodex), m_Result(1), m_AID(0), m_Count(0) {}
	// INLINED
	virtual ~CGlobalDBGetCntUnRead() {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	void Init(const unsigned long in_AID);

private:
	int m_Result;
	unsigned long m_AID;
	int m_Count;
};

class CCharDBRemoveZeny : public NAsyncWork  // Usp_RemoveZenyFromRoDex, 0x6c75f1
{
public:
	// OFFSET: 0x006C73A8
	// FUNCTION: fn_17857
	CCharDBRemoveZeny()
		: NAsyncWork(WORKNAME::CharDBGetRemoveZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0),
		m_isReturn(false), m_WaitID(0) {}
	// INLINED
	virtual ~CCharDBRemoveZeny() {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID, const __int64 in_Zeny,
		const bool in_isReturn);
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	__int64 m_Zeny;  // +0x40
	bool m_isReturn;
	unsigned int m_WaitID;
};

// Usp_WriteRoDexNpc: a mail from the zone (0x6c77cb-0x6c8160, 0x4f8 bytes)
class CCharDBWriteRoDexNpc : public NAsyncWork
{
public:
	// OFFSET: 0x006C77CB
	// FUNCTION: fn_17865
	CCharDBWriteRoDexNpc()
		: NAsyncWork(WORKNAME::CharDBWriteRoDexNpc), m_Result(1), m_Flags(0), m_SenderAID(0), m_SenderGID(0),
		m_ReceiverAID(0), m_ReceiverGID(0), m_Zeny(0), m_pItemBuffer(new CItemDBFmtBuffer(500)) {}
	virtual ~CCharDBWriteRoDexNpc()
	{
		if (m_pItemBuffer != NULL)
		{
			delete m_pItemBuffer;
			m_pItemBuffer = NULL;
		}
	}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();

	void Init(const unsigned long in_ReceiverGID, const char* in_ReceiverName, const __int64 in_Zeny,
		const char* in_Sender, const int in_MapID, const char* in_Title, const char* in_Body);
	CItemDBFmtBuffer& GetItemBuffer() { return *m_pItemBuffer; }
	void AddLogItem(const CRoDexLogDB::ITEM& in_Item);  // 0x6c79e2

private:
	enum { FLAG_ZENY = 2, FLAG_ITEM = 4, FLAG_NPC = 8 };  // names ours; Operate clears FLAG_NPC

	unsigned int m_WaitID;  // 0: nothing waits for it
	int m_Result;  // +0x2c: 0 done
	unsigned char m_Flags;  // +0x30: what the mail brings
	__int64 m_MailID;  // +0x38
	int m_SenderAID;  // +0x40: 0
	int m_SenderGID;
	unsigned long m_ReceiverAID;  // +0x48
	unsigned long m_ReceiverGID;
	int m_MapID;  // +0x50: the receiver's map, for the log
	__int64 m_Zeny;  // +0x58
	char m_ReceiverName[0x18];  // +0x60
	char m_unknown78[0x18];  // +0x78: not used here; CCharDBWriteRoDex has the sender's name there
	char m_SenderName[0x18];  // +0x90
	char m_Title[0x33];  // +0xa8
	char m_Body[0x3e9];  // +0xdb
	CItemDBFmtBuffer* m_pItemBuffer;  // +0x4c4: version, then the items
	TIMESTAMP_STRUCT m_SendTime;  // +0x4c8
	TIMESTAMP_STRUCT m_ExpireTime;  // +0x4d8
	std::vector<CRoDexLogDB::ITEM> m_ItemList;  // +0x4e8: the same items, for the log
};

// Usp_WriteRoDexStoreAssistant: what a store assistant sends (0x6c8183-0x6c8910, 0x4b8 bytes)
class CCharDBWriteRoDexStoreAssistant : public NAsyncWork
{
public:
	// OFFSET: 0x006C8183
	// FUNCTION: fn_17877
	CCharDBWriteRoDexStoreAssistant()
		: NAsyncWork(WORKNAME::CharDBWriteRoDexStoreAssistant), m_Result(1), m_AssistantAID(0), m_Zeny(0), m_ReceiverGID(0),
		m_pItemBuffer(new CItemDBFmtBuffer(500))
	{
		m_ReceiverName[0] = 0;
	}
	// OFFSET: 0x006C8224
	// FUNCTION: fn_17878
	virtual ~CCharDBWriteRoDexStoreAssistant()
	{
		if (m_pItemBuffer != NULL)
		{
			delete m_pItemBuffer;
			m_pItemBuffer = NULL;
		}
	}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();

	void Init(const int in_AssistantAID, const int in_ReceiverGID, const int in_MapID, const char* in_Title);
	void SetBody(const char* in_Body);  // 0x6c83aa
	void SetZeny(const __int64 in_Zeny);  // 0x6c83c8
	CItemDBFmtBuffer& GetItemBuffer() { return *m_pItemBuffer; }
	void AddLogItem(const CRoDexLogDB::ITEM& in_Item);  // 0x6c82bc; a mail about a sale has only these

private:
	int m_Result;  // +0x28: 0 done
	__int64 m_MailID;  // +0x30
	int m_MapID;  // +0x38: for the log
	int m_AssistantAID;  // +0x3c: written only
	__int64 m_Zeny;  // +0x40
	int m_ReceiverGID;  // +0x48
	unsigned int m_ReceiverAID;  // +0x4c: from the database
	char m_ReceiverName[0x18];  // +0x50
	char m_Title[0x33];  // +0x68
	char m_Body[0x3e9];  // +0x9b
	CItemDBFmtBuffer* m_pItemBuffer;  // +0x484: version, then the items
	TIMESTAMP_STRUCT m_SendTime;  // +0x488
	TIMESTAMP_STRUCT m_ExpireTime;  // +0x498
	std::vector<CRoDexLogDB::ITEM> m_ItemList;  // +0x4a8: for the log
};

class CGlobalDBDeleteRoDex : public NAsyncWork  // Usp_DeleteRoDex of an account's mail, 0x6c9149
{
public:
	// OFFSET: 0x006C9043
	// FUNCTION: fn_17907
	CGlobalDBDeleteRoDex() : NAsyncWork(WORKNAME::GlobalDBDeleteRoDex), m_Result(1), m_AID(0), m_MailID(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CGlobalDBDeleteRoDex() {}
	void Init(const __int64 in_MailID, const unsigned long in_AID);

private:
	int m_Result;
	unsigned long m_AID;
	__int64 m_MailID;  // +0x30
};

class CGlobalDBGetItem : public NAsyncWork  // Usp_GetItemFromRoDex2, 0x6c966a
{
public:
	// OFFSET: 0x006C9401
	// FUNCTION: fn_17919
	CGlobalDBGetItem()
		: NAsyncWork(WORKNAME::GlobalDBGetItemFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_ITID(0), m_Count(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CGlobalDBGetItem();
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID);
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	int m_ITID;  // +0x40
	unsigned short m_Count;
	unsigned int m_WaitID;
};

class CCharDBGetZeny : public NAsyncWork  // Usp_GetZenyFromRoDex, 0x6c9a2f
{
public:
	// OFFSET: 0x006C97BF
	// FUNCTION: fn_17926
	CCharDBGetZeny()
		: NAsyncWork(WORKNAME::CharDBGetZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0), m_WaitID(0),
		m_isReturn(false) {}
	// INLINED
	virtual ~CCharDBGetZeny() {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID, const bool in_isReturn);
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	__int64 m_Zeny;  // +0x40
	unsigned int m_WaitID;
	bool m_isReturn;
};

class CCharDBDeleteRoDex : public NAsyncWork  // Usp_DeleteRoDex of a character's mail, 0x6c9cfb
{
public:
	// OFFSET: 0x006C9C2C
	// FUNCTION: fn_17932
	CCharDBDeleteRoDex()
		: NAsyncWork(WORKNAME::CharDBDeleteRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CCharDBDeleteRoDex() {}
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID);

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
};

class CGlobalDBGetZeny : public NAsyncWork  // Usp_GetZenyFromRoDex2, 0x6ca026
{
public:
	// OFFSET: 0x006C9DC3
	// FUNCTION: fn_17936
	CGlobalDBGetZeny()
		: NAsyncWork(WORKNAME::GlobalDBGetZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0), m_WaitID(0) {}
	// INLINED
	virtual ~CGlobalDBGetZeny() {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID);
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	__int64 m_Zeny;
	unsigned int m_WaitID;
};

class CGlobalDBReadRoDex : public NAsyncWork  // Usp_ReadRoDex2, 0x6ca555
{
public:
	// OFFSET: 0x006CA2B5
	// FUNCTION: fn_17944
	CGlobalDBReadRoDex()
		: NAsyncWork(WORKNAME::GlobalDBReadRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CGlobalDBReadRoDex();
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID);

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	__int64 m_Zeny;
	char m_Body[0x3e9];  // +0x48
	std::vector<RODEX_SYSTEM::READ_MAIL_ITEM> m_Items;  // +0x434
};

class CCharDBReadRoDex : public NAsyncWork  // Usp_ReadRoDex, 0x6cab5b
{
public:
	// OFFSET: 0x006CA7A4
	// FUNCTION: fn_17957
	CCharDBReadRoDex()
		: NAsyncWork(WORKNAME::CharDBReadRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0), m_isReturn(false) {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	virtual ~CCharDBReadRoDex() {}
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID, const bool in_isReturn);

private:
	// 0x6ca8bf: the items for the client; an unknown one ends the list
	static void GetItems(const unsigned char* in_pItems, const unsigned short in_Length,
		std::vector<RODEX_SYSTEM::READ_MAIL_ITEM>* out_pItems, const int in_Version);

	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	__int64 m_Zeny;
	bool m_isReturn;
	char m_Body[0x3e9];  // +0x49
	unsigned char m_Items[0x1f4];  // +0x432: the version, then the items
	SQLINTEGER m_ItemLength;  // +0x628
};

// Usp_WriteRoDex: a mail from a player (0x6cae2a-0x6cb833)
class CCharDBWriteRoDex : public NAsyncWork
{
public:
	// OFFSET: 0x006CAE2A
	// FUNCTION: fn_17964
	CCharDBWriteRoDex()
		: NAsyncWork(WORKNAME::CharDBWriteRoDex), m_Result(1), m_Flags(0), m_AID(0), m_GID(0), m_ReceiverAID(0),
		m_ReceiverGID(0), m_Zeny(0), m_pItemBuffer(new CItemDBFmtBuffer(500)) {}
	virtual ~CCharDBWriteRoDex()
	{
		if (m_pItemBuffer != NULL)
		{
			delete m_pItemBuffer;
			m_pItemBuffer = NULL;
		}
	}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();

	void Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_ReceiverGID,
		const char* in_ReceiverName, const char* in_Sender, const __int64 in_Zeny, const int in_MapID, const char* in_Title,
		const char* in_Body);
	CItemDBFmtBuffer& GetItemBuffer() { return *m_pItemBuffer; }
	void AddLogItem(const CRoDexLogDB::ITEM& in_Item);
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	enum { FLAG_ZENY = 2, FLAG_ITEM = 4 };

	unsigned int m_WaitID;  // +0x28
	int m_Result;
	unsigned char m_Flags;
	__int64 m_MailID;  // +0x38
	unsigned long m_AID;
	unsigned long m_GID;
	unsigned long m_ReceiverAID;  // +0x48
	unsigned long m_ReceiverGID;
	int m_MapID;
	__int64 m_Zeny;  // +0x58
	char m_TypedName[0x18];  // +0x60: the receiver as the player wrote it
	char m_SenderName[0x18];  // +0x78
	char m_ReceiverName[0x18];  // +0x90: as the database has it
	char m_Title[0x33];  // +0xa8
	char m_Body[0x3e9];  // +0xdb
	CItemDBFmtBuffer* m_pItemBuffer;  // +0x4c4: version, then the items
	TIMESTAMP_STRUCT m_SendTime;  // +0x4c8
	TIMESTAMP_STRUCT m_ExpireTime;
	std::vector<CRoDexLogDB::ITEM> m_ItemList;  // +0x4e8: the same items, for the log
};

class CGlobalDBRemoveItem : public NAsyncWork  // Usp_RemoveItemFromRoDex3, 0x6cbb4c
{
public:
	// OFFSET: 0x006CB834
	// FUNCTION: fn_17970
	CGlobalDBRemoveItem()
		: NAsyncWork(WORKNAME::GlobalDBRemoveItemFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_ITID(0), m_Count(0) {}
	// OFFSET: 0x006CB8A5
	// FUNCTION: fn_17971
	virtual ~CGlobalDBRemoveItem() {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID, const int in_MapID,
		const char* in_MapName);
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	int m_ITID;  // +0x40
	unsigned short m_Count;
	char m_SenderName[0x14];  // +0x46
	unsigned int m_WaitID;  // +0x5c
	int m_MapID;
	std::string m_MapName;  // +0x64
};

class CGlobalDBRemoveZeny : public NAsyncWork  // Usp_RemoveZenyFromRoDex3, 0x6cc044
{
public:
	// OFFSET: 0x006CBD90
	// FUNCTION: fn_17977
	CGlobalDBRemoveZeny()
		: NAsyncWork(WORKNAME::GlobalDBRemoveZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0),
		m_WaitID(0) {}
	// OFFSET: 0x006CBE05
	// FUNCTION: fn_17978
	virtual ~CGlobalDBRemoveZeny() {}
	virtual void Reset();
	virtual bool Operate();
	virtual void Answer();
	void Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID, const __int64 in_Zeny,
		const int in_MapID, const char* in_MapName);
	unsigned int GetWaitID() const { return m_WaitID; }

private:
	int m_Result;
	unsigned long m_AID;
	unsigned long m_GID;
	__int64 m_MailID;
	__int64 m_Zeny;  // +0x40
	int m_MapID;
	std::string m_MapName;  // +0x4c
	unsigned int m_WaitID;  // +0x64
};
