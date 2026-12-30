// The store assistants (ASB7, cstoreassistant.cpp, 0x428c00-0x42cb00): a character that keeps a player's vending or
// buying store open while the player does something else. It has its own account ID, stands on the map until its time
// is over and hands back what is left by mail; the database keeps its items or zeny. The class name is the target's
// (RTTI); the other names are ours, after the stored procedures. ASB7 only.
#pragma once
#include "AegisBuilds.h"

#include "Actor.h"
#include "AmpLogonPermit.h"
#include "Character.h"
#include "ItemRandomOption/ItemRandomOption.h"
#include "MapRes.h"
#include "NeighborCache.h"
#include "PCBuyingStore.h"
#include <map>
#include <memory>
#include "CRecycleARItemMgr.h"
#include <string>
#include <utility>
#include <vector>

class CPC;
class IVItItem;

int GetAssistantVendingExpiryDate(const unsigned long in_AID);  // 0x429d31: 0 without one
int GetAssistantBuyingExpiryDate(const unsigned long in_AID);  // 0x429c2a

// Ours are counted copies: a player's item belongs to the player's own pool, and an assistant outlives the player.

// 0x75b295, name ours, its file isn't known: the tax in %, 5 from 10,000,001 zeny on
int GetStoreTaxRate(const __int64 in_Price);

// 0x429400: the tax for one piece
class CStoreAssistantTax  // name ours; no members in the target either
{
public:
	__int64 operator()(const __int64 in_Price) const;
};

// how the employer looks, copied when the store opens (ASB7 +0x758, 40 bytes)
struct STORE_ASSISTANT_LOOK
{
	int m_unknown0;  // +0: copied along, never written by its makers (0x502b57)
	unsigned char sex;  // +4
	int job;
	short head;
	int weapon;
	int shield;
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short robe;
	short body;
};

#pragma pack(push, 1)
struct STORE_ASSISTANT_WANTED  // one entry of CZ 0xa92
{
	int ITID;
	short count;
	int price;
};
struct STORE_ASSISTANT_OFFER  // one entry of CZ 0xa7f
{
	short index;
	short count;
	int price;
};
struct STORE_ASSISTANT_PURCHASE  // one entry of CZ 0x801
{
	short count;
	short index;
};
struct STORE_ASSISTANT_SELL  // one entry of CZ 0x819
{
	short index;
	int ITID;
	short count;
};
#pragma pack(pop)

// an item and the price of one piece (0x427872 makes it from a pair with an int price)
typedef std::pair<CARItemPtr, __int64> STORE_ASSISTANT_ITEM;

class CStoreAssistant : public CCharacter
{
public:
	enum enumKind { KIND_VENDING = 0x31, KIND_BUYING = 0x32 };
	enum { RANGE = 18 };

	CStoreAssistant();
	virtual ~CStoreAssistant();

	virtual void Init();  // 0x429ffc
	void OpenBuying(const unsigned long in_EmployerAID, const unsigned long in_EmployerGID, const std::string& in_Name,
		const std::string& in_StoreName, const short in_xPos, const short in_yPos, const std::string& in_MapName,
		const __int64 in_Zeny, const unsigned long in_StoreID, const STORE_ASSISTANT_LOOK& in_Look,
		const std::vector<STORE_ASSISTANT_WANTED>& in_List);  // 0x4295b2
	void OpenVending(const unsigned long in_EmployerAID, const unsigned long in_EmployerGID, const std::string& in_Name,
		const std::string& in_StoreName, const short in_xPos, const short in_yPos, const std::string& in_MapName,
		const unsigned long in_StoreID, const STORE_ASSISTANT_LOOK& in_Look,
		std::vector<STORE_ASSISTANT_ITEM> in_List);  // 0x4297f0
	void Purchase(CPC* in_pPC, const unsigned long in_StoreID, std::vector<STORE_ASSISTANT_PURCHASE> in_List);  // 0x42abdc
	void Sell(CPC* in_pPC, const unsigned long in_StoreID, std::vector<STORE_ASSISTANT_SELL> in_List);  // 0x42baeb
	virtual void Reset();  // 0x42b43d, vt+0xb8; name ours
	virtual int OnProcess();  // 0x42a67d: not -1, it is over
	virtual void NotifyUpdateInfo(CPC* in_pPC);  // 0x42a184

