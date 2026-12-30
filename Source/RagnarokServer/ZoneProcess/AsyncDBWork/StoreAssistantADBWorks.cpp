// The database works of the store assistants (ASB7, see the header).
#include "AegisChanges.h"
#define _USE_32BIT_TIME_T  // the zone's time_t
#include "PC.h"  // first: winsock2.h before windows.h
#include "StoreAssistantADBWorks.h"

#include "CharacterMgr.h"
#include "IVItItem.h"
#include "ExpParameter.h"
#include "Rodex/CRodexMgr.h"
#include "NCriticalErrorLog.h"
#include "NODBCSession.h"
#include "ServerInfo.h"

namespace
{
enum
{
	ITEM_DB_FORMAT = 6,
	EFFECT_ASSISTANT_VENDING = 0x3db,  // names ours
	EFFECT_ASSISTANT_BUYING = 0x3df,
	EFFECT_TIME = 9999,
	MSG_ASSISTANT_DISMISSED = 0xb69,
	MSG_ASSISTANT_BOUGHT = 0xb83,
};

#pragma pack(push, 1)
struct PACKET_ZC_STORE_RESULT  // 0xa81, name ours
{
	short PacketType;
	unsigned char skill;
	unsigned char result;
};
struct PACKET_PURCHASE_RESULT  // 0xca
{
	short PacketType;
	unsigned char result;
};
struct PACKET_FAILED_TRADE_TO_SELLER  // 0x824 as ASB7 has it
{
	short PacketType;
	short result;
	int ITID;
};
#pragma pack(pop)

// OFFSET: 0x0071F900
// FUNCTION: fn_20051
void RequestDismissVending(const unsigned long in_EmployerAID)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::DISMISS_ASSISTANT_VENDING);
	StoreAssistantEmployment::CDismissAssistantVendingADBWork* const dismiss
		= static_cast<StoreAssistantEmployment::CDismissAssistantVendingADBWork*>(work.Get());
	if (dismiss == NULL)
		return;
	dismiss->Init(in_EmployerAID);
	CAsyncWorkMgr::GetObj()->Request(work);
}
}

