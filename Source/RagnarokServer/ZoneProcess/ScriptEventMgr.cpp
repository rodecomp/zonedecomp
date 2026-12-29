// CScriptEventMgr (base build: ScriptEventMgr.obj); g_scriptEventMgr (no source) is a stand-in
#include "ScriptEventMgr.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"
CScriptEventMgr::~CScriptEventMgr()
{
	Reset();
}

// OFFSET: 0x006BAFA1
// FUNCTION: fn_17415
void CScriptEventMgr::Process()
{
	std::map<int, CScriptEventHandler*>::iterator it = m_events.begin();
	while (it != m_events.end())
	{
		CScriptEventHandler* handler = it->second;
		if (handler->Proc(false) == 0)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, handler->GetOwnerID(), CM_SET_SCRIPT_EVENT_NO, 0, 0, 0, MSGpar::CVar());
			handler->Free();
			it = m_events.erase(it);
		}
		else
		{
			++it;
		}
	}
}

// OFFSET: 0x006BB090
// FUNCTION: fn_17418
bool CScriptEventMgr::SendMsg(int eventNo, unsigned long msg, int par1, int par2, int par3)
{
	CScriptEventHandler* handler = GetEvent(eventNo);
	if (handler == NULL)
		return false;
	handler->OnMsg(msg, par1, par2, par3);
	return true;
}

// OFFSET: 0x006BAF72
// FUNCTION: fn_17414
CScriptEventHandler* CScriptEventMgr::GetEvent(int eventNo)
{
	std::map<int, CScriptEventHandler*>::iterator it = m_events.find(eventNo);
	if (it == m_events.end())
		return NULL;
	return it->second;
}

// OFFSET: 0x006BAF16
// FUNCTION: fn_17413
void CScriptEventMgr::AddEvent(CScriptEventHandler* handler)
{
	int eventNo = AllocEventNo();
	m_events.insert(std::make_pair(eventNo, handler));
	CCharacterMgr::GetObj()->SendMsg(NULL, handler->GetOwnerID(), CM_SET_SCRIPT_EVENT_NO, eventNo, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x006BB00D
// FUNCTION: fn_17416
void CScriptEventMgr::RemoveEvent(int eventNo)
{
	std::map<int, CScriptEventHandler*>::iterator it = m_events.find(eventNo);
	if (it != m_events.end())
	{
		it->second->Free();
		m_events.erase(it);
	}
}

// OFFSET: 0x006BB04B
// FUNCTION: fn_17417
void CScriptEventMgr::Reset()
{
	for (std::map<int, CScriptEventHandler*>::iterator it = m_events.begin();
		it != m_events.end(); ++it)
	{
		if (it->second != NULL)
			delete it->second;
	}
	m_events.clear();
}
