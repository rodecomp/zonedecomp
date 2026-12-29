// A Lua thread (coroutine) of an NLuaState (common/luautility; the lobby's copy is empty). Members as the base
// build's PDB declares them.
#pragma once

#include "NLuaState.h"

class NLuaThread
{
public:
	bool isOK() const { return m_bOK; }
	operator lua_State*() { return m_pLuaThread; }
	lua_State* GetStatePtr() { return m_pLuaThread; }
	NLuaThread(NLuaState& in_LuaState);
private:
	NLuaThread(const NLuaThread&);
	lua_State* m_pLuaThread;
	bool m_bOK;
public:
	virtual ~NLuaThread();
private:
	bool Create(NLuaState& in_LuaState);
	NLuaThread& operator=(const NLuaThread&);
};
