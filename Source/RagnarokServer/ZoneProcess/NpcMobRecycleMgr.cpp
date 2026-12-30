#include <new>
#include <windows.h>
#include "NpcMobRecycleMgr.h"
#include "NpcMob.h"
#include "NCriticalErrorLog.h"
#include "ZoneEnums.h"

CNpcMobRecycleMgr* CNpcMobRecycleMgr::m_cpSelf = NULL;

// OFFSET: 0x00568C36
// FUNCTION: fn_07480
CNpcMobRecycleMgr::CNpcMobRecycleMgr(int in_Max)
{
	m_Count = 0;
	m_Max = in_Max;
	m_bInit = true;
}

// OFFSET: 0x00568C72
// FUNCTION: fn_07481
CNpcMobRecycleMgr::~CNpcMobRecycleMgr()
{
	for (std::list<CNpcMob*>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		if (*iter != NULL)
		{
			delete *iter;
		}
	}
}

// OFFSET: 0x00568CD5
// FUNCTION: fn_07482
bool CNpcMobRecycleMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
	{
		return false;
	}
	int num = GetPrivateProfileIntA("NPCMOB", "recycle object generator num", 3000, ".\\RO.inf");
	if (num < 10)
	{
		num = 10;
	}
	if (num > 3000)
	{
		num = 3000;
	}
	m_cpSelf = new(std::nothrow) CNpcMobRecycleMgr(num);
	if (m_cpSelf == NULL)
	{
		return false;
	}
	if (!m_cpSelf->m_bInit)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x00568D7B
// FUNCTION: fn_07483
void CNpcMobRecycleMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00568E8F
// FUNCTION: fn_07485
void CNpcMobRecycleMgr::Process()
{
	if (m_Count < m_Max)
	{
		++m_Count;
		CNpcMob* mob = new(std::nothrow) CNpcMob();
		if (mob != NULL)
		{
			this->Put(mob);
		}
	}
}

// OFFSET: 0x00568EE3
// FUNCTION: fn_07486
void CNpcMobRecycleMgr::Put(CNpcMob* in_cpNpcMob)
{
	if (in_cpNpcMob == NULL)
	{
		return;
	}
	m_List.push_back(in_cpNpcMob);
}

// OFFSET: 0x00568DA0
// FUNCTION: fn_07484
CNpcMob* CNpcMobRecycleMgr::Get()
{
	if (m_List.empty())
	{
		return new(std::nothrow) CNpcMob();
	}
	CNpcMob* mob = m_List.front();
	m_List.pop_front();
	// 0x5116cf: a recycled object that isn't there or isn't a monster is logged and replaced
	if (mob == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcmobrecyclemgr.cpp", 0x3b, "cpNpcMob is null");
		return new(std::nothrow) CNpcMob();
	}
	if (mob->GetType() != NPC_MOB_TYPE)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcmobrecyclemgr.cpp", 0x40, "cpNpcMob(0x%X), mob tpye (%d)  ", mob, mob->GetType());
		delete mob;
		return new(std::nothrow) CNpcMob();
	}
	mob->RecycleInit();  // 0x568e84
	return mob;
}