namespace StoreAssistantEmployment
{
// OFFSET: 0x0071F6F1
// FUNCTION: fn_20046
CInsertAssistantVendigADBWork::~CInsertAssistantVendigADBWork()
{
}

// --- insert, vending ---
// OFFSET: 0x0071F632
// FUNCTION: fn_20045
CInsertAssistantVendigADBWork::CInsertAssistantVendigADBWork()
	: NAsyncWork(WORKNAME::INSERTASSISTANTVENDIG), m_Result(RESULT_FAILED), m_AID(0), m_GID(0), m_ExpiryDate(0), m_ItemBuffer(2)
{
}

// OFFSET: 0x0071F8EA
// FUNCTION: fn_20050
void CInsertAssistantVendigADBWork::Reset()
{
	m_AID = 0;
	m_GID = 0;
	m_ExpiryDate = 0;
	m_List.clear();
}

// OFFSET: 0x0071F83D
// FUNCTION: fn_20049
void CInsertAssistantVendigADBWork::Init(const unsigned long in_AID, const unsigned long in_GID,
	const unsigned long in_StoreID, const std::string& in_MapName, const std::string& in_Name,
	const std::string& in_StoreName, const short in_xPos, const short in_yPos, const int in_ExpiryDate,
	const STORE_ASSISTANT_LOOK& in_Look)
{
	m_Key = in_AID;
	m_List.clear();
	m_AID = in_AID;
	m_GID = in_GID;
	m_MapName = in_MapName;
	m_Name = in_Name;
	m_StoreName = in_StoreName;
	m_xPos = in_xPos;
	m_yPos = in_yPos;
	m_StoreID = in_StoreID;
	m_Look = in_Look;
	m_ExpiryDate = in_ExpiryDate + 5;
	m_ItemBuffer.Init();
	m_ItemBuffer.Add((short)ITEM_DB_FORMAT);
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x0071F7BA
// FUNCTION: fn_20048
void CInsertAssistantVendigADBWork::AddItem(CARItemPtr in_Item, const int in_Price)
{
	m_List.push_back(std::make_pair(in_Item, in_Price));
	in_Item->SaveItem(m_ItemBuffer, false);
}

// OFFSET: 0x0071FAB1
// FUNCTION: fn_20054
bool CInsertAssistantVendigADBWork::Operate()
{
	if (m_ItemBuffer.GetSize() <= static_cast<int>(sizeof(short)))
	{
		m_Result = RESULT_NO_DATA;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cinsertassistantvendigadbwork.cpp", 0x5f, "no data found");
		return false;
	}
	NODBCSessionHandler Handler(DBNAME::character);
	int ZSID = g_serverInfo.GetLocalServerID();
	SQLINTEGER cbItem = m_ItemBuffer.GetSize();
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ZSID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_ExpiryDate, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, m_ItemBuffer.GetSize(), 0,
		(SQLPOINTER)m_ItemBuffer.GetDataPtr(), 0, &cbItem);
	const SQLRETURN ret = Handler.ExecDirect("{call Usp_InsertAssistant_Vending(?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = RESULT_FAILED;
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cinsertassistantvendigadbwork.cpp", 0x78, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return false;
	}
	m_Result = RESULT_OK;
	return false;
}

// Nobody is employed when the player has left meanwhile: the record stays, and the zone's next start mails the items.
// OFFSET: 0x0071F987
// FUNCTION: fn_20053
void CInsertAssistantVendigADBWork::Answer()
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_AID, 0));
	if (pc != NULL)
	{
		pc->EndAsyncMonopolyProcess(AmpStoreAssistantPermint::TYPE);
		if (m_Result == RESULT_OK)
		{
			CStoreAssistant* const assistant = CCharacterMgr::GetObj()->AllocStoreAssistant();
			if (assistant != NULL)
			{
				assistant->OpenVending(pc->GetAccountID(), pc->GetCharacterID(), m_Name, m_StoreName, m_xPos, m_yPos, m_MapName,
					m_StoreID, m_Look, m_List);
				CCharacterMgr::GetObj()->AddCharacter(assistant);
				assistant->SetExpiryDate(m_ExpiryDate);
				PACKET_ZC_STORE_RESULT packet;
				packet.PacketType = 0xa81;
				packet.skill = StoreAssistant::RESULT_SKILL_VENDING;
				packet.result = StoreAssistant::RESULT_OK;
				pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
				pc->SetEffective(EFFECT_ASSISTANT_VENDING, EFFECT_TIME, m_ExpiryDate, 0, 0, 0);
			}
			else
			{
				RequestDismissVending(m_AID);
				PACKET_ZC_STORE_RESULT packet;
				packet.PacketType = 0xa81;
				packet.skill = StoreAssistant::RESULT_SKILL_VENDING;
				packet.result = StoreAssistant::RESULT_NO_ASSISTANT;
				pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
			}
		}
		else
		{
			PACKET_ZC_STORE_RESULT packet;
			packet.PacketType = 0xa81;
			packet.skill = StoreAssistant::RESULT_SKILL_VENDING;
			packet.result = StoreAssistant::RESULT_NO_PLACE;
			pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		}
	}
	m_List.clear();
}

// OFFSET: 0x0071F104
// FUNCTION: fn_20039
CInsertAssistantBuyingADBWork::~CInsertAssistantBuyingADBWork()
{
}

// --- insert, buying ---
// OFFSET: 0x0071F04A
// FUNCTION: fn_20038
CInsertAssistantBuyingADBWork::CInsertAssistantBuyingADBWork() 
	: NAsyncWork(WORKNAME::INSERTASSISTANTBUYING), m_Result(RESULT_FAILED), m_AID(0), m_GID(0), m_ExpiryDate(0), m_Zeny(0), m_StoreID(0)
{
}

// OFFSET: 0x0071F25E
// FUNCTION: fn_20042
void CInsertAssistantBuyingADBWork::Reset()
{
	m_AID = 0;
	m_GID = 0;
	m_StoreID = 0;
	m_Zeny = 0;
	m_ExpiryDate = 0;
	m_List.clear();
}

