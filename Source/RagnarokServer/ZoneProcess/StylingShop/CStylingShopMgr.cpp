// CStylingShopMgr (ASB7, see the header).
#include "PC.h"  // first: winsock2.h before windows.h
#include "CStylingShopMgr.h"

#include "ItemLog.h"
#include "Rodex/CRodexMgr.h"
#include "ZoneProcessStuff.h"
#include "NCriticalErrorLog.h"
#include "NLuaMonsterAIMgr.h"
#include "ThreadText.h"
#include <new>
#include <stdio.h>
#include <algorithm>
#include <vector>

extern CItemLog g_itemLog;

CStylingShopMgr* CStylingShopMgr::m_cpSelf = NULL;

// what a function that a script calls gives back; the text is made after the flag has been pushed
#define LUA_RESULT(L, in_bOK, in_Msg) { lua_pushboolean(L, in_bOK); lua_pushstring(L, in_Msg); return 2; }

namespace
{
enum  // the character parameters of the looks
{
	STYLEVAR_ACCESSORY2 = 0x38,
	STYLEVAR_ACCESSORY3 = 0x39,
	STYLEVAR_HEADPALETTE = 0x3a,
	STYLEVAR_BODYPALETTE = 0x3b,
	STYLEVAR_HEAD = 0x4c,
	STYLEVAR_ACCESSORY = 0x4e,
	STYLEVAR_BODY = 0xd1
};
enum { JOB_DORAM = 0x107a };

inline bool IsCostumeVar(int in_VarID)
{
	return in_VarID == STYLEVAR_ACCESSORY || in_VarID == STYLEVAR_ACCESSORY2 || in_VarID == STYLEVAR_ACCESSORY3;
}

#pragma pack(push, 1)
struct PACKET_ZC_STYLE_CHANGE_RES
{
	short PacketType;  // 0xa47
	unsigned char flag;  // 0: done, 1: no such style, 2: can't pay
};
#pragma pack(pop)

}

// (style type, shop ID, value, material type, material)
// OFFSET: 0x007216C3
// FUNCTION: fn_20113
static int LuaGlueFunc_InsertStylingShopLGU(lua_State* L)  // 0x7216c3
{
	if (!lua_isnumber(L, -5))
		LUA_RESULT(L, false, "[InsertStylingShopLGU] argument 1st is must number");
	if (!lua_isnumber(L, -4))
		LUA_RESULT(L, false, "[InsertStylingShopLGU] argument 2nd is must number");
	if (!lua_isnumber(L, -3))
		LUA_RESULT(L, false, "[InsertStylingShopLGU] argument 3rd is must number");
	if (!lua_isnumber(L, -2))
		LUA_RESULT(L, false, "[InsertStylingShopLGU] argument 4st is must number");
	if (!lua_isnumber(L, -1))
		LUA_RESULT(L, false, "[InsertStylingShopLGU] argument 5st is must number");
	const int styleType = (int)lua_tonumber(L, -5);
	const int shopID = (int)lua_tonumber(L, -4);
	const short value = (short)(int)lua_tonumber(L, -3);
	const int materialType = (int)lua_tonumber(L, -2);
	const int material = (int)lua_tonumber(L, -1);

	if (styleType >= 0 && styleType < CStylingShopMgr::STYLE_COUNT)
	{
		if (materialType != CStylingShopMgr::MATERIAL_ITEM && materialType != CStylingShopMgr::MATERIAL_ZENY)
			LUA_RESULT(L, false, ThreadText("[InsertStylingShopLGU] Material Type is Wring. StypeType[%d], ShopID[%d]", styleType, shopID));
		const std::pair<bool, std::string> result = CStylingShopMgr::GetObj()->InsertStylingShop(styleType, shopID, value,
			materialType, material);
		lua_pushboolean(L, result.first);
		lua_pushstring(L, result.second.c_str());
	}
	else
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, ThreadText("[InsertStylingShopLGU] Style Type is Wring. StypeType[%d], ShopID[%d]", styleType, shopID));
	}
	return 2;
}

// OFFSET: 0x00721100
// FUNCTION: fn_20096
bool CStylingShopMgr::lcStylingInfo::IsAffordable(CPC* in_pPC, int& io_Zeny) const
{
	if (m_MaterialType == MATERIAL_ZENY)
	{
		io_Zeny += m_Material;
		if (in_pPC->m_characterInfo.money < io_Zeny)
			return false;
		return true;
	}
	if (m_MaterialType == MATERIAL_ITEM)
		return in_pPC->IsExistItem(m_Material, 1, true);
	return false;
}

