#define _USE_32BIT_TIME_T
#include "AegisChanges.h"
#include "ItemLog.h"
#include "PC.h"
#include "ServerInfo.h"
#include "ZoneEnums.h"
#include "NCriticalErrorLog.h"
#include "AdvancedDBLog/AdvancedDBLogMgr.h"
#include "CZsvrSchedulerIdentity.h"
#include "N3MessageMgr.h"
#include <new>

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

#include "AdvancedDBLog/AdvancedDBLogMgrAsb6.inl"

// OFFSET: 0x004027D4
// FUNCTION: fn_00138
void CAdvancedDBLogMgr::AddItemLog(const int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, const int in_par1,
	const int in_par2, const char* const in_SenderName, const __int64 in_Identity, const std::string in_Data1, const __int64 in_Data2)
{
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork("CItemLogDB");
	CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL && itemLogDB->SetItemLog(in_Type, in_src, in_des, in_item, in_par1, in_par2, in_SenderName, in_Identity, in_Data1, in_Data2))
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
}
