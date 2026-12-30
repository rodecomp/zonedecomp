// CRodexMgr (ASB7, see the header).
#include "PC.h"
#include "CRodexMgr.h"
#include "CImitationInventory.h"

#include "AmpLogonPermit.h"
#include "AsyncDBWork/NAsyncWork.h"
#include "CharacterMgr.h"
#include "CInstantVar.h"
#include "CRecycleARItemMgr.h"
#include "CStoreAssistant.h"
#include "CVarLenPacketPtr.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "ItemLog.h"
#include "MapRes.h"
#include "Player/Inventory/CItemDBFmtBuffer.h"
#include "UIDGenerator.h"
#include "ZoneEnums.h"
#include "NCriticalErrorLog.h"
#include <memory>
#include <stdio.h>
#include <string>

namespace
{
const int EFFECT_WAIT = 0x120;  // EFST_NOACTION_WAIT: an answer of the database is on its way
const int EFFECT_WAIT_TIME = 40000;
const int EFFECT_SENT = 824;  // EFST_DAILYSENDMAILCNT: the day of the last mail
const int EFFECT_UNREAD = 993;  // EFST_GET_CNT_UNREAD_RODEX_CHARDB: until the mails are counted again
const int EFFECT_UNREAD_GLOBAL = 994;
const CInstantVar::enumVAR INSTANTVAR_MAILLIST = (CInstantVar::enumVAR)0x7a;  // name ours: the list is being read or sent
const int MONOPOLY_RODEX = 4;
const int SCHEDULER_MAILLIST = 0x82;
const short ITEM_DB_FORMAT = 6;
#define SOURCE_FILE "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\crodexmgr.cpp"

enum { ASSISTANT_MAIL_ITEM_COUNT = 5 };
enum { ITEMLOG_MAIL_FEE = 0x44, ITEMLOG_MAIL_CASHITEM = 0x39 };  // names ours

#pragma pack(push, 1)
struct PACKET_ZC_RODEX_LIST  // 0xb5f, then the entries; names of all of these ours
{
	short PacketType;
	short PacketLength;
	bool isEnd;
};
struct RODEX_LIST_ENTRY  // 0x2d bytes, then the title with its 0
{
	unsigned char type;
	__int64 id;
	bool isRead;
	unsigned char flags;
	char sender[24];
	int expireSecs;
	short titleLength;
	int value;
};
struct PACKET_ZC_RODEX_LIST_FAILED  // 0xac3
{
	short PacketType;
};
struct PACKET_ZC_RODEX_READ  // 0x9eb, then the text and the items
{
	short PacketType;
	short PacketLength;
	unsigned char type;
	__int64 id;
	short bodyLength;
	__int64 zeny;
	unsigned char itemCount;
};
struct PACKET_ZC_RODEX_DELETE  // 0x9f6
{
	short PacketType;
	unsigned char type;
	__int64 id;
};
struct PACKET_ZC_RODEX_UNREAD  // 0x9e7
{
	short PacketType;
	bool isUnread;
};
struct PACKET_ZC_RODEX_ADD_ITEM  // 0xa05
{
	short PacketType;
	char result;
	unsigned short index;
	short count;
	int ITID;
	unsigned char type;
	bool isIdentified;
	bool isDamaged;
	unsigned char refiningLevel;
	int slot[4];
	ITEM_RANDOM_OPTION randomOption[MAX_ITEM_RANDOM_OPTION];
	short weight;
	bool isFavorite;
	int location;
};
struct PACKET_ZC_RODEX_REMOVE_ITEM  // 0xa07
{
	short PacketType;
	char result;
	unsigned short index;
	short count;
	short weight;
};
struct PACKET_ZC_RODEX_RECEIVER  // 0xa51
{
	short PacketType;
	int GID;
	short job;
	short level;
	char name[24];
};
struct PACKET_ZC_DELETE_ITEM  // 0x7fa
{
	short PacketType;
	short DeleteType;
	short Index;
	short Count;
};
#pragma pack(pop)

// CVarLenPacketPtr with a constructor of its own: 0x430108, 0x43014a (name ours). RESERVE: the whole room.
template <class T, int RESERVE>
class CMailPacketPtr
{
public:
	CMailPacketPtr();
	T* operator->() { return reinterpret_cast<T*>(&m_Vector[0]); }
	operator char*() { return &m_Vector[0]; }
	void add(const char* in_pData, const int in_Length) { m_Vector.insert(m_Vector.end(), in_pData, in_pData + in_Length); }
	int size() const { return (int)m_Vector.size(); }

private:
	std::vector<char> m_Vector;
};
template <class T, int RESERVE>
CMailPacketPtr<T, RESERVE>::CMailPacketPtr() : m_Vector(sizeof(T))
{
	m_Vector.reserve(RESERVE);
}

// the number as the client's item links have it
// OFFSET: 0x004318A4
// FUNCTION: fn_01575
std::string GetBase62(int in_Value)  // 0x4318a4
{
	const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
	int value = in_Value;
	std::vector<char> text;
	do  // a number under 62 gets a 0 in front
	{
		text.push_back(digits[value % 62]);
		value /= 62;
	} while (value >= 62);
	text.push_back(digits[value]);
	std::string result = "";
	for (size_t i = 0; i < text.size(); ++i)
	{
		const char digit = text[text.size() - 1 - i];
		result.push_back(digit);
	}
	return result;
}

// OFFSET: 0x004325E5
// FUNCTION: fn_01597
void SendReceiverPacket(CPC* in_pPC, const unsigned long in_GID, const short in_Job, const short in_Level, const char* in_Name)  // 0x4325e5
{
	PACKET_ZC_RODEX_RECEIVER packet = { 0 };
	packet.PacketType = 0xa51;
	packet.GID = in_GID;
	packet.job = in_Job;
	packet.level = in_Level;
	const int length = strlen(in_Name) + 1;
	strcpy_s(packet.name, length > (int)sizeof(packet.name) ? (int)sizeof(packet.name) : length, in_Name);
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}
}

// the mail list in parts, 32 mails every 100 ms; the class name is the target's
class CTask_GetAllRodex : public ActorScheduler::CTask  // 0x20 bytes, virtual table 0x81635c
{
public:
	// OFFSET: 0x0043027F
	// FUNCTION: fn_01541
	CTask_GetAllRodex(const std::vector<CGetAllRoDex::MAIL>& in_List)  // 0x43027f
		: CTask(SCHEDULER_MAILLIST, timeGetTime()), m_List(in_List), m_Sent(0), m_Count(m_List.size()) {}
	// OFFSET: 0x004304C2
	// FUNCTION: fn_01548
	virtual ~CTask_GetAllRodex() {}
	virtual bool operator()(CActor* in_cpActor);

private:
	enum { MAX_MAIL = 32 };
	const std::vector<CGetAllRoDex::MAIL> m_List;  // +0xc
	int m_Sent;  // +0x18
	const int m_Count;  // +0x1c
};

