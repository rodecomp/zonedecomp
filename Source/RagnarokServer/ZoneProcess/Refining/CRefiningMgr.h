// CRefiningMgr and CRefiningUIMgr: the refining window (ASB7, Refining\). refining.lua says which materials an item takes, for
// how much, and which results everybody hears of. ASB7 only. The class names and the Lua functions are Gravity's (RTTI,
// strings); the others are ours.
// PCItemInventoryMgrRefiningAsb7.inc does the refining itself.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <set>
#include <string>
#include <vector>

class CPC;

#pragma pack(push, 1)
struct PACKET_ZC_REFINING_MATERIAL_LIST  // 0xaa2, 7 bytes and the materials
{
	short PacketType;
	short PacketLength;
	short index;  // the item's; -1: it can't be refined
	unsigned char blacksmithBlessing;  // how many protect it, 0: none can
};
struct REFINING_MATERIAL_INFO  // 9 bytes
{
	unsigned int itemID;
	unsigned char percent;
	int zeny;
};
#pragma pack(pop)

class CRefiningUIMgr  // 0x34 bytes
{
public:
	class material  // Gravity's name; 0x20 bytes
	{
	public:
		std::set<int> m_EquipType;  // +0x4: GetEquipType's numbers
		unsigned char m_MinRefine;  // +0xc
		unsigned char m_MaxRefine;  // +0xd
		unsigned int m_ItemID;  // +0x10
		unsigned int m_Price;  // +0x14
		unsigned int m_EventPrice;  // +0x18: during the refining event
		bool m_bAdvanced;  // +0x1c: uses the advanced percents
		unsigned char m_DownRate;  // +0x1d: percent
		unsigned char m_DownLevel;  // +0x1e: a failure takes so many levels and keeps the item
		// OFFSET: 0x00713E7D
		// FUNCTION: fn_19828
		material() : m_ItemID(0) {}
		// OFFSET: 0x00713EEF
		// FUNCTION: fn_19830
		virtual ~material() {}
	};
	struct lcRefiningInfo  // 12 bytes, all -1: no such material
	{
		int m_Price;
		int m_DownLevel;
		int m_Percent;

		lcRefiningInfo(int in_Price, int in_DownLevel, int in_Percent) : m_Price(in_Price), m_DownLevel(in_DownLevel), m_Percent(in_Percent) {}
	};
	struct lcBroadcast
	{
		bool m_bSuccess;
		bool m_bFail;

		lcBroadcast(bool in_bSuccess, bool in_bFail) : m_bSuccess(in_bSuccess), m_bFail(in_bFail) {}
	};

	CRefiningUIMgr();  // 0x713da3
	// OFFSET: 0x007129CA
	// FUNCTION: fn_19787
	virtual ~CRefiningUIMgr() {}
	bool LoadLuaFile();  // 0x714135

	void InsertMaterial(unsigned char in_ItemLevel, const material& in_Material);  // 0x7142f5
	void SetBroadcastSuccess(unsigned char in_RefineLevel, bool in_bOn);  // 0x7144dd
	void SetBroadcastFail(unsigned char in_RefineLevel, bool in_bOn);  // 0x7144bb
	lcBroadcast GetBroadcast(unsigned char in_RefineLevel);  // 0x4f5e91

	lcRefiningInfo GetRefiningInfo(int in_Location, unsigned char in_ItemLevel, unsigned char in_RefineLevel,
		int in_MaterialID) const;  // 0x714044
	void SendMaterialList(CPC* in_pPC, int in_Location, short in_Index, unsigned char in_ItemLevel,
		unsigned char in_RefineLevel) const;  // 0x714342
	int GetBlacksmithBlessingCount(int in_RefineLevel, int in_Location) const;  // 0x713f5d
	static int GetEquipType(unsigned int in_Location);

private:
	std::string m_File;  // +0x4
	std::map<unsigned char, std::vector<material> > m_Material;  // +0x1c, by item level
	std::map<unsigned char, bool> m_BroadcastSuccess;  // +0x24, by refine level
	std::map<unsigned char, bool> m_BroadcastFail;  // +0x2c
};

class CRefiningMgr  // 0x3c bytes
{
public:
	static bool CreateInstance();  // 0x712af3
	static void DestroyInstance();  // 0x712b7a
	static CRefiningMgr* GetObj() { return m_cpSelf; }

	CRefiningUIMgr& GetUIMgr() { return m_UIMgr; }
	static int GetPercent(int in_ItemLevel, int in_RefineLevel, bool in_Advanced);  // 0x712b92

private:
	CRefiningMgr();  // 0x71286d
	bool Create();  // 0x712ae8, name ours
	virtual ~CRefiningMgr();  // 0x712978

private:
	static CRefiningMgr* m_cpSelf;  // 0x97f8d8

	CRefiningUIMgr m_UIMgr;  // +0x4
	bool m_bOK;  // +0x38
};
