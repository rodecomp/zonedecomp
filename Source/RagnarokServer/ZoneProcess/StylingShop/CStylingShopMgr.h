// CStylingShopMgr: the styling shop (ASB7, StylingShop\CStylingShopMgr.cpp): hair, colours, body style and costume hats for
// zeny or a ticket. StylingShopInfo.lua fills it. ASB7 only. The names of the class, lcStylingInfo, BuyStyle and
// InsertStylingShop are Gravity's (RTTI, strings); the others are ours.
// Packets 0xa46 and 0xafc call it (PCPacketHandlerMiscAsb7.inc).
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>
#include <utility>

class CPC;

class CStylingShopMgr  // 0x10 bytes
{
public:
	enum enumStyleType  // StylingShopInfo.lua's first argument
	{
		STYLE_HEADPALETTE = 0,
		STYLE_HEAD = 1,
		STYLE_BODYPALETTE = 2,
		STYLE_COSTUME_TOP = 3,
		STYLE_COSTUME_MID = 4,
		STYLE_COSTUME_BOTTOM = 5,
		STYLE_HEAD_DORAM = 6,
		STYLE_BODY = 7,
		STYLE_BODYPALETTE_DORAM = 8,
		STYLE_COUNT
	};
	enum { MATERIAL_ZENY = 0, MATERIAL_ITEM = 1 };

	class lcStylingInfo  // 0x14 bytes
	{
	public:
		int m_StyleType;  // +0x4
		int m_MaterialType;  // +0x8
		int m_Material;  // +0xc: zeny, or the item's number
		short m_Value;  // +0x10: the look's number, or the costume item's
		lcStylingInfo() {}
		lcStylingInfo(int in_StyleType, int in_MaterialType, int in_Material, short in_Value)
			: m_StyleType(in_StyleType), m_MaterialType(in_MaterialType), m_Material(in_Material), m_Value(in_Value)
		{
		}
		// OFFSET: 0x00720C0D
		// FUNCTION: fn_20090
		virtual ~lcStylingInfo() {}
		bool IsAffordable(CPC* in_pPC, int& io_Zeny) const;  // 0x721100
	};

	static bool CreateInstance();  // 0x721144
	static void DestroyInstance();  // 0x7211c3
	static CStylingShopMgr* GetObj() { return m_cpSelf; }

	std::pair<bool, std::string> InsertStylingShop(int in_StyleType, int in_ShopID, short in_Value, int in_MaterialType,
		int in_Material);  // 0x7212aa
	void BuyStyle(CPC* in_pPC, unsigned short in_HeadPalette, unsigned short in_Head, unsigned short in_BodyPalette,
		unsigned short in_CostumeTop, unsigned short in_CostumeMid, unsigned short in_CostumeBottom,
		unsigned short in_Body);  // 0x720ec9: shop IDs, 0: nothing

private:
	CStylingShopMgr();  // 0x720a40
	// OFFSET: 0x00720BC1
	// FUNCTION: fn_20089
	virtual ~CStylingShopMgr() {}
	bool Init();  // 0x72129f
	bool LoadLuaFile();  // 0x721397
	const lcStylingInfo* GetInfo(int in_StyleType, int in_ShopID) const;  // 0x7211db
	static int GetVarID(int in_StyleType);  // 0x721243
	static int GetCostumeLocation(int in_StyleType);  // 0x721216

private:
	static CStylingShopMgr* m_cpSelf;  // 0x97f988

	bool m_bOK;  // +0x4
	std::map<int, lcStylingInfo> m_Info;  // +0x8, by (style type << 8) + shop ID
};