// OFFSET: 0x0043060D
// FUNCTION: fn_01553
bool CTask_GetAllRodex::operator()(CActor* in_cpActor)  // 0x43060d
{
	if (in_cpActor->GetType() != PC_TYPE)
		return true;
	CPC* const pc = static_cast<CPC*>(in_cpActor);
	if (!pc->IsValid())
		return true;
	if (pc->GetMapRes() == NULL)
		return true;
	const int remaining = m_Count - m_Sent;
	const int count = remaining > MAX_MAIL ? MAX_MAIL : remaining;
	CMailPacketPtr<PACKET_ZC_RODEX_LIST, sizeof(PACKET_ZC_RODEX_LIST) + 10000> packet;
	packet->PacketType = 0xb5f;
	for (int i = 0; i < count; ++i)
	{
		const CGetAllRoDex::MAIL& mail = m_List[m_Sent + i];
		RODEX_LIST_ENTRY entry;
		entry.type = mail.type;
		entry.isRead = mail.isRead;
		entry.id = mail.id;
		entry.flags = mail.flags;
		entry.expireSecs = mail.expireSecs;
		entry.value = mail.value;
		entry.titleLength = (short)(mail.title.length() + 1);
		strncpy_s(entry.sender, sizeof(entry.sender), mail.sender.c_str(), _TRUNCATE);
		packet.add((const char*)&entry, sizeof(entry));
		packet.add(mail.title.c_str(), mail.title.length() + 1);
	}
	packet->isEnd = remaining <= MAX_MAIL;
	packet->PacketLength = (short)packet.size();
	pc->Send(packet->PacketLength, packet);
	if (packet->isEnd)
	{
		pc->m_InstantVar(INSTANTVAR_MAILLIST, 0);
		return true;
	}
	m_Sent += count;
	m_Time = timeGetTime() + 100;
	return false;
}

// While a mail's zeny or items move, nothing else of this kind may start (type 4). The class name is the target's.
class CAmpRoDexPermit : public CAsyncMonopolyProcess
{
public:
	// OFFSET: 0x004105A9
	// FUNCTION: fn_00611
	CAmpRoDexPermit(CPC* in_pPC) : CAsyncMonopolyProcess(MONOPOLY_RODEX), m_pPC(in_pPC) {}  // 0x4105a9
	virtual ~CAmpRoDexPermit();
	// FOLDED: fn_00607
	virtual bool operator()() { return m_pPC->GetErrorCount() < 4; }

private:
	CPC* m_pPC;
};

CAmpRoDexPermit::~CAmpRoDexPermit()
{
}

namespace RODEX_SYSTEM
{
CRoDexMgr* CRoDexMgr::m_cpSelf = NULL;

// OFFSET: 0x00430476
// FUNCTION: fn_01546
CRoDexMgr::~CRoDexMgr()
{
}

// OFFSET: 0x00431EFA
// FUNCTION: fn_01589
void NpcMailDetail::Init()
{
	sender.clear();
	title.clear();
	body.clear();
	items.clear();
	zeny = 0;
	mapID = 0;
}

// OFFSET: 0x0043085D
// FUNCTION: fn_01560
void CRoDexMgr::AddItem(CPC* in_pPC, const unsigned short in_Index, const short in_Count)
{
	PACKET_ZC_RODEX_ADD_ITEM packet;
	memset(&packet, 0, sizeof(packet));
	packet.PacketType = 0xa05;
	packet.index = in_Index;
	packet.count = in_Count;
	if (in_pPC->m_pcitemInventoryMgr.m_writeMail.GetSize() >= NpcMailDetail::MAX_ITEM)
		packet.result = 3;
	else
	{
		if (in_pPC->m_pcitemInventoryMgr.IsSwapEquipItem(in_Index, true))
			return;
		IVItItem* const equiped = in_pPC->m_pcitemInventoryMgr.SearchItem(4, in_Index);
		if (equiped != NULL)
		{
			const ITEMID ITID = equiped->m_ID;
			CITP* const itp = g_itpMgr.GetITP(ITID);
			if (itp != NULL)
			{
				if (TYPE_ARROW == itp->GetType() || TYPE_AMMO == itp->GetType() || TYPE_THROWWEAPON == itp->GetType()
					|| TYPE_CANNONBALL == itp->GetType())
				{
					IVItItem* const arrow = in_pPC->m_pcitemInventoryMgr.GetEquipedArrow();
					if (arrow != NULL && ITID == arrow->m_ID)
					{
						in_pPC->SendZCMsg(0xaee);
						return;
					}
				}
			}
		}
		IVItItem* const item = in_pPC->m_pcitemInventoryMgr.SearchItem(0, in_Index);
		if (item == NULL)
			return;
		CITP* const itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL)
			return;
		if (item->m_isBind || item->m_hire_expire_date > 0 || (item->IsMovable() & 0x20) != 0)
			packet.result = 4;
		else
		{
			const int added = in_pPC->m_pcitemInventoryMgr.AddWriteMail(in_Index, in_Count, item->GetCount(), in_Count * itp->m_weight);
			if (added == CPCTemporaryWriteMail::ADD_OK)
			{
				packet.result = 0;
				packet.ITID = item->m_ID;
				packet.isIdentified = item->m_isIdentified;
				packet.isFavorite = item->m_isFavorite;
				packet.type = (unsigned char)itp->GetType();
				packet.weight = (short)(in_pPC->m_pcitemInventoryMgr.m_writeMail.GetWeight() / 10);
				if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
				{
					packet.isDamaged = static_cast<IVItEquipItem*>(item)->m_isDamaged;
					packet.refiningLevel = item->GetRefiningLevel();
					memcpy_s(packet.slot, sizeof(packet.slot), &item->m_slotInfo, sizeof(item->m_slotInfo));
					*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(packet.randomOption) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(item->m_randomOption);
					packet.location = itp->GetLocation(in_pPC->m_characterInfo.job);
				}
				else
				{
					packet.isDamaged = false;
					packet.refiningLevel = 0;
					// 0x430a53: the item's own slots here too (a potion's or a weapon's maker)
					memcpy_s(packet.slot, sizeof(packet.slot), &item->m_slotInfo, sizeof(item->m_slotInfo));
				}
			}
			else
				packet.result = added != CPCTemporaryWriteMail::ADD_WEIGHT ? 2 : 1;
		}
	}
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00430B46
// FUNCTION: fn_01562
void CRoDexMgr::GiveAccountItem(CPC* in_pPC, const __int64 in_MailID, const int in_ITID, const unsigned short in_Count,
	const char* in_SenderName)
{
	CITP* const itp = g_itpMgr.GetITP(in_ITID);
	PACKET_ZC_RODEX_RESULT packet;
	packet.type = MAIL_ACCOUNT;
	packet.PacketType = 0x9f4;
	packet.id = in_MailID;
	packet.result = 0;
	if (itp->GetType() == TYPE_CASH_POINT_ITEM)
		in_pPC->m_pcitemInventoryMgr.AddCashPointItems(in_ITID, in_Count, in_SenderName, ITEMLOG_MAIL_CASHITEM);
	else if (in_pPC->m_pcitemInventoryMgr.UpdateBodyItemCount(in_ITID, in_Count, 0xc, true) == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(SOURCE_FILE, 0x6a5, "BringItemFromMail -> Add Item(%d) cnt(%d)", in_ITID, in_Count);
		packet.result = 1;
	}
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00430C02
// FUNCTION: fn_01563
void CRoDexMgr::GetAccountItem(CPC* in_pPC, const __int64 in_MailID)
{
	if (!in_pPC->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) CAmpRoDexPermit(in_pPC))))
	{
		PACKET_ZC_RODEX_RESULT packet = { 0x9f4, in_MailID, MAIL_ACCOUNT, 2 };
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GlobalDBGetItemFromRoDex);
	CGlobalDBGetItemFromRoDex* const item = static_cast<CGlobalDBGetItemFromRoDex*>(work.Get());
	if (item != NULL)
	{
		item->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID());
		in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, item->GetWaitID(), timeGetTime(), 0, 0);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
	else
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
}

