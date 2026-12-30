// CCookingSystem: LTCG folds m_cpSelf in for LoadLuaFile's and MakeCookingBooList's `this` (CreateInstance is their
// one caller). mkCook.lua's InsertCookingInfo takes (book, dish, level, ingredients[, created items]); a missing
// fifth argument shifts the others up, and each table holds {item name, count[, rate]}. MakeFormatString is the Lua
// loaders' copy-pasted helper (MonParameterTable, CZoneProcessLocalConfigMgr...): the base build's ICF keeps this
// unit's copy, the first linked.
#include "CCookingSystem.h"
#include "ITPMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>
#include "NLuaMonsterAIMgr.h"

CCookingSystem* CCookingSystem::m_cpSelf = NULL;

namespace
{
// OFFSET: 0x004218FC
// FUNCTION: fn_01013
std::string MakeFormatString(const char* in_szFormat, ...)
{
	char buffer[2048 + 1] = { 0 };
	va_list va;
	va_start(va, in_szFormat);
	_vsnprintf(buffer, 2048, in_szFormat, va);
	va_end(va);
	return buffer;
}
}

// OFFSET: 0x00422060
// FUNCTION: fn_01045
extern "C" int InsertCookingInfo(lua_State* L)
{
	CCookingSystem::_CreatingList createList;
	createList.clear();

	if (lua_type(L, -5) == LUA_TNIL)
	{
		if (!lua_isstring(L, -4))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 1st is must string").c_str());
			return 2;
		}
		if (!lua_isstring(L, -3))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 2nd is must string").c_str());
			return 2;
		}
		if (!lua_isnumber(L, -2))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 3rd is must number").c_str());
			return 2;
		}
		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 4th is must table").c_str());
			return 2;
		}
	}
	else
	{
		if (!lua_isstring(L, -5))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 1st is must string").c_str());
			return 2;
		}
		if (!lua_isstring(L, -4))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 2nd is must string").c_str());
			return 2;
		}
		if (!lua_isnumber(L, -3))
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 3rd is must number").c_str());
			return 2;
		}
		if (lua_type(L, -2) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 4th is must table").c_str());
			return 2;
		}
		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("argment 5th is must table").c_str());
			return 2;
		}

		for (int index = 1; ; ++index)
		{
			lua_pushinteger(L, index);
			lua_gettable(L, -2);
			if (lua_type(L, -1) == LUA_TNIL)
				break;

			if (lua_type(L, -1) != LUA_TTABLE)
			{
				lua_pushboolean(L, false);
				lua_pushstring(L, MakeFormatString("Cooking element(%d) is must table", index).c_str());
				return 2;
			}

			CCookingSystem::_CreatingInfo info;
			lua_pushinteger(L, 1);
			lua_gettable(L, -2);
			std::string itemName = lua_tostring(L, -1);
			info.ITID = g_itpMgr.GetITID(itemName.c_str());
			lua_pop(L, 1);
			lua_pushinteger(L, 2);
			lua_gettable(L, -2);
			info.num = static_cast<unsigned short>(lua_tonumber(L, -1));
			lua_pop(L, 1);
			lua_pushinteger(L, 3);
			lua_gettable(L, -2);
			info.Rate = static_cast<int>(lua_tonumber(L, -1));
			lua_pop(L, 1);
			lua_pop(L, 1);

			if (0 == info.ITID)
			{
				lua_pushboolean(L, false);
				lua_pushstring(L, MakeFormatString("item [%s] is not found!", itemName.c_str()).c_str());
				return 2;
			}
			createList.push_back(info);
		}
		lua_pop(L, 2);
	}

	CCookingSystem::_StuffList stuffList;
	for (int index = 1; ; ++index)
	{
		lua_pushinteger(L, index);
		lua_gettable(L, -2);
		if (lua_type(L, -1) == LUA_TNIL)
			break;

		if (lua_type(L, -1) != LUA_TTABLE)
		{
			lua_pushboolean(L, false);
			lua_pushstring(L, MakeFormatString("Cooking element(%d) is must table", index).c_str());
			return 2;
		}

		// one stuff, in its own block: it shares its stack room with the error message above
		{
			CCookingSystem::_StuffInfo info;
			lua_pushinteger(L, 1);
			lua_gettable(L, -2);
			std::string itemName = lua_tostring(L, -1);
			info.ITID = g_itpMgr.GetITID(itemName.c_str());
			lua_pop(L, 1);
			lua_pushinteger(L, 2);
			lua_gettable(L, -2);
			info.num = static_cast<unsigned short>(lua_tonumber(L, -1));
			lua_pop(L, 1);
			lua_pop(L, 1);

			if (0 == info.ITID)
			{
				lua_pushboolean(L, false);
				lua_pushstring(L, MakeFormatString("item [%s] is not found!", itemName.c_str()).c_str());
				return 2;
			}
			stuffList.push_back(info);
		}
	}
	lua_pop(L, 2);

	const int level = static_cast<int>(lua_tonumber(L, -1));
	lua_pop(L, 1);
	std::string cookItemName = lua_tostring(L, -1);
	lua_pop(L, 1);
	std::string bookItemName = lua_tostring(L, -1);
	lua_pop(L, 1);

	const ITEMID cookITID = g_itpMgr.GetITID(cookItemName.c_str());
	const ITEMID bookITID = g_itpMgr.GetITID(bookItemName.c_str());
	if (0 == bookITID)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("BookItem [%s] is not found!", bookItemName.c_str()).c_str());
		return 2;
	}
	if (0 == cookITID)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("CookItem [%s] is not found!", cookItemName.c_str()).c_str());
		return 2;
	}

	InstanceCCookingSystem()->InsertCookingInfo(bookITID, cookITID, level, stuffList, createList);
	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// OFFSET: 0x0042174B
