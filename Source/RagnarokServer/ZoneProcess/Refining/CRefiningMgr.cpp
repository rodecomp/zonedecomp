// CRefiningMgr and CRefiningUIMgr (ASB7, see the header).
#include "AegisChanges.h"
#include "ITP.h"
#include "PC.h"
#include "CRefiningMgr.h"

#include "CVarLenPacketPtr.h"
#include "CZoneProcessConfigMgr.h"
#include "ITPMgr.h"
#include "CRefiningPercentage.h"
#include "NLuaMonsterAIMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>

extern CITPMgr g_itpMgr;

// GLOBAL: gl_01997
CRefiningMgr* CRefiningMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

namespace
{
std::string MakeFormatString(const char* in_szFormat, ...)
{
	char buffer[2048 + 1] = { 0 };
	va_list va;
	va_start(va, in_szFormat);
	_vsnprintf(buffer, 2048, in_szFormat, va);
	va_end(va);
	return buffer;
}

// table[in_Key] of the table at the top, on the stack
__forceinline bool PushElement(lua_State* L, int in_Key)
{
	lua_pushinteger(L, in_Key);
	lua_gettable(L, -2);
	return lua_type(L, -1) != LUA_TNIL;
}
}

// ({item levels}, {equipment types}, advanced, lowest and highest refine level, price, event price, down rate, down level,
// item name). The messages of 3 to 9 say table where a number is asked for.
// OFFSET: 0x0071451F
// FUNCTION: fn_19841
static int LuaGlueFunc_InsertRefiningMaterial(lua_State* L)  // 0x71451f
{
	if (!lua_istable(L, -10))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]1st argment is must table").c_str())
	if (!lua_istable(L, -9))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]2nd argment is must table").c_str())
	if (!lua_isnumber(L, -8))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]3rd argment is must table").c_str())
	if (!lua_isnumber(L, -7))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]4th argment is must table").c_str())
	if (!lua_isnumber(L, -6))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]5th argment is must table").c_str())
	if (!lua_isnumber(L, -5))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]6th argment is must table").c_str())
	if (!lua_isnumber(L, -4))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]7th argment is must table").c_str())
	if (!lua_isnumber(L, -3))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]8th argment is must table").c_str())
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]9th argment is must table").c_str())
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, MakeFormatString("[InsertRefiningMaterial]10th argment is must string").c_str())

	const std::string name = lua_tostring(L, -1);
	lua_pop(L, 1);
	const unsigned int itemID = g_itpMgr.GetITID(name.c_str());
	if (itemID == 0)
		LUA_RESULT(L, false, MakeFormatString("unknown item name %s", name.c_str()).c_str())

	CRefiningUIMgr::material material;
	material.m_ItemID = itemID;
	material.m_DownLevel = (unsigned char)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	material.m_DownRate = (unsigned char)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	material.m_EventPrice = (unsigned int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	material.m_Price = (unsigned int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	material.m_MaxRefine = (unsigned char)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	material.m_MinRefine = (unsigned char)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	material.m_bAdvanced = lua_tonumber(L, -1) > 0;
	lua_pop(L, 1);
	for (int i = 1; PushElement(L, i); ++i)
	{
		material.m_EquipType.insert((int)lua_tonumber(L, -1));
		lua_pop(L, 1);
	}
	lua_pop(L, 2);

	for (int i = 1; PushElement(L, i); ++i)
	{
		const unsigned char itemLevel = (unsigned char)(int)lua_tonumber(L, -1);
		CRefiningMgr::GetObj()->GetUIMgr().InsertMaterial(itemLevel, material);
		lua_pop(L, 1);
	}
	lua_pop(L, 2);
	LUA_RESULT(L, true, MakeFormatString("good").c_str())
}

// ({on or off by refine level, from 0}); says it returns two values, but pushes none
// OFFSET: 0x00714AE3
// FUNCTION: fn_19843
static int LuaGlueFunc_SetBroadcastSuccess(lua_State* L)  // 0x714ae3
{
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, MakeFormatString("[SetBroadcastSuccess]1st argment is must table").c_str())
	for (int i = 1; PushElement(L, i); ++i)
	{
		const bool isOn = lua_tonumber(L, -1) > 0;
		CRefiningMgr::GetObj()->GetUIMgr().SetBroadcastSuccess((unsigned char)(i - 1), isOn);
		lua_pop(L, 1);
	}
	lua_pop(L, 2);
	return 2;
}

