// CPCHireItemCtrl: the hire items' expiry checks (PCHireItemCtrl.cpp, base build PDB; line numbers from the base
// build's log call).
#define _USE_32BIT_TIME_T  // the zone's time_t is 32 bits (time() calls _time32)
#include "PCHireItemCtrl.h"
#include "PC.h"
#include "IVItItem.h"
#include "Inventory.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"
#include <time.h>
#include <mmsystem.h>

// OFFSET: 0x006A4B66
// FUNCTION: fn_17064
CPCHireItemCtrl::CPCHireItemCtrl() : m_cpMyOwnerPC(NULL)
{
}

// OFFSET: 0x006A4B99
// FUNCTION: fn_17065
CPCHireItemCtrl::~CPCHireItemCtrl()
{
}

// OFFSET: 0x006A4F67
// FUNCTION: fn_17071
void CPCHireItemCtrl::Reset()
{
	m_ReqContainer.clear();
}

// OFFSET: 0x006A4C07
// FUNCTION: fn_17067
unsigned long CPCHireItemCtrl::GetNexCheckTime(const long in_CurDate, const unsigned long in_CurTime,
	const IVItItem* const in_cpItem) const
{
	long remain = in_cpItem->m_hire_expire_date;
	if (remain <= in_CurDate)
		return in_CurTime;

	remain -= in_CurDate;
	if (remain > 7200)
	{
		int random = rand() % 10;
		if (random < 1)
			random = 1;
		return in_CurTime - 600000 / random + 7200000;
	}
	if (remain <= 3600)
	{
		if (remain <= 60)
		{
			if (remain <= 10)
				return in_CurTime + remain * 1000;
			return in_CurTime + (remain - 10) * 1000;
		}
		return in_CurTime + (remain - 60) * 1000;
	}
	return in_CurTime + (remain - 3600) * 1000;
}

// OFFSET: 0x006A4CF8
// FUNCTION: fn_17069
void CPCHireItemCtrl::RequestAdd(const enumInventoryType in_InventoryType, IVItItem* in_cpItem)
{
	if (in_cpItem == NULL)
		return;
	if (in_cpItem->m_hire_expire_date <= 0)
		return;
	if (in_cpItem->m_unique_identity_number <= 0)
		return;
	if (in_cpItem->GetType() == INVENTORYITEMTYPE_QUESTITEM)
		return;

	const __int64 uniqueID = in_cpItem->m_unique_identity_number;
	std::map<__int64, CRequest>::iterator iter = m_ReqContainer.find(uniqueID);
	if (iter != m_ReqContainer.end())
	{
		iter->second.m_InventoryType = in_InventoryType;
		const long curDate = (long)time(NULL);
		iter->second.m_RequestCheckTime = this->GetNexCheckTime(curDate, timeGetTime(), in_cpItem);
	}
	else
	{
		CRequest request;
		const long curDate = (long)time(NULL);
		request.m_InventoryType = in_InventoryType;
		request.m_RequestCheckTime = this->GetNexCheckTime(curDate, timeGetTime(), in_cpItem);
		request.m_ErrorCount = 0;
		m_ReqContainer.insert(std::pair<__int64, CRequest>(in_cpItem->m_unique_identity_number, request));
	}
}

// OFFSET: 0x006A4DE4
// FUNCTION: fn_17070
bool CPCHireItemCtrl::RequestProcess(const __int64 in_UniqueID, CRequest& io_Request)
{
	IVItItem* cpItem = m_cpMyOwnerPC->SearchItemByUniqueIdentityNum(io_Request.m_InventoryType, in_UniqueID);
	if (cpItem == NULL)
		return true;

	long curDate = (long)time(NULL);
	unsigned long curTime = timeGetTime();
	if (cpItem->m_hire_expire_date <= curDate)
	{
		switch (io_Request.m_InventoryType)
		{
		case BODY:
		{
			if (g_itpMgr.GetITP(cpItem->m_ID) == NULL)
				return true;
			Request request;
			request.par1 = cpItem->m_index;
			request.SetID(0x13);
			m_cpMyOwnerPC->OnDispatchClientRequest(&request);
			return true;
		}
		case EQUIPMENT:
		{
			if (g_itpMgr.GetITP(cpItem->m_ID) == NULL)
				return false;
			Request request;
			request.par1 = cpItem->m_index;
			request.SetID(0xc);
			m_cpMyOwnerPC->OnDispatchClientRequest(&request);
			m_cpMyOwnerPC->CheckWeaponState();
			return false;
		}
		default:
			return true;
		}
	}

	CITP* cpITP = g_itpMgr.GetITP(cpItem->m_ID);
	if (cpITP == NULL)
		return true;

	long remain = cpItem->m_hire_expire_date - curDate;
	if (remain >= 1 && remain <= 119)
	{
#pragma pack(push, 1)
		struct
		{
			short header;
			ITEMID ITID;
			int remain;
		} packet;
#pragma pack(pop)
		packet.header = 0x298;
		packet.ITID = cpItem->m_ID;
		packet.remain = remain;
		m_cpMyOwnerPC->Send(sizeof(packet), (char*)&packet);
	}

	unsigned long nextCheckTime = this->GetNexCheckTime(curDate, curTime, cpItem);
	if (nextCheckTime <= io_Request.m_RequestCheckTime + 60000)
		++io_Request.m_ErrorCount;
	if (io_Request.m_ErrorCount > 10)
	{
		const long expireDate = cpItem->m_hire_expire_date;
		NCriticalErrorLog::GetObj()->WriteFmt("PCHireItemCtrl.cpp", 193,
			"aid=%d itname=%s hire expire date=%d cur date=%d cur time=%d next check time=%d",
			m_cpMyOwnerPC->GetAccountID(), cpITP->m_name, expireDate, curDate, curTime, nextCheckTime);
		return true;
	}
	io_Request.m_RequestCheckTime = nextCheckTime;
	return false;
}

// OFFSET: 0x006A4C83
// FUNCTION: fn_17068
void CPCHireItemCtrl::Process()
{
	if (m_cpMyOwnerPC->m_isValid != 1)
		return;

	unsigned long curTime = timeGetTime();
	for (std::map<__int64, CRequest>::iterator iter = m_ReqContainer.begin(); iter != m_ReqContainer.end();)
	{
		CRequest& request = iter->second;
		if (request.m_RequestCheckTime <= curTime && this->RequestProcess(iter->first, request) == true)
			iter = m_ReqContainer.erase(iter);
		else
			++iter;
	}
}