// OFFSET: 0x00430D3F
// FUNCTION: fn_01564
void CRoDexMgr::OnAccountItemRead(CPC* in_pPC, const __int64 in_MailID, const int in_ITID, const unsigned short in_Count)
{
	std::vector<CImitationInventory::lcItem> items;
	for (unsigned int i = 1; i <= in_Count; ++i)
	{
		CImitationInventory::lcItem entry;
		entry.UniqueID = 0;
		entry.HireExpireDate = 0;
		entry.MakerGID = 0;
		entry.ITID = in_ITID;
		entry.Count = 1;
		CITP* const itp = g_itpMgr.GetITP(in_ITID);
		if (g_itpMgr.GetInventoryItemType(in_ITID) == INVENTORYITEMTYPE_EQUIPITEM
			|| itp != NULL && itp->GetType() == TYPE_CASH_POINT_ITEM)
			entry.UniqueID = CUIDGenerator::GetObj()->Get();
		items.push_back(entry);
	}
	const int maxItemCount = in_pPC->m_pcitemInventoryMgr.m_BodyItemExtendSize + 100;
	if (CImitationInventory(in_pPC->m_pcitemInventoryMgr, in_pPC->GetBodyMaxItemWeight(), maxItemCount, items).GetResult() != CImitationInventory::RESULT_OK)
	{
		PACKET_ZC_RODEX_RESULT packet = { 0x9f4, in_MailID, MAIL_ACCOUNT, 2 };
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
	else
		RequestRemoveItem(in_pPC, in_MailID);
}

// OFFSET: 0x00430E85
// FUNCTION: fn_01565
void CRoDexMgr::RequestRemoveItem(CPC* in_pPC, const __int64 in_MailID)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GlobalDBRemoveItemFromRoDex);
	CGlobalDBRemoveItemFromRoDex* const item = static_cast<CGlobalDBRemoveItemFromRoDex*>(work.Get());
	if (item != NULL)
	{
		item->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_pPC->GetMapID(), in_pPC->GetMapName());
		in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, item->GetWaitID(), timeGetTime(), 0, 0);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
	else
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
}

// OFFSET: 0x00430F50
// FUNCTION: fn_01566
void CRoDexMgr::GetItem(CPC* in_pPC, const __int64 in_MailID, const unsigned char in_Type)
{
	if (!in_pPC->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) CAmpRoDexPermit(in_pPC))))
	{
		PACKET_ZC_RODEX_RESULT packet = { 0x9f4, in_MailID, in_Type, 1 };
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBBringItemFromMail);
	CCharDBBringItemFromMail* const item = static_cast<CCharDBBringItemFromMail*>(work.Get());
	if (item != NULL)
	{
		item->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), CCharDBBringItemFromMail::STEP_READ,
			in_Type == MAIL_RETURNED);
		CAsyncWorkMgr::GetObj()->Request(work);
		in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, item->GetWaitID(), timeGetTime(), 0, 0);
	}
	else
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
}

// OFFSET: 0x004310A1
// FUNCTION: fn_01567
void CRoDexMgr::OnBringItem(CPC* in_pPC, const CCharDBBringItemFromMail* in_pWork)
{
	if (in_pWork->GetStep() == CCharDBBringItemFromMail::STEP_READ)
	{
		const unsigned char type = in_pWork->IsReturn() > 0 ? MAIL_RETURNED : MAIL_NORMAL;
		if (in_pWork->GetResult() == 0)
			OnItemsRead(in_pPC, in_pWork->GetMailID(), in_pWork->GetItemLength(), in_pWork->GetItems(), type);
		else
		{
			PACKET_ZC_RODEX_RESULT packet = { 0x9f4, in_pWork->GetMailID(), type, 1 };
			in_pPC->Send(sizeof(packet), (const char*)&packet);
			in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
			NCriticalErrorLog::GetObj()->WriteFmt(SOURCE_FILE, 0x4aa, "Failed BringItemFromMail step1 -> Reason(%d)", in_pWork->GetResult());
		}
	}
	else if (in_pWork->GetStep() == CCharDBBringItemFromMail::STEP_DELETE)
	{
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		const unsigned char type = in_pWork->IsReturn() > 0 ? MAIL_RETURNED : MAIL_NORMAL;
		if (in_pWork->GetResult() == 0)
			OnItemsRemoved(in_pPC, in_pWork->GetMailID(), type);
		else
		{
			in_pPC->m_pcitemInventoryMgr.ResetReadMail();
			PACKET_ZC_RODEX_RESULT packet = { 0x9f4, in_pWork->GetMailID(), type, 1 };
			in_pPC->Send(sizeof(packet), (const char*)&packet);
			NCriticalErrorLog::GetObj()->WriteFmt(SOURCE_FILE, 0x4c1, "Failed BringItemFromMail step2 -> Reason(%d)", in_pWork->GetResult());
		}
	}
}

