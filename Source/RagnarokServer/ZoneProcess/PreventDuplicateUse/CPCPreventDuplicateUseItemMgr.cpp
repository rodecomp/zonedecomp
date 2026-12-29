// CPCPreventDuplicateUseItemMgr and CPCPreventDuplicateUseEfstItemMgr (ASB7, see the header).
#include "PC.h"
#include "CPCPreventDuplicateUseItemMgr.h"

#include "EStateTypeInfoMgr.h"
#include "ITPMgr.h"
#include "NLuaMonsterAIMgr.h"
#include <new>

extern CITPMgr g_itpMgr;

CPCPreventDuplicateUseItemMgr* CPCPreventDuplicateUseItemMgr::m_cpSelf = NULL;
CPCPreventDuplicateUseEfstItemMgr* CPCPreventDuplicateUseEfstItemMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

// OFFSET: 0x00457723
// FUNCTION: fn_02677
static int LuaGlueFunc_registerPreventDuplicateUserItemList(lua_State* L)  // 0x457723
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "registerPreventDuplicateUserItemList check datatype #1 arg")
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "registerPreventDuplicateUserItemList check datatype #2 arg")
	const std::string itemName = lua_tostring(L, -2);
	const int ITID = g_itpMgr.GetITID(itemName.c_str());
	if (ITID <= 0)
		LUA_RESULT(L, false, itemName.c_str())

	// ASB7's own mistake: the condition looks at the table, not at the entry, so it always holds. The end of the list is
	// then taken for an entry that is no string: every call says false, after it has added the whole list.
	for (int i = 1; lua_type(L, -1) != LUA_TNIL; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (!lua_isstring(L, -1))
			LUA_RESULT(L, false, "registerPreventDuplicateUserItemList argument is must string")
		const std::string name = lua_tostring(L, -1);
		const int id = g_itpMgr.GetITID(name.c_str());
		if (id <= 0)
			LUA_RESULT(L, false, name.c_str())
		const std::pair<bool, std::string> result = CPCPreventDuplicateUseItemMgr::GetObj()->Add(ITID, id);
		if (!result.first)
			LUA_RESULT(L, false, result.second.c_str())
		lua_pop(L, 1);
	}
	LUA_RESULT(L, true, std::string("good").c_str())
}

// OFFSET: 0x00456EE9
// FUNCTION: fn_02663
CPCPreventDuplicateUseItemMgr::CPCPreventDuplicateUseItemMgr()
	: m_bOK(false)
{
	m_bOK = true;
}

// OFFSET: 0x004574B2
// FUNCTION: fn_02673
bool CPCPreventDuplicateUseItemMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CPCPreventDuplicateUseItemMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->LoadLuaFile())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0045753D
// FUNCTION: fn_02674
void CPCPreventDuplicateUseItemMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x004575A5
// FUNCTION: fn_02676
bool CPCPreventDuplicateUseItemMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "registerPreventDuplicateUserItemList", LuaGlueFunc_registerPreventDuplicateUserItemList);
	if (luaL_loadfile(L, "PreventDuplicateUseItemList.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPCPreventDuplicateUseItemMgr #1", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPCPreventDuplicateUseItemMgr #2", MB_OK);
		return false;
	}
	lua_getglobal(L, "process");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPCPreventDuplicateUseItemMgr #3", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "Err : 2nd value must be string", "CPCPreventDuplicateUseItemMgr #4", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("Err : reason > ") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CPCPreventDuplicateUseItemMgr", MB_OK);
		return false;
	}
	return true;
}

// FOLDED: fn_02668
std::pair<bool, std::string> CPCPreventDuplicateUseItemMgr::Add(int in_ITID, int in_OwnedITID)
{
	if (in_ITID <= 0 || in_OwnedITID <= 0)
		return std::make_pair(false, "bad");

	m_List[in_ITID].push_back(in_OwnedITID);
	return std::make_pair(true, "good");
}

// FOLDED: fn_02667
const std::vector<int>& CPCPreventDuplicateUseItemMgr::GetList(int in_ITID)
{
	std::map<int, std::vector<int> >::iterator iter = m_List.find(in_ITID);
	if (iter == m_List.end())
		return m_List[0];

	return iter->second;
}

