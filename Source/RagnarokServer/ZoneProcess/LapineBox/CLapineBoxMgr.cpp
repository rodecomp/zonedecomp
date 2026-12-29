// CLapineDdukddakBoxMgr and CLapineUpgradeBoxMgr (ASB7, see the header).
#include "../PC.h"  // first: winsock2.h before windows.h
#include "CLapineBoxMgr.h"

#include "../ITPMgr.h"
#include "../ZoneProcessStuff.h"
#include "../../../common/luautility/NLuaState.h"
#include "../../shared/ThreadText.h"
#include <algorithm>
#include <new>

extern CITPMgr g_itpMgr;

CLapineDdukddakBoxMgr* CLapineDdukddakBoxMgr::m_cpSelf = NULL;
CLapineUpgradeBoxMgr* CLapineUpgradeBoxMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

namespace
{
enum { MAX_REFINE = 20 };

// table[in_Key] of the table at the top, on the stack
__forceinline bool PushElement(lua_State* L, int in_Key)
{
	lua_pushinteger(L, in_Key);
	lua_gettable(L, -2);
	return lua_type(L, -1) != LUA_TNIL;
}
}

// ({{item name, count}...}, least refining level, stacks needed, box name)
// OFFSET: 0x004483C6
// FUNCTION: fn_02346
static int LuaGlueFunc_registerLapineDdukddakBoxSourceInfo(lua_State* L)  // 0x4483c6
{
	if (!lua_istable(L, -4))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxSourceInfo check datatype arg #1")
	if (!lua_isnumber(L, -3))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxSourceInfo check datatype arg #2")
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxSourceInfo check datatype arg #3")
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxSourceInfo check datatype arg #4")

	const std::string boxName = lua_tostring(L, -1);
	const int boxITID = g_itpMgr.GetITID(boxName.c_str());
	lua_pop(L, 1);
	const unsigned int needCount = (unsigned int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	const unsigned short needRefine = (unsigned short)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	if (boxITID == 0)
		LUA_RESULT(L, false, "failed at registerLapineDdukddakBoxSourceInfo check scrollItemID")
	if (!CLapineDdukddakBoxMgr::GetObj()->MakeLapineDdukddakBoxSourceInfo(boxITID, needCount, needRefine))
		LUA_RESULT(L, false, "failed at MakeLapineDdukddakBoxSourceInfo")

	for (int i = 1; PushElement(L, i); ++i)
	{
		if (!lua_istable(L, -1))
			LUA_RESULT(L, false, "registerLapineDdukddakBoxSourceInfo check datatype arg #1")
		lua_pushinteger(L, 1);
		lua_gettable(L, -2);
		const std::string name = lua_tostring(L, -1);
		const int ITID = g_itpMgr.GetITID(name.c_str());  // an unknown name goes in as 0
		lua_pop(L, 1);
		lua_pushinteger(L, 2);
		lua_gettable(L, -2);
		const unsigned int count = (unsigned int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pop(L, 1);
		if (!CLapineDdukddakBoxMgr::GetObj()->AddLapineDdukddakBoxSourceItemInfo(boxITID, ITID, count))
			LUA_RESULT(L, false, "failed at AddLapineDdukddakBoxSourceItemInfo")
	}
	lua_pop(L, 2);
	LUA_RESULT(L, true, "good")
}

// ({{item name, count, ratio}...}, {ratio by refining level}, option group, box name)
// OFFSET: 0x00447F7E
// FUNCTION: fn_02345
static int LuaGlueFunc_registerLapineDdukddakBoxResultInfo(lua_State* L)  // 0x447f7e
{
	if (!lua_istable(L, -4))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxResultInfo check datatype arg #1")
	if (!lua_istable(L, -3))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxResultInfo check datatype arg #2")
	if (!lua_isstring(L, -2))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxResultInfo check datatype arg #3")
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, "registerLapineDdukddakBoxResultInfo check datatype arg #4")

	const std::string boxName = lua_tostring(L, -1);
	const int boxITID = g_itpMgr.GetITID(boxName.c_str());
	lua_pop(L, 1);
	if (boxITID == 0)
		LUA_RESULT(L, false, "failed at registerLapineDdukddakBoxResultInfo check scrollItemID")
	const std::string optionGroup = lua_tostring(L, -1);
	lua_pop(L, 1);
	std::vector<int> refineRatio;
	unsigned int refineRatioSum = 0;
	for (int i = 1; PushElement(L, i); ++i)
	{
		if (!lua_isnumber(L, -1))
			LUA_RESULT(L, false, "registerLapineDdukddakBoxResultInfo check datatype arg #5")
		const unsigned short ratio = (unsigned short)(int)lua_tonumber(L, -1);
		refineRatio.push_back(ratio);
		refineRatioSum += ratio;
		lua_pop(L, 1);
	}
	lua_pop(L, 2);
	if (!CLapineDdukddakBoxMgr::GetObj()->MakeLapineDdukddakBoxResultInfo(boxITID, optionGroup, refineRatioSum, refineRatio))
		LUA_RESULT(L, false, "failed at MakeLapineDdukddakBoxResultInfo")

	unsigned int itemRatioSum = 0;
	for (int i = 1; PushElement(L, i); ++i)
	{
		if (!lua_istable(L, -1))
			LUA_RESULT(L, false, "registerLapineDdukddakBoxResultInfo check datatype arg #6")
		lua_pushinteger(L, 1);
		lua_gettable(L, -2);
		const std::string name = lua_tostring(L, -1);
		const int ITID = g_itpMgr.GetITID(name.c_str());
		lua_pop(L, 1);
		lua_pushinteger(L, 2);
		lua_gettable(L, -2);
		const unsigned int count = (unsigned int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pushinteger(L, 3);
		lua_gettable(L, -2);
		const unsigned int ratio = (unsigned int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		if (ratio < 1)
			LUA_RESULT(L, false, "failed at registerLapineDdukddakBoxResultInfo resultItemPickRatio")
		itemRatioSum += ratio;
		lua_pop(L, 1);
		if (ITID <= 0)
			LUA_RESULT(L, false, ThreadText("not found item %s", name.c_str()))
		if (g_itpMgr.GetInventoryItemType(ITID) == INVENTORYITEMTYPE_EQUIPITEM && count > 1)
			LUA_RESULT(L, false, "failed at registerLapineDdukddakBoxResultInfo equip item count")
		if (!CLapineDdukddakBoxMgr::GetObj()->AddLapineDdukddakBoxResultItemInfo(boxITID, ITID, ratio, count))
			LUA_RESULT(L, false, "failed at AddLapineDdukddakBoxResultItemInfo")
	}
	lua_pop(L, 2);
	CLapineDdukddakBoxMgr::GetObj()->SetItemRatioSum(boxITID, itemRatioSum);
	LUA_RESULT(L, true, "good")
}

// ({{item name}...}, slots must be empty, random options needed, least refining level, box name)
// OFFSET: 0x00449EFF
// FUNCTION: fn_02403
static int LuaGlueFunc_registerLapineUpgradeBoxTargetInfo(lua_State* L)  // 0x449eff
{
	if (!lua_istable(L, -5))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxTargetInfo check datatype arg #1")
	if (!lua_isboolean(L, -4))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxTargetInfo check datatype arg #2")
	if (!lua_isnumber(L, -3))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxTargetInfo check datatype arg #3")
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxTargetInfo check datatype arg #4")
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxTargetInfo check datatype arg #5")

	const std::string boxName = lua_tostring(L, -1);
	const int boxITID = g_itpMgr.GetITID(boxName.c_str());
	lua_pop(L, 1);
	const unsigned int needRefine = (unsigned int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	const unsigned int needOptionCount = (unsigned short)(int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	const bool noCard = lua_toboolean(L, -1) != 0;
	lua_pop(L, 1);
	if (boxITID == 0)
		LUA_RESULT(L, false, "failed at registerLapineUpgradeBoxTargetInfo check scrollItemID")
	if (!CLapineUpgradeBoxMgr::GetObj()->MakeLapineUpgradeBoxTargetInfo(boxITID, (unsigned short)needRefine, (unsigned short)needOptionCount, noCard))
		LUA_RESULT(L, false, "failed at MakeLapineUpgradeBoxTargetInfo")

	for (int i = 1; PushElement(L, i); ++i)
	{
		if (!lua_istable(L, -1))
			LUA_RESULT(L, false, "registerLapineUpgradeBoxTargetInfo check datatype arg #1")
		lua_pushinteger(L, 1);
		lua_gettable(L, -2);
		const std::string name = lua_tostring(L, -1);
		const int ITID = g_itpMgr.GetITID(name.c_str());  // an unknown name goes in as 0
		lua_pop(L, 1);
		lua_pop(L, 1);
		if (!CLapineUpgradeBoxMgr::GetObj()->AddLapineUpgradeBoxTargetItemInfo(boxITID, ITID))
			LUA_RESULT(L, false, "failed at AddLapineUpgradeBoxTargetItemInfo")
	}
	lua_pop(L, 2);
	LUA_RESULT(L, true, "good")
}

// ({{item name, count, ratio}...} for a failure, {ratio by refining level}, option group, success rate, box name)
// OFFSET: 0x00449AAA
// FUNCTION: fn_02402
static int LuaGlueFunc_registerLapineUpgradeBoxResultInfo(lua_State* L)  // 0x449aaa
{
	if (!lua_istable(L, -5))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxResultInfo check datatype arg #1")
	if (!lua_istable(L, -4))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxResultInfo check datatype arg #2")
	if (!lua_isstring(L, -3))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxResultInfo check datatype arg #3")
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxResultInfo check datatype arg #4")
	if (!lua_isstring(L, -1))
		LUA_RESULT(L, false, "registerLapineUpgradeBoxResultInfo check datatype arg #5")

	const std::string boxName = lua_tostring(L, -1);
	const int boxITID = g_itpMgr.GetITID(boxName.c_str());
	lua_pop(L, 1);
	if (boxITID == 0)
		LUA_RESULT(L, false, "failed at registerLapineUpgradeBoxResultInfo check scrollItemID")
	const unsigned int successRate = (unsigned int)lua_tonumber(L, -1);
	lua_pop(L, 1);
	const std::string optionGroup = lua_tostring(L, -1);
	lua_pop(L, 1);
	std::vector<int> refineRatio;
	unsigned int refineRatioSum = 0;
	for (int i = 1; PushElement(L, i); ++i)
	{
		if (!lua_isnumber(L, -1))
			LUA_RESULT(L, false, "registerLapineUpgradeBoxResultInfo check datatype arg #5")
		const unsigned short ratio = (unsigned short)(int)lua_tonumber(L, -1);
		refineRatio.push_back(ratio);
		refineRatioSum += ratio;
		lua_pop(L, 1);
	}
	lua_pop(L, 2);
	if (!CLapineUpgradeBoxMgr::GetObj()->MakeLapineUpgradeBoxResultInfo(boxITID, (unsigned short)successRate, optionGroup, refineRatioSum, refineRatio))
		LUA_RESULT(L, false, "failed at MakeLapineUpgradeBoxResultInfo")

	unsigned int itemRatioSum = 0;
	for (int i = 1; PushElement(L, i); ++i)
	{
		if (!lua_istable(L, -1))
			LUA_RESULT(L, false, "registerLapineUpgradeBoxResultInfo check datatype arg #6")
		lua_pushinteger(L, 1);
		lua_gettable(L, -2);
		const std::string name = lua_tostring(L, -1);
		const int ITID = g_itpMgr.GetITID(name.c_str());  // not checked here
		lua_pop(L, 1);
		lua_pushinteger(L, 2);
		lua_gettable(L, -2);
		const unsigned int count = (unsigned int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		lua_pushinteger(L, 3);
		lua_gettable(L, -2);
		const unsigned int ratio = (unsigned int)lua_tonumber(L, -1);
		lua_pop(L, 1);
		if (ratio < 1)
			LUA_RESULT(L, false, "failed at registerLapineUpgradeBoxResultInfo resultItemPickRatio")
		itemRatioSum += ratio;
		lua_pop(L, 1);
		if (g_itpMgr.GetInventoryItemType(ITID) == INVENTORYITEMTYPE_EQUIPITEM && count > 1)
			LUA_RESULT(L, false, "failed at registerLapineUpgradeBoxResultInfo equip item count")
		if (!CLapineUpgradeBoxMgr::GetObj()->AddLapineUpgradeBoxFailureItemInfo(boxITID, ITID, ratio, count))
			LUA_RESULT(L, false, "failed at AddLapineUpgradeBoxFailureItemInfo")
	}
	lua_pop(L, 2);
	CLapineUpgradeBoxMgr::GetObj()->SetItemRatioSum(boxITID, itemRatioSum);
	LUA_RESULT(L, true, "good")
}

// OFFSET: 0x004478CE
// FUNCTION: fn_02326
bool CLapineDdukddakBoxMgr::lcSourceInfo::IsSourceItem(int in_ITID, unsigned int in_Count) const
{
	if (in_Count < 1)
		return false;
	if (m_Item.empty())
		return false;
	const lcSourceItem item = { in_ITID, (unsigned short)in_Count };  // exactly this count
	if (std::find(m_Item.begin(), m_Item.end(), item) == m_Item.end())
		return false;
	return true;
}

// OFFSET: 0x004475FC
// FUNCTION: fn_02318
bool CLapineDdukddakBoxMgr::lcSourceInfo::Add(int in_ITID, unsigned int in_Count)
{
	if (in_Count < 1)
		return false;
	lcSourceItem item;
	item.m_ITID = in_ITID;
	item.m_Count = (unsigned short)in_Count;
	m_Item.push_back(item);
	return true;
}

// OFFSET: 0x00447137
// FUNCTION: fn_02301
CLapineDdukddakBoxMgr::lcResultInfo::lcResultInfo(const std::string in_OptionGroup, unsigned int in_RefineRatioSum,
	const std::vector<int>& in_RefineRatio)
	: m_OptionGroup(in_OptionGroup), m_RefineRatioSum(in_RefineRatioSum), m_RefineRatio(in_RefineRatio)
{  // m_ItemRatioSum is left unset; SetItemRatioSum follows
}

// OFFSET: 0x004475C7
// FUNCTION: fn_02317
bool CLapineDdukddakBoxMgr::lcResultInfo::Add(int in_ITID, unsigned int in_Ratio, unsigned int in_Count)
{
	if (in_Count < 1)
		return false;
	LAPINE_RESULT_ITEM item;
	item.m_ITID = in_ITID;
	item.m_Count = in_Count;
	item.m_Ratio = in_Ratio;
	m_Item.push_back(item);
	return true;
}

// OFFSET: 0x00447089
// FUNCTION: fn_02299
CLapineDdukddakBoxMgr::CLapineDdukddakBoxMgr()
	: m_bOK(false)
{
	m_bOK = true;
}

// A failed Lua file stops the start, but the manager stays
// OFFSET: 0x00447675
// FUNCTION: fn_02320
bool CLapineDdukddakBoxMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CLapineDdukddakBoxMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->LoadLuaFile())
		return false;
	return true;
}

void CLapineDdukddakBoxMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00447919
// FUNCTION: fn_02327
bool CLapineDdukddakBoxMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "registerLapineDdukddakBoxSourceInfo", LuaGlueFunc_registerLapineDdukddakBoxSourceInfo);
	lua_register(L, "registerLapineDdukddakBoxResultInfo", LuaGlueFunc_registerLapineDdukddakBoxResultInfo);
	if (luaL_loadfile(L, "LapineDdukDDakBox.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineDdukddakBoxMgr #1 loadfile", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineDdukddakBoxMgr #2", MB_OK);
		return false;
	}
	lua_getglobal(L, "tblLapineDdukddakBox");
	if (!lua_istable(L, -1))
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineDdukddakBoxMgr no tblLapineDdukddakBox", MB_OK);
		return false;
	}
	lua_getfield(L, -1, "serverMain");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineDdukddakBoxMgr #3", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineDdukddakBoxMgr #4", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("Err : reason > ") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CLapineDdukddakBoxMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00447B79
// FUNCTION: fn_02329
bool CLapineDdukddakBoxMgr::MakeLapineDdukddakBoxSourceInfo(int in_BoxITID, unsigned int in_NeedCount,
	unsigned short in_NeedRefine)
{
	if (in_NeedCount < 1)
		return false;
	if (MAX_REFINE < in_NeedRefine)
		return false;
	m_Source.insert(std::pair<int, lcSourceInfo>(in_BoxITID, lcSourceInfo(in_NeedCount, in_NeedRefine)));
	return true;
}

// OFFSET: 0x0044758A
// FUNCTION: fn_02316
bool CLapineDdukddakBoxMgr::AddLapineDdukddakBoxSourceItemInfo(int in_BoxITID, int in_ITID, unsigned int in_Count)
{
	std::map<int, lcSourceInfo>::iterator iter = m_Source.find(in_BoxITID);
	if (m_Source.end() == iter)
		return false;
	iter->second.Add(in_ITID, in_Count);  // a count of 0 is dropped without a word
	return true;
}

// OFFSET: 0x00447AD5
// FUNCTION: fn_02328
bool CLapineDdukddakBoxMgr::MakeLapineDdukddakBoxResultInfo(int in_BoxITID, const std::string in_OptionGroup,
	unsigned int in_RefineRatioSum, const std::vector<int>& in_RefineRatio)
{
	m_Result.insert(std::pair<int, lcResultInfo>(in_BoxITID, lcResultInfo(in_OptionGroup, in_RefineRatioSum, in_RefineRatio)));
	return true;
}

// OFFSET: 0x0044754A
// FUNCTION: fn_02315
bool CLapineDdukddakBoxMgr::AddLapineDdukddakBoxResultItemInfo(int in_BoxITID, int in_ITID, unsigned int in_Ratio,
	unsigned int in_Count)
{
	std::map<int, lcResultInfo>::iterator iter = m_Result.find(in_BoxITID);
	if (m_Result.end() == iter)
		return false;
	iter->second.Add(in_ITID, in_Ratio, in_Count);  // a count of 0 is dropped without a word
	return true;
}

// OFFSET: 0x00447C00
// FUNCTION: fn_02330
bool CLapineDdukddakBoxMgr::SetItemRatioSum(int in_BoxITID, unsigned int in_Sum)
{
	std::map<int, lcResultInfo>::iterator iter = m_Result.find(in_BoxITID);
	if (m_Result.end() != iter)
	{
		iter->second.m_ItemRatioSum = in_Sum;
		return true;
	}
	return false;
}

// OFFSET: 0x004477F5
// FUNCTION: fn_02323
unsigned int CLapineDdukddakBoxMgr::GetNeedCount(int in_BoxITID) const
{
	std::map<int, lcSourceInfo>::const_iterator iter = m_Source.find(in_BoxITID);
	if (m_Source.end() != iter)
		return iter->second.m_NeedCount;
	return 0;
}

// OFFSET: 0x0044789B
// FUNCTION: fn_02325
unsigned short CLapineDdukddakBoxMgr::GetNeedRefine(int in_BoxITID) const
{
	std::map<int, lcSourceInfo>::const_iterator iter = m_Source.find(in_BoxITID);
	if (m_Source.end() != iter)
		return iter->second.m_NeedRefine;
	return 0;
}

// OFFSET: 0x0044762D
// FUNCTION: fn_02319
int CLapineDdukddakBoxMgr::CheckSourceItem(int in_BoxITID, int in_ITID, unsigned int in_Count) const
{
	std::map<int, lcSourceInfo>::const_iterator iter = m_Source.find(in_BoxITID);
	if (m_Source.end() == iter)
		return 6;
	if (!iter->second.IsSourceItem(in_ITID, in_Count))
		return 7;
	return 0;
}

// OFFSET: 0x00447827
// FUNCTION: fn_02324
std::string CLapineDdukddakBoxMgr::GetOptionGroup(int in_BoxITID) const
{
	std::map<int, lcResultInfo>::const_iterator iter = m_Result.find(in_BoxITID);
	if (m_Result.end() != iter)
		return iter->second.m_OptionGroup;
	return std::string();
}

// OFFSET: 0x004476F1
// FUNCTION: fn_02321
CLapineDdukddakBoxMgr::lcPick CLapineDdukddakBoxMgr::PickResult(int in_BoxITID) const
{
	std::map<int, lcResultInfo>::const_iterator iter = m_Result.find(in_BoxITID);
	int refine = 0;
	LAPINE_RESULT_ITEM item;
	item.m_ITID = 0;
	item.m_Count = 0;
	if (m_Result.end() != iter)
	{
		const unsigned int draw = GetServerRandom(1, iter->second.m_ItemRatioSum);
		unsigned int sum = 0;
		for (unsigned int i = 0; i < iter->second.m_Item.size(); ++i)
		{
			sum += iter->second.m_Item[i].m_Ratio;
			if (sum >= draw)
			{
				item = iter->second.m_Item[i];
				break;
			}
		}
		if (iter->second.m_RefineRatioSum != 0)
		{
			const unsigned int refineDraw = GetServerRandom(1, iter->second.m_RefineRatioSum);
			unsigned int refineSum = 0;
			for (unsigned int i = 0; i < iter->second.m_RefineRatio.size(); ++i)
			{
				refineSum += iter->second.m_RefineRatio[i];
				if (refineSum >= refineDraw)
				{
					refine = i;
					break;
				}
			}
		}
	}
	lcPick pick;
	pick.m_Refine = (unsigned short)refine;
	pick.m_Count = item.m_Count;
	pick.m_ITID = item.m_ITID;
	return pick;
}

// OFFSET: 0x00448CF1
// FUNCTION: fn_02361
CLapineUpgradeBoxMgr::lcResultInfo::lcResultInfo(unsigned int in_SuccessRate, const std::string in_OptionGroup,
	unsigned int in_RefineRatioSum, const std::vector<int>& in_RefineRatio)
	: m_SuccessRate(in_SuccessRate), m_OptionGroup(in_OptionGroup), m_RefineRatioSum(in_RefineRatioSum), m_RefineRatio(in_RefineRatio)
{  // m_ItemRatioSum is left unset; SetItemRatioSum follows
}

// OFFSET: 0x004490B6
// FUNCTION: fn_02373
bool CLapineUpgradeBoxMgr::lcResultInfo::Add(int in_ITID, unsigned int in_Ratio, unsigned int in_Count)
{
	if (in_Count < 1)
		return false;
	LAPINE_RESULT_ITEM item;
	item.m_ITID = in_ITID;
	item.m_Count = in_Count;
	item.m_Ratio = in_Ratio;
	m_FailureItem.push_back(item);
	return true;
}

// OFFSET: 0x00448C39
// FUNCTION: fn_02359
CLapineUpgradeBoxMgr::CLapineUpgradeBoxMgr()
{
	m_bOK = false;
	m_bOK = true;
}

// A failed Lua file stops the start, but the manager stays
// OFFSET: 0x0044916E
// FUNCTION: fn_02376
bool CLapineUpgradeBoxMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CLapineUpgradeBoxMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->LoadLuaFile())
		return false;
	return true;
}

void CLapineUpgradeBoxMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0044943B
// FUNCTION: fn_02384
bool CLapineUpgradeBoxMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "registerLapineUpgradeBoxTargetInfo", LuaGlueFunc_registerLapineUpgradeBoxTargetInfo);
	lua_register(L, "registerLapineUpgradeBoxResultInfo", LuaGlueFunc_registerLapineUpgradeBoxResultInfo);
	if (luaL_loadfile(L, "LapineUpgradeBox.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineUpgradeBoxMgr #1 loadfile", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineUpgradeBoxMgr #2", MB_OK);
		return false;
	}
	lua_getglobal(L, "tblLapineUpgradeBox");
	if (!lua_istable(L, -1))
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineUpgradeBoxMgr no tblLapineUpgradeBox", MB_OK);
		return false;
	}
	lua_getfield(L, -1, "serverMain");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineUpgradeBoxMgr #3", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CLapineUpgradeBoxMgr #4", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		const std::string msg = std::string("Err : reason > ") + std::string(lua_tostring(L, -1));
		MessageBoxA(NULL, msg.c_str(), "CLapineUpgradeBoxMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x004496A0
// FUNCTION: fn_02386
bool CLapineUpgradeBoxMgr::MakeLapineUpgradeBoxTargetInfo(int in_BoxITID, unsigned short in_NeedRefine,
	unsigned short in_NeedOptionCount, bool in_bNoCard)
{
	const unsigned short maxRefine = MAX_REFINE;
	if (maxRefine < in_NeedRefine)
		return false;
	m_Target.insert(std::pair<int, lcTargetInfo>(in_BoxITID, lcTargetInfo(in_NeedRefine, in_NeedOptionCount, in_bNoCard)));
	return true;
}

// OFFSET: 0x0044912B
// FUNCTION: fn_02375
bool CLapineUpgradeBoxMgr::AddLapineUpgradeBoxTargetItemInfo(int in_BoxITID, int in_ITID)
{
	std::map<int, lcTargetInfo>::iterator iter = m_Target.find(in_BoxITID);
	if (m_Target.end() == iter)
		return false;
	iter->second.Add(in_ITID);
	return true;
}

// OFFSET: 0x004495F7
// FUNCTION: fn_02385
bool CLapineUpgradeBoxMgr::MakeLapineUpgradeBoxResultInfo(int in_BoxITID, unsigned short in_SuccessRate,
	const std::string in_OptionGroup, unsigned int in_RefineRatioSum, const std::vector<int>& in_RefineRatio)
{
	m_Result.insert(std::pair<int, lcResultInfo>(in_BoxITID, lcResultInfo(in_SuccessRate, in_OptionGroup, in_RefineRatioSum, in_RefineRatio)));
	return true;
}

// OFFSET: 0x004490EB
// FUNCTION: fn_02374
bool CLapineUpgradeBoxMgr::AddLapineUpgradeBoxFailureItemInfo(int in_BoxITID, int in_ITID, unsigned int in_Ratio,
	unsigned int in_Count)
{
	std::map<int, lcResultInfo>::iterator iter = m_Result.find(in_BoxITID);
	if (m_Result.end() == iter)
		return false;
	iter->second.Add(in_ITID, in_Ratio, in_Count);  // a count of 0 is dropped without a word
	return true;
}

// OFFSET: 0x0044972C
// FUNCTION: fn_02387
bool CLapineUpgradeBoxMgr::SetItemRatioSum(int in_BoxITID, unsigned int in_Sum)
{
	std::map<int, lcResultInfo>::iterator iter = m_Result.find(in_BoxITID);
	if (m_Result.end() != iter)
	{
		iter->second.m_ItemRatioSum = in_Sum;
		return true;
	}
	return false;
}

unsigned short CLapineUpgradeBoxMgr::GetNeedRefine(int in_BoxITID) const
{
	std::map<int, lcTargetInfo>::const_iterator iter = m_Target.find(in_BoxITID);
	return iter != m_Target.end() ? (unsigned short)iter->second.m_NeedRefine : 0;
}

int CLapineUpgradeBoxMgr::GetNeedOptionCount(int in_BoxITID) const
{
	std::map<int, lcTargetInfo>::const_iterator iter = m_Target.find(in_BoxITID);
	return iter != m_Target.end() ? iter->second.m_NeedOptionCount : 0;
}

bool CLapineUpgradeBoxMgr::IsNoCard(int in_BoxITID) const
{
	std::map<int, lcTargetInfo>::const_iterator iter = m_Target.find(in_BoxITID);
	return iter != m_Target.end() ? iter->second.m_bNoCard : false;
}

// OFFSET: 0x004493F5
// FUNCTION: fn_02383
bool CLapineUpgradeBoxMgr::IsSuccess(int in_BoxITID) const
{
	std::map<int, lcResultInfo>::const_iterator iter = m_Result.find(in_BoxITID);
	if (m_Result.end() != iter)
		return (unsigned int)GetServerRandom(1, 10000) <= iter->second.m_SuccessRate;
	return false;
}

// Only after IsSuccess: ASB7 doesn't check here that the box has a result
// OFFSET: 0x00449284
// FUNCTION: fn_02378
std::pair<int, std::string> CLapineUpgradeBoxMgr::PickSuccess(int in_BoxITID) const
{
	std::map<int, lcResultInfo>::const_iterator iter = m_Result.find(in_BoxITID);  // not checked
	int refine = -1;
	if (iter->second.m_RefineRatioSum != 0)
	{
		const unsigned int draw = GetServerRandom(1, iter->second.m_RefineRatioSum);
		unsigned int sum = 0;
		for (unsigned int i = 0; i < iter->second.m_RefineRatio.size(); ++i)
		{
			sum += iter->second.m_RefineRatio[i];
			if (sum >= draw)
			{
				refine = i;
				break;
			}
		}
	}
	const std::string optionGroup = iter->second.m_OptionGroup;
	return std::pair<int, std::string>(refine, optionGroup);
}

// OFFSET: 0x004491EA
// FUNCTION: fn_02377
CLapineUpgradeBoxMgr::lcFailurePick CLapineUpgradeBoxMgr::PickFailure(int in_BoxITID) const
{
	std::map<int, lcResultInfo>::const_iterator iter = m_Result.find(in_BoxITID);
	LAPINE_RESULT_ITEM item;
	item.m_ITID = 0;
	item.m_Count = 0;
	if (m_Result.end() != iter)
	{
		const unsigned int draw = GetServerRandom(1, iter->second.m_ItemRatioSum);
		unsigned int sum = 0;
		for (unsigned int i = 0; i < iter->second.m_FailureItem.size(); ++i)
		{
			sum += iter->second.m_FailureItem[i].m_Ratio;
			if (sum >= draw)
			{
				item = iter->second.m_FailureItem[i];
				break;
			}
		}
	}
	lcFailurePick pick;
	pick.m_ITID = item.m_ITID;
	pick.m_Count = item.m_Count;
	return pick;
}