// OFFSET: 0x004311D8
// FUNCTION: fn_01568
void CRoDexMgr::OnItemsRead(CPC* in_pPC, const __int64 in_MailID, const unsigned short in_Length,
	const unsigned char* in_pItems, const unsigned char in_Type)
{
	in_pPC->m_pcitemInventoryMgr.ResetReadMail();
	if (!in_pPC->m_pcitemInventoryMgr.LoadMailItem(in_Length, in_pItems))
	{
		PACKET_ZC_RODEX_RESULT packet;
		packet.PacketType = 0x9f4;
		packet.type = in_Type;
		packet.id = in_MailID;
		packet.result = 1;
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		in_pPC->m_pcitemInventoryMgr.ResetReadMail();
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		return;
	}
	const int result = in_pPC->m_pcitemInventoryMgr.CheckReadMail();
	if (result != 0)
	{
		PACKET_ZC_RODEX_RESULT packet;
		packet.PacketType = 0x9f4;
		packet.type = in_Type;
		packet.id = in_MailID;
		packet.result = (char)result;
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		in_pPC->m_pcitemInventoryMgr.ResetReadMail();
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		return;
	}
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBBringItemFromMail);
	CCharDBBringItemFromMail* const item = static_cast<CCharDBBringItemFromMail*>(work.Get());
	if (item == NULL)
	{
		PACKET_ZC_RODEX_RESULT packet;
		packet.PacketType = 0x9f4;
		packet.type = in_Type;
		packet.id = in_MailID;
		packet.result = 2;
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		in_pPC->m_pcitemInventoryMgr.ResetReadMail();
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		return;
	}
	item->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), CCharDBBringItemFromMail::STEP_DELETE,
		in_Type == MAIL_RETURNED);
	CAsyncWorkMgr::GetObj()->Request(work);
	in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, item->GetWaitID(), timeGetTime(), 0, 0);
}

// OFFSET: 0x0043135E
// FUNCTION: fn_01569
void CRoDexMgr::OnItemsRemoved(CPC* in_pPC, const __int64 in_MailID, const unsigned char in_Type)
{
	in_pPC->m_pcitemInventoryMgr.MoveReadMailToBody(in_MailID);
	PACKET_ZC_RODEX_RESULT packet = { 0x9f4, in_MailID, in_Type, 0 };
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x004313BE
// FUNCTION: fn_01570
void CRoDexMgr::GetZeny(CPC* in_pPC, const unsigned char in_Type, const __int64 in_MailID)
{
	if (!in_pPC->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) CAmpRoDexPermit(in_pPC))))
	{
		PACKET_ZC_RODEX_RESULT packet = { 0 };
		packet.PacketType = 0x9f2;
		packet.result = 1;
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	if (in_Type == MAIL_ACCOUNT)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GlobalDBGetZenyFromRoDex);
		CGlobalDBGetZenyFromRoDex* const zeny = static_cast<CGlobalDBGetZenyFromRoDex*>(work.Get());
		if (zeny != NULL)
		{
			zeny->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID());
			CAsyncWorkMgr::GetObj()->Request(work);
			in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, zeny->GetWaitID(), timeGetTime(), 0, 0);
		}
		else
			in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBGetZenyFromRoDex);
		CCharDBGetZenyFromRoDex* const zeny = static_cast<CCharDBGetZenyFromRoDex*>(work.Get());
		if (zeny != NULL)
		{
			zeny->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_Type == MAIL_RETURNED);
			CAsyncWorkMgr::GetObj()->Request(work);
			in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, zeny->GetWaitID(), timeGetTime(), 0, 0);
		}
		else
			in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
}

// OFFSET: 0x0043155E
// FUNCTION: fn_01571
void CRoDexMgr::RemoveZeny(CPC* in_pPC, const unsigned char in_Type, const __int64 in_MailID, const __int64 in_Zeny)
{
	if (in_Type == MAIL_ACCOUNT)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GlobalDBRemoveZenyFromRoDex);
		CGlobalDBRemoveZenyFromRoDex* const zeny = static_cast<CGlobalDBRemoveZenyFromRoDex*>(work.Get());
		if (zeny != NULL)
		{
			zeny->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_Zeny, in_pPC->GetMapID(), in_pPC->GetMapName());
			CAsyncWorkMgr::GetObj()->Request(work);
			in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, zeny->GetWaitID(), timeGetTime(), 0, 0);
		}
		else
			in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBGetRemoveZenyFromRoDex);
		CCharDBRemoveZenyFromRoDex* const zeny = static_cast<CCharDBRemoveZenyFromRoDex*>(work.Get());
		if (zeny != NULL)
		{
			zeny->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_Zeny, in_Type == MAIL_RETURNED);
			CAsyncWorkMgr::GetObj()->Request(work);
			in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, zeny->GetWaitID(), timeGetTime(), 0, 0);
		}
		else
			in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
}

// OFFSET: 0x004316B8
// FUNCTION: fn_01572
void CRoDexMgr::GiveZeny(CPC* in_pPC, const __int64 in_MailID, const __int64 in_Zeny, const unsigned char in_Type)
{
	PACKET_ZC_RODEX_RESULT packet;
	packet.PacketType = 0x9f2;
	packet.type = in_Type;
	packet.id = in_MailID;
	packet.result = 0;
	in_pPC->Send(sizeof(packet), (const char*)&packet);
	in_pPC->AddMoney((int)in_Zeny);
	AEGIS_ADDITEMLOG(ITEMLOG_MAIL_RECEIVE, in_pPC, NULL, NULL, (int)in_Zeny, 0, in_MailID, "", 0);
}

// OFFSET: 0x004317AB
// FUNCTION: fn_01573
void CRoDexMgr::CheckReceiver(CPC* in_pPC, const char* in_Name)
{
	if (strcmp(in_pPC->GetNamePtr(), in_Name) == 0)
	{
		in_pPC->SetMailWriteState(CPC::MAILWRITE_RECEIVER_OK);
		SendReceiverPacket(in_pPC, in_pPC->GetCharacterID(), in_pPC->m_characterInfo.job, in_pPC->m_characterInfo.clevel, in_Name);
	}
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBCheckReceiveCharName);
		static_cast<CCharDBCheckReceiveCharName*>(work.Get())->Init(in_pPC->GetAccountID(), in_Name);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x0043186A
