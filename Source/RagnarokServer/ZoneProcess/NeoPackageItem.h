// NEO_PACKAGEITEM::CNeoPackageItem: the package items (boxes of items with weights and drop rates) the zone gives out,
// loaded from PackageItem.lua (CNeoPackageItem_Lua) and, with the gift numbers, from Number_of_outgoing_item.lua.
// Members, functions and layout from the base build's PDB. The two file names are internal constants of the header
// (each unit including it has its own copy).
#pragma once

#include <stdio.h>
#include <map>
#include <string>
#include <vector>
#include "AegisBuilds.h"
#include "NeoPackageItembase.h"

class CPC;

namespace NEO_PACKAGEITEM
{
	static const char PackageItemLuaFileName[] = "PackageItem.lua";
	static const char GiftNumberInfoFileName[] = "Number_of_outgoing_item.lua";

	class CNeoPackageItem
	{
protected:
		CPseudoRandom m_Random2;  // +0x0
		std::map<int, Package> m_PackageList;  // +0x8
public:
		void InsertItem(int in_PackageID, const char* in_BoxName, const InItem& in_Item);
		RESULT_VALUES Init();
		bool IsPackageItem(int in_PackageID) const;
		bool ConvertLua_AddPackageItem(int in_PackageID, InItem* in_Item, std::string in_BoxName);
		std::vector<ProvideItem> UnPack_PackageItem(int in_PackageID, CPseudoRandom& io_Random);
		int GetMaxItem(int in_PackageID) const;
		int GetMaxWeight(int in_PackageID) const;
		bool IsExistLuaFile();
		bool MakeLuaFile2();
		void PackageListClear();
		bool SaveGift_NumberInfo();
		void SetGiftNumber(int in_PackageID, const std::string& in_BoxName, int in_ItemID, int in_GiftNumber);
		void UpdatePackageItem(ITEMID in_PackageID, const std::vector<ProvideItem>& in_ProvideList);
protected:
		CNeoPackageItem();  // 0x6a6923
		~CNeoPackageItem();
private:
		void DoReset();
		bool DoMaxRandom();
		void DoGetMaxCount();
		void DoGetMaxWeight();
		void convertLua(FILE* in_pFile);
		friend class CTestNeoPackageItem;
		void UnPack_NaturalRandomPackageItem(const Box& in_Box, unsigned int in_Random,
			std::vector<ProvideItem>& out_ProvideList) const;
		void UnPack_RandomPackageItemV2(const Box& in_Box, unsigned int in_Random,
			std::vector<ProvideItem>& out_ProvideList) const;
		void UnPack_MustPackageItem(const Box& in_Box, std::vector<ProvideItem>& out_ProvideList) const;
	};

	// the packages the zone gives out (0x14 bytes, object 0x97eed8). The class name is Gravity's, the members' are ours.
	class CActualNeoPackageItem : public CNeoPackageItem  // +0x4
	{
	private:
		bool m_bOK;  // +0x10
		static CActualNeoPackageItem* m_cpSelf;

	private:
		// OFFSET: 0x006A68F0
		// FUNCTION: fn_17132
		CActualNeoPackageItem() { m_bOK = true; }  // 0x6a68f0
		virtual ~CActualNeoPackageItem();

	public:
		static bool CreateInstance();  // 0x6a6e04
		static void DestroyInstance();  // 0x6a6ed8
		static CActualNeoPackageItem* GetObj() { return m_cpSelf; }

		// the generator is advanced on a copy and stored back at the end
		const CPseudoRandom& GetRandom() const { return m_Random2; }
		void SetRandom(const CPseudoRandom& in_Random) { m_Random2 = in_Random; }
		std::vector<ProvideItem> UnPack_PackageItem(int in_PackageID, CPseudoRandom& io_Random)  // 0x503d52
		{
			return CNeoPackageItem::UnPack_PackageItem(in_PackageID, io_Random);
		}
	};

	// a copy of the packages for the GM command packageitemtest: opening them there changes no number of the real ones
	// (0x18 bytes, object 0x97eedc). The class name is Gravity's, the members' are ours.
	class CTestNeoPackageItem : public CNeoPackageItem  // +0x4
	{
	private:
		unsigned long m_Time;  // +0x10: of the last work; another test waits 30 seconds after it
		bool m_bOK;  // +0x14
		static CTestNeoPackageItem* m_cpSelf;

	private:
		// OFFSET: 0x006A695E
		// FUNCTION: fn_17134
		CTestNeoPackageItem() : m_Time(0) { m_bOK = true; }  // 0x6a695e
		virtual ~CTestNeoPackageItem();

	public:
		static bool CreateInstance();  // 0x6a6e6e
		static void DestroyInstance();  // 0x6a6ef0
		static CTestNeoPackageItem* GetObj() { return m_cpSelf; }

		void CopyFrom(const CNeoPackageItem* const in_cpPackages);  // 0x6a739a
		bool IsBusy() const;  // 0x48f2c6
		bool Begin(const int in_PackageID);  // 0x6a7221
		std::map<int, int> Unpack(CPC* in_pPC, const int in_PackageID, const int in_Count);  // 0x6a7e6c
		int GetItemCount(const int in_PackageID, const int in_ITID) const;  // 0x6a726e
		void End() { m_Time = 0; }
	};
}