// FUNCTION: fn_01011
bool CCookingSystem::LoadLuaFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

#define L luaState
	luaL_openlibs(L);
	lua_register(L, "InsertCookingInfo", ::InsertCookingInfo);

	if (luaL_loadfile(L, m_Load_LuaFileName.c_str()) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCookingSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCookingSystem::LoadLuaFile()", MB_OK);
		return false;
	}

	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CCookingSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CCookingSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CCookingSystem::LoadLuaFile()", MB_OK);
		return false;
	}

	return true;
}

// OFFSET: 0x00420EC3
// FUNCTION: fn_00986
CCookingSystem::CCookingSystem()
	: m_isOK(false), m_Load_LuaFileName("mkCook.lua")
{
	m_isOK = true;
}

// OFFSET: 0x00421428
// FUNCTION: fn_01004
bool CCookingSystem::CreateInstance()
{
	m_cpSelf = new(std::nothrow) CCookingSystem();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->IsOK())
		return false;
	if (!m_cpSelf->LoadLuaFile())
		return false;
	m_cpSelf->MakeCookingBooList();
	return true;
}

// OFFSET: 0x00421489
// FUNCTION: fn_01005
void CCookingSystem::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00421697
// FUNCTION: fn_01010
void CCookingSystem::InsertCookingInfo(const _ITIDKey in_BookITID, const _ITIDKey in_CookITID,
	const int in_Level, const _StuffList& in_StuffList, const _CreatingList& in_CreatingList)
{
	m_CookingInfo[in_BookITID][in_CookITID] = in_StuffList;
	if (in_CreatingList.size() != 0)
		m_CreatingItemInfo[in_BookITID][in_CookITID] = in_CreatingList;
	m_CookofLevel[in_CookITID] = static_cast<ITEMID>(in_Level);
}

// OFFSET: 0x004218C8
// FUNCTION: fn_01012
void CCookingSystem::MakeCookingBooList()
{
	for (std::map<const _ITIDKey, _CookingItemInfo>::const_iterator iter = m_CookingInfo.begin();
		iter != m_CookingInfo.end(); ++iter)
		m_CookingBookList.push_back(iter->first);
}

// OFFSET: 0x004214DF
// FUNCTION: fn_01007
void CCookingSystem::GetCookingList(const std::vector<AEGIS_CONST_ELEM _ITIDKey>& in_BookList,
	std::map<const _ITIDKey, _StuffList>& out_CookingList)
{
	for (std::vector<AEGIS_CONST_ELEM _ITIDKey>::const_iterator book = in_BookList.begin(); book != in_BookList.end();
		++book)
	{
		std::map<const _ITIDKey, _CookingItemInfo>::const_iterator iter = m_CookingInfo.find(*book);
		if (iter == m_CookingInfo.end())
			continue;

		out_CookingList.insert(iter->second.begin(), iter->second.end());
	}
}

// OFFSET: 0x004215DC
// FUNCTION: fn_01009
const CCookingSystem::_StuffList& CCookingSystem::GetStuffList(const _ITIDKey in_ITID)
{
	static _StuffList ZeroSuffInfo;

	for (std::map<const _ITIDKey, _CookingItemInfo>::const_iterator iter = m_CookingInfo.begin();
		iter != m_CookingInfo.end(); ++iter)
	{
		_CookingItemInfo::const_iterator cook = iter->second.find(in_ITID);
		if (cook != iter->second.end())
			return cook->second;
	}
	return ZeroSuffInfo;
}

// OFFSET: 0x004214AE
// FUNCTION: fn_01006
int CCookingSystem::GetCookLevel(const _ITIDKey in_ITID) const
{
	std::map<const _ITIDKey, unsigned short>::const_iterator iter = m_CookofLevel.find(in_ITID);
	if (iter == m_CookofLevel.end())
		return 0;
	return iter->second;
}