// FUNCTION: fn_01574
void CRoDexMgr::SendReceiver(CPC* in_pPC, const unsigned long in_GID, const char* in_Name, const short in_Job, const short in_Level)
{
	if (in_GID > 0 && in_pPC->IsMailWriting())
		in_pPC->SetMailWriteState(CPC::MAILWRITE_RECEIVER_OK);
	SendReceiverPacket(in_pPC, in_GID, in_Job, in_Level, in_Name);
}

// OFFSET: 0x00431950
// FUNCTION: fn_01576
bool CRoDexMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CRoDexMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
		return false;
	if (m_cpSelf->Init())
		return true;
	return false;
}

// OFFSET: 0x004319AF
// FUNCTION: fn_01577
void CRoDexMgr::Delete(CPC* in_pPC, const int in_Type, const __int64 in_MailID)
{
	if (in_Type == MAIL_NORMAL)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBDeleteRoDex);
		CCharDBDeleteRoDex* const del = static_cast<CCharDBDeleteRoDex*>(work.Get());
		if (del != NULL)
		{
			del->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID());
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
	else if (in_Type == MAIL_RETURNED)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBDeleteReturnRoDex);
		CCharDBDeleteReturnRoDex* const del = static_cast<CCharDBDeleteReturnRoDex*>(work.Get());
		if (del != NULL)
		{
			del->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID());
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GlobalDBDeleteRoDex);
		CGlobalDBDeleteRoDex* const del = static_cast<CGlobalDBDeleteRoDex*>(work.Get());
		if (del != NULL)
		{
			del->Init(in_MailID, in_pPC->GetAccountID());
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
}

// OFFSET: 0x00431AF5
// FUNCTION: fn_01578
void CRoDexMgr::SendDeleted(const unsigned long in_AID, const unsigned char in_Type, const __int64 in_MailID)
{
	CPC* const pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	PACKET_ZC_RODEX_DELETE packet = { 0x9f6, in_Type, in_MailID };
	pc->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00431B98
// FUNCTION: fn_01580
void CRoDexMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00431BB0
// FUNCTION: fn_01581
void CRoDexMgr::OnMailListFailed(const unsigned long in_AID)
{
	CPC* const pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	PACKET_ZC_RODEX_LIST_FAILED packet;
	packet.PacketType = 0xac3;
	pc->Send(sizeof(packet), (const char*)&packet);
	pc->m_InstantVar(INSTANTVAR_MAILLIST, 0);
}

// OFFSET: 0x00431C5A
// FUNCTION: fn_01583
void CRoDexMgr::OnMailList(const unsigned long in_AID, const std::vector<CGetAllRoDex::MAIL>& in_List)
{
	CPC* const pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	if (in_List.empty())
	{
		pc->m_InstantVar(INSTANTVAR_MAILLIST, 0);
		PACKET_ZC_RODEX_LIST packet = { 0xb5f, sizeof(packet), true };
		pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	pc->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_GetAllRodex(in_List)));
}

// OFFSET: 0x00431D13
// FUNCTION: fn_01584
void CRoDexMgr::OnUnread(const unsigned long in_AID, const int in_Count)
{
	CPC* const pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	if (in_Count > 0)
	{
		PACKET_ZC_RODEX_UNREAD packet = { 0x9e7, true };
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	pc->SetEffective(EFFECT_UNREAD, 600000, 1, 0, 0, 0);
}

// OFFSET: 0x00431D70
// FUNCTION: fn_01585
void CRoDexMgr::OnUnreadGlobal(const unsigned long in_AID, const int in_Count)
{
	CPC* const pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	if (in_Count > 0)
	{
		PACKET_ZC_RODEX_UNREAD packet = { 0x9e7, true };
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	pc->SetEffective(EFFECT_UNREAD_GLOBAL, 1800000, 1, 0, 0, 0);
}

// OFFSET: 0x00431DCD
// FUNCTION: fn_01586
void CRoDexMgr::RequestUnread(const unsigned long in_AID, const unsigned long in_GID)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBGetCntUnReadRodex);
	CCharDBGetCntUnReadRoDex* const count = static_cast<CCharDBGetCntUnReadRoDex*>(work.Get());
	if (count != NULL)
	{
		count->Init(in_AID, in_GID);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x00431E41
// FUNCTION: fn_01587
void CRoDexMgr::RequestUnreadGlobal(const unsigned long in_AID)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GlobalDBGetCntUnReadRodex);
	CGlobalDBGetCntUnReadRoDex* const count = static_cast<CGlobalDBGetCntUnReadRoDex*>(work.Get());
	if (count != NULL)
	{
		count->Init(in_AID);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x00431EB2
// FUNCTION: fn_01588
bool CRoDexMgr::Init()
{
	m_isUseGlobalDB = GetPrivateProfileIntA("Rodex", "use globaldb", 1, ".\\RO.inf") == 1 ? true : false;
	m_isAttachAllowed = GetPrivateProfileIntA("Rodex", "Attach Items or Zenny", 1, ".\\RO.inf") == 1 ? true : false;
	return true;
}

// OFFSET: 0x00431F3C
// FUNCTION: fn_01590
void CRoDexMgr::AddNpcMailItem(NpcMailDetail* in_pMail, const int in_ITID, const short in_Count, const int* in_Slot,
	const char in_RefiningLevel)
{
	if (in_pMail == NULL)
		return;
	if (in_pMail->items.size() > NpcMailDetail::MAX_ITEM)
		return;
	NpcMailDetail::ITEM item = { 0 };
	item.refiningLevel = in_RefiningLevel;
	item.ITID = in_ITID;
	item.count = in_Count;
	memcpy_s(item.slot, sizeof(item.slot), in_Slot, sizeof(item.slot));
	in_pMail->items.push_back(item);
}

// OFFSET: 0x00431FB7
// FUNCTION: fn_01591
void CRoDexMgr::SendNpcMail(NpcMailDetail* in_pMail, const unsigned long in_GID, const char* in_Name)
{
	if (in_pMail == NULL)
		return;
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDexNpc);
	CCharDBWriteRoDexNpc* const mail = static_cast<CCharDBWriteRoDexNpc*>(work.Get());
	if (mail != NULL)
	{
		mail->Init(in_GID, in_Name, in_pMail->zeny, in_pMail->sender.c_str(), in_pMail->mapID, in_pMail->title.c_str(),
			in_pMail->body.c_str());
		if (in_pMail->items.size() != 0)
		{
			mail->GetItemBuffer().Add(ITEM_DB_FORMAT);
			for (std::vector<NpcMailDetail::ITEM>::const_iterator iter = in_pMail->items.begin(); iter != in_pMail->items.end(); ++iter)
			{
				CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(iter->ITID, 1);
				if (item.get() == NULL)
					return;  // as in the target: the mail stays out of its pool
				item->m_isIdentified = true;
				switch (item->GetType())
				{
				case INVENTORYITEMTYPE_CASHPOINTITEM:
				{
					IVItItem* const cash = item.get();
					cash->SetCount(1);
					cash->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
					break;
				}
				case INVENTORYITEMTYPE_EQUIPITEM:
				{
					IVItItem* const equip = item.get();
					equip->SetCount(1);
					equip->m_slotInfo = *reinterpret_cast<const EQUIPSLOTINFO*>(iter->slot);
					equip->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
					break;
				}
				case INVENTORYITEMTYPE_NORMALITEM:
				case INVENTORYITEMTYPE_NORMALARROWITEM:
					item->SetCount(iter->count);
					break;
				default:
					NCriticalErrorLog::GetObj()->WriteFmt(SOURCE_FILE, 0x5fc, "Error unknown Inventory Item Type  ITID=%d", iter->ITID);
					m_NpcMailPool.Free(in_pMail);
					return;
				}
				item->SaveItem(mail->GetItemBuffer(), false);
			}
		}
		CAsyncWorkMgr::GetObj()->Request(work);
	}
	m_NpcMailPool.Free(in_pMail);
}

// OFFSET: 0x004321E4
// FUNCTION: fn_01592
NpcMailDetail* CRoDexMgr::NewNpcMail(const char* in_Sender, const char* in_Title, const char* in_Body, const __int64 in_Zeny,
	const int in_MapID)
{
	NpcMailDetail* const mail = m_NpcMailPool.Alloc();
	if (mail == NULL)
		return NULL;
	mail->sender = in_Sender;
	mail->title = in_Title;
	mail->body = in_Body;
	mail->zeny = in_Zeny;
	mail->mapID = in_MapID;
	return mail;
}

// OFFSET: 0x0043224E
// FUNCTION: fn_01593
void CRoDexMgr::Open(CPC* in_pPC, const __int64 in_ID, const __int64 in_ReturnedID, const __int64 in_AccountID)
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	const int today = (now.wYear * 100 + now.wMonth) * 100 + now.wDay;
	if (today != in_pPC->GetEffective(EFFECT_SENT, 0))
	{
		in_pPC->ResetEffective(EFFECT_SENT, 0);
		in_pPC->SetEffective(EFFECT_SENT, 9999, today, 0, 0, 0);
	}
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GetAllRoDex);
	if ((static_cast<CGetAllRoDex*>(work.Get())) != NULL)
	{
		in_pPC->m_InstantVar(INSTANTVAR_MAILLIST, 1);
		(static_cast<CGetAllRoDex*>(work.Get()))->Init(in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_ID, in_ReturnedID, in_AccountID);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x0043235C
// FUNCTION: fn_01594
void CRoDexMgr::Read(CPC* in_pPC, const int in_Type, const __int64 in_MailID)
{
	if (in_Type == MAIL_ACCOUNT)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GlobalDBReadRoDex);
		CGlobalDBReadRoDex* const read = static_cast<CGlobalDBReadRoDex*>(work.Get());
		if (read != NULL)
		{
			read->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID());
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBReadRoDex);
		CCharDBReadRoDex* const read = static_cast<CCharDBReadRoDex*>(work.Get());
		if (read != NULL)
		{
			read->Init(in_MailID, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_Type == MAIL_RETURNED);
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
}