// OFFSET: 0x00457562
// FUNCTION: fn_02675
bool CPCPreventDuplicateUseItemMgr::IsPossible(CPC* in_pPC, int in_ITID)
{
	const std::vector<int>& list = GetList(in_ITID);
	for (std::vector<int>::const_iterator iter = list.begin(); iter != list.end(); ++iter)
	{
		if (in_pPC->IsExistItem(*iter, 1, true) == true)
			return false;
	}
	return true;
}

// OFFSET: 0x004572AC
// FUNCTION: fn_02672
static int LuaGlueFunc_registerPreventDuplicateUseEfstItemList(lua_State* L)  // 0x4572ac
{
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "registerPreventDuplicateUseEfstItemList check datatype #1 arg must be string")
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, "registerPreventDuplicateUseEfstItemList check datatype #2 arg must be table")
	const std::string itemName = lua_tostring(L, -2);
	const int ITID = g_itpMgr.GetITID(itemName.c_str());
	if (ITID <= 0)
		LUA_RESULT(L, false, itemName.c_str())

	// the same mistake as in registerPreventDuplicateUserItemList
	for (int i = 1; lua_type(L, -1) != LUA_TNIL; ++i)
	{
		lua_pushinteger(L, i);
		lua_gettable(L, -2);
		if (!lua_isstring(L, -1))
			LUA_RESULT(L, false, "registerPreventDuplicateUseEfstItemList argument is must string")
		const std::string name = lua_tostring(L, -1);
		const int id = EStateTypeInfoMgr::GetObj()->GetEStateID(name.c_str());
		if (id <= 0)
			LUA_RESULT(L, false, name.c_str())
		const std::pair<bool, std::string> result = CPCPreventDuplicateUseEfstItemMgr::GetObj()->Add(ITID, id);
		if (!result.first)
			LUA_RESULT(L, false, result.second.c_str())
		lua_pop(L, 1);
	}
	LUA_RESULT(L, true, std::string("good").c_str())
}

CPCPreventDuplicateUseEfstItemMgr::CPCPreventDuplicateUseEfstItemMgr()
	: m_bOK(false)
{
	m_bOK = true;
}

bool CPCPreventDuplicateUseEfstItemMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CPCPreventDuplicateUseEfstItemMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->LoadLuaFile())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

void CPCPreventDuplicateUseEfstItemMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0045710E
// FUNCTION: fn_02670
bool CPCPreventDuplicateUseEfstItemMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "registerPreventDuplicateUseEfstItemList", LuaGlueFunc_registerPreventDuplicateUseEfstItemList);
	if (luaL_loadfile(L, "PreventDuplicateUseEfstItemList.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPCPreventDuplicateUseEfstItemMgr #1", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPCPreventDuplicateUseEfstItemMgr #2", MB_OK);
		return false;
	}
	lua_getglobal(L, "process");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CPCPreventDuplicateUseEfstItemMgr #3", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "Err : 2nd value must be string", "CPCPreventDuplicateUseEfstItemMgr #4", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("Err : reason > ") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CPCPreventDuplicateUseEfstItemMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x0045704F
// FUNCTION: fn_02668
std::pair<bool, std::string> CPCPreventDuplicateUseEfstItemMgr::Add(int in_ITID, int in_EfstID)
{
	if (in_ITID <= 0 || in_EfstID <= 0)
		return std::make_pair(false, "bad");

	m_List[in_ITID].push_back(in_EfstID);
	return std::make_pair(true, "good");
}

// OFFSET: 0x0045700B
// FUNCTION: fn_02667
const std::vector<int>& CPCPreventDuplicateUseEfstItemMgr::GetList(int in_ITID)
{
	std::map<int, std::vector<int> >::iterator iter = m_List.find(in_ITID);
	if (iter == m_List.end())
		return m_List[0];

	return iter->second;
}

// OFFSET: 0x004570CD
// FUNCTION: fn_02669
bool CPCPreventDuplicateUseEfstItemMgr::IsPossible(CPC* in_pPC, int in_ITID)
{
	const std::vector<int>& list = GetList(in_ITID);
	for (std::vector<int>::const_iterator iter = list.begin(); iter != list.end(); ++iter)
	{
		if (in_pPC->GetEffective(*iter, 0) != 0)
			return false;
	}
	return true;
}
