#pragma once
#include <map>
#include "ScriptEventHandler.h"

// the running script events by number: AddEvent takes a handler and tells its owner the number (message 0xd1);
// Process asks each handler to go on and frees the finished ones
class CScriptEventMgr
{
public:
	~CScriptEventMgr();
	void Process();
	bool SendMsg(int eventNo, unsigned long msg, int par1, int par2, int par3);
	void AddEvent(CScriptEventHandler* handler);
	void RemoveEvent(int eventNo);
private:
	void Reset();
	int AllocEventNo()
	{
		static int g_scriptEventNo = 0;
		return ++g_scriptEventNo;
	}
	CScriptEventHandler* GetEvent(int eventNo);

	std::map<int, CScriptEventHandler*> m_events;
};

extern CScriptEventMgr g_scriptEventMgr;