// OFFSET: 0x00432450
// FUNCTION: fn_01595
void CRoDexMgr::SendMail(CPC* in_pPC, const unsigned char in_Type, const __int64 in_MailID, const char* in_Body,
	const __int64 in_Zeny, const std::vector<READ_MAIL_ITEM>& in_Items)
{
	CMailPacketPtr<PACKET_ZC_RODEX_READ, 2 * sizeof(PACKET_ZC_RODEX_READ)> packet;
	packet->PacketType = 0x9eb;
	packet->id = in_MailID;
	packet->type = in_Type;
	packet->zeny = in_Zeny;
	if ((int)strlen(in_Body) > 0)
	{
		packet->bodyLength = (short)(strlen(in_Body) + 1);
		packet.add(in_Body, packet->bodyLength);
	}
	else
		packet->bodyLength = 0;
	packet->itemCount = (unsigned char)in_Items.size();
	for (std::vector<READ_MAIL_ITEM>::const_iterator iter = in_Items.begin(); iter != in_Items.end(); ++iter)
		packet.add((const char*)&*iter, sizeof(READ_MAIL_ITEM));
	packet->PacketLength = (short)packet.size();
	in_pPC->Send(packet->PacketLength, packet);
}

// OFFSET: 0x0043253E
// FUNCTION: fn_01596
void CRoDexMgr::RemoveItem(CPC* in_pPC, const unsigned short in_Index, const short in_Count)
{
	PACKET_ZC_RODEX_REMOVE_ITEM packet = { 0 };
	packet.PacketType = 0xa07;
	packet.result = 0;
	IVItItem* const item = in_pPC->m_pcitemInventoryMgr.SearchItem(0, in_Index);
	if (item != NULL)
	{
		CITP* const itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL)
			return;
		if (in_pPC->m_pcitemInventoryMgr.RemoveWriteMail(in_Index, in_Count, (unsigned short)in_Count * itp->m_weight) == true)
		{
			packet.result = 1;
			packet.index = in_Index;
			packet.count = in_Count;
			packet.weight = (short)(in_pPC->m_pcitemInventoryMgr.m_writeMail.GetWeight() / 10);
		}
	}
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00432666
// FUNCTION: fn_01598
void CRoDexMgr::RequestMailList(CPC* in_pPC, const __int64 in_ID, const __int64 in_ReturnedID, const __int64 in_AccountID)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GetAllRoDex);
	if ((static_cast<CGetAllRoDex*>(work.Get())) != NULL)
	{
		in_pPC->m_InstantVar(INSTANTVAR_MAILLIST, 1);
		(static_cast<CGetAllRoDex*>(work.Get()))->Init(in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_ID, in_ReturnedID, in_AccountID);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x0043270C
// FUNCTION: fn_01599
void CRoDexMgr::Send(CPC* in_pPC, const char* in_Receiver, const __int64 in_Zeny, const char* in_Sender,
	const char* in_Title, const char* in_Body, const __int64 in_Fee, const unsigned long in_ReceiverGID)
{
	if (!in_pPC->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) CAmpRoDexPermit(in_pPC))))
	{
		PACKET_ZC_RODEX_WRITE_RESULT packet = { 0x9ed, 1 };
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDex);
	if (work.Get() != NULL)
	{
		static_cast<CCharDBWriteRoDex*>(work.Get())->Init(in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_ReceiverGID, in_Receiver, in_Sender, in_Zeny,
			in_pPC->GetMapID(), in_Title, in_Body);
		CCharDBWriteRoDex* const mail = static_cast<CCharDBWriteRoDex*>(work.Get());
		if (in_pPC->m_pcitemInventoryMgr.m_writeMail.GetSize() > 0)
		{
			if (!in_pPC->m_pcitemInventoryMgr.IsValidWriteMail())
			{
				PACKET_ZC_RODEX_WRITE_RESULT packet = { 0x9ed, 3 };
				in_pPC->Send(sizeof(packet), (const char*)&packet);
				in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
				return;
			}
			const std::vector<CARItemPtr> items = in_pPC->m_pcitemInventoryMgr.TakeWriteMail();
			CItemDBFmtBuffer& buffer = mail->GetItemBuffer();
			buffer.Add(ITEM_DB_FORMAT);
			for (std::vector<CARItemPtr>::const_iterator iter = items.begin(); iter != items.end(); ++iter)
			{
				IVItItem* const item = *iter;
				PACKET_ZC_DELETE_ITEM packet = { 0x7fa, 0, item->m_index, item->m_count };
				in_pPC->Send(sizeof(packet), (const char*)&packet);
				CRoDexLogDB::ITEM log;
				SecureZeroMemory(&log, sizeof(log));
				log.Count = item->GetCount();
				log.ITID = item->GetID();
				log.UniqueID = item->GetUniqueIdentityNumV2();
				mail->AddLogItem(log);
				item->SaveItem(buffer, false);
			}
		}
		if (in_Zeny > 0)
			AEGIS_ADDITEMLOG(ITEMLOG_MAIL_SEND, in_pPC, NULL, NULL, (int)in_Zeny, 0, 0, "", 0);
		if (in_Fee > 0)
			AEGIS_ADDITEMLOG(ITEMLOG_MAIL_FEE, in_pPC, NULL, NULL, (int)in_Fee, 0, 0, "", 0);
		in_pPC->AddMoney(-(int)(in_Zeny + in_Fee));
		in_pPC->SetEffective(EFFECT_WAIT, EFFECT_WAIT_TIME, mail->GetWaitID(), timeGetTime(), 0, 0);
		CAsyncWorkMgr::GetObj()->Request(work);
		in_pPC->SetMailWriteState(CPC::MAILWRITE_SENDING);
	}
	else
	{
		PACKET_ZC_RODEX_WRITE_RESULT packet = { 0x9ed, 1 };
		in_pPC->Send(sizeof(packet), (const char*)&packet);
		in_pPC->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
}
}