// OFFSET: 0x00421521
// FUNCTION: fn_01008
const CCookingSystem::_CreatingList& CCookingSystem::GetCreateItemList(const _ITIDKey in_ITID)
{
	static _CreatingList ZeroCreatingInfo;

	for (std::map<const _ITIDKey, _CreatingItemInfo>::const_iterator iter = m_CreatingItemInfo.begin();
		iter != m_CreatingItemInfo.end(); ++iter)
	{
		_CreatingItemInfo::const_iterator cook = iter->second.find(in_ITID);
		if (cook != iter->second.end())
			return cook->second;
	}
	return ZeroCreatingInfo;
}

#include "ThreadText.h"
#include "CClanSystemAsb7.inl"

// OFFSET: 0x006C2A51
// FUNCTION: fn_17714
template std::map<int, CClanSystem::ClanInfo>::map();

// OFFSET: 0x006C3075
// FUNCTION: fn_17733
void CClanSystem::InsertClan(unsigned long in_ClanID, const ClanInfo& in_Info)
{
	m_ClanInfo[in_ClanID] = in_Info;
}

// OFFSET: 0x006C31D8
// FUNCTION: fn_17737
CClanSystem::ClanInfo* CClanSystem::FindClanByMaster(const std::string& in_MasterName)
{
	for (std::map<int, ClanInfo>::iterator it = m_ClanInfo.begin(); it != m_ClanInfo.end(); ++it)
	{
		if (it->second.m_MasterName.compare(in_MasterName) == 0)
			return &it->second;
	}
	return NULL;
}

// OFFSET: 0x006C3218
// FUNCTION: fn_17738
CClanSystem::ClanInfo* CClanSystem::FindClan(unsigned long in_ClanID)
{
	std::map<int, ClanInfo>::iterator it = m_ClanInfo.find(in_ClanID);
	if (it != m_ClanInfo.end())
		return &it->second;
	return NULL;
}

// OFFSET: 0x006C37CC
// FUNCTION: fn_17747
void CClanSystem::SendClanInfo(CPC* in_cpPC, const ClanInfo& in_Info)
{
	const int size = sizeof(PACKET_ZC_CLANINFO) + 24 * (in_Info.m_AllyClanName.size() + in_Info.m_AntagonistClanName.size());
	PACKET_ZC_CLANINFO* packet = static_cast<PACKET_ZC_CLANINFO*>(_malloca(size));
	if (packet == NULL)
		return;
	packet->PacketType = HEADER_ZC_CLANINFO;
	packet->PacketLength = static_cast<short>(size);
	packet->EmblemID = in_Info.m_EmblemID;
	packet->NumAlly = static_cast<unsigned char>(in_Info.m_AllyClanName.size());
	packet->NumAntagonist = static_cast<unsigned char>(in_Info.m_AntagonistClanName.size());
	strcpy_s(packet->ClanName, sizeof(packet->ClanName), in_Info.m_ClanName.c_str());
	strcpy_s(packet->MasterName, sizeof(packet->MasterName), in_Info.m_MasterName.c_str());
	strcpy_s(packet->MapName, sizeof(packet->MapName), in_Info.m_MapName.c_str());
	char* name = reinterpret_cast<char*>(packet + 1);
	std::for_each(in_Info.m_AllyClanName.begin(), in_Info.m_AllyClanName.end(), [&name](const std::string& in_Name)
	{
		strcpy_s(name, 24, in_Name.c_str());
		name += 24;
	});
	std::for_each(in_Info.m_AntagonistClanName.begin(), in_Info.m_AntagonistClanName.end(), [&name](const std::string& in_Name)
	{
		strcpy_s(name, 24, in_Name.c_str());
		name += 24;
	});
	in_cpPC->Send(packet->PacketLength, (const char*)packet);
	_freea(packet);
}

namespace
{
// OFFSET: 0x006C2EF1
// FUNCTION: fn_17727
void lcBroadCastClanConnectInfo::operator()(CPC* in_cpPC)
{
	if (m_ClanID == in_cpPC->GetEffective(EFST_CLAN_INFO, 0))
		in_cpPC->Send(sizeof(m_Packet), (const char*)&m_Packet);
}

// OFFSET: 0x006C2EBB
// FUNCTION: fn_17726
void lcBroadCastChatMsg::operator()(CPC* in_cpPC)
{
	if (m_ClanID == in_cpPC->GetEffective(EFST_CLAN_INFO, 0))
	{
		const PACKET_ZC_NOTIFY_CLAN_CHAT* packet = &m_Packet;
		in_cpPC->Send(packet->PacketLength, (const char*)packet);
	}
}
}
