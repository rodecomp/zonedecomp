// The database works of the store assistants (ASB7, storeassistantemployment/c*adbwork.cpp, 0x71ea00-0x720540; class and
// namespace names from RTTI, members ours, offsets ASB7's): one stored procedure each. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include "../CStoreAssistant.h"
#include "../Player/Inventory/CItemDBFmtBuffer.h"
#include "NAsyncWork.h"

namespace StoreAssistantEmployment
{
enum { RESULT_OK = 0, RESULT_NO_DATA = 1, RESULT_FAILED = 2 };

class CInsertAssistantVendigADBWork : public NAsyncWork  // the target's spelling
{
public:
	CInsertAssistantVendigADBWork();
	virtual void Reset();  // 0x71f8ec
	virtual bool Operate();  // 0x71fab1
	virtual void Answer();  // 0x71f987: opens the store
	virtual ~CInsertAssistantVendigADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_StoreID,
		const std::string& in_MapName, const std::string& in_Name, const std::string& in_StoreName, const short in_xPos,
		const short in_yPos, const int in_ExpiryDate, const STORE_ASSISTANT_LOOK& in_Look);  // 0x71f83d
	void AddItem(CARItemPtr in_Item, const int in_Price);  // 0x71f7ba

private:
	int m_unknown28;  // +0x28: nothing in 0x71f04a-0x71fc7b touches it, nor +0x38
	int m_Result;  // +0x2c
	unsigned long m_AID;  // +0x30
	unsigned long m_GID;
	int m_unknown38;
	short m_xPos;  // +0x3c
	short m_yPos;
	int m_ExpiryDate;  // +0x40
	int m_unknown44;  // not touched either
	STORE_ASSISTANT_LOOK m_Look;  // +0x48
	unsigned long m_StoreID;  // +0x70
	std::string m_MapName;  // +0x74
	std::string m_StoreName;  // +0x8c
	std::string m_Name;  // +0xa4
	std::vector<STORE_ASSISTANT_ITEM> m_List;  // +0xbc
	CItemDBFmtBuffer m_ItemBuffer;  // +0xc8
};

class CInsertAssistantBuyingADBWork : public NAsyncWork
{
public:
	CInsertAssistantBuyingADBWork();
	virtual void Reset();  // 0x71f260
	virtual bool Operate();  // 0x71f487
	virtual void Answer();  // 0x71f27f: opens the store
	virtual ~CInsertAssistantBuyingADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_StoreID,
		const std::string& in_MapName, const std::string& in_Name, const std::string& in_StoreName, const short in_xPos,
		const short in_yPos, const int in_ExpiryDate, const __int64 in_Zeny,
		const std::vector<STORE_ASSISTANT_WANTED>& in_List, const STORE_ASSISTANT_LOOK& in_Look);  // 0x71f1ad

private:
	int m_unknown28;  // +0x28: nothing in 0x71f04a-0x71fc7b touches it, nor +0x38
	int m_Result;  // +0x2c
	unsigned long m_AID;  // +0x30
	unsigned long m_GID;
	int m_unknown38;
	int m_ExpiryDate;  // +0x3c
	__int64 m_Zeny;  // +0x40
	short m_xPos;  // +0x48
	short m_yPos;
	int m_unknown4c;  // not touched either
	STORE_ASSISTANT_LOOK m_Look;  // +0x50
	unsigned long m_StoreID;  // +0x78
	std::string m_MapName;  // +0x7c
	std::string m_StoreName;  // +0x94
	std::string m_Name;  // +0xac
	std::vector<STORE_ASSISTANT_WANTED> m_List;  // +0xc4
};

class CUpdateAssistantVendingADBWork : public NAsyncWork
{
public:
	CUpdateAssistantVendingADBWork();
	virtual ~CUpdateAssistantVendingADBWork();  // 0x72018e
	virtual void Reset();  // 0x7202d8
	virtual bool Operate();  // 0x7203d7
	virtual void Answer();  // 0x7202ff: the buyer's items and the employer's zeny by mail

	void Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID, const unsigned long in_EmployerGID,
		const unsigned long in_BuyerGID, const int in_MapID, std::vector<CARItemPtr> in_RemainList,
		std::vector<STORE_ASSISTANT_ITEM> in_SoldList);  // 0x720224

private:
	int m_Result;  // +0x28
	unsigned long m_AssistantAID;  // +0x2c
	unsigned long m_EmployerAID;
	unsigned long m_EmployerGID;
	unsigned long m_BuyerGID;  // +0x38
	int m_MapID;
	std::vector<STORE_ASSISTANT_ITEM> m_List;  // +0x40
	CItemDBFmtBuffer* m_pItemBuffer;  // +0x4c
};

class CUpdateAssistantBuyingADBWork : public NAsyncWork
{
public:
	CUpdateAssistantBuyingADBWork();
	virtual void Reset();  // 0x71feb9
	virtual bool Operate();  // 0x71ffa5
	virtual void Answer();  // 0x71fedb: the employer's items and the seller's zeny by mail
	virtual ~CUpdateAssistantBuyingADBWork();

	void Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID, const unsigned long in_EmployerGID,
		const unsigned long in_SellerGID, const int in_MapID, const __int64 in_Zeny,
		std::vector<STORE_ASSISTANT_ITEM> in_BoughtList);  // 0x71fe40

private:
	int m_Result;  // +0x28
	unsigned long m_AssistantAID;  // +0x2c
	unsigned long m_EmployerAID;
	unsigned long m_EmployerGID;
	unsigned long m_SellerGID;  // +0x38
	int m_MapID;
	__int64 m_Zeny;  // +0x40: what is left
	std::vector<STORE_ASSISTANT_ITEM> m_List;  // +0x48
};

class CDismissAssistantVendingADBWork : public NAsyncWork
{
public:
	CDismissAssistantVendingADBWork();
	virtual void Reset();  // 0x71edcf
	virtual bool Operate();  // 0x71ee64
	virtual void Answer();  // 0x71ede2: the rest goes back by mail
	virtual ~CDismissAssistantVendingADBWork();

	void Init(const unsigned long in_EmployerAID);  // 0x71ed25: the record alone
	void Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID, const unsigned long in_EmployerGID,
		const int in_MapID, const bool in_bForced, std::vector<CARItemPtr> in_List);  // 0x71ed59

private:
	int m_Result;  // +0x28
	unsigned long m_AssistantAID;  // +0x2c
	unsigned long m_EmployerAID;
	unsigned long m_EmployerGID;
	int m_MapID;  // +0x38
	bool m_bForced;
	std::vector<CARItemPtr> m_List;  // +0x40
};

class CDismissAssistantBuyingADBWork : public NAsyncWork
{
public:
	CDismissAssistantBuyingADBWork();
	virtual void Reset();  // 0x71eaa8
	virtual bool Operate();  // 0x71eb21
	virtual void Answer();  // 0x71eabe
	virtual ~CDismissAssistantBuyingADBWork();

	void Init(const unsigned long in_EmployerAID);  // 0x71ea3c
	void Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID, const unsigned long in_EmployerGID,
		const int in_MapID, const bool in_bForced, const __int64 in_Zeny);  // 0x71ea6a

private:
	int m_Result;  // +0x28
	unsigned long m_AssistantAID;  // +0x2c
	unsigned long m_EmployerAID;
	unsigned long m_EmployerGID;
	int m_MapID;  // +0x38
	bool m_bForced;
	__int64 m_Zeny;  // +0x40
};
}