// OFFSET: 0x00432B24
// FUNCTION: fn_01600
void RODEX_SYSTEM::CRoDexMgr::SendSystemMail(CPC* in_pPC, const char* in_Sender, const char* in_Title, const char* in_Body,
	int in_ITID, int in_Count)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDexNpc);
	CCharDBWriteRoDexNpc* const mail = static_cast<CCharDBWriteRoDexNpc*>(work.Get());
	if (mail == NULL)
		return;
	mail->Init(in_pPC->GetCharacterID(), in_pPC->m_characterInfo.characterName, 0, in_Sender, in_pPC->GetMapID(), in_Title, in_Body);
	if (in_ITID > 0)
	{
		mail->GetItemBuffer().Add(ITEM_DB_FORMAT);
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
		if (item.get() == NULL)
			return;
		switch (item->GetType())
		{
		case INVENTORYITEMTYPE_EQUIPITEM:
		case INVENTORYITEMTYPE_CASHPOINTITEM:
			item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
			item->SetCount(1);
			break;
		case INVENTORYITEMTYPE_NORMALITEM:
		case INVENTORYITEMTYPE_NORMALARROWITEM:
			item->SetCount((short)in_Count);
			break;
		default:
			NCriticalErrorLog::GetObj()->WriteFmt(SOURCE_FILE, 0x398, "Error unknown Inventory Item Type  ITID=%d", in_ITID);
			return;
		}
		item->m_isIdentified = true;
		item->SaveItem(mail->GetItemBuffer(), false);
		CRoDexLogDB::ITEM log = { 0 };
		log.Count = item->GetCount();
		log.ITID = item->GetID();
		log.UniqueID = item->GetUniqueIdentityNumV2();
		mail->AddLogItem(log);
	}
	CAsyncWorkMgr::GetObj()->Request(work);
}

// OFFSET: 0x00432CF4
// FUNCTION: fn_01601
void RODEX_SYSTEM::CRoDexMgr::SendMail(const char* in_Sender, const char* in_Title, const char* in_Body, int in_GID,
	const char* in_Name, int in_MapID)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDexNpc);
	CCharDBWriteRoDexNpc* const mail = static_cast<CCharDBWriteRoDexNpc*>(work.Get());
	if (mail != NULL)
	{
		mail->Init(in_GID, in_Name, 0, in_Sender, in_MapID, in_Title, in_Body);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// --- the store assistants' mails ---
// A text that is too long stops the zone in sprintf_s, which a sale of eleven kinds of items reaches; and without a free
// work the two functions with a loop try again for ever: both as in the target.

// OFFSET: 0x00432D78
// FUNCTION: fn_01602
void RODEX_SYSTEM::CRoDexMgr::SendAssistantZenyBack(int in_AssistantAID, int in_GID, int in_MapID, bool in_bForced, __int64 in_Zeny)
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	char time[50];
	sprintf_s(time, sizeof(time), "<MSG>%d</MSG>  %d/%d/%d %d:%d\r\n\r\n", 0xb82, now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute);
	if (in_Zeny > 0)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDexStoreAssistant);
		CCharDBWriteRoDexStoreAssistant* const mail = static_cast<CCharDBWriteRoDexStoreAssistant*>(work.Get());
		if (mail != NULL)
		{
			mail->Init(in_AssistantAID, in_GID, in_MapID, in_bForced ? "<NR><MSG>3484</MSG>" : "<NR><MSG>2940</MSG>");
			char body[0x3e9];
			strcpy_s(body, sizeof(body), time);
			mail->SetZeny(in_Zeny);
			sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz", 0xb7d, in_Zeny);
			if (in_bForced)
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "\r\n\r\n<MSG>%d</MSG>", 0xd9d);
			mail->SetBody(body);
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
}

