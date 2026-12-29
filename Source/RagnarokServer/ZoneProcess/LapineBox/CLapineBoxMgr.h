// CLapineDdukddakBoxMgr and CLapineUpgradeBoxMgr: the boxes that turn items into another item (LapineDdukDDakBox.lua) and
// that raise an equipment's refining or random options (LapineUpgradeBox.lua). ASB7 only. The class names, the Lua
// functions and Make/Add...Info are Gravity's (strings); the others are ours, and so are the file names (the exe has no
// path for them).
// The callers are in PCPacketHandlerBoxAsb7.inc.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>
#include <utility>
#include <vector>

struct LAPINE_RESULT_ITEM  // 12 bytes
{
	int m_ITID;
	unsigned int m_Count;
	unsigned int m_Ratio;  // against the sum of the box's ratios
	// INLINED
	LAPINE_RESULT_ITEM() {}
	// INLINED
	LAPINE_RESULT_ITEM(int in_ITID, unsigned int in_Count, unsigned int in_Ratio) : m_ITID(in_ITID), m_Count(in_Count), m_Ratio(in_Ratio) {}
};

class CLapineDdukddakBoxMgr  // 0x14 bytes, no vtable
{
public:
	struct lcSourceItem
	{
		int m_ITID;
		unsigned int m_Count;
		// INLINED
		lcSourceItem(int in_ITID, unsigned int in_Count) : m_ITID(in_ITID), m_Count(in_Count) {}
		// OFFSET: 0x004474D8
		// FUNCTION: fn_02313
		bool operator==(const lcSourceItem& in_Other) const { return m_ITID == in_Other.m_ITID && m_Count == in_Other.m_Count; }
	};
	struct lcSourceInfo  // 0x14 bytes
	{
		unsigned int m_NeedCount;  // so many different stacks
		unsigned short m_NeedRefine;  // the equipment's least refining level
		std::vector<lcSourceItem> m_Item;
		lcSourceInfo(unsigned int in_NeedCount, unsigned short in_NeedRefine) : m_NeedCount(in_NeedCount), m_NeedRefine(in_NeedRefine) {}
		bool IsSourceItem(int in_ITID, unsigned int in_Count) const;  // 0x4478ce
		bool Add(int in_ITID, unsigned int in_Count);  // 0x4475fc
	};
	struct lcResultInfo  // 0x38 bytes
	{
		std::string m_OptionGroup;  // CItemRandomOptMgr's group
		unsigned int m_RefineRatioSum;
		unsigned int m_ItemRatioSum;
		std::vector<int> m_RefineRatio;  // by refining level
		std::vector<LAPINE_RESULT_ITEM> m_Item;
		lcResultInfo(const std::string in_OptionGroup, unsigned int in_RefineRatioSum, const std::vector<int>& in_RefineRatio);  // 0x447137
		bool Add(int in_ITID, unsigned int in_Ratio, unsigned int in_Count);  // 0x4475c7
	};
	struct lcPick  // 12 bytes
	{
		unsigned short m_Refine;
		unsigned int m_Count;
		int m_ITID;  // 0: nothing
	};

	static bool CreateInstance();  // 0x447675
	static void DestroyInstance();  // 0x4477d0
	static CLapineDdukddakBoxMgr* GetObj() { return m_cpSelf; }

	// for the Lua functions
	bool MakeLapineDdukddakBoxSourceInfo(int in_BoxITID, unsigned int in_NeedCount, unsigned short in_NeedRefine);  // 0x447b79
	bool AddLapineDdukddakBoxSourceItemInfo(int in_BoxITID, int in_ITID, unsigned int in_Count);  // 0x44758a
	bool MakeLapineDdukddakBoxResultInfo(int in_BoxITID, const std::string in_OptionGroup, unsigned int in_RefineRatioSum,
		const std::vector<int>& in_RefineRatio);  // 0x447ad5
	bool AddLapineDdukddakBoxResultItemInfo(int in_BoxITID, int in_ITID, unsigned int in_Ratio, unsigned int in_Count);  // 0x44754a
	bool SetItemRatioSum(int in_BoxITID, unsigned int in_Sum);  // 0x447c00