	void SetAccountID(const unsigned long in_AID);  // 0x42b9c2
	void SetExpiryDate(const int in_Date);  // 0x42ba5a

	virtual unsigned long GetAccountID() { return m_AID; }
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual int GetParameterValue(unsigned short id, int& value);
	// FOLDED: fn_00632
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value) {}
	// FOLDED: fn_01359
	virtual void InsertCommand(COMMAND_QUEUE* command) { m_commandQueue.push_back(*command); }
	// FOLDED: fn_01339
	virtual void DisableCommand(unsigned long commandID) { m_commandQueue.DisableCommand(commandID); }
	virtual void CheckCommandQueue() {}
	virtual int IsMyArea(CCharacter* ch, int range);
	virtual unsigned long GetState() { return m_state; }
	virtual int IsTarget(CCharacter* ch, unsigned long flag) { return 0; }

private:
	// what the assistant does next (+0x784)
	enum enumStep { STEP_OPEN = 0, STEP_CLOSE = 1, STEP_DISMISS = 2, STEP_DISAPPEAR = 4 };

	struct VENDING_ITEM  // 0x18 bytes
	{
		CARItemPtr item;
		__int64 price;
		unsigned int SSI_ID;

		// OFFSET: 0x00428E8A
		// FUNCTION: fn_01305
		VENDING_ITEM(CARItemPtr in_Item, const int in_Price, const unsigned int in_SSI_ID)  // 0x428e8a
			: item(in_Item), price(in_Price), SSI_ID(in_SSI_ID)
		{
		}
	};
	typedef std::pair<unsigned short, int> WANTED_INFO;  // what 0x429e37 answers: the count and the price, -1 if not wanted
	struct BUYING_ITEM
	{
		unsigned short count;
		__int64 price;
		unsigned int SSI_ID;
	};
	typedef std::vector<VENDING_ITEM> VENDING_LIST;
	typedef std::map<int, BUYING_ITEM> BUYING_LIST;
	struct STORE_INFO
	{
		VENDING_LIST m_VendingList;
		BUYING_LIST m_BuyingList;
		__int64 m_Zeny;
		std::string m_StoreName;
	};

	int GetMapID() const { return m_mapRes != NULL ? m_mapRes->m_mapID : 0; }  // ours: 0 without a map
	int GetRemainTime();  // 0x429f73: ms
	WANTED_INFO GetWantedInfo(const int in_ITID);  // 0x429e37
	void AddBuyingItems(const std::vector<STORE_ASSISTANT_WANTED>& in_List);  // 0x42b9d2
	void AddVendingItems(std::vector<STORE_ASSISTANT_ITEM> in_List);  // 0x42ba6a
	std::vector<CARItemPtr> GetItems();  // 0x429f04
	void GetBuyingItems(std::vector<BUYING_STORE_ITEMLIST>& out_List);  // 0x429f8e
	void NotifyAll();  // 0x42a11d
	void NotifySection(std::vector<CCharacter*>* in_pSection);  // 0x42c390
	void OnReqDismiss(const int in_AID, const int in_Forced);  // 0x42a58f
	void InitThePCCacheInfo(const int in_AID);  // 0x42a07d
	void SendVendingList(const unsigned long in_AID);  // 0x42a7f3
	void SendBuyingList(const unsigned long in_AID);  // 0x42a6e7
	void CheckVendingEnd();  // 0x429543
	void CheckBuyingEnd();  // 0x429509
	void Close();  // 0x42a584
	void Dismiss();  // 0x42a34a
	void Finish();  // 0x42a55e
	void Disappear();  // 0x42a5bd

	unsigned long m_AID;  // +0x728
	enumKind m_Kind;  // +0x72c
	char m_Name[24];  // +0x730: the employer's
	short m_xPos;  // +0x748
	short m_yPos;
	int m_state;  // +0x74c: 3 until the store is open, then 1
	unsigned long m_StartTime;  // +0x750
	int m_unknown754;  // never written or read in 0x428c00-0x42cb00
	STORE_ASSISTANT_LOOK m_Look;  // +0x758
	int m_ExpiryDate;  // +0x780
	enumStep m_Step;  // +0x784
	/* 0788 */ STORE_INFO m_Store;
	unsigned long m_EmployerAID;  // +0x7c0
	unsigned long m_EmployerGID;
	unsigned long m_StoreID;  // +0x7c8
	int m_unknown7cc;  // never written or read in 0x428c00-0x42cb00
	bool m_bForced;  // +0x7d0: dismissed by an operator
};