// OFFSET: 0x00432F49
// FUNCTION: fn_01603
void RODEX_SYSTEM::CRoDexMgr::SendAssistantItemsBack(int in_AssistantAID, int in_GID, int in_MapID, bool in_bForced,
	std::vector<CARItemPtr> in_List)
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	char time[50];
	sprintf_s(time, sizeof(time), "<MSG>%d</MSG>  %d/%d/%d, %d:%d\r\n\r\n", 0xb82, now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute);
	char body[0x3e9];
	while (in_List.size() != 0)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDexStoreAssistant);
		CCharDBWriteRoDexStoreAssistant* const mail = static_cast<CCharDBWriteRoDexStoreAssistant*>(work.Get());
		if (mail != NULL)
		{
			mail->Init(in_AssistantAID, in_GID, in_MapID, in_bForced ? "<NR><MSG>3484</MSG>" : "<NR><MSG>2939</MSG>");
			CItemDBFmtBuffer& buffer = mail->GetItemBuffer();
			strcpy_s(body, sizeof(body), time);
			sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG>\r\n\r\n", 0xb7e);
			buffer.Add(ITEM_DB_FORMAT);
			int count = 0;
			for (std::vector<CARItemPtr>::iterator iter = in_List.begin(); iter != in_List.end(); ++count)
			{
				if (count >= ASSISTANT_MAIL_ITEM_COUNT)
					break;
				CARItemPtr item = *iter;
				item->SaveItem(buffer, false);
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> <ITEML>000000%s'</ITEML>\r\n", 0xb80, GetBase62(item->GetID()).c_str());
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %d\r\n", 0xb81, item->GetCount());
				iter = in_List.erase(iter);
				CRoDexLogDB::ITEM log;
				SecureZeroMemory(&log, sizeof(log));
				log.Count = item->GetCount();
				log.ITID = item->GetID();
				log.UniqueID = item->GetUniqueIdentityNumV2();
				mail->AddLogItem(log);
			}
			if (in_bForced)
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "\r\n\r\n<MSG>%d</MSG>", 0xd9d);
			mail->SetBody(body);
			CAsyncWorkMgr::GetObj()->Request(work);
			SecureZeroMemory(body, sizeof(body));
		}
	}
}

// OFFSET: 0x004332C6
// FUNCTION: fn_01604
void RODEX_SYSTEM::CRoDexMgr::SendAssistantSales(int in_AssistantAID, int in_GID, int in_MapID,
	std::vector<STORE_ASSISTANT_ITEM> in_List, bool in_bTax)
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	char body[0x3e9];
	sprintf_s(body, sizeof(body), "<MSG>%d</MSG> %d/%d/%d, %d:%d\r\n\r\n", 0xb74, now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute);
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDexStoreAssistant);
	CCharDBWriteRoDexStoreAssistant* const mail = static_cast<CCharDBWriteRoDexStoreAssistant*>(work.Get());
	if (mail != NULL)
	{
		mail->Init(in_AssistantAID, in_GID, in_MapID, "<NR><MSG>2937</MSG>");
		__int64 totalTax = 0;
		__int64 total = 0;
		for (std::vector<STORE_ASSISTANT_ITEM>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		{
			CARItemPtr item = iter->first;
			sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> <ITEML>000000%s'</ITEML>\r\n", 0xb75, GetBase62(item->GetID()).c_str());
			sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n", 0xb77, iter->second);
			total += item->GetCount() * iter->second;
			if (in_bTax)
			{
				const __int64 tax = CStoreAssistantTax()(iter->second);
				if (tax > 0)
				{
					sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n", 0xc71, tax);
					totalTax += item->GetCount() * tax;
					total -= item->GetCount() * tax;
				}
			}
			sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %d\r\n", 0xb76, item->GetCount());
			CRoDexLogDB::ITEM log;
			SecureZeroMemory(&log, sizeof(log));
			log.Count = item->GetCount();
			log.ITID = item->GetID();
			log.UniqueID = item->GetUniqueIdentityNumV2();
			mail->AddLogItem(log);
		}
		if (totalTax > 0)
			sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n", 0xc72, totalTax);
		sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n\r\n", 0xb78, total);
		mail->SetZeny(total);
		mail->SetBody(body);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x004336FE
// FUNCTION: fn_01605
void RODEX_SYSTEM::CRoDexMgr::SendAssistantItems(int in_AssistantAID, int in_GID, int in_MapID,
	std::vector<STORE_ASSISTANT_ITEM> in_List, bool in_bTax)
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	char time[50];
	sprintf_s(time, sizeof(time), "<MSG>%d</MSG>  %d/%d/%d, %d:%d\r\n\r\n", 0xb74, now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute);
	char body[0x3e9];
	while (in_List.size() != 0)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CharDBWriteRoDexStoreAssistant);
		CCharDBWriteRoDexStoreAssistant* const mail = static_cast<CCharDBWriteRoDexStoreAssistant*>(work.Get());
		if (mail != NULL)
		{
			mail->Init(in_AssistantAID, in_GID, in_MapID, "<NR><MSG>2938</MSG>");
			CItemDBFmtBuffer& buffer = mail->GetItemBuffer();
			buffer.Add(ITEM_DB_FORMAT);
			int count = 0;
			__int64 total = 0;
			__int64 totalTax = 0;
			strcpy_s(body, sizeof(body), time);
			for (std::vector<STORE_ASSISTANT_ITEM>::iterator iter = in_List.begin(); iter != in_List.end(); ++count)
			{
				if (count >= ASSISTANT_MAIL_ITEM_COUNT)
					break;
				CARItemPtr item = iter->first;
				item->SaveItem(buffer, false);
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> <ITEML>000000%s'</ITEML>\r\n", 0xb75, GetBase62(item->GetID()).c_str());
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n", 0xb77, iter->second);
				CRoDexLogDB::ITEM log;
				SecureZeroMemory(&log, sizeof(log));
				log.Count = item->GetCount();
				log.ITID = item->GetID();
				log.UniqueID = item->GetUniqueIdentityNumV2();
				mail->AddLogItem(log);
				const __int64 price = item->GetCount() * iter->second;
				total += price;
				if (in_bTax)
				{
					const __int64 tax = CStoreAssistantTax()(iter->second);
					if (tax > 0)
					{
						sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n", 0xc71, tax);
						totalTax += item->GetCount() * tax;
						total += item->GetCount() * tax;
					}
				}
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %d\r\n", 0xb76, item->GetCount());
				iter = in_List.erase(iter);
			}
			if (totalTax > 0)
				sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n", 0xc72, totalTax);
			sprintf_s(body + strlen(body), sizeof(body) - strlen(body), "<MSG>%d</MSG> %I64dz\r\n\r\n", 0xb78, total);
			mail->SetBody(body);
			CAsyncWorkMgr::GetObj()->Request(work);
			SecureZeroMemory(body, sizeof(body));
		}
	}
}
