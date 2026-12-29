#include "NLuaThread.h"

// OFFSET: 0x0076FBB3
// FUNCTION: fn_22542
NLuaThread::NLuaThread(NLuaState& in_LuaState)
	: m_pLuaThread(NULL), m_bOK(false)
{
	if (this->Create(in_LuaState))
		m_bOK = true;
}

// OFFSET: 0x0076FBDE
// FUNCTION: fn_22543
NLuaThread::~NLuaThread()
{
	m_pLuaThread = NULL;
}

// OFFSET: 0x0076FC0B
// FUNCTION: fn_22545
bool NLuaThread::Create(NLuaState& in_LuaState)
{
	m_pLuaThread = lua_newthread(in_LuaState);
	if (m_pLuaThread == NULL)
		return false;
	return true;
}