// OFFSET: 0x0071F1AD
// FUNCTION: fn_20041
void CInsertAssistantBuyingADBWork::Init(const unsigned long in_AID, const unsigned long in_GID,
	const unsigned long in_StoreID, const std::string& in_MapName, const std::string& in_Name,
	const std::string& in_StoreName, const short in_xPos, const short in_yPos, const int in_ExpiryDate,
	const __int64 in_Zeny, const std::vector<STORE_ASSISTANT_WANTED>& in_List, const STORE_ASSISTANT_LOOK& in_Look)
{
	m_List.clear();
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_MapName = in_MapName;
	m_Name = in_Name;
	m_StoreName = in_StoreName;
	m_xPos = in_xPos;
	m_yPos = in_yPos;
	m_ExpiryDate = in_ExpiryDate;
	m_StoreID = in_StoreID;
	m_Look = in_Look;
	m_Zeny = in_Zeny;
	m_List = in_List;
	m_Result = RESULT_FAILED;
	m_ExpiryDate = in_ExpiryDate + 5;
}

// OFFSET: 0x0071F487
// FUNCTION: fn_20044
bool CInsertAssistantBuyingADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	int ZSID = g_serverInfo.GetLocalServerID();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_Zeny, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ZSID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_ExpiryDate, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{call Usp_InsertAssistant_Buying(?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = RESULT_FAILED;
		char text[128];
		sprintf_s(text, sizeof(text), "{call Usp_InsertAssistant_Buying(%d, %d, %I64d, %d ,%d )}", m_AID, m_GID, m_Zeny, ZSID,
			m_ExpiryDate);
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cinsertassistantbuyingadbwork.cpp", 0x6f, text);
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x0071F27F
// FUNCTION: fn_20043
void CInsertAssistantBuyingADBWork::Answer()
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_AID, 0));
	if (pc == NULL)
		return;
	if (m_Result != RESULT_OK)
	{
		pc->EndAsyncMonopolyProcess(AmpStoreAssistantPermint::TYPE);
		PACKET_ZC_STORE_RESULT packet;
		packet.PacketType = 0xa81;
		packet.skill = StoreAssistant::RESULT_SKILL_BUYING;
		packet.result = StoreAssistant::RESULT_DB_ERROR;
		pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		return;
	}
	pc->EndAsyncMonopolyProcess(AmpStoreAssistantPermint::TYPE);
	CStoreAssistant* const assistant = CCharacterMgr::GetObj()->AllocStoreAssistant();
	if (assistant != NULL)
	{
		assistant->OpenBuying(pc->GetAccountID(), pc->GetCharacterID(), m_Name.c_str(), m_StoreName.c_str(), m_xPos, m_yPos,
			m_MapName.c_str(), m_Zeny, m_StoreID, m_Look, m_List);
		CCharacterMgr::GetObj()->AddCharacter(assistant);
		assistant->SetExpiryDate(m_ExpiryDate);
		PACKET_ZC_STORE_RESULT packet;
		packet.PacketType = 0xa81;
		packet.skill = StoreAssistant::RESULT_SKILL_BUYING;
		packet.result = StoreAssistant::RESULT_OK;
		pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		pc->SetEffective(EFFECT_ASSISTANT_BUYING, EFFECT_TIME, m_ExpiryDate, 0, 0, 0);
	}
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::DISMISS_ASSISTANT_BUYING);
		CDismissAssistantBuyingADBWork* const dismiss = static_cast<CDismissAssistantBuyingADBWork*>(work.Get());
		if (dismiss != NULL)
		{
			dismiss->Init(m_AID);
			CAsyncWorkMgr::GetObj()->Request(work);
		}
		else
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cinsertassistantbuyingadbwork.cpp", 0xc1,
				"Failed AllocStoreAssistant() - Buying - EmployerAID(%d), EmployerGID(%d)", m_AID, m_GID);
		PACKET_ZC_STORE_RESULT packet;
		packet.PacketType = 0xa81;
		packet.skill = StoreAssistant::RESULT_SKILL_BUYING;
		packet.result = StoreAssistant::RESULT_NO_ASSISTANT;
		pc->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
	}
}

// --- update, vending ---
// OFFSET: 0x007200FC
// FUNCTION: fn_20063
CUpdateAssistantVendingADBWork::CUpdateAssistantVendingADBWork() 
	: NAsyncWork(WORKNAME::UPDATE_ASSISTANT_VENDING), m_Result(RESULT_FAILED), m_AssistantAID(0), m_EmployerAID(0), m_EmployerGID(0), m_BuyerGID(0)
{
	m_pItemBuffer = new CItemDBFmtBuffer(11);
}

