// CCashBargainSaleMgr (see CCashBargainSaleMgr.h), ASB6 0x40b814-0x40be96. Included at the end of CProcessMgr.cpp, whose
// scheduler runs its task.
#include "NSystemAsb6.h"
#include <algorithm>

CCashBargainSaleMgr* CCashBargainSaleMgr::m_cpSelf = NULL;

// 0x40b7c7
// OFFSET: 0x0041E0BC
// FUNCTION: fn_00892
BARGAIN_SALE_ITEM::BARGAIN_SALE_ITEM()
	: ITID(0), price(0), count(0), startTime(0), endTime(0), state(STATE_WAIT)
{
}

// 0x40b7ee
// OFFSET: 0x0041E092
// FUNCTION: fn_00891
BARGAIN_SALE_ITEM::BARGAIN_SALE_ITEM(const ITEMID in_ITID, const int in_Price, const int in_Count, const int in_StartTime,
	const int in_EndTime)
	: ITID(in_ITID), price(in_Price), count(in_Count), startTime(in_StartTime), endTime(in_EndTime), state(STATE_WAIT)
{
}

namespace
{
class lcFindITID
{
public:
	explicit lcFindITID(const ITEMID in_ITID) : m_ITID(in_ITID) {}
	bool operator()(const BARGAIN_SALE_ITEM& in_Item) const { return in_Item.ITID == m_ITID; }

private:
	const ITEMID m_ITID;
};

// 0x40b943, 0x40b814: once a second. The scheduler knows the task by the item's ID.
class lcBargainSaleItemTask : public N3SchedulerTask<CProcessMgr>
{
public:
	explicit lcBargainSaleItemTask(ITEMID in_ITID)
		: N3SchedulerTask<CProcessMgr>(in_ITID, timeGetTime() + 1000), m_ITID(in_ITID)
	{
	}
	virtual ~lcBargainSaleItemTask() {}
	virtual bool operator()(CProcessMgr* in_cpOwner)
	{
		const int now = static_cast<int>(time(NULL));
		const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(m_ITID);
		if (item.first == false)
			return true;
		if (item.second.state == BARGAIN_SALE_ITEM::STATE_END)
		{
			CBargainSaleItemDeleteADBWork* const work = CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>::Instance()->Get();
			if (work != NULL)
			{
				work->Init(m_ITID);
				if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
					CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>::Instance()->Put(work);
			}
			CCashBargainSaleMgr::GetObj()->Remove(m_ITID);
			PACKET_ZC_NOTIFY_BARGAIN_SALE_CLOSE packet = {0};
			packet.PacketType = 0x9b3;
			packet.ITID = m_ITID;
			CCharacterMgr::GetObj()->BroadCast(sizeof(packet), (char*)&packet);
			return true;
		}
		if (item.second.endTime < now)
		{
			CCashBargainSaleMgr::GetObj()->SetState(m_ITID, BARGAIN_SALE_ITEM::STATE_END);
		}
		else if (item.second.startTime < now && item.second.state == BARGAIN_SALE_ITEM::STATE_WAIT)
		{
			CCashBargainSaleMgr::GetObj()->SetState(m_ITID, BARGAIN_SALE_ITEM::STATE_SALE);
			PACKET_ZC_NOTIFY_BARGAIN_SALE_SELLING packet = {0};
			packet.PacketType = 0x9b2;
			packet.ITID = m_ITID;
			packet.remainTime = item.second.endTime - now;
			CCharacterMgr::GetObj()->BroadCast(sizeof(packet), (char*)&packet);
		}
		m_Time += 1000;
		return false;
	}

private:
	const ITEMID m_ITID;  // +0xc
};
}

// 0x40b9c0
// OFFSET: 0x0041E316
// FUNCTION: fn_00900
CCashBargainSaleMgr::CCashBargainSaleMgr()
{
	m_isOK = false;
	InitializeCriticalSection(&m_CS);
	m_isOK = true;
}

// 0x40b9fa
// OFFSET: 0x0041E42A
// FUNCTION: fn_00905
CCashBargainSaleMgr::~CCashBargainSaleMgr()
{
	DeleteCriticalSection(&m_CS);
}

// 0x40be06
// OFFSET: 0x0041E712
// FUNCTION: fn_00911
bool CCashBargainSaleMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CCashBargainSaleMgr;
	if (m_cpSelf != NULL && m_cpSelf->m_isOK == false)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// 0x40be75
