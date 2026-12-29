#include "NLuaState.h"

// OFFSET: 0x007586E0
// FUNCTION: fn_22014
NLuaState::NLuaState()
	: m_pLuaState(NULL), m_bOK(false)
{
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x00758702
// FUNCTION: fn_22015
NLuaState::~NLuaState() try
{
	this->Destroy();
} catch (...) {}

// OFFSET: 0x0075875E
// FUNCTION: fn_22017
bool NLuaState::Create()
{
	m_pLuaState = luaL_newstate();
	if (m_pLuaState == NULL)
		return false;
	return true;
}

void NLuaState::Destroy()
{
	if (m_pLuaState != NULL)
	{
		lua_close(m_pLuaState);
		m_pLuaState = NULL;
	}
}