// OFFSET: 0x0072018E
// FUNCTION: fn_20064
CUpdateAssistantVendingADBWork::~CUpdateAssistantVendingADBWork()
{
	if (m_pItemBuffer != NULL)
	{
		delete m_pItemBuffer;
		m_pItemBuffer = NULL;
	}
	m_List.clear();
}

// OFFSET: 0x007202E0
// FUNCTION: fn_20067
void CUpdateAssistantVendingADBWork::Reset()
{
	m_AssistantAID = 0;
	m_EmployerAID = 0;
	m_EmployerGID = 0;
	m_BuyerGID = 0;
	m_pItemBuffer->Init();
	m_List.clear();
}

// OFFSET: 0x00720224
// FUNCTION: fn_20066
void CUpdateAssistantVendingADBWork::Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID,
	const unsigned long in_EmployerGID, const unsigned long in_BuyerGID, const int in_MapID,
	std::vector<CARItemPtr> in_RemainList, std::vector<STORE_ASSISTANT_ITEM> in_SoldList)
{
	m_List.clear();
	m_Key = in_AssistantAID;
	m_AssistantAID = in_AssistantAID;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = in_EmployerGID;
	m_BuyerGID = in_BuyerGID;
	m_MapID = in_MapID;
	m_List = in_SoldList;
	m_pItemBuffer->Add((short)ITEM_DB_FORMAT);
	for (std::vector<CARItemPtr>::iterator iter = in_RemainList.begin(); iter != in_RemainList.end(); ++iter)
		(*iter)->SaveItem(*m_pItemBuffer, false);
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x007203D7
// FUNCTION: fn_20069
bool CUpdateAssistantVendingADBWork::Operate()
{
	m_Result = RESULT_FAILED;
	NODBCSessionHandler Handler(DBNAME::character);
	const std::string query = "{call Usp_UpdateAssistantVending(?,?)}";
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbItem = m_pItemBuffer->GetSize();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_EmployerAID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, m_pItemBuffer->GetSize(), 0,
		(SQLPOINTER)m_pItemBuffer->GetDataPtr(), 0, &cbItem);
	const SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = RESULT_FAILED;
		char text[128];
		sprintf_s(text, sizeof(text), "{call Usp_UpdateAssistantVending(%d, itembinary)}", m_EmployerAID);
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cupdateassistantvendingadbwork.cpp", 0x6e, text);
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x007202FF
// FUNCTION: fn_20068
void CUpdateAssistantVendingADBWork::Answer()
{
	if (m_Result == RESULT_OK)
	{
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantItems(m_AssistantAID, m_BuyerGID, m_MapID, m_List, false);
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantSales(m_AssistantAID, m_EmployerGID, m_MapID, m_List, true);
		CPC* const buyer = CCharacterMgr::GetObj()->FindPCByGID(m_BuyerGID);
		if (buyer != NULL)
		{
			PACKET_PURCHASE_RESULT packet;
			packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT;
			packet.result = 10;
			buyer->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		}
		m_List.clear();
	}
	else
	{
		CPC* const buyer = CCharacterMgr::GetObj()->FindPCByGID(m_BuyerGID);
		if (buyer != NULL)
		{
			PACKET_PURCHASE_RESULT packet;
			packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT;
			packet.result = 0xff;
			buyer->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		}
	}
}

// OFFSET: 0x0071FDB9
// FUNCTION: fn_20057
CUpdateAssistantBuyingADBWork::~CUpdateAssistantBuyingADBWork()
{
	m_List.clear();
}

// --- update, buying ---
// OFFSET: 0x0071FD4A
// FUNCTION: fn_20056
CUpdateAssistantBuyingADBWork::CUpdateAssistantBuyingADBWork() 
	: NAsyncWork(WORKNAME::UPDATE_ASSISTANT_BUYING), m_Result(RESULT_FAILED), m_AssistantAID(0), m_EmployerAID(0), m_EmployerGID(0), m_SellerGID(0), m_Zeny(0)
{
}

// OFFSET: 0x0071FEBF
// FUNCTION: fn_20060
void CUpdateAssistantBuyingADBWork::Reset()
{
	m_AssistantAID = 0;
	m_EmployerAID = 0;
	m_EmployerGID = 0;
	m_SellerGID = 0;
	m_Zeny = 0;
	m_List.clear();
}

// OFFSET: 0x0071FE40
// FUNCTION: fn_20059
void CUpdateAssistantBuyingADBWork::Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID,
	const unsigned long in_EmployerGID, const unsigned long in_SellerGID, const int in_MapID, const __int64 in_Zeny,
	std::vector<STORE_ASSISTANT_ITEM> in_BoughtList)
{
	m_List.clear();
	m_Key = in_AssistantAID;
	m_AssistantAID = in_AssistantAID;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = in_EmployerGID;
	m_SellerGID = in_SellerGID;
	m_MapID = in_MapID;
	m_Zeny = in_Zeny;
	m_List = in_BoughtList;
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x0071FFA5
// FUNCTION: fn_20062
bool CUpdateAssistantBuyingADBWork::Operate()
{
	m_Result = RESULT_FAILED;
	NODBCSessionHandler Handler(DBNAME::character);
	const std::string query = "{call Usp_UpdateAssistantBuying(?,?)}";
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_EmployerAID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_Zeny, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = RESULT_FAILED;
		char text[128];
		sprintf_s(text, sizeof(text), "{call Usp_UpdateAssistantBuying(%u,%I64d)}", m_EmployerAID, m_Zeny);
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cupdateassistantbuyingadbwork.cpp", 0x5d, text);
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x0071FEDB
// FUNCTION: fn_20061
void CUpdateAssistantBuyingADBWork::Answer()
{
	if (m_Result == RESULT_OK)
	{
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantItems(m_AssistantAID, m_EmployerGID, m_MapID, m_List, true);
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantSales(m_AssistantAID, m_SellerGID, m_MapID, m_List, false);
		CPC* const seller = CCharacterMgr::GetObj()->FindPCByGID(m_SellerGID);
		if (seller != NULL)
			seller->SendZCMsg(MSG_ASSISTANT_BOUGHT);
	}
	else
	{
		CPC* const seller = CCharacterMgr::GetObj()->FindPCByGID(m_SellerGID);
		if (seller != NULL)
		{
			PACKET_FAILED_TRADE_TO_SELLER packet;
			packet.PacketType = HEADER_ZC_FAILED_TRADE_BUYING_STORE_TO_SELLER;
			packet.result = 8;
			packet.ITID = 0;
			seller->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		}
	}
}

// OFFSET: 0x0071ECAF
// FUNCTION: fn_20030
CDismissAssistantVendingADBWork::~CDismissAssistantVendingADBWork()
{
}

// --- dismiss, vending ---
// OFFSET: 0x0071EC49
// FUNCTION: fn_20029
CDismissAssistantVendingADBWork::CDismissAssistantVendingADBWork() 
	: NAsyncWork(WORKNAME::DISMISS_ASSISTANT_VENDING), m_Result(RESULT_FAILED), m_AssistantAID(0), m_EmployerAID(0), m_EmployerGID(0)
{
}

// OFFSET: 0x0071EDCC
// FUNCTION: fn_20034
void CDismissAssistantVendingADBWork::Reset()
{
	m_AssistantAID = 0;
	m_EmployerAID = 0;
	m_EmployerGID = 0;
	m_bForced = false;
	m_List.clear();
}

// OFFSET: 0x0071ED25
// FUNCTION: fn_20032
void CDismissAssistantVendingADBWork::Init(const unsigned long in_EmployerAID)
{
	m_List.clear();
	m_Key = 0;
	m_AssistantAID = 0;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = 0;
	m_MapID = 0;
	m_bForced = false;
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x0071ED59
// FUNCTION: fn_20033
void CDismissAssistantVendingADBWork::Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID,
	const unsigned long in_EmployerGID, const int in_MapID, const bool in_bForced, std::vector<CARItemPtr> in_List)
{
	m_List.clear();
	m_Key = in_AssistantAID;
	m_AssistantAID = in_AssistantAID;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = in_EmployerGID;
	m_MapID = in_MapID;
	m_List = in_List;
	m_bForced = in_bForced;
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x0071EE64
// FUNCTION: fn_20036
bool CDismissAssistantVendingADBWork::Operate()
{
	m_Result = RESULT_FAILED;
	NODBCSessionHandler Handler(DBNAME::character);
	const std::string query = "{call Usp_DissmissAssistantVending(?)}";
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_EmployerAID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = RESULT_FAILED;
		char text[128];
		sprintf_s(text, sizeof(text), "{call Usp_DissmissAssistantVending(%d)}", m_EmployerAID);
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cdismissassistantvendingadbwork.cpp", 0x63, text);
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x0071EDE2
// FUNCTION: fn_20035
void CDismissAssistantVendingADBWork::Answer()
{
	if (m_Result != RESULT_OK)
		return;
	if (m_AssistantAID <= 0)
		return;
	RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantItemsBack(m_AssistantAID, m_EmployerGID, m_MapID, m_bForced, m_List);
	CPC* const employer = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_EmployerAID, 0));
	if (employer == NULL)
		return;
	employer->SendZCMsg(MSG_ASSISTANT_DISMISSED);
	employer->ResetEffective(EFFECT_ASSISTANT_VENDING, 0);
}

// OFFSET: 0x0071E9D8
// FUNCTION: fn_20022
CDismissAssistantBuyingADBWork::~CDismissAssistantBuyingADBWork()
{
}

// --- dismiss, buying ---
// OFFSET: 0x0071E975
// FUNCTION: fn_20021
CDismissAssistantBuyingADBWork::CDismissAssistantBuyingADBWork()
	: NAsyncWork(WORKNAME::DISMISS_ASSISTANT_BUYING), m_Result(RESULT_FAILED), m_AssistantAID(0), m_EmployerAID(0), m_EmployerGID(0), m_Zeny(0)
{
}

// OFFSET: 0x0071EAA9
// FUNCTION: fn_20026
void CDismissAssistantBuyingADBWork::Reset()
{
	m_AssistantAID = 0;
	m_EmployerAID = 0;
	m_EmployerGID = 0;
	m_bForced = false;
	m_Zeny = 0;
}

// OFFSET: 0x0071EA3C
// FUNCTION: fn_20024
void CDismissAssistantBuyingADBWork::Init(const unsigned long in_EmployerAID)
{
	m_Key = 0;
	m_AssistantAID = 0;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = 0;
	m_MapID = 0;
	m_Zeny = 0;
	m_bForced = false;
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x0071EA6A
// FUNCTION: fn_20025
void CDismissAssistantBuyingADBWork::Init(const unsigned long in_AssistantAID, const unsigned long in_EmployerAID,
	const unsigned long in_EmployerGID, const int in_MapID, const bool in_bForced, const __int64 in_Zeny)
{
	m_Key = in_AssistantAID;
	m_AssistantAID = in_AssistantAID;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = in_EmployerGID;
	m_MapID = in_MapID;
	m_Zeny = in_Zeny;
	m_bForced = in_bForced;
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x0071EB21
// FUNCTION: fn_20028
bool CDismissAssistantBuyingADBWork::Operate()
{
	m_Result = RESULT_FAILED;
	NODBCSessionHandler Handler(DBNAME::character);
	const std::string query = "{call Usp_DissmissAssistantBuying(?)}";
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_EmployerAID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = RESULT_FAILED;
		char text[128];
		sprintf_s(text, sizeof(text), "{call Usp_DissmissAssistantBuying(%d)}", m_EmployerAID);
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\storeassistantemployment\\cdismissassistantbuyingadbwork.cpp", 0x67, text);
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x0071EABE
// FUNCTION: fn_20027
void CDismissAssistantBuyingADBWork::Answer()
{
	if (m_Result != RESULT_OK)
		return;
	if (m_AssistantAID <= 0)
		return;
	RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantZenyBack(m_AssistantAID, m_EmployerGID, m_MapID, m_bForced, m_Zeny);
	CPC* const employer = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_EmployerAID, 0));
	if (employer == NULL)
		return;
	employer->SendZCMsg(MSG_ASSISTANT_DISMISSED);
	employer->ResetEffective(EFFECT_ASSISTANT_BUYING, 0);
}
}
