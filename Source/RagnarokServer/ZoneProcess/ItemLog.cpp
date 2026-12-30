#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
// LTCG folds the one object, g_itemLog (CProcessMgr.cpp), into the record makers and AddLog, and passes the records'
// characters and items in registers. ConnectToDatabase is folded (ICF) into CMercenaryLog's.
#include "AegisChanges.h"
#include "ItemLog.h"
#include "PC.h"
#include "NPC.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "IVItItem.h"
#include "CommonItemInfo.h"
#include "CImportantItem.h"
#include "GVar.h"
#include "ServerInfo.h"
#include "CDateTime.h"
#include "ZoneEnums.h"
#include "InventoryItemType.h"
#include "NCriticalErrorLog.h"
#include "AdvancedDBLog/AdvancedDBLogMgr.h"
#include <new>

namespace
{
enum { LOGKIND_NONE = 0, LOGKIND_ITEM = 1, LOGKIND_MONEY = 2 };

class CItemLogKind
{
public:
	int operator()(const int in_ITID, const int in_Zeny, const int in_Type) const;
};

// OFFSET: 0x0040A9DF
// FUNCTION: fn_00461
int CItemLogKind::operator()(const int in_ITID, const int in_Zeny, const int in_Type) const
{
	if (in_Type == ITEMLOG_MAIL_SEND)
	{
		if (in_ITID > 0)
			return LOGKIND_ITEM;
		return LOGKIND_MONEY;
	}
	if (in_ITID == 0)
	{
		if (in_Zeny >= CGVar::GetObj()->GetMIN_ZENY_ITEMLOG_EXECEXCHANGEITEM() || in_Type == 0x44
			|| in_Type == ITEMLOG_MAIL_RECEIVE || in_Type == 0x4c || in_Type == ITEMLOG_STORE_TAX)
			return LOGKIND_MONEY;
		return LOGKIND_NONE;
	}
	if (in_ITID > 0)
	{
	g_itpMgr.GetITP(in_ITID);
	if (g_importantItem.IsImportantItem(in_ITID) || in_Type == ITEMLOG_PURCHASEITEMFROMMCSTORE
		|| in_Type == ITEMLOG_TRADE_ITEM_BUYING_STORE || in_Type == ITEMLOG_ASSISTANT_VENDING
		|| in_Type == ITEMLOG_ASSISTANT_BUYING || in_Type == ITEMLOG_STORE_TAX || in_Type == ITEMLOG_MAIL_RECEIVE
		|| in_Type == 0x3a || in_Type == 0x3b || in_Type == 0x3f || in_Type == 0x40
		|| in_Zeny >= CGVar::GetObj()->GetMIN_ZENY_ITEMLOG_EXECEXCHANGEITEM() || in_Type == 0x4e || in_Type == 0x53)
		return LOGKIND_ITEM;
	}
	return LOGKIND_NONE;
}
}

#include "AdvancedDBLog/LogDBWorksAsb6.inl"

// OFFSET: 0x0040AC09
// FUNCTION: fn_00464
bool CItemLogDB::SetItemLog(int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, int in_par1, int in_par2,
	const char* in_SenderName, const __int64 in_Identity, std::string in_Data1, __int64 in_Data2)
{
	bool result = false;
	m_Data1 = in_Data1;
	m_Data2 = in_Data2;
	const CItemLogKind kind;
	switch (kind(in_item != NULL ? in_item->GetID() : 0, in_par1, in_Type))
	{
	case LOGKIND_NONE:
		result = false;
		break;
	case LOGKIND_ITEM:
		result = this->SetItem(in_Type, in_src, in_des, in_item, in_par1, in_par2, in_SenderName, in_Identity);
		break;
	case LOGKIND_MONEY:
		this->SetMoneyLog(in_Type, in_src, in_des, in_par1, in_par2, 0, in_Identity);
		result = true;
		break;
	}
	return result;
}

// OFFSET: 0x0040B11A
// FUNCTION: fn_00469
bool CItemLogDB::SetItem(int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, int in_par1, int in_par2,
	const char* in_SenderName, const __int64 in_Identity)
{
	// GLOBAL: gl_00666
	static int serverID = g_serverInfo.GetLocalServerID();
	m_Key = static_cast<int>(time(NULL));
	m_Log.m_nServerID = serverID;
	m_Log.m_Identity = in_Identity;
	m_Log.m_ActionType = in_Type;
	in_src->GetParameterValue(VAR_CURXPOS, m_Log.m_nEventPosX);
	in_src->GetParameterValue(VAR_CURYPOS, m_Log.m_nEventPosY);
	ItemLog_SetUserInfo(&m_Log.m_srcUserInfo, in_src);
	if (in_des != NULL)
		ItemLog_SetUserInfo(&m_Log.m_desUserInfo, in_des);
	m_Log.m_nVersion = 2;
	strcpy(m_Log.m_szIP, inet_ntoa(*reinterpret_cast<in_addr*>(&in_src->m_ip)));

	CITP* itp = g_itpMgr.GetITP(in_item->GetID());
	if (itp == NULL)
		return false;
	if (in_item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		m_Log.m_dwItemSerialcode = (unsigned long)in_item->m_unique_identity_number;
		m_Log.m_equipSlotInfo = in_item->m_slotInfo;
		m_Log.m_nRefingLevel = static_cast<IVItEquipItem*>(in_item)->GetRefiningLevel();
		reinterpret_cast<ITEM_RANDOM_OPTIONS&>(m_Log.m_RandomOption) = reinterpret_cast<const ITEM_RANDOM_OPTIONS&>(static_cast<IVItEquipItem*>(in_item)->m_randomOption);
	}
	m_Log.m_dwITID = itp->m_ITID;
	m_Log.m_dwPrice = in_par1;
	m_Log.m_dwItemCount = in_par2;
	strncpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), itp->m_name, _TRUNCATE);
	strncpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), in_src->m_characterInfo.mapName, _TRUNCATE);
	m_Log.m_NP_ItemSerialNum = in_item->m_unique_identity_number;
	m_Log.m_NP_ItemHireExpireDate = in_item->m_hire_expire_date;
	m_Log.m_NP_bCashItem = itp->IsCashItem();
	in_src->GetParameterValue(VAR_MONEY, (int&)m_Log.m_dwRemainZeny);
	if (in_des != NULL)
		in_des->GetParameterValue(VAR_MONEY, (int&)m_Log.m_dwDestRemainZeny);
	else
		m_Log.m_dwDestRemainZeny = 0xffffffff;
	return true;
}