// ASB7's name: the player waits for the assistant's insert into the database and does nothing else meanwhile
class AmpStoreAssistantPermint : public CAsyncMonopolyProcess
{
public:
	enum { TYPE = 5 };
	// OFFSET: 0x00410648
	// FUNCTION: fn_00614
	explicit AmpStoreAssistantPermint(CPC* in_pPC) : CAsyncMonopolyProcess(TYPE), m_pPC(in_pPC) {}  // 0x410648
	virtual ~AmpStoreAssistantPermint();
	virtual bool operator()();  // 0x410556: until the player saves and leaves

private:
	CPC* m_pPC;
};

// The player's side (PCStoreAssistantAsb7.cpp): namespace and names ours, the functions are CPC's, its inventory
// manager's and its packet handler's in the target.
namespace StoreAssistant
{
	enum { RESULT_SKILL_VENDING = 0x64, RESULT_SKILL_BUYING = 0x65 };
	enum enumResult  // packet 0xa81
	{
		RESULT_OK = 0,
		RESULT_NO_ITEM = 1,
		RESULT_NO_PLACE = 2,
		RESULT_NEAR_OTHER = 3,
		RESULT_ERROR = 4,
		RESULT_DB_ERROR = 5,
		RESULT_CANCEL = 6,
		RESULT_NO_ASSISTANT = 7,
		RESULT_OVERWEIGHT = 8,
	};

	void SendResult(CPC* in_pPC, const int in_Skill, const int in_Result);  // packet 0xa81
	CActor::SKILL_RETURN UseVendingSkill(CPC* in_pPC, const MSG_TYPE_SKILLDATA& in_SkillData);  // 0x4a3265
	CActor::SKILL_RETURN UseBuyingSkill(CPC* in_pPC, const MSG_TYPE_SKILLDATA& in_SkillData);  // 0x4a317f
	bool OnItemSkill(CPC* in_pPC, const int in_SKID, const int in_Index);  // 0x70ba55
	void CancelVending(CPC* in_pPC);  // 0x4a3445
	void CancelBuying(CPC* in_pPC);  // 0x4a33ef
	void ReqDismiss(CPC* in_pPC, const unsigned long in_AID);  // 0x4a3650
	bool IsNearOther(const int in_xPos, const int in_yPos, CMapRes* in_pMapRes);  // 0x511cb8
	void ReqOpenVending(CPC* in_pPC, const short in_xPos, const short in_yPos, std::string in_StoreName,
		const std::vector<STORE_ASSISTANT_OFFER>& in_List);  // 0x4a3595
	void ReqOpenBuying(CPC* in_pPC, const short in_xPos, const short in_yPos, std::string in_StoreName,
		const __int64 in_Zeny, const std::vector<STORE_ASSISTANT_WANTED>& in_List);  // 0x4a34d4

	// what assistants held when the zone stopped goes back by mail (cstoreassistant.cpp)
	bool RestoreAssistantVending();  // 0x42b6a9
	bool RestoreAssistantBuying();  // 0x42b4ae
}