// OFFSET: 0x0041E786
// FUNCTION: fn_00912
void CCashBargainSaleMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// 0x40ba2b: the last step of the startup asks the DB for the whole list
// OFFSET: 0x0041EB7F
// FUNCTION: fn_00918
void CCashBargainSaleMgr::RequestInit()
{
	CBargainSaleItemInitADBWork* const work = CObjectRecycleMgr<CBargainSaleItemInitADBWork>::Instance()->Get();
	if (work == NULL)
		return;
	work->Init();
	if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
		CObjectRecycleMgr<CBargainSaleItemInitADBWork>::Instance()->Put(work);
}

// 0x40ba5f: a new item waits for its start; an item that is there gets the new numbers and keeps its state
// OFFSET: 0x0041EA27
// FUNCTION: fn_00917
bool CCashBargainSaleMgr::Add(ITEMID in_ITID, int in_Price, int in_Count, int in_StartTime, int in_EndTime)
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (0 == in_ITID)
		return false;
	if (in_Count <= 0)
		return false;
	std::vector<BARGAIN_SALE_ITEM>::iterator it = std::find_if(m_items.begin(), m_items.end(), lcFindITID(in_ITID));
	if (m_items.end() != it)
	{
		it->ITID = in_ITID;
		it->price = in_Price;
		it->count = in_Count;
		it->startTime = in_StartTime;
		it->endTime = in_EndTime;
		InstanceCProcessMgr()->DeleteSchedule(in_ITID);
		InstanceCProcessMgr()->InsertSchedule(N3Scheduler<CProcessMgr>::TASKPTR(new (std::nothrow) lcBargainSaleItemTask(in_ITID)));
		return true;
	}
	m_items.push_back(BARGAIN_SALE_ITEM(in_ITID, in_Price, in_Count, in_StartTime, in_EndTime));
	InstanceCProcessMgr()->InsertSchedule(N3Scheduler<CProcessMgr>::TASKPTR(new (std::nothrow) lcBargainSaleItemTask(in_ITID)));
	return true;
}

// 0x40bbae
// OFFSET: 0x0041EBB6
// FUNCTION: fn_00919
void CCashBargainSaleMgr::Remove(ITEMID in_ITID)
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (0 == in_ITID)
		return;
	std::vector<BARGAIN_SALE_ITEM>::iterator it = std::find_if(m_items.begin(), m_items.end(), lcFindITID(in_ITID));
	if (m_items.end() != it)
		m_items.erase(it);
}

// 0x40bc39
// OFFSET: 0x0041E8B6
// FUNCTION: fn_00916
std::pair<bool, BARGAIN_SALE_ITEM> CCashBargainSaleMgr::Get(const ITEMID in_ITID)
{
	NSYSTEM::NSyncObject sync(m_CS);
	static BARGAIN_SALE_ITEM s_NullItem;
	if (0 == in_ITID)
		return std::make_pair(false, s_NullItem);
	std::vector<BARGAIN_SALE_ITEM>::iterator it = std::find_if(m_items.begin(), m_items.end(), lcFindITID(in_ITID));
	if (m_items.end() == it)
		return std::make_pair(false, s_NullItem);
	BARGAIN_SALE_ITEM item = *it;
	return std::make_pair(true, item);
}

// 0x40bce2: here and in the DB
// OFFSET: 0x0041E674
// FUNCTION: fn_00910
bool CCashBargainSaleMgr::SetState(ITEMID in_ITID, int in_State)
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (0 == in_ITID)
		return false;
	std::vector<BARGAIN_SALE_ITEM>::iterator it = std::find_if(m_items.begin(), m_items.end(), lcFindITID(in_ITID));
	if (m_items.end() == it)
		return false;
	it->state = in_State;
	CBargainSaleItemUpdateADBWork* const work = CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::Instance()->Get();
	if (work != NULL)
	{
		work->Init(in_ITID, it->price, it->count, it->startTime, it->endTime, in_State);
		if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
			CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::Instance()->Put(work);
	}
	return true;
}

// 0x40bd92: returns what is left, not below 0; -1 for an unknown item
// OFFSET: 0x0041E60F
// FUNCTION: fn_00909
int CCashBargainSaleMgr::DecCount(ITEMID in_ITID, int in_Count)
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (0 == in_ITID)
		return -1;
	std::vector<BARGAIN_SALE_ITEM>::iterator it = std::find_if(m_items.begin(), m_items.end(), lcFindITID(in_ITID));
	if (m_items.end() == it)
		return -1;
	it->count -= in_Count;
	return it->count < 0 ? 0 : it->count;
}