// OFFSET: 0x007149F3
// FUNCTION: fn_19842
static int LuaGlueFunc_SetBroadcastFail(lua_State* L)  // 0x7149f3
{
	if (!lua_istable(L, -1))
		LUA_RESULT(L, false, MakeFormatString("[SetBroadcastFail]1st argment is must table").c_str())
	for (int i = 1; PushElement(L, i); ++i)
	{
		const bool isOn = 0 != lua_tonumber(L, -1);
		CRefiningMgr::GetObj()->GetUIMgr().SetBroadcastFail((unsigned char)(i - 1), isOn);
		lua_pop(L, 1);
	}
	lua_pop(L, 2);
	return 2;
}

// OFFSET: 0x00713DA3
// FUNCTION: fn_19826
CRefiningUIMgr::CRefiningUIMgr()
	: m_File("refining.lua")
{
	m_BroadcastSuccess.clear();
	m_BroadcastFail.clear();
}

// OFFSET: 0x00714135
// FUNCTION: fn_19835
bool CRefiningUIMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertRefiningMaterial", LuaGlueFunc_InsertRefiningMaterial);
	lua_register(L, "SetBroadcastSuccess", LuaGlueFunc_SetBroadcastSuccess);
	lua_register(L, "SetBroadcastFail", LuaGlueFunc_SetBroadcastFail);

	if (luaL_loadfile(L, m_File.c_str()) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CRefiningUIMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CRefiningUIMgr", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CRefiningUIMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CRefiningUIMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CRefiningUIMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x007142F5
// FUNCTION: fn_19836
void CRefiningUIMgr::InsertMaterial(unsigned char in_ItemLevel, const material& in_Material)
{
	const std::map<unsigned char, std::vector<material> >::iterator iter = m_Material.find(in_ItemLevel);
	std::vector<material>& list = iter != m_Material.end() ? iter->second : m_Material[in_ItemLevel];
	list.push_back(in_Material);
}

// OFFSET: 0x007144DD
// FUNCTION: fn_19839
void CRefiningUIMgr::SetBroadcastSuccess(unsigned char in_RefineLevel, bool in_bOn)
{
	m_BroadcastSuccess[in_RefineLevel] = in_bOn;
}

// OFFSET: 0x007144BB
// FUNCTION: fn_19838
void CRefiningUIMgr::SetBroadcastFail(unsigned char in_RefineLevel, bool in_bOn)
{
	m_BroadcastFail[in_RefineLevel] = in_bOn;
}

// OFFSET: 0x004F5E91
// FUNCTION: fn_05596
CRefiningUIMgr::lcBroadcast CRefiningUIMgr::GetBroadcast(unsigned char in_RefineLevel)
{
	return lcBroadcast(m_BroadcastSuccess[in_RefineLevel], m_BroadcastFail[in_RefineLevel]);
}

// OFFSET: 0x00713FA7
// FUNCTION: fn_19833
static int GetEquipType(unsigned int in_Location)
{
	switch (in_Location)
	{
	case LOCATION_RARM:
	case 0x22:
		return 1;
	case LOCATION_ROBE:
	case LOCATION_ACCESSORY1:
	case LOCATION_BODY:
	case LOCATION_LARM:
	case LOCATION_SHOES:
	case LOCATION_ACCESSORY2:
	case 0x88:
	case LOCATION_HEAD2:
	case LOCATION_HEAD_TB:
	case LOCATION_HEAD_TM:
	case LOCATION_HEAD_TMB:
		return 2;
	case LOCATION_WEAPON_SHADOW:
		return 3;
	case LOCATION_ARMOR_SHADOW:
	case LOCATION_SHIELD_SHADOW:
	case LOCATION_SHOES_SHADOW:
	case LOCATION_R_ACCESSORY_SHADOW:
	case LOCATION_L_ACCESSORY_SHADOW:
		return 4;
	}
	return 0;
}

// OFFSET: 0x00713F5D
// FUNCTION: fn_19832
int CRefiningUIMgr::GetBlacksmithBlessingCount(int in_RefineLevel, int in_Location) const
{
	const int type = GetEquipType(in_Location);
	if (type == 3 || type == 4)
		return 0;
	switch (in_RefineLevel)
	{
	case 7: return 1;
	case 8: return 2;
	case 9: return 3;
	case 10: return 4;
	case 11: return 4;
	}
	return 0;
}

// OFFSET: 0x00714044
// FUNCTION: fn_19834
CRefiningUIMgr::lcRefiningInfo CRefiningUIMgr::GetRefiningInfo(int in_Location, unsigned char in_ItemLevel,
	unsigned char in_RefineLevel, int in_MaterialID) const
{
	const std::vector<material>& materials = m_Material.find(in_ItemLevel)->second;
	const int type = GetEquipType(in_Location);
	for (std::vector<material>::const_iterator iter = materials.begin(); iter != materials.end(); ++iter)
	{
		if (iter->m_EquipType.end() == iter->m_EquipType.find(type))
			continue;
		if (iter->m_MinRefine > in_RefineLevel || iter->m_MaxRefine < in_RefineLevel)
			continue;
		if ((int)iter->m_ItemID != in_MaterialID)
			continue;

		int downLevel = 0;
		if (iter->m_DownRate > 0 && rand() % 100 < iter->m_DownRate)
			downLevel = iter->m_DownLevel;
		const bool isEvent = CZoneProcessConfigMgr::GetObj()->IsRefiningEvent();
		const int percent = CRefiningPercentage::GetObj()->GetPercentage(in_ItemLevel, in_RefineLevel, iter->m_bAdvanced);
		const unsigned int& price = !isEvent ? iter->m_Price : iter->m_EventPrice;
		return lcRefiningInfo(price, downLevel, percent);
	}
	return lcRefiningInfo(-1, -1, -1);
}

// OFFSET: 0x00713D39
// FUNCTION: fn_19824
template<>
CVarLenPacketPtr<PACKET_ZC_REFINING_MATERIAL_LIST, sizeof(PACKET_ZC_REFINING_MATERIAL_LIST)>::CVarLenPacketPtr()
	: m_Vector(sizeof(PACKET_ZC_REFINING_MATERIAL_LIST))
{
	m_Vector.reserve(2 * sizeof(PACKET_ZC_REFINING_MATERIAL_LIST));
}

// OFFSET: 0x00714342
// FUNCTION: fn_19837
void CRefiningUIMgr::SendMaterialList(CPC* in_pPC, int in_Location, short in_Index, unsigned char in_ItemLevel,
	unsigned char in_RefineLevel) const
{
	std::map<unsigned char, std::vector<material> >::const_iterator found = m_Material.find(in_ItemLevel);
	if (found == m_Material.end())
		return;

	CVarLenPacketPtr<PACKET_ZC_REFINING_MATERIAL_LIST, sizeof(PACKET_ZC_REFINING_MATERIAL_LIST)> packet;
	packet->PacketType = 0xaa2;
	packet->index = in_Index;

	const int type = GetEquipType(in_Location);
	if (type == 0)
	{
		PACKET_ZC_REFINING_MATERIAL_LIST fail;
		fail.PacketType = 0xaa2;
		fail.index = -1;
		fail.blacksmithBlessing = 0;
		fail.PacketLength = sizeof(fail);
		in_pPC->Send(sizeof(fail), (const char*)&fail);
		return;
	}

	for (std::vector<material>::const_iterator iter = found->second.begin(); iter != found->second.end(); ++iter)
	{
		if (iter->m_EquipType.end() == iter->m_EquipType.find(type))
			continue;
		if (iter->m_MinRefine > in_RefineLevel || iter->m_MaxRefine < in_RefineLevel)
			continue;
		REFINING_MATERIAL_INFO info;
		info.itemID = iter->m_ItemID;
		info.zeny = CZoneProcessConfigMgr::GetObj()->IsRefiningEvent() ? iter->m_EventPrice : iter->m_Price;
		info.percent = (unsigned char)CRefiningPercentage::GetObj()->GetPercentage(in_ItemLevel, in_RefineLevel,
			iter->m_bAdvanced);
		packet.add((unsigned char*)&info, sizeof(info));
	}
	packet->blacksmithBlessing = (unsigned char)GetBlacksmithBlessingCount(in_RefineLevel, in_Location);
	packet->PacketLength = (short)packet.size();
	in_pPC->Send(packet->PacketLength, (const char*)packet);
}

// OFFSET: 0x0071286D
// FUNCTION: fn_19782
CRefiningMgr::CRefiningMgr()
	: m_bOK(false)
{
	if (!Create())
		return;
	m_bOK = true;
}

// OFFSET: 0x00712AE8
// FUNCTION: fn_19791
bool CRefiningMgr::Create()
{
	if (!CRefiningPercentage::CreateInstance())
		return false;
	return true;
}

// OFFSET: 0x00712978
// FUNCTION: fn_19786
CRefiningMgr::~CRefiningMgr()
{
	CRefiningPercentage::DestroyInstance();
}

// OFFSET: 0x00712AF3
// FUNCTION: fn_19792
bool CRefiningMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CRefiningMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->m_UIMgr.LoadLuaFile())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x00712B7A
// FUNCTION: fn_19794
void CRefiningMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00712B92
// FUNCTION: fn_19795
int CRefiningMgr::GetPercent(int in_ItemLevel, int in_RefineLevel, bool in_Advanced) const
{
	return CRefiningPercentage::GetObj()->GetPercentage(in_ItemLevel, in_RefineLevel, in_Advanced);
}
