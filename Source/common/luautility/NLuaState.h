// A Lua state that closes itself (common/luautility; the lobby's copy is empty). Members as the base build's PDB
// declares them.
#pragma once

#include "nlua.h"

class NLuaState
{
	lua_State* m_pLuaState;
	bool m_bOK;
	bool Create();
	void Destroy();
public:
	bool isOK() const { return m_bOK; }
	operator lua_State*() { return m_pLuaState; }
	lua_State* operator()() { return m_pLuaState; }
	NLuaState();
private:
	NLuaState(const NLuaState&);
public:
	virtual ~NLuaState();
private:
	NLuaState& operator=(const NLuaState&);
};
