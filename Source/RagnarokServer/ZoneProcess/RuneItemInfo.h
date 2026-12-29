// CRuneItemInfo (RuneItemInfo.cpp, base build PDB): RuneItemInfo.lua's tables for the rune items (Rune Knight): the
// rank names and the rank each rune belongs to, the success percent by rank and by rune, the make/use tables by
// mastery level (10 levels), the rune made at each level with its materials, and each rune's stack limit. The program's
// single instance is g_runeItemInfo, loaded by Init. Members at their PDB offsets.
#pragma once
#include <list>
#include <map>
#include <string>
#include <vector>

struct lua_State;

class CRuneItemInfo
{
public:
	// --- end guild32 additions ---
	struct RUNE_ITEM
	{
		int ITID;
		std::string name;
	};
	struct RUNE_MATERIAL
	{
		int ITID;
		short count;
	};
	CRuneItemInfo();
	virtual ~CRuneItemInfo();
	bool Init();
	std::list<RUNE_MATERIAL>* GetRuneMaterial(int in_ITID);
	int GetRawRuneSuccessPercent(int in_ITID);
	int GetRuneRankSuccessPercent(int in_ITID);
	int GetMakableRuneItemByLevel(int in_Level);
	int GetMakeSuccessPercentByLevel(int in_Level);
	int GetUseSuccessPercentByLevel(int in_Level);
	int GetRuneItemMaxCount(int itemID);
	int GetMakableRuneItemRandomCount(int in_Level);
private:
	bool Load_RankType(lua_State* L);
	bool Load_RuneRankList(lua_State* L);
	bool Load_RankSuccessPercent(lua_State* L);
	bool Load_RawRundSuccessPercent(lua_State* L);
	bool Load_RuneMastery_MakeSuccessPercent(lua_State* L);
	bool Load_RuneMastery_MakeMinCount(lua_State* L);
	bool Load_RuneMastery_MakeMaxCount(lua_State* L);
	bool Load_RuneMastery_UseSuccessPercent(lua_State* L);
	bool Load_RuneMasteryLevel_MakableItem(lua_State* L);
	bool Load_RuneItem_MaxCount(lua_State* L);
	bool Load_RuneMaterial(lua_State* L);
	bool Load_KeyValue(lua_State* L, const char* in_Key, std::map<int, short>* out_Map);
	bool Load_KeyValue(lua_State* L, const char* in_Key, std::map<std::string, short>* out_Map);
	bool Load_KeyValue(lua_State* L, const char* in_Key, std::list<RUNE_MATERIAL>* out_List);
	bool Load_KeyValue(lua_State* L, const char* in_Key, std::vector<short>* out_Values);

	std::map<std::string, short> m_rankType;  // +0x04: rank name to rank id
	std::map<int, short> m_runeRankList;  // +0x14: rune to its rank id
	std::map<short, short> m_rankSuccessPercent;  // +0x24
	std::map<int, short> m_rawRuneSuccessPercent;  // +0x34
	std::vector<short> m_makeSuccessPercent;  // +0x44: by level 1 to 10
	std::vector<short> m_makeMinCount;  // +0x54
	std::vector<short> m_makeMaxCount;  // +0x64
	std::vector<short> m_useSuccessPercent;  // +0x74
	std::map<int, RUNE_ITEM> m_makableItem;  // +0x84: the rune made at each level
	std::map<int, short> m_itemMaxCount;  // +0x94
	std::map<int, std::list<RUNE_MATERIAL> > m_runeMaterial;  // +0xa4: by rune
};

extern CRuneItemInfo g_runeItemInfo;