	unsigned int GetNeedCount(int in_BoxITID) const;  // 0x4477f5
	unsigned short GetNeedRefine(int in_BoxITID) const;  // 0x44789b
	int CheckSourceItem(int in_BoxITID, int in_ITID, unsigned int in_Count) const;  // 0x44762d: 0, or the client's error 6 or 7
	std::string GetOptionGroup(int in_BoxITID) const;  // 0x447827
	lcPick PickResult(int in_BoxITID) const;  // 0x4476f1

private:
	CLapineDdukddakBoxMgr();  // 0x447089
	// OFFSET: 0x004473DE
	// FUNCTION: fn_02310
	~CLapineDdukddakBoxMgr() {}
	bool LoadLuaFile();  // 0x447919

private:
	static CLapineDdukddakBoxMgr* m_cpSelf;  // 0x9768a0

	bool m_bOK;  // +0x0
	std::map<int, lcSourceInfo> m_Source;  // +0x4, by the box's item number
	std::map<int, lcResultInfo> m_Result;  // +0xc
};

class CLapineUpgradeBoxMgr  // 0x14 bytes, no vtable
{
public:
	struct lcTargetInfo  // 0x14 bytes
	{
		int m_NeedRefine;  // the equipment's least refining level
		unsigned short m_NeedOptionCount;  // so many random options
		bool m_bNoCard;  // the card slots must be empty
		std::vector<int> m_ITID;  // what may be put in; nothing in ASB7's zone reads it
		lcTargetInfo(int in_NeedRefine, unsigned short in_NeedOptionCount, bool in_bNoCard)
			: m_NeedRefine(in_NeedRefine), m_NeedOptionCount(in_NeedOptionCount), m_bNoCard(in_bNoCard) {}
		void Add(int in_ITID) { m_ITID.push_back(in_ITID); }
	};
	struct lcResultInfo  // 0x3c bytes
	{
		unsigned int m_SuccessRate;  // of 10000
		std::string m_OptionGroup;  // CItemRandomOptMgr's group, empty: the options stay
		unsigned int m_RefineRatioSum;
		unsigned int m_ItemRatioSum;
		std::vector<int> m_RefineRatio;  // by refining level
		std::vector<LAPINE_RESULT_ITEM> m_FailureItem;
		lcResultInfo(unsigned int in_SuccessRate, const std::string in_OptionGroup, unsigned int in_RefineRatioSum,
			const std::vector<int>& in_RefineRatio);  // 0x448cf1
		bool Add(int in_ITID, unsigned int in_Ratio, unsigned int in_Count);  // 0x4490b6
	};
	struct lcFailurePick
	{
		int m_ITID;  // 0: nothing
		unsigned int m_Count;
	};

	static bool CreateInstance();  // 0x44916e
	static void DestroyInstance();  // 0x44933a
	static CLapineUpgradeBoxMgr* GetObj() { return m_cpSelf; }

	// for the Lua functions
	bool MakeLapineUpgradeBoxTargetInfo(int in_BoxITID, unsigned short in_NeedRefine, int in_NeedOptionCount,
		bool in_bNoCard);  // 0x4496a0
	bool AddLapineUpgradeBoxTargetItemInfo(int in_BoxITID, int in_ITID);  // 0x44912b
	bool MakeLapineUpgradeBoxResultInfo(int in_BoxITID, unsigned short in_SuccessRate, const std::string in_OptionGroup,
		unsigned int in_RefineRatioSum, const std::vector<int>& in_RefineRatio);  // 0x4495f7
	bool AddLapineUpgradeBoxFailureItemInfo(int in_BoxITID, int in_ITID, unsigned int in_Ratio, unsigned int in_Count);  // 0x4490eb
	bool SetItemRatioSum(int in_BoxITID, unsigned int in_Sum);  // 0x44972c

	unsigned short GetNeedRefine(int in_BoxITID) const;  // 0x4493c2
	int GetNeedOptionCount(int in_BoxITID) const;  // 0x449391
	bool IsNoCard(int in_BoxITID) const;  // 0x44935f
	bool IsSuccess(int in_BoxITID) const;  // 0x4493f5: draws
	std::pair<int, std::string> PickSuccess(int in_BoxITID) const;  // 0x449284: refining level or -1 (unchanged), option group
	lcFailurePick PickFailure(int in_BoxITID) const;  // 0x4491ea

private:
	CLapineUpgradeBoxMgr();  // 0x448c39
	// OFFSET: 0x00448FA6
	// FUNCTION: fn_02370
	~CLapineUpgradeBoxMgr() {}
	bool LoadLuaFile();  // 0x44943b

private:
	static CLapineUpgradeBoxMgr* m_cpSelf;  // 0x9768a4

	bool m_bOK;  // +0x0
	std::map<int, lcTargetInfo> m_Target;  // +0x4, by the box's item number
	std::map<int, lcResultInfo> m_Result;  // +0xc
};
