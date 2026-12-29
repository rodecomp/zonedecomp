// CPCPreventDuplicateUseItemMgr and CPCPreventDuplicateUseEfstItemMgr: items a player can't buy while having certain items,
// and items a player can't use while certain effects run. ASB7 only. The class names and the Lua functions are Gravity's
// (strings); the others are ours, and so is the file's name.
// Callers: CPCItemInventoryMgr's IsUnPackItem (0x4f6311, message 0xaf3) and UseInventoryItem (0x4fce1d, message 0xaf4).
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>
#include <utility>
#include <vector>

class CPC;

class CPCPreventDuplicateUseItemMgr  // 0xc bytes, no vtable
{
public:
	static bool CreateInstance();  // 0x4574b2
	static void DestroyInstance();  // 0x45753d
	static CPCPreventDuplicateUseItemMgr* GetObj() { return m_cpSelf; }

	std::pair<bool, std::string> Add(int in_ITID, int in_OwnedITID);  // 0x45704f, one body for both classes
	bool IsPossible(CPC* in_pPC, int in_ITID);  // 0x457562

private:
	CPCPreventDuplicateUseItemMgr();  // 0x456ee9, one body for both classes
	~CPCPreventDuplicateUseItemMgr() {}
	const std::vector<int>& GetList(int in_ITID);
	bool LoadLuaFile();  // 0x4575a5

private:
	static CPCPreventDuplicateUseItemMgr* m_cpSelf;  // 0x976a54

	bool m_bOK;  // +0x0
	std::map<int, std::vector<int> > m_List;  // +0x4: the items that forbid the item
};

class CPCPreventDuplicateUseEfstItemMgr  // 0xc bytes, no vtable
{
public:
	static bool CreateInstance();  // 0x456f5b
	static void DestroyInstance();  // 0x456fe6
	static CPCPreventDuplicateUseEfstItemMgr* GetObj() { return m_cpSelf; }

	std::pair<bool, std::string> Add(int in_ITID, int in_EfstID);  // 0x45704f
	bool IsPossible(CPC* in_pPC, int in_ITID);  // 0x4570cd

private:
	CPCPreventDuplicateUseEfstItemMgr();  // 0x456ee9
	~CPCPreventDuplicateUseEfstItemMgr() {}
	const std::vector<int>& GetList(int in_ITID);
	bool LoadLuaFile();  // 0x45710e

private:
	static CPCPreventDuplicateUseEfstItemMgr* m_cpSelf;  // 0x976a50

	bool m_bOK;  // +0x0
	std::map<int, std::vector<int> > m_List;  // +0x4: the effects that forbid the item
};