// OFFSET: 0x00720A40
// FUNCTION: fn_20082
CStylingShopMgr::CStylingShopMgr()
{
	m_bOK = true;
}

// OFFSET: 0x00721144
// FUNCTION: fn_20097
bool CStylingShopMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CStylingShopMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->Init())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x007211C3
// FUNCTION: fn_20098
void CStylingShopMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0072129F
// FUNCTION: fn_20102
bool CStylingShopMgr::Init()
{
	if (LoadLuaFile() == false)
		return false;
	return true;
}

// OFFSET: 0x00721397
// FUNCTION: fn_20104
bool CStylingShopMgr::LoadLuaFile()
{
	NLuaState L;
	if (!L.isOK())
		return false;
	luaL_openlibs(L);
	lua_register(L, "InsertStylingShopLGU", LuaGlueFunc_InsertStylingShopLGU);

	if (luaL_loadfile(L, "StylingShopInfo.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CStylingShopMgr", MB_OK);
		return false;
	}
	if (lua_pcall(L, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CStylingShopMgr", MB_OK);
		return false;
	}
	lua_getglobal(L, "main");
	if (lua_pcall(L, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(L, -1), "CStylingShopMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(L, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CStylingShopMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(L, -2))
	{
		MessageBoxA(NULL, ThreadText("error : %s", lua_tostring(L, -1)), "CStylingShopMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x007212AA
// FUNCTION: fn_20103
std::pair<bool, std::string> CStylingShopMgr::InsertStylingShop(int in_StyleType, int in_ShopID, short in_Value,
	int in_MaterialType, int in_Material)
{
	int key = (in_StyleType << 8) + in_ShopID;
	if (m_Info.find(key) != m_Info.end())
		return std::make_pair(false, ThreadText("[InsertStylingShop] duplicate StyleType[%d], ShopID[%d]", in_StyleType, in_ShopID));
	lcStylingInfo info(in_StyleType, in_MaterialType, in_Material, in_Value);
	m_Info.insert(std::make_pair(key, info));
	return std::make_pair(true, "good");
}

// OFFSET: 0x007211DB
// FUNCTION: fn_20099
const CStylingShopMgr::lcStylingInfo* CStylingShopMgr::GetInfo(int in_StyleType, int in_ShopID) const
{
	std::map<int, lcStylingInfo>::const_iterator iter = m_Info.find((in_StyleType << 8) + in_ShopID);
	if (iter == m_Info.end())
		return NULL;
	return &iter->second;
}

// OFFSET: 0x00721243
// FUNCTION: fn_20101
static int GetVarID(int in_StyleType)
{
	switch (in_StyleType)
	{
	case CStylingShopMgr::STYLE_HEADPALETTE: return STYLEVAR_HEADPALETTE;
	case CStylingShopMgr::STYLE_COSTUME_TOP: return STYLEVAR_ACCESSORY2;
	case CStylingShopMgr::STYLE_COSTUME_MID: return STYLEVAR_ACCESSORY3;
	case CStylingShopMgr::STYLE_COSTUME_BOTTOM: return STYLEVAR_ACCESSORY;
	case CStylingShopMgr::STYLE_HEAD:
	case CStylingShopMgr::STYLE_HEAD_DORAM: return STYLEVAR_HEAD;
	case CStylingShopMgr::STYLE_BODY: return STYLEVAR_BODY;
	case CStylingShopMgr::STYLE_BODYPALETTE:
	case CStylingShopMgr::STYLE_BODYPALETTE_DORAM: return STYLEVAR_BODYPALETTE;
	}
	return -1;
}

// OFFSET: 0x00721216
// FUNCTION: fn_20100
static int GetCostumeLocation(int in_StyleType)
{
	switch (in_StyleType)
	{
	case CStylingShopMgr::STYLE_COSTUME_TOP: return 0x100;
	case CStylingShopMgr::STYLE_COSTUME_MID: return 0x200;
	case CStylingShopMgr::STYLE_COSTUME_BOTTOM: return 0x1;
	}
	return -1;
}

// Everything is checked before anything is paid. A style the player already has costs nothing.
// OFFSET: 0x00720EC9
// FUNCTION: fn_20095
void CStylingShopMgr::BuyStyle(CPC* in_pPC, unsigned short in_HeadPalette, unsigned short in_Head,
	unsigned short in_BodyPalette, unsigned short in_CostumeTop, unsigned short in_CostumeMid,
	unsigned short in_CostumeBottom, unsigned short in_Body)
{
	if (in_pPC == NULL)
		return;
	const bool isOpen = in_pPC->m_isStylingShopOpen;
	if (!isOpen)
		return;

	PACKET_ZC_STYLE_CHANGE_RES packet;
	packet.flag = 0;
	packet.PacketType = 0xa47;
	std::vector<lcStylingInfo> styles;
	int zeny = 0;
	for (int i = 0; i < STYLE_COUNT; ++i)
	{
		int styleType = i;
		int selectedID = 0;
		switch (i)
		{
		case STYLE_HEADPALETTE:
			selectedID = (short)in_HeadPalette;
			break;
		case STYLE_HEAD:
			if (GetPureJob(in_pPC->m_characterInfo.job) == JOB_DORAM)
				styleType = STYLE_HEAD_DORAM;
			selectedID = (short)in_Head;
			break;
		case STYLE_BODYPALETTE:
			if (GetPureJob(in_pPC->m_characterInfo.job) == JOB_DORAM)
				styleType = STYLE_BODYPALETTE_DORAM;
			selectedID = (short)in_BodyPalette;
			break;
		case STYLE_COSTUME_TOP: selectedID = (short)in_CostumeTop; break;
		case STYLE_COSTUME_MID: selectedID = (short)in_CostumeMid; break;
		case STYLE_COSTUME_BOTTOM: selectedID = (short)in_CostumeBottom; break;
		case STYLE_BODY: selectedID = (short)in_Body; break;
		}
		const int shopID = selectedID;
		if (shopID <= 0)
			continue;
		const int varID = GetVarID(styleType);
		if (varID == -1)
			continue;

		const lcStylingInfo* info = GetInfo(styleType, shopID);
		if (info == NULL)
		{
			packet.flag = 1;
			in_pPC->Send(sizeof(packet), (const char*)&packet);
			NCriticalErrorLog::GetObj()->WriteFmt(
				"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\stylingshop\\cstylingshopmgr.cpp", 0xff,
				"CStylingShopMgr::BuyStyle. Style[%d], ShopID[%d], AID[%d]", styleType, shopID, in_pPC->GetAccountID());
			return;
		}
		if (varID == STYLEVAR_ACCESSORY || varID == STYLEVAR_ACCESSORY2 || varID == STYLEVAR_ACCESSORY3)
		{
			if (in_pPC->IsCurrentEquipItemID(GetCostumeLocation(styleType), info->m_Value) == true)
				continue;
		}
		else
		{
			int value = 0;
			in_pPC->GetParameterValue((unsigned short)varID, value);
			if (info->m_Value == value)
				continue;
		}
		if (!info->IsAffordable(in_pPC, zeny))
		{
			packet.flag = 2;
			in_pPC->Send(sizeof(packet), (const char*)&packet);
			return;
		}
		styles.push_back(*info);
	}

	// OFFSET: 0x00720C14
	// FUNCTION: fn_20091
	std::for_each(styles.begin(), styles.end(), [&in_pPC, &packet](const lcStylingInfo in_Info)  // 0x720c14
	{
		if (in_Info.m_MaterialType == MATERIAL_ZENY)
		{
			if (in_pPC->m_characterInfo.money < in_Info.m_Material)
				return;
			in_pPC->DeleteMoney(in_Info.m_Material);
			AEGIS_ADDITEMLOG(0x12, in_pPC, NULL, NULL, in_Info.m_Material, 0, 0, "", 0);
		}
		else if (in_Info.m_MaterialType == MATERIAL_ITEM)
		{
			IVItItem* item = in_pPC->m_pcitemInventoryMgr.SearchItemByID(0, in_Info.m_Material);
			if (item == NULL)
				return;
			in_pPC->ConsumeItem(0, 1, item, 0);
			AEGIS_ADDITEMLOG(0x11, in_pPC, NULL, item, 0, 1, 0, "", 0);
		}

		const int varID = GetVarID(in_Info.m_StyleType);
		if (varID == -1)
			return;
		if (IsCostumeVar(varID))
			RODEX_SYSTEM::CRoDexMgr::GetObj()->SendSystemMail(in_pPC, "Styling Shop", "<NR><MSG>2949</MSG>", "<MSG>2950</MSG>", in_Info.m_Value, 1);
		else
			in_pPC->UpdateParameterValue((unsigned short)varID, in_Info.m_Value);
	});
	packet.flag = 0;
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}
