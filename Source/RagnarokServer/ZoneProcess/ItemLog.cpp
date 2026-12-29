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
#include "CZsvrSchedulerIdentity.h"
#include "N3MessageMgr.h"
#include <new>

extern char g_dbPWD[];

namespace
{
class lcLogDBConnect : public N3SchedulerTask<CAdvancedDBLogMgr>
{
private:
	const unsigned int m_ThreadID;

public:
	// OFFSET: 0x00401FDB
	// FUNCTION: fn_00102
	lcLogDBConnect(const unsigned int in_ThreadID, const unsigned long in_Delay)
		: N3SchedulerTask<CAdvancedDBLogMgr>(InstanceCZsvrSchedulerIdentity()->Get(), timeGetTime() + in_Delay),
		  m_ThreadID(in_ThreadID) {}
	// OFFSET: 0x004025CD
	// FUNCTION: fn_00125
	virtual bool operator()(CAdvancedDBLogMgr* in_cpOwner)
	{
		N3MessageMgr::GetObj()->Post(m_ThreadID, N3MSGID(N3Object::LogDBThread, CAdvancedDBLogThread::MSG_CONNECT), 0, 0);
		return true;
	}
};
}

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

#include "AdvancedDBLog/AdvancedDBLogMgrAsb6.inl"
#include "AdvancedDBLog/LogDBWorksAsb6.inl"
